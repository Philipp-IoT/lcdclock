/**
 * @file
 * @date 2025-07-13
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Clock application entry point
 */

#pragma once

#include <array>
#include <cstdint>
#include <optional>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "st7789/Display.hpp"
#include "st7789/ImageStatic.hpp"
#include "st7789/SpiBus.hpp"
#include "st7789/SpiTransport.hpp"
#include "st7789/ZlibImage.hpp"
#include "st7789/displays/Display1_14A.hpp"

#include "button.hpp"
#include "status_screen.hpp"
#include "TextScreen.hpp"
#include "wifi_provisioning.hpp"

#include "nixie/img_0.hpp"
#include "nixie/img_1.hpp"
#include "nixie/img_2.hpp"
#include "nixie/img_3.hpp"
#include "nixie/img_4.hpp"
#include "nixie/img_5.hpp"
#include "nixie/img_6.hpp"
#include "nixie/img_7.hpp"
#include "nixie/img_8.hpp"
#include "nixie/img_9.hpp"
#include "nixie/img_dot_bg.hpp"
#include "nixie/img_dot_on.hpp"

namespace Application
{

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

        // Sleep until the next cycle is due, returns early to handle a button press
        void WaitForNextCycle();

        // True while the status screen occupies its display instead of the clock
        bool IsStatusVisible() const;

        void StateEntryWifiProvisioning();

        // Set the timezone and start requesting the time from the server
        void StartTimeSync();

        ApplicationState StateFunctionNotInitialized();
        ApplicationState StateFunctionWifiProvisioning();
        ApplicationState StateFunctionTimeNotSynced();
        ApplicationState StateFunctionTimeSynced();

        uint32_t mLastCycleTime{0};                                  ///< Last cycle time in milliseconds
        ApplicationState mState{ApplicationState::NOT_INITIALIZED};  ///< Current application state

        static constexpr uint32_t STATUS_HOLD_TIME_MS{10000};  ///< Status stays visible this long once connected
        static constexpr uint32_t CYCLE_TIME_MS{1000};         ///< Period of the application task
        static constexpr uint32_t LONG_PRESS_TIME_MS{5000};    ///< Hold time to erase the Wi-Fi credentials
        static constexpr uint32_t SHORT_PRESS_BIT{1 << 0};     ///< Task notification bit
        static constexpr uint32_t LONG_PRESS_BIT{1 << 1};      ///< Task notification bit

        TaskHandle_t mTaskHandle{nullptr};             ///< Application task, notified on button presses
        std::optional<TickType_t> mStatusRequestedAt;  ///< Status was requested by button

        Button::Button mButton{GPIO_NUM_9, LONG_PRESS_TIME_MS};  ///< BOOT button of the board

        bool mSntpStarted{false};                   ///< SNTP client has been set up
        bool mTimeSynced{false};                    ///< Time has been received from the server
        std::optional<TickType_t> mConnectedSince;  ///< Start of the current Wi-Fi connection during boot

        St7789v::ILogging& mLogging;

        static constexpr St7789v::Esp32::SpiBusConfig GPIO_CONFIG_BASE{.mosi = GPIO_NUM_2,
                                                  .sclk = GPIO_NUM_0,
                                                  .dc = GPIO_NUM_3,
                                                  .reset = GPIO_NUM_1};  ///< GPIO configuration for the display

        St7789v::Esp32::SpiBus mBus{GPIO_CONFIG_BASE};  ///< SPI transport layer for the display
        
        St7789v::Esp32::SpiTransport mTransport{mBus, GPIO_NUM_5};  ///< SPI transport layer for the display
        St7789v::Display mDisplay;

        St7789v::Esp32::SpiTransport mTransport2{mBus, GPIO_NUM_22};  ///< SPI transport layer for the display
        St7789v::Display mDisplay2;

        St7789v::Esp32::SpiTransport mTransport3{mBus, GPIO_NUM_21};  ///< SPI transport layer for the display
        St7789v::Display mDisplay3;

        St7789v::Esp32::SpiTransport mTransport4{mBus, GPIO_NUM_20};  ///< SPI transport layer for the display
        St7789v::Display mDisplay4;

        St7789v::Esp32::SpiTransport mTransport5{mBus, GPIO_NUM_19};  ///< SPI transport layer for the display
        St7789v::Display mDisplay5;

        static constexpr St7789v::Dispay1_14A::DisplayConfig sDisplayConfig{St7789v::Dispay1_14A::DisplayConfig()};  ///< Display configuration

        /// Shared by the clock images and the status text, content is only valid until the next one is drawn
        St7789v::ImageStatic<sDisplayConfig.GetWidth(), sDisplayConfig.GetHeight()> mImageBuffer{};

        wifi::provisioning::Manager& mProvisioningManager{wifi::provisioning::Manager::GetInstance()};  ///< Reference to the Wi-Fi provisioning manager

        TextScreen::TextScreen mTextScreen{mImageBuffer};                             ///< Text rendering
        StatusScreen::StatusScreen mStatusScreen{mTextScreen, mProvisioningManager};  ///< Boot status

        const std::array<std::reference_wrapper<const St7789v::Esp32::ZlibImage::Source>, 10> DIGIT_IMAGES = {
            std::cref(sNixie0), std::cref(sNixie1), std::cref(sNixie2),
            std::cref(sNixie3), std::cref(sNixie4), std::cref(sNixie5),
            std::cref(sNixie6), std::cref(sNixie7), std::cref(sNixie8),
            std::cref(sNixie9)};
    };

}
