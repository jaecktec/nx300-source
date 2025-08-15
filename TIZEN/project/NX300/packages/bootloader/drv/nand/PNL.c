/*****************************************************************************/
/*                                                                           */
/* PROJECT : XSR_1.6.1p2_b098                                                             */
/* MODULE  : LLD                                                             */
/* NAME    : PNL Low-level device driver                                     */
/* FILE    : PNL.cpp                                                         */
/* PURPOSE : PNL LLD implementation                                          */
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
/* - 24/SEP/2003 [SeWook Na] : Add cache read and previous op check code     */
/* - 06/OCT/2003 [SeWook Na] : reorganization                                */
/* - 25/NOV/2003 [SeWook Na] : DeferChk operation implementation             */
/* - 11/DEC/2003 [SeWook Na] : Add PNL_IOCtrl() function                     */
/* - 18/DEC/2003 [SeWook Na] : Add XDZ_ERRMSGOUT(PNL_ERR_PRINT                             */
/* - 07/JAN/2004 [SeWook Na] : Add X8 Device Operation                       */
/* - 02/FEB/2004 [SeWook Na] : Modify a CopyBack Function                    */
/* - 11/FEB/2004 [SeWook Na] : Add Assmble Code                              */
/* - 10/MAR/2004 [SeWook Na] : Modify Code for Performance incrementation    */
/* - 28/JUN/2004 [SeWook Na] : Add PNL_MRead, PNL_MWrite functions           */
/* - 30/JUN/2004 [SeWook Na] : Add Byte Aligne Code                          */
/* - 07/SEP/2004 [SeWook Na] : Add PNL_EraseVerify, PNL_MErase functions     */
/*                             but device is not supported.                  */
/* - 15/NOV/2004 [SeWook Na] : Support Async mode                            */
/* - 13-MAY-2005 [SeWook Na] : Reorganize for XSR1.4                         */
/* - 20-NOV/2005 [Younwon Park] : Reorganize for XSR1.5                      */
/* - 15-JUN/2006 [Younwon Park] : Modify a Erase Address for next generation */
/*                                device                                     */
/* - 16-JUN/2006 [WooYoung Yang] : Add 4,8Gb PNLSpec Information             */
/* - 13-FEB/2007 [Younwon Park] : reorganize to support v1.6                 */
/*****************************************************************************/

#include "typedef.h"
#include "PNL.h"
#include "D4_RegAddr.h"
#include "nfc.h"
#include "board_primitive_api.h"
#include "romfs.h"
#include "tff.h"
#include "memory.h"
#include "params.h"

#include "string_utils.h"

/*****************************************************************************/
/* PNL Internal Data Structure                                               */
/*****************************************************************************/

#define FIRMWARE_META_HEADER_SIZE	64	 // sc.jun

/*****************************************************************************/
/* Function Redirection                                                      */
/*****************************************************************************/
#if 0
#define MALLOC(x)			malloc(x)
#define FREE(x)				free(x)
#define MEMSET(x,y,z)			memset(x,y,z)
#define MEMCPY(x,y,z)			memcpy(x,y,z)
#endif
/*****************************************************************************/
/* PNL Operation Flag Code                                                  */
/*****************************************************************************/
#define PNL_FLAG_ASYNC_OP		1<<0//LLD_FLAG_ASYNC_OP   
#define PNL_FLAG_SYNC_OP		1<<1//LLD_FLAG_SYNC_OP    
             
#define PNL_FLAG_ECC_ON			1<<2//LLD_FLAG_ECC_ON
#define PNL_FLAG_ECC_OFF		1<<3//LLD_FLAG_ECC_OFF

//#define PNL_FLAG_TWOPLANE_WRITE_OP	LLD_FLAG_TWOPLANE_WRITE_OP

#define PNL_FLAG_READ_AHEAD		1<<9//LLD_FLAG_READ_AHEAD
#define PNL_FLAG_LOAD_SAM		1<<7//LLD_FLAG_LOAD_SAM

//#define PNL_FLAG_TWOPLANE_READ_AHEAD LLD_FLAG_TWOPLANE_READ_AHEAD
/*****************************************************************************/
/* Local Definition                                                          */
/*****************************************************************************/
#define PNL_SPARE_SIZE			16
#define PNL_SPARE_SIZE16		8
#define PNL_MAIN_SIZE			512
#define PNL_MAIN_SIZE16			256
#define BYTE_ALIGNE_SIZE		16
#define PARKING_LOT			0xFFFFFFFF
//#define MAX_DEVICES			8
#define MAX_DEVICES			1
#define PNL_SIZE_4CYCLE			(2048 * 32)

#define BW_X08				0//LLD_BW_X08
#define BW_X16				1//LLD_BW_X16
#define BW_X32				2//LLD_BW_X32

/* Multiple Erase support or not */
#define ME_OK				1//TRUE32
#define ME_NO				0//FALSE32

#define FALSE32				0//(UINT32)0
#define TRUE32				1//(UINT32)1


#define FINISH_OP			0x01
#define BEGIN_DCOP			0x02
#define BEGIN_CREAD			0x04

#define	PNL_4CYCLES			0
#define	PNL_5CYCLES			1

#define PNL_BUSYWAIT_TIME_OUT		10000000
#define MASK_PAGES_PER_SUPERBLK		0x7F
#define PAGE_DEPTH_2KB			1
#define PAGE_DEPTH_4KB			2
#define PLANE0				0
#define PLANE1				1

/* Check ECC */
#define ECC_MAIN_2BIT_ERR_L		(0x0008)
#define ECC_MAIN_2BIT_ERR_H		(0x0004)
/*****************************************************************************/
/* PNL Local Error Code                                                      */
/*****************************************************************************/

/*
#define FLASH_SUCCESS			LLD_SUCCESS 
#define FLASH_INIT_GOODBLOCK		LLD_INIT_GOODBLOCK
#define FLASH_INIT_BADBLOCK		LLD_INIT_BADBLOCK 
#define PNL_IOC_NOT_SUPPORT		LLD_IOC_NOT_SUPPORT

#define PNL_READ_DISTURBANCE		LLD_READ_DISTURBANCE
#define PNL_READ_DISTURBANCE_EVENBLK	LLD_READ_DISTURBANCE_EVENBLK
#define PNL_READ_DISTURBANCE_ODDBLK	LLD_READ_DISTURBANCE_ODDBLK
#define PNL_READ_DISTURBANCE_BOTHBLK	LLD_READ_DISTURBANCE_BOTHBLK

#define PNL_ERASE_ERROR			LLD_ERASE_ERROR  
#define PNL_MERASE_ERROR		LLD_MERASE_ERROR    
#define PNL_READ_ERROR			LLD_READ_ERROR 

#define PNL_PREV_OP_RESULT		LLD_PREV_OP_RESULT   

#define FLASH_WRITE_ERROR		LLD_WRITE_ERROR

#define PNL_CRITICAL_ERROR		LLD_CRITICAL_ERROR   
#define PNL_WR_PROTECT_ERROR		LLD_WR_PROTECT_ERROR 
#define PNL_ILLEGAL_ACCESS		LLD_ILLEGAL_ACCESS   

#define PNL_INIT_FAILURE		LLD_INIT_FAILURE     
#define FLASH_OPEN_FAILURE		LLD_OPEN_FAILURE     
#define PNL_CLOSE_FAILURE		LLD_CLOSE_FAILURE    
*/

               
/*****************************************************************************/
/* PNL I/O Control                                                           */
/*****************************************************************************/
#define rNFCONBASE 		__NFCON_BASE
#define DATA_REG_OFFSET		0x10
#define CMD_REG_OFFSET		0x08
#define ADDR_REG_OFFSET		0x0C

#define NAND_BASE(x)		(x)

#define rNFDATAPtr(x)		(NAND_BASE(x) + DATA_REG_OFFSET)

#define rNFDATA(x)		*(volatile unsigned char*) (NAND_BASE(x) + DATA_REG_OFFSET)
#define rNFCMD(x)		*(volatile unsigned char*) (NAND_BASE(x) + CMD_REG_OFFSET)
#define rNFADDR(x)		*(volatile unsigned char*) (NAND_BASE(x) + ADDR_REG_OFFSET)

#define NF_CMD(x, cmd)		{rNFCMD(x) = (cmd);}
#define NF_ADDR(x, addr)	{rNFADDR(x) = (addr);}
#define NF_RDDATA(x)		(rNFDATA(x))
#define NF_WRDATA(x, data)	{rNFDATA(x) = (data);}


#define NF_WAITRB(x)							\
	{   INT32 nWaitingTimeOut = PNL_BUSYWAIT_TIME_OUT;		\
		NF_CMD(x, CMD_READ_STATUS);				\
		while (!(NF_RDDATA(x) & 0x40))				\
		{							\
			if (--nWaitingTimeOut == 0)			\
			{						\
				return (FLASH_ILLEGAL_ACCESS);		\
			}						\
		}							\
	}

#define min(a,b) (((a)<(b))?(a):(b))

/*****************************************************************************/
/* PNL Command Set                                                           */
/*****************************************************************************/
#define CMD_READ                            0x00
#define CMD_READ_CONFIRM                    0x30
#define CMD_READ_FOR_COPY_BACK              0x35
#define CMD_READ_ID                         0x90
#define CMD_RESET                           0xFF
#define CMD_PAGE_PROGRAM                    0x80
#define CMD_PAGE_PROGRAM_CONFIRM            0x10
#define CMD_TWOPLANE_PAGE_PROGRAM           0x81
#define CMD_TWOPLANE_PAGE_PROGRAM_CONFIRM   0x11
#define CMD_BLOCK_ERASE                     0x60
#define CMD_BLOCK_ERASE_CONFIRM             0xD0
#define CMD_RANDOM_DATA_INPUT               0x85
#define CMD_RANDOM_DATA_OUTPUT              0x05
#define CMD_RANDOM_DATA_OUTPUT_CONFIRM      0xE0
#define CMD_READ_STATUS                     0x70

