// mmc_cmd.c
//

/* Comment about Response Register (RESP3~RESP0)
 *
 *  - If a short-response command sent to card is expected to receive a short response, RESP0 register shoud be checked but
 *    it is expected to receive a long response, RESP3 register shoud be checked.
 *    Therefore, careful treatment is requied.
 */

#include "mmc_cmd.h"

#include "dwcmob_inc.h"


/* MMC_CMD0
     - Type: bc
     - Argument:
         [31:0] stuff bits
     - Resp: -
     - Abbreviation: GO_IDLE_STATE
     - Command Description:
         Resets the card to idle state.
 */
int mmc_cmd0(void)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD0,
			CMD_SEND_INIT_SEQUENCE | CMD_STOP_OR_ABORT_COMMAND | CMD_NO_RESP_EXPECTED,
			CMDARG_NONE, CMD0_INIT_WAIT_DELAY);
	return rintsts;
}

/* MMC_CMD1
     - Type: bc4
     - Argument:
         [31:0] OCR without busy
     - Resp: R3 - 32 bits
     - Abbreviation: SEND_OP_COND
     - Command Description:
         Asks the card, in idle state, to send its Operating Configurations Register contents
         in the response on the CMD line.
 */
 #if 0	/* it wasn't called */
int mmc_cmd1(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD1,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED),
			cmd_arg, POST_CMD_DELAY);
	return rintsts;
}
#endif

/* MMC_CMD2
     - Type: bcr
     - Argument:
         [31:0] stuff bits
     - Resp: R2 - 128 bits
     - Abbreviation: ALL_SEND_CID
     - Command Description:
         Asks the card to send its CID number on the CMD line.
 */
int mmc_cmd2(void)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD2,
			(CMD_RESP_EXPECTED | CMD_LONG_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			CMDARG_NONE, POST_CMD_DELAY);
	return rintsts;
}

/* MMC_CMD3
     - Type: ac
     - Argument:
         [31:16] RCA
         [15:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: SET_RELATIVE_ADDR
     - Command Description:
         Assigns relative address to the card.
 */
 #if 0	/* it wasn't called */
int mmc_cmd3(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD3,
			(CMD_RESP_EXPECTED|CMD_SHORT_RESP_EXPECTED|CMD_CHECK_RESP_CRC),
			cmd_arg, POST_CMD_DELAY);
	return rintsts;
}
#endif

/* MMC_CMD6
     - Type: ac
     - Argument:
         [31:26] Set to 0
         [25:24] Access
         [23:16] Index
         [15:8] Value
         [7:3] Set to 0
         [2:0] Cmd Set
     - Resp: R1b - 32 bits, busy signal on DAT0: STATUS[9]=data_busy
     - Abbreviation: SWITCH
     - Command Description:
         Switches the mode of operation of the selected card or modifies the EXT_CSD registers.
 */
int mmc_cmd6(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD6,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			cmd_arg, 0);
	return rintsts;
}

/* MMC_CMD7
     - Type: ac
     - Argument:
         [31:16] RCA
         [15:0] stuff bits
     - Resp: R1/R1b - 32 bits / 32 bits, busy signal on DAT0: STATUS[9]=data_busy
	     (R1 while selecting from Stand-By State to Transfer State; R1b while selecting from Disconnected State to Programming State)
     - Abbreviation: SELECT/DESELECT_CARD
     - Command Description:
         Command toggles a card between the stan-by and transfer states or between the programming and disconnect states.
         In both cases the card is selected by its own relative address and gets deselected by any other address;
         address 0 deselects the card
 */
int mmc_cmd7(unsigned int cmd_arg)
{
	int  rintsts = 0;
	if ( cmd_arg )  /* Select Card by RCA */
	{
		rintsts = dwcmob_send_serial_command(MMC_CMD7,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			cmd_arg, POST_CMD_DELAY);
	} else  /* Deselect Card */
	{
		rintsts = dwcmob_send_serial_command(MMC_CMD7,
			CMD_NO_RESP_EXPECTED,
			cmd_arg, POST_CMD_DELAY);
	}
	return rintsts;
}

/* MMC_CMD8
     - Type: adtc
     - Argument:
         [31:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: SEND_EXT_CSD
     - Command Description:
         The card sends its EXT_CSD register as block of data.
 */
 #if 0	/* it wasn't called */
int mmc_cmd8(void)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD8,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			CMDARG_NONE, 0);
	return rintsts;
}
#endif

/* MMC_CMD9
     - Type: ac
     - Argument:
         [31:16] RCA
         [15:0] stuff bits
     - Resp: R2 - 128 bits
     - Abbreviation: SEND_CSD
     - Command Description:
         Addressed card sends its card-specific data (CSD) on the CMD line.
 */
int mmc_cmd9(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD9,
			(CMD_RESP_EXPECTED | CMD_LONG_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			cmd_arg, POST_CMD_DELAY);
	return rintsts;
}

/* MMC_CMD12
     - Type: ac
     - Argument:
         [31:0] stuff bits
     - Resp: R1/R1b - 32 bits / 32 bits, busy signal on DAT0: STATUS[9]=data_busy
	     (R1 for read cases and R1b for write cases)
     - Abbreviation: STOP_TRANSMISSION
     - Command Description:
         Forces the card to stop transmission.
 */
int mmc_cmd12(void)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(CMD12,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			CMDARG_NONE, 0);
	return rintsts;
}

/* MMC_CMD13
     - Type: ac
     - Argument:
         [31:16] RCA
         [15:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: SEND_STATUS
     - Command Description:
         Addressed card sends its status register.
 */
