// dwcmob_host_regs.h
//

#ifndef _DWCMOB_HOST_REGS_H
#define _DWCMOB_HOST_REGS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "synopmobstor/synopmob_plat_defs.h"


/* Register Access Flags */
#define ACCESS_READ					(0x00000001)
#define ACCESS_WRITE				(0x00000002)
#define ACCESS_READ_WRITE			(ACCESS_READ | ACCESS_WRITE | 0x00000004)
#define ACCESS_WRITE_READ			(ACCESS_WRITE | ACCESS_READ | 0x00000008)
#define ACCESS_READ_ONLY			(ACCESS_READ | 0x00000010)
#define ACCESS_PARTLY				(0x00001000)

/*
 * Controller Register definitions
 */
typedef struct _DWCMOB_HOST_REGS {
	volatile unsigned int  ctrl;
	#define O_CTRL				0x00       /* [read/write]                              Control: 000000xx xxxxxxxx 0000xxxx xxxxxxxx */

	volatile unsigned int  pwren;
	#define O_PWREN				0x04       /* [write/read]                              Power-enable */

	volatile unsigned int  clkdiv;
	#define O_CLKDIV			0x08       /* [read/write]                              Clock divider */

	volatile unsigned int  clksrc;
	#define O_CLKSRC			0x0C       /* [write/read]                              Clock source */

	volatile unsigned int  clkena;
	#define O_CLKENA			0x10       /* [write/read]                              Clock enable */

	volatile unsigned int  tmout;
	#define O_TMOUT				0x14       /* [write/read]                              Timeout */

	volatile unsigned int  ctype;
	#define O_CTYPE				0x18       /* [read/write]                              Card type */

	volatile unsigned int  blksiz;
	#define O_BLKSIZ			0x1C       /* [write/read]                              Block Size */

	volatile unsigned int  bytcnt;
	#define O_BYTCNT			0x20       /* [write/read]                              Byte count */

	volatile unsigned int  intmask;
	#define O_INTMASK			0x24       /* [write/read]                              Interrupt Mask */

	volatile unsigned int  cmdarg;
	#define O_CMDARG			0x28       /* [write/read]                              Command Argument */

	volatile unsigned int  cmd;
	#define O_CMD				0x2C       /* [write/read]                              Command */

	volatile unsigned int  resp0;
	#define O_RESP0				0x30       /* [read-only]                               Response 0 */

	volatile unsigned int  resp1;
	#define O_RESP1				0x34       /* [read-only]                               Response 1 */

	volatile unsigned int  resp2;
	#define O_RESP2				0x38       /* [read-only]                               Response 2 */

	volatile unsigned int  resp3;
	#define O_RESP3				0x3C       /* [read-only]                               Response 3 */

	volatile unsigned int  mintsts;
	#define O_MINTSTS			0x40       /* [read]                                    Masked interrupt status */

	volatile unsigned int  rintsts;
	#define O_RINTSTS			0x44       /* [write/read]                              Raw interrupt status */

	volatile unsigned int  status;
	#define O_STATUS			0x48       /* [read]                                    Status */

	volatile unsigned int  fifoth;
	#define O_FIFOTH			0x4C       /* [write/read]                              FIFO threshold */

	volatile unsigned int  cdetect;
	#define O_CDETECT			0x50       /* [write/read and read-only]                Card detect */

	volatile unsigned int  wrtprt;
	#define O_WRTPRT			0x54       /* [read-only]                               Write protect */

	volatile unsigned int  gpio;
	#define O_GPIO				0x58       /* [Partly write/read and partly read-only]  General Purpose IO */

	volatile unsigned int  tcbcnt;
	#define O_TCBCNT			0x5C       /* [read]                                    Transferred CIU byte count */

	volatile unsigned int  tbbcnt;
	#define O_TBBCNT			0x60       /* [read]                                    Transferred host/DMA to/from byte count */

	volatile unsigned int  debnce;
	#define O_DEBNCE			0x64       /* [write/read]                              Card detect debounce */

	volatile unsigned int  usrid;
	#define O_USRID				0x68       /* [write/read]                              User ID */

	volatile unsigned int  verid;
	#define O_VERID				0x6C       /* [read]                                    Version ID */

	volatile unsigned int  hcon;
	#define O_HCON				0x70       /* [read]                                    Hardware Configuration */

	volatile unsigned int  uhs_reg;
	#define O_UHS_REG			0x74

	volatile unsigned int  rstn_reg;
	#define O_RSTN_REG			0x78

	//Reserved_0				0x7C  /* []                                        Reserved */
	unsigned int  _reserved_0[(0x80-0x78)/sizeof(unsigned int)-1];

	volatile unsigned int  bmod;
	#define O_BMOD				0x80       /* [read/write]                              Bus Mode Register; controls the Host Interface Mode. */

	volatile unsigned int  pldmnd;
	#define O_PLDMND			0x84       /* [write]                                   Poll Demand Register */

	volatile unsigned int  dbaddr;
	#define O_DBADDR			0x88       /* [read/write]                              Descriptor List Base Address Register */

	volatile unsigned int  idsts;
	#define O_IDSTS				0x8C       /* [read/write]                              Internal DMAC Status Register */

	volatile unsigned int  idinten;
	#define O_IDINTEN			0x90       /* [read/write]                              Internal DMAC Interrupt Enable Register */

	volatile unsigned int  dscaddr;
	#define O_DSCADDR			0x94       /* [read-only]                               Current Host Descriptor Address Register */

	volatile unsigned int  bufaddr;
	#define O_BUFADDR			0x98       /* [read-only]                               Current Host Buffer Address Register */

	//Reserved_1				0x9C~0xFF  /* []                                        Reserved */
	unsigned int  _reserved_1[(0x100-0x98)/sizeof(unsigned int)-1];

	volatile unsigned int cardthrctl;
	#define O_CARDTHRCTL			0x100

	unsigned int  _reserved_2[(0x200-0x100)/sizeof(unsigned int)-1];

	volatile unsigned int  data;
	#define O_DATA				0x200      /* []                                        FIFO data read/write */
} dwcmob_host_regs_t;


