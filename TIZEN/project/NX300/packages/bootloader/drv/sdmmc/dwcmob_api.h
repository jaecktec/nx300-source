// dwcmob_api.h
//

#ifndef _DWCMOB_API_H
#define _DWCMOB_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include "synopmob_bus.h"


#define RESPONSE_SIZE_MAX			16  // The maximum size of card register in bytes

/* Read Function Only Option for Booter */
#define _BOOTER_READ_FUNC_ONLY_

/* Transfer Options */
#define MULTIPLE_BLOCK_TRANSFER
#define INTERNAL_DMAC

/* Clock Frequency */
#define DEFAULT_CLK_FREQ			400000  // 400 kHz
//#define OPER_CLK_FREQ				(_SYNOPMOB_M_CLK/4)  // DWC_mobile_storage_host operating clock frequency
//#define OPER_CLK_FREQ				(_SYNOPMOB_M_CLK/2)
#define OPER_CLK_FREQ				(_SYNOPMOB_M_CLK>>1)

/* MMC Plus: Supported Max. Bus Width */
#define MMC_PLUS_MAX_BUS_WIDTH		4  // 8-bit bus width is not supported in this project.
#define SD_DEFAULT_BUS_WIDTH			4

	/*  Delay time in milli-seconds after sending command */
#define POST_CMD_DELAY_MIN			2	// Mininum value
#define POST_CMD_DELAY_NORM			10 	// Normal value
#define POST_CMD_DELAY_MAX			100	// Maximum value
#define POST_CMD_DELAY				POST_CMD_DELAY_NORM


#define KILO_HERTZ				(1000)
#define MEGA_HERTZ				(1000000)

#define ONE_KILO_BYTE				(1024)
#define ONE_MEGA_BYTE				(1024*1024)
#define ONE_GIGA_BYTE				(1024*1024*1024)


	/* File System */
#define FAT32_PRESERVE_SIZE			65536  // 0x10000

	/* Power up */
#define POWER_UP_TIME_TO_VDD_MIN		250  // in milli-seconds; The voltage is reached to Vdd_min within 250ms after supplying power to the card.
#define SUPPLY_RAMP_UP_TIME_MAX		1    // in milli-seconds; Initialization delay: The maximum of 1 msec, 74 clock cycles and supply ramp up time
#define POWER_DOWN_TIME			POWER_UP_TIME_TO_VDD_MIN  // jihun.kwak

	/* The number of cards */
#define NUM_CARDS()				HCON_NUM_CARDS(synopmob_read_register(O_HCON))

	/* Max. Transfer Error Count */
#define XFER_ERR_MAX		5


/*
 * Structure type definitions
 */
	/* CID(Card IDentification) Register */
typedef struct _CID_REGISTER {
	unsigned char  _resp_buf[RESPONSE_SIZE_MAX];

	unsigned char	mid;      /* Manufacturer ID */
	unsigned short	oid;      /* OEM/Application ID */
	unsigned char	pnm[7];   /* Product Name + '\0', MMC only */
	unsigned char	prv;      /* Product Version */
	unsigned int	psn;      /* Product Serial Number */
	unsigned char	mdt;      /* Manufacturing date, MMC only */

	/* SD only */
	unsigned char	pnm_sd[6]; /* Product Name + '\0', SD only */
	unsigned short	mdt_sd;    /* Manufacturing date, SD only */
} CID_reg;

	/* CSD register, rwe == read/write/erase */
typedef struct _CSD_REGISTER {
	unsigned int  _resp_buf[4];

	/*                                      Name                                                Field               Width  Cell-Type  CSC-slice */
	unsigned char	csd_structure;       /*  CSD structure                                                                                      */
	// Reserved                          /*                                                                                                     */
	unsigned char	taac;                /*  Data read access-time 1                                                                            */
	unsigned char	nsac;                /*  Data read access-time 2 in CLK cycles (NSAC*100)                                                   */
	unsigned char	tran_speed;          /*  Max. bus clock frequency (MMC) 
	                                         Max. data transfer rate (SD)                                                                       */
	unsigned short	ccc;                 /*  Card command classes                                                                               */
	unsigned char	read_bl_len;         /*  Max. read data block length                                                                        */
	unsigned char	read_bl_partial;     /*  Partial blocks for read allowed                                                                    */
	unsigned char	write_blk_misalign;  /*  Write block misalignment                                                                           */
	unsigned char	read_blk_misalign;   /*  Read block misalignment                                                                            */
	unsigned char	dsr_imp;             /*  DSR implemented                                                                                    */
	// Reserved                          /*                                                                                                     */
	unsigned int	c_size;              /*  Device size                                                                                        */
	unsigned char	vdd_r_curr_min;      /*  Max. read current @ Vdd min                                                                        */
	unsigned char	vdd_r_curr_max;      /*  Max. read current @ Vdd max                                                                        */
	unsigned char	vdd_w_curr_min;      /*  Max. write current @ Vdd min                                                                       */
	unsigned char	vdd_w_curr_max;      /*  Max. write current @ Vdd max                                                                       */
	unsigned char	c_size_mult;         /*  Device size multiplier                                                                             */

	unsigned char	wp_grp_size;         /*  Write protect group size                                                                           */
	unsigned char	wp_grp_enable;       /*  Write protect group enable                                                                         */

	unsigned char	r2w_factor;          /*  Write speed factor                                                                                 */

	unsigned char	write_bl_len;        /*  Max. write data block length                                                                       */
	unsigned char	write_bl_partial;    /*  Partial blocks for write allowed                                                                   */
	// Reserved                          /*                                                                                                     */

	/*********************************************************************************************/
	unsigned char	file_format_grp;     /*  File format group, rw                                                                              */
	unsigned char	copy;                /*  Copy flag (OTP), rw                                                                                */
	unsigned char	perm_write_protect;  /*  Permanent write protection, rw                                                                     */
	unsigned char	tmp_write_protect;   /*  Temporary write protection, rwe                                                                    */
	unsigned char	file_format;         /*  File format, rw                                                                                    */

	unsigned char	crc;                 /*  CRC                                                                                                */

	union {
		struct _CSD_MMC_ONLY {
			unsigned char	spec_vers;           /*  System specification version (MMC only)                                                            */
			unsigned char	erase_grp_size;      /*  Erase group size (MMC only)                                                                        */
			unsigned char	erase_grp_mult;      /*  Erase group size multtiplier (MMC only)                                                            */
			unsigned char	default_ecc;         /*  Manufacturer default ECC (MMC only)                                                                */
			unsigned char	content_prot_app;	 /*  Content protection application (MMC only)                                                          */
			unsigned char	ecc;                 /*  ECC code (MMC only)                                                                                */
		} mmc_only;
		struct _CSD_SD_ONLY {
			unsigned int	erase_blk_en;        /*  Erase single block enable (SD only)                                                                */
			unsigned int	sector_size;         /*  Erase sector size (SD only)                                                                        */
		} sd_only;
	} part;
} CSD_reg;


