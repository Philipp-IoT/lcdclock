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

        ioConfig = {};
        ioConfig.pin_bit_mask = (1ULL << mGpioConfig.mosi) | (1ULL << mGpioConfig.sclk);
        ioConfig.mode = GPIO_MODE_OUTPUT;
        ioConfig.pull_up_en = GPIO_PULLUP_DISABLE;
        gpio_config(&ioConfig);

        // SPI config
        spi_bus_config_t busConfig = {};
        busConfig.miso_io_num = -1;
        busConfig.mosi_io_num = mGpioConfig.mosi;
        busConfig.sclk_io_num = mGpioConfig.sclk;
        busConfig.quadwp_io_num = -1;
        busConfig.quadhd_io_num = -1;
        busConfig.max_transfer_sz = 320 * 2 + 8;

        spi_device_interface_config_t devConfig = {};
        devConfig.clock_speed_hz = 10'000;//20'000'000;
        devConfig.mode = 0;
        devConfig.spics_io_num = mGpioConfig.cs;
        devConfig.queue_size = 7;
        devConfig.flags = SPI_DEVICE_HALFDUPLEX | SPI_DEVICE_3WIRE;
        //devConfig.flags = SPI_DEVICE_HALFDUPLEX | SPI_DEVICE_3WIRE;

        //ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &busConfig, SPI_DMA_DISABLED));
        //ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &devConfig, &mSpiHandle));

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
        //esp_err_t ret = ESP_OK;
        // spi_transaction_t spiTransaction{};

        // spi_device_acquire_bus(mSpiHandle, portMAX_DELAY);

        // gpio_set_level(mGpioConfig.dc, 0);

        // // First send command
        // spiTransaction.length = 8;
        // spiTransaction.rxlength = 0;
        // spiTransaction.tx_buffer = &command;
        // spiTransaction.flags = SPI_TRANS_CS_KEEP_ACTIVE;
        // ret = spi_device_polling_transmit(mSpiHandle, &spiTransaction);

        // if (ret != ESP_OK)
        // {
        //     ESP_LOGE(TAG, "Could not send command to display!");
        // }
        // else
        // {
        //     // Now read data
        //     spiTransaction.length = 0;
        //     spiTransaction.rxlength = data.size() * 8;
        //     spiTransaction.rx_buffer = data.data();
        //     spiTransaction.tx_buffer = 0;
        //     spiTransaction.flags = 0;

        //     ret = spi_device_polling_transmit(mSpiHandle, &spiTransaction); 

        //     if (ret != ESP_OK)
        //     {
        //         ESP_LOGE(TAG, "Could not read data from display!");
        //     }
        // }

        // spi_device_release_bus(mSpiHandle);

        // gpio_set_level(mGpioConfig.dc, 0);

        // Now we are gonna bit bang it!
        
        // Configure MOSI as output pin
        gpio_config_t ioConfig = {};
        ioConfig.pin_bit_mask = (1ULL << mGpioConfig.mosi);
        ioConfig.mode = GPIO_MODE_OUTPUT;
        ioConfig.pull_up_en = GPIO_PULLUP_DISABLE;
        gpio_config(&ioConfig);

        // Set CS and DC to low
        gpio_set_level(mGpioConfig.cs, 0);
        gpio_set_level(mGpioConfig.dc, 0);

        // Send command
        for (int i = 0; i < 8; ++i)
        {
            gpio_set_level(mGpioConfig.mosi, (command >> (7 - i)) & 1);
            // Delay without scheduling 500 us
            ets_delay_us(500);
            gpio_set_level(mGpioConfig.sclk, 1);
            ets_delay_us(500);
            gpio_set_level(mGpioConfig.sclk, 0);
        }

        // Configure MOSI as output pin
        ioConfig = {};
        ioConfig.pin_bit_mask = (1ULL << mGpioConfig.mosi);
        ioConfig.mode = GPIO_MODE_INPUT;
        ioConfig.pull_up_en = GPIO_PULLUP_DISABLE;
        gpio_config(&ioConfig);

        ets_delay_us(1000);
        
        // Read in data
        for (int i = 0; i < data.size(); ++i)
        {
            uint8_t byte = 0;
            for (int j = 0; j < 8; ++j)
            {
                byte |= gpio_get_level(mGpioConfig.mosi) << (7 - j);
                gpio_set_level(mGpioConfig.sclk, 1);
                ets_delay_us(500); 
                gpio_set_level(mGpioConfig.sclk, 0);
                ets_delay_us(500);
            }
            data[i] = byte;
        }

        // Set CS to high
        gpio_set_level(mGpioConfig.cs, 1);

        //return ret;
    }

} // namespace St7789v