/* O_CTRL; Control register */
#define CTRL_FLD_USE_INTERNAL_DMAC					0x02000000  // CTRL[25]   ; 1 - Internal DMAC used for data transfer
#define CTRL_FLD_ENABLE_OD_PULLUP					0x01000000  // CTRL[24]   ; External open-drain pullup.
#define CTRL_FLD_CARD_VOLTAGE_B						0x00F00000  // CTRL[23:20]; Card regulator-B voltage setting; output to card_volt_b port.
#define CTRL_FLD_CARD_VOLTAGE_A						0x000F0000  // CTRL[19:16]; Card regulator-A voltage setting; output to card_volt_a port.
#define CTRL_FLD_CEATA_DEVICE_INTERRUPT_STATUS		0x00000800  // CTRL[11]   ; 1 - Interrupts are enabled in CE-ATA device (nIEN = 0 in ATA control register)
#define CTRL_FLD_SEND_AUTO_STOP_CCSD				0x00000400  // CTRL[10]   ; 1 - Send internally generated STOP after sending CCSD to CEATA device.
#define CTRL_FLD_SEND_CCSD							0x00000200  // CTRL[9]    ; 1 - Send Command Completion Signal Disable (CCSD) to CE-ATA device
#define CTRL_FLD_ABORT_READ_DATA					0x00000100  // CTRL[8]    ; Used in SDIO card suspend sequence.
#define CTRL_FLD_SEND_IRQ_RESPONSE					0x00000080  // CTRL[7]    ; 1 - Send auto IRQ response
#define CTRL_FLD_READ_WAIT							0x00000040  // CTRL[6]    ; For sending read-wait to SDIO cards.
#define CTRL_FLD_DMA_ENABLE							0x00000020  // CTRL[5]    ; Valid only if DWC_mobile_storage configured for External DMA interface.
#define CTRL_FLD_INT_ENABLE							0x00000010  // CTRL[4]    ; Global interrupt enable/disable bit
#define CTRL_FLD_DMA_RESET							0x00000004  // CTRL[2]    ; 1 - Reset internal DMA interface control logic
#define CTRL_FLD_FIFO_RESET							0x00000002  // CTRL[1]    ; 1 - Reset to data FIFO To reset FIFO pointers
#define CTRL_FLD_CONTROLLER_RESET					0x00000001  // CTRL[0]    ; 1 - Reset DWC_mobile_storage controller

#define CTRL_SET_CARD_VOLTAGE_B(x)					(((x)&0x0F)<<20)  // CTRL[23:20]; Card regulator-B voltage setting; output to card_volt_b port.
#define CTRL_SET_CARD_VOLTAGE_A(x)					(((x)&0x0F)<<16)  // CTRL[19:16]; Card regulator-A voltage setting; output to card_volt_a port.

#define IDMAC_ENABLED()								dwcmob_reg32_bit_is_set(O_CTRL,CTRL_FLD_USE_INTERNAL_DMAC)


/* O_PWREN; Power-enable register */
#define PWREN_FLD_POWER_ENABLE_ALL					0x3FFFFFFF
#define PWREN_FLD_POWER_DISABLE_ALL					0x00000000

#define PWREN_SET_POWER_ENABLE(card_no,on_off)		((on_off)<<((card_no)&0x0F))
#define PWREN_POWER_OFF								0x0
#define PWREN_POWER_ON								0x1


