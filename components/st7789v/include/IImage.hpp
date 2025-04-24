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

    class IImage
    {
    public:
        virtual ~IImage() = default;

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
        virtual std::span<const uint8_t> GetData() const = 0;
    };

}  // namespace St7798v
