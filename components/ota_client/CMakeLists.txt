idf_component_register(SRCS "ota_client.cpp" "version.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES bootloader_support esp_https_ota
                    PRIV_REQUIRES app_update mbedtls nvs_flash esp_hw_support esp_timer
                    )
