/******************************************************************************
* @file    wakeup_dddr3_400M.h
* @brief   LPDDR2 PPON(warmboot) Setting for D4 ES 
* @author  geunjae.yu@samsung.com
* @note    Target SDRAM Freq : 400MHz
* 	   Base Version  0.92
*
* @history 
*          20120305 : Optimize timimg 
******************************************************************************/

{
	//  PLL Change
	__REGw(0x50010004) = 0x00000000;
	__REGw(0x30110000) = 0x00000008;
	__REGw(0x30120030) = 0x27690001;	// 400Mhz
	//__REGw(0x30120030) = 0x25c8a001;	// 500Mhz
	//__REGw(0x30120030) = 0x24f08001;	// 533Mhz
	__REGw(0x30110000) = 0x00000000;
	__REGw(0x50010004) = 0x00000003;
	DelayMicrosecond(200);			// PLL stable time 200u
	//; check SYSPLL1 & DDR_CON CLOCK_Hz
	//; check Stable power & clock

	__REGw(0x50010100)|= 0x00000001;	// DDR3 memory reset assert
	__REGw(0x5000001c) = 0x200000f5;
	__REGw(0x50000018) = 0x0010100A;
	__REGw(0x50000018) = 0x0010100B;	// PHY : DLL Start (ctrl_start = 0x1)
	__REGw(0x50000044) = 0x80073131;													// ddr tuning(drv strength) 2013. 2. 22. by Peter (0x80073431 -> 0x80073131)
	__REGw(0x50000044) = 0x80073133;	// PHY : ZQ calibratin Start (ctrl_zq_start = 0x1)			// ddr tuning(drv strength) 2013. 2. 22. by Peter (0x80073433 -> 0x80073133)

	__REGw(0x50000000) = 0x00ff301A;
	__REGw(0x50000004) = 0x00302600;
	__REGw(0x50000008) = 0xC0E01323;
	__REGw(0x5000000C) = 0xC0E01323;
	__REGw(0x50000014) = 0xff000000;
	__REGw(0x50000028) = 0xffff00ff;
	__REGw(0x5000002C) = 0x00004029;
	__REGw(0x50000030) = 0x0000040F;
	__REGw(0x50000034) = 0x564886D4;
	__REGw(0x50000038) = 0x48470607;
	__REGw(0x5000003C) = 0x62000D3C;
	
#if 1
	while((*(v_u32*)(0x50000040) & 0x00030000) == 0x0);
	//if((*(v_u32*)(0x50000040) & 0x00020000) != 0x0); //ERROR
	//else if((*(v_u32*)(0x50000040) & 0x00010000) != 0x0); //OK

	while((*(v_u32*)(0x50000040) & 0x00000003) != 0x3);
#else	
	DelayMillisecond(20);//wait 0.02s
#endif

	__REGw(0x5000001c) = 0x200000FD;
	__REGw(0x5000001c) = 0x200000F5;
	
	__REGw(0x50000000) = 0x00ff403A;	// CON:Auto refresh on
	__REGw(0x50000004) = 0x01302600;	// CON:ZQCS en
	__REGw(0x50000010) = 0x01000000;	// Precharge all
	__REGw(0x50000010) = 0x04000000;	// Self refresh enter

	// gpio 10ch, 5bit 0 -> 1 for DDR setting   //////////////////////
	__REGw(0x3005a400) = 0x00000020;
	__REGw(0x3005a3fc) = 0x00000020;
	//////////////////////////////////////////////////////////////////
	
	__REGw(0x50000010) = 0x08000000;	// Self refresh exit
	DelayMicrosecond(1);			// wait more than 270ns
	__REGw(0x50000010) = 0x0B000000;	// ZQ CAL
	DelayMicrosecond(1);			// wait over 512 cycle
	__REGw(0x50000010) = 0x07000000;	// NOP

	uart_puts(">>>> Warkeup from self-refresh (400MHz)\n");	
}


