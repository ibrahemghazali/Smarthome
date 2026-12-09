idf_component_register(
    SRCS "MqttsClient.c"
    INCLUDE_DIRS "include"
    REQUIRES mqtt
    EMBED_TXTFILES
        "../../certs/ca.crt")