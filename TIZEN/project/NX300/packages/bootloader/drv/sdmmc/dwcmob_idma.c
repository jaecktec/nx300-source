// dwcmob_idma.c
//

#include "dwcmob_idma.h"

#include "dwcmob_inc.h"

void dwcmob_idmac_reset(void)
{
	/* Reset internal DMA interface control logic. */
	synopmob_set_register_bits(O_CTRL, CTRL_FLD_DMA_RESET);
	while ( synopmob_regbit_is_set(O_CTRL,CTRL_FLD_DMA_RESET) )
		continue;

	/* Reset Internal DMA Controller */
	synopmob_set_register(O_BMOD, BMOD_FLD_SWR);  /* Software Reset. When set, the DMA Controller resets all its internal registers. */
	synopmob_set_register(O_BMOD, BMOD_FLD_DE|BMOD_FLD_FB);  /* Enables IDMAC and performs Fixed Burst; DE(bit7), FB(bit1) */
	synopmob_set_register(O_IDINTEN, IDINTEN_ENABLE_ALL);  /* Enable internal DMAC Interrupt Enable Register */
	synopmob_set_register(O_IDSTS, IDSTS_CLEAR_ALL);  /* Clears internal DMAC Status Register */
}

void dwcmob_idmac_enable(void)
{
	/* Enable DMA transfer mode */
	synopmob_set_register_bits(O_CTRL, CTRL_FLD_USE_INTERNAL_DMAC);
}

void dwcmob_idmac_disable(void)
{
	/* Disables DMA transfer mode */
	synopmob_clear_register_bits(O_CTRL, CTRL_FLD_USE_INTERNAL_DMAC);

	synopmob_clear_register(O_BMOD);  /* Disables IDMAC */
	synopmob_clear_register(O_IDINTEN);  /* Disables internal DMAC Interrupt Enable Register */
}


#if _FS_READONLY == 0

static IDMAC_desc  * g_idmac_desc_ptr = 0;





static void * dwcmob_idmac_init(unsigned char * buf, unsigned int byte_cnt)
{
	/* This type of calculation processes remaining bytes less than the size of IDMAC_DESC_BUFSIZ_MAX. */
	const int  num_desc = (byte_cnt+IDMAC_DESC_BUFSIZ_MAX-1) / IDMAC_DESC_BUFSIZ_MAX;
	int  ret_val;
	int  i;

	dwcmob_idmac_reset();

	/* DW-DMA/Non-DW-DMA mode */
	dwcmob_reset_fifo();
	ret_val = dwcmob_status_wait_until_inactive(STATUS_FLD_DMA_REQ, 0);
	if ( ret_val != 0 ) {
		return NULL;
	}
	dwcmob_reset_fifo();
	synopmob_set_register(O_RINTSTS, INTSTS_FLD_INT_STATUS);

	/* The software driver creates either the Transmit or the Receive descriptor list. Then it writes to
	   IDMAC Descriptor List Base Address Register (DBADDR), providing the IDMAC with the starting address of the list.
	 */
	if ( g_idmac_desc_ptr )
		free_nocache(g_idmac_desc_ptr);

	g_idmac_desc_ptr = (IDMAC_desc *) calloc_nocache(num_desc, sizeof(IDMAC_desc));
	if ( ! g_idmac_desc_ptr )
		return NULL;

	/* Creates either the Transmit or the Receive descriptor list. */
	for ( i = 0; i < num_desc; i++ )
	{
		/* DES0; OWN, CES, ER, CH, FS, LD, DIC */
		if ( i == 0 ) {	/* First Descriptor */
			if ( num_desc == 1 ) {
				(g_idmac_desc_ptr+i)->DES0 = IDMAC_DES0_FLD_OWN | IDMAC_DES0_FLD_CES | IDMAC_DES0_FLD_FS | IDMAC_DES0_FLD_LD;
			} else {
				(g_idmac_desc_ptr+i)->DES0 = IDMAC_DES0_FLD_OWN | IDMAC_DES0_FLD_CES | IDMAC_DES0_FLD_CH | IDMAC_DES0_FLD_FS | IDMAC_DES0_FLD_DIC;
			}
		} else if ( i > 0 && i < (num_desc-1) ) {
			(g_idmac_desc_ptr+i)->DES0 = IDMAC_DES0_FLD_OWN | IDMAC_DES0_FLD_CES | IDMAC_DES0_FLD_CH | IDMAC_DES0_FLD_DIC;
		} else {	/* Last Descriptor */
			(g_idmac_desc_ptr+i)->DES0 = IDMAC_DES0_FLD_OWN | IDMAC_DES0_FLD_CES | IDMAC_DES0_FLD_CH | IDMAC_DES0_FLD_LD;
		}

		/* DES1; [25:13] Buffer 2 Size (BS2), [12:0] Buffer 1 Size (BS1) */
		if ( byte_cnt >= IDMAC_DESC_BUFSIZ_MAX ) {
			(g_idmac_desc_ptr+i)->DES1 = IDMAC_DES1_GET_BS1(IDMAC_DESC_BUFSIZ_MAX);
		} else {
			(g_idmac_desc_ptr+i)->DES1 = IDMAC_DES1_GET_BS1(byte_cnt);
		}
		byte_cnt -= IDMAC_DESC_BUFSIZ_MAX;

		/* DES2; Buffer Address Pointer 1 (BAP1) */
		(g_idmac_desc_ptr+i)->DES2 = (unsigned int) buf + (IDMAC_DESC_BUFSIZ_MAX*i);

		/* DES3; Buffer Address Pointer 2 / Next Descriptor Address (BAP2) */
		if ( i < (num_desc-1) ) {
			(g_idmac_desc_ptr+i)->DES3 = (unsigned int) ((g_idmac_desc_ptr + i) + 1);
		} else {
			(g_idmac_desc_ptr+i)->DES3 = 0;
		}

	}

	synopmob_set_register(O_DBADDR, (unsigned int)g_idmac_desc_ptr);

	return g_idmac_desc_ptr;
}

