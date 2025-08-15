/**
 * @file    nfc.c
 * @brief   NAND-DMA & Nand controller driver 
 * @author  Geunjae Yu(geunjae.yu@samsung.com)
 *
 * 2011 Samsung Electronics, Co., LTD.,
 *
 * This software is free software, you can redistribute it and/or modify
 * it under the terms of GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/* REVISION HISTORY                                                          */
/*                                                                           */
/* - 24/April/2009 [Geunjae Yu] : First writing                              */
/* - 8/Nov/2011 [Geunjae Yu] : Modify file name for D4                       */
/*                                                                           */
/*****************************************************************************/
 
/*****************************************************************************/
/* Header file inclusion                                                     */
/*****************************************************************************/
#include "BoardConfig.h"
#include "typedef.h"
#include "nfc.h"
#include "params.h"
#include "board_primitive_api.h"

#if defined (CONFIG_PNLBL)
#include "timer.h"
#include "delay_check.h"
#include "interrupts.h"
#endif

#define PNL_MAIN_SIZE			512
#define __NAND_DMA_BASE		__NFDMA_BASE



#define rNDMA_cont			(*(volatile u32 *)(__NAND_DMA_BASE + 0x00))
#define rNDMA_conf			(*(volatile u32 *)(__NAND_DMA_BASE + 0x04))
#define rNDMA_SRCaddr			(*(volatile u32 *)(__NAND_DMA_BASE + 0x08))
#define rNDMA_DSTaddr			(*(volatile u32 *)(__NAND_DMA_BASE + 0x0C))
#define rNDMA_TranSize			(*(volatile u32 *)(__NAND_DMA_BASE + 0x10))
#define rNDMA_IntStatus			(*(volatile u32 *)(__NAND_DMA_BASE + 0x14))
#define rNDMA_NFCBaseAddr		(*(volatile u32 *)(__NAND_DMA_BASE + 0x18))
#define rNDMA_State			(*(volatile u32 *)(__NAND_DMA_BASE + 0x1C))
#define rNDMA_RowAddr			(*(volatile u32 *)(__NAND_DMA_BASE + 0x20))
#define rNDMA_SctrCnt			(*(volatile u32 *)(__NAND_DMA_BASE + 0x24))

#if defined (CONFIG_PNLBL)
#define NAND_SS_DATA_PGN	 	((NAND_SS_BASE_BLK+1) << 6)
#endif

/*****************************************************************************/
/* Code Implementation                                                       */
/*****************************************************************************/

#if defined (CONFIG_PNLBL)
volatile unsigned int flag_nDMA_complete = 0;
#endif

/* this array should be loaded by nand_getImgInfo()! */
extern unsigned int ImgInfo[INFO_TBL_SIZE];
extern void cache_clean_flush(void);

/**
* @brief  set control register of nand dma
* @fn     void nDMA_Control(Uint8 ctrl)
* @param  ctrl  register value  
* @return none
*
* @author Geunjae Yu (DMC)
* @note 
*/
void nDMA_Control(u8 ctrl)
{
	u32 nDmaCtrl;

	//nDmaCtrl = NDMA_cont;   /* write only register */
	nDmaCtrl = (1<<ctrl);
	rNDMA_cont = nDmaCtrl;

}


/**
* @brief  set configuration register of nand dma
* @fn     void nDMA_SetConfig(Uint32 *pDst, Uint32 nPpn, Uint32 trans_size , Uint8 page_size)
* @param  pDst  Destination address pointer  
* @param  nPpn  Physical start page number  
* @param  trans_size  number of transfer page (0:1page, 1:2page ....)
* @param  page_size  1:4KB,0:2KB  
* @return none
*
* @author Geunjae Yu (DMC)
* @note 
*/
void nDMA_SetConfig(u32 *pDst, u32 nPpn, u32 trans_size , u8 page_size)
{
	//u32 nDmaCtrl;
	u32 nDmaConf;


	rNDMA_SRCaddr = nPpn;
	rNDMA_DSTaddr = (volatile u32)pDst;
	rNDMA_TranSize = trans_size;

	nDmaConf = (page_size | INT_COMPLETE | INT_ECC_ERR);
	rNDMA_conf = nDmaConf;

}

/**
* @brief  get nand dma status register
* @fn     Uint32 nDMA_GetStatus(void)
* @param  none
* @return read value of status register (__NAND_DMA_BASE + 0x14)
*
* @author Geunjae Yu (DMC)
* @note 
*/
u32 nDMA_GetStatus(void)
{
	u32 ret;
	ret = rNDMA_IntStatus;

	return ret;
}

