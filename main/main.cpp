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

using namespace components::StatusLed;
using namespace St7789v;

namespace{
    // std::array<TransmissionFrame, 10> InitSequence = {
    //     /* Memory Data Access Control, MX=MV=1, MY=ML=MH=0, RGB=0 */
    // {0x36, {(1 << 5) | (1 << 6)}},
    // /* Interface Pixel Format, 16bits/pixel for RGB/MCU interface */
    // {0x3A, {0x55}, 1},
    // /* Porch Setting */
    // {0xB2, {0x0c, 0x0c, 0x00, 0x33, 0x33}, 5},
    // /* Gate Control, Vgh=13.65V, Vgl=-10.43V */
    // {0xB7, {0x45}, 1},
    // /* VCOM Setting, VCOM=1.175V */
    // {0xBB, {0x2B}, 1},
    // /* LCM Control, XOR: BGR, MX, MH */
    // {0xC0, {0x2C}, 1},
    // /* VDV and VRH Command Enable, enable=1 */
    // {0xC2, {0x01, 0xff}, 2},
    // /* VRH Set, Vap=4.4+... */
    // {0xC3, {0x11}, 1},
    // /* VDV Set, VDV=0 */
    // {0xC4, {0x20}, 1},
    // /* Frame Rate Control, 60Hz, inversion=0 */
    // {0xC6, {0x0f}, 1},
    // /* Power Control 1, AVDD=6.8V, AVCL=-4.8V, VDDS=2.3V */
    // {0xD0, {0xA4, 0xA1}, 2},
    // /* Positive Voltage Gamma Control */
    // {0xE0, {0xD0, 0x00, 0x05, 0x0E, 0x15, 0x0D, 0x37, 0x43, 0x47, 0x09, 0x15, 0x12, 0x16, 0x19}, 14},
    // /* Negative Voltage Gamma Control */
    // {0xE1, {0xD0, 0x00, 0x05, 0x0D, 0x0C, 0x06, 0x2D, 0x44, 0x40, 0x0E, 0x1C, 0x18, 0x16, 0x19}, 14},
    // /* Sleep Out */
    // {0x11, {0}, 0x80},
    // /* Display On */
    // {0x29, {0}, 0x80},
    // {0, {0}, 0xff}
    // }

    // Example commands of different lengths

    // Example commands of different lengths
    inline constexpr TransmissionFrameStatic<0x36, false, 0x70> memoryDataAccessControl{}; 
    inline constexpr TransmissionFrameStatic<0x3A, false, 0x05> interfacePixelFormat{}; 
    inline constexpr TransmissionFrameStatic<0xB2, false, 0x0C, 0x0C, 0x00, 0x33, 0x33> porchSetting{};
    inline constexpr TransmissionFrameStatic<0xB7, false, 0x35> gateControl{};
    inline constexpr TransmissionFrameStatic<0xBB, false, 0x19> vcomSetting{};
    inline constexpr TransmissionFrameStatic<0xC0, false, 0x2C> lcmControl{};
    inline constexpr TransmissionFrameStatic<0xC2, false, 0x01> vdvAndVrhCommandEnable{};
    inline constexpr TransmissionFrameStatic<0xC3, false, 0x12> vrhSet{};
    inline constexpr TransmissionFrameStatic<0xC4, false, 0x20> vdvSet{};
    inline constexpr TransmissionFrameStatic<0xC6, false, 0x0F> frameRateControl{};
    inline constexpr TransmissionFrameStatic<0xD0, false, 0xA4, 0xA1> powerControl1{};
    inline constexpr TransmissionFrameStatic<0xE0, false, 0xD0, 0x04, 0x0D, 0x11, 0x13, 0x2B, 0x3F, 0x54, 0x4C, 0x18, 0x0D, 0x0B, 0x1F, 0x23> positiveVoltageGammaControl{};
    inline constexpr TransmissionFrameStatic<0xE1, false, 0xD0, 0x04, 0x0C, 0x11, 0x13, 0x2c, 0x3f, 0x44, 0x51, 0x2f, 0x1f, 0x1f, 0x20, 0x23> negativeVoltageGammaControl{};
    inline constexpr TransmissionFrameStatic<0x21, true> m1{};
    inline constexpr TransmissionFrameStatic<0x11, true> sleepOut{};  // Sleep Out
    inline constexpr TransmissionFrameStatic<0x29, true> displayOn{};  // Display On

