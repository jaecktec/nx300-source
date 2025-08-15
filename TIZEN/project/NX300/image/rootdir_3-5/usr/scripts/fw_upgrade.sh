#!/bin/bash

sleep 10

if [ -e /mnt/ubi1/fw/upgrade_done ]; then
	fw_upgrade_start nx300.bin
fi
