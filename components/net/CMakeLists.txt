# Tầng services (mạng): WiFi. Tách riêng để app không dùng mạng thì không kéo WiFi vào firmware.
idf_component_register(
    SRCS "wifi_scanner.cpp"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES esp_wifi esp_netif esp_event nvs_flash log
)
