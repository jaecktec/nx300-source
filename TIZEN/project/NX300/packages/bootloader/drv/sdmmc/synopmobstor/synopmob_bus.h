// synopmob_bus.h
//

/** \file
 * Preprocessor defines and function prototypes for the host controller driver.
 *
 * \internal
 * 			REVISION HISTORY
 * ------------------------------------------------------------
 *
 * <user>	<date>		<comments>
 * bdeb
 *
 *
 */

#ifndef _SYNOP_BUS_H
#define _SYNOP_BUS_H

#ifdef __cplusplus
extern "C" {
#endif


#include "synopmob_bus_interface.h"


//#define FIFO_DEPTH			32	/* Original depth */
#define FIFO_DEPTH			128	/* 2008.10.17: FIFO size was increased to 128 depth. */
#define FIFO_WIDTH			4	/* 32-bit word size in bytes */

#define FIFO_SLICE_BYTES		(FIFO_DEPTH*FIFO_WIDTH) 
#define FIFO_NUM_SLICE			(BLKSIZ_DEFAULT_BLOCK_SIZE/FIFO_SLICE_BYTES)


/* Misc defines */
#define CMD_RESP_TIMEOUT		25
#define CMD_RETRIES_MIN		10
#define CMD_RETRIES_MAX		100
#define WAIT_RETRIES_MAX		300000//200000

#define FOREACH(h,i)			for((i)=(h);(i);(i)=(i)->next)


/* jihun.kwak: Card Write/Read definition */
#define CARD_WRITE			1
#define CARD_READ			0


/* Defines card types */
#define MMC_SD_FLAG			0x0100
#define MMC_HD_FLAG			0x0200
#define SD_1X_FLAG			0x1000
#define SD_200_FLAG			0x2000
#define SD_HC_FLAG			0x4000

typedef enum _CARD_TYPE {
	CARDTYPE_UNUSABLE	= -1,
	CARDTYPE_UNKNOWN	= 0,
	CARDTYPE_MMC		= 1,
	CARDTYPE_MMC_SD	= MMC_SD_FLAG | CARDTYPE_MMC,  // Standard density (¡Â 2GB)
	CARDTYPE_MMC_HD	= MMC_HD_FLAG | CARDTYPE_MMC,  // High Density (> 2GB)
	CARDTYPE_SD		= 2,                           // Includes all type of SD cards.
	CARDTYPE_SD_1X	= SD_1X_FLAG  | CARDTYPE_SD,
	CARDTYPE_SD_200	= SD_200_FLAG | CARDTYPE_SD,
	CARDTYPE_SD_HC	= SD_HC_FLAG  | CARDTYPE_SD_200,
	CARDTYPE_SDIO		= 6,
	CARDTYPE_SDCOMBO	= 7,
	CARDTYPE_CEATA	= 8,
} Card_type;

#define GET_BASE_CARDTYPE(card_type)		((card_type)&0x0ff)


/* SD Physical Layer Specification Version */
typedef enum _SD_SPEC_VERSION {
	SDSPEC_ERROR   = -1,
	SDSPEC_1_0X    = 0,
	SDSPEC_1_10    = 1,
	SDSPEC_2_00    = 2,
} SD_spec;


/* Error Codes */
typedef enum _ERROR_CODE {
	ERR_NONE		= 0,
	ERR_CARDNOTCONN	= -1,   // Card is not connected
	ERR_CMDNOTSUPP	= -2,   // CMD is not supported
	ERR_INVALIDCARDNUM	= -3,   // Invalid card number
	ERR_RESPTIMEOUT	= -4,   // Response time-out
	ERR_CARDNOTFOUND	= -5,   // Card is not found
	ERR_CMDRETRIESOVER	= -6,   // CMD retries is over
	ERR_CMDINPROGRESS	= -7,   // CMD is in progress
	ERR_WAITRETRIESOVER	= -8,   // Wait retries is over
	ERR_NOTSUPPORTED	= -9,   // Not supported
	ERR_RESPRECEP		= -10,  // Response reception
	ERR_ENUMERATE		= -11,  // Enumerate
	ERR_HARDWARE		= -12,  // Hardware
	ERR_NOMEMORY		= -13,  // No memory
	ERR_FSMSTATE		= -14,  // FSM (Functional State Machine) State
	ERR_ADDRESSRANGE	= -15,  // Address range
	ERR_ADDRESSMISALIGN	= -16,  // Address mis-align
	ERR_BLOCKLEN		= -17,  // Block length
	ERR_ERASESEQERR	= -18,  // Erase sequence error
	ERR_ERASEPARAM	= -19,  // Erase parameter
	ERR_WP_VIOLATION	= -20,  // Write protection
	ERR_CARDLOCKED	= -21,  // Card is locked
	ERR_CRC		= -22,  // CRC
	ERR_ILLEGALCOMMAND	= -23,  // Illegal command
	ERR_ECCFAILED		= -24,  // ECC (Error Correction Codes)
	ERR_CCERR		= -25,  // Internal card controller error
	ERR_ERROR		= -26,  // A general or an unknown error
	ERR_UNKNOWN		= -27,  // Unknown
	ERR_UNDERRUN		= -28,  // Underrun
	ERR_OVERRUN		= -29,  // Overrun
	ERR_CSDOVERWRITE	= -30,  // CSD overwrite
	ERR_ERASERESET	= -31,  // Erase reset
	ERR_DATATIMEOUT	= -32,  // Data time-out
	ERR_UNDERWRITE	= -33,  // Under-write
	ERR_OVERREAD		= -34,  // Over-read
	ERR_ENDBITERR		= -35,  // End-bit error
	ERR_DCRC		= -36,  // Data CRC Error
	ERR_STARTBIT		= -37,  // Start bit
	ERR_TIMEROUT		= -38,  // Timer out
	ERR_CARDNOTREADY	= -39,  // Card is not ready
	ERR_BADFUNC		= -40,  // Bad function
	ERR_PARAM		= -41,  // Parameter
	ERR_NOTFOUND		= -42   // Not found
} Error_Code;


/* Operation Conditions Register (OCR) Register Definition */
#define OCR_POWER_UP_STATUS		0x80000000      // OCR[31]   ; Card power up status bit (busy)
#define OCR_ACCESS_MODE		0x60000000		// OCR[30:29]; Assess Mode
#define OCR_BYTE_MODE_0		0x00000000		//    - 00b (byte mode, Standard density (¡Â 2GB))
#define OCR_BYTE_MODE_1		0x60000000		//    - 11b (byte mode, Standard density (¡Â 2GB))
#define OCR_SECTOR_MODE		0x40000000		//    - 10b (sector mode, High Density (> 2GB))
#define OCR_27_TO_36			0x00FF8000      // OCR[23:15]; 2.7 - 3.6
#define OCR_20_TO_26			0x00007F00      // OCR[14:8] ; 2.0 - 2.6
#define OCR_170_TO_195			0x00000010      // OCR[7]    ; 1.70 - 1.95

#define MMC_OCR_ACCESS_MODE		0x60000000      // MMC_OCR[30:29]; Access Mode
#define MMC_OCR_RESERVED_1		0x1f000000      // MMC_OCR[28:24]; Reserved
#define MMC_OCR_RESERVED_2		0x0000007f      // MMC_OCR[6:0]  ; Reserved
#define MMC_MOBILE_VOLTAGE		OCR_170_TO_195

#define MMC_OCR_BYTE_MODE		0x00000000
#define MMC_OCR_SECTOR_MODE		0x40000000

#define SD_HCS				0x40000000      // (OCR[30])    ; Host Capacity Status (HCS)
#define SD_OCR_CCS			0x40000000      // SD_OCR[30]   ; Card Capacity Status (CCS)
#define SD_OCR_RESERVED_1		0x3f000000      // SD_OCR[29:24]; reserved
#define SD_OCR_RESERVED_2		0x00007F00      // SD_OCR[14:8] ; reserved
#define SD_OCR_RESERVED_3		0x0000007F      // SD_OCR[6:0]  ; reserved

#define R4_RESP_ERROR_BIT		0x00010000
#define CMD39_WRITE_REG		0x00008000


/* Define Card status bits (R1) */
#define R1CS_FLD_ADDRESS_OUT_OF_RANGE	0x80000000  //
#define R1CS_FLD_ADDRESS_MISALIGN		0x40000000  //
#define R1CS_FLD_BLOCK_LEN_ERROR		0x20000000  //
#define R1CS_FLD_ERASE_SEQ_ERROR		0x10000000  //
#define R1CS_FLD_ERASE_PARAM			0x08000000  //
#define R1CS_FLD_WP_VIOLATION			0x04000000  //
#define R1CS_FLD_CARD_IS_LOCKED		0x02000000  //
#define R1CS_FLD_LCK_UNLCK_FAILED		0x01000000  //
#define R1CS_FLD_COM_CRC_ERROR		0x00800000  //
#define R1CS_FLD_ILLEGAL_COMMAND		0x00400000  //
#define R1CS_FLD_CARD_ECC_FAILED		0x00200000  //
#define R1CS_FLD_CC_ERROR			0x00100000  //
#define R1CS_FLD_ERROR				0x00080000  //
#define R1CS_FLD_UNDERRUN			0x00040000  //
#define R1CS_FLD_OVERRUN			0x00020000  //
#define R1CS_FLD_CSD_OVERWRITE		0x00010000  //
#define R1CS_FLD_WP_ERASE_SKIP		0x00008000  //
#define R1CS_FLD_RESERVED_0			0x00004000  //
#define R1CS_FLD_ERASE_RESET			0x00002000  //
#define R1CS_FLD_CURRENT_STATE_MASK		0x00001E00  //
#define R1CS_FLD_READY_FOR_DATA		0x00000100  //
#define R1CS_FLD_SWITCH_ERROR			0x00000080  //
#define R1CS_FLD_RESERVED_1			0x00000040  //
#define R1CS_FLD_APP_CMD			0x00000020  //
#define R1CS_FLD_RESERVED_2			0x00000010  //
#define R1CS_FLD_APP_SPECIFIC_MASK		0x0000000C  //
#define R1CS_FLD_MANUFAC_TEST_MASK		0x00000003  //

#define R1CS_ERROR_OCCURED_MAP		0xFDFFA080

/* card state */
typedef enum _CARD_STATE {
	CARDSTATE_ERROR	= -2,
	CARDSTATE_EMPTY = -1,
	CARDSTATE_IDLE  = 0,
	CARDSTATE_READY = 1,
	CARDSTATE_IDENT = 2,
	CARDSTATE_STBY  = 3,
	CARDSTATE_TRAN  = 4,
	CARDSTATE_DATA  = 5,
	CARDSTATE_RCV   = 6,
	CARDSTATE_PRG   = 7,
	CARDSTATE_DIS   = 8,
	CARDSTATE_BTST  = 9,
} Card_state;
//#define R1CS_CURRENT_STATE(x)				(((x)>>9)&0x0f)


/* Card Status: SD ver2.00 */
enum _CARD_STATUS {
	STAT_NO_ERROR      = 0,
	STAT_ERROR         = 1,
	STAT_NOT_PROTECTED = 0,
	STAT_PROTECTED     = 1,
	STAT_SUCCESS       = 0,
	STAT_FAILURE       = 1,
	STAT_ENABLED       = 0,
	STAT_DISABLED      = 1,
	STAT_CLEARED       = 0,
	STAT_SET           = 1,
	STAT_NOT_READY     = 0,
	STAT_READY         = 1,
};
#define	MMC_R1CS_ADDRESS_OUT_OF_RANGE(r1)		(((r1)>>31)&0x01)  // [31]   ; MMC only
#define	SD_R1CS_OUT_OF_RANGE(r1)			(((r1)>>31)&0x01)  // [31]   ; SD only
#define	MMC_R1CS_ADDRESS_MISALIGN(r1)		(((r1)>>30)&0x01)  // [30]   ; MMC only
#define	SD_R1CS_ADDRESS_ERROR(r1)			(((r1)>>30)&0x01)  // [30]   ; SD only
#define	R1CS_BLOCK_LEN_ERROR(r1)			(((r1)>>29)&0x01)  // [29]
#define	R1CS_ERASE_SEQ_ERROR(r1)			(((r1)>>28)&0x01)  // [28]
#define	R1CS_ERASE_PARAM(r1)				(((r1)>>27)&0x01)  // [27]
#define	R1CS_WP_VIOLATION(r1)				(((r1)>>26)&0x01)  // [26]
#define	R1CS_CARD_IS_LOCKED(r1)			(((r1)>>25)&0x01)  // [25]
#define	R1CS_LOCK_UNLOCK_FAILED(r1)			(((r1)>>24)&0x01)  // [24]
#define	R1CS_COM_CRC_ERROR(r1)			(((r1)>>23)&0x01)  // [23]
#define	R1CS_ILLEGAL_COMMAND(r1)			(((r1)>>22)&0x01)  // [22]
#define	R1CS_CARD_ECC_FAILED(r1)			(((r1)>>21)&0x01)  // [21]
#define	R1CS_CC_ERROR(r1)				(((r1)>>20)&0x01)  // [20]
#define	R1CS_ERROR(r1)					(((r1)>>19)&0x01)  // [19]
#define MMC_R1CS_UNDERRUN(r1)				(((r1)>>18)&0x01)  // [18]   ; MMC only
#define MMC_R1CS_OVERRUN(r1)				(((r1)>>17)&0x01)  // [17]   ; MMC only
#define	R1CS_CSD_OVERWRITE(r1)			(((r1)>>16)&0x01)  // [16]
#define	R1CS_WP_ERASE_SKIP(r1)			(((r1)>>15)&0x01)  // [15]
#define	R1CS_CARD_ECC_DISABLED(r1)			(((r1)>>14)&0x01)  // [14]
#define	R1CS_ERASE_RESET(r1)				(((r1)>>13)&0x01)  // [13]
#define	R1CS_CURRENT_STATE(r1)			(((r1)>>9) &0x0f)  // [12:9] ;
#define	R1CS_READY_FOR_DATA(r1)			(((r1)>>8) &0x01)  // [8]
#define MMC_R1CS_SWITCH_ERROR(r1)			(((r1)>>7) &0x01)  // [7]    ; MMC only
#define	R1CS_APP_CMD(r1)				(((r1)>>5) &0x01)  // [5]
#define	SD_R1CS_AKE_SEQ_ERROR(r1)			(((r1)>>3) &0x01)  // [3]    ; SD only


/*  */
#define GET_FIFO_COUNT(x)			(((x)&0x3FFE0000)>>17)
#define SET_ARG_RCA(x)				(((x)<<16)&0xFFFF0000)
#define GET_R6_RCA(x)				(((x)&0xFFFF0000)>>16)
#define RCA_FLD_VALID				0xFFFF0000

#define READY_FOR_DATA_RETRIES		20



/*
  * Macro to access arrays to dwords and extract specified bits.
  * These macros are are used to access the 4 dword CSD register. We employ this form of
  * access since we maintain the g_csd as a 4 dword entity. These macros provide a readable
  * way to access a section of the CSD without having to unfold them and store them
  * separately.
  *
  * (z[y DIV 32] ROLL-RIGHT-BY (x MOD 32 )) AND  ((2^NUM_OF_BITS_TO_EXTRACT)-1)
  * @param	x start bit
  * @param	y end bit
  * @param	z Array of dwords
  */
#define GET_BITS_BETWEEN(x,y,z)			((((z)[y>>5])>>(x&0x1F))&((1u<<(y-x+1))-1))
#define SET_BITS_BETWEEN(v,x,y,z)		((z)[y>>5])|=((v&((1u<<(y-x+1))-1))<<(x&0x1F))
#define CLEAR_BITS_BETWEEN(v,x,y,z)		((z)[y>>5])&=(~((v&((1u<<(y-x+1))-1))<<(x&0x1F)))


	/* Get CSD Register */
#define MMC_CSD_GET_CSD_STRUCTURE(x)		GET_BITS_BETWEEN(126,127,x)
#define MMC_CSD_GET_SPEC_VERS(x)		GET_BITS_BETWEEN(122,125,x)			// MMC only
#define MMC_CSD_GET_TAAC(x)			GET_BITS_BETWEEN(112,119,x)
#define MMC_CSD_GET_NSAC(x)			GET_BITS_BETWEEN(104,111,x)
#define MMC_CSD_GET_TRAN_SPEED(x)		GET_BITS_BETWEEN(96,103,x)
#define MMC_CSD_GET_CCC(x)			GET_BITS_BETWEEN(84,95,x)
#define MMC_CSD_GET_READ_BL_LEN(x)		GET_BITS_BETWEEN(80,83,x)
#define MMC_CSD_GET_READ_BL_PARTIAL(x)	GET_BITS_BETWEEN(79,79,x)
#define MMC_CSD_GET_WRITE_BLK_MISALIGN(x)	GET_BITS_BETWEEN(78,78,x)
#define MMC_CSD_GET_READ_BLK_MISALIGN(x)	GET_BITS_BETWEEN(77,77,x)
#define MMC_CSD_GET_DSR_IMP(x)		GET_BITS_BETWEEN(76,76,x)
#define MMC_CSD_GET_C_SIZE(x)			MMC_CSD_GET_C_SIZE_INLINE(x)		// MMC CSD and SD CSD Version 1.0
#define SD_CSD_V20_GET_C_SIZE(x)		SD_CSD_V20_GET_C_SIZE_INLINE(x)		// SD CSD Version 2.0

static inline unsigned int MMC_CSD_GET_C_SIZE_INLINE(unsigned int * csd_array) {	// MMC CSD and SD CSD Version 1.0
	unsigned int  bits_64_to_73 = GET_BITS_BETWEEN(64, 73, csd_array);
	unsigned int  bits_62_to_63 = GET_BITS_BETWEEN(62, 63, csd_array);
	return ((bits_64_to_73<<(63-62+1)) | bits_62_to_63);
}
static inline unsigned int SD_CSD_V20_GET_C_SIZE_INLINE(unsigned int * csd_array) {	// SD CSD Version 2.0
	unsigned int  bits_64_to_69 = GET_BITS_BETWEEN(64, 69, csd_array);
	unsigned int  bits_48_to_63 = GET_BITS_BETWEEN(48, 63, csd_array);
	return ((bits_64_to_69<<(63-48+1)) | bits_48_to_63);
}

	// MMC CSD and SD CSD Version 1.0
#define MMC_CSD_GET_VDD_R_CURR_MIN(x)	GET_BITS_BETWEEN(59,61,x)
#define MMC_CSD_GET_VDD_R_CURR_MAX(x)	GET_BITS_BETWEEN(56,58,x)
#define MMC_CSD_GET_VDD_W_CURR_MIN(x)	GET_BITS_BETWEEN(53,55,x)
#define MMC_CSD_GET_VDD_W_CURR_MAX(x)	GET_BITS_BETWEEN(50,52,x)

#define MMC_CSD_GET_C_SIZE_MULT(x)		GET_BITS_BETWEEN(47,49,x)

	// MMC only
#define MMC_CSD_GET_ERASE_GRP_SIZE(x)	GET_BITS_BETWEEN(42,46,x)
#define MMC_CSD_GET_ERASE_GRP_MULT(x)	GET_BITS_BETWEEN(37,41,x)

#define MMC_CSD_GET_WP_GRP_SIZE(x)		GET_BITS_BETWEEN(32,36,x)

	// SD CSD Version 1.0
#define SD_CSD_V10_GET_ERASE_BLK_EN(x)	GET_BITS_BETWEEN(46,46,x)
#define SD_CSD_V10_GET_SECTOR_SIZE(x)		GET_BITS_BETWEEN(39,45,x)
#define SD_CSD_V10_GET_WP_GRP_SIZE(x)	GET_BITS_BETWEEN(32,38,x)

#define MMC_CSD_GET_WP_GRP_ENABLE(x)		GET_BITS_BETWEEN(31,31,x)
#define MMC_CSD_GET_DEFAULT_ECC(x)		GET_BITS_BETWEEN(29,30,x)		// MMC only
#define MMC_CSD_GET_R2W_FACTOR(x)		GET_BITS_BETWEEN(26,28,x)
#define MMC_CSD_GET_WRITE_BL_LEN(x)		GET_BITS_BETWEEN(22,25,x)
#define MMC_CSD_GET_WRITE_BL_PARTIAL(x)	GET_BITS_BETWEEN(21,21,x)
#define MMC_CSD_GET_CONTENT_PROT_APP(x)	GET_BITS_BETWEEN(16,16,x)		// MMC only
#define MMC_CSD_GET_FILE_FORMAT_GRP(x)	GET_BITS_BETWEEN(15,15,x)
#define MMC_CSD_GET_COPY(x)			GET_BITS_BETWEEN(15,15,x)
#define MMC_CSD_GET_PERM_WRITE_PROTECTECT(x)	GET_BITS_BETWEEN(13,13,x)
#define MMC_CSD_GET_TMP_WRITE_PROTECT(x)	GET_BITS_BETWEEN(12,12,x)
#define MMC_CSD_GET_FILE_FORMAT(x)		GET_BITS_BETWEEN(10,11,x)
#define MMC_CSD_GET_ECC(x)			GET_BITS_BETWEEN(8,9,x)			// MMC only
#define MMC_CSD_GET_CRC(x)			GET_BITS_BETWEEN(1,7,x)

	/* Set CSD Register */
#define MMC_CSD_SET_CSD_STRUCTURE(v,x)	SET_BITS_BETWEEN(v,126,127,x)
#define MMC_CSD_SET_SPEC_VERS(v,x)		SET_BITS_BETWEEN(v,122,125,x)
#define MMC_CSD_SET_TAAC(v,x)			SET_BITS_BETWEEN(v,112,119,x)
#define MMC_CSD_SET_NSAC(v,x)			SET_BITS_BETWEEN(v,104,111,x)
#define MMC_CSD_SET_TRAN_SPEED(v,x)		SET_BITS_BETWEEN(v,103,96,x)
#define MMC_CSD_SET_CCC(v,x)			SET_BITS_BETWEEN(v,84,95,x)
#define MMC_CSD_SET_READ_BL_LEN(v,x)		SET_BITS_BETWEEN(v,80,83,x)
#define MMC_CSD_SET_READ_BL_PARTIAL(v,x)	SET_BITS_BETWEEN(v,79,79,x)
#define MMC_CSD_SET_WRITE_BLK_MISALIGN(v,x)	SET_BITS_BETWEEN(v,78,78,x)
#define MMC_CSD_SET_READ_BLK_MISALIGN(v,x)	SET_BITS_BETWEEN(v,77,77,x)
#define MMC_CSD_SET_DSR_IMP(v,x)		SET_BITS_BETWEEN(v,76,76,x)
#define MMC_CSD_SET_VDD_R_CURR_MIN(v,x)	SET_BITS_BETWEEN(v,59,61,x)
#define MMC_CSD_SET_VDD_R_CURR_MAX(v,x)	SET_BITS_BETWEEN(v,56,58,x)
#define MMC_CSD_SET_VDD_W_CURR_MIN(v,x)	SET_BITS_BETWEEN(v,53,55,x)
#define MMC_CSD_SET_VDD_W_CURR_MAX(v,x)	SET_BITS_BETWEEN(v,50,52,x)
#define MMC_CSD_SET_C_SIZE_MULT(v,x)		SET_BITS_BETWEEN(v,47,49,x)
#define MMC_CSD_SET_ERASE_GRP_SIZE(v,x)	SET_BITS_BETWEEN(v,42,46,x)
#define MMC_CSD_SET_ERASE_GRP_MULT(v,x)	SET_BITS_BETWEEN(v,37,41,x)
#define MMC_CSD_SET_WP_GRP_SIZE(v,x)		SET_BITS_BETWEEN(v,32,36,x)
#define MMC_CSD_SET_WP_GRP_ENABLE(v,x)	SET_BITS_BETWEEN(v,31,31,x)
#define MMC_CSD_SET_DEFAULT_ECC(v,x)		SET_BITS_BETWEEN(v,29,30,x)
#define MMC_CSD_SET_R2W_FACTOR(v,x)		SET_BITS_BETWEEN(v,26,28,x)
#define MMC_CSD_SET_WRITE_BL_LEN(v,x)		SET_BITS_BETWEEN(v,22,25,x)
#define MMC_CSD_SET_WRITE_BL_PARTIAL(v,x)	SET_BITS_BETWEEN(v,21,21,x)
#define MMC_CSD_SET_CONTENT_PROT_APP(v,x)	SET_BITS_BETWEEN(v,16,16,x)
#define MMC_CSD_SET_FILE_FORMAT_GRP(v,x)	SET_BITS_BETWEEN(v,15,15,x)
#define MMC_CSD_SET_COPY(v,x)			SET_BITS_BETWEEN(v,15,15,x)
#define MMC_CSD_SET_PERM_WRITE_PROTECT(v,x)	SET_BITS_BETWEEN(v,13,13,x)
#define MMC_CSD_SET_TMP_WRITE_PROTECT(v,x)	SET_BITS_BETWEEN(v,12,12,x)
#define MMC_CSD_SET_FILE_FORMAT(v,x)		SET_BITS_BETWEEN(v,10,11,x)
#define MMC_CSD_SET_ECC(v,x)			SET_BITS_BETWEEN(v,8,9,x)
#define MMC_CSD_SET_CRC(v,x)			SET_BITS_BETWEEN(v,1,7,x)


	/* Clear CSD Register */
#define MMC_CSD_CLEAR_CSD_STRUCTURE(v,x)	CLEAR_BITS_BETWEEN(v,126,127,x)
#define MMC_CSD_CLEAR_SPEC_VERS(v,x)		CLEAR_BITS_BETWEEN(v,122,125,x)
#define MMC_CSD_CLEAR_TAAC(v,x)		CLEAR_BITS_BETWEEN(v,112,119,x)
#define MMC_CSD_CLEAR_NSAC(v,x)		CLEAR_BITS_BETWEEN(v,104,111,x)
#define MMC_CSD_CLEAR_TRAN_SPEED(v,x)		CLEAR_BITS_BETWEEN(v,103,96,x)
#define MMC_CSD_CLEAR_CCC(v,x)			CLEAR_BITS_BETWEEN(v,84,95,x)
#define MMC_CSD_CLEAR_READ_BL_LEN(v,x)	CLEAR_BITS_BETWEEN(v,80,83,x)
#define MMC_CSD_CLEAR_READ_BL_PARTIAL(v,x)	CLEAR_BITS_BETWEEN(v,79,79,x)
#define MMC_CSD_CLEAR_WRITE_BLK_MISALIGN(v,x)	CLEAR_BITS_BETWEEN(v,78,78,x)
#define MMC_CSD_CLEAR_READ_BLK_MISALIGN(v,x)	CLEAR_BITS_BETWEEN(v,77,77,x)
#define MMC_CSD_CLEAR_DSR_IMP(v,x)		CLEAR_BITS_BETWEEN(v,76,76,x)
#define MMC_CSD_CLEAR_VDD_R_CURR_MIN(v,x)	CLEAR_BITS_BETWEEN(v,59,61,x)
#define MMC_CSD_CLEAR_VDD_R_CURR_MAX(v,x)	CLEAR_BITS_BETWEEN(v,56,58,x)
#define MMC_CSD_CLEAR_VDD_W_CURR_MIN(v,x)	CLEAR_BITS_BETWEEN(v,53,55,x)
#define MMC_CSD_CLEAR_VDD_W_CURR_MAX(v,x)	CLEAR_BITS_BETWEEN(v,50,52,x)
#define MMC_CSD_CLEAR_C_SIZE_MULT(v,x)	CLEAR_BITS_BETWEEN(v,47,49,x)
#define MMC_CSD_CLEAR_ERASE_GRP_SIZE(v,x)	CLEAR_BITS_BETWEEN(v,42,46,x)
#define MMC_CSD_CLEAR_ERASE_GRP_MULT(v,x)	CLEAR_BITS_BETWEEN(v,37,41,x)
#define MMC_CSD_CLEAR_WP_GRP_SIZE(v,x)	CLEAR_BITS_BETWEEN(v,32,36,x)
#define MMC_CSD_CLEAR_WP_GRP_ENABLE(v,x)	CLEAR_BITS_BETWEEN(v,31,31,x)
#define MMC_CSD_CLEAR_DEFAULT_ECC(v,x)	CLEAR_BITS_BETWEEN(v,29,30,x)
#define MMC_CSD_CLEAR_R2W_FACTOR(v,x)	CLEAR_BITS_BETWEEN(v,26,28,x)
#define MMC_CSD_CLEAR_WRITE_BL_LEN(v,x)	CLEAR_BITS_BETWEEN(v,22,25,x)
#define MMC_CSD_CLEAR_WRITE_BL_PARTIAL(v,x)	CLEAR_BITS_BETWEEN(v,21,21,x)
#define MMC_CSD_CLEAR_CONTENT_PROT_APP(v,x)	CLEAR_BITS_BETWEEN(v,16,16,x)
#define MMC_CSD_CLEAR_FILE_FORMAT_GRP(v,x)	CLEAR_BITS_BETWEEN(v,15,15,x)
#define MMC_CSD_CLEAR_COPY(v,x)		CLEAR_BITS_BETWEEN(v,15,15,x)
#define MMC_CSD_CLEAR_PERM_WRITE_PROTECT(v,x)	CLEAR_BITS_BETWEEN(v,13,13,x)
#define MMC_CSD_CLEAR_TMP_WRITE_PROTECT(v,x)	CLEAR_BITS_BETWEEN(v,12,12,x)
#define MMC_CSD_CLEAR_FILE_FORMAT(v,x)	CLEAR_BITS_BETWEEN(v,10,11,x)
#define MMC_CSD_CLEAR_ECC(v,x)			CLEAR_BITS_BETWEEN(v,8,9,x)
#define MMC_CSD_CLEAR_CRC(v,x)			CLEAR_BITS_BETWEEN(v,1,7,x)


	/* CSD Version */
#define MMC_CSD_VERSION_10			0
#define MMC_CSD_VERSION_11			1
#define MMC_CSD_VERSION_12			2

#define SD_CSD_VERSION_10			0
#define SD_CSD_VERSION_20			1

	/* CSD Speccification Version */
#define MMC_CSD_SPEC_VER_10_TO_12		0	/* system specification 1.0 - 1.2 */
#define MMC_CSD_SPEC_VER_14			1	/* system specification 1.4 */
#define MMC_CSD_SPEC_VER_20_TO_22		2	/* system specification 2.0 - 2.2 */
#define MMC_CSD_SPEC_VER_31_TO_331		3	/* system specification 3.1 */
#define MMC_CSD_SPEC_VER_40_TO_42		4	/* system specification 4.0 - 4.1 */
/*************** End of CSD Register Defines **************************/


/********************* Ext CSD Structure ****************************/
#define MMC_ECSD_S_CMD_SET(x)			(x)[504]
#define MMC_ECSD_MIN_PERF_W_8_52(x)		(x)[210]
#define MMC_ECSD_MIN_PERF_R_8_52(x)		(x)[209]
#define MMC_ECSD_MIN_PERF_W_8_26_4_52(x)	(x)[208]
#define MMC_ECSD_MIN_PERF_R_8_26_4_52(x)	(x)[207]
#define MMC_ECSD_MIN_PERF_W_4_26(x)		(x)[206]
#define MMC_ECSD_MIN_PERF_R_4_26(x)		(x)[205]
#define MMC_ECSD_PWR_CL_26_360(x)		(x)[203]
#define MMC_ECSD_PWR_CL_52_360(x)		(x)[202]
#define MMC_ECSD_PWR_CL_26_195(x)		(x)[201]
#define MMC_ECSD_PWR_CL_52_195(x)		(x)[200]
#define MMC_ECSD_CARD_TYPE(x)			(x)[196]
#define MMC_ECSD_CSD_STRUCTURE(x)		(x)[194]
#define MMC_ECSD_EXT_CSD_REV(x)		(x)[192]
#define MMC_ECSD_CMD_SET(x)			(x)[191]
#define MMC_ECSD_CMD_SET_REV(x)		(x)[189]
#define MMC_ECSD_POWER_CLASS(x)		(x)[187]
#define MMC_ECSD_HS_TIMING(x)			(x)[185]


#define EMMC_CSD_SET_CMD_SET(v,x)		SET_BITS_BETWEEN(v,191,191,x)
#define EMMC_CSD_SET_POWER_CLASS(v,x)	SET_BITS_BETWEEN(v,187,187,x)
#define EMMC_CSD_SET_HS_TIMING(x)		SET_BITS_BETWEEN(v,185,185,x)
#define EMMC_CSD_SET_BUS_WIDTH(x)		SET_BITS_BETWEEN(v,183,183,x)


	/* MMC CMD7 Argument: Switches the mode of operation of the selected card or modifies the EXT_CSD registers

	     - Table 6: EXT_CSD Access Mode
	         [Access Bits]    [Access Name]    [Operation]
	                   00      Command Set      The command set is changed according to the Cmd Set field of the argument.
	                   01      Set Bits         The bits in the pointed byte are set, according to the ¡®1¡¯ bits in the Value field.
				       10      Clear Bits       The bits in the pointed byte are cleared, according to the ¡®1¡¯ bits in the Value field.
				       11      Write Byte       The Value field is written into the pointed byte.
	 */
#define MMC_CMD6_ARG_EXTCSD_ACCESS_COMMAND_SET	0x0
#define MMC_CMD6_ARG_EXTCSD_ACCESS_SET_BITS	0x1
#define MMC_CMD6_ARG_EXTCSD_ACCESS_CLEAR_BITS	0x2
#define MMC_CMD6_ARG_EXTCSD_ACCESS_WRITE_BYTE	0x3

#define MMC_CMD6_ARG_HS_TIMING_INDEX		185  // EXT_CSD[185]; 0xB9=185
#define MMC_CMD6_ARG_SET_HS_TIMING			0x1  // A.8.2 Switching to High Speed Mode
#define MMC_CMD6_ARG_CLEAR_HS_TIMING		0x0

#define MMC_CMD6_ARG_COMMAND_SET_INDEX		191  // EXT_CSD[191]; 0xBF=191

#define MMC_CMD6_ARG_BUS_WIDTH_INDEX		183  // EXT_CSD[183]; 0xB7=183
#define MMC_CMD6_ARG_8_BIT_DATA_BUS			0x2  // 8 bit data bus
#define MMC_CMD6_ARG_4_BIT_DATA_BUS			0x1  // 4 bit data bus
#define MMC_CMD6_ARG_1_BIT_DATA_BUS			0x0  // 1 bit data bus

#define MMC_CMD6_SET_ARG(access,index,value,cmd_set)		( (((access)&0x03)<<24)|(((index)&0xFF)<<16)|(((value)&0xFF)<<8)|((cmd_set)&0x07) )
/**********************End of CSD Structure ****************************/



/* Retry counts */
#define CMD1_RETRY_COUNT		30
#define ACMD41_RETRY_COUNT		30
#define CMD2_RETRY_COUNT		30
#define CMD5_RETRY_COUNT		30

/* lock unlock structure */

#define LCK_SET_PWD			0x01
#define LCK_CLR_PWD			0x02
#define LCK_LCK				0x04
#define LCK_ERASE			0x08



/* 512 byte block for locking/unlocking of SD */
typedef struct _LOCK_STRUCT {
	u8 lock_cmd_type;
	u8 passwd_length;
	u8 passwd[510];
} Lock_Struct;

#define LCK_STRUCT_SIZE			512
#define LG2_LG_STRUCT_SIZE		10
#define LOCK_UNLOCK_CMD		CMD42




/******** CMD52 SDIO IO_RW_DIRECT arg *********************/

#define IO_RW_DATA_MSK		0x000000FF
#define IO_RW_UNUSED1_MSK		0x00000100
#define IO_RW_REG_ADD_MSK		0x03FFFE00
#define IO_RW_UNUSED2_MSK		0x04000000
#define IO_RW_RAW_FLAG_MSK		0x08000000
#define IO_RW_FUNC_NUM_MSK		0x70000000
#define IO_RW_RW_FLG_MSK		0x80000000

#define IO_RW53_BMODE_MSK		0x08000000
#define IO_RW53_OP_CODE_MSK		0x04000000
#define IO_RW53_BYTECNT_MSK		0x000001FF

/**
  */
#define CMD53_FIFO_WRITE_FLAG		0x00000001
#define SDIO_USE_ASYNC_READ		0x00000002
#define CMD53_USE_BLOCK_IO		0x00000004
#define CMD53_GET_BLKSIZ(x)		(((x)&0xFFFF0000)>>16)
#define	FUNC_0				0

#define IO_RW_REG_MAX_VAL		(IO_RW_REG_ADD_MSK >> 9)
#define SET_IO_RW_REG_ADD(x,v)		((x)|=(v<<9))



#define GET_IO_RW_DATA(x)		((x)&0x000000FF)
#define GET_IO_RW_REG_ADD(x)		(((x)&0x03FFFE00)>>9)
#define GET_IO_RW_RAW_FLAG(x)		(((x)&0x08000000)>>27)
#define GET_IO_RW_FUNC_NUM(x)		(((x)&0x70000000)>>28)
#define GET_IO_RW_RW_FLG(x)		(((x)&0x80000000)>>31)


#define SET_IO_RW_DATA(v,x)		(v|=((x)&0x000000FF))
#define SET_IO_RW_RAW_FLAG(v,x)	((v|=((x)<<27)))
#define SET_IO_RW_FUNC_NUM(v,x)	((v|=((x)<<28)))
#define SET_IO_RW_RW_FLG(v,x)		((v|=((x)<<31)))


#define IO_R4_OCR_MSK			0x00FFFFFF
#define IO_R4_MEM_PRESENT_BIT		0x08000000
#define IO_R4_NUM_FUNCS_MSK		0x70000000
#define IO_R4_READY_BIT			0x80000000

#define GET_IO_R4_NUM_FUNCS(x)	(((x)&IO_R4_NUM_FUNCS_MSK)>>28)
#define SET_FUNC_NUM(x,v)		SET_BITS(x,(v<<28))

#define CCCR_START			0x00
#define CCCR_ENABLE			0x02
#define CCCR_READY			0x03
#define CCCR_BUS_INT_CTRL		0x07
#define CCCR_BUS_SUSPEND		0x0C
#define CCCR_FUNC_SELECT		0x0D
#define CCCR_LENGTH			0x14
#define CCCR_SUSPEND_SUPPORTED	0x08
#define CCCR_BUS_IN_USE		0x01
#define CCCR_EXEC_FLAGS		0x0E
#define CCCR_SUSPEND_BIT		0x02


#define R5_IO_ERR_BITS			0x0000CD00
#define R5_IO_CRC_ERR			0x00008000
#define R5_IO_BAD_CMD			0x00004000
#define R5_IO_GEN_ERR			0x00000800
#define R5_IO_FUNC_ERR			0x00000200
#define R5_IO_OUT_RANGE		0x00000100

#define R4_READ_CONTENTS(x)		((x)&0xFF)

struct _SYNOP_SPEED_STATS {
	struct {
		u32 data;
		u32 time;
	} the_read_stats[4], the_write_stats[4];
};

typedef struct _CARD_INFO {
	Card_type card_type;
	Card_state card_state;
	union {
		u32 csd_dwords[4];
		u8 csd_bytes[16];
	} csd_union;

	union {
		u32 cid_dwords[4];
		u8 cid_bytes[16];
	} cid_union;

	union {
		u32 extcsd_dwords[128];
		u8 extcsd_bytes[512];
	} extcsd_union;

	union {
		u32 scr_dwords[2];
		u8 scr_bytes[8];
	} scr_union;

	u8 the_cccr_bytes[CCCR_LENGTH];

	u32 the_rca;
	u32 card_write_blksize;
	u32 card_read_blksize;
	u32 orig_card_write_blksize;
	u32 orig_card_read_blksize;
	u32 card_size;
	u32 divider_val;
	u32 enum_status;
	u32 nien;
} Card_info;


	/* External variable declarations */
//extern IP_status_info  the_ip_status;
extern Card_info *  the_card_info;


#ifdef __cplusplus
}
#endif

#endif  // _SYNOP_BUS_H
/* End of file */
