idf_component_register(SRCS "WifiProvisioning.cpp"
                    INCLUDE_DIRS "."
                    REQUIRES esp_wifi nvs_flash network_provisioning
                    )
