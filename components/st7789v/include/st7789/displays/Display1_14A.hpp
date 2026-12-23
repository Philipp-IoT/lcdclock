/**
 * @file 
 * @date 2025-03-02
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief Display configuration for 1.14 inch display of type A
 */
#pragma once

#include "st7789/ITransport.hpp"
#include "st7789/IDisplayConfig.hpp"

namespace {
    using St7789v::TransmissionFrameStatic;

    inline constexpr TransmissionFrameStatic<0x36, false, 0x70> cmd1{}; 
    inline constexpr TransmissionFrameStatic<0x3A, false, 0x05> cmd2{}; 
    inline constexpr TransmissionFrameStatic<0xB2, false, 0x0C, 0x0C, 0x00, 0x33, 0x33> cmd3{};
    inline constexpr TransmissionFrameStatic<0xB7, false, 0x35> cmd4{};
    inline constexpr TransmissionFrameStatic<0xBB, false, 0x19> cmd5{};
    inline constexpr TransmissionFrameStatic<0xC0, false, 0x2C> cmd6{};
    inline constexpr TransmissionFrameStatic<0xC2, false, 0x01> cmd7{};
    inline constexpr TransmissionFrameStatic<0xC3, false, 0x12> cmd8{};
    inline constexpr TransmissionFrameStatic<0xC4, false, 0x20> cmd9{};
    inline constexpr TransmissionFrameStatic<0xC6, false, 0x0F> cmd10{};
    inline constexpr TransmissionFrameStatic<0xD0, false, 0xA4, 0xA1> cmd11{};
    inline constexpr TransmissionFrameStatic<0xE0, false, 0xD0, 0x04, 0x0D, 0x11, 0x13, 0x2B, 0x3F, 0x54, 0x4C, 0x18, 0x0D, 0x0B, 0x1F, 0x23> cmd12{};
    inline constexpr TransmissionFrameStatic<0xE1, false, 0xD0, 0x04, 0x0C, 0x11, 0x13, 0x2c, 0x3f, 0x44, 0x51, 0x2f, 0x1f, 0x1f, 0x20, 0x23> cmd13{};
    inline constexpr TransmissionFrameStatic<0x21, true> cmd14{};
    inline constexpr TransmissionFrameStatic<0x11, true> cmd15{};  // Sleep Out
    inline constexpr TransmissionFrameStatic<0x29, true> cmd16{};  // Display On
}

namespace St7789v::Display1_14A
{
    class DisplayConfig : public IDisplayConfig
    {
    public:
        /// @copydoc IDisplayConfig::GetWidth()
        constexpr uint32_t GetWidth() const override { return sWidth; }

        /// @copydoc IDisplayConfig::GetHeight()
        constexpr uint32_t GetHeight() const override { return sHeight; }

        /// @copydoc IDisplayConfig::GetOffsetX()
        constexpr uint32_t GetOffsetX() const override { return sOffsetX; }

        /// @copydoc IDisplayConfig::GetOffsetY()
        constexpr uint32_t GetOffsetY() const override { return sOffsetY; }

        /// @copydoc IDisplayConfig::GetInitializationSequence()
        constexpr CommandSequenceSpan GetInitializationSequence() const override
        {
            return sInitializationSequence;
        }

    private:
        static constexpr uint32_t sWidth = 240;
        static constexpr uint32_t sHeight = 135;
        static constexpr uint32_t sOffsetX = 40;
        static constexpr uint32_t sOffsetY = 53;

        static inline constexpr auto sInitializationSequence = MakeCommandSequence(
            cmd1, cmd2, cmd3, cmd4, cmd5, cmd6, cmd7, cmd8, cmd9, cmd10, cmd11, cmd12, cmd13, cmd14, cmd15, cmd16
        );
    };

} // namespace St7789v::Display1_14A