/*****************************************************************************/
/* PNL Internal Data Structure Definition                                    */
/*****************************************************************************/
typedef struct
{
    unsigned short	nMID;			/* Manufacturer ID 		*/
    unsigned short	nDID;			/* Device ID			*/

    unsigned int	nNumOfBlks;		/* Number of Blocks		*/
    unsigned int	nBlksInRsv;		/* The Number of Blocks
						in Reservior for Bad Blocks	*/
    unsigned char	nBadPos;		/* BadBlock Information Poisition*/
    unsigned char	nLsnPos;		/* LSN Position			*/
    unsigned char	nECCPos;		/* ECC Position			*/
    unsigned char	nBWidth;		/* Nand Organization X8 or X16	*/
    unsigned char	n5CycleDev;		/* if 5 cycle device, this is 1
						otherwise, this is 0		*/
    unsigned int	bMultiBlkErase;		/* Multiple Erase Flag		*/
    unsigned int	bTwoPlaneProgram;	/* Two plane program flag	*/

} PNLSpec;

typedef struct
{
    unsigned int	BaseAddr;
    unsigned int	bOpen;
    unsigned int	bOTP;
    unsigned int	bDDP;
    unsigned int	nUserOTPSctsInDev;
    unsigned int	nSctsPerPage;
    unsigned int	nPagePerBlock;
    unsigned int	nEccPol;
    unsigned char 	nNumCS;
    unsigned char	nSftSctsPerPage;
    PNLSpec*		pstDevSpec;
#if defined (SYNC_MODE_INTERRUPT_DRIVEN)
    unsigned int	nEvent;			/* conditional variable		*/
#endif
} LLDDev;

typedef struct
{
    unsigned int	nNumOfBlks;
    unsigned int	nBlksInRsv;
    unsigned int	nEccPol;
    unsigned char	nSftSctsPerPage;
    unsigned char 	nMskSctsPerPage;
} PNLInfo;


/*****************************************************************************/
/* PNL Operation Config                                                      */
/*****************************************************************************/
#undef  _STRICT_CHK_      /* User Can Modify it    */

#define __USE_NAND_DMA__

/*****************************************************************************/
/* PNL Internal Variables                                                    */
/*****************************************************************************/

static LLDDev		astPNLDev;
static PNLInfo		astPNLInfo;
static PNLSpec		astNandSpec[] = {
    /************************************************************************************************/
    /* nMID, nDID,                                                                                  */
    /*            nNumOfBlks                                                                        */
    /*                      nBlksInRsv                                                              */ 
    /*                          nBadPos                                                             */
    /*                             nLsnPos                                                          */
    /*                                nECCPos                                                       */
    /*                                   nBWidth                                                    */
    /*                                          n5CycleDev                                          */
    /*                                                       bMultiBlkErase                         */
    /*                                                               bTwoPlaneProgram               */
    /************************************************************************************************/
    /* 32Gb (4KB page depth) */
    { 0xEC, 0xD7, 8192,    160, 0, 2, 8, BW_X08, PNL_5CYCLES, ME_NO,  TRUE32},

    /* 16Gb (4KB page depth) */
    { 0xEC, 0xD5, 8192,    160, 0, 2, 8, BW_X08, PNL_5CYCLES, ME_NO,  TRUE32},

    /* 8Gb */
    { 0xEC, 0xD3, 8192,    160, 0, 2, 8, BW_X08, PNL_5CYCLES, ME_NO,  TRUE32},

    /* 4Gb */
    { 0xEC, 0xDC, 4096,     80, 0, 2, 8, BW_X08, PNL_5CYCLES, ME_NO,  TRUE32},

    /* 2Gb */
    { 0xEC, 0xDA, 2048,     40, 0, 2, 8, BW_X08, PNL_5CYCLES, ME_NO, FALSE32},

    /* 1G */
    { 0xEC, 0xF1, 1024,     20, 0, 2, 8, BW_X08, PNL_4CYCLES, ME_NO, FALSE32},

    /* 1G */
    { 0xEC, 0xA1, 1024,     20, 0, 2, 8, BW_X08, PNL_4CYCLES, ME_NO, FALSE32},

    /* Micron 4Gb */
    { 0x2C, 0xDC, 4096,     80, 0, 2, 8, BW_X08, PNL_5CYCLES, ME_NO,  TRUE32},

    { 0x00, 0x00,    0,      0, 0, 0, 0,      0,           0,     0,       0}
};


/*****************************************************************************/
/* PNL Macros                                                                */
/*****************************************************************************/



/* ECC Policy Selection */
#define NO_ECC			0	/* No ECC or ECC execution by 
						another type of ECC mechanism */
#define SW_ECC			1	/* ECC execution by XSR Software 
						(based on Hamming code)       */
#define HW_ECC			2	/* ECC execution by HW     
						(based on Hamming code)       */
                                               

#define DEV_BASE		(astPNLDev.BaseAddr)
#define GET_NUMOFBLKS		(astPNLDev.pstDevSpec->nNumOfBlks)
#define GET_NUMOFPGSPERBLK	(astPNLDev.nPagePerBlock)
#define GET_NUMOFSCTSPERPG	(astPNLDev.nSctsPerPage)
#define GET_NUMOFSCTSPERBLK	(GET_NUMOFPGSPERBLK * GET_NUMOFSCTSPERPG)
#define GET_DEVBW		(astPNLDev.pstDevSpec->nBWidth)

#define MAKE_PSN(nPbn, nSpn) \
 	(nPbn * GET_NUMOFSCTSPERBLK + ((MASK_PAGES_PER_SUPERBLK & nSpn) >> 1) * GET_NUMOFSCTSPERPG)

#define	SET_ADDR(nBAddr, nPpn, nOffset, nCycles){			\
	NF_ADDR(nBAddr, ((nOffset)     )  & (UINT16)0x00ff);		\
	NF_ADDR(nBAddr, ((nOffset) >> 8)  & (UINT16)0x00ff);		\
	NF_ADDR(nBAddr, ((nPpn)        )  & (UINT16)0x00ff);		\
	NF_ADDR(nBAddr, ((nPpn)    >> 8)  & (UINT16)0x00ff);		\
	if (nCycles == PNL_5CYCLES)					\
		NF_ADDR(nBAddr, ((nPpn) >> 16) & (UINT16)0x00ff);	\
}

#define PNL_MAINPAGE_SIZE 	PNL_MAIN_SIZE * GET_NUMOFSCTSPERPG
#define PNL_MAINPAGE_SIZE16	PNL_MAIN_SIZE16 * GET_NUMOFSCTSPERPG
#define PNL_SPAREPAGE_SIZE	PNL_SPARE_SIZE * GET_NUMOFSCTSPERPG
#define PNL_SPAREPAGE_SIZE16	PNL_SPARE_SIZE16 * GET_NUMOFSCTSPERPG

/*****************************************************************************/
/* PNL  Local Function Definition                                            */
/*****************************************************************************/

/*****************************************************************************/
/* PNL  Global Variables                                                     */
/*****************************************************************************/

extern unsigned int ImgInfo[INFO_TBL_SIZE];		/* total 512byte..  refer to WINFO  */

//#if defined(CONFIG_DNLOADER) || (defined(CONFIG_FASTBOOT_TEST) && defined(CONFIG_PNLBL))
extern unsigned int FLASH_BadList[MAX_BADBLOCK];/* bad block list */
extern unsigned int FLASH_numBadBlk;
//#endif

static VOID
_Read128x32(unsigned char *pBuf, unsigned int nAddr)
{
    register UINT32  nCnt;
    volatile UINT32  *pTgt32, *pSrc32;

    pTgt32 = (volatile UINT32*)nAddr;
    pSrc32 = (volatile UINT32*)pBuf;

    for (nCnt = 128; nCnt >0; nCnt--)
        *pSrc32++ = *pTgt32;
}


static VOID
_Read2x32(unsigned char *pBuf, unsigned int nAddr)
{
    register UINT32  nCnt;
    volatile UINT32  *pTgt32, *pSrc32;

    pTgt32 = (volatile UINT32*)nAddr;
    pSrc32 = (volatile UINT32*)pBuf;

    for (nCnt = 0; nCnt < 2; nCnt++)
        *pSrc32++ = *pTgt32;
}


/*****************************************************************************/
/*                                                                           */
/* NAME                                                                      */
/*      _ReadID                                                              */
/* DESCRIPTION                                                               */
/*      This function reads ManufavturerID and DeviceID.                     */
/* PARAMETERS                                                                */
/*      pMID                                                                 */
/*          NAND Flash Manufacturer ID                                       */
/*          NOW, only detect SAMSUNG (0xEC)                                  */
/*      pDID                                                                 */
/*          NAND Flash device ID                                             */
/* RETURN VALUES                                                             */
/*      FLASH_OPEN_FAILURE                                                     */
/*          In case of ID Finding Failure                                    */
/*      FLASH_SUCCESS                                                          */
/*          Operation success                                                */
/* NOTES                                                                     */
/*                                                                           */
/*****************************************************************************/
int _ReadID(UINT8* pMID, UINT8* pDID)
{
    unsigned int  nCnt;
    unsigned int  nBAddr;
    int  nRet;
    unsigned char   n3rdcycle = 0;
    unsigned char   n4thcycle = 0;
    //unsigned char   n5thcycle = 0;
    unsigned char   tmpMID;

    nBAddr = DEV_BASE;

    //n4thcycle = 0;
    //n3rdcycle = 0;  

    NF_CMD(nBAddr, CMD_READ_ID);

    NF_ADDR(nBAddr, 0x00);

    /* tREA is necessary to Get a MID. */
    for (nCnt = 0; nCnt < 5; nCnt++)
    {
        *pMID = NF_RDDATA(nBAddr);
        if ((0xEC == *pMID)||(0x2C == *pMID))
            break;
    }

    *pDID = NF_RDDATA(nBAddr);
    
    n3rdcycle = NF_RDDATA(nBAddr);
    n4thcycle = NF_RDDATA(nBAddr);
    //n5thcycle = NF_RDDATA(nBAddr);

    if ((*pMID != (UINT8)0xEC)&&(*pMID != (UINT8)0x2C))
    {
        nRet = FLASH_OPEN_FAILURE;
    }
    else
    {
        nRet = FLASH_SUCCESS;
    }

    /* set internal chip number */
    astPNLDev.bDDP = ((1 << (n3rdcycle & 0x3)) == 2) ? TRUE32 : FALSE32;

    if ((n4thcycle & 0x3) == PAGE_DEPTH_2KB)
    {
        astPNLDev.nSctsPerPage = 4;
        astPNLInfo.nSftSctsPerPage = 2;
        astPNLInfo.nMskSctsPerPage = 3;
    }
    else if ((n4thcycle & 0x3) == PAGE_DEPTH_4KB)
    {
        astPNLDev.nSctsPerPage = 8;
        astPNLInfo.nSftSctsPerPage = 3;
        astPNLInfo.nMskSctsPerPage = 7;
    }
    else
    {
        nRet = FLASH_OPEN_FAILURE;
    }
    //astPNLDev.nPagePerBlock = (64<<((n4thcycle&0x30) >>4)) /(1<<(n4thcycle&0x03));
    astPNLDev.nPagePerBlock = (64<<((n4thcycle&0x30) >>4)) >> (n4thcycle&0x03);


    for(nCnt=0;nCnt<4;nCnt++)
    {
        nand_Set_nCS(nCnt);

        NF_CMD(nBAddr, CMD_READ_ID);
        NF_ADDR(nBAddr, 0x00);

        tmpMID = NF_RDDATA(nBAddr);
        if ((0xEC == tmpMID)||(0x2C == tmpMID)){
            astPNLDev.nNumCS = nCnt;
            //break;
        }
    }
    nand_Set_nCS(0);

    return (nRet);
}

