/**
 * @file
 * @date 2025-07-13
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief ESP IDF specific provisioning events
 */
#pragma once

#include "esp_event.h"
#include "provisioning_state.hpp"

namespace
{
    ESP_EVENT_DECLARE_BASE(WIFI_PROVISIONING_EVENT);
}

namespace wifi::provisioning
{

    /// Event dispatcher for provisioning events
    class ProvisoningEventDispatcher
    {
    public:
        /**
         * @brief Triggers a provisioning event.
         *
         * @param newState New provisioning state
         */
        static void OnProvisioningEvent(ProvisioningState newState);
    };

    static ProvisioningState GetProvisioningStateFromEvent(int32_t eventId)
    {
        return static_cast<ProvisioningState>(eventId);
    }
}
