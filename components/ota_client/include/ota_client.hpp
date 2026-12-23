/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Automatic firmware updates from the latest GitHub release
 */

#pragma once

#include <atomic>

#include "esp_app_desc.h"
#include "esp_https_ota.h"

namespace Ota
{
    /**
     * @brief Checks GitHub releases and manages OTA installation and rollback
     *
     * The task starts during boot so a pending image cannot exceed its self-test
     * deadline. Network access remains disabled until the clock is synchronized.
     */
    class Client
    {
    public:
        /**
         * @brief There can only be one OTA client. Return the instance.
         *
         * @return Client& OTA client instance
         */
        static Client& GetInstance();

        /// Start the OTA task and its self-test deadline. Safe to call more than once.
        void StartTask();

        /// Allow release checks after Wi-Fi and time synchronization have completed
        void NotifyOnline();

    private:
        Client() = default;
        // Delete copy, copy assign, move and move assign constructors
        Client(const Client&) = delete;
        Client& operator=(const Client&) = delete;
        Client(Client&&) = delete;
        Client& operator=(Client&&) = delete;

        // Static wrapper function that adopts the C-style function pointer
        static void TaskFunctionWrapper(void* parameters);

        // The task function that runs in the task. Does not return.
        void TaskFunction();

        // Check whether the bootloader expects this running image to confirm itself
        bool IsPendingVerification() const;

        // Read the newest release and install it when its numeric version is newer
        bool CheckLatestRelease();

        // Open a release and read its descriptor without writing to the OTA partition
        bool OpenLatestRelease(esp_https_ota_handle_t& handle, esp_app_desc_t& description);

        // Download and validate the remaining image, then select its slot and restart
        void Install(esp_https_ota_handle_t handle, const esp_app_desc_t& description);

        // Confirm a pending image after its release-header self-test succeeds
        void ConfirmRunningImage();

        // Reject a pending image and restart into the previous application
        void Rollback();

        // Manage the failed release version and its installation count in NVS
        void RecordInstallAttempt(const char* version);
        void ClearInstallAttempts();
        uint32_t GetInstallAttempts(const char* version);

        std::atomic<bool> mTaskStarted{false};  ///< Guard against creating duplicate OTA tasks
        std::atomic<bool> mOnline{false};       ///< Set only after Wi-Fi and time are ready
    };
}
