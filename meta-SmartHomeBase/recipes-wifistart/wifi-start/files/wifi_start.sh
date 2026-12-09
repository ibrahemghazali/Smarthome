#!/bin/sh
# wpa_passphrase G900 '"a#a*18QA"' | sed '/#psk/d; /ssid=/a\	key_mgmt=WPA-PSK' > /etc/wpa_supplicant.conf
# wpa_supplicant -B -i wlan0 -c /etc/wpa_supplicant.conf -D nl80211
# wpa_cli -i wlan0 status
# sleep 5