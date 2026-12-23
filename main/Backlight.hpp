/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Backlight of the displays
 */

#pragma once

#include "driver/gpio.h"

namespace Application
{

    /// Dims the backlight shared by all displays with a PWM signal
    class Backlight
    {
    public:
        explicit Backlight(gpio_num_t pin) : mPin(pin) {}

        /// Set up the PWM and switch the backlight on
        void Init();

    private:
        const gpio_num_t mPin;  ///< Backlight pin
    };

}
