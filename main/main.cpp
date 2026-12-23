/*
 * SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "Application.hpp"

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
