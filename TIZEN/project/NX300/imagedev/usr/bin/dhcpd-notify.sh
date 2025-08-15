#!/bin/sh
# Dump DHCP lease data: MAC IP Time
dumpleases | awk '$1!="Mac" {print $1, $2}' > /tmp/dhcp-client-table

#Update vconf value to notify wifi-direct
LEASES=$(vconftool get -t int memory/private/wifi_direct_manager/dhcp_ip_lease | awk '{print $4}')
LEASES=$(($LEASES + 1))
vconftool set -t int memory/private/wifi_direct_manager/dhcp_ip_lease $LEASES

