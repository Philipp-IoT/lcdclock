/**
 * @file
 * @date 2025-07-13
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief ESP event definitions for WiFi provisioning
 */

#include "provisioning_events.hpp"

namespace{
    ESP_EVENT_DEFINE_BASE(WIFI_PROVISIONING_EVENT);
}

namespace wifi::provisioning
{

    void ProvisoningEventDispatcher::OnProvisioningEvent(ProvisioningState newState)
    {
        esp_event_post(WIFI_PROVISIONING_EVENT, static_cast<int32_t>(newState), nullptr, 0, portMAX_DELAY);
    }

}
