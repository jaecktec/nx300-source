#!/bin/sh
mdev -s
ubiattach /dev/ubi_ctrl -m 4
mdev -s
mount -t ubifs /dev/ubi0_0 /mnt/ubi0

