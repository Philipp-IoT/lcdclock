/**
 * @file
 * @date 2025-07-19
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief SPI bus implementation for the ST7789V display driver
 */
#pragma once

#include "st7789/ITransport.hpp"
#include "st7789/SpiBus.hpp"

#include "driver/gpio.h"
#include "driver/spi_master.h"

namespace St7789v::Esp32
{

    enum class SpiConfigType
    {
        Unconfigured,  ///< No configuration set (initial state)
        Read,          ///< Configuration for reading is active
        Write,         ///< Configuration for writing is active
    };

    /**
     * @brief SPI transport layer for the ST7789V display driver
     */
    class SpiTransport : public ITransport
    {
    public:

        SpiTransport(SpiBus& SpiBus, gpio_num_t cs) : mSpiBus(SpiBus), mCs(cs) {}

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

        spi_device_handle_t mSpiHandle;
        SpiConfigType mSpiConfigType{SpiConfigType::Unconfigured};
 
        SpiBus& mSpiBus;  ///< SPI bus configuration
        const gpio_num_t mCs;  ///< Chip Select pin
    };
}
