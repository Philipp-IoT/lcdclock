/**
 * @file
 * @date 2025-07-13
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Application
 */

#include "Application.hpp"

#include "OtaClient.hpp"

#include <array>
#include <ctime>
#include <string_view>

#include "esp_netif.h"
#include "esp_netif_sntp.h"
#include "esp_sntp.h"

#include <esp_log.h>

using wifi::provisioning::ProvisioningState;

namespace
{
    const char* TAG = "app";
}

namespace Application
{

    Application::Application() = default;

    void Application::StartTask()
    {
        Ota::Client::GetInstance().StartTask();
        xTaskCreate(TaskFunctionWrapper, "app_task", 4096, NULL, 5, NULL);
    }

    void Application::TaskFunctionWrapper(void* pvParameters)
    {
        Application::GetInstance().TaskFunction();
        vTaskDelete(NULL);  // Delete the task when done
    }

    void Application::TaskFunction()
    {
        while (true)
        {
            ApplicationState nextState = mState;

            switch (mState)
            {
            case ApplicationState::NOT_INITIALIZED:
                nextState = StateFunctionNotInitialized();
                break;

            case ApplicationState::WIFI_PROVISIONING:
                nextState = StateFunctionWifiProvisioning();
                break;

            case ApplicationState::TIME_NOT_SYNCED:
                nextState = StateFunctionTimeNotSynced();
                break;

            case ApplicationState::TIME_SYNCED:
                // Final state
                break;
            }

            const bool hasChanged = nextState != mState;
            if (hasChanged)
            {
                ChangeState(nextState);
            }

            UpdateDisplay();

            if (!hasChanged)
            {
                HandleButton(WaitForNextCycle());
            }
        }
    }

    void Application::ChangeState(ApplicationState state)
    {
        ESP_LOGI(TAG, "Application state %d -> %d", static_cast<int>(mState), static_cast<int>(state));
        mState = state;

        if (state == ApplicationState::TIME_SYNCED)
        {
            // Keep the status visible for a while before the clock appears
            mStatusSince = xTaskGetTickCount();
            Ota::Client::GetInstance().NotifyOnline();
        }
    }

    void Application::UpdateDisplay()
    {
        switch (mState)
        {
        case ApplicationState::NOT_INITIALIZED:
            break;

        case ApplicationState::WIFI_PROVISIONING:
            mClockDisplay.ShowProvisioning(mProvisioningManager.GetQrCodeString(), GetStatus());
            break;

        case ApplicationState::TIME_NOT_SYNCED:
            mClockDisplay.ShowStatus(GetStatus());
            break;

        case ApplicationState::TIME_SYNCED:
            if (IsStatusHeld())
            {
                mClockDisplay.ShowStatus(GetStatus());
            }
            else
            {
                const time_t now = time(nullptr);
                tm localTime{};
                localtime_r(&now, &localTime);
                ESP_LOGI(TAG, "Current time: %02d:%02d:%02d", localTime.tm_hour, localTime.tm_min, localTime.tm_sec);
                mClockDisplay.ShowTime(localTime);
            }
            break;
        }
    }

    StatusScreen::Status Application::GetStatus() const
    {
        const auto wifiState = mProvisioningManager.GetState();
        esp_netif_ip_info_t ipInfo{};

        // The network interface API crashes until the Wi-Fi task has initialized it
        if (wifiState == ProvisioningState::CONNECTED)
        {
            esp_netif_t* netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
            if (netif != nullptr)
            {
                esp_netif_get_ip_info(netif, &ipInfo);
            }
        }

        return {wifiState, ipInfo.ip.addr, mState == ApplicationState::TIME_SYNCED};
    }

    bool Application::IsStatusHeld() const
    {
        return mStatusSince && (xTaskGetTickCount() - *mStatusSince) < pdMS_TO_TICKS(STATUS_HOLD_TIME_MS);
    }

    uint32_t Application::WaitForNextCycle()
    {
        const TickType_t period = pdMS_TO_TICKS(CYCLE_TIME_MS);
        const TickType_t elapsed = xTaskGetTickCount() - mLastCycleTime;
        const TickType_t timeout = elapsed < period ? period - elapsed : 0;

        uint32_t presses = 0;
        if (xTaskNotifyWait(0, UINT32_MAX, &presses, timeout) != pdTRUE)
        {
            mLastCycleTime += period;
            return 0;
        }
        return presses;
    }

    void Application::HandleButton(uint32_t presses)
    {
        // Without the time the status is shown anyway
        if ((presses & SHORT_PRESS_BIT) && mState == ApplicationState::TIME_SYNCED)
        {
            mStatusSince = xTaskGetTickCount();
        }

        if (presses & LONG_PRESS_BIT)
        {
            const std::array<std::string_view, 3> lines{"WIFI RESET", "", "RESTARTING"};
            mClockDisplay.ShowMessage(lines);
            // Keep the message readable before the device restarts
            vTaskDelay(pdMS_TO_TICKS(2000));
            mProvisioningManager.Reset();
        }
    }

    void Application::OnShortPress()
    {
        xTaskNotify(mTaskHandle, SHORT_PRESS_BIT, eSetBits);
    }

    void Application::OnLongPress()
    {
        xTaskNotify(mTaskHandle, LONG_PRESS_BIT, eSetBits);
    }

    Application::ApplicationState Application::StateFunctionNotInitialized()
    {
        mClockDisplay.Init();
        mProvisioningManager.StartTask(false);

        mTaskHandle = xTaskGetCurrentTaskHandle();
        mButton.StartTask(*this);

        return ApplicationState::TIME_NOT_SYNCED;
    }

    Application::ApplicationState Application::StateFunctionWifiProvisioning()
    {
        auto nextState = ApplicationState::WIFI_PROVISIONING;

        if (mProvisioningManager.GetState() == ProvisioningState::CONNECTED)
        {
            ESP_LOGI(TAG, "Wi-Fi provisioning completed successfully.");
            nextState = ApplicationState::TIME_NOT_SYNCED;
        }

        return nextState;
    }

    Application::ApplicationState Application::StateFunctionTimeNotSynced()
    {
        auto nextState = ApplicationState::TIME_NOT_SYNCED;

        const auto wifiState = mProvisioningManager.GetState();

        if (wifiState == ProvisioningState::WAITING_FOR_PROVISIONING)
        {
            nextState = ApplicationState::WIFI_PROVISIONING;
        }

        if (wifiState == ProvisioningState::CONNECTED && !mSntpStarted)
        {
            StartTimeSync();
        }

        // Poll without blocking so the status screen stays up to date
        if (mSntpStarted && esp_netif_sntp_sync_wait(0) == ESP_OK)
        {
            ESP_LOGI(TAG, "Time synchronized successfully.");
            nextState = ApplicationState::TIME_SYNCED;
        }

        return nextState;
    }

    void Application::StartTimeSync()
    {
        ESP_LOGI(TAG, "Wi-Fi connected. Starting time synchronization.");
        esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
        // Set timezone to Europe/Berlin
        setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1);
        tzset();
        esp_netif_sntp_init(&config);
        esp_netif_sntp_start();
        mSntpStarted = true;
    }

}  // namespace Application
