/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Button with short and long press detection
 */

#pragma once

#include <cstdint>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "driver/gpio.h"

#include "IButtonListener.hpp"

namespace Button
{
    /// Debounces an active low button and reports short and long presses
    class Button
    {
    public:
        Button(gpio_num_t pin, uint32_t longPressTimeMs)
            : mPin(pin), mLongPressTimeMs(longPressTimeMs) {}

        Button(const Button&) = delete;
        Button& operator=(const Button&) = delete;
        Button(Button&&) = delete;
        Button& operator=(Button&&) = delete;

        /**
         * @brief Configure the pin and start the task polling it. Call only once.
         *
         * A button which is already held at this point is ignored until released.
         *
         * @param listener The only subscriber, has to outlive the button
         */
        void StartTask(IButtonListener& listener);

    private:
        static constexpr uint32_t POLL_TIME_MS{20};  ///< A level has to be stable for two polls

        // Static wrapper function that adopts the C-style function pointer
        static void TaskFunctionWrapper(void* parameters);

        // The task function that runs in the task. Does not return.
        void TaskFunction();

        bool IsPressed() const;

        const gpio_num_t mPin;
        const uint32_t mLongPressTimeMs;
        IButtonListener* mListener{nullptr};  ///< Set before the task starts, constant afterwards
    };
}
