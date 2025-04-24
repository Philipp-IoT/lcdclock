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
    class IImage
    {
    public:
        virtual ~IImage() = default;

        /**
         * @brief Get the width of the image section
         *
         * @return uint32_t The width of the image section to be displayed
         */
        virtual uint32_t GetWidth() const = 0;

        /**
         * @brief Get the height of the image section
         *
         * @return uint32_t The height of the image section to be displayed
         */
        virtual uint32_t GetHeight() const = 0;

        /**
         * @brief Get the data of the image section
         *
         * @return std::span<const uint8_t> The data of the image section
         */
        virtual std::span<const uint8_t> GetData() const = 0;
    };

}  // namespace St7798v
