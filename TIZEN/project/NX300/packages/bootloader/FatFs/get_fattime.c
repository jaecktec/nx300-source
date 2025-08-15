// get_fattime.c
//

#include "integer.h"
#include "diskio.h"
#include "typedef.h"


/* Real Time Clock */
volatile char rtcYear = 108, rtcMon = 12, rtcMday = 04, rtcHour, rtcMin, rtcSec;


/*---------------------------------------------------------*/
/* User Provided Timer Function for FatFs module           */
/*---------------------------------------------------------*/
/* This is a real time clock service to be called from     */
/* FatFs module. Any valid time must be returned even if   */
/* the system does not support a real time clock.          */
DWORD get_fattime ()
{
	DWORD tmr =
		(((DWORD)rtcYear - 80) << 25) |
		((DWORD)rtcMon << 21) |
		((DWORD)rtcMday << 16) |
		(WORD)(rtcHour << 11) |
		(WORD)(rtcMin << 5) |
		(WORD)(rtcSec >> 1);

	return tmr;
}
