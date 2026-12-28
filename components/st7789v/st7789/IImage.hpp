/**
 * @file
 * @date 2025-05-25
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Interface for editable images to be displayed on the ST7789V
 */

#pragma once

#include "IImageConst.hpp"

namespace St7789v
{

    /**
     * @brief Interface that represents an image to be displayed on the ST7789V
     * 
     * It can be only a part of the display area.
     */
    class IImage : public IImageConst
    {
    public:
        virtual ~IImage() = default;

        /**
         * @brief Set a pixel in the image section
         *
         * @param x X coordinate of the pixel to be set
         * @param y Y coordinate of the pixel to be set
         * @param pixelData Pixel data to be set (16-bit RGB565 format)
         */
        virtual void SetPixel(uint16_t x, uint16_t y, uint16_t pixelData) = 0;
    };

}  // namespace St7798v
