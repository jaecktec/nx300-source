/*-----------------------------------------------------------------------*/
/* Low level disk I/O module skeleton for FatFs     (C)ChaN, 2007        */
/*-----------------------------------------------------------------------*/
/* This is a stub disk I/O module that acts as front end of the existing */
/* disk I/O modules and attach it to FatFs module with common interface. */
/*-----------------------------------------------------------------------*/

#include "diskio.h"

#include "tff.h"
#include "sdmmc.h" 

/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
DSTATUS disk_initialize (
	BYTE drv				/* Physical drive nmuber (0..) */
)
{
	DSTATUS stat = 0;
	int result;

#if 0	/* add by geunjae.yu */
	switch ( drv ) {
	case ATA:
		result = ATA_disk_initialize();
		// translate the reslut code here
		if (result == ATA_ERROR_NO_ERROR) {
			stat = RES_OK;
		} else {
			stat = RES_NOTRDY;
		}
		break;

	case MMC:
#endif		
		//dwcmob_enable_debug_msg(FALSE);
		result = MMC_disk_initialize();  /* Updated by Ji-hun Kwak in September 30th, 2008 */
		//dwcmob_enable_debug_msg(TRUE);

		// translate the reslut code here
		if ( result == CARDSTATE_TRAN ) {
			stat = 0;
		} else if ( result == CARDSTATE_EMPTY ) {
			stat = STA_NODISK | STA_NOINIT;
		} else {
			stat = STA_NOINIT;
		}
//		FDEBUG("\nMMC_%s(), stat=%d\n", __FUNCTION__, stat);

#if 0	/* add by geunjae.yu */
		break;

	case USB:
		//result = USB_disk_initialize();
		// translate the reslut code here

		//return stat;
		break;

	}

#endif		

	return stat;	
}



/*-----------------------------------------------------------------------*/
/* Return Disk Status                                                    */
DSTATUS disk_status (
	BYTE drv		/* Physical drive nmuber (0..) */
)
{
	DSTATUS stat = STA_NOINIT;
	int result;

#if 0	/* add by geunjae.yu */
	switch (drv) {
	case ATA :
		result = ATA_disk_status();
		// translate the reslut code here
		if (result == ATA_ERROR_NO_ERROR) {
			stat = RES_OK;
		} else {
			stat = RES_NOTRDY;
		}
		break;
	case MMC :
#endif
		result = MMC_disk_status();
		// translate the reslut code here
		if ( result == CARDSTATE_TRAN ) {
			stat = 0;
		} else if ( result == CARDSTATE_EMPTY ) {
			stat = STA_NODISK | STA_NOINIT;
		} else {
			stat = STA_NOINIT;
		}
//		FDEBUG("\nMMC_%s(), stat=%d\n", __FUNCTION__, stat);
#if 0	/* add by geunjae.yu */
		break;

	case USB :
//		result = USB_disk_status();
		// translate the reslut code here
		break;
	}
#endif

	return stat;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
DRESULT disk_read (
	BYTE drv,		/* Physical drive nmuber (0..) */
	BYTE *buff,		/* Data buffer to store read data */
	DWORD sector,	/* Sector address (LBA) */
	//BYTE count		/* Number of sectors to read (1..255) */
	USHORT count  // jihun.kwak
)
{
	DRESULT  res = RES_PARERR;
	int  result;

#if 0	/* add by geunjae.yu */
	switch (drv) {
	case ATA :
		result = ATA_disk_read(buff, sector, (BYTE) count);
		// translate the reslut code here
		if (result == ATA_ERROR_NO_ERROR) {
			res = RES_OK;
		} else {
			res = RES_NOTRDY;
		}
		break;

	case MMC :
#endif
		result = MMC_disk_read(buff, sector, count);
		// translate the reslut code here
		if ( result == ERR_NONE ) {
			res = RES_OK;
		} else if ( result == ERR_ERROR ) {
			res = RES_ERROR;
		} else if ( result == ERR_WP_VIOLATION ) {
			res = RES_WRPRT;
		} else if ( result == ERR_CARDNOTREADY ) {
			res = RES_NOTRDY;
		} else if ( result == ERR_PARAM ) {
			res = RES_PARERR;
		} else {
			res = result;
		}
//		FDEBUG("\nMMC_%s(), res=%d\n", __FUNCTION__, res);
#if 0	/* add by geunjae.yu */
		break;

	case USB :
//		result = USB_disk_read(buff, sector, count);
		// translate the reslut code here
		break;
	}
#endif

	return res;
}


#if 0	/* add by geunjae.yu */
/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
DRESULT disk_write (
	BYTE drv,			/* Physical drive nmuber (0..) */
	const BYTE *buff,	/* Data to be written */
	DWORD sector,		/* Sector address (LBA) */
	//BYTE count			/* Number of sectors to write (1..255) */
	USHORT count  // jihun.kwak
)
{
#if _FS_READONLY == 0

	DRESULT  res = RES_PARERR;
	int  result;

	switch (drv) {
	case ATA :
	
		result = ATA_disk_write(buff, sector, (BYTE)count);
		// translate the reslut code here
		if (result == ATA_ERROR_NO_ERROR) {
			res = RES_OK;
		} else {
			res = RES_NOTRDY;
		}
		break;

	case MMC :
		result = SDMMC_blk_write(buff, sector, count);
		// translate the reslut code here
		if ( result == ERR_NONE ) {
			res = RES_OK;
		} else if ( result == ERR_ERROR ) {
			res = RES_ERROR;
		} else if ( result == ERR_WP_VIOLATION ) {
			res = RES_WRPRT;
		} else if ( result == ERR_CARDNOTREADY ) {
			res = RES_NOTRDY;
		} else if ( result == ERR_PARAM ) {
			res = RES_PARERR;
		} else {
			res = result;
		}
//		FDEBUG("\nMMC_%s(), res=%d\n", __FUNCTION__, res);
		break;

	case USB :
//		result = USB_disk_write(buff, sector, count);
		// translate the reslut code here
		break;
	}

	return res;

#endif /* _FS_READONLY */

	return RES_ERROR;
}
#endif		



/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
#if 0
DRESULT disk_ioctl (
	BYTE drv,		/* Physical drive nmuber (0..) */
	BYTE ctrl,		/* Control code */
	void *buff		/* Buffer to send/receive control data */
)
{
//	DRESULT  res = RES_PARERR;
	int  result;

	switch (drv) {
/*		
	case ATA :
		// pre-process here

		result = ATA_disk_ioctl(ctrl, buff);

		// post-process here
		if (result == ATA_ERROR_NO_ERROR) {
			res = RES_OK;
		} else {
			res = RES_NOTRDY;
		}
		break;
*/

	case MMC :
		// pre-process here

		result = MMC_disk_ioctl(ctrl, buff);

		// post-process here
		break;

#if 0	/* add by geunjae.yu */
	case USB :
		// pre-process here

//		result = USB_disk_ioctl(ctrl, buff);

		// post-process here
		break;
#endif
	}

	return result;
}
#endif


