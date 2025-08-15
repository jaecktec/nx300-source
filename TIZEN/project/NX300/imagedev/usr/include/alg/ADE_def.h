/******************************************************************************/
/**
* @file		ADE_DEF.h
* @brief		Custom Varible and Function Definitions
* @Copyright 
* <B><I>
* Copyright 2011 by DSC R&D Group, SEC, Co., LTD.,<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of SEC, Co., LTD.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
* 
* @author	greatjp
* @date		2011/12/13 Draft
*******************************************************************************/
#ifndef ADE_DEF_H_
#define ADE_DEF_H_

#ifndef NULL
#define NULL    0
#endif

/** Custom Definitions */

/** Enumeration */
typedef enum _Effect_mode
{
	eADE_NONE 				= 0,
	eADE_SMARTFILTER		= 1,
	eADE_SELECTIVECOLOR	= 2,
	eADE_SPLITSHOT		= 3,
	eADE_SMARTART			= 4,
	eADE_SMARTMANUAL		= 5,
	eADE_HDR				= 6,
	eADE_MFNR				= 7,
} eEffect_mode;

#endif

