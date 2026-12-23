/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief OTA release checks, installation, self-test and rollback handling
 */

#include "ota_client.hpp"

#include <cstring>

#include "esp_crt_bundle.h"
#include "esp_https_ota.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_random.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs.h"
#include "version.hpp"

namespace
{
    constexpr char TAG[] = "ota_client";
    constexpr char FIRMWARE_URL[] = "https://github.com/Philipp-IoT/lcdclock/releases/latest/download/lcdclock.bin";
    constexpr char PROJECT_NAME[] = "lcdclock";

    /// NVS namespace and keys used to suppress releases that repeatedly fail their self-test
    constexpr char NVS_NAMESPACE[] = "ota_client";
    constexpr char ATTEMPTS_KEY[] = "attempts";
    constexpr char VERSION_KEY[] = "failed_version";
    constexpr uint32_t MAX_INSTALL_ATTEMPTS = 3;

    /// Long delays use microseconds directly instead of overflowing 32-bit RTOS tick conversions
    constexpr int64_t ONE_SECOND_US = 1000000LL;
    constexpr int64_t ONE_HOUR_US = 3600LL * ONE_SECOND_US;
    constexpr int64_t ONE_DAY_US = 24LL * ONE_HOUR_US;
    constexpr int64_t SELF_TEST_TIMEOUT_US = 600LL * ONE_SECOND_US;
}

namespace Ota
{
    Client& Client::GetInstance()
    {
        static Client instance;
        return instance;
    }

    void Client::StartTask()
    {
        if (mTaskStarted.exchange(true))
        {
            return;
        }

        if (xTaskCreate(TaskFunctionWrapper, "ota_client", 6144, this, 2, nullptr) != pdPASS)
        {
            mTaskStarted = false;
            ESP_LOGE(TAG, "Could not start OTA task");
        }
    }

    void Client::NotifyOnline()
    {
        mOnline = true;
    }

    void Client::TaskFunctionWrapper(void* parameters)
    {
        static_cast<Client*>(parameters)->TaskFunction();
        vTaskDelete(nullptr);
    }

    void Client::TaskFunction()
    {
        const int64_t startedAt = esp_timer_get_time();
        int64_t nextCheckAt = startedAt;
        bool localBuildLogged = false;

        while (true)
        {
            const int64_t now = esp_timer_get_time();
            // The self-test deadline runs even when Wi-Fi is never available
            if (IsPendingVerification() && now - startedAt >= SELF_TEST_TIMEOUT_US)
            {
                Rollback();
            }

            if (mOnline && now >= nextCheckAt)
            {
                Version runningVersion{};
                const char* runningVersionText = esp_app_get_description()->version;
                if (!Version::TryParse(runningVersionText, runningVersion) && !IsPendingVerification())
                {
                    if (!localBuildLogged)
                    {
                        ESP_LOGI(TAG, "Local build %s, automatic updates are off", runningVersionText);
                        localBuildLogged = true;
                    }
                    nextCheckAt = now + ONE_DAY_US;
                }
                else if (CheckLatestRelease())
                {
                    // Spread daily checks by up to one hour to avoid simultaneous release requests
                    nextCheckAt = esp_timer_get_time() + ONE_DAY_US + (esp_random() % 3601) * ONE_SECOND_US;
                }
                else
                {
                    nextCheckAt = esp_timer_get_time() + ONE_HOUR_US;
                }
            }

            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    bool Client::IsPendingVerification() const
    {
        const esp_partition_t* running = esp_ota_get_running_partition();
        esp_ota_img_states_t state = ESP_OTA_IMG_UNDEFINED;
        return running != nullptr && esp_ota_get_state_partition(running, &state) == ESP_OK && state == ESP_OTA_IMG_PENDING_VERIFY;
    }

    bool Client::OpenLatestRelease(esp_https_ota_handle_t& handle, esp_app_desc_t& description)
    {
        esp_http_client_config_t httpConfig = {};
        httpConfig.url = FIRMWARE_URL;
        httpConfig.crt_bundle_attach = esp_crt_bundle_attach;
        httpConfig.timeout_ms = 15000;
        httpConfig.buffer_size = 4096;
        // GitHub redirects to URLs of about 900 characters
        httpConfig.buffer_size_tx = 2048;

        esp_https_ota_config_t otaConfig = {};
        otaConfig.http_config = &httpConfig;

        esp_err_t error = esp_https_ota_begin(&otaConfig, &handle);
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not open release: %s", esp_err_to_name(error));
            return false;
        }

        error = esp_https_ota_get_img_desc(handle, &description);
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not read release header: %s", esp_err_to_name(error));
            esp_https_ota_abort(handle);
            handle = nullptr;
            return false;
        }
        return true;
    }