/* O_CLKDIV; Clock-divider register */
#define CLKDIV_FLD_CLK_DIVIDER_3					0xFF000000
#define CLKDIV_FLD_CLK_DIVIDER_2					0x00FF0000
#define CLKDIV_FLD_CLK_DIVIDER_1					0x0000FF00
#define CLKDIV_FLD_CLK_DIVIDER_0					0x000000FF

#define CLKDIV_SET_CLK_DIVIDER(div_no,clk_div)		(((clk_div)&0xFF)<<(((div_no)&0x3)*8))


/* O_CLKSRC; Clock-source register */
#define CLKSRC_CLOCK_DIVIDER_0						0x0
#define CLKSRC_CLOCK_DIVIDER_1						0x1
#define CLKSRC_CLOCK_DIVIDER_2						0x2
#define CLKSRC_CLOCK_DIVIDER_3						0x3

#define CLKSRC_SET_CLK_SOURCE(card_no,divider_no)	((divider_no)&0x3)<<(((card_no)&0x0F)*2)


/* O_CLKENA; Clock-enable register */
#define CLKENA_FLD_CCLK_LOW_POWER_ALL				0xFFFF0000                         // CLKENA[31:16]; Low-power control for up to 16 SD card clocks and one MMC card clock supported.
#define CLKENA_FLD_CCLK_ENABLE_ALL					0x0000FFFF                         // CLKENA[15:0] ; Clock-enable control for up to 16 SD card clocks and one MMC card clock supported.

#define CLKENA_SET_CCLK_LOW_POWER(card_no)			(0x10000<<((card_no)&0x0F))  // CLKENA[31:16]; In MMC-Ver3.3-only mode, since there is only one cclk_out, only cclk_low_power[0] is used.
#define CLKENA_SET_CCLK_ENABLE(card_no)				(1u<<((card_no)&0x0F))       // CLKENA[15:0] ; In MMC-Ver3.3only mode, since there is only one cclk_out, only cclk_enable[0] is used.


/* O_TMOUT; Time-out register (number of card clock output clocks - cclk_out) */
#define TMOUT_FLD_DATA_TIMEOUT						0xFFFFFF00
#define TMOUT_FLD_RESPONSE_TIMEOUT					0x000000FF

#define TMOUT_SET_DATA_TIMOUT(x)					((((unsigned int)(x))<<8)&0xFFFFFF00)
#define TMOUT_SET_RESPONSE_TIMEOUT(x)				((x)&0x0FF)


/* O_CTYPE; Card-type register */
#define CTYPE_8_BIT_MODE							0x00010000  // [31:16]; card[15:0] 8-bit mode
#define CTYPE_4_BIT_MODE							0x00000001  // [15:0] ; card[15:0] 4-bit mode
#define CTYPE_1_BIT_MODE							0x00000000  // [15:0] ; card[15:0] 1-bit mode

#define SET_CARD_WIDTH(card_no,bit_mode)			((bit_mode)<<(card_no))


/* O_BLKSIZ; Block-size register */
#define BLKSIZ_DEFAULT_BLOCK_SIZE					512u  // =0x200, in bytes


/* O_BYTCNT; Byte-count register */
#define BYTCNT_DEFAULT_BYTE_COUNT					512u  // 0x200


/* O_INTMASK; Interrupt-mask register
 *   - A 0 masks an interrupt, and 1 enables an interrupt.
 */
#define INTMASK_FLD_INT_ENABLE_ALL					0xFFFFFFFF  // INTMASK[31:0]
#define INTMASK_FLD_SDIO_CARD(i)					(1u<<(16+(i))) //
#define INTMASK_FLD_SDIO_INT_MASK					0xFFFF0000  // INTMASK[31:16]; Mask SDIO interrupts.
#define INTMASK_FLD_INT_MASK						0x0000FFFF  // INTMASK[[15:0]; Bits used to mask unwanted interupts. Value of 0 masks interrupt; value of 1 enables interrupt.
#define INTMASK_FLD_EBE								0x00008000  // INTMASK[15]   ; bit 15 - End-bit error (read)/Write no CRC (EBE)
#define INTMASK_FLD_ACD								0x00004000  // INTMASK[14]   ; bit 14 - Auto command done (ACD)
#define INTMASK_FLD_SBE								0x00002000  // INTMASK[13]   ; bit 13 - Start-bit error (SBE)
#define INTMASK_FLD_HLE								0x00001000  // INTMASK[12]   ; bit 12 - Hardware locked write error (HLE)
#define INTMASK_FLD_FRUN							0x00000800  // INTMASK[11]   ; bit 11 - FIFO underrun/overrun error (FRUN)
#define INTMASK_FLD_HTO								0x00000400  // INTMASK[10]   ; bit 10 - Data starvation-by-host timeout (HTO)
#define INTMASK_FLD_DRTO							0x00000200  // INTMASK[9]    ; bit 9  - Data read timeout (DRTO)
#define INTMASK_FLD_RTO								0x00000100  // INTMASK[8]    ; bit 8  - Response timeout (RTO)
#define INTMASK_FLD_DCRC							0x00000080  // INTMASK[7]    ; bit 7  - Data CRC error (DCRC)
#define INTMASK_FLD_RCRC							0x00000040  // INTMASK[6]    ; bit 6  - Response CRC error (RCRC)
#define INTMASK_FLD_RXDR							0x00000020  // INTMASK[5]    ; bit 5  - Receive FIFO data request (RXDR)
#define INTMASK_FLD_TXDR							0x00000010  // INTMASK[4]    ; bit 4  - Transmit FIFO data request (TXDR)
#define INTMASK_FLD_DTO								0x00000008  // INTMASK[3]    ; bit 3  - Data transfer over (DTO)
#define INTMASK_FLD_CMD_DONE						0x00000004  // INTMASK[2]    ; bit 2  - Command done (CD)
#define INTMASK_FLD_RE								0x00000002  // INTMASK[1]    ; bit 1  - Response error (RE)
#define INTMASK_FLD_CARD_DETECT						0x00000001  // INTMASK[0]    ; bit 0  - Card detect (CD)


