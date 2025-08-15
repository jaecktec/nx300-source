// dwcmob_api.c
//

#include "dwcmob_api.h"
#include "dwcmob_inc.h"
#include "dwcmob_idma.h"
#include "memory.h"

#pragma arm section zidata = "non_init"
/**
  * This global data structure maintains the state of the connected IP.
  */
//IP_status_info  the_ip_status;

/**
  * This global stores the information about each card in each slot.
  * This is updated during startup and for every eventual card detect
  * interrupt.
  */
Card_info  * the_card_info;

static CID_reg  g_cid;
static CSD_reg  g_csd;

#pragma arm section zidata

static Card_type  g_card_type = 0;
static unsigned int  g_rca = 0x0000;


/*
 * This function resets the Host Controller
 */
void dwcmob_reset_controller(void)
{
	synopmob_set_register_bits(O_CTRL, CTRL_FLD_CONTROLLER_RESET);
	while ( synopmob_read_register(O_CTRL) & CTRL_FLD_CONTROLLER_RESET )
		continue;
}

/* Initialization Sequence: Assert Reset - active-low */
static void dwcmob_assert_reset(void)
{
	dwcmob_reset_controller();
}

/* Initialization Sequence: Configure control register */
static void dwcmob_configure_control_register(void)
{
	/* Enable the interrupts in the control register */
	synopmob_set_register_bits(O_CTRL, CTRL_FLD_INT_ENABLE);
	
	/* Disables DMA transfer mode */
	synopmob_clear_register_bits(O_CTRL, CTRL_FLD_USE_INTERNAL_DMAC);

	/* Enable external open-drain pullup */
//by geunjae	synopmob_set_register_bits(O_CTRL, CTRL_FLD_ENABLE_OD_PULLUP);

	/* Clear the interrupts for the host controller */
	synopmob_set_register(O_RINTSTS, INTSTS_FLD_INT_STATUS);

	/* Put in max timeout */
	synopmob_set_register(O_TMOUT, TMOUT_SET_DATA_TIMOUT(0xFFFFFF)|TMOUT_SET_RESPONSE_TIMEOUT(0xFF));

	/* Enable the clocks to the cards */
	synopmob_set_register(O_DEBNCE, DEFAULT_DEBNCE_VAL);

	/* Clear the card type register to set the card width as a single bit. */
	synopmob_set_register(O_CTYPE, CTYPE_1_BIT_MODE);

	/* RX_WMark: (FIFO_DEPTH/2)-1, TX_WMark: FIFO_DEPTH/2; (FIFO_DEPTH=32) */
	synopmob_set_register(O_FIFOTH, FIFOTH_SET_DW_DMA_MTS(FIFOTH_DW_DMA_MTS)|FIFOTH_SET_RX_WM((FIFO_DEPTH/2)-1)|FIFOTH_SET_TX_WM(FIFO_DEPTH/2));
}

/* Initialization Sequence: Enable power to cards */
void dwcmob_enable_power_to_cards(BOOL b_enable_power)
{
	if ( b_enable_power ) {
		synopmob_clear_register_bits(O_CTRL, CTRL_FLD_CARD_VOLTAGE_B|CTRL_FLD_CARD_VOLTAGE_A);
		synopmob_set_register(O_PWREN, PWREN_FLD_POWER_ENABLE_ALL);  /* Configure control register & power enable register */
		Delay_ms(POWER_UP_TIME_TO_VDD_MIN+SUPPLY_RAMP_UP_TIME_MAX);
	} else {
		synopmob_set_register_bits(O_CTRL, CTRL_FLD_CARD_VOLTAGE_B|CTRL_FLD_CARD_VOLTAGE_A);
		synopmob_set_register(O_PWREN, PWREN_FLD_POWER_DISABLE_ALL);  /* Configure control register & power enable register */
		Delay_ms(POWER_DOWN_TIME);
	}
}

/* Initialization Sequence: Set interrupt masks */
static void dwcmob_set_interrupt_masks(void)
{
	synopmob_set_register(O_INTMASK, INTMASK_FLD_INT_MASK&(~INTMASK_FLD_ACD));
}

