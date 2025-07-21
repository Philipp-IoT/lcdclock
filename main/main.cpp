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
// #include "st7789/Transport.hpp"
// #include "st7789/displays/Display1_14A.hpp"
// #include "st7789/Display.hpp"
// #include "st7789/ImageStatic.hpp"

static const char *TAG = "example";

#include <array>
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <memory>

#include "eight.hpp"

#include "img_0.hpp"
#include "img_1.hpp"
#include "img_2.hpp"
#include "img_3.hpp"
#include "img_4.hpp"
#include "img_5.hpp"
#include "img_6.hpp"
#include "img_7.hpp"
#include "img_8.hpp"
#include "img_9.hpp"

#include "wifi_provisioning.hpp"

#include "qr_screen.hpp"

#include "application.hpp"

using namespace components::StatusLed;
using namespace St7789v;
using namespace St7789v::Esp32;
using namespace QrScreen;
using namespace Application;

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

    // static constexpr auto sDisplayConfig = Dispay1_14A::DisplayConfig{};

    // static EspLogging sLogging{};

    // static SpiTransport sTransport{{.mosi = GPIO_NUM_2,
    //                                 .sclk = GPIO_NUM_0,
    //                                 .cs = GPIO_NUM_5,
    //                                 .dc = GPIO_NUM_3,
    //                                 .reset = GPIO_NUM_1,
    //                                 .backlight = GPIO_NUM_4}};

    // static Display sDisplay{sTransport, sDisplayConfig, sLogging};

    // sTransport.Init();
    // sDisplay.Init();
    // vTaskDelay(pdMS_TO_TICKS(1000));

    // class TestImage : public IImageConst
    // {
    // public:
    //     TestImage(uint32_t width, uint32_t height, std::span<const uint8_t> data)
    //         : mWidth(width), mHeight(height), mData(data) {}

    //     uint16_t GetWidth() const override { return mWidth; }
    //     uint16_t GetHeight() const override { return mHeight; }
    //     std::span<const uint8_t> GetData() const override { return mData; }
    //     private:
    //     const uint32_t mWidth;
    //     const uint32_t mHeight;
    //     std::span<const uint8_t> mData;
    // };
    // TestImage image(image_width, image_height, image_data);

    // std::vector<uint8_t> blackScreenData;
    // blackScreenData.resize(image_width * image_height * 2, 0x00);
    // TestImage blackScreen(image_width, image_height, blackScreenData);

    // sDisplay.WriteImage(blackScreen, 0, 0);


    // std::array<std::reference_wrapper<const IImageConst>, 10> imageList = {
    // std::cref(sLcdDigit0), std::cref(sLcdDigit1), std::cref(sLcdDigit2),
    // std::cref(sLcdDigit3), std::cref(sLcdDigit4), std::cref(sLcdDigit5),
    // std::cref(sLcdDigit6), std::cref(sLcdDigit7), std::cref(sLcdDigit8),
    // std::cref(sLcdDigit9)};

    // while(1)
    // {

    //     for (const auto& image : imageList)
    //     {
    //         sDisplay.WriteImage(image, 0, 0);
    //         vTaskDelay(pdMS_TO_TICKS(1000));
    //     }

    // }

   

    

    // std::array<std::reference_wrapper<const IImageConst>, 10> imageList = {
    //     std::cref(sLcdDigit0), std::cref(sLcdDigit1), std::cref(sLcdDigit2),
    //     std::cref(sLcdDigit3), std::cref(sLcdDigit4), std::cref(sLcdDigit5),
    //     std::cref(sLcdDigit6), std::cref(sLcdDigit7), std::cref(sLcdDigit8),
    //     std::cref(sLcdDigit9)};

    //wifi_start_provisioning_task();
    // auto& wifiManager = wifi::provisioning::Manager::GetInstance();
    // wifiManager.StartTask(true);

    //vTaskDelay(pdMS_TO_TICKS(1000));

    // std::string qrCodeString = wifiManager.GetQrCodeString();
    // static St7789v::ImageStatic<sDisplayConfig.GetWidth(), sDisplayConfig.GetHeight()> qrCodeImage;

    // ESP_LOGI(TAG, "QR code string: %s", qrCodeString.data());
    // QrScreen::QrScreen qrScreen(qrCodeImage);

    // qrScreen.Generate(qrCodeString);
 
    // IImageConst& qrImage = qrScreen.GetImage();
    // sDisplay.WriteImage(qrImage, 0, 0);

    // Start the application task

    Application::Application::GetInstance().StartTask();

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }    


    //wifi_provisioning_init();

    // while(1)
    // {

    //     for (const auto& image : imageList)
    //     {
    //         sDisplay.WriteImage(image, 0, 0);
    //         vTaskDelay(pdMS_TO_TICKS(1000));
    //     }

    // }
}
