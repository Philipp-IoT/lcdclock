#pragma once

#include <atomic>

#include "esp_app_desc.h"
#include "esp_https_ota.h"

namespace Ota
{
    class Client
    {
    public:
        static Client& GetInstance();

        void StartTask();
        void NotifyOnline();

    private:
        Client() = default;

        static void TaskFunctionWrapper(void* parameters);
        void TaskFunction();
        bool IsPendingVerification() const;
        bool CheckLatestRelease();
        bool OpenLatestRelease(esp_https_ota_handle_t& handle, esp_app_desc_t& description);
        void Install(esp_https_ota_handle_t handle, const esp_app_desc_t& description);
        void ConfirmRunningImage();
        void Rollback();
        void RecordInstallAttempt(const char* version);
        void ClearInstallAttempts();
        uint32_t GetInstallAttempts(const char* version);

        std::atomic<bool> mTaskStarted{false};
        std::atomic<bool> mOnline{false};
    };
}