    bool Client::CheckLatestRelease()
    {
        esp_https_ota_handle_t handle = nullptr;
        esp_app_desc_t latest = {};
        if (!OpenLatestRelease(handle, latest))
        {
            ESP_LOGD(TAG, "Minimum free heap: %lu bytes", static_cast<unsigned long>(esp_get_minimum_free_heap_size()));
            return false;
        }

        if (IsPendingVerification())
        {
            // Reaching GitHub after time synchronization proves the new image can update itself
            esp_https_ota_abort(handle);
            ConfirmRunningImage();
            return true;
        }

        if (strncmp(latest.project_name, PROJECT_NAME, sizeof(latest.project_name)) != 0)
        {
            ESP_LOGE(TAG, "Release belongs to another project: %.32s", latest.project_name);
            esp_https_ota_abort(handle);
            return false;
        }

        Version latestVersion{};
        Version runningVersion{};
        if (!Version::TryParse(latest.version, latestVersion))
        {
            ESP_LOGE(TAG, "Release has an invalid version: %.32s", latest.version);
            esp_https_ota_abort(handle);
            return false;
        }
        Version::TryParse(esp_app_get_description()->version, runningVersion);

        ESP_LOGI(TAG, "Running %s, latest release %s", esp_app_get_description()->version, latest.version);
        if (!latestVersion.IsNewerThan(runningVersion))
        {
            ESP_LOGI(TAG, "Firmware is up to date");
            esp_https_ota_abort(handle);
            return true;
        }

        const uint32_t attempts = GetInstallAttempts(latest.version);
        if (attempts >= MAX_INSTALL_ATTEMPTS)
        {
            ESP_LOGW(TAG, "Version %s failed %lu self-tests; waiting for a newer version", latest.version,
                     static_cast<unsigned long>(attempts));
            esp_https_ota_abort(handle);
            return true;
        }

        Install(handle, latest);
        return false;
    }

    void Client::Install(esp_https_ota_handle_t handle, const esp_app_desc_t& description)
    {
        esp_err_t error = ESP_OK;
        do
        {
            // Continue on the connection used to inspect the image header
            error = esp_https_ota_perform(handle);
        } while (error == ESP_ERR_HTTPS_OTA_IN_PROGRESS);

        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Download failed: %s", esp_err_to_name(error));
            esp_https_ota_abort(handle);
            return;
        }

        // Persist the attempt before selecting the new slot; rollback can then suppress retries
        RecordInstallAttempt(description.version);
        error = esp_https_ota_finish(handle);
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Image validation failed: %s", esp_err_to_name(error));
            return;
        }

        ESP_LOGI(TAG, "Version %.32s installed, restarting", description.version);
        vTaskDelay(pdMS_TO_TICKS(1000));
        esp_restart();
    }

    void Client::ConfirmRunningImage()
    {
        const esp_err_t error = esp_ota_mark_app_valid_cancel_rollback();
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not confirm image: %s", esp_err_to_name(error));
            return;
        }

        ClearInstallAttempts();
        ESP_LOGI(TAG, "Self-test passed, image confirmed");
    }

    void Client::Rollback()
    {
        ESP_LOGE(TAG, "Self-test timed out, rolling back");
        esp_ota_mark_app_invalid_rollback_and_reboot();
    }

    uint32_t Client::GetInstallAttempts(const char* version)
    {
        nvs_handle_t nvs = 0;
        if (nvs_open(NVS_NAMESPACE, NVS_READONLY, &nvs) != ESP_OK)
        {
            return 0;
        }

        char failedVersion[32] = {};
        size_t length = sizeof(failedVersion);
        uint32_t attempts = 0;
        const esp_err_t versionError = nvs_get_str(nvs, VERSION_KEY, failedVersion, &length);
        const esp_err_t attemptsError = nvs_get_u32(nvs, ATTEMPTS_KEY, &attempts);
        nvs_close(nvs);

        if (versionError != ESP_OK || attemptsError != ESP_OK || strncmp(failedVersion, version, sizeof(failedVersion)) != 0)
        {
            return 0;
        }
        return attempts;
    }

    void Client::RecordInstallAttempt(const char* version)
    {
        nvs_handle_t nvs = 0;
        esp_err_t error = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &nvs);
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not open update history: %s", esp_err_to_name(error));
            return;
        }

        const uint32_t attempts = GetInstallAttempts(version) + 1;
        error = nvs_set_str(nvs, VERSION_KEY, version);
        if (error == ESP_OK)
        {
            error = nvs_set_u32(nvs, ATTEMPTS_KEY, attempts);
        }
        if (error == ESP_OK)
        {
            error = nvs_commit(nvs);
        }
        nvs_close(nvs);

        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not save update attempt: %s", esp_err_to_name(error));
        }
    }

    void Client::ClearInstallAttempts()
    {
        nvs_handle_t nvs = 0;
        esp_err_t error = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &nvs);
        if (error == ESP_OK)
        {
            nvs_erase_key(nvs, VERSION_KEY);
            nvs_erase_key(nvs, ATTEMPTS_KEY);
            error = nvs_commit(nvs);
            nvs_close(nvs);
        }
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not clear update history: %s", esp_err_to_name(error));
        }
    }
}
