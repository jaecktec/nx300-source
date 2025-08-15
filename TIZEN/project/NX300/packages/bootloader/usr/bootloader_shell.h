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

#ifndef __BOOTLOADER_SHELL_H__
#define __BOOTLOADER_SHELL_H__

typedef int (*ShellProc)(int argc, char **argv);
typedef struct
{
	const char *	cmd;
	ShellProc		proc;
} ShelCommand;


/**
 * utility functions 
 */
extern int bld_shell_exec_cmd(int argc, char * argv[], ShelCommand cmd_list[]);
extern int bld_shell_simple_help(ShelCommand cmd_list[]);

/**
 * sub command entry functions 
 */
extern int bld_shell_show(int argc, char ** argv);
extern int bld_shell_test(int argc, char ** argv);

#endif // __BOOTLOADER_SHELL_H__

