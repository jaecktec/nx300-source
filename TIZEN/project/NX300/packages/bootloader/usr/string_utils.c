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
#include "config.h"
#include "string_utils.h"

int strlen(const char *psrc)
{
	const char *iter;

	for (iter = psrc; *iter; iter++);

	return iter - psrc;
}



int strcmp(const char * source, const char * dest)
{
	while (*dest == *source)
	{
		if (*(source++) == 0)
		{
			return 0;
		}

		dest++;
	}

	if (*dest < *source)
	{
			return -1;
	}

	return 1;
}

char * strchr(const char *s, int c)
{
	int len =0;
	while (*s && (len < 512))
	{
		if (*s == c)
			return (char *)s;
		s++;
		len++;
	}
	
	return NULL;
}

void strcpy(char *dest, const char *src)
{
	while ((*(dest++) = *(src++)) != 0);
	
}

char *strcat(char *dest, const char *src)
{
	char *tmp = dest;

	while (*dest)
		dest++;
	while ((*(dest++) = *(src++)) != 0)
		;
	return tmp;
}

int atoi(char * str)
{
	if (str == NULL)
		return 0;

    unsigned long thisVal = 0, tVal;
    char   x;
    char * thisStr = (char*)str;

	// Process hex characters.
	if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
	{
		thisStr = (thisStr+2);
	    while ( *thisStr )
	    {
	        // Do uppercase conversion if necessary.
	        x = *thisStr;
	        if (( x >= 'a') && ( x <= 'f')) 
	            x &= ~0x20;

	        // Check for valid digits.
	        if ( !((( x >= '0') && (x <= '9')) || (( x >= 'A') && ( x <= 'F'))))
	            break;

	        // Hex ASCII to binary conversion.
	        tVal = x - '0';
	        if ( tVal > 9 )
	            tVal -= 7;

	        thisVal = (thisVal * 16) + tVal;

	        thisStr++;
	    }
	}
	else
	{
	    while ( *thisStr )
	    {
	        // Do uppercase conversion if necessary.
	        x = *thisStr;
	        // Check for valid digits.
	        if (!(( x >= '0') && (x <= '9')) )
	            break;

	        // Hex ASCII to binary conversion.
	        tVal = x - '0';

	        thisVal = (thisVal * 10) + tVal;

	        thisStr++;
	    }
	}


    // Return updated pointer and decoded value.
	return (int)thisVal;
}