/* O_CMDARG; Command-argument register */
#define CMDARG_NONE									0x00000000


/* O_CMD; Command register */
#define CMD_FLD_START_CMD							0x80000000     // CMD[31]   ; Start command.
#define CMD_FLD_CCS_EXPECTED						0x00800000     // CMD[23]   ;
#define CMD_FLD_READ_CEATA_DEVICE					0x00400000     // CMD[22]   ;
#define CMD_FLD_UPDATE_CLOCK_REGISTERS_ONLY			0x00200000     // CMD[21]   ; Following register values are transferred into card clock domain: CLKDIV, CLKSRC, CLKENA.
                                                                   //             Changes card clocks (change frequency, truncate off or on, and set low-frequency mode).
#define CMD_FLD_CARD_NUMBER(x)						(((x)&01F)<<16)  // CMD[20:16];
#define CMD_FLD_SEND_INITIALIZATION					0x00008000     // CMD[15]   ;
#define CMD_FLD_STOP_ABORT_CMD						0x00004000     // CMD[14]   ;
#define CMD_FLD_WAIT_PRVDATA_COMPLETE				0x00002000     // CMD[13]   ;
#define CMD_FLD_SEND_AUTO_STOP						0x00001000     // CMD[12]   ;
#define	CMD_FLD_TRANSFER_MODE						0x00000800     // CMD[11]   ; Don't care if no data expected.
#define CMD_FLD_READWRITE							0x00000400     // CMD[10]   ; Don't care if no data expected from card.
#define CMD_FLD_DATA_EXPECTED						0x00000200     // CMD[9]    ;
#define CMD_FLD_CHECK_RESPONSE_CRC					0x00000100     // CMD[8]    ; Some of command responses do not return valid CRC bits.
                                                                   //             Software should disable CRC checks for those commands in
                                                                   //             order to disable CRC checking by controller.
#define CMD_FLD_RESPONSE_LENGTH						0x00000080     // CMD[7]    ;
#define CMD_FLD_RESPONSE_EXPECT						0x00000040     // CMD[6]    ;
#define CMD_FLD_CMD_INDEX							0x0000003F     // CMD[5:0]  ; Command index

	/* CMD Options; Command register bit-fields */
