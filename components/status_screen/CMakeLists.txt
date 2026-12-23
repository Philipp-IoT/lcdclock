idf_component_register(SRCS "status_screen.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES "text_screen" "wifi_provisioning_manager"
                    PRIV_REQUIRES "esp_app_format" "esp_netif"
                    )
