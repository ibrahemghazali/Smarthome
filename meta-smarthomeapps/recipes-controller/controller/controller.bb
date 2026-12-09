SUMMARY = "this is controller app recipe"
LICENSE = "CLOSED"
SRC_URI = "file://Controller \
           file://controller.service"

S = "${WORKDIR}/Controller"
DEPENDS = "paho-mqtt-cpp nlohmann-json"
inherit cmake systemd
SYSTEMD_SERVICE:${PN} = "controller.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"
do_install:append() {
    install -d ${D}${systemd_unitdir}/system
    install -m 0644 ${WORKDIR}/controller.service ${D}${systemd_unitdir}/system/controller.service
}