#define CMD_COMMAND_DOES_NOT_EXPECT_CCS				0x00000000  // CMD[23]; 0 - Interrupts are not enabled in CE-ATA device (nIEN = 1 in ATA control register), or command does not expect CCS from device
#define CMD_COMMAND_EXPECTS_CCS						0x00800000  // CMD[23]; 1 - Interrupts are enabled in CE-ATA device (nIEN = 0), and RW_BLK command expects command completion signal from CE-ATA device
#define CMD_HOST_IS_NOT_PERFORMING_READ_ACCESS		0x00000000  // CMD[22]; 0 - Host is not performing read access (RW_REG or RW_BLK) towards CE-ATA device
#define CMD_HOST_IS_PERFORMING_READ_ACCESS			0x00400000  // CMD[22]; 1 - Host is performing read access (RW_REG or RW_BLK) towards CE-ATA device
#define CMD_NORMAL_COMMAND_SEQUENCE					0x00000000  // CMD[21]; 0 - Normal command sequence
#define CMD_DO_NOT_SEND_COMMANDS					0x00200000  // CMD[21]; 1 - Do not send commands just update clock register value into card clock domain
#define CMD_DO_NOT_SEND_INIT_SEQUENCE				0x00000000  // CMD[15]; 0 - Do not send initialization sequence (80 clocks of 1) before sending this command
#define CMD_SEND_INIT_SEQUENCE						0x00008000  // CMD[15]; 1 - Send initialization sequence before sending this command
#define CMD_NEITHER_STOP_NOR_ABORT_COMMAND			0x00000000  // CMD[14]; 0 - Neither stop nor abort command to stop current data transfer in progress.
#define CMD_STOP_OR_ABORT_COMMAND					0x00004000  // CMD[14]; 1 - Stop or abort command intended to stop current data transfer in progress.
#define CMD_SEND_COMMAND_AT_ONCE					0x00000000  // CMD[13]; 0 - Send command at once, even if previous data transfer has not completed.
#define CMD_WAIT_FOR_PRV_DATA_XFER_COMPLETION		0x00002000  // CMD[13]; 1 - Wait for previous data transfer completion before sending command
#define CMD_SEND_NO_STOP_COMMAND					0x00000000  // CMD[12]; 0 - No stop command sent at the end of data transfer
#define CMD_SEND_STOP_COMMAND						0x00001000  // CMD[12]; 1 - Send stop command at the end of data transfer
#define CMD_BLOCK_DATA_TRANSFER_COMMAND				0x00000000  // CMD[11]; 0 - Block data transfer command
#define CMD_STREAM_DATA_TRANSFER_COMMAND			0x00000800  // CMD[11]; 1 - Stream data transfer command
#define CMD_READ_FROM_CARD							0x00000000  // CMD[10]; 0 - Read from card
#define CMD_WRITE_TO_CARD							0x00000400  // CMD[10]; 1 - Write to card
#define CMD_NO_DATA_TRANSFER_EXPECTED				0x00000000  // CMD[9]; 0 - No data transfer expected (read/write)
#define CMD_DATA_TRANSFER_EXPECTED					0x00000200  // CMD[9]; 1 - Data transfer expected (read/write)
#define CMD_DO_NOT_CHECK_RESP_CRC					0x00000000  // CMD[8]; 0 - Do not check response CRC
#define CMD_CHECK_RESP_CRC							0x00000100  // CMD[8]; 1 - Check response CRC
#define CMD_SHORT_RESP_EXPECTED						0x00000000  // CMD[7]; 0 - Short response expected from card
#define CMD_LONG_RESP_EXPECTED						0x00000080  // CMD[7]; 1 - Long response expected from card
#define CMD_NO_RESP_EXPECTED						0x00000000  // CMD[6]; 0 - No response expected from card
#define CMD_RESP_EXPECTED							0x00000040  // CMD[6]; 1 - Response expected from card


/* RESP0; Response-0 register */
/* RESP1; Response-1 register */
/* RESP2; Response-2 register */
/* RESP3; Response-3 register */


/* O_MINTSTS; Masked interrupt-status register */
/* O_RINTSTS; Raw interrupt-status register */
#define INTSTS_FLD_ALL								0xFFFFFFFF  // RINTSTS[31:0] ;
#define INTSTS_FLD_SDIO_INTERRUPT					0xFFFF0000  // RINTSTS[31:16]; Interrupt from SDIO card.
#define INTSTS_FLD_INT_STATUS						0x0000FFFF  // RINTSTS[15:0] ; Writes to bits clear status bit.
#define INTSTS_FLD_EBE								0x00008000  // RINTSTS[15]   ; bit 15 - End-bit error (read)/Write no CRC (EBE)
#define INTSTS_FLD_ACD								0x00004000  // RINTSTS[14]   ; bit 14 - Auto command done (ACD)
#define INTSTS_FLD_SBE								0x00002000  // RINTSTS[13]   ; bit 13 - Start-bit error (SBE)
#define INTSTS_FLD_HLE								0x00001000  // RINTSTS[12]   ; bit 12 - Hardware locked write error (HLE)
#define INTSTS_FLD_FRUN								0x00000800  // RINTSTS[11]   ; bit 11 - FIFO underrun/overrun error (FRUN)
#define INTSTS_FLD_HTO								0x00000400  // RINTSTS[10]   ; bit 10 - Data starvation-by-host timeout (HTO)
#define INTSTS_FLD_DRTO								0x00000200  // RINTSTS[9]    ; bit 9  - Data read timeout (DRTO)
#define INTSTS_FLD_RTO								0x00000100  // RINTSTS[8]    ; bit 8  - Response timeout (RTO)
#define INTSTS_FLD_DCRC								0x00000080  // RINTSTS[7]    ; bit 7  - Data CRC error (DCRC)
#define INTSTS_FLD_RCRC								0x00000040  // RINTSTS[6]    ; bit 6  - Response CRC error (RCRC)
#define INTSTS_FLD_RXDR								0x00000020  // RINTSTS[5]    ; bit 5  - Receive FIFO data request (RXDR)
#define INTSTS_FLD_TXDR								0x00000010  // RINTSTS[4]    ; bit 4  - Transmit FIFO data request (TXDR)
#define INTSTS_FLD_DTO								0x00000008  // RINTSTS[3]    ; bit 3  - Data transfer over (DTO)
#define INTSTS_FLD_CMD_DONE							0x00000004  // RINTSTS[2]    ; bit 2  - Command done (CD)
#define INTSTS_FLD_RE								0x00000002  // RINTSTS[1]    ; bit 1  - Response error (RE)
#define INTSTS_FLD_CARD_DETECT						0x00000001  // RINTSTS[0]    ; bit 0  - Card detect (CD)
/* INTSTS(MINTSTS/RINTSTS); Error no */
enum _enum_INTSTS_NO {
	INTSTS_NO_EBE         = 15,  // End-bit error (read)/write no CRC (EBE)
	INTSTS_NO_ACD         = 14,  // Auto command done (ACD)
	INTSTS_NO_SBE         = 13,  // Start-bit error (SBE)
	INTSTS_NO_HLE         = 12,  // Hardware locked write error (HLE)
	INTSTS_NO_FRUN        = 11,  // FIFO underrun/overrun error (FRUN)
	INTSTS_NO_HTO         = 10,  // Data starvation-by-host timeout (HTO)
	INTSTS_NO_DRTO        = 9,   // Data read timeout (DRTO)
	INTSTS_NO_RTO         = 8,   // Response timeout (RTO)
	INTSTS_NO_DCRC        = 7,   // Data CRC error (DCRC)
	INTSTS_NO_RCRC        = 6,   // Response CRC error (RCRC)
	INTSTS_NO_RXDR        = 5,   // Receive FIFO data request (RXDR)
	INTSTS_NO_TXDR        = 4,   // Transmit FIFO data request (TXDR)
	INTSTS_NO_DTO         = 3,   // Data transfer over (DTO)
	INTSTS_NO_CMD_DONE    = 2,   // Command done (CD)
	INTSTS_NO_RE          = 1,   // Response error (RE)
	INTSTS_NO_CARD_DETECT = 0   // Card detect (CD)
};


