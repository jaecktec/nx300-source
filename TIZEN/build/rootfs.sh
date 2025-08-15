#!/bin/sh
# Execute cmd on rootfs.
#
# Hyeog Man Kwon
# 2012-07-06
#

BUILD_TOP="$PWD"
PRODUCT_TOP="`realpath $BUILD_TOP/..`"
TARGET_BSP_PATH=$PRODUCT_TOP/build/config/sbs

if [ "$1" = "-p" ]; then
	ROOTFS_PATH="../project/$2/image"
	TARGET_BSP="`echo "slp-$2" | tr [:upper:] [:lower:]`"
else
	ROOTFS_PATH="../image"
	GLOBAL_DOT_CONFIG="$BUILD_TOP/.config"
	TARGET_BSP=slp-"`grep CONFIG_PROJECT $GLOBAL_DOT_CONFIG | \
		grep -v '\# CONFIG_PROJECT' | sed -e s/^CONFIG_PROJECT_// | sed -e s/=y// | tr [:upper:] [:lower:]`"
fi

#echo $ROOTFS_PATH
#echo $TARGET_BSP

if [ "$1" = "-p" ]; then
	sbs --execute-rootfs "SLPCAM-`date +%Y%m%d`" --board-path $TARGET_BSP_PATH -B $TARGET_BSP -p `realpath $ROOTFS_PATH`
else
	sbs --execute-rootfs "SLPCAM-`date +%Y%m%d`" --board-path $TARGET_BSP_PATH -B $TARGET_BSP -p `realpath $ROOTFS_PATH` --rootfs-params "$@"
fi

