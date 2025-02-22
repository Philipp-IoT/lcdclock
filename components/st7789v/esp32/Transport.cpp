#include "Transport.hpp"
#include "esp_log.h"
#include <rom/ets_sys.h>

static constexpr char TAG[] = "st7789v";

namespace St7789v
{

    SpiTransport::SpiTransport(const GpioConfig &gpioConfig)
        : mGpioConfig(gpioConfig)
    {
    }

    void SpiTransport::Init()
    {
        // GPIO config
        gpio_config_t ioConfig = {};
        ioConfig.pin_bit_mask = (1ULL << mGpioConfig.cs) | (1ULL << mGpioConfig.dc) | (1ULL << mGpioConfig.backlight | (1ULL << mGpioConfig.reset));
        ioConfig.mode = GPIO_MODE_OUTPUT;
        ioConfig.pull_up_en = GPIO_PULLUP_DISABLE;
        gpio_config(&ioConfig);

        // SPI bus config
        spi_bus_config_t busConfig = {};
        busConfig.miso_io_num = -1;
        busConfig.mosi_io_num = mGpioConfig.mosi;
        busConfig.sclk_io_num = mGpioConfig.sclk;
        busConfig.quadwp_io_num = -1;
        busConfig.quadhd_io_num = -1;
        busConfig.max_transfer_sz = 320 * 2 + 8;
        ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &busConfig, SPI_DMA_DISABLED));

        // Reset the display
        gpio_set_level(mGpioConfig.reset, 0);
        vTaskDelay(pdMS_TO_TICKS(100));
        gpio_set_level(mGpioConfig.reset, 1);
        vTaskDelay(pdMS_TO_TICKS(100));

    }

    void SpiTransport::Write(const ITransmissionFrame &transmissionFrame) 
    {
        esp_err_t ret;
        spi_transaction_t spiTransaction{};

        SetSpiConfigType(SpiConfigType::Write);

        spi_device_acquire_bus(mSpiHandle, portMAX_DELAY);

        uint8_t command = transmissionFrame.GetCommand();

        // First send command
        spiTransaction.length = 8;
        spiTransaction.rxlength = 0;
        spiTransaction.tx_buffer = &command;

        gpio_set_level(mGpioConfig.dc, 0);
        ret = spi_device_polling_transmit(mSpiHandle, &spiTransaction);
        gpio_set_level(mGpioConfig.dc, 1);

        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not send command to display!");
        }
        else
        {
            // for(auto it = transmissionFrame.GetData().begin(); it != transmissionFrame.GetData().end(); ++it)
            // {
            //     const auto &byte = *it;

            //     spiTransaction.length = 8;
            //     spiTransaction.rxlength = 0;
            //     spiTransaction.tx_buffer = &byte;

            //     ret = spi_device_polling_transmit(mSpiHandle, &spiTransaction);
            // 
            spiTransaction.rx_buffer = const_cast<uint8_t *>(transmissionFrame.GetData().data());
            spiTransaction.length = transmissionFrame.GetData().size() * 8;
            spiTransaction.flags = 0;

            ret = spi_device_queue_trans(mSpiHandle, &spiTransaction, portMAX_DELAY);

            if (ret != ESP_OK)
            {
                ESP_LOGE(TAG, "Could not queue data to display!");
            }
            spi_transaction_t *rtrans;
            ret = spi_device_get_trans_result(mSpiHandle, &rtrans, portMAX_DELAY);

        }
        spi_device_release_bus(mSpiHandle);

        if (transmissionFrame.HasDelay())
        {
            vTaskDelay(pdMS_TO_TICKS(100));
        }

        vTaskDelay(pdMS_TO_TICKS(0));
    }

    void SpiTransport::Read(const uint8_t command, std::span<uint8_t> data)
    {
        esp_err_t ret = ESP_OK;
        spi_transaction_t spiTransaction{};

        SetSpiConfigType(SpiConfigType::Read);

        spi_device_acquire_bus(mSpiHandle, portMAX_DELAY);

        gpio_set_level(mGpioConfig.dc, 0);

        // First send command
        spiTransaction.length = 8;
        spiTransaction.rxlength = 0;
        spiTransaction.tx_buffer = &command;
        spiTransaction.flags = SPI_TRANS_CS_KEEP_ACTIVE;
        ret = spi_device_polling_transmit(mSpiHandle, &spiTransaction);

        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not send command to display!");
        }
        else
        {
            // Now read data
            spiTransaction.length = 0;
            spiTransaction.rxlength = data.size() * 8;
            spiTransaction.rx_buffer = data.data();
            spiTransaction.tx_buffer = NULL;
            spiTransaction.flags = 0;

            ret = spi_device_polling_transmit(mSpiHandle, &spiTransaction); 

            if (ret != ESP_OK)
            {
                ESP_LOGE(TAG, "Could not read data from display!");
            }
        }

        spi_device_release_bus(mSpiHandle);

        gpio_set_level(mGpioConfig.dc, 0);

    }

    SpiConfigType SpiTransport::GetSpiConfigType() const
    {
        return mSpiConfigType;
    }

    void SpiTransport::SetSpiConfigType(SpiConfigType configType)
    {
        if ((mSpiConfigType != configType) && (configType != SpiConfigType::Unconfigured))
        {
            if (mSpiConfigType != SpiConfigType::Unconfigured)
            {
                ESP_ERROR_CHECK(spi_bus_remove_device(mSpiHandle));
            }

            spi_device_interface_config_t devConfig = {};
            devConfig.clock_speed_hz = 10'000'000;
            devConfig.mode = 0;
            devConfig.spics_io_num = mGpioConfig.cs;
            devConfig.queue_size = 7;
            devConfig.flags = SPI_DEVICE_HALFDUPLEX | SPI_DEVICE_3WIRE;
            devConfig.address_bits = 0;
            devConfig.command_bits = 0;
            
            if(configType == SpiConfigType::Read)
            {
                // For reading, a 3 wire half-duplex SPI device is needed
                // In esp-idf, this does not support DMA transmission,
                // which is fine for reading, as only small amounts of data
                // are read (i.e., the ID of the display)

                devConfig.flags = SPI_DEVICE_HALFDUPLEX | SPI_DEVICE_3WIRE;
            }
            else if(configType == SpiConfigType::Write)
            {
                // Disable the 2 wire half-duplex mode. As only MOSI is set in the driver,
                // no data is sampled in from device, which is fine for writing.
                devConfig.flags = 0;
            }

            ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &devConfig, &mSpiHandle));

            mSpiConfigType = configType;
        }
    }

} // namespace St7789v