/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Interface for a screen with lines of text
 */

#pragma once

#include <span>
#include <string_view>

namespace TextScreen
{
    /// Interface for rendering lines of text
    class ITextScreen
    {
    public:
        virtual ~ITextScreen() = default;

        /**
         * @brief Replace the screen content with the given lines, does not write to a display
         *
         * @param lines Text lines from top to bottom, text outside the screen is clipped
         */
        virtual void Generate(std::span<const std::string_view> lines) = 0;
    };
}
