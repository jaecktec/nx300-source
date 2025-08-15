#!/bin/bash

# echo count
if [ ! -e /mnt/ubi1/snap_count ]; then
	BOOT_COUNT=0
	echo $BOOT_COUNT > /mnt/ubi1/snap_count	
else
	read BOOT_COUNT < /mnt/ubi1/snap_count
	BOOT_COUNT=`expr $BOOT_COUNT + 1`
	echo $BOOT_COUNT > /mnt/ubi1/snap_count	
fi

echo""
echo "BOOT_COUNT=$BOOT_COUNT ----------------------"

# sleep 0~5 sec by 0.5 sec.
SLEEP_TIME=$[ ($RANDOM % 11) ]

SLEEP_TIME=`expr $SLEEP_TIME \* 500`

echo "Sleep $SLEEP_TIME msec......................."
usleep `expr $SLEEP_TIME \* 1000`

echo 9 > /sys/devices/platform/d4keys-polled/1shot
poweroff -f
