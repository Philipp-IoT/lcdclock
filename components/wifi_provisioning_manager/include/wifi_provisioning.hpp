#pragma once

#include "provisioning_state.hpp"
#include <freertos/task.h>
#include <freertos/semphr.h>
#include <esp_event.h>

// void wifi_provisioning_init(void);

// void wifi_start_provisioning_task(void);

namespace wifi::provisioning
{
    class Manager
    {
        public:
            static Manager& GetInstance()
            {
                static Manager instance;
                return instance;
            }

            void StartTask();

            ProvisioningState GetState() const
            {
                if (xSemaphoreTake(mStateMutex, portMAX_DELAY) != pdTRUE)
                {
                    return ProvisioningState::ERROR;
                }
                return mState;
            }

        private:
        
            static inline constexpr char PROV_QR_VERSION[] = "v1";
            static inline constexpr char PROV_TRANSPORT_SOFTAP[] = "softap";
            static inline constexpr char PROV_TRANSPORT_BLE[] = "ble";
            static inline constexpr char QRCODE_BASE_URL[] = "https://espressif.github.io/esp-jumpstart/qrcode.html";

            Manager() = default;
            // Delete copy, copy assign, move and move assign constructors
            Manager(const Manager&) = delete;
            Manager& operator=(const Manager&) = delete;
            Manager(Manager&&) = delete;
            Manager& operator=(Manager&&) = delete;

            static void TaskFunctionWrapper(void* pvParameters);

            static void EventHandlerWrapper(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data);

            void TaskFunction();

            void Init();
            
            void StartSta();

            void GetDeviceServiceName(char *service_name, size_t max);

            void PrintQrCode(const char *name, const char *username, const char *pop, const char *transport);

            void EventHandler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data);

            TaskHandle_t mTaskHandle = NULL;
            
            void SetState(ProvisioningState state)
            {
                if (xSemaphoreTake(mStateMutex, portMAX_DELAY) == pdTRUE)
                {
                    mState = state;
                    xSemaphoreGive(mStateMutex);
                }
            }

            ProvisioningState mState = ProvisioningState::NOT_INITIALIZED;
            SemaphoreHandle_t mStateMutex = xSemaphoreCreateMutex();
    };
}
