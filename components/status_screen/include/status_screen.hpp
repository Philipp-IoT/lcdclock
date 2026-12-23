/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Device status shown during boot
 */

#pragma once

#include <cstdint>
#include <optional>

#include "ITextScreen.hpp"
#include "wifi_provisioning.hpp"

namespace StatusScreen
{
    /// Collects firmware, Wi-Fi and time information and renders it to a text screen
    class StatusScreen
    {
    public:
        StatusScreen(TextScreen::ITextScreen& screen, const wifi::provisioning::Manager& provisioningManager)
            : mScreen(screen), mProvisioningManager(provisioningManager) {}

        /**
         * @brief Collect the current status, renders only if it changed
         *
         * @param timeSynced True once the clock has received the time
         * @return True if the screen content changed and has to be written to a display
         */
        bool Update(bool timeSynced);

        /// Forget the last rendering, so the next Update() renders even without a change
        void Invalidate()
        {
            mRenderedStatus.reset();
        }

    private:
        /// Everything that can change on the screen
        struct Status
        {
            wifi::provisioning::ProvisioningState wifiState;
            uint32_t ipAddress;
            bool timeSynced;

            bool operator==(const Status&) const = default;
        };

        void Render(const Status& status);

        TextScreen::ITextScreen& mScreen;
        const wifi::provisioning::Manager& mProvisioningManager;
        std::optional<Status> mRenderedStatus;  ///< Status of the last rendering
    };
}