/* Initialization Sequence: Enumerate_Card_Stack */
static Card_type dwcmob_enumerate_card_stack(void)
{
	Card_type  card_type;
	int  result;

	if ( GET_BASE_CARDTYPE(card_type=sd_check_interface_condition()) != CARDTYPE_SD )  /* SD and SDHC Card Identification */
	{
		return CARDTYPE_UNUSABLE;
	}

	/* Process CID register from response */
	result = dwcmob_read_cid_register(&g_cid, card_type);  // CMD2
	if ( result != 0 )
	{
		return CARDTYPE_UNUSABLE;
	}
	
	dwcmob_process_cid(&g_cid, card_type);

	return card_type;
}

/* Initialization Sequence: Change clock source assignment, if required */
int dwcmob_change_clock_source_assignment(unsigned char card_no, unsigned char div_no, unsigned char clk_div, Card_type card_type)
{
	int  ret_val;

	/* Ensure that the card is not busy due to any previous data command.
	 * Check for 0 in bit 9 of the STATUS register.
	 */
	synopmob_set_register(O_CLKSRC, CLKSRC_SET_CLK_SOURCE(card_no,div_no));  /* Clock divider source for up to 16 SD cards supported. */
	synopmob_set_register(O_CLKDIV, CLKDIV_SET_CLK_DIVIDER(div_no,clk_div));

		//synopmob_set_register(O_CLKENA, CLKENA_SET_CCLK_LOW_POWER(card_no)|CLKENA_SET_CCLK_ENABLE(card_no));
		synopmob_set_register(O_CLKENA, CLKENA_SET_CCLK_ENABLE(card_no));

	/* Do not send commands, just update clock register value into card clock domain */
	ret_val = dwcmob_send_clock_only_cmd();
	if ( ret_val != 0 ) {
		return ret_val;
	}

	return 0;
}

int dwcmob_init_controller(void)
{
	int  result;
	int  ret_val;

	/* Before initialization, turn the card power off */
	dwcmob_enable_power_to_cards(FALSE);

	/* Find out the number of cards which enabled on the device
	   from the hardware configuration register */
//	ZeroMemory(&the_ip_status, sizeof(IP_status_info));
//	the_ip_status.num_of_cards = NUM_CARDS();

	/* Initialization Sequence: Assert Reset - active-low */
	dwcmob_assert_reset();

	/* Initialization Sequence: Configure control register */
	dwcmob_configure_control_register();

	/* Initialization Sequence: Enable power to cards */
	dwcmob_enable_power_to_cards(TRUE);

	/* Initialization Sequence: Set interrupt masks */
	dwcmob_set_interrupt_masks();

	//dwcmob_enable_idma(1);

	/* Initialization Sequence: Enumerate_Card_Stack */
	/* Set up clock source assignment before card stack enumeration */
	ret_val = dwcmob_change_clock_source_assignment(0, CLKSRC_CLOCK_DIVIDER_0, (_SYNOPMOB_M_CLK/(DEFAULT_CLK_FREQ*2))+1, CARDTYPE_UNKNOWN);
	if ( ret_val != 0 ) {
		return ret_val;
	}
	//1616 090217
	//Delay_us(2);
	
	/* Reset card, first */
	dwcmob_reset_card();
	
	g_card_type = dwcmob_enumerate_card_stack();
	if ( g_card_type <= 0 ) {
		return CARDSTATE_ERROR;
	}

	/* Enter into 'Stand-by State' */
	result = dwcmob_set_standby_state(0, g_card_type);
	if ( result != CARDSTATE_STBY )
	{
		return CARDSTATE_IDENT;
	}

	/* Enter into 'Transfer State' (tran) */
	result = dwcmob_set_transfer_state(g_rca, g_card_type);
	if ( result != CARDSTATE_TRAN )
	{
		return CARDSTATE_STBY;
	}

	/* Read and process card registers */
	sd_read_scr(g_rca);

	synopmob_set_register(O_RINTSTS, INTSTS_FLD_INT_STATUS);

	return CARDSTATE_TRAN;
}

int dwcmob_reset_card(void)
{
	/* Resets the card to idle state. */
	mmc_cmd0();
	Delay_ms(POST_CMD_DELAY_NORM);
	mmc_cmd0();
	Delay_ms(POST_CMD_DELAY_NORM);

	return 0;
}