/**
* @brief  4bit error correction function with software
* @fn     Int32 nDMA_ERR_Correct(Uint32 status)
* @param  status  nand dma status(__NAND_DMA_BASE + 0x14)
* @return nDMA_OK(correction success),nDMA_ECC_UNCORRECTABLE
*
* @author Geunjae Yu (DMC)
* @note 
*/
int nDMA_ERR_Correct(u32 status)
{
	nDma_int_status INT_Status;
	volatile nand_ctrl_reg 	*pDrive;
	u32 nfeccerr0, nfeccerr1;
	u8	err_cnt;
	u8	err_ptrn[4];
	u32	err_loc[4];
	u32	pagesize;
	u32	err_baseaddr;

	if(status&0x1) return NDMA_OK;

	INT_Status.nDMA_status_err_page = status>>8;
	INT_Status.nDMA_status_err_sctr = (status>>4)&0x7;


	pDrive = (nand_ctrl_reg *)__NFCON_BASE;
	nfeccerr0 = pDrive->ecc_err_status0;
	nfeccerr1 = pDrive->ecc_err_status1;

	err_cnt = (nfeccerr0>>26) & 0x7;

	if(err_cnt > 4) return NDMA_ECC_UNCORRECTABLE;

	err_loc[0] = (nfeccerr0) & 0x3ff;
	err_loc[1] = (nfeccerr0>>16) & 0x3ff;
	err_loc[2] = (nfeccerr1) & 0x3ff;
	err_loc[3] = (nfeccerr1>>16) & 0x3ff;

	err_ptrn[0] = (u8)(pDrive->b4_err_bit_pattern);
	err_ptrn[1] = (u8)(pDrive->b4_err_bit_pattern >>  8);
	err_ptrn[2] = (u8)(pDrive->b4_err_bit_pattern >> 16);
	err_ptrn[3] = (u8)(pDrive->b4_err_bit_pattern >> 24);

	/* Get Destination Address in DDR Memory */
	pagesize = (rNDMA_conf & 0x1) ? PNL_MAIN_SIZE*8 : PNL_MAIN_SIZE*4 ;
	err_baseaddr = rNDMA_DSTaddr + INT_Status.nDMA_status_err_page*pagesize + PNL_MAIN_SIZE*INT_Status.nDMA_status_err_sctr;

	while(err_cnt--){

		if(( (*(u8 *)(err_baseaddr + err_loc[err_cnt] )) & err_ptrn[err_cnt]) == 0)
			*(u8 *)(err_baseaddr + err_loc[err_cnt] ) = *(u8 *)(err_baseaddr + err_loc[err_cnt] ) | err_ptrn[err_cnt];
		else
			*(u8 *)(err_baseaddr + err_loc[err_cnt] ) = *(u8 *)(err_baseaddr + err_loc[err_cnt] ) & (~err_ptrn[err_cnt]);
	}

#if defined(CONFIG_PNLBL)
	cache_clean_flush();
#endif
	return NDMA_OK;
}


/**
* @brief  data read from nand flash with nand-dma
* @fn     Int32 nDMA_writedata(Uint32 *pDst, Uint32 nPpn, Uint32 trans_size, Uint8 page_size)
* @param  pDst  Destination address pointer  
* @param  nPpn  Physical start page number  
* @param  trans_size  number of transfer page 
* @param  page_size  1:4KB,0:2KB  
* @return nDMA_OK(correction success),nDMA_ECC_UNCORRECTABLE
*
* @author Geunjae Yu (DMC)
* @note   trans_size is real read page number(1:1page, 2:2page .. )
*/
int nDMA_writedata(u32 *pDst, u32 nPpn, u32 trans_size, u8 page_size)
{
	int		ret;
	u32		nDma_state;

	rNDMA_NFCBaseAddr = __NFCON_BASE;
	
	nDMA_SetConfig(pDst, nPpn, trans_size-1, page_size);
	nDMA_Control(NDMA_CTRL_START);

	nDma_state = nDMA_GetStatus();
	while((nDma_state & STATE_TRANS_COMPLETE) != STATE_TRANS_COMPLETE)
	{
		if((nDma_state & STATE_ECC_ERROR) == STATE_ECC_ERROR)
		{
			uart_puts("ecc error\n");
			ret = nDMA_ERR_Correct(nDma_state);
			if(ret == NDMA_ECC_UNCORRECTABLE)
			{
				uart_puts("uncorerectablae\n");
				nDMA_Control(NDMA_CTRL_INTCLR);
				nDMA_Control(NDMA_CTRL_STOP);
				return ret;
			}
			nDMA_Control(NDMA_CTRL_INTCLR);
			nDMA_Control(NDMA_CTRL_RESTART);
		}
		nDma_state = nDMA_GetStatus();
	}

	ret = NDMA_OK;
	nDMA_Control(NDMA_CTRL_INTCLR);
	nDMA_Control(NDMA_CTRL_STOP);

	return ret;
}

