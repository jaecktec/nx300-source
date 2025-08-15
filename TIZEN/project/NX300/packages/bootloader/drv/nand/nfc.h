/**
 * @file    nfc.h
 * @brief   NAND-DMA & Nand Controller driver header 
 *
 * 2011 Samsung Electronics
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */
 
#ifndef __NFCON_NDMA_H__
#define __NFCON_NDMA_H__

#include "BoardConfig.h"
#include "typedef.h"



/*---------------------------------------------------------------------------*/
/*	DEFINE                                                      */
/*---------------------------------------------------------------------------*/

// NAND FLASH ECC TYPE DEFINE -> nDMA support only 4bit ecc
//#define	SLC_ECC_1b
#define	MLC_ECC_4b
//#define	MLC_ECC_8b

// NAND FLASH MANUFACTURE CODE                                              */
#define NAND_MID_SEC                 0xEC
#define NAND_MLC4_PARITY_SZ				7



/*---------------------------------------------------------------------------*/
/*	NFCON & NandDMA Type Definition                                          */
/*---------------------------------------------------------------------------*/

typedef struct
{
	unsigned  InternalChipNb:2;		/*	0: 1 			1: 2 
										2: 4 			3: 8 		*/
	unsigned  CellType:2;  			/*	0: 2 Level 		1: 4 Level 
										2: 8 Level 		3: 16Level 	*/
	unsigned  NbOfSimProgPages:2; 	/*	0: 1 			2: 2 
   										3: 4 			3: 8 		*/
	unsigned  InterleaveProg:1;  	/*	0: Not Support 	1: Support	*/
	unsigned  CacheProg:1; 			/*	0: Not Support 	1: Support	*/
} nand_3rd_id_type;

typedef struct
{
	unsigned  PageSize:2;			/*	0: 1KB 			1: 2KB 
										2: 4KB			3: 8KB		*/
	unsigned  RedAreaSz:1;  		/*	0: 8 			1: 16 		*/
	unsigned  SerAccess0:1;  		/*	Reserved always 0 			*/	
	unsigned  BlockSize:2;  		/*	0: 64KB 		2: 128KB 
   										3: 256KB 		3: 512KB	*/
	unsigned  Org:1;  				/*	0: x8			1: x16		*/
	unsigned  SerAccess1:1;  		/*	0: 50ns/30ns	1: 25ns		*/	
} nand_4th_id_type;

typedef struct
{
	unsigned  reserved0:2;  		/* */	
	unsigned  PlaneNb:2;  			/*	0: 1 			1: 2 
   										2: 4 			3: 8 */
	unsigned  PlaneSize:3;  		/*	0: 64Mb   		1: 128Mb		2: 256Mb		3: 512Mb
   										4: 1Gb 	  		5: 2Gb 			6: 4Gb			7: 8Gb 		*/
	unsigned  reserved1:1;			/*  */
} nand_5th_id_type;

typedef struct
{
	UINT8				maker;		/* ECh */
	UINT8				device;		
	nand_3rd_id_type	id_3rd;		
	nand_4th_id_type	id_4th;
	nand_5th_id_type	id_5th;
}nand_id;

typedef struct NFCON_REG
{
	volatile UINT32	config;				/* 0x00 */
	volatile UINT32	control;			/* 0x04 */

	volatile UINT8	command;			/* 0x08 */
	volatile UINT8	dummy_c[3]; 
	
	volatile UINT8	address;			/* 0x0C */
	volatile UINT8	dummy_a[3]; 
	
	volatile UINT8	data;				/* 0x10 */
	volatile UINT8	dummy_d[3]; 

	volatile UINT32 main_ecc_d0;		/* 0x14 */
	volatile UINT32 main_ecc_d1;		/* 0x18 */
	volatile UINT32 spare_ecc;			/* 0x1C */
	volatile UINT32 prog_start_block;	/* 0x20 */
	volatile UINT32 prog_end_block;		/* 0x24 */
	volatile UINT32 status;				/* 0x28 */

	// Read Only 
	volatile UINT32 ecc_err_status0;	/* 0x2C */
	volatile UINT32 ecc_err_status1;	/* 0x30 */
	volatile UINT32 ecc_status0;		/* 0x34 */
	volatile UINT32 ecc_status1;		/* 0x38 */
	volatile UINT32 ecc_status_spare;	/* 0x3C */
	
	volatile UINT32 b4_err_bit_pattern;	/* 0x40 */
	volatile UINT32 b8_ecc_err0;		/* 0x44 */
	volatile UINT32 b8_ecc_err1;		/* 0x48 */
	volatile UINT32 b8_ecc_err2;		/* 0x4C */
	
	volatile UINT32 b8_ecc_status0;		/* 0x50 */
	volatile UINT32 b8_ecc_status1;		/* 0x54 */
	volatile UINT32 b8_ecc_status2;		/* 0x58 */
	volatile UINT32 b8_ecc_status3;		/* 0x5C */
	volatile UINT32 b8_err_bit_pattern0;	/* 0x60 */
	volatile UINT32 b8_err_bit_pattern1;	/* 0x64 */
}nand_ctrl_reg;

