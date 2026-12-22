/**
 * @file
 * @date 2025-04-20
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Interface for images to be displayed on the ST7789V
 */

#pragma once

#include <cstdint>
#include <span>

namespace St7789v
{

    /**
     * @brief Interface that represents an image to be displayed on the ST7789V
     * 
     * It can be only a part of the display area.
     */
    class IImageConst
    {
    public:
        virtual ~IImageConst() = default;

        /**
         * @brief Get the width of the image section
         *
         * @return The width of the image section to be displayed
         */
        virtual uint16_t GetWidth() const = 0;

        /**
         * @brief Get the height of the image section
         *
         * @return The height of the image section to be displayed
         */
        virtual uint16_t GetHeight() const = 0;

        /**
         * @brief Get the data of the image section
         *
         * @return The data of the image section
         */
        virtual std::span<const uint8_t> GetData() const = 0;
    };

}  // namespace St7798v
