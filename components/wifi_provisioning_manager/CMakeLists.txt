idf_component_register(SRCS "WifiProvisioning.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES esp_wifi nvs_flash network_provisioning
                    )
