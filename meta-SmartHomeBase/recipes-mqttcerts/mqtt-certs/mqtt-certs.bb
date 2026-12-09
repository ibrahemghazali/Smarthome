SUMMARY = "Mqtt certificates baae"
LICENSE = "CLOSED"
SRC_URI = "file://certs/"

S = "${WORKDIR}"


do_install() {
    install -d ${D}${sysconfdir}/certs
    install -m 0644 ${WORKDIR}/certs/* ${D}${sysconfdir}/certs/
}