    inline constexpr auto commandSequence = MakeCommandSequence(
        memoryDataAccessControl, interfacePixelFormat, porchSetting, gateControl, vcomSetting, lcmControl, 
        vdvAndVrhCommandEnable, vrhSet, vdvSet, frameRateControl, powerControl1, positiveVoltageGammaControl, 
        negativeVoltageGammaControl, m1, sleepOut, displayOn
    );

    //inline constexpr TransmissionFrameStatic<0x2A, false, 0x00, 0x00, 0x00, 0x7F> columnAddressSet{};
    //inline constexpr TransmissionFrameStatic<0x2B, false, 0x00, 0x00, 0x00, 0x9F> pageAddressSet{};

}

extern "C" void app_main(void)
{
    //static StatusLed sStatusLed {8};

    std::unique_ptr<NeoPixel> sStatusLed = std::make_unique<NeoPixel>(GPIO_NUM_8);

    static SpiTransport sTransport{{.miso = GPIO_NUM_4,
                                    .mosi = GPIO_NUM_4,
                                    .sclk = GPIO_NUM_5,
                                    .cs = GPIO_NUM_1,
                                    .dc = GPIO_NUM_2,
                                    .reset = GPIO_NUM_3,
                                    .backlight = GPIO_NUM_0}};

    sTransport.Init();

    static constexpr uint16_t width = 240;
    static constexpr uint16_t height = 135;

    static constexpr uint16_t xOffset = 40;
    static constexpr uint16_t yOffset = 50;

    uint8_t x0High = xOffset >> 8;
    uint8_t x0Low = xOffset & 0xFF;

    uint8_t y0High = yOffset >> 8;
    uint8_t y0Low = yOffset & 0xFF;

    uint8_t x1High = (xOffset + width - 1) >> 8;
    uint8_t x1Low = (xOffset + width - 1) & 0xFF;

    uint8_t y1High = (yOffset + height - 1) >> 8;
    uint8_t y1Low = (yOffset + height - 1) & 0xFF;

    static const uint8_t colData[] = {x0High, x0Low, x1High, x1Low};
    static TransmissionFrame colFrame{0x2a, std::span<const uint8_t>(colData)};

    static const uint8_t pageData[] = {y0High, y0Low, y1High, y1Low};
    static TransmissionFrame pageFrame{0x2b, std::span<const uint8_t>(pageData)};

    const uint16_t randomColor = std::rand() % 0xFFFF;
    
    static std::array<uint8_t, width*height*2> data = {};
    std::transform(data.begin(), data.end(), data.begin(), [n = 0, &randomColor](uint8_t) mutable {
        return (n++ % 2 == 0) ? (randomColor & 0xFF) : randomColor >> 8;
    });
    static TransmissionFrame dataFrame{0x2c, std::span<const uint8_t>(data)};

    while(1)
    {
        // vTaskDelay(pdMS_TO_TICKS(1000));
        // std::array<uint8_t, 1> lcdId = {};
        // sTransport.Read(0xDA, lcdId);

        // ESP_LOGI(TAG, "LCD ID: %02X", lcdId[0]);

        for(const auto& frame : commandSequence)
        {
            ESP_LOGI(TAG, "Sending command: %02X", frame.get().GetCommand());
            sTransport.Write(frame);
        }

        vTaskDelay(pdMS_TO_TICKS(100));

        sTransport.Write(colFrame);
        sTransport.Write(pageFrame);
        sTransport.Write(dataFrame);

        vTaskDelay(pdMS_TO_TICKS(5000));



    }
}
