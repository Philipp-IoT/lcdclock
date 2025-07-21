#include "st7789/SpiBus.hpp"

namespace St7789v::Esp32
{

    void SpiBus::Init()
    {
        // GPIO config
        gpio_config_t ioConfig = {};
        ioConfig.pin_bit_mask = (1ULL << mSpiBusConfig.dc) | (1ULL << mSpiBusConfig.backlight) | (1ULL << mSpiBusConfig.reset);
        ioConfig.mode = GPIO_MODE_OUTPUT;
        ioConfig.pull_up_en = GPIO_PULLUP_DISABLE;
        gpio_config(&ioConfig);

        // SPI bus config
        spi_bus_config_t busConfig = {};
        busConfig.miso_io_num = -1; // No MISO pin used
        busConfig.mosi_io_num = mSpiBusConfig.mosi;
        busConfig.sclk_io_num = mSpiBusConfig.sclk;
        busConfig.quadwp_io_num = -1; // No quad write pin used
        busConfig.quadhd_io_num = -1; // No quad read pin used
        busConfig.max_transfer_sz = 0; // Use default transfer size
        ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &busConfig, SPI_DMA_CH_AUTO));

        // Set backlight to high
        gpio_set_level(mSpiBusConfig.backlight, 1);

        // Reset the display
        gpio_set_level(mSpiBusConfig.reset, 0);
        vTaskDelay(pdMS_TO_TICKS(100));
        gpio_set_level(mSpiBusConfig.reset, 1);
        vTaskDelay(pdMS_TO_TICKS(100));
    }

} // namespace St7789v::Esp32