#if 1
typedef struct
{
	UINT8 			bad_0;
	UINT8 			reserved[7];
	UINT32 			mecc0;	
	UINT32 			mecc1;	
}nand_sector_s_info;
#endif

#if 1

typedef struct
{
	UINT32 			mecc0;
	UINT32			mecc1;
}sector_parity;

typedef struct
{
	UINT64			meta_data0;
	UINT64			meta_data1;
	UINT64			meta_data3;
	UINT64			meta_data4;
	UINT64			meta_data5;
	UINT64			meta_data6;
	UINT64			meta_parity1;
	UINT64			meta_parity2;
	sector_parity		parity[8];
}nand_page_s_info;

typedef struct{
	unsigned long long		meta_data0;
	unsigned long long		meta_data1;
	unsigned long long		meta_data3;
	unsigned long long		meta_parity1;
	sector_parity		parity[4];
}nand_4sector_info_type;

#else

typedef struct
{
	nand_sector_s_info		sector[8];

}nand_page_s_info;

#endif


typedef struct
{
	const UINT8 	maker_code;
	const UINT8		device_code;
	const CHAR		*device_name;
	const UINT8 	bus_width;
	const UINT32 	nb_blocks ; 	// number of blocks
	const UINT8		nb_page;  	// in nb of pages
	const UINT8		addr_cycle;
	const BOOL		direct_access; 	// access does not need FTL
} nand_Flash_t;


typedef struct
{
#if 0
	unsigned int 	nDMA_status_err_page:24;
	unsigned int	nDMA_status_dummy1:1;
	unsigned int	nDMA_status_err_sctr:3;
	unsigned int	nDMA_status_dummy2:2;
	unsigned int	nDMA_status_ecc_err:1;
	unsigned int	nDMA_status_complete:1;
#else
	unsigned int 	nDMA_status_err_page;
	unsigned char	nDMA_status_err_sctr;
	unsigned char	nDMA_status_ecc_err;
	unsigned char	nDMA_status_complete;
#endif
}nDma_int_status;


typedef enum
{
	NAND_ECC_TYPE_NONE	= 0,
	NAND_ECC_TYPE_SLC,
	NAND_ECC_TYPE_MLC,
	NAND_ECC_TYPE_MAX 	= 0xff
}nand_ecc_type;

typedef enum
{
	NAND_ARRD_3_CYCLE	= 3,
	NAND_ARRD_4_CYCLE	= 4,
	NAND_ARRD_5_CYCLE 	= 5,
	NAND_ADDR_CYCLE_MAX	= 0xff
}nand_addr_cycle;

typedef enum
{
	NDMA_OK,
	NDMA_TRANSDONE,
	NDMA_FAIL,
	NDMA_ECC_ERR,
	NDMA_ECC_UNCORRECTABLE,
	NDMA_INT_WAIT,
	NDMA_RESULT_MAX		= 0xff
}nDma_result;

typedef enum
{
	NDMA_CTRL_START,
	NDMA_CTRL_STOP,
	NDMA_CTRL_RESTART,
	NDMA_CTRL_INTCLR,
	NDMA_CTRL_MAX		= 0xff
}nDma_ctrl;




/*---------------------------------------------------------------------------*/
// Nand Controller status register  
/*---------------------------------------------------------------------------*/
#define NAND_STS_READY					(1)
#define NAND_STS_BUSY					(0)

