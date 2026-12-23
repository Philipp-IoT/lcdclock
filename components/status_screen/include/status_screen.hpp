/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Device status screen
 */

#pragma once

#include <cstdint>
#include <optional>

#include "ITextScreen.hpp"
#include "provisioning_state.hpp"

namespace StatusScreen
{
    /// Everything that can change on the screen
    struct Status
    {
        wifi::provisioning::ProvisioningState wifiState;
        uint32_t ipAddress;  ///< Only shown while connected
        bool timeSynced;

        bool operator==(const Status&) const = default;
    };

    /// Renders the firmware version and the given status to a text screen
    class StatusScreen
    {
    public:
        explicit StatusScreen(TextScreen::ITextScreen& screen)
            : mScreen(screen) {}

        /**
         * @brief Render the status, only if it changed since the last rendering
         *
         * @param status Status to show
         * @return True if the screen content changed and has to be written to a display
         */
        bool Update(const Status& status);

        /// Forget the last rendering, so the next Update() renders even without a change
        void Invalidate()
        {
            mRenderedStatus.reset();
        }

    private:
        void Render(const Status& status);

        TextScreen::ITextScreen& mScreen;
        std::optional<Status> mRenderedStatus;  ///< Status of the last rendering
    };
}
