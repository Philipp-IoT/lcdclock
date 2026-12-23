/**
 * @file
 * @date 2025-05-25
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Implementation for editable images to be displayed on the ST7789V
 */

#pragma once

#include "IImage.hpp"

#include <array>

namespace St7789v
{

    /**
     * @brief Interface that represents an image to be displayed on the ST7789V
     * 
     * It can be only a part of the display area.
     */
    template<size_t WIDTH, size_t HEIGHT>
    class ImageStatic : public IImage
    {
    public:
        ImageStatic()
        {
            mPixelData.fill(0x00);
        }

        uint16_t GetWidth() const override { return WIDTH; }
        uint16_t GetHeight() const override { return HEIGHT; }
        std::span<const uint8_t> GetData() const override { return std::span<const uint8_t>(mPixelData.data(), mPixelData.size()); }

        /// Direct write access to the pixel data, e.g. as target for decoding
        std::span<uint8_t> GetBuffer() { return mPixelData; }

        void SetPixel(uint16_t x, uint16_t y, uint16_t pixelData) override
        {
            if (x < WIDTH && y < HEIGHT)
            {
                mPixelData[2 * (y * WIDTH + x)] = static_cast<uint8_t>(pixelData >> 8);
                mPixelData[2 * (y * WIDTH + x) + 1] = static_cast<uint8_t>(pixelData & 0xFF);
            }
        }
    private:
        std::array<uint8_t, 2 * WIDTH * HEIGHT> mPixelData;
        
    };

}  // namespace St7798v