#define NAND_STS_NCE0					(1<<2)
#define NAND_STS_NCE1					(1<<3)
#define NAND_STS_NCE2					(1<<4)
#define NAND_STS_NCE3					(1<<5)
#define NAND_STS_RNB_TRANS				(1<<6)
#define NAND_STS_ILLEGA_ACCESS			(1<<7)
#define NAND_STS_ECC_DEC_DONE			(1<<8)
#define NAND_STS_ECC_ENC_DONE			(1<<9)

#define NAND_STS_BOOT_DONE				(1<<25)
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
// Nand Controller config register  
/*---------------------------------------------------------------------------*/
#define NAND_CONF_ECC_CLK_CON_MASK		(1<<30)
#define NAND_CONF_ECC_CLK_MORE_66M		(0)
#define NAND_CONF_ECC_CLK_LESS_66M		(1<<30)

#define NAND_CONF_LSGLENGTH_MASK		(1<<25)
#define NAND_CONF_LSGLENGTH_512b		(0)
#define NAND_CONF_LSGLENGTH_24b			(1<<25)

#define NAND_CONF_ECC_TYPE_MASK			(1<<23)
#define NAND_CONF_ECC_TYPE_SLC			(0x0)
#define NAND_CONF_ECC_TYPE_MLC_8b		(0x1<<23)
#define NAND_CONF_ECC_TYPE_MLC_4b		(0x2<<23)

#define NAND_CONF_TACLS_MASK			(7<<12)
#define NAND_CONF_TWRPH0_MASK			(7<<8)
#define NAND_CONF_TWRPH1_MASK			(7<<4)
#define NAND_CONF_TACLS(t)				((t&0x7)<<12)
#define NAND_CONF_TWRPH0(t)				((t&0x7)<<8)
#define NAND_CONF_TWRPH1(t)				((t&0x7)<<4)

#define NAND_CONF_ADV_FLASH_MASK		(1<<3)
#define NAND_CONF_ADV_FLASH				(1<<3)	//Support 2048 bytes
#define NAND_CONF_NORMAL_FLASH			(0)		//Support 512 bytes

#define NAND_CONF_PAGE_SIZE_MASK		(1<<2)
#define NAND_CONF_PAGE_SIZE_512_2K		(1<<2)	//Support 2048 bytes
#define NAND_CONF_PAGE_SIZE_2K_4K		(0)		//Support 512 bytes

#define NAND_CONF_ADDR_CYCLE_MASK		(1<<1)
#define NAND_CONF_ADDR_CYCLE_4_5		(1<<1)	/*page size 512B:4 add.cycle , 2K/4K:5 add.cycle */
#define NAND_CONF_ADDR_CYCLE_3_4		(0)		/*page size 512B:3 add.cycle , 2K/4K:4 add.cycle */

#define NAND_CONF_BUS_WIDTH_MASK		(1)
#define NAND_CONF_BUS_WIDTH_16			(1)
#define NAND_CONF_BUS_WIDTH_8			(0)
/*---------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------*/
/*	Nand Controller control register                                         */
/*---------------------------------------------------------------------------*/
#define NAND_CON_ECC_DIR_MASK			(1<<20)
#define NAND_CON_ECC_DIR_DEC			(0)
#define NAND_CON_ECC_DIR_ENC			(1<<20)
// Software cannot clear this bit
#define NAND_CON_LOCK_TIGHT_MASK		(1<<19)
#define NAND_CON_LOCK_TIGHT_EN			(1<<19)
#define NAND_CON_LOCK_TIGHT_DIS			(0)			

#define NAND_CON_SOFT_LOCK_MASK			(1<<18)
#define NAND_CON_SOFT_LOCK_EN			(1<<18)
#define NAND_CON_SOFT_LOCK_DIS			(0)

#define NAND_CON_ECC_ENC_INT_MASK		(1<<15)
#define NAND_CON_ECC_ENC_INT_EN			(1<<15)
#define NAND_CON_ECC_ENC_INT_DIS		(0)

#define NAND_CON_ECC_DEC_INT_MASK		(1<<14)
#define NAND_CON_ECC_DEC_INT_EN			(1<<14)
#define NAND_CON_ECC_DEC_INT_DIS		(0)

