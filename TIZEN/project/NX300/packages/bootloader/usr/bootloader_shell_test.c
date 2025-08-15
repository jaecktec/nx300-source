//==============================================================================
// DRIMe4 
//
//	0.7  IPL & PNLBL & DNLOADER merge
//
//==============================================================================
//==============================================================================
// Main Routine for IPL (Initial Program Load)
//
//==============================================================================
//==============================================================================
// DRIMe4 PNLBL Ver0.4
//    Nand Bootloader ( Second Stage Loader )
//==============================================================================
//==============================================================================
// DRIMe4 FLASH Programming
//
//
//==============================================================================
#include "typedef.h"
#include "BoardConfig.h"
#include "D4_RegAddr.h"
#include "board_primitive_api.h"
#include "PNL.h"
#include "common.h"
#include "params.h"
#include "config.h"
#include "memory.h"
#include "romfs.h"
#include "bootloader_shell.h"
#include "string_utils.h"

#define MEMTEST_ADR_STA	((unsigned int*)0xC0000000)
#define MEMTEST_ADR_END	((unsigned int*)0xE0000000)

#define MEMTEST_PTRN_INI	0xffffffff
#define MEMTEST_PTRN_CLR	0x00000000
#define MEMTEST_PTRN_SET	0xa5a5a5a5


#define GET_NUMOFBLKS			4096
#define GET_NUMOFPGSPERBLK	64
#define GET_NUMOFSCTSPERPG	4
#define GET_NUMOFSCTSPERBLK	256

#define PNL_FLAG_ECC_ON		(1<<2)	//LLD_FLAG_ECC_ON
#define PNL_FLAG_ECC_OFF		(1<<3)	//LLD_FLAG_ECC_OFF

static unsigned int g_aruiNandRdBuf[512];		// Total 2KB (1Page)


static int bld_shell_test_help(int argc, char ** argv)
{
	uart_puts("Supported commands.\n");
	uart_puts("usage: test [cmd]\n");
	uart_puts("       test help\n");
	uart_puts("            display this help screen.\n");
	uart_puts("       test ddr [Test Count]\n");
	uart_puts("            test ddr memory.\n");
	uart_puts("       test flash read [Block No.]\n");
	uart_puts("            read flash memory.\n");
	uart_puts("       test flash erase [Start Block No.] [End Block No.]\n");
	uart_puts("            erase flash memory.\n");
	uart_puts("       test flash erase snapshot\n");
	uart_puts("            erase snapshot image.\n");

	return 0;
}

static int bld_shell_test_ddr(int argc, char ** argv)
{
	unsigned int * puiAddressWrRd;
	unsigned int uiReadData, uiLoopCnt = 0, uiTestNum = 1, i, uiExitFlag = 0;

	if(argc == 1)
	{
		uiTestNum = atoi(argv[0]);
	}
	else
	{
		uiTestNum = 1;
	}

	uart_puts("\n[Test DDR Memory Start!] (DDR Area: 0xC0000000 ~ 0xE0000000)\n");
	uart_puts(" > Total Test Number : ");
	uart_put_dec_to_hex(uiTestNum);	
	uart_puts("\n");

	for(i = 0; i < uiTestNum; i++)
	{
		for(puiAddressWrRd = MEMTEST_ADR_STA; puiAddressWrRd < MEMTEST_ADR_END; puiAddressWrRd++, uiLoopCnt++)
		{
			uiReadData = MEMTEST_PTRN_INI;
			*puiAddressWrRd = MEMTEST_PTRN_CLR;
			uiReadData = *puiAddressWrRd;

			if(uiReadData != MEMTEST_PTRN_CLR)
			{
				uiExitFlag = 1;
				uart_puts("\n[");
			 	uart_put_dec_to_hex(i+1);	
				uart_puts("] Test DDR Memory Clear[0x00000000] & Read Failed! (ADR: ");
				uart_put_dec_to_hex((u32)puiAddressWrRd);
				uart_puts("\tRead Data: ");
				uart_put_dec_to_hex(uiReadData);
				uart_puts(")\n");
				break;
			}

			uiReadData = MEMTEST_PTRN_INI;
			*puiAddressWrRd = MEMTEST_PTRN_SET;
			uiReadData = *puiAddressWrRd;
			
			if(uiReadData != MEMTEST_PTRN_SET)
			{
				uiExitFlag = 1;
				uart_puts("\n[");
			 	uart_put_dec_to_hex(i+1);	
				uart_puts("] Test DDR Memory Set[0xa5a5a5a5] & Read Failed! (ADR: ");
				uart_put_dec_to_hex((u32)puiAddressWrRd);
				uart_puts("\tRead Data: ");
				uart_put_dec_to_hex(uiReadData);
				uart_puts(")\n");
				break;
			}
			
			if(uiLoopCnt % 65536 == 0)
			{
				uart_puts("\r[");
			 	uart_put_dec_to_hex(i+1);	
			 	uart_puts("] Test Processing! (");
				uart_put_dec_to_hex((u32)puiAddressWrRd);	
				uart_puts(")");
			}
				
		}

		if(puiAddressWrRd == MEMTEST_ADR_END)
		{
			puiAddressWrRd--;
			uart_puts("\r[");
			uart_put_dec_to_hex(i+1);	
			uart_puts("] Test Processing! (");
			uart_put_dec_to_hex((u32)puiAddressWrRd);	
			uart_puts(")");
		}

		if(uiExitFlag)
		{
			break;
		}

	}

	uart_puts("\n[Test DDR Memory End!]\n");
	
	return 0;
}