void dwcmob_get_long_resp(unsigned char *resp_buf)
{
	unsigned int resp[4] = { 0, 0, 0, 0 };

	resp[3] = synopmob_read_register(O_RESP3);  // MSB; Bit[127:96]
	resp[2] = synopmob_read_register(O_RESP2);
	resp[1] = synopmob_read_register(O_RESP1);
	resp[0] = synopmob_read_register(O_RESP0);  // LSB; Bit[31:0]

	/*
	 * Copy 4 words of response register to 16 bytes data.
	 *   - resp[0]~resp[15] = RESP0~RESP3
	 */
	//for ( i = 0; i < 4; i++ )
	//	memcpy(resp_buf+(i*sizeof(resp[i])), resp+i, sizeof(resp[i]));
	memcpy(resp_buf, resp, sizeof resp);
}

/* CMD2: ALL_SEND_CID */
int dwcmob_read_cid_register(CID_reg * p_cid, Card_type card_type)
{
	int  result = 0;
	int  retry;

	ZeroMemory(p_cid, sizeof(CID_reg));

	/* Asks the card to send its CID number on the CMD line */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return result;
		}

		result = mmc_cmd2();
	} while ( result );
	dwcmob_get_long_resp(p_cid->_resp_buf);

	return result;
}

void dwcmob_process_cid(CID_reg * p_cid, Card_type card_type)
{
	unsigned char  * resp_buf = p_cid->_resp_buf;
	int  i;

	/* Translates 128 bits response to CID Register */
	((CID_reg *)p_cid)->mid = resp_buf[15];
	((CID_reg *)p_cid)->oid = (unsigned short) ((resp_buf[14] << 8) | (resp_buf[13]));

	// SD operation
	for(i=0; i < 5; i++)
		((CID_reg *)p_cid)->pnm_sd[i] = resp_buf[12-i];
	((CID_reg *)p_cid)->pnm_sd[5] = '\0';
	((CID_reg *)p_cid)->prv = resp_buf[7];
	((CID_reg *)p_cid)->psn = (resp_buf[6]<<24) | (resp_buf[5]<<16) | (resp_buf[4]<<8) | resp_buf[3];
	((CID_reg *)p_cid)->mdt_sd = (unsigned short) (((resp_buf[2]<<8) & 0x0f) | resp_buf[1]);

//	FDEBUG("%s(): end\n", __FUNCTION__);
}

/* 3.1 Higher than a Density of 2GB
     The maximum density possible to be implemented according to the versions up to v4.1 of this specification
     was limited in practise to 2GB. This was due to the following reasons:
       . Existed 32bit byte-address argument in the command frame (max 4GB could be addressed)
       . Existed formula according to which to calculate the density of a card (max 4GB could be indicated)
       . Capability of the FAT16 File System to address up to 2GB of address space per one partition
     The lowest common nominator, 2GB in this case, will set the limit. The implementation of a higher than 2GB
     of density of memory will not be backwards compatible with the lower densities. First of all the address argument
     for higher than 2GB of density of memory is changed to be sector address (512B sectors) instead of byte
     address. Secondly the density of the card is read from the EXT_CSD register instead of CSD register. And
     finally the system implementation needs to include a File System capable of handling sector type of addresses.
*/
/* CMD3: SET_RELATIVE_ADDR */
int dwcmob_set_rca(Card_type card_type)
{
	unsigned int  resp = 0;
	int  rintsts = 0;
	int  retry;

	/* Enter into Card Identification Mode */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return rintsts;
		}

		rintsts = sd_cmd3();
		if ( rintsts ) {
			Delay_ms(POST_CMD_DELAY_MIN);
			continue;
		}

		/* Get Relative Card Address */
		g_rca = GET_R6_RCA(synopmob_read_register(O_RESP0));

		rintsts = mmc_cmd13(SET_ARG_RCA(g_rca));
		if ( rintsts ) {
			Delay_ms(POST_CMD_DELAY_MIN);
			continue;
		}
		resp = synopmob_read_register(O_RESP0);

	} while ( R1CS_CURRENT_STATE(resp) != CARDSTATE_STBY );  // Check whether current state is 'stby'.

	return 0;
}

/* CMD9: SEND_CSD */
int dwcmob_read_csd_register(CSD_reg * p_csd, Card_type card_type)
{
	int  result;
	int  retry;

	ZeroMemory(p_csd, sizeof(CSD_reg));

	/* Request CSD from the card */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CMDRETRIESOVER;
		}
		result = mmc_cmd9(SET_ARG_RCA(g_rca));
	} while ( result );

	p_csd->_resp_buf[3] = synopmob_read_register(O_RESP3);  // MSB; Bit[127:96]
	p_csd->_resp_buf[2] = synopmob_read_register(O_RESP2);
	p_csd->_resp_buf[1] = synopmob_read_register(O_RESP1);
	p_csd->_resp_buf[0] = synopmob_read_register(O_RESP0);  // LSB; Bit[31:0]

	return result;
}