INT32 PNL_Erase(UINT32 nPbn, UINT32 nFlag)
{
	UINT32     nBAddr;
	UINT32     nAddr = 0;
	UINT32     n5Cycles;
	PNLSpec*   pstDevSpec;

	pstDevSpec = astPNLDev.pstDevSpec;
	nBAddr     = DEV_BASE;
	n5Cycles   = pstDevSpec->n5CycleDev;

	if(GET_NUMOFPGSPERBLK == 64)
		nAddr = (nPbn << 6);
	else if(GET_NUMOFPGSPERBLK == 128)
		nAddr = (nPbn << 7);

	NF_CMD(nBAddr, CMD_BLOCK_ERASE);
	
	NF_ADDR(nBAddr, nAddr & 0xff);
	NF_ADDR(nBAddr, ((nAddr & 0xff00)  >> 8));
	if (n5Cycles == PNL_5CYCLES)
		NF_ADDR(nBAddr, ((nAddr & 0xff0000) >> 16));

	NF_CMD(nBAddr, CMD_BLOCK_ERASE_CONFIRM);

	NF_WAITRB(nBAddr);
	return FLASH_SUCCESS;
}


/*
block : Erase start block
numblock : number of erase blocks
*/
INT32 nand_EraseBlocks(UINT32 block, UINT32 numblock)
{
#if 0
	UINT32	nPbn;
	INT32 	ret;
	UINT8	badCnt = 0;

	//numCS = astPNLDev.nNumCS;

	//while(cnt <= numCS){
	//	
	//	nand_Set_nCS(cnt);
		for(nPbn=block; nPbn<numblock; nPbn++)
		{
			if(nPbn == FLASH_BadList[badCnt]) 
				badCnt++;
			ret = PNL_Erase((nPbn+badCnt), 0);
		}
	//	cnt++;
	//}
	//nand_Set_nCS(0);
#else
	UINT32 nPbn;
	INT32 	ret = 0;
	for(nPbn=block; nPbn<numblock; nPbn++)
	{
		ret = PNL_Erase((nPbn), 0);
	}
#endif
	return ret;
}

#if !defined (CONFIG_IPL)
static VOID _Read16x8(UINT8 *pBuf, UINT32 nAddr)
{
    register UINT32  nCnt;
    volatile UINT8  *pTgt08, *pSrc08;

    pTgt08 = (volatile UINT8*)nAddr;
    pSrc08 = (volatile UINT8*)pBuf;

    for (nCnt = 0; nCnt < 16; nCnt++)
        *pSrc08++ = *pTgt08;
}

static void _Write128x32(register UINT8 *pBuf, UINT32 nAddr)
{
    register UINT32 	nCnt;
    volatile UINT32 	*pTgt32, *pSrc32;

    pTgt32 = (volatile UINT32 *)nAddr;
    pSrc32 = (volatile UINT32 *)pBuf;

    for (nCnt = 128; nCnt >0; nCnt--)
        *pTgt32 = *pSrc32++;
}
static void _Write2x32(UINT8 *pBuf, UINT32 nAddr)
{
    register UINT32  nCnt;
    volatile UINT32  *pTgt32, *pSrc32;

    pTgt32 = (volatile UINT32*)nAddr;
    pSrc32 = (volatile UINT32*)pBuf;

    for (nCnt = 0; nCnt < 2; nCnt++)
        *pTgt32 = *pSrc32++;
}

/* 
     for badblock check 
     notice nPPN !!!!

*/
INT32 nand_SRead(UINT32 nPPN,  UINT32 nNumOfScts,
         UINT8* pMBuf, UINT8* pSBuf, UINT32 nFlag)
{
	UINT32      nMOffset;
	UINT32      nSOffset;
	UINT32      nPageNum;
	UINT8       n5Cycles;
	UINT32      nBAddr;
	INT32       nRet = FLASH_SUCCESS;

	nBAddr = __NFCON_BASE ; 
	n5Cycles = 1;
	nMOffset = 0;
	nSOffset = PNL_MAIN_SIZE*GET_NUMOFSCTSPERPG ;	
	nPageNum = nPPN; 		

	NF_CMD(nBAddr, CMD_READ);
	SET_ADDR(nBAddr, nPageNum, nMOffset, n5Cycles);
	NF_CMD(nBAddr, CMD_READ_CONFIRM);
	    
	NF_WAITRB(nBAddr);
	NF_CMD(nBAddr, CMD_READ);

	NF_CMD(nBAddr, CMD_RANDOM_DATA_OUTPUT);
	NF_ADDR(nBAddr, nSOffset & 0xff);
	NF_ADDR(nBAddr, (nSOffset >> 8) & 0xff);
	NF_CMD(nBAddr, CMD_RANDOM_DATA_OUTPUT_CONFIRM);
	_Read16x8(pSBuf, rNFDATAPtr(nBAddr));

	return nRet;
}

/*****************************************************************************/
/*                                                                           */
/* NAME                                                                      */
/*      PNL_ChkInitBadBlk                                                    */
/* DESCRIPTION                                                               */
/*      This function checks if the specified block is bad                   */
/* PARAMETERS                                                                */
/*      nPbn                                                                 */
/*          Physical Block Number                                            */
/* RETURN VALUES                                                             */
/*      PNS_WRITE_ERROR | PNS_PREV_OP_RESULT                                 */
/*          In case of Deferred Check Operation. Previous Write failure.     */
/*      PNS_ERASE_ERROR | PNS_PREV_OP_RESULT                                 */
/*          In case of Deferred Check Operation. Previous Erase failure.     */
/*      PNL_ILLEGAL_ACCESS                                                   */
/*          In case of Read Operation result                                 */
/*      FLASH_SUCCESS                                                          */
/*          In case of Read Operation result                                 */
/*      FLASH_INIT_BADBLOCK                                                    */
/*          If a bad block checked                                           */
/*      FLASH_INIT_GOODBLOCK                                                   */
/*          if a bad block does not checked                                  */
/* NOTES                                                                     */
/*                                                                           */
/*****************************************************************************/
INT32 PNL_ChkInitBadBlk(UINT32 nPbn)
{

    UINT8   aSBuf[PNL_SPARE_SIZE];
    UINT8   nBWidth;
    INT32   nRet;
    UINT32  nChkPgNum;
    UINT8	i;


    nBWidth  = astPNLDev.pstDevSpec->nBWidth;

    for (nChkPgNum = 0; nChkPgNum < 2; nChkPgNum++)
    { 
        for(i=0;i<16;i++) aSBuf[i] = 0;

        nRet = nand_SRead((UINT32)((GET_NUMOFPGSPERBLK*nPbn) + nChkPgNum * GET_NUMOFSCTSPERPG), 
                        (UINT32) 1, 
                        (UINT8*)NULL, 
                        (UINT8*)aSBuf,
                        (UINT32)PNL_FLAG_ECC_OFF);

        if (nRet == FLASH_SUCCESS)
        {
            if (nBWidth == BW_X16)
            {
                if ((0xFF != aSBuf[0]) && (0xFF != aSBuf[1]))
                {
                    return (FLASH_INIT_BADBLOCK);
                }
                else
                {
                    nRet = FLASH_INIT_GOODBLOCK;
                }
            }
            else
            {
                if (0xFF != aSBuf[0])
                {
                    return (FLASH_INIT_BADBLOCK);
                }
                else
                {
                    nRet = FLASH_INIT_GOODBLOCK;
                }
            }
        }
    }


    return (nRet);


}


UINT32 nand_ChkInitialBadBlk(void)
{
	UINT32 	nPbn = 0;
	UINT8	nCnt = 0;
	UINT32   bad_block_num = 0;
	UINT32   good_block_num = 0;
	UINT32	nNumOfBlks = astPNLDev.pstDevSpec->nNumOfBlks;
	
	for(nPbn = 0; nPbn < nNumOfBlks; nPbn++)
	{
		if(PNL_ChkInitBadBlk(nPbn) == FLASH_INIT_GOODBLOCK)
		{
			uart_putc('.');
			good_block_num++;
		}
		else
		{
			nand_EraseBlocks(nPbn,1);
			if(PNL_ChkInitBadBlk(nPbn) == FLASH_INIT_GOODBLOCK)
			{
				uart_putc('.');
				good_block_num++;
			}
			else
			{
				uart_putc('B');			
				FLASH_BadList[bad_block_num++] = nPbn;
			}
		}
		if(nCnt++ == 127)
		{
			uart_putc('\n');
			nCnt = 0;
		}
	}
	FLASH_numBadBlk = bad_block_num;

	return bad_block_num;

}

