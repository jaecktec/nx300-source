/**
 * SLP/bsp/nx300_test/bsp.h
 *
 * History:
 *    2012/05/15 - [Seungchul Jeon] created file
 *
 */

#ifndef __BSP_H__
#define __BSP_H__

#define NAND_BST_SIZE (2048)                  /*     0.002 MB = 2 KB     */
#define NAND_PTB_SIZE (256 * 1024)            /*     0.25  MB = 256 KB   */
#define NAND_BLD_SIZE (256 * 1024)            /*     0.25  MB = 256 KB   */
#define NAND_KRN_SIZE (8 * 1024 * 1024)       /*     8     MB            */
#define NAND_RFS_SIZE (190 * 1024 * 1024)     /*   190     MB            */
#define NAND_PRF_SIZE (512 * 1024)            /*     0.5   MB = 512 KB   */
#define NAND_CAL_SIZE (2 * 1024 * 1024)       /*     2     MB            */ 

#if 0
/* This value should be consitent with bst.ini. */
/* 8 Gbits = 256 MB*/
#define DRAM_SIZE               0x40000000


/*
 * GPIO configuration
 *
 * AFSEL                0 : SW, 1 : HW
 * DIR                  0 : in, 1 : out
 */

/*
 * GPIO 0 - 31
 */
#define DEFAULT_GPIO0_AFSEL     0x8FFEC71F
#define DEFAULT_GPIO0_DIR       0x70000060
#define DEFAULT_GPIO0_DATA      0x00000000
#define DEFAULT_GPIO0_MASK      0x700138E0

#endif

#endif
