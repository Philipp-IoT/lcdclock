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
    // Start the application task
    Application::Application::GetInstance().StartTask();

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
