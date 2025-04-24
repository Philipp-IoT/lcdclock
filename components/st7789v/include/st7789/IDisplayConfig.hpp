/**
 * @file 
 * @date 2025-03-20
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief Display configuration interface for ST7789V display driver
 */
#pragma once

#include "ITransport.hpp"

namespace St7789v
{
    class IDisplayConfig
    {
    public:
        virtual constexpr ~IDisplayConfig() = default;

        /**
         * @brief Get the width of the display
         *
         * @return uint32_t The width of the display
         */
        virtual constexpr uint32_t GetWidth() const = 0;

        /**
         * @brief Get the height of the display
         *
         * @return uint32_t The height of the display
         */
        virtual constexpr uint32_t GetHeight() const = 0;

        /**
         * @brief Get the x offset of the display
         *
         * @return uint32_t The x offset of the display
         */
        virtual constexpr uint32_t GetOffsetX() const = 0;

        /**
         * @brief Get the y offset of the display
         *
         * @return uint32_t The y offset of the display
         */
        virtual constexpr uint32_t GetOffsetY() const = 0;

        /**
         * @brief Get the Initialization Sequence object
         * 
         * @return CommandSequenceSpan 
         */
        virtual constexpr CommandSequenceSpan GetInitializationSequence() const = 0;
    };

} // namespace St7789v
