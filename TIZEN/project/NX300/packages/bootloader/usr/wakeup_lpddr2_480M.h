/******************************************************************************
* @file    wakeup_lpdddr2_480M.h
* @brief   LPDDR2 PPON(warmboot) Setting for D4 ES 
* @author  geunjae.yu@samsung.com
* @note    Target SDRAM Freq : 480MHz
* 	   Base Version  0.92
*
* @history 
*          20120305 : Optimize timimg 
*          20120305 : modify 0x50000010:0x200000F4->0x000000F4 Bit29 1->0
*                     (ddrphy value)
******************************************************************************/

{
#if 1	// Default SYSPLL1 533Mhz
	//  PLL Change
	__REGw(0x50010004) = 0x00000000;
	__REGw(0x30110000) = 0x00000008;
	//__REGw(0x30120030) = 0x23B08001;	// 400Mhz
	__REGw(0x30120030) = 0x24708001;	// 480Mhz
	//__REGw(0x30120030) = 0x24A08001;	// 500Mhz
	//__REGw(0x30120030) = 0x24f08001;	// 533Mhz
	__REGw(0x30110000) = 0x00000000;
	__REGw(0x50010004) = 0x00000003;
	DelayMicrosecond(200);			// PLL stable time 200u
#endif	
	//; check SYSPLL1 & DDR_CON CLOCK_Hz
	//; check Stable power & clock

	__REGw(0x5000001c) = 0x000000f4;
	__REGw(0x50000018) = 0x0010100A;
	__REGw(0x50000018) = 0x0010100B;	// PHY : DLL Start (ctrl_start = 0x1)
	__REGw(0x50000044) = 0x80073531;
	__REGw(0x50000044) = 0x80073533;	// PHY : ZQ calibratin Start (ctrl_zq_start = 0x1)

	__REGw(0x50000000) = 0x00ff40CA;
	__REGw(0x50000004) = 0x00202500;
	__REGw(0x50000008) = 0xC0E01323;
	__REGw(0x5000000C) = 0xC0E01323;
	__REGw(0x50000014) = 0xff000000;
	__REGw(0x50000028) = 0xffff00ff;
	__REGw(0x50000030) = 0x000001D3;
	__REGw(0x50000034) = 0x3F5B97D5;
	__REGw(0x50000038) = 0x48480408;
	__REGw(0x5000003C) = 0x64440485;
	
#if 1
	while((*(v_u32*)(0x50000040) & 0x00030000) == 0x0);
	//if((*(v_u32*)(0x50000040) & 0x00020000) != 0x0); //ERROR
	//else if((*(v_u32*)(0x50000040) & 0x00010000) != 0x0); //OK

	while((*(v_u32*)(0x50000040) & 0x00000003) != 0x3);
#else	
	DelayMillisecond(20);//wait 0.02s
#endif

	__REGw(0x5000001c) = 0x000000FC;
	__REGw(0x5000001c) = 0x000000F4;
	
	__REGw(0x50000000) = 0x00ff40EA;	// CON:Auto refresh on
	__REGw(0x50000010) = 0x01000000;	// Precharge all
	__REGw(0x50000010) = 0x04000000;	// Self refresh enter

	// gpio 10ch, 5bit 0 -> 1 for DDR setting   //////////////////////
	__REGw(0x3005a400) = 0x00000020;
	__REGw(0x3005a3fc) = 0x00000020;
	//////////////////////////////////////////////////////////////////
	
	__REGw(0x50000010) = 0x08000000;	// Self refresh exit
	DelayMicrosecond(1);			// wait more than 270ns
	//__REGw(0x50000010) = 0x0B000000;	// ZQ CAL-> No need in LPDDR
	//DelayMicrosecond(1);			// wait over 512 cycle
	__REGw(0x50000010) = 0x07000000;	// NOP
	__REGw(0x50000010) = 0x07000000;	// NOP

	uart_puts(">>>> Warkeup from self-refresh (480MHz)\n");	
}