#define NAND_CON_MLC_STOP_MASK			(1<<13)
#define NAND_CON_MLC_STOP_EN 			(1<<13)
#define NAND_CON_MLC_STOP_DIS			(0)

#define NAND_CON_ILLEGAL_INT_MASK		(1<<12)
#define NAND_CON_ILLEGAL_INT_EN			(1<<12)
#define NAND_CON_ILLEGAL_INT_DIS		(0)

#define NAND_CON_RNB_INT_MASK			(1<<11)
#define NAND_CON_RNB_INT_EN				(1<<11)
#define NAND_CON_RNB_INT_DIS			(0)

#define NAND_CON_RNB_TRANS_MODE_MASK	(1<<10)
#define NAND_CON_RNB_TRANS_MODE_RISING	(0)
#define NAND_CON_RNB_TRANS_MODE_FALLING	(1<<10)

#define NAND_CON_MAIN_ECC_LOCK_MASK		(1<<9)
#define NAND_CON_MAIN_ECC_LOCK			(1<<9)
#define NAND_CON_MAIN_ECC_UNLOCK		(0)

#define NAND_CON_SPARE_ECC_LOCK_MASK	(1<<8)
#define NAND_CON_SPARE_ECC_LOCK			(1<<8)
#define NAND_CON_SPARE_ECC_UNLOCK		(0)


#define NAND_CON_INIT_MAIN_ECC_MASK		(1<<7)
#define NAND_CON_INIT_MAIN_ECC			(1<<7)
#define NAND_CON_INIT_SPARE_ECC_MASK	(1<<6)
#define NAND_CON_INIT_SPARE_ECC			(1<<6)

#define NAND_CON_HW_nCE_MASK			(1<<5)

#define NAND_CON_NCE_MASK				(0xF<<1)
#define NAND_CON_NCE3_DIS				(1<<4)
#define NAND_CON_NCE2_DIS				(1<<3)
#define NAND_CON_NCE1_DIS				(1<<2)
#define NAND_CON_NCE0_DIS				(1<<1)

#define NAND_CON_ENABLE_MASK			(1)
#define NAND_CON_ENABLE					(1)
#define NAND_CON_DISABLE				(0)


/*---------------------------------------------------------------------------*/
/*	Nand Device Driver retrun Value                                          */
/*---------------------------------------------------------------------------*/
#define NAND_DEVICE_OK					0
#define NAND_DEVICE_DONE				0
#define NAND_DEVICE_FAIL				(-1)
#define NAND_DEVICE_BUSY				(-3)
#define NAND_DEVICE_BAD_BLOCK			(-4)

/*---------------------------------------------------------------------------*/
/*	NAND Device Command List                                                 */
/*---------------------------------------------------------------------------*/
#define NANDCMD_READ_0					0x00
#define NANDCMD_READ_1					0x30

#define NANDCMD_READ_CPY_BACK_0			0x00
#define NANDCMD_READ_CPY_BACK_1			0x35

#define NANDCMD_READID					0x90
#define NANDCMD_RESET					0xFF

#define NANDCMD_PAGE_PGM_0				0x80
#define NANDCMD_PAGE_PGM_1				0x10

#define NANDCMD_CPY_BACK_PGM_0			0x85
#define NANDCMD_CPY_BACK_PGM_1			0x10

#define NANDCMD_ERASE_0					0x60
#define NANDCMD_ERASE_1					0xD0

#define NANDCMD_READ_STS				0x70
#define NANDCMD_READ_EDC_STS			0x7B

#define NANDCMD_RDI						0x85        //  Random Data Input
#define NANDCMD_RDO_0					0x05        //  Random Data Output
#define NANDCMD_RDO_1					0xE0        //  Random Data Output
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*	NAND Device Status Register Value                                        */
/*---------------------------------------------------------------------------*/
#define NAND_STS_IO_READY				(1<<6)
#define NAND_STS_IO_ERROR				(1)
#define NAND_STS_IO_PASS				(0)
#define NAND_STS_IO_NO_WP				(1<<7)

/*---------------------------------------------------------------------------*/

#define NAND_DUMMY_BLOCK				0xFFFF

#define	PAGE_2K							(0)
#define	PAGE_4K							(1<<0)
#define	INT_ECC_ERR						(1<<1)
#define	INT_COMPLETE					(1<<2)