/* O_STATUS; Status register; mainly  for debug purpose */
#define STATUS_FLD_DMA_REQ							0x80000000  // DMA request signal state
#define STATUS_FLD_DMA_ACK							0x40000000	// DMA acknowledge signal state
#define STATUS_FLD_FIFO_COUNT						0x3FFE0000	// FIFO count - Number of filled locations in FIFO
#define STATUS_FLD_RESPONSE_INDEX					0x0001F800	// Index of previous response, including any auto-stop sent by core
#define STATUS_FLD_DATA_STATE_MC_BUSY				0x00000400	// Data transmit or receive state-machine is busy
#define STATUS_FLD_DATA_BUSY						0x00000200  // Inverted version of raw selected card_data[0]
#define STATUS_FLD_DATA_3_STATUS					0x00000100	// Raw selected card_data[3]; checks whether card is present
#define STATUS_FLD_COMMAND_FSM_STATES				0x000000F0	// Command FSM states
#define STATUS_FLD_FIFO_FULL						0x00000008	// FIFO is full status
#define STATUS_FLD_FIFO_EMPTY						0x00000004	// FIFO is empty status
#define STATUS_FLD_FIFO_TX_WATERMARK				0x00000002	// FIFO reached Transmit watermark level
#define STATUS_FLD_FIFO_RX_WATERMARK				0x00000001	// FIFO reached Receive watermark level

/* STATUS; Field Offset */
enum _STATUS_OFFSET {
	STATUS_OFFSET_FIFO_COUNT			= 17,
	STATUS_OFFSET_RESPONSE_INDEX		= 11,
	STATUS_OFFSET_COMMAND_FSM_STATES	= 4
};
/* STATUS; Command FSM states */
typedef enum _COMMAND_FSM_STATES {
	COMMAND_FSM_IDLE                  = 0,
	COMMAND_FSM_SEND_INIT_SEQUENCE    = 1,
	COMMAND_FSM_TX_CMD_START_BIT      = 2,
	COMMAND_FSM_TX_CMD_TX_BIT         = 3,
	COMMAND_FSM_TX_CMD_INDEX_PLUS_ARG = 4,
	COMMAND_FSM_TX_CMD_CRC7           = 5,
	COMMAND_FSM_TX_CMD_END_BIT        = 6,
	COMMAND_FSM_RX_RESP_START_BIT     = 7,
	COMMAND_FSM_RX_RESP_IRQ_RESPONSE  = 8,
	COMMAND_FSM_RX_RESP_TX_BIT        = 9,
	COMMAND_FSM_RX_RESP_CMD_IDX       = 10,
	COMMAND_FSM_RX_RESP_DATA          = 11,
	COMMAND_FSM_RX_RESP_CRC7          = 12,
	COMMAND_FSM_RX_RESP_END_BIT       = 13,
	COMMAND_FSM_CMD_PATH_WAIT_NCC     = 14,
	COMMAND_FSM_WAIT                  = 15
} Command_FSM_State;