unsigned int GetBadBlock(int iIndex)
{
	return FLASH_BadList[iIndex];
}

UINT16 nand_GetNumPgsPerBLK(void)
{
	UINT16 ret;
	//ret = astPNLDev.nPagePerBlock;
	ret = GET_NUMOFPGSPERBLK;
	return ret;
}

UINT32 nand_GetBlkSize(void)
{
	UINT32 ret;
	ret = GET_NUMOFSCTSPERBLK*PNL_MAIN_SIZE;
	return ret;
}


/***********************************************************************************/
//  for image downloading 
//     4096byte(4sector)단위로 programming.. 
//     with HWECC control...
/***********************************************************************************/
INT32 nand_Program(UINT32 nPPN,  UINT32 nNumOfScts,
          UINT8 *pMBuf, UINT8 *pSBuf, UINT32 nFlag)
{
	UINT32 	nCnt;
	UINT32 	nMOffset;
	UINT32 	nSOffset;
	UINT32 	nBAddr;
	UINT8 	n5Cycles;
	PNLSpec*    pstDevSpec;

	volatile nand_ctrl_reg 	*pDrive;
	UINT32 	nfmecc0,nfmecc1;
	nand_page_s_info			spareInfo4K;
	nand_4sector_info_type		spareInfo2K;

	pDrive = (nand_ctrl_reg *)__NFCON_BASE;

	pstDevSpec  = astPNLDev.pstDevSpec;
	nBAddr      = DEV_BASE;
	n5Cycles    = pstDevSpec->n5CycleDev;

	nMOffset = 0;
	nSOffset = PNL_MAINPAGE_SIZE;


	pDrive->control |= (1<<20);		/* Encoding	direction		*/
	pDrive->control |= (1<<15);		/* Encoding interrupt enable		*/
	pDrive->control &= ~(1<<14);		/* Decoding interrupt disable		*/
	pDrive->control |=(1<<11);		/* Enable RnB Interrupt			*/
	pDrive->control |=(1<<12);		/* Enable Illegal Access Interrupt	*/
	pDrive->status |= (1<<6);		/* NF_CLEAR_RB();			*/

	/* Write Command Issue */
	NF_CMD(nBAddr, CMD_PAGE_PROGRAM);
	/* Page & Sector Address Set */
	SET_ADDR(nBAddr, nPPN, nMOffset, n5Cycles);


	for(nCnt=0;nCnt<nNumOfScts;nCnt++)
	{
		pDrive->control &= ~(1<<9); 		/* NAND_CON_MAIN_ECC_LOCK 		*/
		pDrive->control |= (1<<7);		/* NAND_CON_INIT_MAIN_ECC (start)	*/
		
		//pstDevSpec->Write512(pMBuf + (nCnt * PNL_MAIN_SIZE), rNFDATAPtr(nBAddr));
		_Write128x32(pMBuf + (nCnt * PNL_MAIN_SIZE), rNFDATAPtr(nBAddr));

		nfmecc0 = pDrive->ecc_status0;
		nfmecc1 = pDrive->ecc_status1;

		pDrive->control |= (1<<9); 		// NAND_CON_MAIN_ECC_LOCK; // NAND_ECC_LOCK(pDrive);

		while(!((pDrive->status) & (1<<9))) ;
		pDrive->status |= (1<<9);		// ECC Encode done bit clear
		
		if(nNumOfScts == 8){
			//spareInfo4K.sector_parity[nCnt] = ((UINT64)(nfmecc1))<<32 | (UINT64)nfmecc0;
			spareInfo4K.parity[nCnt].mecc0= nfmecc0;
			spareInfo4K.parity[nCnt].mecc1 = nfmecc1;
		}
		else{
			//spareInfo2K.sector_parity[nCnt] = ((UINT64)(nfmecc1))<<32 | (UINT64)nfmecc0;
			spareInfo2K.parity[nCnt].mecc0= nfmecc0;
			spareInfo2K.parity[nCnt].mecc1 = nfmecc1;
		}
	}

	if((astPNLInfo.nEccPol==HW_ECC)&&((nFlag&PNL_FLAG_ECC_ON)!=0))
	{
		//if(nNumOfScts == 8)
		//	pSBuf = (unsigned char *)&spareInfo4K;
		//else
		//	pSBuf = (unsigned char *)&spareInfo2K;

		/* Random input command issue */
		NF_CMD  (nBAddr, CMD_RANDOM_DATA_INPUT);
		/* Sector Address Set */
		NF_ADDR (nBAddr, (nSOffset + (nNumOfScts/2)*PNL_SPARE_SIZE )&0xff);
		NF_ADDR (nBAddr, ((nSOffset + (nNumOfScts/2)*PNL_SPARE_SIZE )>>8)&0xff);

		
		if(nNumOfScts == 8){
			for( nCnt = 0 ; nCnt < nNumOfScts ; nCnt++)
			{
				_Write2x32((unsigned char *)&spareInfo4K + (nNumOfScts/2)*PNL_SPARE_SIZE + nCnt*(NAND_MLC4_PARITY_SZ+1), rNFDATAPtr(nBAddr));
			}
		}
		else {
			for( nCnt = 0 ; nCnt < nNumOfScts ; nCnt++)
			{
				_Write2x32((unsigned char *)&spareInfo2K + (nNumOfScts/2)*PNL_SPARE_SIZE + nCnt*(NAND_MLC4_PARITY_SZ+1), rNFDATAPtr(nBAddr));
			}
		}
		
	}
	
	NF_CMD(nBAddr, CMD_PAGE_PROGRAM_CONFIRM);

#ifdef _DEBUG_MSG	// for test log
	Uart_Printf("%08x %08x, %08x %08x, %08x %08x, %08x %08x\n",
	spareInfo2K.parity[0].mecc0, spareInfo2K.parity[0].mecc1, spareInfo2K.parity[1].mecc0, spareInfo2K.parity[1].mecc1, 
	spareInfo2K.parity[2].mecc0, spareInfo2K.parity[2].mecc1, spareInfo2K.parity[3].mecc0, spareInfo2K.parity[3].mecc1 );
#endif

	return (FLASH_SUCCESS);
}

#if !(defined(CONFIG_FASTBOOT_TEST) && defined(CONFIG_PNLBL))
int CopyImage2PNL(char *filename, u32 Ppn)
{
	FIL 	fsrc;
	BYTE 	res = 0;
	
	INT32	ret = 0;
	UINT32 	i = 0,j = 0, br = 0;	
	UINT8 	pagPara = 0;	/* 2KB page:2, 4KB page:1  */
	UINT32 	numSctperPg = GET_NUMOFSCTSPERPG;

	UINT32	realPBN = 0;
	UINT32	realPPN = 0;
	UINT32	nSft = 0;
	char	archFileName[FNAME_MAX] = {0, };
	BYTE	arbBuff[4096] = {0, };
	UINT32  FLASH_BadCnt = 0;				/* current bad block count */
	while(*filename != '\0'){
		archFileName[i++] = *filename++;
	}

	if(GET_NUMOFPGSPERBLK == 64)
		nSft= 6;
	else if(GET_NUMOFPGSPERBLK == 128)
		nSft= 7;
	else
		nSft= 6;

	res = f_open(&fsrc, archFileName, FA_READ | FA_OPEN_EXISTING);
	if(res != FR_OK) {
		uart_puts("- File Open Error ");
		return FLASH_WRITE_ERROR;
	}
	
	/* FS_Buff[4096] -> 4KB -> 8sector ->1page */
	if(GET_NUMOFSCTSPERPG == 4) pagPara = 2;
	else 	pagPara = 1;
	
	for (i=0;;i++) {

		/* buffer initialize */
		for(j=0;j< (sizeof(arbBuff))/pagPara;j++) arbBuff[j] = 0xFF;

		/* read from file */
		res = f_read(&fsrc, arbBuff, (sizeof(arbBuff))/pagPara, &br);
		if (res || br == 0)
		{
			break;   // error or eof
		}


		realPBN = ((Ppn+i)>>nSft)+FLASH_BadCnt;

		/* 0번 블록은 항상 Bad가 아니니 비교하지 않도록 한다. 
		    Bad 가 없는 경우 0번을 Bad로 인식 함. -> 버그.. .
		*/
		if(FLASH_numBadBlk > 0)
		{
			while((realPBN > 0 )&&(realPBN == FLASH_BadList[FLASH_BadCnt]))
			{
#ifdef _DEBUG_MSG	// for test log
				Uart_Printf("Bad block skipped %d \n", realPBN);
#endif
				FLASH_BadCnt++;
				realPBN++;
			}
		}

		realPPN = (Ppn+i) + FLASH_BadCnt*GET_NUMOFPGSPERBLK;

		if((realPPN & (GET_NUMOFPGSPERBLK-1)) == 0) {
			PNL_Erase(realPBN, 0);
#ifdef _DEBUG_MSG	// for test log
			Uart_Printf("Erase block : %d  %d\n", realPPN>>nSft, realPBN);
#endif
		}

#ifdef _DEBUG_MSG	// for test log	
		Uart_Printf("Pg_Wr  PPn:%04d, RPn:%04d ::  ", Ppn+i, realPPN);
#endif		
		ret = nand_Program(realPPN, numSctperPg, (u8 *)arbBuff, (u8 *)NULL, PNL_FLAG_ECC_ON);
		if (ret != FLASH_SUCCESS)
		{
			break;   // error or Disk Full
		}

		if((i%0x40) == 0x0){
			uart_puts("    \b\b\b\b");
		} else if((i%0x40) == 0x10) {
			uart_puts(" .  \b\b\b\b");
		} else if((i%0x40) == 0x20) {
			uart_puts(" .. \b\b\b\b");
		} else if((i%0x40) == 0x30) {
			uart_puts(" ...\b\b\b\b");
		}
		
	}
	// Close all files
	f_close(&fsrc);

	return ret;

}

