/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Backlight of the displays
 */

#include "Backlight.hpp"

#include <cstdint>

#include "driver/ledc.h"
#include "esp_err.h"

namespace
{
    constexpr uint32_t PWM_FREQUENCY_HZ = 1000;
    constexpr uint32_t DUTY = 512;  // 50 % at a resolution of 10 bit
}

namespace Application
{

    void Backlight::Init()
    {
        ledc_timer_config_t timerConfig = {};
        timerConfig.speed_mode = LEDC_LOW_SPEED_MODE;
        timerConfig.duty_resolution = LEDC_TIMER_10_BIT;
        timerConfig.timer_num = LEDC_TIMER_0;
        timerConfig.freq_hz = PWM_FREQUENCY_HZ;
        timerConfig.clk_cfg = LEDC_AUTO_CLK;
        ESP_ERROR_CHECK(ledc_timer_config(&timerConfig));

        ledc_channel_config_t channelConfig = {};
        channelConfig.gpio_num = mPin;
        channelConfig.speed_mode = LEDC_LOW_SPEED_MODE;
        channelConfig.channel = LEDC_CHANNEL_0;
        channelConfig.timer_sel = LEDC_TIMER_0;
        channelConfig.duty = DUTY;
        channelConfig.hpoint = 0;
        channelConfig.sleep_mode = LEDC_SLEEP_MODE_NO_ALIVE_NO_PD;
        ESP_ERROR_CHECK(ledc_channel_config(&channelConfig));
    }

}  // namespace Application
