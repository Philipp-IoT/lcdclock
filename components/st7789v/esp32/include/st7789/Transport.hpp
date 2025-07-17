/**
 * @file
 * @date 2025-03-02
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief SPI transmission layer implementation for the ESP-IDF (ESP32)
 */
#pragma once

#include "st7789/ITransport.hpp"

#include "driver/gpio.h"
#include "driver/spi_master.h"

namespace St7789v::Esp32
{

    /**
     * @brief In ESP32, different SPI configurations are needed for reading and writing
     *        This enum is used to keep track of the current configuration.
     */
    enum class SpiConfigType
    {
        Unconfigured,  ///< No configuration set (initial state)
        Read,          ///< Configuration for reading is active
        Write,         ///< Configuration for writing is active
    };

    /// GPIO configuration for the display
    struct GpioConfig
    {
        gpio_num_t mosi;       ///< MOSI / SDA
        gpio_num_t sclk;       ///< SCLK / SCL
        gpio_num_t cs;         ///< Chip Select
        gpio_num_t dc;         ///< Data/Command pin
        gpio_num_t reset;      ///< Reset pin
        gpio_num_t backlight;  ///< Backlight pin
        spi_device_handle_t spiHandle;
        SpiConfigType spiConfigType{SpiConfigType::Unconfigured};
    };

    /**
     * @brief SPI transport layer for the ST7789V display driver
     */
    class SpiTransport : public ITransport
    {
    public:
        /**
         * @brief Construct a new Spi Transport object
         *
         * @param gpioConfig GPIO configuration for the display
         */
        SpiTransport(const GpioConfig& gpioConfig);

        virtual ~SpiTransport() = default;

        /// Initialize the transport layer
        void Init();

        /// @copydoc ITransport::Write()
        void Write(const ITransmissionFrameConst& transmissionFrame) override;

        /// @copydoc ITransport::Read()
        void Read(ITransmissionFrame& data) override;

    private:
        // Get the current SPI configuration type
        SpiConfigType GetSpiConfigType() const;

        // Set the SPI configuration type
        void SetSpiConfigType(SpiConfigType configType);
 
        GpioConfig mGpioConfig;
        
        // DMA chunk size for transmission
        static constexpr inline uint32_t DMA_TX_CHUNK_SIZE = 4092; // 4092 bytes is the maximum size for a single DMA transfer
    };
}
