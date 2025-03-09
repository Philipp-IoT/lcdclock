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


#include "Transport.hpp"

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

namespace{

    inline constexpr TransmissionFrameStatic<0x36, false, 0x70> cmd1{}; 
    inline constexpr TransmissionFrameStatic<0x3A, false, 0x05> cmd2{}; 
    inline constexpr TransmissionFrameStatic<0xB2, false, 0x0C, 0x0C, 0x00, 0x33, 0x33> cmd3{};
    inline constexpr TransmissionFrameStatic<0xB7, false, 0x35> cmd4{};
    inline constexpr TransmissionFrameStatic<0xBB, false, 0x19> cmd5{};
    inline constexpr TransmissionFrameStatic<0xC0, false, 0x2C> cmd6{};
    inline constexpr TransmissionFrameStatic<0xC2, false, 0x01> cmd7{};
    inline constexpr TransmissionFrameStatic<0xC3, false, 0x12> cmd8{};
    inline constexpr TransmissionFrameStatic<0xC4, false, 0x20> cmd9{};
    inline constexpr TransmissionFrameStatic<0xC6, false, 0x0F> cmd10{};
    inline constexpr TransmissionFrameStatic<0xD0, false, 0xA4, 0xA1> cmd11{};
    inline constexpr TransmissionFrameStatic<0xE0, false, 0xD0, 0x04, 0x0D, 0x11, 0x13, 0x2B, 0x3F, 0x54, 0x4C, 0x18, 0x0D, 0x0B, 0x1F, 0x23> cmd12{};
    inline constexpr TransmissionFrameStatic<0xE1, false, 0xD0, 0x04, 0x0C, 0x11, 0x13, 0x2c, 0x3f, 0x44, 0x51, 0x2f, 0x1f, 0x1f, 0x20, 0x23> cmd13{};
    inline constexpr TransmissionFrameStatic<0x21, true> cmd14{};
    inline constexpr TransmissionFrameStatic<0x11, true> cmd15{};  // Sleep Out
    inline constexpr TransmissionFrameStatic<0x29, true> cmd16{};  // Display On

    inline constexpr auto commandSequence = MakeCommandSequence(
        cmd1, cmd2, cmd3, cmd4, cmd5, cmd6, cmd7, cmd8, cmd9, cmd10, cmd11, cmd12, cmd13, cmd14, cmd15, cmd16
    );

}

extern "C" void app_main(void)
{
    //static StatusLed sStatusLed {8};

    std::unique_ptr<NeoPixel> sStatusLed = std::make_unique<NeoPixel>(GPIO_NUM_8);

    static SpiTransport sTransport{{.mosi = GPIO_NUM_4,
                                    .sclk = GPIO_NUM_5,
                                    .cs = GPIO_NUM_1,
                                    .dc = GPIO_NUM_2,
                                    .reset = GPIO_NUM_3,
                                    .backlight = GPIO_NUM_0}};

    sTransport.Init();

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

    for(const auto& frame : commandSequence)
    {
        ESP_LOGI(TAG, "Sending command: %02X", frame.get().GetCommand());
        sTransport.Write(frame);
    }

    sTransport.Write(colFrame);
    sTransport.Write(pageFrame);
    sTransport.Write(dataFrame);

    while(1)
    {

        // sTransport.Write(colFrame);
        // sTransport.Write(pageFrame);
        // sTransport.Write(dataFrame);
        // Transfer buffer line by line
        // for (uint16_t i = 0; i < height; i++)
        // {
        //     TransmissionFrame dataFrame{0x2c, std::span<const uint8_t>(data.data() + i * width * 2, width * 2)};
        //     sTransport.Write(dataFrame);
        // }

        // color_index+=64;
        // if (color_index > 1536)
        // {
        //     color_index = 0;
        // }
        // auto indexToRGB565 = [](uint16_t index) -> uint16_t {
        //     uint8_t r = 0, g = 0, b = 0;
        //     uint16_t segment = index % 1536; // 256 * 6
        
        //     switch (segment / 256) {
        //         case 0: r = 255; g = segment % 256; b = 0; break; // Red to Yellow
        //         case 1: r = 255 - (segment % 256); g = 255; b = 0; break; // Yellow to Green
        //         case 2: r = 0; g = 255; b = segment % 256; break; // Green to Cyan
        //         case 3: r = 0; g = 255 - (segment % 256); b = 255; break; // Cyan to Blue
        //         case 4: r = segment % 256; g = 0; b = 255; break; // Blue to Magenta
        //         case 5: r = 255; g = 0; b = 255 - (segment % 256); break; // Magenta to Red
        //     }

        //     uint16_t rgb565 = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
        
        //     return rgb565;
        // };
        // uint16_t color = indexToRGB565(color_index);

        // for (size_t i = 0; i < data.size(); i += 2)
        // {
        //     data[i] = color >> 8;
        //     data[i + 1] = color & 0xFF;
        // }

        vTaskDelay(pdMS_TO_TICKS(500));




    }
}