int CopyImage2DDR(char *filename, u32 uiStartAddress, u32 uiSize)
{
	FIL 	fsrc;
	BYTE 	res = 0;;
	char	pchfileName[FNAME_MAX] = { 0, };
	
	INT32	ret = 0;
	UINT32 	i = 0, br = 0;	
	UINT8 	pagPara = 0;	/* 2KB page:2, 4KB page:1  */
	UINT32	uiReadSize = 0;
	BYTE 	FS_Buff[4096] = {0, };
		
	//add \0 last of file name
	while(*filename != '\0'){
		pchfileName[i++] = *filename++;
	}
	
	res = f_open(&fsrc, pchfileName, FA_READ | FA_OPEN_EXISTING);
	if(res != FR_OK) {
//		Uart_Printf("- File Open Error %s\n", pchfileName);
		uart_puts("- File Open Error \n");
		return FLASH_WRITE_ERROR;
	}
	
	/* FS_Buff[4096] -> 4KB -> 8sector ->1page */
	if(GET_NUMOFSCTSPERPG == 4) pagPara = 2;
	else 	pagPara = 1;

	uiReadSize = (sizeof(FS_Buff))/pagPara;
		
	for (i=0; (uiReadSize * i) < uiSize; i++) 
	{
		/* read from file */
		res = f_read(&fsrc, FS_Buff, uiReadSize, &br);
		if (res || br == 0)
		{
			ret = -1;
			break;   // error or eof
		}
		if((i%0x40) == 0x0){
			uart_puts("    \b\b\b\b");
		} else if((i%0x40) == 0x10) {
			uart_puts(" .  \b\b\b\b");
		} else if((i%0x40) == 0x20) {
			uart_puts(" .. \b\b\b\b");
		} else if((i%0x40) == 0x30) {
			uart_puts(" ...\b\b\b\b");
		}
		memcpy((char *)(uiStartAddress +( uiReadSize * i)), FS_Buff, uiReadSize);
		
	}
	// Close all files
	f_close(&fsrc);

	return 0;

}
#endif

#endif

#if defined (CONFIG_PNLBL) | defined (CONFIG_DNLOADER)

#define	IPL_LOAD_BLOCK			0
#define	PNLBL_LOAD_BLOCK		1
#define	KER_LOAD_BLOCK			3

#define IPL_TARGET_ADDR			0x0
#define PNLBL_TARGET_ADDR		0x70200000
#define	KER_TARGET_ADDR			0xC0007FC0

int CopyImage2PNLFromMemory(char* pchfileName, u32 offset, u32 Ppn, u32 size)
{
	FIL		fsrc;
	INT32	ret = 0;
	UINT32 	i = 0, br = 0;	
	UINT8 	pagPara = 0;	/* 2KB page:2, 4KB page:1  */

	UINT32	realPBN = 0;
	UINT32	realPPN = 0;
	UINT32	nSft = 0;
	BYTE	arbBuff[4096] = {0, };
	UINT32  FLASH_BadCnt = 0;;				/* current bad block count */
	UINT32	read_size = 0;

    ret = f_open(&fsrc, pchfileName, FA_READ);
    if(ret != FR_OK) {
            uart_puts("- File Open Error \n");
            return FLASH_WRITE_ERROR;
    }
    f_lseek(&fsrc, offset);
	
	if(GET_NUMOFPGSPERBLK == 64)
		nSft= 6;
	else if(GET_NUMOFPGSPERBLK == 128)
		nSft= 7;
	else
		nSft= 6;

	/* FS_Buff[4096] -> 4KB -> 8sector ->1page */
	if(GET_NUMOFSCTSPERPG == 4) pagPara = 2;
	else 	pagPara = 1;

	read_size = PNL_MAINPAGE_SIZE;
	
	while(size) {
		if (size < PNL_MAINPAGE_SIZE) {
			read_size = size;
		}
			
		f_read(&fsrc, arbBuff, read_size, &br);
		size -= read_size;
		
		realPBN = ((Ppn+i)>>nSft)+FLASH_BadCnt;
		/* 0번 블록은 항상 Bad가 아니니 비교하지 않도록 한다. 
		    Bad 가 없는 경우 0번을 Bad로 인식 함. -> 버그.. .
		*/
		if(FLASH_numBadBlk > 0)
		{
			while((realPBN > 0 )&&(realPBN == FLASH_BadList[FLASH_BadCnt]))
			{
				uart_puts("Bad block skipped :");
				uart_put_int(realPBN);
				FLASH_BadCnt++;
				realPBN++;
			}
		}

		realPPN = (Ppn+i) + FLASH_BadCnt*GET_NUMOFPGSPERBLK;

		if((realPPN & (GET_NUMOFPGSPERBLK-1)) == 0) {
			if (realPBN != 0) {
				uart_puts("erase block: ");
				uart_put_int(realPBN);
				PNL_Erase(realPBN, 0);
			}
		}

#ifdef _DEBUG_MSG	// for test log	
		Uart_Printf("Pg_Wr  PPn:%04d, RPn:%04d ::  ", Ppn+i, realPPN);
#endif		
		ret = nand_Program(realPPN, GET_NUMOFSCTSPERPG, (u8 *)arbBuff, (u8 *)NULL, PNL_FLAG_ECC_ON);
		if (ret != FLASH_SUCCESS)
		{
			uart_puts("program error ppn: ");
			uart_put_int(realPPN);
			break;   // error or Disk Full
		}

		if((i%0x40) == 0x0){
			uart_puts("    \b\b\b\b");
		} else if((i%0x40) == 0x10) {
			uart_puts(" .  \b\b\b\b");
		} else if((i%0x40) == 0x20) {
			uart_puts(" .. \b\b\b\b");
		} else if((i%0x40) == 0x30) {
			uart_puts(" ...\b\b\b\b");
		}
		i++;
	}
	f_close(&fsrc);
	return ret;
}

#endif


/*
	sector size : 512B/16B
	sector / page : 8
	width : 8

	page 단위로 read한다. 
	nNumOfScts :8 -> nNumOfPags :1
	
*/
int nand_Read(unsigned int nPPN,  unsigned int nNumOfScts,
			unsigned char* pMBuf, unsigned char* pSBuf, unsigned int nFlag)
{
	unsigned int	nMOffset;
	unsigned int	nSOffset;
	unsigned int	nPageNum;
	unsigned char	n5Cycles;
	unsigned int	nBAddr;

	unsigned int 	nfeccerr0,nfeccerr1;
	int	i;
	int	nRet = FLASH_SUCCESS;

	volatile nand_ctrl_reg	*pDrive;
	pDrive = (nand_ctrl_reg *)__NFCON_BASE;     // #define __NFCON_BASE			(0x600A0000)

	nBAddr = __NFCON_BASE ; 		//DEV_BASE(nDev);
	n5Cycles = 1;					//pstDevSpec->n5CycleDev;
    
	nMOffset = 0;					//((nPSN  & astPNLInfo[nDev].nMskSctsPerPage) * PNL_MAIN_SIZE);
	nSOffset = PNL_MAIN_SIZE*nNumOfScts ;	//(((nPSN & astPNLInfo[nDev].nMskSctsPerPage) * PNL_SPARE_SIZE) + PNL_MAINPAGE_SIZE(nDev));
	nPageNum = nPPN;				//(nPSN >> 0x3);//(nPSN >> astPNLInfo[nDev].nSftSctsPerPage);

	for(i=0;i<nNumOfScts;i++)
	{
		NF_CMD(nBAddr, CMD_READ);
		SET_ADDR(nBAddr, nPageNum, (nMOffset+ PNL_MAIN_SIZE*i), n5Cycles);
		NF_CMD(nBAddr, CMD_READ_CONFIRM);
		    
		NF_WAITRB(nBAddr);
		NF_CMD(nBAddr, CMD_READ);

		NAND_RESET_ECC(pDrive);
		NAND_STATUS(pDrive) = NAND_STS_RNB_TRANS;
		NAND_ECC_UNLOCK(pDrive);
		
#if defined(__GDMA__MEMCPY__)
		writeDma_x32(pMBuf + (i * PNL_MAIN_SIZE), rNFDATAPtr(nBAddr), 128);
#else	
		_Read128x32(pMBuf + (i * PNL_MAIN_SIZE), rNFDATAPtr(nBAddr));
#endif
		
		NF_CMD(nBAddr, CMD_RANDOM_DATA_OUTPUT);
		NF_ADDR(nBAddr, (nSOffset+ PNL_SPARE_SIZE*(nNumOfScts/2) + (NAND_MLC4_PARITY_SZ+1)*i) & 0xff);
		NF_ADDR(nBAddr, ((nSOffset+PNL_SPARE_SIZE*(nNumOfScts/2) + (NAND_MLC4_PARITY_SZ+1)*i) >> 8) & 0xff);
		NF_CMD(nBAddr, CMD_RANDOM_DATA_OUTPUT_CONFIRM);
		_Read2x32(pSBuf, rNFDATAPtr(nBAddr));

		while((pDrive->status & 0x100) != 0x100){	}
		pDrive->control |= (NAND_CON_MAIN_ECC_LOCK);		//NAND_ECC_LOCK(pDrive);
		pDrive->status |= 0x100;	// ECC Decode done bit clear
		
		nfeccerr0 = NAND_ECC_ERR0(pDrive);
		nfeccerr1 = NAND_ECC_ERR1(pDrive);
		
		if(((nfeccerr0 >> 29) & 0x01) == 0x1){ 
			nRet  = FLASH_SUCCESS;
		}
		else if(((nfeccerr0 >> 26) & 0x7) == 0x0) {
			nRet = FLASH_SUCCESS;
		}
		else if(((nfeccerr0 >> 26) & 0x7) < 5){
			nRet = FLASH_READ_ERROR;
		}
		else	{
			nRet = FLASH_SUCCESS;
		}
	}

	return nRet;
}


