SUMMARY = "WiFi Start Application"
LICENSE = "CLOSED"

SRC_URI = "file://dhcpcd.conf \
           file://wpa_supplicant.conf"
S = "${WORKDIR}"
do_install(){
    install -d ${D}${sysconfdir}
    install -m 0644 ${WORKDIR}/wpa_supplicant.conf ${D}${sysconfdir}/wpa_supplicant-wlan0.conf
}