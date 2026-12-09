FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
SRC_URI += "file://mosquitto.conf \
            file://certs/ \
            file://conf.d/ "

do_install:append() {
        install -d ${D}${sysconfdir}/mosquitto
        install -m 0644 ${WORKDIR}/mosquitto.conf ${D}${sysconfdir}/mosquitto/mosquitto.conf
        install -d ${D}${sysconfdir}/mosquitto/certs
        install -m 0644 ${WORKDIR}/certs/* ${D}${sysconfdir}/mosquitto/certs/
        install -d ${D}${sysconfdir}/mosquitto/conf.d
        install -m 0644 ${WORKDIR}/conf.d/* ${D}${sysconfdir}/mosquitto/conf.d/
}