void dwcmob_process_csd(CSD_reg * p_csd, Card_type card_type)
{
	unsigned int  * resp_buf = p_csd->_resp_buf;

	/* Translates 128 bits response to CSD Register */
	p_csd->csd_structure      = MMC_CSD_GET_CSD_STRUCTURE(resp_buf);

	p_csd->taac               = MMC_CSD_GET_TAAC(resp_buf);
	p_csd->nsac               = MMC_CSD_GET_NSAC(resp_buf);
	p_csd->tran_speed         = MMC_CSD_GET_TRAN_SPEED(resp_buf);
	p_csd->ccc                = MMC_CSD_GET_CCC(resp_buf);
	p_csd->read_bl_len        = MMC_CSD_GET_READ_BL_LEN(resp_buf);
	p_csd->read_bl_partial    = MMC_CSD_GET_READ_BL_PARTIAL(resp_buf);
	p_csd->write_blk_misalign = MMC_CSD_GET_WRITE_BLK_MISALIGN(resp_buf);
	p_csd->read_blk_misalign  = MMC_CSD_GET_READ_BLK_MISALIGN(resp_buf);
	p_csd->dsr_imp            = MMC_CSD_GET_DSR_IMP(resp_buf);

	if ( p_csd->csd_structure == SD_CSD_VERSION_10 )  /* SD CSD Version 1.0 */
	{
		p_csd->c_size     = MMC_CSD_GET_C_SIZE(resp_buf);

		p_csd->vdd_r_curr_min     = MMC_CSD_GET_VDD_R_CURR_MIN(resp_buf);
		p_csd->vdd_r_curr_max     = MMC_CSD_GET_VDD_R_CURR_MAX(resp_buf);
		p_csd->vdd_w_curr_min     = MMC_CSD_GET_VDD_W_CURR_MIN(resp_buf);
		p_csd->vdd_w_curr_max     = MMC_CSD_GET_VDD_W_CURR_MAX(resp_buf);

		p_csd->c_size_mult        = MMC_CSD_GET_C_SIZE_MULT(resp_buf);

		p_csd->part.sd_only.erase_blk_en   = SD_CSD_V10_GET_ERASE_BLK_EN(resp_buf);
		p_csd->part.sd_only.sector_size    = SD_CSD_V10_GET_SECTOR_SIZE(resp_buf);

		p_csd->wp_grp_size    = SD_CSD_V10_GET_WP_GRP_SIZE(resp_buf);
	}
	else if ( p_csd->csd_structure == SD_CSD_VERSION_20 )  /* SD CSD Version 2.0 */
	{
		p_csd->c_size     = SD_CSD_V20_GET_C_SIZE(resp_buf);
	}

	p_csd->wp_grp_enable      = MMC_CSD_GET_WP_GRP_ENABLE(resp_buf);

	p_csd->r2w_factor         = MMC_CSD_GET_R2W_FACTOR(resp_buf);
	p_csd->write_bl_len       = MMC_CSD_GET_WRITE_BL_LEN(resp_buf);
	p_csd->write_bl_partial   = MMC_CSD_GET_WRITE_BL_PARTIAL(resp_buf);

	p_csd->file_format_grp    = MMC_CSD_GET_FILE_FORMAT_GRP(resp_buf);
	p_csd->copy               = MMC_CSD_GET_COPY(resp_buf);
	p_csd->perm_write_protect = MMC_CSD_GET_PERM_WRITE_PROTECTECT(resp_buf);
	p_csd->tmp_write_protect  = MMC_CSD_GET_TMP_WRITE_PROTECT(resp_buf);
	p_csd->file_format        = MMC_CSD_GET_FILE_FORMAT(resp_buf);

	p_csd->crc                = MMC_CSD_GET_CRC(resp_buf);

}

