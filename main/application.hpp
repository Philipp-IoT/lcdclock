/**
 * @file
 * @date 2025-07-13
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Clock application entry point
 */

#pragma once

#include <cstdint>
#include <array>


#include "st7789/Display.hpp"
#include "st7789/ImageStatic.hpp"
#include "st7789/Transport.hpp"
#include "st7789/displays/Display1_14A.hpp"

#include "wifi_provisioning.hpp"

#include "img_0.hpp"
#include "img_1.hpp"
#include "img_2.hpp"
#include "img_3.hpp"
#include "img_4.hpp"
#include "img_5.hpp"
#include "img_6.hpp"
#include "img_7.hpp"
#include "img_8.hpp"
#include "img_9.hpp"

namespace Application
{

    class Application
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

        void StateEntryWifiProvisioning();

        ApplicationState StateFunctionNotInitialized();
        ApplicationState StateFunctionWifiProvisioning();
        ApplicationState StateFunctionTimeNotSynced();
        ApplicationState StateFunctionTimeSynced();

        uint32_t mLastCycleTime{0};                                  ///< Last cycle time in milliseconds
        ApplicationState mState{ApplicationState::NOT_INITIALIZED};  ///< Current application state

        St7789v::ILogging& mLogging;

        St7789v::Esp32::SpiTransport mTransport{{.mosi = GPIO_NUM_2,
                                                 .sclk = GPIO_NUM_0,
                                                 .cs = GPIO_NUM_5,
                                                 .dc = GPIO_NUM_3,
                                                 .reset = GPIO_NUM_1,
                                                 .backlight = GPIO_NUM_4}};

        St7789v::Display mDisplay;

        static constexpr St7789v::Dispay1_14A::DisplayConfig sDisplayConfig{St7789v::Dispay1_14A::DisplayConfig()};  ///< Display configuration

        wifi::provisioning::Manager& mProvisioningManager{wifi::provisioning::Manager::GetInstance()};  ///< Reference to the Wi-Fi provisioning manager

        const std::array<std::reference_wrapper<const St7789v::IImageConst>, 10> DIGIT_IMAGES = {
            std::cref(sLcdDigit0), std::cref(sLcdDigit1), std::cref(sLcdDigit2),
            std::cref(sLcdDigit3), std::cref(sLcdDigit4), std::cref(sLcdDigit5),
            std::cref(sLcdDigit6), std::cref(sLcdDigit7), std::cref(sLcdDigit8),
            std::cref(sLcdDigit9)};
    };

}
