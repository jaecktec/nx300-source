// dwcmob_inc.h
//

#ifndef _SDMMC_INC_H
#define _SDMMC_INC_H

#ifdef __cplusplus
extern "C" {
#endif


#include "BoardConfig.h"
#include "typedef.h"
#include "board_primitive_api.h"
#include "tff.h"
#include "diskio.h"

#include "dwcmob_api.h"
//#include "mmc_api.h"
#include "mmc_cmd.h"
#include "sd_api.h"
#include "sd_cmd.h"

#include "synopmob_bus.h"


//#define _CMD_RESP_DEBUG
//#define _R1_STATUS_DEBUG
//#define _STATUS_DEBUG

//#define _FUNC_DEBUG
//#define _WAIT_DEBUG
//#define _RESP_DEBUG
//#define _DATA_DEBUG
//#define _STATE_DEBUG

#ifdef _FUNC_DEBUG
	#define FDEBUG		printf
#else
	#define FDEBUG		dwcmob_null_printf
#endif
#ifdef _WAIT_DEBUG
	#define WDEBUG		printf
#else
	#define WDEBUG		dwcmob_null_printf
#endif
#ifdef _RESP_DEBUG
	#define RDEBUG		printf
#else
	#define RDEBUG		dwcmob_null_printf
#endif
#ifdef _DATA_DEBUG
	#define DDEBUG		printf
#else
	#define DDEBUG		dwcmob_null_printf
#endif
#ifdef _STATE_DEBUG
	#define SDEBUG		printf
#else
	#define SDEBUG		dwcmob_null_printf
#endif


/* Some useful macros */
	/* Bit check */
#define BIT_IS_SET(ref,bit)				((ref&bit)==bit?1:0)
#define BIT_IS_RESET(ref,bit)			((ref&bit)==0?1:0)
#define BIT_IS_CLEARED(ref,bit)			((ref&bit)==0?1:0)

/* Function definitions from WinBase.h */
#define EqualMemory(Destination,Source,Length)		(!memcmp((Destination),(Source),(Length)))
#define MoveMemory(Destination,Source,Length)		memmove((Destination),(Source),(Length))
#define CopyMemory(Destination,Source,Length)		memcpy((Destination),(Source),(Length))
#define FillMemory(Destination,Length,Fill)			memset((Destination),(Fill),(Length))
#define ZeroMemory(Destination,Length)				memset((Destination),0,(Length))


/* Definitions from Microsoft Visual C++ */
	/* Type definitions from BaseTsd.h */
typedef unsigned long		ULONG_PTR;
typedef ULONG_PTR			DWORD_PTR;

/* Definitions from WinDef.h */
#define MAKEWORD(a, b)      ((WORD)(((BYTE)(((DWORD_PTR)(a)) & 0xff)) | ((WORD)((BYTE)(((DWORD_PTR)(b)) & 0xff))) << 8))
#define MAKELONG(a, b)      ((LONG)(((WORD)(((DWORD_PTR)(a)) & 0xffff)) | ((DWORD)((WORD)(((DWORD_PTR)(b)) & 0xffff))) << 16))
#define LOWORD(l)           ((WORD)(((DWORD_PTR)(l)) & 0xffff))
#define HIWORD(l)           ((WORD)((((DWORD_PTR)(l)) >> 16) & 0xffff))
#define LOBYTE(w)           ((BYTE)(((DWORD_PTR)(w)) & 0xff))
#define HIBYTE(w)           ((BYTE)((((DWORD_PTR)(w)) >> 8) & 0xff))

/* Added on October 7th */
#define LONIBBLE(b)			((BYTE)(((DWORD_PTR)(b)) & 0x0F))
#define HINIBBLE(b)			((BYTE)((((DWORD_PTR)(b)) >> 4) & 0x0F))


/* Function definitions */
#define Delay_ms(millisec)			DelayMillisecond(millisec)
#define Delay_us(microsec)			DelayMicrosecond(microsec);



/* External variables */


#ifdef __cplusplus
}
#endif

#endif  // _SDMMC_INC_H
