idf_component_register(
    SRCS "SmartRoom.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES
        esp_driver_gpio
        esp-idf-lib__dht
        MqttsClient
        wifi_sta
)