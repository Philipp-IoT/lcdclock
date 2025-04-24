/**
 * @file 
 * @date 2025-03-30
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief Utilities for the ST7789V display driver
 */
#pragma once

#include "ITransport.hpp"

namespace St7789v
{
    /**
     * @brief Get a transmission frame for the Set Page Address command
     * @tparam Y0 Starting page address
     * @tparam Y1 Ending page address
     * @return TransmissionFrameStatic object for the command
     */
    template<uint16_t Y0, uint16_t Y1>
    static constexpr auto GetSetPageAddressCommand()
    {
        constexpr uint8_t y0High = static_cast<uint8_t>(Y0 >> 8);
        constexpr uint8_t y0Low = static_cast<uint8_t>(Y0 & 0xFF);
        constexpr uint8_t y1High = static_cast<uint8_t>(Y1 >> 8);
        constexpr uint8_t y1Low = static_cast<uint8_t>(Y1 & 0xFF);
        
        return TransmissionFrameStatic<0x2B, false, y0High, y0Low, y1High, y1Low>{};
    }

    /**
     * @brief Get a transmission frame for the Set Column Address command
     * @tparam X0 Starting column address
     * @tparam X1 Ending column address
     * @return TransmissionFrameStatic object for the command
     */
    template<uint16_t X0, uint16_t X1>
    static constexpr auto GetSetColumnAddressCommand()
    {
        constexpr uint8_t x0High = static_cast<uint8_t>(X0 >> 8);
        constexpr uint8_t x0Low = static_cast<uint8_t>(X0 & 0xFF);
        constexpr uint8_t x1High = static_cast<uint8_t>(X1 >> 8);
        constexpr uint8_t x1Low = static_cast<uint8_t>(X1 & 0xFF);
        
        return TransmissionFrameStatic<0x2A, false, x0High, x0Low, x1High, x1Low>{};
    }

}  // namespace St7789v
