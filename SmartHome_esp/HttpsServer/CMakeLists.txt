idf_component_register(
    SRCS "HttpsServer.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_https_server
    EMBED_TXTFILES
        "../../certs/servercert.pem"
        "../../certs/prvtkey.pem"
)