int dwcmob_set_standby_state(char card_no, Card_type card_type)
{
	int  result;

	/* Assigns relative address to the card */
	result = dwcmob_set_rca(card_type);  // CMD3
	if ( result != 0 )
		return CARDTYPE_UNUSABLE;

	/* Clear external open-drain pullup */
	synopmob_clear_register_bits(O_CTRL, CTRL_FLD_ENABLE_OD_PULLUP);

	/* Process CSD register from response */
	result = dwcmob_read_csd_register(&g_csd, card_type);  // CMD9
	if ( result != 0 )
		return CARDTYPE_UNUSABLE;

	dwcmob_process_csd(&g_csd, card_type);

	result = dwcmob_get_card_state(g_rca);

	return result;
}

int dwcmob_set_transfer_state(unsigned short rca, Card_type card_type)
{
	int  result;
	int  bus_width;

	/* Select Card by RCA (MMC_CMD7): Enter into 'Transfer State' (tran) */
	result = dwcmob_select_card(rca);
	if ( result != 0 )
	{
		return ERR_CARDNOTREADY;
	}

	/* Get Card Status (MMC_CMD13) */
	result = dwcmob_get_card_state(rca);
	if ( result != CARDSTATE_TRAN )
	{
		return ERR_CARDNOTREADY;
	}

	bus_width = 4;

	/* Set Data Bus Width */
	result = dwcmob_switch_bus_width(bus_width, card_type);
	if ( result != 0 )
	{
		return ERR_CARDNOTREADY;
	}
	
	/* Set Data Bus Width */
	result = dwcmob_switch_high_speed_mode(OPER_CLK_FREQ, card_type);
	if ( result != 0 )
	{
		return ERR_CARDNOTREADY;
	}

	/* Set Block Length */
	result = dwcmob_set_blocklen(BLKSIZ_DEFAULT_BLOCK_SIZE);
	if ( result != 0 )
	{
		return ERR_CARDNOTREADY;
	}

	/* Get Card State */
	result = dwcmob_get_card_state(rca);

	return result;
}

int dwcmob_select_card(unsigned int rca)
{
	int  result;
	int  retry;
	unsigned int  resp;

	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CMDRETRIESOVER;
		}

		result = mmc_cmd7(SET_ARG_RCA(rca));
		if ( result < 0 )
		{
			synopmob_set_register(O_RINTSTS, INTSTS_FLD_ALL);
			return result;
		}

		UNSET_BITS(result, INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
		if ( result ) {
			//Delay_ms(POST_CMD_DELAY_MIN);
			Delay_ms(POST_CMD_DELAY_NORM);	//111111 by clark
		}

	} while ( result );

	resp = synopmob_read_register(O_RESP0);
	if ( R1CS_CC_ERROR(resp) || R1CS_ERROR(resp) )
	{
		return ERR_CCERR;
	}

	mmc_cmd13(SET_ARG_RCA(rca));

	return 0;
}


int dwcmob_get_card_state(unsigned int rca)
{
	int  result;
	unsigned int  resp;
	int  state;

	/* Request card status register */
	if ( rca )
		result = mmc_cmd13(SET_ARG_RCA(rca));
	else
		result = mmc_cmd13(SET_ARG_RCA(g_rca));

	UNSET_BITS(result, INTSTS_FLD_CMD_DONE|INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
	if ( result != 0 )
	{
		return result;
	}

	resp = synopmob_read_register(O_RESP0);
	state = R1CS_CURRENT_STATE(resp);

	return state;
}

int dwcmob_switch_high_speed_mode(unsigned int freq, Card_type card_type)
{
	unsigned int  cmd_arg = 0;
	int  result;
	unsigned int   n;
	int  retry;

	if ( GET_BASE_CARDTYPE(card_type) == CARDTYPE_MMC ) {
		cmd_arg = MMC_CMD6_SET_ARG(MMC_CMD6_ARG_EXTCSD_ACCESS_WRITE_BYTE, MMC_CMD6_ARG_HS_TIMING_INDEX, MMC_CMD6_ARG_SET_HS_TIMING, 0x0);
	} else if ( GET_BASE_CARDTYPE(card_type) == CARDTYPE_SD ) {
		cmd_arg = SD_CMD6_MODE1_SWITCH_FUNC | SD_CMD6_CMDSYS_STANDARD_COMMAND_SET | SD_CMD6_ACCESSMODE_HIGH_SPEED;
	}

	/* Switches to High Speed Mode */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CMDRETRIESOVER;
		}

		result = mmc_cmd6(cmd_arg);


	} while ( result );

	// Calculate clock divider value based on frequency.
	if ( freq <= 0 )
		n = 0;
	else
		//n = (unsigned int) (_SYNOPMOB_M_CLK / (2*freq) + 0.49);
		//n = _SYNOPMOB_M_CLK / 2*freq;
		n = 1;

	/* Change Clock Frequency */
	result = dwcmob_change_clock_source_assignment(0, CLKSRC_CLOCK_DIVIDER_0, n, card_type);

	return result;
}