#if defined (CONFIG_PNLBL) || (CONFIG_DNLOADER)
extern unsigned int Get_Nand_NumOfTotBlks(void);

static int
Is_BadBlk(unsigned int nPbn)
{
	int i, ret = 0;
	unsigned int NumBBlk = ImgInfo[WINFO_NUM_BBLK];

	for (i=0; i<NumBBlk; i++) {
		if (nPbn == ImgInfo[WINFO_BADLIST+i])
			break;
	}
	if (i < NumBBlk)
		ret = 1;	
	else 
		ret = 0;

	return ret;	
}

unsigned int
Find_GoodBlks(unsigned int nStartPbn, unsigned int nBlks, unsigned int *nNewPbn)
{
	unsigned int nPbn;
	unsigned nTotBlks = Get_Nand_NumOfTotBlks();
	
	for ( nPbn = 0; (nStartPbn+nPbn) < nTotBlks; nPbn++ ) {
		if (!Is_BadBlk(nStartPbn+nPbn))
			break;
	}

	*nNewPbn = nStartPbn + nPbn;
	for ( nPbn = 0 ; (nPbn < nBlks) && ((*nNewPbn+nPbn) < nTotBlks); nPbn++ ) {
		if (Is_BadBlk(*nNewPbn+nPbn))
			break;
	}
	
	return nPbn;
}
#endif

unsigned int flag_nDMA_state = 0;		/* 0 = stopped. 1 = started */

#if defined (CONFIG_PNLBL)
u32 *g_pDst;
unsigned int g_nPpn, g_tot_trans_size, g_new_trans_size, g_page_size;
unsigned int g_NumOfPgsPerBlk;
extern unsigned int Get_Nand_PagPerBlk(void);
extern unsigned int Get_Nand_PagSize(void);
extern unsigned int GetPageSize(void);

static void
nDMA_ISR(void *data)
{
	u32 nDma_state;
	unsigned int ret;

	nDma_state = nDMA_GetStatus();
	if (nDma_state & STATE_TRANS_COMPLETE) {
		unsigned int nPbn, nNewPbn, nBlks, nNewBlks;
		nDMA_Control(NDMA_CTRL_INTCLR);
		nDMA_Control(NDMA_CTRL_STOP);
		//uart_puts("NAND DMA completed!\n");

		flag_nDMA_state = 0;

		g_pDst += (g_new_trans_size*Get_Nand_PagSize())/sizeof(*g_pDst);
		g_nPpn += g_new_trans_size;
		g_tot_trans_size -= g_new_trans_size;
		if (!g_tot_trans_size) {
			//uart_puts("Total NAND DMA completed.\n");
			flag_nDMA_complete = 1;
			return;
		}

		nPbn = g_nPpn/g_NumOfPgsPerBlk;
		nBlks = (g_tot_trans_size+g_NumOfPgsPerBlk-1)/g_NumOfPgsPerBlk;
		nNewBlks = Find_GoodBlks(nPbn, nBlks, &nNewPbn);
		if (!nNewBlks) {
			uart_puts("Not enough nand blocks...\n");
			uart_puts("Need more blocks:");
			uart_put_int(nBlks);	
			flag_nDMA_complete = 3;
			return;
		}

		g_pDst += (nNewPbn - nPbn)*g_NumOfPgsPerBlk*Get_Nand_PagSize()/sizeof(*g_pDst);
		g_nPpn += (nNewPbn - nPbn)*g_NumOfPgsPerBlk;
		g_new_trans_size = (nNewBlks == nBlks) ? g_tot_trans_size : (nNewBlks*g_NumOfPgsPerBlk);

#if 0
		uart_puts("g_nPpn=");
		uart_put_int(g_nPpn);
		uart_puts(", g_new_trans_size=");
		uart_put_int(g_new_trans_size);
		uart_puts("\n");
#endif

		flag_nDMA_state = 1;

		nDMA_SetConfig(g_pDst, g_nPpn, g_new_trans_size-1, g_page_size);
		nDMA_Control(NDMA_CTRL_START);
	}
	else if (nDma_state & STATE_ECC_ERROR) {
		uart_puts("ECC error in DMA transfer!\n");
		ret = nDMA_ERR_Correct(nDma_state);
		if(ret == NDMA_ECC_UNCORRECTABLE)
		{
			uart_puts("ECC error is uncorrectable!\n");
			nDMA_Control(NDMA_CTRL_INTCLR);
			nDMA_Control(NDMA_CTRL_STOP);
			flag_nDMA_complete = 2;
			return;
		}
		//uart_puts("ECC error is corrected\n");
		nDMA_Control(NDMA_CTRL_INTCLR);
		nDMA_Control(NDMA_CTRL_RESTART);
	}
}

