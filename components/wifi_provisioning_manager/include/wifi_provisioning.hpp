/**
 * @file 
 * @date 2025-05-10
 * @author Philipp Bolte (philipp@bolte.engineer)
 * 
 * @brief WiFi provisioning manager adopted from Espressif's ESP-IDF example 
 */
#pragma once

#include <esp_event.h>
#include <freertos/semphr.h>
#include <freertos/task.h>
#include "provisioning_state.hpp"
#include <string>

namespace wifi::provisioning
{
    /**
     * @brief WiFi Provisioning Manager
     *
     * This class manages the provisioning process for WiFi connection to AP.
     * It implements the unified provisioning API from Espressif's ESP-IDF.
     * Currently, only BLE provisioning is supported.
     * The provisioning can be done using the demostration apps from Espressif.
     * https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/provisioning/provisioning.html
     * 
     * The provisioning manager runs a seperate task.
     */
    class Manager
    {
    public:
        /**
         * @brief There can only by one WiFi provisioning manager. Return the instance.
         *
         * @return Manager&
         */
        static Manager& GetInstance()
        {
            static Manager instance;
            return instance;
        }

        /// Start provisioning task
        void StartTask(bool resetProvisioning);

        /**
         * @brief Erase the stored Wi-Fi credentials and restart into provisioning.
         *
         * Safe to call from any task. Only requests the reset, the provisioning task
         * performs it once the initialization is done.
         */
        void Reset();

        /**
         * @brief Get the current provisioning state.
         * 
         * @return Current provisioning state.
         */
        ProvisioningState GetState() const;

        std::string GetQrCodeString() const
        {
            std::string qrCodeString;
            if (xSemaphoreTake(mStateMutex, portMAX_DELAY) == pdTRUE)
            {
                qrCodeString = mQrCodeString;
                xSemaphoreGive(mStateMutex);
            }
            return qrCodeString;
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

        // Static wrapper function that adopts the C-style function pointer
        static void TaskFunctionWrapper(void* pvParameters);

        // Static wrapper function for event handler that adopts the C-style function pointer
        static void EventHandlerWrapper(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data);

        // The task function that runs in the task. Does not return.
        void TaskFunction();

        // Erase the credentials and restart, only called by the provisioning task
        void PerformReset();

        // Inirialize provisioning
        void Init();

        // Start WiFi station mode with the provisioned configuration
        void StartSta();

        // Fills the service name with the device's MAC address, is displayed during provisioning
        void GetDeviceServiceName(char* service_name, size_t max);

        // Generate a QR code with provisioning information
        void PrintQrCode(const char* name, const char* username, const char* pop, const char* transport);

        // Common event handler for all events
        void EventHandler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data);

        void SetState(ProvisioningState state);

        // Handle for the provisioning task
        TaskHandle_t mTaskHandle = NULL;

        // The current provisioning state
        ProvisioningState mState = ProvisioningState::NOT_INITIALIZED;

        // The mutex protects data that is shared between the internal task and the outside world
        SemaphoreHandle_t mStateMutex = xSemaphoreCreateMutex();

        bool mResetProvisioning = false;

        // Given by Reset() to wake the provisioning task
        SemaphoreHandle_t mResetRequest = xSemaphoreCreateBinary();

        std::string mQrCodeString = "";
    };
}