int dwcmob_switch_bus_width(int bus_width, Card_type card_type)
{
	unsigned int  cmd_arg;
	int  result = 0;
	int  retry;

	if ( bus_width == 0 )
		bus_width = 4;  // Sets card bus width to 4 bits


	/* MMC/SD: Set Bus Width */
	if ( bus_width == 1 )
		cmd_arg = SD_ACMD6_1_BIT_BUS_WIDTH; // 1bit
	else
		cmd_arg = SD_ACMD6_4_BIT_BUS_WIDTH; // 4bit

	/* Set Bus Width */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CMDRETRIESOVER;
		}

		mmc_cmd55(SET_ARG_RCA(g_rca));
		result = sd_acmd6(cmd_arg);

	} while ( result );

	/* Disconnect pull-up for Card detection */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CMDRETRIESOVER;
		}

		mmc_cmd55(SET_ARG_RCA(g_rca));
		result = sd_acmd42(SD_ACMD42_DISCONNECT_PULL_UP);

	} while ( result );

	/* DWC_mobile_storage_host: Set Card Width */
	if ( bus_width == 1 )
		synopmob_set_register(O_CTYPE, SET_CARD_WIDTH(0,CTYPE_1_BIT_MODE));
	else if ( bus_width== 4 )
		synopmob_set_register(O_CTYPE, SET_CARD_WIDTH(0,CTYPE_4_BIT_MODE));
	else if (  bus_width== 8  )
		synopmob_set_register(O_CTYPE, SET_CARD_WIDTH(0,CTYPE_8_BIT_MODE));

	return 0;
}

int dwcmob_set_blocklen(unsigned int block_length)
{
	int  result;
	int  retry;

	/* Switches to High Speed Mode */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CMDRETRIESOVER;
		}

		result = mmc_cmd16(block_length);
		if ( result )
		{
			Delay_ms(POST_CMD_DELAY_MIN);	//111111 by clark
		}

	} while ( result );

	return 0;
}



int dwcmob_read_block(unsigned char *read_buf, unsigned int sector_addr, unsigned int byte_cnt)
{
	unsigned int  * dest_buf = (unsigned int *) read_buf;
	unsigned int  read_addr;
	int  result;
	int  retry;
	unsigned int  dummy;
#ifdef MULTIPLE_BLOCK_TRANSFER
	int  ret_val;
#endif

#ifndef MULTIPLE_BLOCK_TRANSFER
	/* Reading a single block */
	byte_cnt = BLKSIZ_DEFAULT_BLOCK_SIZE;
#endif

	synopmob_set_register(O_BLKSIZ, BLKSIZ_DEFAULT_BLOCK_SIZE);
	synopmob_set_register(O_BYTCNT, byte_cnt);

	dwcmob_reset_fifo();

	/* Translate address */
	read_addr = dwcmob_translate_address(sector_addr);

	/* Send block read command */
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

		//UNSET_BITS(result, INTSTS_FLD_CMD_DONE|INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
		UNSET_BITS(result, INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
		if ( result )
		{
			Delay_ms(POST_CMD_DELAY_MIN);
		}

	} while ( result );


	/* Reads data as the number of (byte_cnt/FIFO_WIDTH) */
	result = dwcmob_read_data(dest_buf, byte_cnt/FIFO_WIDTH);
	if ( result <= 0 ) 
	{
		return result;
	}

	/* Reads remaining data from the FIFO. */
	while ( !synopmob_regbit_is_set(O_STATUS,STATUS_FLD_FIFO_EMPTY) )
		dummy = synopmob_read_register(O_DATA);

#ifdef MULTIPLE_BLOCK_TRANSFER
	/* Forces the card to stop transmission */
	ret_val = dwcmob_stop_transmission();
	if ( ret_val != 0 )
		return ret_val;
#endif

	/* Return the total number of bytes that have been read. */
	return (result*FIFO_WIDTH);
}

