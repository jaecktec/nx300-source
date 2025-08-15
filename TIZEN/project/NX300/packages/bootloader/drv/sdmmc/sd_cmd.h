// sd_cmd.h
//

#ifndef _SD_CMD_H
#define _SD_CMD_H

#ifdef __cplusplus
extern "C" {
#endif


/* Arguments description for each command */
	/* SD_CMD6 Argument */
#define SD_CMD6_MODE0_CHECK_FUNC					0x00FFFF00  // [31]; Mode 0: Check function
#define SD_CMD6_MODE1_SWITCH_FUNC					0x80FFFF00  // [31]; Mode 1: Switch function

#define SD_CMD6_CMDSYS_STANDARD_COMMAND_SET			0x00000000  // [7:4]; function group 2 for command system
#define SD_CMD6_CMDSYS_VENDOR_SPECIFIC				0x000000E0  // [7:4]; function group 2 for command system
#define SD_CMD6_CMDSYS_MOBILE_E_COMMERCE			0x00000010  // [7:4]; function group 2 for command system

#define SD_CMD6_ACCESSMODE_DEFAULT					0x00000000  // [3:0]; function group 1 for access mode
#define SD_CMD6_ACCESSMODE_HIGH_SPEED				0x00000001  // [3:0]; function group 1 for access mode


	/* SD_CMD8 Argument */
#define SD_CMD8_VHS(x)					((x&0x0F)<<8)  // [11:8] ; sypply voltage (VHS)
#define SD_CMD8_CHECK_PATTERN(x)		(x&0x0FF)      // [7:0]  ; check pattern

#define SD_CMD8_20TO36					0x01


	/* SD_ACMD6 Argument */
#define SD_ACMD6_1_BIT_BUS_WIDTH		0x00000000  // '00'b = 1 bit bus
#define SD_ACMD6_4_BIT_BUS_WIDTH		0x00000002  // '10'b = 4 bits bus


	/* SD_ACMD42 Argument */
#define SD_ACMD42_CONNECT_PULL_UP		0x00000001
#define SD_ACMD42_DISCONNECT_PULL_UP	0x00000000



/* SD Memory Card bus commands (Physical Layer Specification Version 2.00) */
                            /* CMD_INDEX      Type    Argument                       Resp    Abbreviation */
    /* Basic Commands (Class0) */
#define SD_CMD0             (SD_FLAG|0)    /* bc      [31:0]  stuff bits              -       GO_IDLE_STATE          */
/* #define SD_CMD1          reserved                                                                      */
#define SD_CMD2             (SD_FLAG|2)    /* bcr     [31:0]  stuff bits              R2      ALL_SEND_CID           */
#define SD_CMD3             (SD_FLAG|3)    /* ac      [31:0]  stuff bits              R6      SEND_RELATIVE_ADDR     */
#define SD_CMD4             (SD_FLAG|4)    /* bc      [31:16] DSR
                                                      [15:0]  stuff bits              -       SET_DSR                */
/* #define SD_CMD5          rerserved for I/O cards (refer to the "SDIO Card Specification")              */
#define SD_CMD7             (SD_FLAG|7)    /* ac      [31:16] RCA                     R1b     SELECT_DESELECT_CARD
                                                      [15:0]  stuff bits              (only from the selected card)  */
#define SD_CMD8             (SD_FLAG|8)    /* bcr     [31:12] reserved bits
                                                      [11:8]  supply voltage (VHS)
                                                      [7:0]   check pattern           R7      SEND_IF_COND           */
#define SD_CMD9             (SD_FLAG|9)    /* ac      [31:16] RCA
                                                      [15:0]  stuff bits              R2      SEND_CSD               */
#define SD_CMD10            (SD_FLAG|10)   /* ac      [31:16] RCA
                                                      [15:0]  stuff bits              R2      SEND_CID               */
/* #define SD_CMD11         reserved                                                                       */
#define SD_CMD12            (SD_FLAG|12)   /* ac      [31:0]  stuff bits              R1b     STOP_TRANSMISSION      */
#define SD_CMD13            (SD_FLAG|13)   /* ac      [31:16] RCA
                                                      [15:0]  stuff bits              R1      SEND_STATUS            */
/* #define SD_CMD14         reserved                                                                       */
#define SD_CMD15            (SD_FLAG|15)   /* ac      [31:16] RCA
                                                      [15:0]  stuff bits              -       GO_INACTIVE_STATE      */

    /* Block Oriented Read Commands (Class2) */
#define SD_CMD16            (SD_FLAG|16)   /* ac      [31:0]  block length            R1      SET_BLOCKLEN           */
#define SD_CMD17            (SD_FLAG|17)   /* adtc    [31:0]  data address            R1      READ_SINGLE_BLOCK      */
#define SD_CMD18            (SD_FLAG|18)   /* adtc    [31:0]  data address            R1      READ_MULTIPLE_BLOCK    */
/* #define SD_CMD19         reserved                                                                       */
/* #define SD_CMD20         reserved                                                                       */
/* #define SD_CMD21         reserved                                                                       */
/* #define SD_CMD22         reserved                                                                       */
/* #define SD_CMD23         reserved                                                                       */

    /* Block Oriented Write Commands (Class 4) */
//#define SD_CMD16          16             /* ac      [31:0]  block length            R1      SET_BLOCKLEN           */
#define SD_CMD24            (SD_FLAG|24)   /* adtc    [31:0]  data address            R1      WRITE_BLOCK            */
#define SD_CMD25            (SD_FLAG|25)   /* adtc    [31:0]  data address            R1      WRITE_MULTIPLE_BLOCK   */
/* #define SD_CMD26         reserved for manufacturer                                                      */
#define SD_CMD27            (SD_FLAG|27)   /* adtc    [31:0]  stuff bits              R1      PROGRAM_CSD            */

    /* Block Oriented Write Protection Commands (Class 6) */
#define SD_CMD28            (SD_FLAG|28)   /* ac      [31:0]  data address            R1b     SET_WRITE_PROT         */
#define SD_CMD29            (SD_FLAG|29)   /* ac      [31:0]  data address            R1b     CLR_WRITE_PROT         */
#define SD_CMD30            (SD_FLAG|30)   /* adtc    [31:0]  write protect           R1      SEND_WRITE_PROT
                                                             data address                                           */
/* #define SD_CMD31         reserved                                                                       */

    /* Erase Commands (Class5) */
#define SD_CMD32            (SD_FLAG|32)   /* ac      [31:0]  data address            R1      ERASE_WR_BLK_START     */
#define SD_CMD33            (SD_FLAG|33)   /* ac      [31:0]  data address            R1      ERASE_WR_BLK_END       */
#define SD_CMD38            (SD_FLAG|38)   /* ac      [31:0]  stuff bits              R1b     ERASE                  */
/* #define SD_CMD39         reserved                                                                       */
/* #define SD_CMD40         Not valid in SD Memory Card - Reserved for MultiMediaCard I/O mode             */
/* #define SD_CMD41         reserved                                                                       */

    /* Lock Card (Class 7) */
//#define SD_CMD16          16             /* ac      [31:0]  block length            R1      SET_BLOCKLEN           */
#define SD_CMD42            (SD_FLAG|42)   /* adtc    [31:0]  Reserved bits
                                                             (Set all 0)             R1      LOCK_UNLOCK            */
/* #define SD_CMD43         reserved                                                                       */
/* #define SD_CMD44         reserved                                                                       */
/* #define SD_CMD45         reserved                                                                       */
/* #define SD_CMD46         reserved                                                                       */
/* #define SD_CMD47         reserved                                                                       */
/* #define SD_CMD48         reserved                                                                       */
/* #define SD_CMD49         reserved                                                                       */
/* #define SD_CMD50         reserved                                                                       */
/* #define SD_CMD51         reserved                                                                       */

    /* Application-specific Commands (class 8) */
#define SD_CMD55            (SD_FLAG|55)   /* ac      [31:16] RCA
                                                      [15:0]  stuff bits              R1      APP_CMD                */
#define SD_CMD56            (SD_FLAG|56)   /* adtc    [31:1]  stuff bits
                                                      [0]     RD/WR                   R1      GEN_CMD                */
/* #define SD_CMD58         reserved                                                                       */
/* #define SD_CMD59         reserved                                                                       */
/* #define SD_CMD60         reserved for manufacturer                                                      */
/* #define SD_CMD61         reserved for manufacturer                                                      */
/* #define SD_CMD62         reserved for manufacturer                                                      */
/* #define SD_CMD63         reserved for manufacturer                                                      */

    /* I/O Mode Commands (Class 9) */
/* #define SD_CMD52         reserved for I/O mode (refer to the "SDIO Card Specification")                 */
/* #define SD_CMD53         reserved for I/O mode (refer to the "SDIO Card Specification")                 */
/* #define SD_CMD54         reserved for I/O mode (refer to the "SDIO Card Specification")                 */

    /* Application Specific Commands used/reserved by SD Memory Card */
#define SD_ACMD6            (SD_ACMD|6)    /* ac      [31:2]  stuff bits              R1      SET_BUS_WIDTH          */
#define SD_ACMD13           (SD_ACMD|13)   /* adtc    [1:0]   bus width               R1      SD_STATUS              */
/* #define SD_ACMD17        reserved                                                                       */
/* #define SD_ACMD18        Reserved for SD Security applications                                          */
/* #define SD_ACMD19        reserved                                                                       */
/* #define SD_ACMD20        reserved                                                                       */
/* #define SD_ACMD21        reserved                                                                       */
#define SD_ACMD22           (SD_ACMD|22)   /* adtc    [31:0]  stuff bits              R1      SEND_NUM_WR_BLOCKS     */
#define SD_ACMD23           (SD_ACMD|23)   /* ac      [31:23] stuff bits
                                                      [22:0]  Number of blocks        R1      SET_WR_BLK_ERASE_COUNT */
/* #define SD_ACMD24        reserved                                                                       */
/* #define SD_ACMD25        Reserved for SD Security applications                                          */
/* #define SD_ACMD26        Reserved for SD Security applications                                          */
/* #define SD_ACMD38        Reserved for SD Security applications                                          */
/* #define SD_ACMD39        reserved                                                                       */
/* #define SD_ACMD40        reserved                                                                       */
#define SD_ACMD41           (SD_ACMD|41)   /* bcr     [31]    reserved bit            R3      SD_SEND_OP_COND
                                                      [30]    HCS (OCR[30])
                                                      [29:24] reserved bits
                                                      [23:0]  Vdd Voltage Window
                                                              (OCR[23:0])                                            */
#define SD_ACMD42           (SD_ACMD|42)   /* ac      [31:1]  stuff bits
                                                      [0]     set_cd                  R1      SET_CLR_CARD_DETECT    */
/* #define SD_ACMD43        Reserved for SD Security applications                                          */
/* #define SD_ACMD49        Reserved for SD Security applications                                          */
#define SD_ACMD51           (SD_ACMD|51)   /* adtc    [31:0]  stuff bits              R1      SEND_SCR               */

    /* Switch Function Commands (Class 10) */
#define SD_CMD6             (SD_FLAG|6)    /* adtc    [31]   Mode                    R1      SWITCH_FUNC
                                                                - 0: Check function
                                                                - 1: Switch function
                                                      [30:24] reserved(All '0')
                                                      [23:20] reserved for function group 6 (0h or Fh)
                                                      [19:16] reserved for function group 5 (0h or Fh)
                                                      [15:12] reserved for function group 4 (0h or Fh)
                                                      [11:8]  reserved for function group 3 (0h or Fh)
                                                      [7:4]   function group 2 for command system
                                                      [3:0]   function group 1 for access mode                       */
/* SD_CMD34                 Reserved for each command system set by switch function command (CMD6).        */
/* SD_CMD35                 Reserved for each command system set by switch function command (CMD6).        */
/* SD_CMD36                 Reserved for each command system set by switch function command (CMD6).        */
/* SD_CMD37                 Reserved for each command system set by switch function command (CMD6).        */
/* SD_CMD50                 Reserved for each command system set by switch function command (CMD6).        */
/* SD_CMD57                 Reserved for each command system set by switch function command (CMD6).        */



/* Basic Commands (class 0) */
int sd_cmd3(void);
int sd_cmd8(unsigned int cmd_arg);

/* Block-Oriented Read Commands (class 2) */

/* Block-Oriented Write Commands (class 4) */

/* Block Oriented Write Protection Commands (class 6) */

/* Erase Commands (class 5) */

/* Lock Card (class 7) */

/* Application-specific Commands (class 8) */

/* I/O Mode Commands (class 9) */

/* Application Specific Commands used/reserved by SD Memory Card */
int sd_acmd6(unsigned int cmd_arg);
int sd_acmd41(unsigned int cmd_arg);
int sd_acmd42(unsigned int cmd_arg);
int sd_acmd51(void);

/* Switch Function Commands (class 10) */


#ifdef __cplusplus
}
#endif

#endif  // _SD_CMD_H
