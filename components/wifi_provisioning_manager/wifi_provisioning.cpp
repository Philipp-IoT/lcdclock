/* Wi-Fi Provisioning Manager Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

#include <stdio.h>
#include <string.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/event_groups.h>
#include <freertos/semphr.h>

#include <esp_log.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <esp_system.h>
#include <nvs_flash.h>

#include <network_provisioning/manager.h>
#include <network_provisioning/scheme_ble.h>

#include "qrcode.h"

#include "wifi_provisioning.hpp"

#include "provisioning_events.hpp"

namespace {
    const char *TAG = "prov";
}

namespace wifi::provisioning
{

    void Manager::SetState(ProvisioningState state)
    {
        if (xSemaphoreTake(mStateMutex, portMAX_DELAY) == pdTRUE)
        {
            mState = state;
            xSemaphoreGive(mStateMutex);
        }
        ProvisoningEventDispatcher::OnProvisioningEvent(state);
    }

    ProvisioningState Manager::GetState() const
    {
        auto state = ProvisioningState::ERROR;
        if (xSemaphoreTake(mStateMutex, portMAX_DELAY) == pdTRUE)
        {
            state = mState;
            xSemaphoreGive(mStateMutex);
        }
        return state;
    }

    void Manager::StartTask(bool resetProvisioning)
    {
        mResetProvisioning = resetProvisioning;
        xTaskCreate(TaskFunctionWrapper, "wifi_prov_task", 4096, NULL, 5, &mTaskHandle);
        configASSERT(mTaskHandle != NULL);
    }

    void Manager::TaskFunctionWrapper(void* pvParameters)
    {
        Manager::GetInstance().TaskFunction();
    }

    void Manager::EventHandlerWrapper(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
    {
        if(arg == nullptr)
        {
            // Handle event
        }
        else
        {
            auto* instance = static_cast<Manager*>(arg);
            instance->EventHandler(arg, event_base, event_id, event_data);
        }
    }

    void Manager::TaskFunction()
    {
        Init();
        while (1)
        {
            if (xSemaphoreTake(mResetRequest, pdMS_TO_TICKS(1000)) == pdTRUE)
            {
                PerformReset();
            }
            ESP_LOGV(TAG, "Wi-Fi provisioning task running as class");
        }
    }

    void Manager::Reset()
    {
        xSemaphoreGive(mResetRequest);
    }

    void Manager::PerformReset()
    {
        ESP_LOGW(TAG, "Erasing Wi-Fi credentials and restarting");
        const esp_err_t error = network_prov_mgr_reset_wifi_provisioning();
        if (error != ESP_OK)
        {
            ESP_LOGE(TAG, "Could not erase credentials: %s", esp_err_to_name(error));
            return;
        }
        // A restart is required, the BLE memory needed for provisioning may already be released
        esp_restart();
    }

    void Manager::Init()
    {
        /* Initialize NVS partition */
        esp_err_t ret = nvs_flash_init();
        if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
        {
            /* NVS partition was truncated
             * and needs to be erased */
            ESP_ERROR_CHECK(nvs_flash_erase());

            /* Retry nvs_flash_init */
            ESP_ERROR_CHECK(nvs_flash_init());
        }

        /* Initialize TCP/IP */
        ESP_ERROR_CHECK(esp_netif_init());

        /* Initialize the event loop */
        ESP_ERROR_CHECK(esp_event_loop_create_default());

        /* Register our event handler for Wi-Fi, IP and Provisioning related events */
        ESP_ERROR_CHECK(esp_event_handler_register(NETWORK_PROV_EVENT, ESP_EVENT_ANY_ID, &EventHandlerWrapper, this));
        ESP_ERROR_CHECK(esp_event_handler_register(PROTOCOMM_TRANSPORT_BLE_EVENT, ESP_EVENT_ANY_ID, &EventHandlerWrapper, this));
        ESP_ERROR_CHECK(esp_event_handler_register(PROTOCOMM_SECURITY_SESSION_EVENT, ESP_EVENT_ANY_ID, &EventHandlerWrapper, this));
        ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &EventHandlerWrapper, this));

        /* Initialize Wi-Fi including netif with default config */
        esp_netif_create_default_wifi_sta();
        wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
        ESP_ERROR_CHECK(esp_wifi_init(&cfg));

        /* Configuration for the provisioning manager */
        network_prov_mgr_config_t config = {};
        config.scheme = network_prov_scheme_ble;
        config.scheme_event_handler = NETWORK_PROV_SCHEME_BLE_EVENT_HANDLER_FREE_BTDM;

        /* Initialize provisioning manager with the
         * configuration parameters set above */
        ESP_ERROR_CHECK(network_prov_mgr_init(config));

        bool provisioned = false;

        if (mResetProvisioning)
        {
            network_prov_mgr_reset_wifi_provisioning();
        }
        else
        {
            /* Let's find out if the device is provisioned */
            ESP_ERROR_CHECK(network_prov_mgr_is_wifi_provisioned(&provisioned));
        }
        /* If device is not yet provisioned start provisioning service */
        if (!provisioned)
        {
            ESP_LOGI(TAG, "Starting provisioning");

            /* What is the Device Service Name that we want
             * This translates to :
             *     - Wi-Fi SSID when scheme is wifi_prov_scheme_softap
             *     - device name when scheme is wifi_prov_scheme_ble
             */
            char service_name[12];
            GetDeviceServiceName(service_name, sizeof(service_name));

            /* What is the security level that we want (0, 1, 2):
             *      - NETWORK_PROV_SECURITY_0 is simply plain text communication.
             *      - NETWORK_PROV_SECURITY_1 is secure communication which consists of secure handshake
             *          using X25519 key exchange and proof of possession (pop) and AES-CTR
             *          for encryption/decryption of messages.
             *      - NETWORK_PROV_SECURITY_2 SRP6a based authentication and key exchange
             *        + AES-GCM encryption/decryption of messages
             */
            network_prov_security_t security = NETWORK_PROV_SECURITY_1;

            /* Do we want a proof-of-possession (ignored if Security 0 is selected):
             *      - this should be a string with length > 0
             *      - NULL if not used
             */
            const char* pop = "abcd1234";

            /* This is the structure for passing security parameters
             * for the protocomm security 1.
             */
            network_prov_security1_params_t* sec_params = pop;

            const char* username = NULL;

            /* What is the service key (could be NULL)
             * This translates to :
             *     - Wi-Fi password when scheme is wifi_prov_scheme_softap
             *          (Minimum expected length: 8, maximum 64 for WPA2-PSK)
             *     - simply ignored when scheme is wifi_prov_scheme_ble
             */
            const char* service_key = NULL;

            /* This step is only useful when scheme is wifi_prov_scheme_ble. This will
             * set a custom 128 bit UUID which will be included in the BLE advertisement
             * and will correspond to the primary GATT service that provides provisioning
             * endpoints as GATT characteristics. Each GATT characteristic will be
             * formed using the primary service UUID as base, with different auto assigned
             * 12th and 13th bytes (assume counting starts from 0th byte). The client side
             * applications must identify the endpoints by reading the User Characteristic
             * Description descriptor (0x2901) for each characteristic, which contains the
             * endpoint name of the characteristic */
            uint8_t custom_service_uuid[] = {
                /* LSB <---------------------------------------
                 * ---------------------------------------> MSB */
                0xb4,
                0xdf,
                0x5a,
                0x1c,
                0x3f,
                0x6b,
                0xf4,
                0xbf,
                0xea,
                0x4a,
                0x82,
                0x03,
                0x04,
                0x90,
                0x1a,
                0x02,
            };

            /* If your build fails with linker errors at this point, then you may have
             * forgotten to enable the BT stack or BTDM BLE settings in the SDK (e.g. see
             * the sdkconfig.defaults in the example project) */
            network_prov_scheme_ble_set_service_uuid(custom_service_uuid);

            /* Do not stop and de-init provisioning even after success,
             * so that we can restart it later. */
#ifdef CONFIG_EXAMPLE_REPROVISIONING
            network_prov_mgr_disable_auto_stop(1000);
#endif
            /* Start provisioning service */
            ESP_ERROR_CHECK(network_prov_mgr_start_provisioning(security, (const void*)sec_params, service_name, service_key));

            /* Print QR code for provisioning */
            PrintQrCode(service_name, username, pop, PROV_TRANSPORT_BLE);

            // Announced last, the QR code string is read by other tasks in this state
            SetState(ProvisioningState::WAITING_FOR_PROVISIONING);
        }
        else
        {
            ESP_LOGI(TAG, "Already provisioned, starting Wi-Fi STA");
            SetState(ProvisioningState::WAIT_FOR_CONNECTION);

            /* We don't need the manager as device is already provisioned,
             * so let's release it's resources */
            network_prov_mgr_deinit();

            ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &EventHandlerWrapper, this));
            /* Start Wi-Fi station */
            StartSta();
        }
    }

    void Manager::StartSta()
    {
        /* Start Wi-Fi in station mode */
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        ESP_ERROR_CHECK(esp_wifi_start());
    }

    void Manager::GetDeviceServiceName(char *service_name, size_t max)
    {
        uint8_t eth_mac[6];
        const char *ssid_prefix = "PROV_";
        esp_wifi_get_mac(WIFI_IF_STA, eth_mac);
        snprintf(service_name, max, "%s%02X%02X%02X",
                 ssid_prefix, eth_mac[3], eth_mac[4], eth_mac[5]);
    }

    void Manager::PrintQrCode(const char* name, const char* username, const char* pop, const char* transport)
    {
        if (!name || !transport)
        {
            ESP_LOGW(TAG, "Cannot generate QR code payload. Data missing.");
            return;
        }
        char payload[150] = {0};
        if (pop)
        {
            snprintf(payload, sizeof(payload),
                     "{\"ver\":\"%s\",\"name\":\"%s\""
                     ",\"pop\":\"%s\",\"transport\":\"%s\"}",
                     PROV_QR_VERSION, name, pop, transport);
        }
        else
        {
            snprintf(payload, sizeof(payload),
                     "{\"ver\":\"%s\",\"name\":\"%s\""
                     ",\"transport\":\"%s\"}",
                     PROV_QR_VERSION, name, transport);
        }
#ifdef CONFIG_EXAMPLE_PROV_SHOW_QR
        ESP_LOGI(TAG, "Scan this QR code from the provisioning application for Provisioning.");
        esp_qrcode_config_t cfg = ESP_QRCODE_CONFIG_DEFAULT();
        esp_qrcode_generate(&cfg, payload);
#endif /* CONFIG_APP_WIFI_PROV_SHOW_QR */
        ESP_LOGI(TAG, "If QR code is not visible, copy paste the below URL in a browser.\n%s?data=%s", QRCODE_BASE_URL, payload);

        if (xSemaphoreTake(mStateMutex, portMAX_DELAY) == pdTRUE)
        {
            mQrCodeString = std::string{payload};
            xSemaphoreGive(mStateMutex);
        }
    }

    void Manager::EventHandler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
    {
        if (event_base == NETWORK_PROV_EVENT)
        {
            switch (event_id)
            {
            case NETWORK_PROV_START:
                ESP_LOGI(TAG, "Provisioning started");
                break;
            case NETWORK_PROV_WIFI_CRED_RECV:
            {
                wifi_sta_config_t* wifi_sta_cfg = (wifi_sta_config_t*)event_data;
                ESP_LOGI(TAG, "Received Wi-Fi credentials for SSID %s", (const char*)wifi_sta_cfg->ssid);
                break;
            }
            case NETWORK_PROV_WIFI_CRED_FAIL:
            {
                network_prov_wifi_sta_fail_reason_t* reason = (network_prov_wifi_sta_fail_reason_t*)event_data;
                ESP_LOGE(TAG,
                         "Provisioning failed!\n\tReason : %s"
                         "\n\tPlease reset to factory and retry provisioning",
                         (*reason == NETWORK_PROV_WIFI_STA_AUTH_ERROR) ? "Wi-Fi station authentication failed" : "Wi-Fi access-point not found");
                /* Reset the state machine on provisioning failure.
                 * This is enabled by the CONFIG_EXAMPLE_RESET_PROV_MGR_ON_FAILURE configuration.
                 * It allows the provisioning manager to retry the provisioning process
                 * based on the number of attempts specified in wifi_conn_attempts. After attempting
                 * the maximum number of retries, the provisioning manager will reset the state machine
                 * and the provisioning process will be terminated.
                 */
                network_prov_mgr_reset_wifi_sm_state_on_failure();
                break;
            }
            case NETWORK_PROV_WIFI_CRED_SUCCESS:
                ESP_LOGI(TAG, "Provisioning successful");
                break;
            case NETWORK_PROV_END:
            {
                /* De-initialize manager once provisioning is finished */
                network_prov_mgr_deinit();

                /* From now on this class has to keep the connection alive */
                ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &EventHandlerWrapper, this));

                /* The connection may have been lost before the handler was registered */
                wifi_ap_record_t accessPoint;
                if (esp_wifi_sta_get_ap_info(&accessPoint) != ESP_OK)
                {
                    SetState(ProvisioningState::WAIT_FOR_CONNECTION);
                    esp_wifi_connect();
                }
                break;
            }
            default:
                break;
            }
        }
        else if (event_base == WIFI_EVENT)
        {
            switch (event_id)
            {
            case WIFI_EVENT_STA_START:
                esp_wifi_connect();
                break;
            case WIFI_EVENT_STA_DISCONNECTED:
                ESP_LOGI(TAG, "Disconnected. Connecting to the AP again...");
                if(arg != nullptr)
                {
                    Manager* instance = static_cast<Manager*>(arg);
                    instance->SetState(ProvisioningState::WAIT_FOR_CONNECTION);
                }
                esp_wifi_connect();
                break;
            default:
                break;
            }
        }
        else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
        {
            ip_event_got_ip_t* event = (ip_event_got_ip_t*)event_data;
            ESP_LOGI(TAG, "Connected with IP Address:" IPSTR, IP2STR(&event->ip_info.ip));
            if(arg != nullptr)
            {
                Manager* instance = static_cast<Manager*>(arg);
                instance->SetState(ProvisioningState::CONNECTED);
            }
        }
        else if (event_base == PROTOCOMM_TRANSPORT_BLE_EVENT)
        {
            switch (event_id)
            {
            case PROTOCOMM_TRANSPORT_BLE_CONNECTED:
                ESP_LOGI(TAG, "BLE transport: Connected!");
                break;
            case PROTOCOMM_TRANSPORT_BLE_DISCONNECTED:
                ESP_LOGI(TAG, "BLE transport: Disconnected!");
                break;
            default:
                break;
            }
        }
        else if (event_base == PROTOCOMM_SECURITY_SESSION_EVENT)
        {
            switch (event_id)
            {
            case PROTOCOMM_SECURITY_SESSION_SETUP_OK:
                ESP_LOGI(TAG, "Secured session established!");
                break;
            case PROTOCOMM_SECURITY_SESSION_INVALID_SECURITY_PARAMS:
                ESP_LOGE(TAG, "Received invalid security parameters for establishing secure session!");
                break;
            case PROTOCOMM_SECURITY_SESSION_CREDENTIALS_MISMATCH:
                ESP_LOGE(TAG, "Received incorrect username and/or PoP for establishing secure session!");
                break;
            default:
                break;
            }
        }
    }
}