int dwcmob_read_data(unsigned int * read_buf, unsigned int num_read)
{
	unsigned int  read_cnt;
	unsigned int  fifo_wait_cnt;
	int  ret_val;
	unsigned char  tmp_read[4];

	//ZeroMemory(read_buf, num_read*4);

	for ( read_cnt = 0; read_cnt < num_read; read_cnt++ ) {
		/* Check if FIFO is empty status. */
		fifo_wait_cnt = 0;
		while ( synopmob_regbit_is_set(O_STATUS,STATUS_FLD_FIFO_EMPTY) )
		{
			if ( fifo_wait_cnt > WAIT_RETRIES_MAX )
			{
				return ERR_ERROR;
			}
			fifo_wait_cnt++;

			Delay_us(1);
		}

		/* young6.cha; Exception: Address misalignment not as dword multiples */
		if ( (unsigned int)read_buf & 0x3 ) {
			*(unsigned int *)tmp_read = synopmob_read_register(O_DATA);

			*(unsigned char *)read_buf++ = tmp_read[0];
			*(unsigned char *)read_buf++ = tmp_read[1];
			*(unsigned char *)read_buf++ = tmp_read[2];
			*(unsigned char *)read_buf++ = tmp_read[3];
		} else {
			*read_buf++ = synopmob_read_register(O_DATA);
		}
	}  // depth_cnt loop

	ret_val = dwcmob_rintsts_wait_until_active(INTSTS_FLD_DTO, 0);
	if ( ret_val < 0 ) {
		return ret_val;
	}

	return read_cnt;
}

int dwcmob_stop_transmission(void)
{
	int  result;
	int  retry;

	/* Send STOP_TRANSMISSION command */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CARDNOTREADY;
		}

		result = mmc_cmd12();

		UNSET_BITS(result, INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
		//UNSET_BITS(result, INTSTS_FLD_CMD_DONE|INTSTS_FLD_DTO|INTSTS_FLD_TXDR|INTSTS_FLD_RXDR);
		if ( result )
		{
			Delay_ms(1);
		}

	} while ( result );

	return result;
}


/* Translate address based on SD Spec. Version */
unsigned int dwcmob_translate_address(unsigned int sector_address)
{
	unsigned int  address= sector_address;
	const unsigned char  csd_ver = dwcmob_get_csd_ver();

	/* CSD Version 1.0
	    : Version 1.01-1.10
		: Version 2.00/Standard Capacity
	 */
	if ( csd_ver == SD_CSD_VERSION_10 ) {
		address = sector_address * BLKSIZ_DEFAULT_BLOCK_SIZE;
	}

	return address;
}

/*
 * After asserting the FIFO reset, you should wait until this bit is cleared.
 * Refer to page 172 of Chapter 7: Programming the DWC_mobile_storage in daba book.
 */
void dwcmob_reset_fifo(void)
{
	synopmob_set_register_bits(O_CTRL, CTRL_FLD_FIFO_RESET);
	while ( synopmob_read_register(O_CTRL) & CTRL_FLD_FIFO_RESET )
		;
}

/**
  * Enables all clocks to all card slots in the controller.
  */
#if 0  /* 20090708 by geunjae.yu */
int dwcmob_enable_all_clocks(void)
{
	unsigned int  clock_val;
	int  ret;

	clock_val = (1u << the_ip_status.num_of_cards) - 1;
	synopmob_set_register(O_CLKENA, clock_val);
	ret = dwcmob_send_clock_only_cmd();

	return ret;
}
#endif

int dwcmob_disable_all_clocks()
{
	int  ret = 0;

	synopmob_set_register(O_CLKENA, 0);
	ret = dwcmob_send_clock_only_cmd();

	return ret;
}

/*
 * Sends the clock only command.
 * This function loads the clock settings to the card. Does not pass
 * an messages to the card.
 *
 * \return 0 upon success. Error status upon failure.
 */
int dwcmob_send_clock_only_cmd(void)
{
	int  ret_val;

	ret_val = dwcmob_status_wait_until_inactive(STATUS_FLD_DATA_BUSY, WAIT_RETRIES_MAX);
	if ( ret_val != 0 ) {
		return ret_val;
	}

	dwcmob_poll_cmd_register();
	synopmob_set_register(O_CMDARG, 0x0);
	synopmob_set_register(O_CMD, CMD_FLD_UPDATE_CLOCK_REGISTERS_ONLY|CMD_FLD_WAIT_PRVDATA_COMPLETE);
	synopmob_start_command();
	ret_val = dwcmob_poll_cmd_register();

	return ret_val;
}

