/**
 * @file
 * @date 2025-07-19
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief SPI bus implementation for the ST7789V display driver
 */
#pragma once

#include "st7789/ITransport.hpp"

#include "driver/gpio.h"
#include "driver/spi_master.h"

namespace St7789v::Esp32
{


    /// GPIO configuration for the display
    struct SpiBusConfig
    {
        gpio_num_t mosi;       ///< MOSI / SDA
        gpio_num_t sclk;       ///< SCLK / SCL
        gpio_num_t dc;         ///< Data/Command pin
        gpio_num_t reset;      ///< Reset pin
        gpio_num_t backlight;  ///< Backlight pin
    };


    /**
     * @brief SPI transport layer for the ST7789V display driver
     */
    class SpiBus
    {
    public:

        SpiBus(const SpiBusConfig& spiBusConfig)
            : mSpiBusConfig(spiBusConfig) {}

        virtual ~SpiBus() = default;

        /// Initialize the transport layer
        void Init();

        /// Get the DC pin for GPIO operations
        gpio_num_t GetDcPin() const { return mSpiBusConfig.dc; }

    private:
 
        const SpiBusConfig mSpiBusConfig;  ///< SPI bus configuration
    };
}
