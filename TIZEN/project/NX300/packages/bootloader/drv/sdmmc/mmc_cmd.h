// mmc_cmd.h
//

#ifndef _MMC_CMD_H
#define _MMC_CMD_H

#ifdef __cplusplus
extern "C" {
#endif


/* RD/WR
 *   - "1" the host gets a block of data from the card.
 *   - "0" the host sends a block of data to the card.
 */
#define BLOCK_RD		1
#define BLOCK_WR		0


#define CMD0_INIT_WAIT_DELAY		10  // milli-seconds


/* MultiMediaCard bus commands (System Specification Version 4.2) */
                  /* CMD_INDEX      Type    Argument                       Resp    Abbreviation */
    /* Basic Commands and Read Stream Command (Class0 and Class1) */
#define MMC_CMD0            (MMC_FLAG|0)    /* bc      [31:0]  stuff bits             -       GO_IDLE_STATE        */
#define MMC_CMD1            (MMC_FLAG|1)    /* bcr     [31:0]  OCR without busy       R3      SEND_OP_COND         */
#define MMC_CMD2            (MMC_FLAG|2)    /* bcr     [31:0]  stuff bits             R2      ALL_SEND_CID         */
#define MMC_CMD3            (MMC_FLAG|3)    /* ac      [31:16] RCA
                                                      [15:0]  stuff bits             R1      SET_RELATIVE_ADDR    */
#define MMC_CMD4            (MMC_FLAG|4)    /* bc      [31:16] DSR
                                                      [15:0]  stuff bits             -       SET_DSR              */
/* #define MMC_CMD5         reserved                                                                   */
#define MMC_CMD6            (MMC_FLAG|6)    /* ac      [31:26] Set to 0               R1b     SWITCH
                                                      [25:24] Access
                                                      [23:16] Index
                                                      [15:8]  Value
                                                      [7:3]   Set to 0
                                                      [2:0]   Cmd Set                                             */
#define MMC_CMD7            (MMC_FLAG|7)    /* ac      [31:16] RCA
                                                      [15:0]  stuff bits             R1/R1b  SELECT_DESELECT_CARD */
#define MMC_CMD8            (MMC_FLAG|8)    /* adtc    [31:0]  stuff bits             R1      SEND_EXT_CSD         */
#define MMC_CMD9            (MMC_FLAG|9)    /* ac      [31:16] RCA
                                                      [15:0]  stuff bits             R2      SEND_CSD             */
#define MMC_CMD10           (MMC_FLAG|10)   /* ac      [31:16] RCA
                                                      [15:0]  stuff bits             R2      SEND_CID             */
#define MMC_CMD11           (MMC_FLAG|11)   /* adtc    [31:0]  data address           R1      READ_DAT_UNTIL_STOP  */
#define MMC_CMD12           (MMC_FLAG|12)   /* ac      [31:0]  stuff bits             R1/R1b  STOP_TRANSMISSION    */
#define MMC_CMD13           (MMC_FLAG|13)   /* ac      [31:16] RCA
                                                      [15:0]  stuff bits             R1      SEND_STATUS          */
#define MMC_CMD14           (MMC_FLAG|14)   /* adtc    [31:0]  stuff bits             R1      BUSTEST_R            */
#define MMC_CMD15           (MMC_FLAG|15)   /* ac      [31:16] RCA                    -       GO_INACTIVE_STATE
                                                      [15:0]  stuff bits                                          */
#define MMC_CMD19           (MMC_FLAG|19)   /* adtc    [31:0]  stuff bits             R1      BUSTEST_W            */

    /* Block Oriented Read Commands (Class2) */
#define MMC_CMD16           (MMC_FLAG|16)   /* ac      [31:0]  block length           R1      SET_BLOCKLEN         */
#define MMC_CMD17           (MMC_FLAG|17)   /* adtc    [31:0]  data address           R1      READ_SINGLE_BLOCK    */
#define MMC_CMD18           (MMC_FLAG|18)   /* adtc    [31:0]  data address           R1      READ_MULTIPLE_BLOCK  */

    /* Stream Write Commands (Class 3) */
#define MMC_CMD20           (MMC_FLAG|20)   /* adtc    [31:0]  data address           R1      WRITE_DAT_UNTIL_STOP */
/* #define MMC_CMD21        reserved                                                                    */
/* #define MMC_CMD22        reserved                                                                    */

    /* Block Oriented Write Commands (Class 4) */
#define MMC_CMD23           (MMC_FLAG|23)   /* ac      [31:16] set to 0
                                                      [15:0]  number of blocks       R1      SET_BLOCK_COUNT      */
#define MMC_CMD24           (MMC_FLAG|24)   /* adtc    [31:0]  data address           R1      WRITE_BLOCK          */
#define MMC_CMD25           (MMC_FLAG|25)   /* adtc    [31:0]  data address           R1      WRITE_MULTIPLE_BLOCK */
#define MMC_CMD26           (MMC_FLAG|26)   /* adtc    [31:0]  stuff bits             R1      PROGRAM_CID          */
#define MMC_CMD27           (MMC_FLAG|27)   /* adtc    [31:0]  stuff bits             R1      PROGRAM_CSD          */

    /* Block Oriented Write Protection Commands (Class 6) */
#define MMC_CMD28           (MMC_FLAG|28)   /* ac      [31:0]  data address           R1b     SET_WRITE_PROT       */
#define MMC_CMD29           (MMC_FLAG|29)   /* ac      [31:0]  data address           R1b     CLR_WRITE_PROT       */
#define MMC_CMD30           (MMC_FLAG|30)   /* adtc    [31:0]  write protect          R1      SEND_WRITE_PROT
                                                              data address                                        */
/* #define MMC_CMD31        reserved                                                                    */

    /* Erase Commands (Class5) */
/* #define MMC_CMD32        Reserved                                                                    */
/* #define MMC_CMD33        Reserved                                                                    */
/* #define MMC_CMD34        Reserved                                                                    */
#define MMC_CMD35           (MMC_FLAG|35)   /* ac      [31:0]  data address           R1     ERASE_GROUP_START     */
#define MMC_CMD36           (MMC_FLAG|36)   /* ac      [31:0]  data address           R1     ERASE_GROUP_END       */
/* #define MMC_CMD37        Reserved                                                                    */
#define MMC_CMD38           (MMC_FLAG|38)   /* ac      [31:0]  stuff bits             R1b    ERASE                 */

    /* I/O Mode Commands (Class 9) */
#define MMC_CMD39           (MMC_FLAG|39)   /* ac      [31:16] RCA                    R4     FAST_IO
                                                      [15:15] register write flag
                                                      [14:8]  register address
                                                      [7:0]   register data                                       */
#define MMC_CMD40           (MMC_FLAG|40)   /*         [31:0]  stuff bits             R5     GO_IRQ_STATE          */
/* #define MMC_CMD41        reserved                                                                    */

    /* Lock Card Commands (Class 7) */
#define MMC_CMD42           (MMC_FLAG|42)   /* adtc    [31:0]  stuff bits             R1     LOCK_UNLOCK           */
/* #define MMC_CMD43        reserved                                                                    */
/* #define MMC_CMD44        reserved                                                                    */
/* #define MMC_CMD45        reserved                                                                    */
/* #define MMC_CMD46        reserved                                                                    */
/* #define MMC_CMD47        reserved                                                                    */
/* #define MMC_CMD48        reserved                                                                    */
/* #define MMC_CMD49        reserved                                                                    */
/* #define MMC_CMD50        reserved                                                                    */
/* #define MMC_CMD51        reserved                                                                    */
/* #define MMC_CMD52        reserved                                                                    */
/* #define MMC_CMD53        reserved                                                                    */
/* #define MMC_CMD54        reserved                                                                    */

    /* Application Specific Commands (Class 8) */
#define MMC_CMD55           (MMC_FLAG|55)   /* ac      [31:16] RCA                    R1     APP_CMD
                                                      [15:0]  stuff bits                                          */
#define MMC_CMD56           (MMC_FLAG|56)   /* adtc    [31:1]  stuff bits             R1     GEN_CMD
                                                      [0]     RD/WR                                               */
/* #define MMC_CMD57        reserved                                                                    */
/* #define MMC_CMD58        reserved                                                                    */
/* #define MMC_CMD59        reserved                                                                    */
/* #define MMC_CMD60        reserved for manufacturer                                                   */
/* #define MMC_CMD61        reserved for manufacturer                                                   */
/* #define MMC_CMD62        reserved for manufacturer                                                   */
/* #define MMC_CMD63        reserved for manufacturer                                                   */



/* Basic Commands and Read Stream Command (Class 0 and Class 1) */
int mmc_cmd0(void);                  // GO_IDLE_STATE
int mmc_cmd1(unsigned int cmd_arg);   // SEND_OP_COND
int mmc_cmd2(void);                   // ALL_SEND_CID
int mmc_cmd3(unsigned int cmd_arg);   // SET_RELATIVE_ADDR
int mmc_cmd6(unsigned int cmd_arg);   // SWITCH
int mmc_cmd7(unsigned int cmd_arg);   // SELECT/DESELECT_CARD
int mmc_cmd8(void);                   // SEND_EXT_CSD
int mmc_cmd9(unsigned int cmd_arg);   // SEND_CSD
int mmc_cmd12(void);                  // STOP_TRANSMISSION
int mmc_cmd13(unsigned int cmd_arg);  // SEND_STATUS
int mmc_cmd14(void);  // BUSTEST_R

/* Block Oriented Read Commands (Class 2) */
int mmc_cmd16(unsigned int cmd_arg);  // SET_BLOCKLEN
int mmc_cmd17(unsigned int cmd_arg);  // READ_SINGLE_BLOCK
int mmc_cmd18(unsigned int cmd_arg);  // READ_MULTIPLE_BLOCK
int mmc_cmd19(void);                  // BUSTEST_W

/* Stream Write Commands (Class 3) */

/* Block Oriented Write Commands (Class 4) */
int mmc_cmd24(unsigned int cmd_arg);  // WRITE_BLOCK
int mmc_cmd25(unsigned int cmd_arg);  // WRITE_MULTIPLE_BLOCK

/* Block Oriented Write Protection Commands (Class 6) */

/* Erase Commands (Class 5) */

/* I/O Mode Commands (Class 9) */

/* Lock Card Commands (Class 7) */
int mmc_cmd42(void);

/* Application Specific Commands (Class 8) */
int mmc_cmd55(unsigned int cmd_arg);


/* Function Abbreviations */
//#define mmc_go_idle_state()				mmc_cmd0()
//#define mmc_send_op_cond(cmd_arg)		mmc_cmd1(cmd_arg)
//#define mmc_all_send_cid			mmc_cmd2
//#define mmc_set_relative_addr		mmc_cmd3
//#define mmc_set_dsr					mmc_cmd4
//#define mmc_switch					mmc_cmd6
//#define mmc_select_deselect_card	mmc_cmd7
//#define mmc_send_ext_csd			mmc_cmd8


#ifdef __cplusplus
}
#endif

#endif  // _MMC_CMD_H
