#pragma once

#include "ITransport.hpp"

#include "driver/spi_master.h"
#include "driver/gpio.h"

namespace St7789v
{
    struct GpioConfig
    {
        gpio_num_t miso;
        gpio_num_t mosi;
        gpio_num_t sclk;
        gpio_num_t cs;
        gpio_num_t dc;
        gpio_num_t reset;
        gpio_num_t backlight;
    };

    enum class SpiConfigType
    {
        Unconfigured,
        Read,
        Write,
    };

    class SpiTransport : public ITransport
    {
    public:
        SpiTransport(const GpioConfig &gpioConfig);
        virtual ~SpiTransport() = default;

        void Init();

        void Write(const ITransmissionFrameConst& transmissionFrame) override;
        void Read(const uint8_t command, std::span<uint8_t> data) override;

        SpiConfigType GetSpiConfigType() const;
        void SetSpiConfigType(SpiConfigType configType);

    private:
        SpiConfigType mSpiConfigType{SpiConfigType::Unconfigured};
        GpioConfig mGpioConfig;
        spi_device_handle_t mSpiHandle;

        static constexpr inline uint32_t DMA_TX_CHUNK_SIZE = 1024;
    };
} // namespace St7789v
