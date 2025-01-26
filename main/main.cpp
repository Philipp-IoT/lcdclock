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

#include <memory>

static const char *TAG = "example";

using namespace components::StatusLed;


extern "C" void app_main(void)
{
    //static StatusLed sStatusLed {8};

    std::unique_ptr<NeoPixel> sStatusLed = std::make_unique<NeoPixel>(GPIO_NUM_8);

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
