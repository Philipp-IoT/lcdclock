#pragma once

#include "PixelData.hpp"

namespace components::StatusLed
{

    static constexpr PixelData RED(0, 0, 255);
    static constexpr PixelData GREEN(255, 0, 0);
    static constexpr PixelData BLUE(0, 255, 0);
    static constexpr PixelData YELLOW(255, 0, 255);
    static constexpr PixelData CYAN(255, 255, 0);
    static constexpr PixelData MAGENTA(0, 255, 255);
    static constexpr PixelData WHITE(255, 255, 255);
    static constexpr PixelData BLACK(0, 0, 0);

    static constexpr PixelData DIM(const PixelData &color, float factor)
    {
        return PixelData(color.getRed() * factor, color.getGreen() * factor, color.getBlue() * factor);
    }

} // namespace components::StatusLed
