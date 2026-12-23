idf_component_register(SRCS "main.cpp" "application.cpp"
                       INCLUDE_DIRS "."
                       REQUIRES button
                                esp_driver_gpio
                                esp_driver_ledc
                                ota_client
                                qr_screen
                                status_led
                                status_screen
                                text_screen
                                st7789v
                                theme_lcd
                                theme_nixie
                                wifi_provisioning_manager)
