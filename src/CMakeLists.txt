idf_component_register(
    SRCS main.c dht11.c bmp280.c st7735.c
    INCLUDE_DIRS "."
    PRIV_REQUIRES driver esp_wifi nvs_flash esp_event esp_netif mqtt
                  esp_timer esp_rom heap freertos log)
