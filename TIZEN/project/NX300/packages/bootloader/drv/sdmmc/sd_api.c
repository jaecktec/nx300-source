// sd_api.c
//

#include "sd_api.h"

#include "dwcmob_inc.h"
#include "memory.h"


static SCR_reg  g_scr;


/* SD_CMD8: SEND_IF_COND */
int sd_check_interface_condition(void)
{
	Card_type  card_type;
	int  rintsts = 0;
	int  retry;
	BOOL  bResponse;

	dwcmob_reset_card();

	/* Request SD Memory Card interface condition */
	for ( retry = 0; retry < CMD_RETRIES_MAX; retry ++ )
	{
		rintsts = sd_cmd8(SD_CMD8_VHS(SD_CMD8_20TO36)|SD_CMD8_CHECK_PATTERN(0x0aa));
		if ( rintsts == 0 )
			break;
		Delay_ms(POST_CMD_DELAY_NORM);
	}
	if ( rintsts == 0 )
		bResponse = TRUE;  // Card returns response
	else
		bResponse = FALSE;   // No response

	/* Return Card Type  */
	card_type = sd_check_operating_condition(bResponse);

	return card_type;
}

/* SD_ACMD41: SD_SEND_OP_COND */
int sd_check_operating_condition(int bResponse)
{
	int  rintsts = 0;
	int  retry;
	BOOL  bCCS;

	if ( bResponse )
	{	// Card returns response: Ver2.00 or later SD Memory Card
		//FDEBUG("    . Checking SD ver2.00\n");

		/* Valid Response? */
		if ( ! synopmob_read_reg_bits_matched(O_RESP0,(SD_CMD8_VHS(0x01)|SD_CMD8_CHECK_PATTERN(0x0aa))) )
			return CARDTYPE_UNUSABLE;

		/* Card Power Up */
		retry = 0;
		do
		{
			if ( retry++ > CMD_RETRIES_MAX )
			{
				return CARDTYPE_UNUSABLE;
			}

			rintsts = mmc_cmd55(0x0000);
			if ( rintsts != 0 ){
////				Delay_ms(POST_CMD_DELAY_NORM);
				continue;
			}
			rintsts = sd_acmd41(SD_HCS|OCR_27_TO_36);
			if ( rintsts != 0 ){
////				Delay_ms(POST_CMD_DELAY_NORM);
				continue;
			}

			if ( ! synopmob_read_reg_bits_matched(O_RESP0,OCR_27_TO_36) ) {
				return CARDTYPE_UNKNOWN;
			}
		} while ( ! synopmob_read_reg_bits_matched(O_RESP0,OCR_POWER_UP_STATUS) );

		/* Check Check Card Capacity Status (CCS) */
		if ( synopmob_read_reg_bits_matched(O_RESP0,(OCR_POWER_UP_STATUS|SD_OCR_CCS)) )
			bCCS = TRUE;
		else
			bCCS = FALSE;

		/* CCS in Response? */
		if ( bCCS )
			return CARDTYPE_SD_HC;
		else
			return CARDTYPE_SD_200;
	} else
	{	// No response: Ver2.00 or later SD Memory Card(voltage mismatch) or Ver1.X SD Memory Card or not SD Memory Card
		//FDEBUG("    . Checking SD ver1.x: ");

		/* Card Power Up */
		retry = 0;
		do
		{
			if ( retry++ > CMD_RETRIES_MAX )
			{
				return CARDTYPE_UNUSABLE;
			}

			rintsts = mmc_cmd55(0x0000);
			if ( rintsts != 0 ){
////				Delay_ms(POST_CMD_DELAY_NORM);
				continue;
			}

			rintsts = sd_acmd41(OCR_27_TO_36);
			if ( rintsts != 0 ){
////				Delay_ms(POST_CMD_DELAY_NORM);
				continue;
			}

			if ( ! synopmob_read_reg_bits_matched(O_RESP0,OCR_27_TO_36) ) {
				return CARDTYPE_UNKNOWN;
			}
		} while ( ! synopmob_read_reg_bits_matched(O_RESP0,OCR_POWER_UP_STATUS) );

		return CARDTYPE_SD_1X;
	}

	return CARDTYPE_UNKNOWN;
}

int sd_read_scr(unsigned int rca)
{
#define SCR_SIZE			8  // In bytes
#define NUM_SCR_DATA		(SCR_SIZE/FIFO_WIDTH)

	unsigned int  data[NUM_SCR_DATA];
	int  result;
	int  retry;

	ZeroMemory(&g_scr, sizeof(SCR_reg));
	ZeroMemory(data, sizeof data);

	synopmob_set_register(O_BLKSIZ, SCR_SIZE);
	synopmob_set_register(O_BYTCNT, SCR_SIZE);

	dwcmob_reset_fifo();

	/* Read SCR */
	retry = 0;
	do
	{
		if ( retry++ > CMD_RETRIES_MAX )
		{
			return ERR_CMDRETRIESOVER;
		}

		result = mmc_cmd55(SET_ARG_RCA(rca));
		if ( result != 0 ){
////			Delay_ms(POST_CMD_DELAY_NORM);
			continue;
		}
		result = sd_acmd51();
		if ( result != 0 ){
////			Delay_ms(POST_CMD_DELAY_NORM);
			continue;
		}

	} while ( result );

	result = dwcmob_read_data(data, NUM_SCR_DATA);
	if ( result == NUM_SCR_DATA )
	{
		g_scr.scr_structure	= GET_BITS_BETWEEN(4,7,data);
		g_scr.sd_spec		= GET_BITS_BETWEEN(0,3,data);
		g_scr.data_stat_after_erase	= GET_BITS_BETWEEN(15,15,data);
		g_scr.sd_security		= GET_BITS_BETWEEN(12,14,data);
		g_scr.sd_bus_widths	= GET_BITS_BETWEEN(8,11,data);
	}

	return 0;
}

#if 0  /* 20090708 by geunjae.yu */
unsigned char sd_get_sd_spec_ver(void)
{
	return g_scr.sd_spec;
}
#endif
