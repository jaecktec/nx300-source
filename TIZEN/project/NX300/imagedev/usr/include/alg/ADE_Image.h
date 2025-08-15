/******************************************************************************/
/**
* <B><I>
* Copyright 2012 by DSC R&D Group, SEC, Co., LTD.,<br>
* 416, Maetan-3Dong, Yeongtong-Gu, Suwon-City, Gyungki-Do, Korea. All rights reserved.<br>
* <br>This software is the confidential and proprietary information of SEC, Co., LTD.
*  ("Confidential Information").<br>
* You shall not disclose such Confidential Information and shall use it only in
* accordance with the terms of the license agreement you entered into with Samsung.
* <br><br></I></B>
*
* @file		ADE_Image.h
* @brief		
* @author	sk.sk.kim
* @date		2012/04/18 
*******************************************************************************/
#ifndef _ADE_IMAGE_H_
#define _ADE_IMAGE_H_

#include "ADE_TypeDefs.h"

class ADE_Image
{
private:
/**  
    --> eADE_YCC_422&eADE_C_PACKED&eADE_PROGRASSIVE 기준으로 설명
	|----------Stride--|
	|--- Width  ---|       |
even	| Y  Y   Y  Y   Y  Y |       |-----
odd	| Y  Y   Y  Y   Y  Y |       |  Height
even	| Y  Y   Y  Y   Y  Y |       |  
odd	| Y  Y   Y  Y   Y  Y |       |-----
even	| CbCrCbCrCbCr|       |
odd	| CbCrCbCrCbCr|       |
even	| CbCrCbCrCbCr|       |
odd	| CbCrCbCrCbCr|       |

*/
    sADEImgSize ImgSize;

	sADEYccAddr Source;	
	
	sADEYccAddr Destination;	

	sADEYccAddr Working1;	

	sADEYccAddr Working2;	
		
	sADEPixelType YccType;

	sADEImgSize Dst_ReSize;

	void (*m_CacheFlush)(unsigned int addr, unsigned int size);
	
public:		
	ADE_Image();
	ADE_Image(sADEImgSize Size, sADEYccAddr Src, sADEYccAddr Dst, sADEPixelType type);
	ADE_Image(sADEImgSize Size, sADEYccAddr Src, sADEYccAddr Dst, unsigned int Work1Address, sADEPixelType type);
	ADE_Image(sADEImgSize Size, sADEYccAddr Src, sADEYccAddr Dst, unsigned int Work1Address, unsigned int Work2Address, sADEPixelType type);
	ADE_Image(sADEImgSize Size, unsigned int SrcAddress, unsigned int DstAddress, sADEPixelType type);
	ADE_Image(sADEImgSize Size, unsigned int SrcAddress, unsigned int DstAddress, unsigned int Work1Address, sADEPixelType type);
	ADE_Image(sADEImgSize Size, unsigned int SrcAddress, unsigned int DstAddress, unsigned int Work1Address, unsigned int Work2Address, sADEPixelType type);

	/**  SET address */
	void SetWork1Add(sADEYccAddr Work);
	void SetWork1Add(unsigned int Work1Address);
	void SetWork1Work2Add(sADEYccAddr Work1, sADEYccAddr Work2);
	void SetWork1Work2Add(unsigned int Work1Address, unsigned int Work2Address);
	void SetSrcAdd(sADEYccAddr Src);
	void SetDstAdd(sADEYccAddr Dst);

	/**  SET w, h, s */
	void SetSize(sADEImgSize Size);

	/**  SET ReSize w, h, s */
	void SetReSize(sADEImgSize ReSize);

	/**  SET Size to ReSize w, h, s */
	void SetSizeToReSize();

	/**  Get Ycc Pixel Type */
	eADE_YCC_SAMPLING GetSamType(void);

	/**  GET w, h, s */
	sADEImgSize GetImgSize(void);
	unsigned int GetWidth(void);
	unsigned int GetHeight(void);
	unsigned int GetStride(void);

	/**  GET ReSize w, h, s */
	unsigned int GetReSizeWidth(void);
	unsigned int GetReSizeHeight(void);
	unsigned int GetReSizeStride(void);

			
	/**  GET address */
	unsigned int GetAddress(eADE_ADDRESS_TYPE type);
	sADEYccAddr GetSrcAddrStruct(void);
	sADEYccAddr GetDstAddrStruct(void);
	sADEYccAddr GetWork1AddrStruct(void);
	sADEYccAddr GetWork2AddrStruct(void);
	

	/**  SmartFilter 중복 적용을 위한 주소 뒤바꾸는 함수 */
	void Switch_Src_Dst_Add();
	void Switch_Src_Work1_Add();
	void Switch_Dst_Work1_Add();

	/* SmartFilter 중복 적용을 위한 Y data 주소만 뒤바꾸는 함수 */
	void Switch_Src_Dst_only_Y_Add();
	void Switch_Src_Work1_only_Y_Add();
	void Switch_Dst_Work1_only_Y_Add();

	/* SmartFilter 중복 적용을 위한 C data 주소만 뒤바꾸는 함수 */
	void Switch_Src_Dst_only_C_Add();
	void Switch_Src_Work1_only_C_Add(); 
	void Switch_Dst_Work1_only_C_Add();
	
	/* Set Y data of Destination Image */
	void Set_Data_of_DstY(unsigned char d);
	/* Set Cb, Cr data of Destination Image */
	void Set_Data_of_DstCbCr(unsigned char d);

	/* SmartFilter MnF 사용시 일부만 사용하기위한 함수 */
	void Add_Src_Add(int addY, int addC);
	void Add_Wor1_Add(int addY, int addC);
	void Add_Wor2_Add(int addY, int addC);
	void Add_Dst_Add(int addY, int addC);
	void Add_Src_Dst_Add(int addY, int addC);

	void RegFlushFunc(void(*pfunc)(unsigned int addr, unsigned int size));
	int FlushDCache(unsigned int addr, unsigned int size);
	int FlushDCache(eADE_ADDRESS_TYPE type);
};
#endif	// _ADE_IMAGE_H_
