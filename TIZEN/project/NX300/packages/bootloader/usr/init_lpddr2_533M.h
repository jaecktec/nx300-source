/******************************************************************************
* @file    init_lpdddr2_533M.h
* @brief   LPDDR2 Initialization for D4 ES 
* @author  geunjae.yu@samsung.com
* @note    Target SDRAM Freq : 533MHz
* 	   Base Version  0.92
*
* @history 
*          20120305 : Optimize timimg 
******************************************************************************/

{	/*Start*/
	int ret = DDR_DQ_CAL_OK;
	u32 tmp;
	
	// CMU DDR 40.5MHz
	tmp = __REGw(0x30120000);
	__REGw(0x30120000) = (tmp&(0xFFFFFFFB))|(0x00000002);
	__REGw(0x30120028)|= 0x00000001;

#if 0	// Default SYSPLL1 533Mhz
	//  PLL Change
	__REGw(0x50010004) = 0x00000000;	// DDR Clock gating
	__REGw(0x30110004) = __REGw(0x30110004)|0x00000008;	// RST_SYSPLL1 
	//__REGw(0x30120030) = 0x27690001;	// 400Mhz
	//__REGw(0x30120030) = 0x25c8a001;	// 500Mhz
	__REGw(0x30120030) = 0x24f08001;	// 533Mhz
	__REGw(0x30110004) = __REGw(0x30110004)&(~0x00000008);
	__REGw(0x50010004) = 0x00000003;
	DelayMicrosecond(75);			// PLL stable time 200u
#endif

	// Setting For 40MHz 
	__REGw(0x50000018) = 0x8010100E;	// ManSet DDRPHY_DLL
	__REGw(0x50000018) = 0x8010100F;
	__REGw(0x50000018) = 0x8010100E;
	__REGw(0x50000018) = 0xFF10100C;
	__REGw(0x50000024) = 0x3F3F3F3F;

	__REGw(0x5000001C) = 0x00800004;
	__REGw(0x5000001C) = 0x0080000C;
	__REGw(0x5000001C) = 0x00800004;

	__REGw(0x50000000) = 0x0FFF201A;
	__REGw(0x50000004) = 0x00202500;
	__REGw(0x50000008) = 0xC0E01323;
	__REGw(0x5000000C) = 0xC0E01323;
	__REGw(0x50000014) = 0xFF000000;
	__REGw(0x50000028) = 0xFFFF00FF;
	__REGw(0x50000030) = 0x00000026;
	__REGw(0x50000034) = 0x062330C3;
	__REGw(0x50000038) = 0x23230103;
	__REGw(0x5000003C) = 0x20060235;

	__REGw(0x50000010) = 0x07000000;	// CKE assert
	DelayMicrosecond(200);			//200us over 
	__REGw(0x50000010) = 0x00071FFC;	// RESET MRS (MA:3F OP:FF)
	DelayMicrosecond(1);			// 1us over
	__REGw(0x50000010) = 0x09000000;	// MRR (MA:00)
	
	while(( (__REGw(0x50000054)) & 0x1) == 0x1) { 
		DelayMicrosecond(1);	//wait
		__REGw(0x50000010) = 0x09000000;
	}
	DelayMicrosecond(10);			// 10us over from MRS Reset	
	
	__REGw(0x50000010) = 0x00010BFC;	// Calibration MRS (MA:0A OP:FF)	
	DelayMicrosecond(1);			// 1us over
	__REGw(0x50000010) = 0x00000708;	// nWR MRS (MA:01 OP:C2)
	__REGw(0x50000010) = 0x00000818;	// RL&WL MRS (MA:02 OP:06)
	__REGw(0x50000010) = 0x00000C04;	// I/O MRS (MA:03 OP:04)
	DelayMicrosecond(1);			// wait after set drive strength
	
	// Setting For 533MHz 
	__REGw(0x50000010) = 0x04000000;	// Self Refresh Enter
	DelayMicrosecond(1);			// 1us over

	// CMU DDR 533MHz
	__REGw(0x30120000)&= 0xFFFFFFF9;
	__REGw(0x30120028)|= 0x00000001;

	// ddr setting for 533
	__REGw(0x50000024) = 0x00000000;
	__REGw(0x5000001C) = 0x000000F4;
	__REGw(0x50000018) = 0x0010100A;
	__REGw(0x50000018) = 0x0010100B;
	__REGw(0x50000044) = 0x80073531;			// ddr tuning 2012. 8. 27. by jhkang (0x80073731 -> 0x80073531)
	__REGw(0x50000044) = 0x80073533;			// ddr tuning 2012. 8. 27. by jhkang (0x80073733 -> 0x80073533)
	
	__REGw(0x50000000) = 0x00FF40CA;
	__REGw(0x50000030) = 0x00000207;
	__REGw(0x50000034) = 0x466CA897;
	__REGw(0x50000038) = 0x48480408;
	__REGw(0x5000003C) = 0x6c4B0485;

	tmp = __REGw(0x50000040);
	while(( tmp & 0x00030000) == 0x0) { 
		DelayMicrosecond(1);	//wait
		tmp = __REGw(0x50000040);
	}
	
	if((tmp & 0x00010000) != 0x0) {
		//uart_puts("ZQ Cal. OK\n");
	}
	else {
		uart_puts("ZQ Cal. Error\n");
		ret = DDR_DQ_CAL_FAIL;
	}
	
	tmp = __REGw(0x50000040);
	while(( tmp & 0x00000003) != 0x00000003) { 
		DelayMicrosecond(1);	//wait
		tmp = __REGw(0x50000040);
	}
	
	__REGw(0x5000001C)|= 0x00000008;
	__REGw(0x5000001C)&= 0xFFFFFFF7;

	__REGw(0x50000010) = 0x08000000;
	__REGw(0x50000000) = 0x00FF40EA;
	__REGw(0x50000010) = 0x07000000;
	//DelayMillisecond(1);
	__REGw(0x50000010) = 0x07000000;

	uart_puts("> LPDDR2 Initialized (533MHz)\n"); 

	return ret;
}	/*End*/

