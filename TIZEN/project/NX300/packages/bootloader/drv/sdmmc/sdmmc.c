// sdmmc.c
//

#include "sdmmc.h"

#include "dwcmob_inc.h"
#include "dwcmob_idma.h"

/* MMC_disk_initialize()
 *   - Called by disk_initialize() in diskio.c
 */
int MMC_disk_initialize(void)
{
	int  result = 0;



//	DisableInt(BIT_SD_MMC);

	/* Detect Card */
	if ( ! CDETECT_DO_CARD_DETECT() ) {
		return CARDSTATE_EMPTY;
	}

#if 0
	/* Initialize controller */
	result = MMC_disk_status();
	if ( result == CARDSTATE_TRAN ) {
		return result;
	}
#endif


	result = dwcmob_init_controller();
	if ( result != CARDSTATE_TRAN ) {
		return result;
	}

	return CARDSTATE_TRAN;
}

/* MMC_disk_write()
 *   - Called by disk_write() in diskio.c
 */
#if 0	/* add by geunjae.yu */
int MMC_disk_write(const unsigned char * buf, unsigned int start_sector, unsigned int num_sectors)
{
#if _FS_READONLY == 0
	unsigned char *  wr_buf = (unsigned char *) buf;
#ifndef MULTIPLE_BLOCK_TRANSFER
	unsigned int  sect_cnt;
	unsigned int  write_sector;
#endif
	int  result;

//	FDEBUG("\n%s(): begin\n", __FUNCTION__);
	if ( num_sectors == 0 )
		return ERR_PARAM;

	result = MMC_disk_status();
	if ( result != CARDSTATE_TRAN )
		return CARDSTATE_ERROR;

#ifdef MULTIPLE_BLOCK_TRANSFER
	/* Write multiple blocks */
	if ( dwcmob_idma_enabled() ) {
		result = dwcmob_idmac_write_block(wr_buf, start_sector, num_sectors*BLKSIZ_DEFAULT_BLOCK_SIZE);
	} else {
		result = dwcmob_write_block(wr_buf, start_sector, num_sectors*BLKSIZ_DEFAULT_BLOCK_SIZE);
	}
#else
	/* Write a single block */
	for ( sect_cnt = 0; sect_cnt < num_sectors; sect_cnt++ ) {
		wr_buf = buf + (sect_cnt*BLKSIZ_DEFAULT_BLOCK_SIZE);
		write_sector = start_sector + sect_cnt;

		//printf("dwcmob_write_single_block(): sect_cnt=%d\n", sect_cnt);
		result = dwcmob_write_block(wr_buf, write_sector, BLKSIZ_DEFAULT_BLOCK_SIZE);
		if ( result < 0 ) {
			break;
		}
	}
#endif
	if ( result <= 0 )
	{
#if 0	/* add by geunjae.yu */
		FDEBUG("MMC_disk_write() failed. start_sector=%u, count: %d\n", start_sector, num_sectors);
		code_info();
#endif
		return ERR_ERROR;
	}

//	FDEBUG("%s(): end\n", __FUNCTION__);

#endif  /* _BOOTER_READ_FUNC_ONLY_ */

	return 0;
}
#endif

/* MMC_disk_read()
 *   - Called by disk_read() in diskio.c
 */
int MMC_disk_read(const unsigned char * buf, unsigned int start_sector, unsigned int num_sectors)
{
	unsigned char *  rd_buf = (unsigned char *) buf;
#ifndef MULTIPLE_BLOCK_TRANSFER
	unsigned int  sect_cnt;
	unsigned int  read_sector;
#endif
	int  result;



	if ( num_sectors == 0 )
		return ERR_PARAM;

	result = MMC_disk_status();
	if ( result != CARDSTATE_TRAN )
		return CARDSTATE_ERROR;

#ifdef MULTIPLE_BLOCK_TRANSFER
	/* Read multiple blocks */
	if ( dwcmob_idma_enabled() ) {

	} else {
		result = dwcmob_read_block(rd_buf, start_sector, num_sectors*BLKSIZ_DEFAULT_BLOCK_SIZE);
	}
#else
	/* Read a single block */
	for ( sect_cnt = 0; sect_cnt < num_sectors; sect_cnt++ ) {
		rd_buf = buf + (sect_cnt*BLKSIZ_DEFAULT_BLOCK_SIZE);
		read_sector = start_sector + sect_cnt;

		//printf("dwcmob_read_single_block(): sect_cnt=%d\n", sect_cnt);
		result = dwcmob_read_block(rd_buf, read_sector, BLKSIZ_DEFAULT_BLOCK_SIZE);
		if ( result < 0 ) {
			break;
		}
	}
#endif
	if ( result <= 0 )
	{
		return ERR_ERROR;
	}



	return 0;
}

/* MMC_disk_ioctl()
 *   - Called by disk_ioctl() in diskio.c
 */
#if 0	/* add by geunjae.yu */
int MMC_disk_ioctl(unsigned char ctrl, void * buf)
{
	FDEBUG("\n%s(): begin\n", __FUNCTION__);

	switch ( ctrl ) {
		case GET_SECTOR_COUNT:
			*((DWORD *)buf) = (DWORD) dwcmob_get_num_sectors();
			if ( *((DWORD *)buf) == 0 ) {
				return RES_ERROR;
			}
			break;

		case GET_SECTOR_SIZE:
			*((DWORD *)buf) = (DWORD) dwcmob_get_block_len();
			if ( *((DWORD *)buf) == 0 ) {
				return RES_ERROR;
			}
			break;

		default:
			return RES_PARERR;
			break;
	}

	FDEBUG("%s(): end\n", __FUNCTION__);

	return 0;
}
#endif

/* MMC_disk_status()
 *   - Called by disk_status() in diskio.c
 */
int MMC_disk_status(void)
{
	int result;

//	FDEBUG("\n%s(): begin\n", __FUNCTION__);

	/* Detect Card */
	if ( ! CDETECT_DO_CARD_DETECT() ) {
		return CARDSTATE_EMPTY;
	}

	//result = dwcmob_get_card_state(g_rca);
	result = dwcmob_get_card_state(dwcmob_get_rca());
	if ( result != CARDSTATE_TRAN )
		return CARDSTATE_ERROR;

#ifdef _R1_STATUS_DEBUG
	_dwcmob_parse_r1_card_status(0, 0);
#endif

//	FDEBUG("%s(): end\n", __FUNCTION__);

	return CARDSTATE_TRAN;
}

int MMC_disk_finalize()
{
	int  retry = 0;
	int  retval = 0;

	if ( CARD_PRESENT(0) )
		goto deselect_card;
	
	goto close;

deselect_card:
	while ( retry++ <= 5 ) {
		uart_putc('c');
		dwcmob_disable_intr();
		retval = dwcmob_deselect_card();
		dwcmob_enable_intr();
		if ( retval == 0 )
			break;
		Delay_us(1);
	}

close:
	
	dwcmob_reset_card();
	
	dwcmob_reset_controller();
	dwcmob_reset_fifo();
	dwcmob_idmac_reset();
	dwcmob_enable_idma(FALSE);

	return retval;
}