/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Button with short and long press detection
 */

#include "button.hpp"

#include <esp_err.h>

namespace Button
{
    void Button::StartTask(IButtonListener& listener)
    {
        configASSERT(mListener == nullptr);
        mListener = &listener;

        gpio_config_t config = {};
        config.pin_bit_mask = 1ULL << mPin;
        config.mode = GPIO_MODE_INPUT;
        config.pull_up_en = GPIO_PULLUP_ENABLE;
        ESP_ERROR_CHECK(gpio_config(&config));

        const BaseType_t created = xTaskCreate(TaskFunctionWrapper, "button_task", 3072, this, 5, nullptr);
        configASSERT(created == pdPASS);
    }

    void Button::TaskFunctionWrapper(void* parameters)
    {
        static_cast<Button*>(parameters)->TaskFunction();
    }

    void Button::TaskFunction()
    {
        bool isPressed = IsPressed();
        bool lastSample = isPressed;
        bool isPressPending = false;  // A press which has not been reported yet
        TickType_t pressedSince = 0;

        while (true)
        {
            vTaskDelay(pdMS_TO_TICKS(POLL_TIME_MS));

            const bool sample = IsPressed();
            if (sample == lastSample && sample != isPressed)
            {
                isPressed = sample;
                if (isPressed)
                {
                    pressedSince = xTaskGetTickCount();
                    isPressPending = true;
                }
                else if (isPressPending)
                {
                    isPressPending = false;
                    mListener->OnShortPress();
                }
            }
            lastSample = sample;

            if (isPressed && isPressPending && (xTaskGetTickCount() - pressedSince) >= pdMS_TO_TICKS(mLongPressTimeMs))
            {
                isPressPending = false;
                mListener->OnLongPress();
            }
        }
    }

    bool Button::IsPressed() const
    {
        return gpio_get_level(mPin) == 0;
    }
}
