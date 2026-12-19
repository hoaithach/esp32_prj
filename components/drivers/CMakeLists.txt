idf_component_register(
    SRCS "status_led.cpp" "button.cpp" "display.cpp" "speaker.cpp" "microphone.cpp"
    INCLUDE_DIRS "include"
    REQUIRES esp_driver_gpio esp_driver_spi esp_driver_i2s esp_lcd freertos os
    PRIV_REQUIRES log esp_rom heap
)