#define STATUS_GET_DMA_REQ()						(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_DMA_REQ)>>31)
#define STATUS_GET_DMA_ACQ()						(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_DMA_ACK)>>30)
#define STATUS_GET_FIFO_COUNT()						(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_FIFO_COUNT)>>17)
#define STATUS_GET_RESPONSE_INDEX()					(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_RESPONSE_INDEX)>>11)
#define STATUS_GET_DATA_STATE_MC_BUSY()				(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_DATA_STATE_MC_BUSY)>>10)
#define STATUS_GET_DATA_BUSY()						(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_DATA_BUSY)>>9)
#define STATUS_GET_DATA_3_STATUS()					(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_DATA_3_STATUS)>>8)
#define STATUS_GET_COMMAND_FSM_STATES()				(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_COMMAND_FSM_STATES)>>4)
#define STATUS_GET_FIFO_FUL()						(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_FIFO_FULL)>>3)
#define STATUS_GET_FIFO_EMPTY()						(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_FIFO_EMPTY)>>2)
#define STATUS_GET_FIFO_TX_WATERMARK()				(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_FIFO_TX_WATERMARK)>>1)
#define STATUS_GET_FIFO_RX_WATERMARK()				(((dwcmob_read_reg32(O_STATUS))&STATUS_FLD_FIFO_RX_WATERMARK)>>0)


/* O_FIFOTH; FIFO threshold register - jihun.kwak */
#define FIFOTH_FLD_DW_DMA_MTS						0x70000000  // FIFOTH[30:28] - DW_DMA_Multiple_Transaction_Size
#define FIFOTH_FLD_RX_WM							0x0FFF0000  // FIFOTH[27:16] - RX_WMark
#define FIFOTH_FLD_TX_WM							0x00000FFF  // FIFOTH[11:0]  - TX_WMark

	/* DW_DMA_Multiple_Transaction_Size */
//#define FIFOTH_DW_DMA_MTS							FIFOTH_CALC_DW_DMA_MTS_INLINE(FIFO_DEPTH/2)
#define FIFOTH_DW_DMA_MTS							3
#define FIFOTH_SET_DW_DMA_MTS(x)					(((x)&0x07)<<28)
/* jihun.kwak: Calculate DW_DMA_Multiple_Transaction_Size */
static inline unsigned int FIFOTH_CALC_DW_DMA_MTS_INLINE(unsigned int dma_msize) {  /* dma_msize: 1, 4, 8, 16, 32, 64, 128, 256 */
	unsigned int  i = 0;
	while ( dma_msize / 2 ) {
		dma_msize /= 2;
		i++;
	}
	if ( i > 0 )
		i--;
	return i;
}

#define FIFOTH_SET_RX_WM(x)							(((x)&0x0FFF)<<16)
#define FIFOTH_SET_TX_WM(x)							((x)&0x0FFF)


/* O_CDETECT; Card-detect register */
#define CDETECT_FLD_CARD_DETECT						0x3FFFFFFF  // CDETECT[29:0]; 0 represents presence of card.

#define CDETECT_DETECT_MASK							0x00000001  // Only one card can be used in DRIMe-III project. (SD: 2.00, SDIO:2.00, MMC: 4.2)
#define CARD_DETECTED()								((~dwcmob_read_reg32(O_CDETECT))&CDETECT_DETECT_MASK)
#define CARD_PRESENT(n)								((~dwcmob_read_reg32(O_CDETECT))&((1u<<(n))&CDETECT_FLD_CARD_DETECT))


/* O_WRTPRT; Write-protect register */
#define WRTPRT_FLD_WRITE_PROTECT					0x3FFFFFFF  // CDETECT[29:0]; 0 represents presence of card.

#define WRTPRT_PROTECT_MASK							0x00000001  // Only one card can be used in DRIMe-III project. (SD: 2.00, SDIO:2.00, MMC: 4.2)
#define CARD_WRITE_PROTECTED()						(dwcmob_read_reg32(O_WRTPRT)&WRTPRT_PROTECT_MASK)


/* O_GPIO; GPIO register */
/* O_TCBCNT; Transferred CIU card byte count */
/* O_TBBCNT; Transferred host/DMA to/from BIU-FIFO byte count */
/* O_DEBNCE; Card detect debounce register (number of host clocks - clk) */
/* O_USRID; User ID register */
/* O_VERID; Synopsys version ID register */


/* O_HCON; Hardware configuration register */
#define HCON_NUM_CARDS(x)							((((x)&0x3E)>>1)+1)


