#!/bin/sh
mdev -s
mount -t vfat /dev/mmcblk0p1 /mnt/mmc
flash_erase /dev/mtd4 0 0
cd /mnt/mmc
ubiformat /dev/mtd4 -y -f platform.img
ubiattach /dev/ubi_ctrl -m 4
mdev -s
mount -t ubifs /dev/ubi0_0 /mnt/ubi0

