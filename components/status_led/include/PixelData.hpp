#pragma once

#include <cstdint>

namespace components::StatusLed {

    class PixelData
    {
    public:
        constexpr PixelData(uint8_t green, uint8_t blue, uint8_t red): mGreen(green), mBlue(blue), mRed(red) {}
        constexpr PixelData() : mGreen(0), mBlue(0), mRed(0) {};
        constexpr PixelData(const PixelData&) = default;
        constexpr PixelData& operator=(const PixelData& other) {
            return *this;
        }

        constexpr uint8_t getRed() const { return mRed; };
        constexpr uint8_t getGreen() const { return mGreen; };
        constexpr uint8_t getBlue() const { return mBlue; };
        
    private:
        const uint8_t mGreen;
        const uint8_t mBlue;
        const uint8_t mRed;
    };
}