/* O_BMOD; Bus Mode Register; controls the Host Interface Mode */
#define BMOD_GET_PBL(x)								(((x)&0x07)<<8)  // BMOD[10:8]; Programmable Burst Length.
#define BMOD_FLD_DE									0x00000080     // BMOD[7]   ; IDMAC Enable.
#define BMOD_FLD_DSL(x)								(((x)&0x1F)<<2)  // BMOD[6:2] ; Descriptor Skip Length.
#define BMOD_FLD_FB									0x00000002     // BMOD[1]   ; Fixed Burst.
#define BMOD_FLD_SWR								0x00000001     // BMOD[0]   ; Software Reset.


/* O_PLDMND; Poll Demand Register. Used by the host to instruct the IDMAC to poll the Descriptor List while in suspend. */
/* O_DBADDR; Descriptor List Base Address Register. Points the IDMAC to the start of the Descriptor list */


/* O_IDSTS; Internal DMAC Status Register. Software driver application reads this register
            during interrupt service routine or polling to determine the status of the IDMAC
 */
#define IDSTS_CLEAR_ALL								0xFFFFFFFF
#define IDSTS_FLD_FSM								0x0001E000  // DMAC FSM present state.
#define IDSTS_FLD_EB								0x00001C00  // Error Bits
#define IDSTS_FLD_AIS								0x00000200  // Abnormal Interrupt Summary
#define IDSTS_FLD_NIS								0x00000100  // Normal Interrupt Summary
#define IDSTS_FLD_CES								0x00000020  // Card Error Summary
#define IDSTS_FLD_DU								0x00000010  // Descriptor Unavailable Interrupt
#define IDSTS_FLD_FBE								0x00000004  // Fatal Bus Error Interrupt
#define IDSTS_FLD_RI								0x00000002  // Receive Interrupt
#define IDSTS_FLD_TI								0x00000001  // Transmit Interrupt

enum _DMAC_STATE {
	DMA_IDLE			= 0,
	DMA_SUSPEND			= 1,
	DESC_RD				= 2,
	DESC_CHK			= 3,
	DMA_RD_REQ_WAIT		= 4,
	DMA_WR_REQ_WAIT		= 5,
	DMA_RD				= 6,
	DMA_WR				= 7,
	DESC_CLOSE			= 8
};
#define EB_HOST_ABORT_DURING_TRANSMISSION			0x1  // Error Bits; 3'b001 - Host Abort received during transmission
#define EB_HOST_ABORT_DURING_RECEPTION				0x2  // Error Bits; 3'b010 - Host Abort received during reception

#define IDSTS_GET_FSM()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_FSM)>>13)
#define IDSTS_GET_EB()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_EB)>>10)
#define IDSTS_GET_AIS()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_AIS)>>9)
#define IDSTS_GET_NIS()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_NIS)>>8)
#define IDSTS_GET_CES()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_CES)>>5)
#define IDSTS_GET_DU()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_DU)>>4)
#define IDSTS_GET_FBE()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_FBE)>>2)
#define IDSTS_GET_RI()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_RI)>>1)
#define IDSTS_GET_TI()								(((dwcmob_read_reg32(O_IDSTS))&IDSTS_FLD_TI)>>0)


/* O_IDINTEN; Internal DMAC Interrupt Enable Register. Enables the interrupts reported by the IDMAC Status Register (IDSTS). */
#define IDINTEN_ENABLE_ALL							0x00000337  // Enable All.
#define IDINTEN_DISABLE_ALL							0x00000000  // Disable All.
#define IDINTEN_FLD_AI								0x00000200  // IDINTEN[9]; Abnormal Interrupt Summary Enable.
#define IDINTEN_FLD_NI								0x00000100  // IDINTEN[8]; Normal Interrupt Summary Enable.
#define IDINTEN_FLD_CES								0x00000020  // IDINTEN[5]; Card Error summary Interrupt Enable.
#define IDINTEN_FLD_DU								0x00000010  // IDINTEN[4]; Descriptor Unavailable Interrupt.
#define IDINTEN_FLD_FBE								0x00000004  // IDINTEN[2]; Fatal Bus Error Enable.
#define IDINTEN_FLD_RI								0x00000002  // IDINTEN[1]; Receive Interrupt Enable.
#define IDINTEN_FLD_TI								0x00000001  // IDINTEN[0]; Transmit Interrupt Enable.

/* O_DSCADDR; Current Host Descriptor Address Register. Points to the start of current Descriptor read by the IDMAC. */
/* O_BUFADDR; Current Host Buffer Address Register. Points to the current Buffer address accessed by the IDMAC. */
/* O_DATA; Data FIFO read/write; if address is equal to or greater than 0x100, then FIFO is selected as long as device is selected (hsel/psel active) */


#ifdef __cplusplus
}
#endif

#endif /* _DWCMOB_HOST_REGS_H */
