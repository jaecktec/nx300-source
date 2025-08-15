/******************************************************************************/
/**
* @file		ADE_PhotoEditor_Interface.h
* @brief		Photo Editor interface functions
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
* @date		2012/07/20 Draft
*******************************************************************************/
#ifndef _ADE_PHOTOEDITORINTERFACE_H_
#define  _ADE_PHOTOEDITORINTERFACE_H_

int ADE_PhotoEditor_AutoAdjustment(ADE_Image* pADEImgInfo, std::vector<int> level);
int ADE_PhotoEditor_AdjustRGB(ADE_Image* pADEImgInfo, std::vector<int> level);
int ADE_PhotoEditor_Exposure(ADE_Image* pADEImgInfo, std::vector<int> level);
int ADE_PhotoEditor_Hue(ADE_Image* pADEImgInfo, std::vector<int> level);
int ADE_PhotoEditor_Temperature(ADE_Image* pADEImgInfo, std::vector<int> level);

#endif

