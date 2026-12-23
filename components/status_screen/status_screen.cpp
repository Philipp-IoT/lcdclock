/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Device status shown during boot
 */

#include "status_screen.hpp"

#include <array>
#include <cstdio>

#include <esp_app_desc.h>
#include <esp_netif.h>

using wifi::provisioning::ProvisioningState;

namespace
{
    uint32_t GetIpAddress()
    {
        esp_netif_ip_info_t ipInfo{};
        esp_netif_t* netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
        if (netif == nullptr || esp_netif_get_ip_info(netif, &ipInfo) != ESP_OK)
        {
            return 0;
        }
        return ipInfo.ip.addr;
    }
}

namespace StatusScreen
{
    bool StatusScreen::Update(bool timeSynced)
    {
        const auto wifiState = mProvisioningManager.GetState();
        const bool isConnected = wifiState == ProvisioningState::CONNECTED;
        const Status status{wifiState, isConnected ? GetIpAddress() : 0, timeSynced};

        if (status == mRenderedStatus)
        {
            return false;
        }

        Render(status);
        mRenderedStatus = status;
        return true;
    }

    void StatusScreen::Render(const Status& status)
    {
        std::array<char, sizeof(esp_app_desc_t::version) + 3> version{};
        snprintf(version.data(), version.size(), "FW %s", esp_app_get_description()->version);

        std::array<char, 16> ipAddress{};
        std::string_view wifi;
        std::string_view detail;
        std::string_view time;

        switch (status.wifiState)
        {
        case ProvisioningState::NOT_INITIALIZED:
            wifi = "WIFI: STARTING";
            break;
        case ProvisioningState::WAITING_FOR_PROVISIONING:
            wifi = "WIFI: SETUP";
            detail = "SCAN THE QR CODE";
            break;
        case ProvisioningState::WAIT_FOR_CONNECTION:
            wifi = "WIFI: CONNECTING";
            break;
        case ProvisioningState::CONNECTED:
        {
            const esp_ip4_addr_t address{status.ipAddress};
            snprintf(ipAddress.data(), ipAddress.size(), IPSTR, IP2STR(&address));
            wifi = "WIFI: CONNECTED";
            detail = ipAddress.data();
            time = status.timeSynced ? "TIME: OK" : "TIME: SYNCING";
            break;
        }
        case ProvisioningState::ERROR:
            wifi = "WIFI: ERROR";
            break;
        }

        const std::array<std::string_view, 6> lines{"LCD CLOCK", version.data(), "", wifi, detail, time};
        mScreen.Generate(lines);
    }
}
