idf_component_register(SRCS "esp32/Transport.cpp" "portable/Display.cpp"
                    INCLUDE_DIRS "include" "esp32/include"
                    REQUIRES "esp_driver_spi" "esp_driver_gpio"
                    )
