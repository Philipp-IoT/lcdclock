/**
 * @file
 * @date 2025-04-24
 * @author Philipp Bolte (philipp@bolte.engineer)
 */

#include "st7789/Display.hpp"
#include "esp_log.h"

using St7789v::Display;

namespace
{
    static constexpr char TAG[] = "Display";
}

void Display::Init()
{
    for (const auto& frame : mConfig.GetInitializationSequence())
    {
        mTransport.Write(frame);
    }
}

void Display::WriteImage(const IImageConst& image, uint32_t xOffset, uint32_t yOffset)
{
    bool isValid = true;

    // Check if image fits in display area check offset
    if (image.GetWidth() + xOffset > mConfig.GetWidth())
    {
        mLogging.Log(ILogging::Level::Error, TAG, "Image width exceeds display width");
        isValid = false;
    }
    if (image.GetHeight() + yOffset > mConfig.GetHeight())
    {
        mLogging.Log(ILogging::Level::Error, TAG, "Image height exceeds display height");
        isValid = false;
    }

    // Check if span fits to image dimensions
    if (image.GetData().size() != image.GetWidth() * image.GetHeight() * 2)
    {
        mLogging.Log(ILogging::Level::Error, TAG, "Image data size does not match image dimensions");
        isValid = false;
    }

    if (isValid)
    {
        mLogging.Log(ILogging::Level::Debug, TAG, "Writing image to display");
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
