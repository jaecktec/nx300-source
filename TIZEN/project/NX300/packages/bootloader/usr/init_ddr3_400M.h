/******************************************************************************
* @file    init_ddr3_400M.h
* @brief   DDR3 Initialization for D4 ES 
* @author  geunjae.yu@samsung.com
* @note    Target SDRAM Freq : 400MHz
* 	   Base Version  0.92
*
* @history 
*          20120305 : Optimize timimg 
******************************************************************************/

{	/*Start*/
	int ret = DDR_DQ_CAL_OK;
	u32 tmp;

	//  PLL Change
	__REGw(0x50010004) = 0x00000000;
	__REGw(0x30110000) = 0x00000008;


	//__REGw(0x30110004) = __REGw(0x30110004)|0x00000008;	// RST_SYSPLL1
	__REGw(0x30120030) = 0x27690001;	// 400Mhz
	//__REGw(0x30120030) = 0x25c8a001;	// 500Mhz
	//__REGw(0x30120030) = 0x24f08001;	// 533Mhz

	__REGw(0x30110000) = 0x00000000;
	//__REGw(0x30110004) = __REGw(0x30110004)&(~0x00000008);
	__REGw(0x50010004) = 0x00000003;
	DelayMicrosecond(75);			// PLL stable time 533->400 75u

	// ddr setting 
	//__REGw(0x50000020) = 0x00000000;	// read offet
	//__REGw(0x50000024) = 0x00000000;	// write offet
	__REGw(0x50010100) = 0x00000000;	// reset
	__REGw(0x50010100) = 0x00000001;
	DelayMicrosecond(1);			// reset stable time

	__REGw(0x5000001C) = 0x200000F5;	
	
	__REGw(0x50000018) = 0x0010100A;		
	__REGw(0x50000018) = 0x0010100B;	// DLL Start
	
	__REGw(0x50000044) = 0x80073131;										// ddr tuning(drv strength) 2013. 2. 22. by Peter (0x80073631 -> 0x80073131)
	__REGw(0x50000044) = 0x80073133;	// ZQ Calibration start 					// ddr tuning(drv strength) 2013. 2. 22. by Peter (0x80073633 -> 0x80073133)

	__REGw(0x50000000) = 0x00FF401A;		
	__REGw(0x50000004) = 0x00302600;		
	__REGw(0x50000008) = 0xC0E01323;		
	__REGw(0x5000000C) = 0xC0E01323;		
	__REGw(0x50000014) = 0xFF000000;		
	__REGw(0x50000028) = 0xFFFF00FF;		
	__REGw(0x5000002C) = 0x00004029;		

	__REGw(0x50000030) = 0x0000040F;
	__REGw(0x50000034) = 0x564886D4;		
	__REGw(0x50000038) = 0x48470607;		
	__REGw(0x5000003C) = 0x62000D3C;		

	tmp = __REGw(0x50000040);
	while(( tmp & 0x00030000) == 0x0) { 
		DelayMillisecond(10);
		tmp = __REGw(0x50000040);
	}
	
	if((tmp & 0x00020000) != 0x0) {
		uart_puts("ZQ Cal. Error\n");
		ret = DDR_DQ_CAL_FAIL;
	}
	else if((tmp & 0x00010000) != 0x0) {
		//uart_puts("ZQ Cal. OK\n");
	}
	else {
		uart_puts("ZQ Cal. Error\n");
		ret = DDR_DQ_CAL_FAIL;
	}
	
	tmp = __REGw(0x50000040);
	while(( tmp & 0x00000003) != 0x00000003) { 
		DelayMillisecond(10);
		tmp = __REGw(0x50000040);
	}					// DLL Locked
							

	__REGw(0x5000001C) = 0x200000FD;	// PHY : fp_resync set
	__REGw(0x5000001C) = 0x200000F5;	// PHY : fp_resync clear
	DelayMicrosecond(500);			// ResetÀÎ°¡ÈÄ 500us

	__REGw(0x50000010) = 0x07000000;	// chip0 Deselect	
	DelayMicrosecond(170);			// 170ns (tXPR)

	__REGw(0x50000010) = 0x00020008;	// chip0 MR2
	__REGw(0x50000010) = 0x00030000;	// chip0 MR3
	__REGw(0x50000010) = 0x00010002;	// chip0 MR1
	__REGw(0x50000010) = 0x00000930;	// chip0 MR0
	DelayMicrosecond(1);			// wait more than 12 Cycles

	__REGw(0x50000010) = 0x0A000000;	// chip0 ZQ Init	
	DelayMicrosecond(10);			// wait more than 512 Cycles from MR0 

	__REGw(0x50000010) = 0x07000000;	// chip0 NOP	
	DelayMicrosecond(10);			// wait more than 512 Cycles from ZQ init

	__REGw(0x50000000) = 0x00FF403A;	// Auto Refresh on

	__REGw(0x50000004) = 0x01302600;	// ZQCS en

	uart_puts("> DDR3 Initialized (400MHz)\n"); 

	return ret;
}	/*End*/

