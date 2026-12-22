idf_component_register(SRCS "wifi_provisioning.cpp" "provisioning_events.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES esp_wifi nvs_flash network_provisioning
                    )
