#!/bin/sh

#insmod /lib/modules/zram.ko num_devices=1
#if [ $? -ne 0 ]
#then
#    echo "!! Error in insmod zram.ko !!"
#    exit
#else
#    echo "insmod passed"
#fi
#sleep 1

mdev -s
ls /dev/zram0

echo "Set RAMZ size"
echo $((30*1024*1024)) > /sys/block/zram0/disksize

mkswap /dev/zram0
if [ $? -ne 0 ]
then
    echo "!! Error in mkswap zram0 !!"
    exit
else
    echo "mkswap zram0 passed"
fi

swapon /dev/zram0
if [ $? -ne 0 ]
then
    echo "!! Error in swapon zram0 !!"
    exit
else
    echo "swapon zram0 passed"
fi


flash_erase /dev/mtd5 0 0
if [ $? -lt 0 ]
then
    echo "!! Error in flash_erase !!"
    exit
else
    echo "flash_erase passed"
fi

mkswap /dev/mtdblock5
if [ $? -ne 0 ]
then
    echo "!! Error in mkswap mtdblock5 !!"
    exit
else
    echo "mkswap mtdblock5 passed"
fi

swapon /dev/mtdblock5
if [ $? -ne 0 ]
then
    echo "!! Error in swapon mtdblock5 !!"
    exit
else
    echo "swapon mtdblock5 passed"
fi

export HIB=a
#export OMX_CONFIG=/opt/etc/gst-openmax.conf
#export DISPLAY=:0
# rw partition is mounted in /etc/init.d/rcS
umount /mnt/ubi1
ubidetach -p /dev/mtd6
mount -o ro,remount /
if [ $? -ne 0 ]
then
    echo "!! Error in read-only remount !!"
    exit
else
    echo "read-only remount passed"
fi
startx
sleep 1

di-camera-app 1 &
