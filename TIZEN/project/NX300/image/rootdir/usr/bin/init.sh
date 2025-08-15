#!/bin/sh

init_script() {


# 1-mtd/1-vol
ubivol=/dev/ubi1_0
datapath=/mnt/ubi1/data

# mtd6 had been already attached in rcS
ubiattach -p /dev/mtd6 -d 1 2>/dev/null
if [ $? -ne 0 ]; then
	echo "[S] ubi attach already done (/dev/ubi1) "
else
	ubiattach -p /dev/mtd6 -d 1
	if [ $? -ne 0 ]; then
	    echo "[E] Error in ubi attach !!"
	    exit
	else
	    echo "[S] ubi attach passed "
	fi
fi

mkdir -p $datapath

# ubi1 had been already mounted in rcS
if [	"` df | grep $ubivol`"	!= ""	]; then
	echo "[S] mount ubi volume already done ($ubivol) "
else
	mdev -s
	mount -t ubifs $ubivol /mnt/ubi1/
	if [ $? -ne 0 ]; then 
	    echo "[E] Error in mount ubi volume !!"
	    exit
	else
	    echo "[S] mount ubi volume passed "
	fi
fi


# move rw data to rw partition.
rwdata="/opt/dbspace"
for i in $rwdata; do
	rm -rf $datapath/$i
	mkdir -p $datapath/$i
	(cd $i && cp -a . $datapath/$i)
	if [ $? -ne 0 ]; then
		echo "[E] Error in copy $i !!"
		exit
	else
		echo "[S] copy $i passed "
		rm -rf $i
	fi	
	ln -s $datapath/$i $i
	if [ $? -ne 0 ]; then
		echo "[E] Error in make $i symlink!!"	
		exit
	else
		echo "[S] make $i symlink "
	fi	
done

umount /mnt/ubi1/
if [ $? -ne 0 ]; then
    echo "[E] Error in umount /mnt/ubi1/!!"
    exit
else
    echo "[S] umount /mnt/ubi1/ "
fi

ubidetach -p /dev/mtd6
if [ $? -ne 0 ]; then
    echo "[E] Error in ubidetach -p /dev/mtd6!!"
    exit
else
    echo "[S] ubidetach -p /dev/mtd6 "
fi

if [ ! -e /opt/etc/X11/xorg.conf.d ]; then
    ln -s /opt/etc/X11/xorg.conf.d.default /opt/etc/X11/xorg.conf.d
fi


touch /inited
}

if ! [ -e /inited ]; then
	init_script
fi

sync
sync
sync

