/*
 * Project Name: Storage Management
 *
 * Copyright 2011 by Samsung Electronics, Inc.
 * All rights reserved.
 *
 * Project Description:
 *   Storage Management for Camera system. 
 * Author:
 *   Nandan Chaturbhuj (n.chaturbhuj@samsung.com)
*/

#ifndef _C_STORAGE_CONFIG_H_
#define _C_STORAGE_CONFIG_H_

#ifndef NULL
	#define NULL 0L
#endif

enum eStorageConstants
{
	DEFAULT_SECTOR_SIZE = 512
};

enum eStorageID
{
	STORAGE_ID_NONE 	= 0,		/* Not exist */
	STORAGE_ID_NAND 	= 1,		/* NAND */
	STORAGE_ID_CARD 	= 2, 	/* CARD */
	STORAGE_ID_USB	= 3,  	/* USB */
	STORAGE_ID_CHARGER = 4,  	/* USB CHARGER*/
	STORAGE_ID_HDMI	= 5,  	/* HDMI */
	STORAGE_ID_ROM	= 6,  	/* ROM */
	STORAGE_ID_ALL	= 7
};


enum eFileSystemType
{
	STORAGE_FAT16 = 0,
	STORAGE_FAT32  = 1,
	STORAGE_EXFAT = 2,
	STORAGE_INVALID = -1
};

enum eStorageError
{
	STORAGE_ER_NO_ERROR = 0,
	STORAGE_ER_MEDIA_ERROR = 1,
	STORAGE_ER_NEED_FORMAT_ERROR = 2,
	STORAGE_ER_MEDIA_NOT_SUPPORTED = 3
};



#define DEFAULT_SD_FILESYSTEM "vfat"
#define PREFERED_SD_FILESYSTEM "exfat"

#ifdef __arm__
	#define CARD_MOUNT_POINT "/mnt/mmc"
	#define CARD_DEVICE "/dev/mmcblk0"
	#define CARD_DEVICE_PARTITION "/dev/mmcblk0p1"
#else
	#define CARD_MOUNT_POINT "/media/disk"
	#define CARD_DEVICE "/dev/sdc"
	#define CARD_DEVICE_PARTITION "/dev/sdc1"
#endif
#define USB_DEVICE "usb"
#define CHARGER_DEVICE "charger1"

#define JACK_TAG "jack"
#define HDMI_TAG "drime4-drm"
#define SYS_FILE					"/sys/bus/platform/devices/jack/"
#define MMC_SYS_FILE			SYS_FILE "mmc_online"
#define USB_SYS_FILE			SYS_FILE "usb_online"
#define CHARGER_SYS_FILE			SYS_FILE "charger1_online"
#define PLATFORM_SYS_FILE		"/sys/devices/platform/dw_mmc_sdcard.0/"
#define PROTECT_CARD_SYS_FILE	PLATFORM_SYS_FILE "protect_card"
#define MEDIA_ERROR_SYS_FILE	PLATFORM_SYS_FILE "media_error"
#define SUPPORT_CARD_SYS_FILE	PLATFORM_SYS_FILE "support_card"

#define CARD_SCRIPT				"auto_run.sh"
#define WIFI_SCRIPT				"wlan.sh"
#define CARD_SCRIPT_FILE		CARD_MOUNT_POINT "/" CARD_SCRIPT
#define WIFI_SCRIPT_FILE		"/usr/bin/wlan.sh"



#endif //_C_STORAGE_CONFIG_H_