/*
 * Declaration of functions
 */
//int dwcmob_init_bus_interrupt(void);
//int dwcmob_intr_handler(void);

int dwcmob_init_controller(void);
void dwcmob_enable_power_to_cards(BOOL b_enable_power);
int dwcmob_change_clock_source_assignment(unsigned char card_no, unsigned char div_no, unsigned char clk_div, Card_type card_type);

int dwcmob_reset_card(void);								// MMC_CMD0

int dwcmob_read_cid_register(CID_reg * p_cid, Card_type card_type);	// MMC_CMD2
void dwcmob_process_cid(CID_reg * p_cid, Card_type card_type);
int dwcmob_set_rca(Card_type card_type);				// MMC_CMD3
int dwcmob_read_csd_register(CSD_reg * p_csd, Card_type card_type);	// MMC_CMD9
void dwcmob_process_csd(CSD_reg * p_csd, Card_type card_type);

int dwcmob_set_standby_state(char card_no, Card_type card_type);				// MMC_CMD3 ~ MMC_CMD9
int dwcmob_set_transfer_state(unsigned short rca, Card_type card_type);
int dwcmob_select_card(unsigned int rca);
int dwcmob_deselect_card(void);
int dwcmob_get_card_state(unsigned int rca);			// MMC_CMD13

int dwcmob_switch_high_speed_mode(unsigned int freq, Card_type card_type);						// MMC_CMD6
int dwcmob_switch_bus_width(int bus_width, Card_type card_type);					// MMC_CMD6, SD_ACMD6+SD_ACMD42
int dwcmob_set_blocklen(unsigned int block_length);

//unsigned int dwcmob_get_num_sectors(void);
//unsigned int dwcmob_get_block_len(void);

//int dwcmob_write_block(unsigned char * write_buf, unsigned int sector_addr, unsigned int byte_cnt);
//int dwcmob_write_data(unsigned int * write_buf, unsigned int num_write);
int dwcmob_read_block(unsigned char * read_buf, unsigned int sector_addr, unsigned int byte_cnt);
int dwcmob_read_data(unsigned int * read_buf, unsigned int num_read);
int dwcmob_stop_transmission(void);
//BOOL dwcmob_is_aligned(unsigned int address);
unsigned int dwcmob_translate_address(unsigned int sector_address);

void dwcmob_reset_fifo(void);
//int dwcmob_enable_all_clocks(void);
int dwcmob_send_clock_only_cmd(void);

int dwcmob_send_serial_command(unsigned int cmd_index, unsigned int cmd_option, unsigned int cmdarg_reg, unsigned short delay_millisec);
int dwcmob_poll_cmd_register(void);

int dwcmob_status_wait_until_inactive(unsigned int check_bit, int retry_cnt);
//int dwcmob_status_wait_until_active(unsigned int check_bit, int retry_cnt);
//int dwcmob_rintsts_wait_until_inactive(unsigned int check_bit, int retry_cnt);
int dwcmob_rintsts_wait_until_active(unsigned int check_bit, int retry_cnt);

//void dwcmob_enable_init_msg(BOOL b_enable);
//BOOL dwcmob_init_msg_enabled(void);

//void dwcmob_enable_debug_msg(BOOL b_enable);
//BOOL dwcmob_debug_msg_enabled(void);

//Card_type  dwcmob_get_card_type(void);
unsigned int dwcmob_get_rca(void);
//CID_reg * dwcmob_get_cid_struct(void);
//CSD_reg * dwcmob_get_csd_struct(void);
unsigned char dwcmob_get_csd_ver(void);

void dwcmob_disable_intr();
void dwcmob_enable_intr();
void dwcmob_reset_controller(void);

	/* Function definitions */
#define dwcmob_status_wait_until_fifo_empty()		while ( ! STATUS_GET_FIFO_EMPTY() )

	/* Debug functions */
void _output_cid(CID_reg * p_cid, Card_type card_type);
void _output_csd(CSD_reg * p_csd, Card_type card_type);

void dwcmob_null_printf(const char * format, ...);  // User print function for debug purpose


/*
 * Declaration of external types
 */
	/* External variables */
//extern CID_reg  g_cid;
//extern CSD_reg  g_csd;

extern unsigned int  g_start_addr;
extern unsigned int  g_end_addr;
extern unsigned int  g_byte_cnt;


	/* External functions */
//extern void dwcmob_null_printf(const char * format, ...);  // User print function for debug purpose


#ifdef __cplusplus
}
#endif

#endif  // _DWCMOB_API_H
