SUMMARY = "this is the gui recipe for smart home application"
LICENSE = "CLOSED"
SRC_URI = "file://GUI/ \
           file://gui.service"


S = "${WORKDIR}/GUI"
DEPENDS = " qtbase qtwayland nlohmann-json "

inherit qt6-cmake systemd

SYSTEMD_SERVICE:${PN} = "gui.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${systemd_unitdir}/system
    install -m 0644 ${WORKDIR}/gui.service ${D}${systemd_unitdir}/system/gui.service
}
