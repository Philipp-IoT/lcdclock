idf_component_register(SRCS "esp32/SpiTransport.cpp" "esp32/SpiBus.cpp" "esp32/Zlib.cpp" "esp32/ZlibImage.cpp" "portable/Display.cpp"
                    INCLUDE_DIRS "include" "esp32/include"
                    REQUIRES "esp_driver_spi" "esp_driver_gpio" "zlib"
                    )
