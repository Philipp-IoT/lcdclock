/**
 * @file
 * @date 2025-04-24
 * @author Philipp Bolte (philipp@bolte.engineer)
 */

#include "Display.hpp"
#include "esp_log.h"

namespace
{
    static constexpr char TAG[] = "st7789v";
}

using St7789v::Display;

void Display::Init()
{
    for (const auto& frame : mConfig.GetInitializationSequence())
    {
        mTransport.Write(frame);
    }
}

void Display::WriteImage(const IImage& image, uint32_t xOffset, uint32_t yOffset)
{
    bool isValid = true;

    // Check if image fits in display area check offset
    if (image.GetWidth() + xOffset > mConfig.GetWidth())
    {
        isValid = false;
    }
    if (image.GetHeight() + yOffset > mConfig.GetHeight())
    {
        isValid = false;
    }

    // Check if span fits to image dimensions
    if (image.GetData().size() != image.GetWidth() * image.GetHeight() * 2)
    {

        
        isValid = false;
    }

    volatile auto size = image.GetData().size();
    volatile auto width = image.GetWidth();
    volatile auto height = image.GetHeight();
    ESP_LOGI(TAG, "Image data size: %u, width: %lu, height: %lu\n", size, width, height);

    if (isValid)
    {
        // Calculate absolute x and y offsets
        uint8_t x0High = (xOffset + mConfig.GetOffsetX()) >> 8;
        uint8_t x0Low = (xOffset + mConfig.GetOffsetX()) & 0xFF;
        uint8_t y0High = (yOffset + mConfig.GetOffsetY()) >> 8;
        uint8_t y0Low = (yOffset + mConfig.GetOffsetY()) & 0xFF;

        uint8_t x1High = (xOffset + mConfig.GetOffsetX() + image.GetWidth() - 1) >> 8;
        uint8_t x1Low = (xOffset + mConfig.GetOffsetX() + image.GetWidth() - 1) & 0xFF;
        uint8_t y1High = (yOffset + mConfig.GetOffsetY() + image.GetHeight() - 1) >> 8;
        uint8_t y1Low = (yOffset + mConfig.GetOffsetY() + image.GetHeight() - 1) & 0xFF;

        // Create command frames for column and page address set
        uint8_t colData[] = {x0High, x0Low, x1High, x1Low};
        TransmissionFrameConst colFrame{0x2A, std::span<const uint8_t>(colData)};
        uint8_t pageData[] = {y0High, y0Low, y1High, y1Low};
        TransmissionFrameConst pageFrame{0x2B, std::span<const uint8_t>(pageData)};
        // Write column and page address set commands
        mTransport.Write(colFrame);
        mTransport.Write(pageFrame);
        // Write memory write command
        TransmissionFrameConst memWriteFrame{0x2C, std::span<const uint8_t>(image.GetData())};
        mTransport.Write(memWriteFrame);
    }
}