static int dwcmob_idsts_wait_until_active(unsigned int check_bit, int retry_cnt)
{
	int  num_of_retries = 0;

	if ( retry_cnt == 0 )
		retry_cnt = WAIT_RETRIES_MAX;

	while ( synopmob_regbit_is_clear(O_IDSTS,check_bit) ) {
		if ( num_of_retries++ > retry_cnt ) {
			return ERR_WAITRETRIESOVER;
		}
		Delay_us(1);
	}

	return 0;
}

int dwcmob_idmac_write_block(unsigned char * src_buf, unsigned int sector_addr, unsigned int byte_cnt)
{
	unsigned int  write_addr;
	int  result;
	int  retry;
	int  ret_val;

#ifndef MULTIPLE_BLOCK_TRANSFER
	/* Writing a single block */
	byte_cnt = BLKSIZ_DEFAULT_BLOCK_SIZE;
#endif

	g_idmac_desc_ptr = dwcmob_idmac_init(src_buf, byte_cnt);
	if ( ! g_idmac_desc_ptr )
		return 0;

	synopmob_set_register(O_BLKSIZ, BLKSIZ_DEFAULT_BLOCK_SIZE);
	synopmob_set_register(O_BYTCNT, byte_cnt);

	/* Translate address */
	write_addr = dwcmob_translate_address(sector_addr);

	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CARDNOTREADY;
		}

#ifdef MULTIPLE_BLOCK_TRANSFER
		result = mmc_cmd25(write_addr);
#else
		result = mmc_cmd24(write_addr);
#endif

		UNSET_BITS(result, INTSTS_FLD_CMD_DONE|INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
		if ( result )
		{
			Delay_ms(1);
		}

	} while ( result );

	ret_val = dwcmob_idsts_wait_until_active(IDSTS_FLD_TI, byte_cnt*20);
	if ( ret_val != 0 ) {
		return ret_val;
	}
	dwcmob_status_wait_until_fifo_empty();

#ifdef MULTIPLE_BLOCK_TRANSFER
	/* Forces the card to stop transmission */
	dwcmob_stop_transmission();
#endif


	/* Returns the total number of bytes that have been written */
	return byte_cnt;
}

int dwcmob_idmac_read_block(unsigned char * dest_buf, unsigned int sector_addr, unsigned int byte_cnt)
{
	unsigned int  read_addr;
	int  result;
	int  retry;

#ifndef MULTIPLE_BLOCK_TRANSFER
	/* Writing a single block */
	byte_cnt = BLKSIZ_DEFAULT_BLOCK_SIZE;
#endif

	g_idmac_desc_ptr = dwcmob_idmac_init(dest_buf, byte_cnt);
	if ( ! g_idmac_desc_ptr )
		return 0;

	synopmob_set_register(O_BLKSIZ, BLKSIZ_DEFAULT_BLOCK_SIZE);
	synopmob_set_register(O_BYTCNT, byte_cnt);

	/* Translate address */
	read_addr = dwcmob_translate_address(sector_addr);

	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CARDNOTREADY;
		}

#ifdef MULTIPLE_BLOCK_TRANSFER
		result = mmc_cmd18(read_addr);
#else
		result = mmc_cmd17(read_addr);
#endif

		UNSET_BITS(result, INTSTS_FLD_CMD_DONE|INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
		if ( result )
		{
			Delay_ms(1);
		}

	} while ( result );

	dwcmob_idsts_wait_until_active(IDSTS_FLD_RI, byte_cnt*10);
	dwcmob_status_wait_until_fifo_empty();

#ifdef MULTIPLE_BLOCK_TRANSFER
	/* Forces the card to stop transmission */
	dwcmob_stop_transmission();
#endif

	/* Returns the total number of bytes that have been written */
	return byte_cnt;
}

#endif  /* _BOOTER_READ_FUNC_ONLY_ */

void dwcmob_enable_idma(BOOL b_en_dma)
{
	if ( b_en_dma ) {
		dwcmob_idmac_enable();
	} else {
		dwcmob_idmac_disable();
	}
}

BOOL dwcmob_idma_enabled(void) {
	BOOL  b_en_dma =
		synopmob_read_register_bits(O_CTRL, CTRL_FLD_USE_INTERNAL_DMAC);
	return b_en_dma;
}
