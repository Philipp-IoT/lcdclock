/**
 * @file 
 * @date 2025-01-26
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief Definitions of the NeoPixel driver using RMT peripheral for ESP32.
 */

#pragma once

#include <cstdint>
#include "Color.hpp"
#include "PixelData.hpp"
#include "driver/rmt_tx.h"
#include "soc/gpio_num.h"
#include "stdint.h"

namespace components::StatusLed
{

    /// Abstraction of a single NeoPixel LED
    class NeoPixel
    {
    public:
        /// @brief Creates a new NeoPixel object and sets the color to black
        /// @param gpioPin Pin the NeoPixel is connected to
        NeoPixel(uint8_t gpioPin);

        /**
         * @brief Set the color of the LED
         * 
         * @param color Color to set the LED to
         * @return  True if the driver is ready to accept a new color, false if the driver is still busy
         */
        bool SetColor(const PixelData &color);

    private:
        /// The resolution of the LED strip timer (default: 10MHz)
        static inline constexpr uint32_t RESOLUTION{10000000u};

        /// The symbol representing a zero bit
        static inline constexpr rmt_symbol_word_t SYMBOL_ZERO = {
            {
                .duration0 = static_cast<uint16_t>(0.3 * RESOLUTION / 1'000'000u),
                .level0 = 1,
                .duration1 = static_cast<uint16_t>(0.9 * RESOLUTION / 1'000'000u),
                .level1 = 0,
            }};

        /// The symbol representing a one bit
        static inline constexpr rmt_symbol_word_t SYMBOL_ONE = {
            {
                .duration0 = static_cast<uint16_t>(0.6 * RESOLUTION / 1'000'000u),
                .level0 = 1,
                .duration1 = static_cast<uint16_t>(0.4 * RESOLUTION / 1'000'000u),
                .level1 = 0,
            }};

        /// The symbol representing a reset
        static inline constexpr rmt_symbol_word_t SYMBOL_RESET = {
            {
                .duration0 = static_cast<uint16_t>(RESOLUTION / 1000000 * 50 / 2),
                .level0 = 1,
                .duration1 = static_cast<uint16_t>(RESOLUTION / 1000000 * 50 / 2),
                .level1 = 0,
            }};

        /// The transmit configuration for the RMT peripheral
        static inline constexpr rmt_transmit_config_t mTxConfig = {
            .loop_count = 0,
        };

        /// The transmit channel configuration for the RMT peripheral
        const rmt_tx_channel_config_t mTxChannelConfig = {
            .gpio_num = GPIO_NUM_8,
            .clk_src = RMT_CLK_SRC_DEFAULT,  // select source clock
            .resolution_hz = RESOLUTION,     // set signal resolution,
            .mem_block_symbols =
                64,                 // increase the block size can make the LED less flickering
            .trans_queue_depth = 4  // set the number of transactions that can be
                                    // pending in the background
        };

        /// Callback function that is called from the ESP-IDF RMT driver to encode the data
        size_t EncoderCallback(const void* data, size_t data_size, size_t symbols_written, size_t symbols_free, rmt_symbol_word_t* symbols, bool* done, void* arg);

        /// The GPIO pin the LED strip is connected to
        const uint8_t mGpioPin;

        /// The transmit configuration for the RMT peripheral
        const rmt_simple_encoder_config_t mSimplEncoderCfg;

        /// The RMT channel handle
        rmt_channel_handle_t mLedChannel = NULL;

        /// The RMT encoder handle
        rmt_encoder_handle_t mSimpleEncoder = NULL;

        /// The color of the LED
        PixelData mColor{BLACK};

        /// True, if the RMT channel is busy
        bool mIsBusy{false};

        /// The tag for the ESP log
        static constexpr char TAG[] = "NeoPixel";
    };

}
