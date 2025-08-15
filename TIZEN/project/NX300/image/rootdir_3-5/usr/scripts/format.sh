#!/bin/bash
# format script

# ----------------------------------------
dev_name="`mount | grep mmc | awk ' { print $1 } '`"

if [ "$dev_name" ]; then
	umount $dev_name
	mkfs.exfat -t exfat $dev_name
	mount $dev_name /sdcard/
fi
