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

static int bld_shell_show_help(int argc, char ** argv)
{
	uart_puts("Supported commands.\n");
	uart_puts("usage: show [cmd]\n");
	uart_puts("       show help\n");
	uart_puts("            display this help screen.\n");
	uart_puts("       show env\n");
	uart_puts("            display environment variables.\n");
	uart_puts("       show image\n");
	uart_puts("            display image informations.\n");
	uart_puts("       show image_raw\n");
	uart_puts("            display image raw informations.\n");

	return 0;
}

static int bld_shell_show_env(int argc, char ** argv)
{
	
	return 0;
}

/* total 512byte..  refer to wINFO_e  */
static unsigned int g_image_info[INFO_TBL_SIZE];

static int bld_shell_show_image(int argc, char ** argv)
{
	int ret = 0;
	if ((ret = nand_getImgInfo(g_image_info)) != FLASH_SUCCESS)
	{
		uart_puts("NAND read error! : ");
		uart_puts("errcode = ");
		uart_put_int(ret);
		return 0;
	}

	uart_puts("The number of image = ");
	uart_put_int(g_image_info[WINFO_NUM_IMG]);
	
	uart_puts("IPL         = ");
	uart_put_int(g_image_info[WINFO_IPL_START]);
	uart_puts("IPL address = ");
	uart_put_int(g_image_info[WINFO_IPL_ADDR]);
	uart_puts("IPL size    = ");
	uart_put_int(g_image_info[WINFO_IPL_SIZE]);

	uart_puts("LOADER      = ");
	uart_put_int(g_image_info[WINFO_LOADER_START]);
	uart_puts("LOADER addr = ");
	uart_put_int(g_image_info[WINFO_LOADER_ADDR]);
	uart_puts("LOADER size = ");
	uart_put_int(g_image_info[WINFO_LOADER_SIZE]);

	uart_puts("KERNEL      = ");
	uart_put_int(g_image_info[WINFO_KERNEL_START]);
	uart_puts("KERNEL addr = ");
	uart_put_int(g_image_info[WINFO_KERNEL_ADDR]);
	uart_puts("KERNEL size = ");
	uart_put_int(g_image_info[WINFO_KERNEL_SIZE]);

	uart_puts("The Number of bad blocks = ");
	uart_put_int(g_image_info[WINFO_NUM_BBLK]);

	uart_puts("The Number of unused blocks = ");
	uart_put_int(g_image_info[WINFO_UNUSEDBLKS]);

	/*
	WINFO_BADLIST		= WINFO_NUM_BBLK + 1,			//  32
	*/
	
	return 0;
}

static int show_hex_dump(u8 *buf, u32 offset, u32 size)
{
	int i = 0;
	u8 *ptr = NULL;

	ptr = buf;
	while (i < size)
	{	
		if (i == 0)
		{
//			Uart_Printf("%08x  ", ptr-buf+offset);
			uart_put_int(ptr-buf+offset);
		}
		else if ((i > 0) && ((i % 16) == 0))
		{
			uart_puts("\n");
			uart_put_int(ptr-buf+offset);
//			Uart_Printf("\n%08x  ", ptr-buf+offset);
		}

		uart_put_int(*ptr);
		ptr++;
		i++;
	}

	uart_puts("\n");
	return 0;
}

static int bld_shell_show_image_raw(int argc, char ** argv)
{
	int ret = 0;
	if ((ret = nand_getImgInfo(g_image_info)) != FLASH_SUCCESS)
	{
		uart_puts("NAND read error! : ");
		uart_puts("errcode = ");
		uart_put_int(ret);
		return 0;
	}

	show_hex_dump((u8*)g_image_info, 0, sizeof(g_image_info));
	return 0;
}

static ShelCommand cmd_list[] =
{
	{ "help", 		bld_shell_show_help  },
	{ "env", 		bld_shell_show_env },
	{ "image",		bld_shell_show_image },
	{ "image_raw",	bld_shell_show_image_raw },		
	{ "end", 		NULL  }
};


int bld_shell_show(int argc, char ** argv)
{
	if (argc < 1)
	{
		bld_shell_show_help(argc - 1, argv + 1);
		return 0;
	}
	
	return bld_shell_exec_cmd(argc, argv, cmd_list);
}


