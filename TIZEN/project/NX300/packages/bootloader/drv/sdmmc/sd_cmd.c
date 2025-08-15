// sd_cmd.c
//

/* Comment about Response Register (RESP3~RESP0)
 *
 *  - If a short-response command sent to card is expected to receive a short response, RESP0 register shoud be checked but
 *    it is expected to receive a long response, RESP3 register shoud be checked.
 *    Therefore, careful treatment is requied.
 */

#include "sd_cmd.h"

#include "dwcmob_inc.h"


/* SD_CMD3
     - Type:
     - Argument:
     - Resp: R3 - 32 bits
     - Abbreviation: SEND_RELATIVE_ADDR
     - Command Description:
         Ask the card to publish a new relative address (RCA).
 */
int sd_cmd3(void)
{
	int  rintsts;
	rintsts = dwcmob_send_serial_command(SD_CMD3, 
			(CMD_RESP_EXPECTED|CMD_SHORT_RESP_EXPECTED|CMD_CHECK_RESP_CRC),
			CMDARG_NONE, POST_CMD_DELAY);
	return rintsts;
}

/* SD_CMD8
     - Type:
     - Argument:
     - Resp: R7 - 32 bits
     - Abbreviation: SEND_IF_COND
     - Command Description:
         Sends SD Memory Card interface condition, which includes host supply voltage information and
         asks the card whether card supports voltage. Reserved bits shall be set to '0'.
 */
int sd_cmd8(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts = dwcmob_send_serial_command(SD_CMD8, 
			(CMD_RESP_EXPECTED|CMD_SHORT_RESP_EXPECTED|CMD_CHECK_RESP_CRC), 
			cmd_arg, POST_CMD_DELAY);
	return rintsts;
}

/* SD_ACMD6
     - Type: ac
     - Argument:
	     [31:2] stuff bits
		 [1:0] bus width
     - Resp: R1 - 32 bits
     - Abbreviation: SET_BUS_WIDTH
     - Command Description:
         Defines the data bus width ('00'=1bit or '10'=4 bits bus) to be used for data transfer.
		 The allowed data bus widths are given in SCR register.
 */
int sd_acmd6(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts = dwcmob_send_serial_command(SD_ACMD6, 
			(CMD_RESP_EXPECTED|CMD_SHORT_RESP_EXPECTED|CMD_CHECK_RESP_CRC), 
			cmd_arg, 0);
	return rintsts;
}

/* SD_ACMD41
     - Type:
     - Argument:
     - Resp: R3 - 32 bits
     - Abbreviation: SD_SEND_OP_COND
     - Command Description:
         Sends host capacity support information (HCS) and asks the accessed card to send its operating condition register (OCR) content
         in the response on the CMD line. HCS is effective when card receives SEND_IF_COND command.
 */
int sd_acmd41(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts = dwcmob_send_serial_command(SD_ACMD41, 
			(CMD_RESP_EXPECTED|CMD_SHORT_RESP_EXPECTED), 
			cmd_arg, POST_CMD_DELAY);
	return rintsts;
}

/* SD_ACMD42
     - Type: ac
     - Argument:
         [31:1] stuff bits
         [0] set_cd
     - Resp: R1 - 32 bits
     - Abbreviation: SET_CLR_CARD_DETECT
     - Command Description:
         Connect[1]/Disconnect[0] the 50 KOhm pull-up resistor on CD/DAT3 (pin 1) of the card.
 */
int sd_acmd42(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts = dwcmob_send_serial_command(SD_ACMD42, 
			(CMD_RESP_EXPECTED|CMD_SHORT_RESP_EXPECTED|CMD_CHECK_RESP_CRC), 
			cmd_arg, 0);
	return rintsts;
}

/* SD_ACMD51
     - Type: adtc
     - Argument:
         [31:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: SEND_SCR
     - Command Description:
         Reads the SD Configuration Register (SCR).
 */
int sd_acmd51(void)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(SD_ACMD51,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC
			| CMD_DATA_TRANSFER_EXPECTED | CMD_READ_FROM_CARD | CMD_WAIT_FOR_PRV_DATA_XFER_COMPLETION),
			CMDARG_NONE, 0);
	return rintsts;
}