int dwcmob_send_serial_command(unsigned int cmd_index, unsigned int cmd_option, unsigned int cmdarg_reg, unsigned short delay_millisec)
{
	int  result = 0;
	int  ret_val;

	cmd_index &= CMD_FLD_CMD_INDEX;

	synopmob_set_register(O_RINTSTS, INTSTS_FLD_INT_STATUS);

	ret_val = dwcmob_status_wait_until_inactive(STATUS_FLD_DATA_BUSY, WAIT_RETRIES_MAX);
	if ( ret_val != 0 ) {
		return ret_val;
	}

	synopmob_set_register(O_CMDARG, cmdarg_reg);
	synopmob_set_register(O_CMD, (cmd_index|cmd_option|0x20000000)&0x7fffffff);
	synopmob_start_command();

	//dwcmob_poll_cmd_register();

	/* Checks RINTSTS register for CMD Done. */
	if ( BIT_IS_SET(cmd_option,CMD_RESP_EXPECTED) ) {
		ret_val = dwcmob_rintsts_wait_until_active(INTSTS_FLD_CMD_DONE, WAIT_RETRIES_MAX);
		if ( ret_val != 0 ) {
			//printf("status_wait_until_inactive() failed.\n");
			return ret_val;
		}
	}

	// Clears Command-Done bit
	result = synopmob_read_register(O_RINTSTS) & (~INTSTS_FLD_CMD_DONE) & INTSTS_FLD_INT_STATUS;

	synopmob_set_register(O_RINTSTS, INTSTS_FLD_ALL);

	if ( delay_millisec > 0 )
		Delay_ms(delay_millisec);  // Wait mandatorily for the card to be ready.

	return result;
}

int dwcmob_poll_cmd_register(void)
{
	u32  num_of_retries = 0;

	while ( synopmob_read_register(O_CMD) & CMD_FLD_START_CMD ) {
		if ( num_of_retries++ > WAIT_RETRIES_MAX )
		{
			return ERR_WAITRETRIESOVER;
		}

		Delay_us(1);
	}

	return 0;
}

int dwcmob_status_wait_until_inactive(unsigned int check_bit, int retry_cnt)
{
	int  num_of_retries = 0;

	if ( retry_cnt <= 0 )
		retry_cnt = WAIT_RETRIES_MAX;

	while ( synopmob_regbit_is_set(O_STATUS,check_bit) )
	{
		if ( num_of_retries++ > WAIT_RETRIES_MAX )
		{
			return ERR_WAITRETRIESOVER;
		}
		Delay_us(1);
	}
	return 0;
}

int dwcmob_rintsts_wait_until_active(unsigned int check_bit, int retry_cnt)
{
	int  num_of_retries = 0;

	if ( retry_cnt <= 0 )
		retry_cnt = WAIT_RETRIES_MAX;

	while ( ! synopmob_regbit_is_set(O_RINTSTS,check_bit) )
	{
		if ( num_of_retries++ > WAIT_RETRIES_MAX ) {
			return ERR_CMDRETRIESOVER;
		}
		Delay_us(1);
	}
	return 0;
}


unsigned int dwcmob_get_rca(void)
{
	return g_rca;
}


unsigned char dwcmob_get_csd_ver(void)
{
	return g_csd.csd_structure;
}


/* User print function for debug purpose
 */
 
 /* Disable global interrupt. */
void dwcmob_disable_intr() 
{
	synopmob_clear_register_bits(O_CTRL, CTRL_FLD_INT_ENABLE);
}

/* Enable global interrupt. */
void dwcmob_enable_intr()
{
	synopmob_set_register_bits(O_CTRL, CTRL_FLD_INT_ENABLE);
}

int dwcmob_deselect_card()
{
	int  result = 0;
	unsigned int  resp = 0;

	//FDEBUG("\n%s(): begin\n", __FUNCTION__);

	result = mmc_cmd7( SET_ARG_RCA(0x0));
	if ( result != 0 )
		return result;

	mmc_cmd13( SET_ARG_RCA(g_rca));
	resp = synopmob_read_register(O_RESP0);

	if ( R1CS_CC_ERROR(resp) || R1CS_ERROR(resp) ) {
		//debug_code_info();
		return ERR_CCERR;
	}

	//FDEBUG("%s(): end\n", __FUNCTION__);

	return 0;
}
