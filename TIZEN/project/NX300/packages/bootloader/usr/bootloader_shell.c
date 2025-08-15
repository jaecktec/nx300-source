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
#include "string_utils.h"
#include "bootloader_shell.h"

extern int do_boot_kernel(BOOTMODE bootmode);



int bld_shell_exec_cmd(int argc, char * argv[], ShelCommand cmd_list[])
{
	int i;
	for(i=0;;i++){
		if (strcmp(cmd_list[i].cmd, "end") == 0 ){
			printf("%s: test command not found!\n", argv[1]);
			break;
		}
		if (strcmp(argv[0], cmd_list[i].cmd) == 0){
			if(cmd_list[i].proc != NULL){
				return cmd_list[i].proc(argc-1, &argv[1]);
			}
			else{
				printf("%s : not implement command !!!\n",argv[1]);
				return -1;
			}
		}
	}

	return -1;
}

int bld_shell_simple_help(ShelCommand cmd_list[])
{
	int i;
	uart_puts("Supported bult-in commands:\n");

	for (i = 0; ; i++) {
		if (strcmp(cmd_list[i].cmd, "end") == 0 ){
			break;
		}
		if (strlen(cmd_list[i].cmd) <= 7 ) {
			uart_puts("\t");
			uart_puts(cmd_list[i].cmd);
			uart_puts("\t");
		}
		else
		{
			uart_puts("\t");
			uart_puts(cmd_list[i].cmd);
		}
		if ((i % 4) == 3)
			uart_puts("\n");
	}
	uart_puts("\n");
	
	return 0;
}


static int bld_shell_help(int argc, char ** argv);

static void bld_shell_boot_help(void)
{
	uart_puts("Supported commands.\n");
	uart_puts("usage: boot [mode]\n");
	uart_puts("            0 : cold booting\n");
	uart_puts("            1 : cold booting with resume\n");
	uart_puts("            2 : snapshot booting\n");
	uart_puts("            3 : warm booting\n");
}

static int bld_shell_boot(int argc, char ** argv)
{
	if (argc < 1)
	{
		bld_shell_boot_help();
		return 0;
	}
	
	int bootmode = atoi(argv[0]);
	
	do_boot_kernel((BOOTMODE)bootmode);
	
	return 1;
}

static ShelCommand cmd_list[] =
{
	{ "help", 		bld_shell_help  },
	{ "boot", 		bld_shell_boot },
	{ "show", 	bld_shell_show },
	{ "test"	, 	bld_shell_test },
	{ "end", 		NULL  }
};

static int bld_shell_help(int argc, char ** argv)
{
	bld_shell_simple_help(cmd_list);
	/*
	uart_puts("Supported commands.\n");
	uart_puts("help\n");
	uart_puts("    display this help screen\n");
	*/

	return 0;
}


int do_bootloader_prompt()
{
	//int i;
	char cmd[128] = { 0, };
	char * cmd_ptr = cmd;
	char param[128] = { 0, };
	int argc = 0;
	char * argv[64] = { NULL, };
	
	uart_puts("bootloader shell.\n");
	uart_puts("ver 0.1\n");
	uart_puts("---------------------------------------\n");
	while (1)
	{
		char ch;
		char * space_pos;
		uart_puts("bootloader> ");

		/* input command */
		cmd_ptr = cmd;
		while (1)
		{
			ch = uart_getc_poll();
#if 0
			uart_puts("ch=");
			uart_put_int(ch);
#endif

			/* enter */
			if (ch == 0xd)
			{
				uart_putc_poll('\n');
				*cmd_ptr = 0;
				break;
			}

			/* back space */
			else if (ch == 0x8) {
				if (cmd_ptr > cmd)
				{
					uart_puts("\x1b[D\x1b[P");
					cmd_ptr--;
				}
			}

			else
			{
				uart_putc_poll(ch);
				*cmd_ptr++ = ch;
			}
		}

		/* parsing param */
		memcpy(param, cmd, sizeof(param));
		argc = 1;
		argv[0] = param;
		while (1)
		{
			space_pos = strchr(argv[argc - 1], ' ');
			if (space_pos == NULL)
				break;
			
			if (argc >= 64)
				break;
			
			*space_pos = 0;
			argv[argc] = space_pos + 1;
			argc++;
		}

		/*
		uart_puts("argc = ");
		uart_put_int(argc);
		for (i=0; i<argc; i++)
		{
			uart_puts("argv[n] = ");
			uart_puts(argv[i]);
			uart_puts("\n");
		}
		*/
		
		/* execute command */
		if (bld_shell_exec_cmd(argc, argv, cmd_list) == 1)
			return 0;
	}

	return 0;
}