/*****************************************************************************/
/*                                                                           */
/* NAME                                                                      */
/*      PNL_Open                                                             */
/* DESCRIPTION                                                               */
/*      This function opens  device                                          */
/* PARAMETERS                                                                */
/* RETURN VALUES                                                             */
/*      PNL_INIT_FAILURE                                                     */
/*          LLD initialization faiure                                        */
/*      FLASH_OPEN_FAILURE                                                     */
/*          The Device can not find ID                                       */
/*      PNL_DEV_NOT_OPENED                                                   */
/*          The Device is not opened                                         */
/*      FLASH_SUCCESS                                                          */
/*          Operation success                                                */
/* NOTES                                                                     */
/*                                                                           */
/*****************************************************************************/
int PNL_Open(void)
{
    int nCnt;
    unsigned char nMID;
    unsigned char nDID;

    /* 
    DI real b/d need reset 
    DI whill check Reset & RNB pin
    */
    NF_CMD(DEV_BASE, CMD_RESET);
    DelayMillisecond(1);
    
    /* Read ID */
    if (_ReadID(&nMID, &nDID) != FLASH_SUCCESS)
    {
        return (FLASH_OPEN_FAILURE);
    }

    for (nCnt = 0; astNandSpec[nCnt].nMID != 0; nCnt++)
    {
        if (nDID == astNandSpec[nCnt].nDID)
        {
            astPNLDev.bOpen      = TRUE32;
            astPNLDev.pstDevSpec = &astNandSpec[nCnt];
            break;
        }
    }

    if (astPNLDev.bOpen != TRUE32)
    {
        return (FLASH_OPEN_FAILURE);
    }
    
    /* in case of 4KB page depth device(8Gb), nNumOfBlks and nBlksInRsv should be modified */
    if (astPNLDev.nSctsPerPage == 8 && nDID == 0xD3)
    {
        astPNLInfo.nNumOfBlks = astPNLDev.pstDevSpec->nNumOfBlks >> 1;
        astPNLInfo.nBlksInRsv = astPNLDev.pstDevSpec->nBlksInRsv >> 1;        
    }
    else
    {
        astPNLInfo.nNumOfBlks = astPNLDev.pstDevSpec->nNumOfBlks;
        astPNLInfo.nBlksInRsv = astPNLDev.pstDevSpec->nBlksInRsv;        
    }
    
    astPNLDev.bOTP = FALSE32;
    astPNLDev.nUserOTPSctsInDev = 0;
    

    return (FLASH_SUCCESS);
}


#if defined (CONFIG_PNLBL)
unsigned short nand_Get_numCS(unsigned int nPpn)
{
	UINT32 nNumBlks;
	UINT32 pageperblock = GET_NUMOFPGSPERBLK;

	nNumBlks = astPNLDev.pstDevSpec->nNumOfBlks;
	
	if(nPpn < (pageperblock*nNumBlks)) return 0;
	else if(nPpn <(pageperblock*nNumBlks)*2) return 1;
	else if(nPpn <(pageperblock*nNumBlks)*3) return 2;
	else if(nPpn <(pageperblock*nNumBlks)*4) return 3;
	else return 0;

}
#endif

#if 0
unsigned short nand_Get_numCS_block(unsigned int nPbn)
{
	unsigned int nNumBlks;

	nNumBlks = astPNLDev.pstDevSpec->nNumOfBlks;
	
	if(nPbn < (nNumBlks)) return 0;
	else if(nPbn <(nNumBlks)*2) return 1;
	else if(nPbn <(nNumBlks)*3) return 2;
	else if(nPbn <(nNumBlks)*4) return 3;
	else return 0;

}
#endif

void nand_Set_nCS(unsigned short nCS)
{
	volatile nand_ctrl_reg 	*pDrive;

	pDrive = (nand_ctrl_reg *)__NFCON_BASE;

	pDrive->control |= (0xF<<1);  // CE0~3 disable
	pDrive->control &= ~(0x2<<nCS); // nCE enable

}

void PNL_Init(void)
{

	astPNLDev.bOpen      = FALSE32;
	astPNLDev.pstDevSpec = NULL;

	/* Baseaddress*/
	astPNLDev.BaseAddr   = (unsigned int)(__NFCON_BASE);
	/* ECC Policy */
	astPNLInfo.nEccPol = HW_ECC;
}



void init_nand_controller(void)
{

	unsigned long config;

	config = *(volatile UINT32 *)__NFCON_BASE;

	config &= ~( NAND_CONF_ECC_CLK_CON_MASK		/* 30	*/
		|NAND_CONF_LSGLENGTH_MASK		/* 25	*/
		|NAND_CONF_ECC_TYPE_MASK		/* 24:23*/
		|NAND_CONF_TACLS_MASK			/* 14:12*/
		|NAND_CONF_TWRPH0_MASK			/* 10: 8*/
		|NAND_CONF_TWRPH1_MASK			/*  6: 4*/
		|NAND_CONF_ADV_FLASH_MASK		/*  3	*/
		|NAND_CONF_PAGE_SIZE_MASK		/*  2	*/
		|NAND_CONF_ADDR_CYCLE_MASK		/*  1	*/
		|NAND_CONF_BUS_WIDTH_MASK		/*  0	*/
				);

	config |= (NAND_CONF_LSGLENGTH_512b
#if defined (SLC_ECC_1b)	/* SLC 1bit ECC */
		|NAND_CONF_ECC_TYPE_SLC 
#elif defined (MLC_ECC_4b)	/* MLC 4/8b ECC Encoding */
		|NAND_CONF_ECC_TYPE_MLC_4b
#endif				
		|NAND_CONF_TACLS(0)		//NAND_CONF_TACLS(3)
#ifdef CONFIG_DNLOADER
		|NAND_CONF_TWRPH0(5)		//NAND_CONF_TWRPH0(3)
#else
		|NAND_CONF_TWRPH0(2)		//NAND_CONF_TWRPH0(3)
#endif
		|NAND_CONF_TWRPH1(1)		//NAND_CONF_TWRPH1(1)
		|NAND_CONF_ADV_FLASH
		|NAND_CONF_PAGE_SIZE_2K_4K	//|NAND_CONF_PAGE_SIZE_512_2K
		|NAND_CONF_ADDR_CYCLE_4_5
		|NAND_CONF_BUS_WIDTH_8
				);
	*(volatile UINT32 *)__NFCON_BASE = config;
	
	
	config = *(volatile unsigned int *)(__NFCON_BASE+0x04);

	config &= ~(NAND_CON_ECC_DIR_MASK		/* 20	*/
		|NAND_CON_LOCK_TIGHT_MASK		/* 19	*/
		|NAND_CON_SOFT_LOCK_MASK		/* 18	*/
		|NAND_CON_ECC_ENC_INT_MASK		/* 15	*/
		|NAND_CON_ECC_DEC_INT_MASK		/* 14	*/
		|NAND_CON_MLC_STOP_MASK 		/* 13	*/
		|NAND_CON_ILLEGAL_INT_MASK		/* 12	*/
		|NAND_CON_RNB_INT_MASK			/* 11	*/
		|NAND_CON_RNB_TRANS_MODE_MASK		/* 10	*/
		|NAND_CON_MAIN_ECC_LOCK_MASK		/*  9	*/
		|NAND_CON_SPARE_ECC_LOCK_MASK		/*  8	*/
		|NAND_CON_INIT_MAIN_ECC_MASK		/*  7	*/
		|NAND_CON_INIT_SPARE_ECC_MASK		/*  6	*/
		|NAND_CON_HW_nCE_MASK			/*  5	*/
		|NAND_CON_NCE_MASK			/*  4:1 */
		|NAND_CON_ENABLE_MASK			/*  0	*/
		);
	
	config	|= (NAND_CON_ECC_ENC_INT_EN
		|NAND_CON_ECC_DEC_INT_EN
		|NAND_CON_ILLEGAL_INT_EN
		|NAND_CON_RNB_INT_EN
		|NAND_CON_NCE3_DIS
		|NAND_CON_NCE2_DIS
		|NAND_CON_ENABLE
	);
	
	*(volatile unsigned int *)(__NFCON_BASE+0x04) = config;

}

