/**
 * @file
 * @date 2025-07-13
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Application
 */

#include "application.hpp"

#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include <freertos/semphr.h>
#include <freertos/task.h>

#include "esp_netif_sntp.h"
#include "esp_sntp.h"

#include <esp_log.h>

#include "st7789/Transport.hpp"
#include "st7789/displays/Display1_14A.hpp"
#include "st7789/Display.hpp"
#include "st7789/ImageStatic.hpp"

#include "wifi_provisioning.hpp"

#include "qr_screen.hpp"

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

using namespace St7789v;
using namespace St7789v::Esp32;
using namespace QrScreen;
using namespace Application;
using wifi::provisioning::ProvisioningState;

namespace
{
    const char* TAG = "app";

    class EspLogging : public ILogging
    {
    public:
        void Log(Level level, const char* tag, const char* format, ...) const override
        {
            va_list args;
            va_start(args, format);
            switch (level)
            {
                case Level::Debug:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_DEBUG, tag, LOG_COLOR_D "D (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_DEBUG, tag, format, args);
                    esp_log_write(ESP_LOG_DEBUG, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Info:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_INFO, tag, LOG_COLOR_I "I (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_INFO, tag, format, args);
                    esp_log_write(ESP_LOG_INFO, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Warning:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_WARN, tag, LOG_COLOR_W "W (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_WARN, tag, format, args);
                    esp_log_write(ESP_LOG_WARN, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Error:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_COLOR_E "E (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_ERROR, tag, format, args);
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_RESET_COLOR "\n");
                    break;
                case Level::Critical:
                    // Write LOG prefix with color
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_COLOR_E "E (%ld) %s: ", esp_log_timestamp(), tag);
                    esp_log_writev(ESP_LOG_ERROR, tag, format, args);
                    esp_log_write(ESP_LOG_ERROR, tag, LOG_RESET_COLOR "\n");
                    break;
            }
            va_end(args);
        }
    };

    EspLogging sLogging{};
}

namespace Application
{

    Application::Application()
        : mLogging{sLogging}, 
          mDisplay(mTransport, sDisplayConfig, mLogging)
    {
    }

    void Application::StartTask()
    {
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
            uint32_t cycleTime = 1000;

            switch(mState)
            {
                case ApplicationState::NOT_INITIALIZED:
                    ESP_LOGI(TAG, "Application not initialized. Waiting for Wi-Fi provisioning.");
                    nextState = StateFunctionNotInitialized();
                    break;

                case ApplicationState::WIFI_PROVISIONING:
                    ESP_LOGI(TAG, "Application in Wi-Fi provisioning state.");
                    nextState = StateFunctionWifiProvisioning(); 
                    break;
                
                case ApplicationState::TIME_NOT_SYNCED:
                    ESP_LOGI(TAG, "Application time not synced. Waiting for time sync.");
                    nextState = StateFunctionTimeNotSynced();
                    break;

                case ApplicationState::TIME_SYNCED:
                    ESP_LOGI(TAG, "Application time synced. Running main application logic.");
                    nextState = StateFunctionTimeSynced();
                    break;
            }

            if(nextState != mState)
            {
                mState = nextState;
                switch(nextState)
                {
                    case ApplicationState::WIFI_PROVISIONING:
                        StateEntryWifiProvisioning();
                        break;

                    case ApplicationState::TIME_NOT_SYNCED:
                        // Handle time not synced state
                        break;

                    case ApplicationState::TIME_SYNCED:
                        // Handle time synced state
                        break;

                    default:
                        break;
                }
            }
            else
            {
                xTaskDelayUntil(&mLastCycleTime, pdMS_TO_TICKS(cycleTime));
            }


        }
    }

    void Application::StateEntryWifiProvisioning()
    {
        std::string qrCodeString = mProvisioningManager.GetQrCodeString();
        static St7789v::ImageStatic<sDisplayConfig.GetWidth(), sDisplayConfig.GetHeight()> qrCodeImage;

        ESP_LOGI(TAG, "QR code string: %s", qrCodeString.data());
        QrScreen::QrScreen qrScreen(qrCodeImage);

        qrScreen.Generate(qrCodeString);
    
        IImageConst& qrImage = qrScreen.GetImage();
        mDisplay.WriteImage(qrImage, 0, 0);
    }

    Application::ApplicationState Application::StateFunctionNotInitialized()
    {
        auto nextState = ApplicationState::TIME_NOT_SYNCED;

        mTransport.Init();
        mDisplay.Init();

        vTaskDelay(pdMS_TO_TICKS(100));
   
        mProvisioningManager.StartTask(false);

        const uint32_t image_width = sDisplayConfig.GetWidth();
        const uint32_t image_height = sDisplayConfig.GetHeight();

        class TestImage : public IImageConst
        {
        public:
            TestImage(uint32_t width, uint32_t height, std::span<const uint8_t> data)
                : mWidth(width), mHeight(height), mData(data) {}

            uint16_t GetWidth() const override { return mWidth; }
            uint16_t GetHeight() const override { return mHeight; }
            std::span<const uint8_t> GetData() const override { return mData; }
            private:
            const uint32_t mWidth;
            const uint32_t mHeight;
            std::span<const uint8_t> mData;
        };

        std::vector<uint8_t> blackScreenData;
        blackScreenData.resize(image_width * image_height * 2, 0x00);
        TestImage blackScreen(image_width, image_height, blackScreenData);

        mDisplay.WriteImage(blackScreen, 0, 0);

        return nextState;
    }

    Application::ApplicationState Application::StateFunctionWifiProvisioning()
    {
        auto nextState = ApplicationState::WIFI_PROVISIONING;

        if(mProvisioningManager.GetState() == ProvisioningState::CONNECTED)
        {
            ESP_LOGI(TAG, "Wi-Fi provisioning completed successfully.");
            nextState = ApplicationState::TIME_NOT_SYNCED;
        }

        return nextState;
    }

    Application::ApplicationState Application::StateFunctionTimeNotSynced()
    {
        auto nextState = ApplicationState::TIME_NOT_SYNCED;

        if(mProvisioningManager.GetState() == ProvisioningState::WAITING_FOR_PROVISIONING)
        {
            nextState = ApplicationState::WIFI_PROVISIONING;
        }

        if (mProvisioningManager.GetState() == ProvisioningState::CONNECTED)
        {
            ESP_LOGI(TAG, "Wi-Fi connected. Starting time synchronization.");
            esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
            esp_netif_sntp_init(&config);
            esp_netif_sntp_start();

            while(esp_netif_sntp_sync_wait(1000) != ESP_OK)
            {
                ESP_LOGI(TAG, "Waiting for time synchronization...");
            }

            ESP_LOGI(TAG, "Time synchronized successfully.");
            nextState = ApplicationState::TIME_SYNCED;
        }


        return nextState;
    }

    Application::ApplicationState Application::StateFunctionTimeSynced()
    {
        auto nextState = ApplicationState::TIME_SYNCED;

        // Output current time to log

        time_t now;
        struct tm timeinfo;
        time(&now);
        localtime_r(&now, &timeinfo);
        char timeString[64];
        strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", &timeinfo);
        ESP_LOGI(TAG, "Current time: %s", timeString);

        // Output current second 
        int currentSecond = timeinfo.tm_sec % 10;  // Get the last digit of the second
        mDisplay.WriteImage(DIGIT_IMAGES[currentSecond].get(), 0, 0);


        return nextState;
    }


}  // namespace Application