int mmc_cmd13(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts = dwcmob_send_serial_command(MMC_CMD13, (CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC), cmd_arg, 0);

	return rintsts;
}

/* MMC_CMD14
     - Type: adtc
     - Argument:
         [31:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: BUSTEST_R
     - Command Description:
         A host reads the reversed bus testing data pattern from a card.
 */
int mmc_cmd14(void)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD14,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			CMDARG_NONE, 0);
	return rintsts;
}

/* MMC_CMD16
     - Type: ac
     - Argument:
         [31:0] block length
     - Resp: R1 - 32 bits
     - Abbreviation: SET_BLOCKLEN
     - Command Description:
         Sets the block length (in bytes) for all following block commands (read and write). Default block length is specified in the CSD.
 */
int mmc_cmd16(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD16,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			cmd_arg, 0);
	return rintsts;
}

/* MMC_CMD17
     - Type: adtc
     - Argument:
         [31:0] data address
     - Resp: R1 - 32 bits
     - Abbreviation: READ_SINGLE_BLOCK
     - Command Description:
         Reads a block of the size selected by the SET_BLOCKLEN command.
 */
int mmc_cmd17(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD17,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC
			| CMD_DATA_TRANSFER_EXPECTED | CMD_READ_FROM_CARD | CMD_WAIT_FOR_PRV_DATA_XFER_COMPLETION),
			cmd_arg, 0);
	return rintsts;
}

/* MMC_CMD18
     - Type: adtc
     - Argument: [31:0] data address
     - Resp: R1 - 32 bits
     - Abbreviation: READ_MULTIPLE_BLOCK
     - Command Description:
         Continuously transfers data blocks from card to host until interrupted by a stop
         command, or the requested number of data blocks is transmitted.
 */
int mmc_cmd18(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD18,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC
			| CMD_FLD_DATA_EXPECTED | CMD_READ_FROM_CARD | CMD_WAIT_FOR_PRV_DATA_XFER_COMPLETION),
			cmd_arg, 0);
	return rintsts;
}

/* MMC_CMD19
     - Type: adtc
     - Argument:
         [31:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: BUSTEST_W
     - Command Description:
         A host sends the bus test data pattern to a card.
 */
int mmc_cmd19(void)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD19,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			CMDARG_NONE, 0);
	return rintsts;
}

/* MMC_CMD24
     - Type: adtc
     - Argument:
         [31:0] data address
     - Resp: R1 - 32 bits
     - Abbreviation: WRITE_BLOCK
     - Command Description:
         Writes a block of the size selected by the SET_BLOCKLEN command.
		 (The transferred data must not cross a physical block boundary, unless READ_BLK_MISALIGN is set in the CSD register)
 */
int mmc_cmd24(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD24,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC
			| CMD_DATA_TRANSFER_EXPECTED | CMD_WRITE_TO_CARD | CMD_WAIT_FOR_PRV_DATA_XFER_COMPLETION),
			cmd_arg, 0);
	return rintsts;
}

/* MMC_CMD25
     - Type: adtc
     - Argument:
         [31:0] data address
     - Resp: R1 - 32 bits
     - Abbreviation: WRITE_MULTIPLE_BLOCK
     - Command Description:
         Continuously writes blocks of data until a STOP_TRANSMISSION follows or the requested number of block received.
 */
int mmc_cmd25(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD25,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC
			| CMD_DATA_TRANSFER_EXPECTED | CMD_WRITE_TO_CARD | CMD_WAIT_FOR_PRV_DATA_XFER_COMPLETION),
			cmd_arg, 0);
	return rintsts;
}

/* MMC_CMD42
     - Type: adtc
     - Argument:
         [31:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: LOCK_UNLOCK
     - Command Description:
         Used to set/reset the password or lock/unlock the card. The size of the data block is set by the SET_BLOCK_LEN command.
 */
#if 0
int mmc_cmd42(void)
{
	int  rintsts = 0;
	unsigned int  cmd_arg;


	printf("MMC : Send CMD_42 - Card Lock/Unlock \n\n");

	synopmob_set_register(O_CTYPE, SET_CARD_WIDTH(0,CTYPE_1_BIT_MODE));
	synopmob_set_register(O_BLKSIZ, 16);  // Block size is 16
	synopmob_set_register(O_BYTCNT, 16);  // Byte count is 16

	synopmob_set_register(O_DATA, 0x04031001);  // Total 16 byte
	synopmob_set_register(O_DATA+4, 0x08070605);
	synopmob_set_register(O_DATA+8, 0x0c0b0a09);
	synopmob_set_register(O_DATA+12, 0x100f0e0d);

	cmd_arg = CMDARG_NONE;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD42,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC
			| CMD_DATA_TRANSFER_EXPECTED | CMD_WRITE_TO_CARD | CMD_WAIT_FOR_PRV_DATA_XFER_COMPLETION),
			cmd_arg, POST_CMD_DELAY);

	return rintsts;
}
#endif

/* MMC_CMD55
     - Type: ac
     - Argument:
         [31:16] RCA
         [15:0] stuff bits
     - Resp: R1 - 32 bits
     - Abbreviation: APP_CMD
     - Command Description:
         Indicates to the card that the next command is an application specific command rather than a standard command.
 */
int mmc_cmd55(unsigned int cmd_arg)
{
	int  rintsts;
	rintsts =
		dwcmob_send_serial_command(MMC_CMD55,
			(CMD_RESP_EXPECTED | CMD_SHORT_RESP_EXPECTED | CMD_CHECK_RESP_CRC),
			cmd_arg, 0);
	return rintsts;
}