static int bld_shell_test_flash(int argc, char ** argv)
{
	unsigned int * puiBufTmp;
	unsigned int * buffer =  g_aruiNandRdBuf;
	unsigned int nWorkingBlock, nRdPag, nStartBlock, nEndBlock;
	unsigned int i, uiLoopCnt = 0;
	unsigned int uiPrintCnt = 0;
	unsigned int uiControlMode = 0xffffffff;


	if(argc >= 1)
	{
		if(strcmp(argv[0], "read") == 0)
		{
			uiControlMode = 0;
		}
		else if(strcmp(argv[0], "write") == 0)
		{
			uiControlMode = 1;
		}
		else if(strcmp(argv[0], "erase") == 0)
		{
			uiControlMode = 2;
		}
		else
		{}

	}
	else
	{}


	if(uiControlMode == 0)
	{
		if(argc >= 2)
		{
			nWorkingBlock = atoi(argv[1]);
		
			if(nWorkingBlock >= GET_NUMOFBLKS)
			{
				nWorkingBlock = 0;
			}
		}
		else
		{
			nWorkingBlock = 0;
		}

		nRdPag = nWorkingBlock * GET_NUMOFPGSPERBLK;

		uart_puts("\n[Flash Memory Block Read Start!] (0 ~ 4095 Block (128KB))\n");
		uart_puts("  > Read Block: ");
		uart_put_dec_to_hex(nWorkingBlock); 
		uart_puts(",	Start Page Num : ");
		uart_put_dec_to_hex(nRdPag);	
		uart_puts("\n");
		uart_puts("------------------------------------------------------------------------------");
		uart_puts("\n		   \t0x00000000\t0x00000004\t0x00000008\t0x0000000C\n");
		uart_puts("------------------------------------------------------------------------------");


		for(i = 0; i < GET_NUMOFPGSPERBLK; i++)
		{
			nand_Read(nRdPag + (i*4), GET_NUMOFSCTSPERPG, (unsigned char*)buffer, NULL, PNL_FLAG_ECC_ON);

			for(puiBufTmp = buffer, uiLoopCnt = 0; uiLoopCnt < 512; puiBufTmp++, uiLoopCnt++, uiPrintCnt++)
			{	
				if(uiPrintCnt % 4 == 0)
				{
					uart_puts("\n[");
					uart_put_dec_to_hex(uiPrintCnt*4);
					uart_puts("]:\t");
				}
				else
				{
					uart_puts("\t");
				}

				uart_put_dec_to_hex(*puiBufTmp);
			}
		}
		
		uart_puts("\n[Flash Memory Block Read End!]\n");
		
	}
	else if(uiControlMode == 2)
	{

		if(argc == 2)
		{
			if(strcmp(argv[1], "snapshot") == 0)
			{
				nStartBlock = NAND_SS_BASE_BLK;
			}
			else
			{
				nStartBlock = atoi(argv[1]);
			
				if(nStartBlock >= GET_NUMOFBLKS)
				{
					uart_puts("Input Parameter Error!\n");
					return 0;
				}

			}

			nEndBlock = nStartBlock;
		}
		else if(argc >= 3)
		{
			nStartBlock = atoi(argv[1]);
		
			if(nStartBlock >= GET_NUMOFBLKS)
			{
				uart_puts("Input Parameter Error!\n");
				return 0;
			}
	
			nEndBlock = atoi(argv[2]);
		
			if(nEndBlock >= GET_NUMOFBLKS)
			{
				uart_puts("Input Parameter Error!\n");
				return 0;
			}
			else if(nEndBlock < nStartBlock)
			{
				nEndBlock = nStartBlock;
			}
			else
			{}

			
		}
		else
		{
			uart_puts("Input Parameter Error!\n");
			return 0;
		}

		uart_puts("\n[Flash Memory Block Erase Start!] (0 ~ 4095 Block (128KB))\n");

		uart_puts("  > Erase Block: ");
		uart_put_dec_to_hex(nStartBlock);
		uart_puts(" ~ ");
		uart_put_dec_to_hex(nEndBlock);
		uart_puts(" (Total: ");
		uart_put_dec_to_hex(nEndBlock - nStartBlock + 1);
		uart_puts(")\n");

		nand_EraseBlocks(nStartBlock, nEndBlock + 1);
				
		uart_puts("[Flash Memory Block Erase End!]\n");
		
	}
	else
	{}

	return 0;
}


static ShelCommand cmd_list[] =
{
	{ "help", 		bld_shell_test_help  },
	{ "ddr", 		bld_shell_test_ddr },
	{ "flash",		bld_shell_test_flash },
	{ "end", 		NULL  }
};


int bld_shell_test(int argc, char ** argv)
{
	if (argc < 1)
	{
		bld_shell_test_help(argc - 1, argv + 1);
		return 0;
	}
	
	return bld_shell_exec_cmd(argc, argv, cmd_list);
}


