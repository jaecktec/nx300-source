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

#ifndef __STRING_UTILS_H__
#define __STRING_UTILS_H__

extern int strlen(const char *psrc);
extern int strcmp(const char * source, const char * dest);
extern void strcpy(char *dest, const char *src);
extern char *strcat(char *dest, const char *src);
extern char * strchr(const char *s, int c);
extern int atoi(char * str);

#endif // __STRING_UTILS_H__

