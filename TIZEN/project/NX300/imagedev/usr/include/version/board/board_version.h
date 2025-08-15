///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Copyright (c) Samsung Electronics Co., LTD., All Rights Reserved.
//!@file				board_version.h
//!@brief				System Version Information
//!@note				System Version Information<br>
//!					F/W, H/W (Board), ... etc. Version
//!@author			Jeon, Seungchul
//!@date				Modification<br>
//					2012/08/11	First Draft.<br>
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#ifndef __BOSARD_VERSION_h__
#define __BOSARD_VERSION_h__

#define CONFIG_NX300_PR3_BOARD

#define D_TIMING_TICK_INIT			0	//Set TimeTick
#define D_TIMING_TICK_SET			1	//Set TimeTick
#define D_TIMING_TICK_SAVE			2	//Stop/Save To System Log
#define D_TIMING_TICK_FILE			3	//Stop/Save To SD-Card


#ifdef __cplusplus
extern "C" {
#endif


#if defined (CONFIG_PROJECT_GALAXYNX)
typedef enum {
	eBdVer_ES1 = 0,
	eBdVer_ES2,
	eBdVer_PDI2,
	eBdVer_PDI1,
	eBdVer_DV1,
	eBdVer_PV2,
	eBdVer_PR1,
	eBdVer_Max
}	EBdVersion;
#else
typedef enum
{
	eBdVer_ES1 = 5,
	eBdVer_DV1,
	eBdVer_DV2,
	eBdVer_DV3,
	eBdVer_DV4,
	eBdVer_DV5,
	eBdVer_PV1,
	eBdVer_PV1B,
	eBdVer_PV2,
	eBdVer_PV3,
	eBdVer_PV4,
	eBdVer_PV5,
	eBdVer_PR1,
	eBdVer_PR1B,
	eBdVer_PR2,
	eBdVer_PR3,
	eBdVer_RSV,
	eBdVer_Max
} EBdVersion;
#endif

typedef enum 
{
	ePrjId_Unknown = 0,
	ePrjId_NX300,
	ePrjId_NX2000,
	ePrjId_GalaxyNX,
	ePrjId_Max

} EProjectId;

typedef enum 
{
	eSwDbgPort_P0 = 0,
	eSwDbgPort_P1,
	eSwDbgPort_Max

} ESwDbgPort;

typedef enum 
{
	eSwDbgPortCtrlMode_Default = 0,
	eSwDbgPortCtrlMode_BootTrace,
	eSwDbgPortCtrlMode_Max

} ESwDbgPortCtrlMode;

typedef enum
{
	eGPIOName = 0, 

	/*Lens*/
	eGPIO_LENS_SYNC_EN1 = 0x01,		
	eGPIO_LENS_SYNC_EN2,		
	eGPIO_LENS_DET,			
	eGPIO_LENS_SCK,			
	eGPIO_LENS_DIN,			
	eGPIO_LENS_DOUT,			
	eGPIO_LENS_RB,				
	eGPIO_LENS_3_3V_ON,		
	eGPIO_LENS_5_0V_ON,		

	/*Sensor*/
	eGPIO_SENSOR_RESET = 11,
	eGPIO_SENSOR_POWER_CNT1,
	eGPIO_SENSOR_POWER_CNT2,
	eGPIO_SENSOR_POWER_CNT3,
	eGPIO_SENSOR_OSC_EN,

	/*D4C*/
	D4C_RST_GPIO_PIN	= 21,
	D4C_INTERRUPT_GPIO_PIN,
	D4C_CORE_ON_GPIO_PIN,
	D4C_AN_ON_GPIO_PIN,
	D4C_IO_ON_GPIO_PIN,
	D4C_SPI_RST_GPIO_PIN,
	D4C_REQ_DPC_PIN,
	D4C_EFS_RESET_PIN,

	/*Shutter*/
	eGPIO_SH_POWER	 	= 31,		
	eGPIO_SH_PI1,		
	eGPIO_SH_PI2,			
	eGPIO_SH_MG1,			
	eGPIO_SH_MG2,			
	eGPIO_SH_MOT1,			
	eGPIO_SH_MOT2,				
	eGPIO_SH_ACT1,		
	eGPIO_SH_ACT2,
	eGPIO_SH_XSW,

	/*Test Port*/
	eGPIO_TEST_PORT_A	= 41,
	eGPIO_TEST_PORT_B,
	eGPIO_TEST_PORT_C,
	
	eGPIONameMax,
}EGpioName;


typedef enum
{
	eChanel_Num = 0,
	/*Lens*/
	eLens_SPI_Ch,
	/*Sensor*/
	eSensor_SPI_Ch,
	/*D4C*/
	eD4C_SPI_Ch,
#if defined (CONFIG_PROJECT_GALAXYNX)
	eAP2ISP_I2C_Ch,
#endif

	eChanel_Num_Max,
}EComChannel;

extern EBdVersion get_board_version(void);
extern int get_gpio_number(EGpioName name);
extern int get_com_channel(EComChannel ch);
extern void display_board_info(void);
extern const char *get_project_name();
extern const EProjectId get_project_id();
extern const char *get_fw_version_full();
extern const char *get_fw_version_user();
extern const char *get_board_version_name();
extern int set_sw_dbg_sigout(ESwDbgPort eOutPort, int iOutData, ESwDbgPortCtrlMode eCtrlMode);
extern void set_micom_pmode(int onoff);
extern int get_micom_version(void);
extern int set_timing_marker(int type, char* pLabel);

#ifdef __cplusplus
}
#endif

#endif // __BOSARD_VERSION_h__

