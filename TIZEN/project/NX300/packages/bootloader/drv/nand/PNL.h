/*****************************************************************************/
/*                                                                           */
/* PROJECT : XSR_1.6.1p2_b098                                                             */
/* MODULE  : LLD                                                             */
/* NAME    : PNL LLD Header                                                  */
/* FILE    : PNL.h                                                           */
/* PURPOSE : PNL External Function Prototype Definition                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/*        COPYRIGHT 2003-2008, SAMSUNG ELECTRONICS CO., LTD.                 */
/*                      ALL RIGHTS RESERVED                                  */
/*                                                                           */
/*   Permission is hereby granted to licenses of Samsung Electronics         */
/*   Co., Ltd. products to use or abstract this computer program only in     */
/*   accordance with the terms of the NAND FLASH MEMORY SOFTWARE LICENSE     */
/*   AGREEMENT for the sole purpose of implementing a product based on       */
/*   Samsung Electronics Co., Ltd. products. No other rights to reproduce,   */
/*   use, or disseminate this computer program, whether in part or in whole, */
/*   are granted.                                                            */
/*                                                                           */
/*   Samsung Electronics Co., Ltd. makes no representation or warranties     */
/*   with respect to the performance of this computer program, and           */
/*   specifically disclaims any responsibility for any damages,              */
/*   special or consequential, connected with the use of this program.       */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*                                                                           */
/* REVISION HISTORY                                                          */
/*                                                                           */
/* - 29/AUG/2003 [SeWook Na] : first writing                                 */
/* - 01/OCT/2003 [SeWook Na] : reorganization                                */
/* - 13/FEB/2007 [Younwon Park] : reoranize to support v1.6                  */
/*                                                                           */
/*****************************************************************************/
#ifndef _PNL_H_
#define _PNL_H_


/*****************************************************************************/
/* PNL External Function Prototype Definition                                */
/*****************************************************************************/

//#include "LLD.h"

void PNL_Init(void);
int PNL_Open(void);   

int PNL_ChkInitBadBlk(unsigned int nPbn);
int nand_Read(unsigned int nPPN,  unsigned int nNumOfScts,
         unsigned char* pMBuf, unsigned char* pSBuf, unsigned int nFlag);

void init_nand_controller(void);
int CopyImage_PNL2DDR(unsigned int nPbn, unsigned int nPage, unsigned int Tg_baddr, unsigned int nFlag );

unsigned short nand_Get_numCS(unsigned int nPpn);
unsigned short nand_Get_numCS_block(unsigned int nPbn);
void nand_Set_nCS(unsigned short nCS);

int 		 nand_EraseBlocks(unsigned int block, unsigned int numblock);
#ifdef CONFIG_DNLOADER
unsigned int nand_ChkInitialBadBlk(void);
unsigned int GetBadBlock(int iIndex);
int 		 nand_Program(unsigned int nPPN,  unsigned int nNumOfScts, unsigned char *pMBuf, unsigned char *pSBuf, unsigned int nFlag);
int 		 CopyImage2PNL(char *filename, unsigned int Ppn);
int 		 CopyImage2DDR(char *filename, unsigned int uiStartAddress, unsigned int uiSize);

#endif



void loader(unsigned int start_blk, unsigned int nPage, unsigned int dst_adr );
int nand_getImgInfo(unsigned int *buffer);
int nand_setImgInfo(unsigned int *buffer, unsigned int len);
unsigned int Get_Nand_PagPerBlk(void);
unsigned int Get_Nand_SctPerPag(void);
unsigned int Get_Nand_SctPerBlk(void);
unsigned int Get_SftSctperPage(void);


/*============================================================================
 *  Firmware upgrade information 
 *  (Refer to fw_upgrade_config.h in firmware-upgrade package)
=============================================================================*/

typedef struct fw_upgrade_info_s
{
	char mode[20]; // FW_UPGRADE_MODE_ID
} __attribute__((packed)) fw_upgrade_info_t;

#define FW_UPGRADE_INFO_PAGE_NO     (62)
#define FW_UPGRADE_INFO_RAW_SIZE    (512)
#define FW_UPGRADE_MODE_ID          "SLP_FW_UPRADE"

int nand_getFwUpgradeInfo();
int nand_IsFwUpgradeMode();


#if defined (CONFIG_PNLBL)
int loader_start(UINT32 nPbn, UINT32 nBlks, UINT32 Tg_baddr);
int loader_wait(void);
int CopyFwfsImage2DDR(char *filename, unsigned int uiStartAddress, unsigned int uiSize); 
#endif

extern UINT16 nand_GetNumPgsPerBLK(void);

#endif /* _PNL_H_ */
