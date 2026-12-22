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

    // Start the application task
    Application::Application::GetInstance().StartTask();

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
