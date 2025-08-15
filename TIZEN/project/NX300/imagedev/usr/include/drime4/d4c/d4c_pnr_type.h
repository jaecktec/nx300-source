/**
 * @file d4c_pnr_type.h
 * @brief DRIMe4 Companion PNR enumeration & structure
 * @author Kyounghwan Moon <kh.moon@samsung.com>
 *
 * <B><I>
 * Copyright 2012 by Samsung Electronics, Co., LTD.,
 * 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyeonggi-Do, Korea 443-742
 * All rights reserved.
 *
 * This software is the confidential and proprietary information
 * of Samsung Electronics Co., LTD. ("Confidential Information"). You
 * shall not disclose such Confidential Information and shall use
 * it only in accordance with the terms of the license agreement
 * you entered into with Samsung.</I></B>
 */

#ifndef _D4C_PNR_USER_TYPE_DEF_H_
#define _D4C_PNR_USER_TYPE_DEF_H_

/******************************************************************************/
/*                                Enumeration                                 */
/******************************************************************************/

enum pnr_onoff {
	PNR_OFF = 0,
	PNR_ON  = 1
};

enum pnr_op_mode {
	PNR_OP_DISABLE = 0,
	PNR_OP_ENABLE  = 1
};

/******************************************************************************/
/*                                Structure                                   */
/******************************************************************************/

struct d4c_pnr_ob_info {
	unsigned int 	is_ob_left;
	unsigned int 	is_ob_top;
	unsigned int 	h_ob;
	unsigned int 	v_ob;
};

struct d4c_pnr_ctrl_info {
	unsigned int 	nSigCtrl;		/* nSigCtrl   */ /*[5:0] bit : nSig Ratio, nSigWide = nSig*(nSigWideCtrl/4) */
	unsigned int 	nHvsAtMidR;		/* nHvsAtMidR */ /*[5:0] bit : */
	unsigned int 	nHvsAtMaxR;		/* nHvsAtMaxR */ /*[5:0] bit : */
	unsigned int 	nHvsAtMidG;		/* nHvsAtMidG */ /*[5:0] bit : */
	unsigned int 	nHvsAtMaxG;		/* nHvsAtMaxG */ /*[5:0] bit : */
	unsigned int 	nHvsAtMidB;		/* nHvsAtMidB */ /*[5:0] bit : */
	unsigned int 	nHvsAtMaxB;		/* nHvsAtMaxB */ /*[5:0] bit : */
	unsigned int 	NClk; 		 	/* NClk	      */ /*[3:0] bit : PNR  Latency Clock */
	unsigned int 	nWeightDCh;		/* nWeightDCh */ /*[5:0] bit : */
	unsigned int 	nCntThd0; 	 	/* nCntThd0   */ /*[3:0] bit : */
	unsigned int 	nCntThd1; 	 	/* nCntThd1   */ /*[3:0] bit : */
	unsigned int 	nCntThd2; 	 	/* nCntThd2   */ /*[3:0] bit : */
	unsigned int 	nLevThd1; 	 	/* nLevThd1   */ /*[3:0] bit : */
	unsigned int 	nLevThd2; 	 	/* nLevThd2   */ /*[3:0] bit : */
	unsigned int 	nHvsAtMinR;		/* nHvsAtMinR */ /*[11:0] bit : */
	unsigned int 	nHvsMidR; 	 	/* nHvsMidR   */ /*[11:0] bit : */
	unsigned int 	nHvsAtMinG;		/* nHvsAtMinG */ /*[11:0] bit : */
	unsigned int 	nHvsMidG; 	 	/* nHvsMidG   */ /*[11:0] bit : */
	unsigned int 	nHvsAtMinB;		/* nHvsAtMinB */ /*[11:0] bit : */
	unsigned int 	nHvsMidB; 	 	/* nHvsMidB   */ /*[11:0] bit : */
	unsigned int 	BlendPos; 	 	/* BlendPos   */ /*[8:0] bit : */
	unsigned int 	BlendNeg; 	 	/* BlendNeg   */ /*[8:0] bit : */
};

struct d4c_pnr_info {
	struct d4c_pnr_ob_info ob_info;
	struct d4c_pnr_ctrl_info ctrl_info;
};

#endif /* _D4C_PNR_USER_TYPE_DEF_H_ */

