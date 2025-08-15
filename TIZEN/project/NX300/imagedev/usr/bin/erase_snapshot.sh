#!/bin/sh

echo "Erasing snapshot image (/dev/mtd9)..."
flash_erase /dev/mtd9 0 0

echo "Erasing page cache list (/dev/mtd5)..."
flash_erase /dev/mtd5 0 0

if [ -e /mnt/ubi1/fw/snapshot ]; then
	echo "Clear snapshot request..."
	rm -rf /mnt/ubi1/fw/snapshot 2>/dev/null
	sync
fi

echo "Done. Restarting system..."
reboot -f