/*****************************************************************************/
/* NAME                                                                      */
/*      CopyImage_PNL2DDR                                                    */
/* DESCRIPTION                                                               */
/*      write flash image to DRAM(DDR)                                       */
/* PARAMETERS                                                                */
/*      nPbn                                                                 */
/*         Statr block number                                                */
/*      nBlks                                                                */
/*         Total writing Block Number                                        */
/*      Tg_baddr                                                             */
/*         Target base address for image writing                             */
/*****************************************************************************/
int  CopyImage_PNL2DDR(UINT32 nPbn, UINT32 nPage, UINT32 Tg_baddr , UINT32 nFlag)
{
	//unsigned char	numCS;
	unsigned int 	nBlks;
	//unsigned int	total_Blks = astPNLDev.pstDevSpec->nNumOfBlks; /* 8192 */
	unsigned char	nPgsperBlk = GET_NUMOFPGSPERBLK;  /* 64 or 128 */
	unsigned char	nSctperPag = GET_NUMOFSCTSPERPG;
	unsigned int	nSctperBlk = GET_NUMOFSCTSPERBLK;
	unsigned int 	RdBlkCnt 	= 0;
	unsigned int	badCnt	= 0;
	unsigned int	RPbn 	= 0;		/* real read block number */

	volatile UINT8 	*pTgt;
	//unsigned int 	PgCnt=0;
#if defined(__USE_NAND_DMA__)
	unsigned int	tmpNFCconf,tmpNFCcont;
	unsigned int	tmp1,tmp2;
	unsigned int 	pagesize;
#else
	unsigned char 	pSBuf[64];
	unsigned int 	BlkSize = nSctperBlk*PNL_MAIN_SIZE;
	unsigned int 	PagSize = nSctperPag*PNL_MAIN_SIZE;
#endif
	int ret = FLASH_SUCCESS;

	volatile nand_ctrl_reg 	*pDrive;
	pDrive = (nand_ctrl_reg *)__NFCON_BASE;

	if(nPgsperBlk == 64)
		nBlks = nPage>>6;
	else	/* 128 */
		nBlks = nPage>>7;

#if defined(__USE_NAND_DMA__)
	pTgt = (volatile unsigned char*)(Tg_baddr);

	if(nSctperPag == 4) 
		pagesize = 0; /* 2KB */
	else 
		pagesize = 1; /* 4KB */

	
	tmpNFCconf = pDrive->config ;
	tmpNFCcont = pDrive->control ;
	
	tmp1 = tmpNFCconf;
	tmp1 |= (NAND_CONF_ECC_CLK_MORE_66M|NAND_CONF_ECC_TYPE_MLC_4b);
	tmp2 = tmpNFCcont;
	
	tmp2 |= (NAND_CON_ECC_DEC_INT_EN|NAND_CON_ILLEGAL_INT_EN|NAND_CON_RNB_INT_EN|NAND_CON_INIT_MAIN_ECC);
	tmp2 &= ~(NAND_CON_ECC_DIR_ENC|NAND_CON_ECC_ENC_INT_EN|NAND_CON_RNB_TRANS_MODE_FALLING|NAND_CON_MAIN_ECC_LOCK);

	pDrive->config = tmp1;
	pDrive->control = tmp2;

	if(nBlks == 0)
	{
		RPbn = nPbn+RdBlkCnt+badCnt;
		while(RPbn == ImgInfo[WINFO_BADLIST+badCnt])
		{
			badCnt++;
			RPbn++;
		}
		
		pTgt = (volatile unsigned char*)(Tg_baddr + PNL_MAIN_SIZE*nSctperBlk*RdBlkCnt );
		ret = nDMA_writedata( (UINT32*)pTgt, RPbn*nPgsperBlk, nPage, pagesize);
		if(ret == NDMA_ECC_UNCORRECTABLE)
		{
			uart_puts(">>>>> NDMA_ECC_UNCORRECTABLE\n");
			while(1);
		}
	}
	else
	{
	
		/* 1 block 단위로 read */
		while(RdBlkCnt < nBlks)
		{
		#if 1 /* bad block은 shift하는 방식 */
			RPbn = nPbn + RdBlkCnt + badCnt;

			while(RPbn == ImgInfo[WINFO_BADLIST+badCnt])
			{
				badCnt++;
				RPbn++;
			}
			
		#else /* bad block을 특정 블록과 remapping     */
			if(ImgInfo[WINFO_BADLIST+badCnt] == (nPbn+RdBlkCnt))
			{
			      RPbn = ImgInfo[wINFO_MAPINGLIST+badCnt];
			      badCnt++;
			}
			else
			{
			      RPbn = (nPbn+RdBlkCnt);
			}
		#endif
			pTgt = (volatile unsigned char*)(Tg_baddr + PNL_MAIN_SIZE*nSctperBlk*RdBlkCnt );
			ret = nDMA_writedata( (UINT32*)pTgt, RPbn*nPgsperBlk, nPgsperBlk, pagesize);
			if(ret == NDMA_ECC_UNCORRECTABLE)
			{
				uart_puts(">>>>> NDMA_ECC_UNCORRECTABLE\n");
				while(1);
			}
			RdBlkCnt++;
			
		}
		pDrive->config = tmpNFCconf;
		pDrive->control = tmpNFCcont;
	}
		
#else

	pDrive->config |=(0x2<<23);   // MLC selection
	pDrive->control &=~(1<<20);  // Decoding
	pDrive->control &=~(1<<15);  // Encoding interrupt disable
	pDrive->control |=(1<<14);   // Decoding interrupt enable
	pDrive->control |=(1<<11);    // Enable RnB Interrupt
	pDrive->control |=(1<<12);   // Enable Illegal Access Interrupt
	pDrive->control &=~(1<<10);  // RNB mode : detect rising edge   

	/* 1 block 단위로 read */
	while(RdBlkCnt < nBlks)
	{
	#if 1 /* bad block은 shift하는 방식 */
		RPbn = nPbn+RdBlkCnt+badCnt;
		while(RPbn == ImgInfo[WINFO_BADLIST+badCnt])
		{
			badCnt++;
			RPbn++;
		}
		
	#else /* bad block을 특정 블록과 remapping     */
		if(ImgInfo[WINFO_BADLIST+badCnt] == (nPbn+RdBlkCnt))
		{
		      RPbn = ImgInfo[wINFO_MAPINGLIST+badCnt];
		      badCnt++;
		}
		else
		{
		      RPbn = (nPbn+RdBlkCnt);
		}
	#endif
		for(PgCnt = 0; PgCnt < nPgsperBlk; PgCnt++)
		{
			pTgt = (volatile unsigned char*)(Tg_baddr + RdBlkCnt*BlkSize + PgCnt*PagSize );
			ret = nand_Read(RPbn*nPgsperBlk + PgCnt, nSctperPag, pTgt, (unsigned char*)pSBuf, nFlag);

			if(ret != FLASH_SUCCESS)
				return ret;
		}
		RdBlkCnt++;
	}
#endif
	return ret;

}

void loader(unsigned int start_blk, unsigned int num_page, unsigned int dst_adr )
{
	CopyImage_PNL2DDR(start_blk, num_page, dst_adr, PNL_FLAG_ECC_ON);
}


int nand_getImgInfo(unsigned int *buffer)
{
	unsigned int nRdPag = GET_NUMOFPGSPERBLK-1; 	/* last page in 0th block */

	return nand_Read(nRdPag, 1, (unsigned char*)buffer, NULL, PNL_FLAG_ECC_ON);
}

#if defined (CONFIG_PNLBL) || defined (CONFIG_DNLOADER)

int nand_setImgInfo(unsigned int *buffer, unsigned int len)
{
	BYTE pageBuff[4096];

	if (len > PNL_MAINPAGE_SIZE)
	{
		uart_puts("nand_setImgInfo() err! (too large ImgInfo) \n");
		while(1);
	}

	memset(pageBuff, 0xff, sizeof(pageBuff));
	memcpy(pageBuff, buffer, len);

	// It needs to write one page at lest when reading it by kernel mtd d/d. 
	return nand_Program(GET_NUMOFPGSPERBLK-1, GET_NUMOFSCTSPERPG, (UINT8 *)pageBuff, NULL, PNL_FLAG_ECC_ON);
}

#endif

/******************************************************************************/
/*  Firmware upgrade information                                              */
/******************************************************************************/

#if defined (CONFIG_PNLBL) || defined (CONFIG_DNLOADER)

#define SLP_FW_MAGIC_CODE	"SLP"

/**
 * Version signiture
 * This is the header for a flash image partition.
 * This signiture is the begining of the firmare binary file.
 * The size of this structure should be 64 bytes.
 */
typedef struct fwfile_meta_s
{
    char magic_code[4]; 	// SLP_FW_MAGIC_CODE
    char version_user[8]; 
    char project_name[16]; 
    char version_date[16];
	char reserved[20];
}__attribute__((packed)) fwfile_meta_t; 


#define NUM_FW_IMAGES   (5)

/**
 * image signiture
 * This is the header for individual image.
 */
typedef struct fw_image_header_s
{
    unsigned int img_len;
    unsigned int crc32;
    unsigned int img_offset;
	unsigned int magic;
}__attribute__((packed)) fw_image_header_t;

unsigned char fw_upgrade_data[FW_UPGRADE_INFO_RAW_SIZE] = {0, };
fw_upgrade_info_t *fw_upgrade_info = (fw_upgrade_info_t*)fw_upgrade_data;


