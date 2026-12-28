idf_component_register(SRCS "StatusScreen.cpp"
                    INCLUDE_DIRS "."
                    REQUIRES "text_screen" "wifi_provisioning_manager"
                    PRIV_REQUIRES "esp_app_format" "esp_netif"
                    )