void
nDMA_InitIntr()
{
	set_ISR(INTLEVEL_NDMA, nDMA_ISR, 0);
	enable_IRQ(INTLEVEL_NDMA);
}

void
nDMA_ResetIntr()
{
	set_ISR(INTLEVEL_NDMA, 0, 0);
	disable_IRQ(INTLEVEL_NDMA);
}

/* 
    int nDMA_readdata_start(u32 *pDst, u32 nPpn, u32 trans_size, u8 page_size)

	pDst : Destination buffer address.
	nPpn : Physical page number.
	trans_size : The number of pages to tarnsfer.
	page_size : page size.
*/
int 
nDMA_readdata_start(u32 *pDst, u32 nPpn, u32 trans_size, u8 page_size)
{
	int		ret;
	unsigned int nPbn, nPbr, nNewPbn, nBlks, nNewBlks;


	g_pDst = pDst;
	g_nPpn = nPpn;
	g_tot_trans_size = trans_size;
	g_page_size = page_size;

	g_NumOfPgsPerBlk = Get_Nand_PagPerBlk();
	flag_nDMA_complete = 0;
	if (!g_tot_trans_size) {
		uart_puts("No NAND DNA!(trans_size = 0)\n");
		flag_nDMA_complete = 1;
		goto out;
	}

	nPbn = g_nPpn/g_NumOfPgsPerBlk;
	nPbr = g_nPpn%g_NumOfPgsPerBlk;
	nBlks = (g_tot_trans_size+g_NumOfPgsPerBlk-1-nPbr)/g_NumOfPgsPerBlk + (nPbr ? 1 : 0);
	nNewBlks = Find_GoodBlks(nPbn, nBlks, &nNewPbn);
	if (!nNewBlks) {
		uart_puts("Not enough nand blocks...\n");
		uart_puts("Need more blocks:");
		uart_put_int(nBlks);	
		flag_nDMA_complete = 3;
		goto out;
	}

	g_pDst += (nNewPbn - nPbn)*g_NumOfPgsPerBlk*Get_Nand_PagSize()/sizeof(*g_pDst);
	g_nPpn += (nNewPbn - nPbn)*g_NumOfPgsPerBlk;
	g_new_trans_size = (nNewBlks == nBlks) ? g_tot_trans_size : (nNewBlks*g_NumOfPgsPerBlk - nPbr);

#if 0
	uart_puts("g_nPpn=");
	uart_put_int(g_nPpn);
	uart_puts(", g_new_trans_size=");
	uart_put_int(g_new_trans_size);
	uart_puts("\n");
#endif

	flag_nDMA_state = 1;

	nDMA_SetConfig(g_pDst, g_nPpn, g_new_trans_size - 1, g_page_size);
	nDMA_Control(NDMA_CTRL_START);

out:
	ret = NDMA_OK;

	return ret;
}

int
nDMA_readdata_wait(void)
{
	int ret = NDMA_OK;

	while (!flag_nDMA_complete)
		;

	if (flag_nDMA_complete == 1)
		ret = NDMA_OK;
	else if (flag_nDMA_complete == 2)
		ret = NDMA_ECC_UNCORRECTABLE;
	else if (flag_nDMA_complete == 3) {
		ret = NDMA_FAIL;
	}

	return ret;
}

/* for compiler optimization of local variables */
#define save_local_var() ({	\
	__s_nand_pgn = nand_pgn;	\
})

#define restore_local_var()	({	\
	nand_pgn = __s_nand_pgn;	\
})

extern int g_nBadBlks;

/* page size of pgn is 4096 */
int
nDMA_wait_page(UINT32 pgn)
{
	UINT32 nand_pgn;
	static UINT32 __s_nand_pgn;

	CHECK_BRANCH {
	CHECK_START_CASE();
	CHECK_CASE(15);
	default:
		printf("invalid check point!(%d)\n", GET_CUR_CHK_PNT());
		return CR_INVALID_CHK_PNT;
	}

	nand_pgn = (NAND_SS_BASE_BLK+g_nBadBlks) * Get_Nand_PagPerBlk() + (pgn<<1) + 1;
	while (flag_nDMA_state ? (rNDMA_RowAddr <= nand_pgn + 1) : (g_nPpn <= nand_pgn)) {
		if (flag_nDMA_complete > 1)
			return NDMA_FAIL;
		CHECK(15);
	}
	return NDMA_OK;
}
#endif