u32 do_update(char *filename)
{
	FIL fsrc;	
	int cnt, ret = FLASH_SUCCESS;
	fw_image_header_t read_fw_header[NUM_FW_IMAGES];
	fwfile_meta_t fw_meta_h = {SLP_FW_MAGIC_CODE, {0, }, };
	char pchfileName[FNAME_MAX] = {0, };
    int size, meta_size, header_size;
	UINT32 i = 0, br = 0, offset;

	nand_ChkInitialBadBlk();

    //add \0 last of file name
    while (*filename != '\0') 
	{
		pchfileName[i++] = *filename++;
	}

    ret = f_open(&fsrc, pchfileName, FA_READ | FA_OPEN_EXISTING);
    if(ret != FR_OK) 
	{
        uart_puts("- File open err [do_update()] \n");
        return FLASH_FILE_ERROR;
    }
  
 	meta_size = sizeof(fw_meta_h);
    header_size = sizeof (fw_image_header_t) * NUM_FW_IMAGES;

    ret = f_read(&fsrc, (char *)&fw_meta_h, sizeof(fw_meta_h), &br);
    if (ret || br == 0)
    {
		uart_puts("- File meta read err [do_update()] \n");
        ret = FLASH_FILE_ERROR;
		goto fail;
    }

	// check magic code and crc.		
	if (strcmp(SLP_FW_MAGIC_CODE, fw_meta_h.magic_code) != 0)
	{
		uart_puts("- File magic read err [do_update()] \n");
        ret = FLASH_FILE_ERROR;
		goto fail;
	}

    if (f_read(&fsrc, (char *)&read_fw_header, header_size, &br) != FR_OK)
    {
		uart_puts("- File hdr read Error [do_update()] \n");
        ret = FLASH_FILE_ERROR;
		goto fail;
    }

    offset = meta_size + header_size; 
    size = offset;

	/* zero initialize (Except D4 e-Fuse Data) */
	for (cnt = 0; cnt < WINFO_D4_EFUSE_TYPE; cnt++) 
	{
		ImgInfo[cnt] = 0x0;
	}
	
	ImgInfo[WINFO_NUM_IMG] = 4;//file_info.numList;

	/* save badblock list & number by clark 20120413*/
	ImgInfo[WINFO_NUM_BBLK] = FLASH_numBadBlk;
	for(cnt = 0; cnt < FLASH_numBadBlk; cnt++) 
	{
		ImgInfo[WINFO_BADLIST+cnt] = FLASH_BadList[cnt];
	}

	ImgInfo[WINFO_IPL_START]	= IPL_LOAD_BLOCK,
	ImgInfo[WINFO_IPL_ADDR]		= IPL_TARGET_ADDR,
	ImgInfo[WINFO_IPL_SIZE]		= read_fw_header[1].img_len;

	ImgInfo[WINFO_LOADER_START] = PNLBL_LOAD_BLOCK,
	ImgInfo[WINFO_LOADER_ADDR] 	= PNLBL_TARGET_ADDR,
	ImgInfo[WINFO_LOADER_SIZE] 	= read_fw_header[2].img_len;

	ImgInfo[WINFO_KERNEL_START] = KER_LOAD_BLOCK,
	ImgInfo[WINFO_KERNEL_ADDR]	= KER_TARGET_ADDR,

//1 temp kernel size 
	read_fw_header[3].img_len += nand_GetBlkSize() - (read_fw_header[3].img_len % nand_GetBlkSize());
	read_fw_header[3].img_len += nand_GetBlkSize();
	
	ImgInfo[WINFO_KERNEL_SIZE] 	= read_fw_header[3].img_len;	

	if(ret == FLASH_SUCCESS)
	{
		uart_puts(" - OK \n");
	}
	else 
	{
		//uart_puts(" - Fail \n");
        ret = FLASH_FILE_ERROR;
		goto fail;
	}

	f_close(&fsrc);

	PNL_Erase(0, 0);

	/*
	 The image info and badblock info are written in 
	 the 0th block of page #63
	*/
	nand_setImgInfo(ImgInfo, sizeof(ImgInfo));


	for(cnt = 1; cnt < 4; cnt++) 
	{
		offset += read_fw_header[cnt-1].img_len;
		ret = CopyImage2PNLFromMemory(pchfileName, offset, (ImgInfo[1 + (cnt-1)*3])*nand_GetNumPgsPerBLK(), read_fw_header[cnt].img_len);
	}

	uart_puts("=======================================\n");
	uart_puts("           Download Done               \n");
	uart_puts("=======================================\n");
	return FLASH_SUCCESS;	

fail:
	uart_puts("=======================================\n");
	uart_puts("    Download Fail -> Load PNLBL...     \n");
	uart_puts("=======================================\n");
	//while(1);
	return FLASH_WRITE_ERROR;
	
}

int Check_One_Firmware()
{
	FIL     fsrc;
	BYTE    res = 0;;
	res = f_open(&fsrc, "nx300.bin", FA_READ | FA_OPEN_EXISTING);
	f_close(&fsrc);
    return  res;
}


int CopyFwfsImage2DDR(char *filename, u32 uiStartAddress, u32 uiSize)
{
	FIL     fsrc;
	BYTE    res = 0;
	char    pchfileName[FNAME_MAX] = { 0, };
	INT32   offset = 0;
	INT32   header_size = 0;
	UINT32  i = 0, br = 0;
	fw_image_header_t FW_HEADER[NUM_FW_IMAGES];  

	//add \0 last of file name
	while(*filename != '\0'){
	        pchfileName[i++] = *filename++;
	}
	res = f_open(&fsrc, pchfileName, FA_READ);
	if(res != FR_OK) {
	        uart_puts("- File Open Error (");
			uart_puts(pchfileName);
			uart_puts(")\n");
	        return FLASH_WRITE_ERROR;
	}
	offset = FIRMWARE_META_HEADER_SIZE;

	f_lseek(&fsrc, offset);
	header_size = sizeof (fw_image_header_t)* NUM_FW_IMAGES;
	res = f_read(&fsrc, (BYTE*)&FW_HEADER, header_size, &br);

	offset += header_size;
	f_lseek(&fsrc, offset);
	uiSize = min(FW_HEADER[0].img_len, uiSize);

	for (i = 0; (PNL_MAINPAGE_SIZE * i) <= uiSize; i++)
	{
	    /* read from file */
	    res = f_read(&fsrc, (char *)(uiStartAddress + ( PNL_MAINPAGE_SIZE * i)), PNL_MAINPAGE_SIZE, &br);
	    if (res || br == 0)
	    {
            break;   // error or eof
	    }
	    if((i%0x40) == 0x0){
			uart_puts("    \b\b\b\b");
	    } else if((i%0x40) == 0x10) {
			uart_puts(" .  \b\b\b\b");
	    } else if((i%0x40) == 0x20) {
			uart_puts(" .. \b\b\b\b");
	    } else if((i%0x40) == 0x30) {
			uart_puts(" ...\b\b\b\b");
	    }
	}
	// Close all files
	f_close(&fsrc);
	return 0;
}

int nand_getFwUpgradeInfo()
{
	int ret = 0;
	ret = nand_Read(FW_UPGRADE_INFO_PAGE_NO, 1, fw_upgrade_data, NULL, PNL_FLAG_ECC_ON);
	return ret;
}

//#define OLD_FIRMWARE_UPGRADE_CHECK

int nand_IsFwUpgradeMode()
{
	int ret;
	
	ret = strcmp(fw_upgrade_info->mode, FW_UPGRADE_MODE_ID);
	if (ret== 0)
	{
//		uart_puts("> fw-upgrade detected by reading nand \n");
		return 1;
	}

#if defined(OLD_FIRMWARE_UPGRADE_CHECK)

#define MMC0	0

	static FATFS fatfs[1];
	char *ptr;
	FIL fsrc;
	BYTE FS_Buff[4] = {0, };
	u32 br = 0;
	
	f_mount(MMC0, &fatfs[MMC0]);

	ptr = "fwinfo";
	ret = f_open(&fsrc, ptr, FA_READ|FA_OPEN_EXISTING);
	if (ret != FR_OK)
	{
		return 0;
	}

	ret = f_read(&fsrc, FS_Buff, sizeof(FS_Buff), &br);
	if (ret == FR_OK)
	{
		if (FS_Buff[0] == 'Y')
		{
			return 1;
		}
	}

	f_close(&fsrc);
#endif

	return 0;
}

#endif



unsigned int Get_Nand_PagPerBlk(void)
{
	return GET_NUMOFPGSPERBLK;
}

unsigned int Get_Nand_SctPerPag(void)
{
	return GET_NUMOFSCTSPERPG;
}

unsigned int Get_Nand_SctPerBlk(void)
{
	return GET_NUMOFSCTSPERBLK;
}

unsigned int Get_SftSctperPage(void)
{
	return astPNLInfo.nSftSctsPerPage;
}

unsigned int Get_Nand_PagSize(void)
{ 
	return PNL_MAINPAGE_SIZE;
}

unsigned int Get_Nand_NumOfTotBlks(void)
{
	return GET_NUMOFBLKS;
}

#if defined(__USE_NAND_DMA__)
#if defined (CONFIG_PNLBL)
unsigned int	g_tmpNFCconf,	g_tmpNFCcont;

extern int nDMA_readdata_start(u32 *pDst, u32 nPpn, u32 trans_size, u8 page_size);
extern int nDMA_readdata_wait(void);

/* 
	loader (DMA interrupt version)
	nFlag = PNL_FLAG_ECC_ON	(default)
*/
int loader_start(UINT32 nPbn, UINT32 nBlks, UINT32 Tg_baddr)
{
	unsigned char	numCS;
	unsigned int 	nPPn,nPage;	// physical page start number
	unsigned int	nPageNum;	// number of page
	unsigned int	numBlks = GET_NUMOFBLKS; /* 8192 */
	unsigned char	nPgsperBlk = GET_NUMOFPGSPERBLK;  /* 64 or 128 */

	volatile UINT8 *pTgt;
	unsigned int	tmp1,tmp2;

	volatile nand_ctrl_reg 	*pDrive;
	pDrive = (nand_ctrl_reg *)__NFCON_BASE;

	nPPn =  nPbn*nPgsperBlk ;  // 1 page -> 4 sector -> 2KB..  1sector=512B 
	nPageNum = nBlks*nPgsperBlk ;

	numCS = nand_Get_numCS(nPPn);
	nand_Set_nCS(numCS);
	nPage = nPPn - numCS* numBlks*nPgsperBlk;

	pTgt = (volatile unsigned char*)(Tg_baddr);

	g_tmpNFCconf = pDrive->config ;
	g_tmpNFCcont = pDrive->control ;

	tmp1 = g_tmpNFCconf;
	tmp1 |= (NAND_CONF_ECC_CLK_LESS_66M|NAND_CONF_ECC_TYPE_MLC_4b);
	pDrive->config = tmp1;

	tmp2 = g_tmpNFCcont;
	tmp2 |= (NAND_CON_ECC_DEC_INT_EN|NAND_CON_ILLEGAL_INT_EN|NAND_CON_RNB_INT_EN|NAND_CON_INIT_MAIN_ECC);
	tmp2 &= ~(NAND_CON_ECC_DIR_ENC|NAND_CON_ECC_ENC_INT_EN|NAND_CON_RNB_TRANS_MODE_FALLING|NAND_CON_MAIN_ECC_LOCK);
	pDrive->control = tmp2;

	nDMA_readdata_start( (UINT32*)pTgt, nPPn, nPageNum, 0);

	return 0;
}

int loader_wait(void)
{
	volatile nand_ctrl_reg 	*pDrive;
	int ret;

	pDrive = (nand_ctrl_reg *)__NFCON_BASE;

	ret = nDMA_readdata_wait();
	pDrive->config = g_tmpNFCconf;
	pDrive->control = g_tmpNFCcont;

	if (ret)
		return FLASH_READ_ERROR;

	return 0;
}
#endif
#endif

#if 0
#if defined (CONFIG_DNLOADER)
bool check_production(void)
{
	FIL     fsrc;
	BYTE    res = 0;;
	res = f_open(&fsrc, "info.tgw", FA_READ | FA_OPEN_EXISTING);
	f_close(&fsrc);
	return  res;
}
#endif
#endif
