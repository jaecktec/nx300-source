#!/bin/sh

DEST=../../image/rootfs/usr/sbin

cp -f hostapd/hostapd $DEST/
cp -f hostapd/hostapd_cli $DEST/

cp -f wpa_supplicant/wpa_cli $DEST/
cp -f wpa_supplicant/wpa_passphrase $DEST/
cp -f wpa_supplicant/wpa_supplicant $DEST/

