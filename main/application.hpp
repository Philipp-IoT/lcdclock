/**
 * @file
 * @date 2025-07-13
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Clock application entry point
 */

#pragma once

#include <cstdint>
#include <optional>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "button.hpp"
#include "clock_display.hpp"
#include "wifi_provisioning.hpp"

namespace Application
{

    /// Application logic: connection, time synchronization and button handling
    class Application : private Button::IButtonListener
    {
    public:
        enum class ApplicationState
        {
            NOT_INITIALIZED,
            WIFI_PROVISIONING,
            TIME_NOT_SYNCED,
            TIME_SYNCED,
        };

        enum class ClockSyncState
        {
            NOT_SYNCED,
            SYNCED_PRECISE,
            SYNCED_INACCURATE,
        };

        /**
         * @brief There can only be one application instance. Return singleton instance.
         *
         * @return Application& Application instance
         */
        static Application& GetInstance()
        {
            static Application instance;
            return instance;
        }

        /// Start application task
        void StartTask();

    private:
        Application();                                        ///< Private constructor to enforce singleton pattern
        ~Application() = default;                             ///< Private destructor to enforce singleton pattern
        Application(const Application&) = delete;             ///< Delete copy constructor
        Application& operator=(const Application&) = delete;  ///< Delete copy assignment operator
        Application(Application&&) = delete;                  ///< Delete move constructor
        Application& operator=(Application&&) = delete;       ///< Delete move assignment operator

        // Static wrapper function that adopts the C-style function pointer
        static void TaskFunctionWrapper(void* pvParameters);

        // The task function that runs in the task. Does not return.
        void TaskFunction();

        // Called by the button task, only notify the application task
        void OnShortPress() override;
        void OnLongPress() override;

        // Sleep until the next cycle is due or a button is pressed, returns the press bits or 0
        uint32_t WaitForNextCycle();

        // Show the status on a short press, reset the Wi-Fi on a long press
        void HandleButton(uint32_t presses);

        // Switch to the given state and run its entry actions
        void ChangeState(ApplicationState state);

        // Set the timezone and start requesting the time from the server
        void StartTimeSync();

        ApplicationState StateFunctionNotInitialized();
        ApplicationState StateFunctionWifiProvisioning();
        ApplicationState StateFunctionTimeNotSynced();

        // Give the display what matches the current state
        void UpdateDisplay();

        // Collect the information for the status screen
        StatusScreen::Status GetStatus() const;

        // True while the status temporarily replaces the clock
        bool IsStatusHeld() const;

        uint32_t mLastCycleTime{0};                                  ///< Last cycle time in milliseconds
        ApplicationState mState{ApplicationState::NOT_INITIALIZED};  ///< Current application state

        static constexpr uint32_t STATUS_HOLD_TIME_MS{10000};  ///< Status stays visible this long
        static constexpr uint32_t CYCLE_TIME_MS{1000};         ///< Period of the application task
        static constexpr uint32_t LONG_PRESS_TIME_MS{5000};    ///< Hold time to erase the Wi-Fi credentials
        static constexpr uint32_t SHORT_PRESS_BIT{1 << 0};     ///< Task notification bit
        static constexpr uint32_t LONG_PRESS_BIT{1 << 1};      ///< Task notification bit

        TaskHandle_t mTaskHandle{nullptr};       ///< Application task, notified on button presses
        std::optional<TickType_t> mStatusSince;  ///< Set while the status temporarily replaces the clock
        bool mSntpStarted{false};                ///< SNTP client has been set up

        wifi::provisioning::Manager& mProvisioningManager{wifi::provisioning::Manager::GetInstance()};  ///< Reference to the Wi-Fi provisioning manager

        ClockDisplay mClockDisplay;                              ///< Display logic
        Button::Button mButton{GPIO_NUM_9, LONG_PRESS_TIME_MS};  ///< BOOT button of the board
    };

}
