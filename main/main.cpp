/*
 * SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "NeoPixel.hpp"
#include "st7789/Transport.hpp"
#include "st7789/displays/Display1_14A.hpp"
#include "st7789/Display.hpp"

static const char *TAG = "example";

#include <array>
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <memory>

#include "eight.hpp"

using namespace components::StatusLed;
using namespace St7789v;
using namespace St7789v::Esp32;


extern "C" void app_main(void)
{
    //static StatusLed sStatusLed {8};

    class EspLogging : public ILogging
    {
    public:
        void Log(Level level, const char* tag, const char* format, ...) const override
        {
            va_list args;
            va_start(args, format);
            switch (level)
            {
                case Level::Debug:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_DEBUG, tag, LOG_COLOR_D "D (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_DEBUG, tag, format, args);
                    esp_log_write(ESP_LOG_DEBUG, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Info:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_INFO, tag, LOG_COLOR_I "I (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_INFO, tag, format, args);
                    esp_log_write(ESP_LOG_INFO, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Warning:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_WARN, tag, LOG_COLOR_W "W (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_WARN, tag, format, args);
                    esp_log_write(ESP_LOG_WARN, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Error:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_COLOR_E "E (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_ERROR, tag, format, args);
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Critical:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_COLOR_E "E (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_ERROR, tag, format, args);
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_RESET_COLOR "\n");
                    break;
            }
            va_end(args);
        }
    };

    std::unique_ptr<NeoPixel> sStatusLed = std::make_unique<NeoPixel>(GPIO_NUM_8);

    static constexpr auto sDisplayConfig = Dispay1_14A::DisplayConfig{};

    static EspLogging sLogging{};

    static SpiTransport sTransport{{.mosi = GPIO_NUM_4,
                                    .sclk = GPIO_NUM_5,
                                    .cs = GPIO_NUM_1,
                                    .dc = GPIO_NUM_2,
                                    .reset = GPIO_NUM_3,
                                    .backlight = GPIO_NUM_0}};

    static Display sDisplay{sTransport, sDisplayConfig, sLogging};


    sTransport.Init();
    sDisplay.Init();
    
    static constexpr uint16_t width = 240;
    static constexpr uint16_t height = 135;

    static constexpr uint16_t xOffset = 40;
    static constexpr uint16_t yOffset = 53;

    uint8_t x0High = xOffset >> 8;
    uint8_t x0Low = xOffset & 0xFF;

    uint8_t y0High = yOffset >> 8;
    uint8_t y0Low = yOffset & 0xFF;

    uint8_t x1High = (xOffset + width - 1) >> 8;
    uint8_t x1Low = (xOffset + width - 1) & 0xFF;

    uint8_t y1High = (yOffset + height - 1) >> 8;
    uint8_t y1Low = (yOffset + height - 1) & 0xFF;

    static const uint8_t colData[] = {x0High, x0Low, x1High, x1Low};
    static TransmissionFrameConst colFrame{0x2a, std::span<const uint8_t>(colData)};

    static const uint8_t pageData[] = {y0High, y0Low, y1High, y1Low};
    static TransmissionFrameConst pageFrame{0x2b, std::span<const uint8_t>(pageData)};

    const uint16_t randomColor = std::rand() % 0xFFFF;
    
    static std::array<uint8_t, width*height*2> data = {};
    // std::transform(data.begin(), data.end(), data.begin(), [n = 0, &randomColor](uint8_t) mutable {
    //     return (n++ % 2 == 0) ? (randomColor & 0xFF) : randomColor >> 8;
    // });
    // Set data sequentially to 0x1234

    uint16_t color_index = 0;

    auto chunkSize = data.size()/3;

    for (size_t i = 0; i < chunkSize; i += 2)
    {
        // data[i] = color_index & 0xFF;
        // data[i + 1] = color_index >> 8;
        data[i] = 0xF8;
        data[i + 1] = 0x00;
        color_index+=64;
    }
    for (size_t i = chunkSize; i < 2*chunkSize; i += 2)
    {
        // data[i] = color_index & 0xFF;
        // data[i + 1] = color_index >> 8;
        data[i] = 0x07;
        data[i + 1] = 0xE0;
        color_index+=64;
    }
    for (size_t i = 2*chunkSize; i < 3*chunkSize; i += 2)
    {
        // data[i] = color_index & 0xFF;
        // data[i + 1] = color_index >> 8;
        data[i] = 0x00;
        data[i + 1] = 0x1F;
        color_index+=64;
    }
    static TransmissionFrameConst dataFrame{0x2c, std::span<const uint8_t>(image_data)};

    std::array<uint8_t, 1> idData = {0};
    TransmissionFrame idFrame{0xDA, std::span<uint8_t>(idData)};
    sTransport.Read(idFrame);
    ESP_LOGI(TAG, "Display ID: %02X", idData[0]);

    std::array<uint8_t, 4> idDataLong = {0};
    TransmissionFrame idFrameLong{0x04, std::span<uint8_t>(idDataLong)};
    sTransport.Read(idFrameLong);
    ESP_LOGI(TAG, "Display ID: %02X %02X %02X %02X", idDataLong[0], idDataLong[1], idDataLong[2], idDataLong[3]);

    vTaskDelay(pdMS_TO_TICKS(100));

    // sTransport.Write(colFrame);
    // sTransport.Write(pageFrame);
    // sTransport.Write(dataFrame);

    class TestImage : public IImage
    {
    public:
        TestImage(uint32_t width, uint32_t height, std::span<const uint8_t> data)
            : mWidth(width), mHeight(height), mData(data) {}

        uint32_t GetWidth() const override { return mWidth; }
        uint32_t GetHeight() const override { return mHeight; }
        std::span<const uint8_t> GetData() const override { return mData; }
        private:
        const uint32_t mWidth;
        const uint32_t mHeight;
        std::span<const uint8_t> mData;
    };
    TestImage image(image_width, image_height, image_data);
    sDisplay.WriteImage(image, 0, 0);

    while(1)
    {

        vTaskDelay(pdMS_TO_TICKS(500));

    }
}
