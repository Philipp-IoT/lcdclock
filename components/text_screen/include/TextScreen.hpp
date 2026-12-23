/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Text screen rendered into an image
 */

#pragma once

#include "st7789/IImage.hpp"

#include "ITextScreen.hpp"

namespace TextScreen
{
    /**
     * @brief Renders white text on a black background
     *
     * Letters are shown in upper case. Supported characters are A-Z, 0-9, space
     * and ".:-+"; all others are left blank.
     */
    class TextScreen : public ITextScreen
    {
    public:
        TextScreen(St7789v::IImage& image) : mImage(image) {}

        /// @copydoc ITextScreen::Generate()
        void Generate(std::span<const std::string_view> lines) override;

        St7789v::IImageConst& GetImage() const { return mImage; }

    private:
        // Fill the image with the background color
        void Clear();

        // Draw one character with its top left corner at the given position
        void DrawCharacter(char character, int xStart, int yStart);

        St7789v::IImage& mImage;
    };
}
