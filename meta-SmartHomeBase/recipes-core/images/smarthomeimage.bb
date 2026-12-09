include recipes-core/images/core-image-minimal.bb

IMAGE_INSTALL += " \
    iw \
    ttf-dejavu-sans \ 
    ttf-dejavu-sans-mono \
    ttf-dejavu-common \
    fontconfig \
    wpa-supplicant \
    hostapd \
    wireless-regdb-static \
    mosquitto \
    paho-mqtt-cpp \
    qtbase \
    qtbase-plugins \
    qtwayland \
    qtwayland-plugins \
    dhcpcd \
    wifi-start \
    nlohmann-json \
    mqtt-certs"

MY_IMAGE_DEBUG_INSTALL:append = "${@bb.utils.contains('MACHINE', 'qemux86-64', ' vim ', '', d)}"
MY_IMAGE_DEBUG_FEATURES:append = "${@bb.utils.contains('MACHINE', 'qemux86-64', ' ssh-server-dropbear', '', d)}"
IMAGE_FEATURES:append = "${MY_IMAGE_DEBUG_FEATURES}"
IMAGE_INSTALL:append = "${MY_IMAGE_DEBUG_INSTALL}"