#define	STATE_TRANS_COMPLETE			(1<<0)
#define	STATE_ECC_ERROR					(1<<1)


#define	PNL_MAIN_SIZE					512
//#define	NAND_DMA_INTERRUPT				1



// OS를 사용하는 경우에는 semaphore 를 사용하도록 수정..
#define NAND_SET_BUSY()		nand_busy=TRUE
#define NAND_SET_IDLE()		nand_busy=FALSE


#define NAND_RESET_ECC(pDrive)		pDrive->control |= (NAND_CON_INIT_MAIN_ECC|NAND_CON_INIT_SPARE_ECC)
#define NAND_RESET_MAIN_ECC(pDrive)	pDrive->control |= (NAND_CON_INIT_MAIN_ECC)

#define NAND_ECC_UNLOCK(pDrive)		pDrive->control &= ~(NAND_CON_MAIN_ECC_LOCK)
#define NAND_ECC_LOCK(pDrive)		pDrive->control |= (NAND_CON_MAIN_ECC_LOCK)

#if 0
#define NAND_ENABLE_CHIP(pDrive)	pDrive->control &= ~(NAND_CON_NCE0_EN)
#define NAND_DISABLE_CHIP(pDrive)	pDrive->control |= (NAND_CON_NCE0_EN)
#else
#define NAND_ENABLE_CHIP(pDrive)	pDrive->control &= ~(NAND_CON_NCE0_DIS|NAND_CON_NCE1_DIS)
#define NAND_DISABLE_CHIP(pDrive)	pDrive->control |= (NAND_CON_NCE0_DIS|NAND_CON_NCE1_DIS)
#endif

#define NAND_MLC_ECC_ENC(pDrive)	pDrive->control |= (NAND_CON_ECC_DIR_ENC)
#define NAND_MLC_ECC_DEC(pDrive)	pDrive->control &= ~(NAND_CON_ECC_DIR_ENC)


#define NAND_ECC0(pDrive)			pDrive->main_ecc_d0
#define NAND_ECC1(pDrive)			pDrive->main_ecc_d1

#define NAND_MECCS0(pDrive)			pDrive->ecc_status0
#define NAND_MECCS1(pDrive)			pDrive->ecc_status1

#define NAND_WRITE_CMD(pDrive,cmd)	pDrive->command = cmd
#define NAND_WRITE_ADDR(pDrive,addr)pDrive->address = addr


#define NAND_STATUS(pDrive)			pDrive->status
#define NAND_ECC_ERR0(pDrive)		pDrive->ecc_err_status0
#define NAND_ECC_ERR1(pDrive)		pDrive->ecc_err_status1



/*---------------------------------------------------------------------------*/
/*	Global variable                                                          */
/*---------------------------------------------------------------------------*/
extern int nand_busy;
extern unsigned long nand_reset_error;
extern unsigned long nand_erase_block_err_cnt;
extern unsigned long nand_read_page_err_cnt;
extern unsigned long nand_program_page_err_cnt;
/*---------------------------------------------------------------------------*/



/*---------------------------------------------------------------------------*/
/*	Function Prototype Definition                                            */
/*---------------------------------------------------------------------------*/

void nDMA_Control(UINT8 ctrl);
void nDMA_SetConfig(UINT32 *pDst, UINT32 nPpn, UINT32 trans_size , UINT8 page_size );
UINT32 nDMA_GetStatus(void);
INT32 nDMA_ERR_Correct(UINT32 status);
INT32 nDMA_writedata(UINT32 *pDst, UINT32 nPpn, UINT32 trans_size, UINT8 page_size );
#if defined (CONFIG_PNLBL) || (CONFIG_DNLOADER)
unsigned int Find_GoodBlks(unsigned int nStartPbn, unsigned int nBlks, unsigned int *nNewPbn);
#endif
#if defined (CONFIG_PNLBL)
void nDMA_InitIntr(void);
void nDMA_ResetIntr(void);
int nDMA_writedata_start(u32 *pDst, u32 nPpn, u32 trans_size, u8 page_size);
int nDMA_writedata_wait(void);
int nDMA_wait_page(UINT32 pgn);
#endif

/*---------------------------------------------------------------------------*/



#endif	//__NFCON_NDMA_H__

