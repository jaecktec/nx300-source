#ifndef __config_h__
#define __config_h__

#if 0
#ifdef _PDOT_CONFIG_
#include <pconfig.h>
#include <firmware.h>
#endif
#endif

#if defined(CONFIG_PROJECT_NX300)
#define VERSION				"v0.50"
#define DATE				"2013.03.11"
#define SLP_FW_NAME			"nx300.bin"

#elif defined(CONFIG_PROJECT_NX2000)
#define VERSION				"v0.16"
#define DATE				"2013.02.27"
#define SLP_FW_NAME			"nx2000.bin"

#elif defined(CONFIG_PROJECT_GALAXYNX)
#define VERSION				"v0.01"
#define DATE				"2012.11.01"
#define SLP_FW_NAME			"galaxynx.bin"

#elif defined(CONFIG_PROJECT_NX1)
#define VERSION				"v0.01"
#define DATE				"2012.11.01"
#define SLP_FW_NAME			"nx1.bin"

#else
#define VERSION				"v0.01"
#define DATE				"2012.11.01"
#define SLP_FW_NAME			"slp.bin"
#endif

#define VERSION_LEN			5	
#define DATE_LEN			10


#define DDR3_533MHZ		0
#define DDR3_400MHZ		1
#define LPDDR2_533MHZ		2
#define LPDDR2_500MHZ		3
#define LPDDR2_480MHZ		4
#define LPDDR2_400MHZ		5


#if defined(CONFIG_DDR3_400MHZ)
#define DDR_TYPE_DEF		DDR3_400MHZ
#elif defined(CONFIG_DDR3_533MHZ)
#define DDR_TYPE_DEF		DDR3_533MHZ
#elif defined(CONFIG_LPDDR2_400MHZ)
#define DDR_TYPE_DEF		LPDDR2_400MHZ
#elif defined(CONFIG_LPDDR2_480MHZ)
#define DDR_TYPE_DEF		LPDDR2_480MHZ
#elif defined(CONFIG_LPDDR2_500MHZ)
#define DDR_TYPE_DEF		LPDDR2_500MHZ
#elif defined(CONFIG_LPDDR2_533MHZ)
#define DDR_TYPE_DEF		LPDDR2_533MHZ
#else
#define DDR_TYPE_DEF		LPDDR2_533MHZ
#endif


//#define ARM_800Mhz
//#define ARM_700Mhz
//#define ARM_600Mhz
//#define ARM_500Mhz
//#define ARM_400Mhz
//#define ARM_200Mhz

#define NAND_PARTITION_1 \
	"mtdparts=drime4-nand:"\
	"128k(ipl),"\
	"128k(pnlbl),"\
	"128k(reserved0),"\
	"10m(kernel),"

#define NAND_PARTITION_2 \
	"(platform_img),"

#define NAND_PARTITION_3 \
	"(reserved1),"\
	"5m(rw_volume),"\
	"10m(adj_volume),"

#define NAND_PARTITION_4 \
	"(reserved2),"\
	"40m(snapshot_img),"\
	"-(reserved3)"

#endif //__config_h__
