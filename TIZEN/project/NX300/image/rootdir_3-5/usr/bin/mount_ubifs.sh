#!/bin/sh

ubiattach /dev/ubi_ctrl -m 6
ubiattach /dev/ubi_ctrl -m 7

mdev -s
sleep 1

mount -t ubifs /dev/ubi1_0 /mnt/ubi1
mount -t ubifs /dev/ubi2_0 /mnt/ubi2
