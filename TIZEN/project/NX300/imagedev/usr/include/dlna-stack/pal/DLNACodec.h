/*
* Product: Samsung Multimedia Platform (SMP)
* Version: 1.0
* 
* Copyright (C) 2008-2010 DMC, Samsung Electronics, Inc.
*
* All right reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information"). You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung Electronics.
*
*/

/**
* @file		DLNACodec.h
* @brief		
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef DLNACodec_H
#define DLNACodec_H

#include "SMPString.h"

typedef enum
{
	DLNA_IMAGE_BMP,
	DLNA_IMAGE_JPEG,
	DLNA_IMAGE_PNG,
	DLNA_IMAGE_GIF
}DlnaImgCodecType;

class DLNACodec
{

public:

	/**
		* This API is used Image Encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile
		* @param	[IN] nOutType
		* @param	[IN] nWidth
		* @param	[IN] nHeight
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgEncode(szInFile,szOutFile,DLNA_IMAGE_BMP, 0, 0 );
		*
		* @endcode
		*/
	static SMPInt ImgEncode(const SMPString* szInFile,const SMPString* szOutFile,DlnaImgCodecType nOutType, SMPUint nWidth, SMPUint nHeight );
	
	/**
		* This API is used for BMP Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgBMPEncode( szInFile, szOutFile );
		*
		* @endcode
		*/
	static SMPInt ImgBMPEncode(const SMPString* szInFile,const SMPString* szOutFile);

	/**
		* This API is used for JPG Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgJPGEncode( szInFile, szOutFile );
		*
		* @endcode
		*/
	static SMPInt ImgJPGEncode(const SMPString* szInFile,const SMPString* szOutFile);

	/**
		* This API is used for PNG Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgPNGEncode( szInFile, szOutFile );
		*
		* @endcode
		*/
	static SMPInt ImgPNGEncode(const SMPString* szInFile,const SMPString* szOutFile);

	/**
		* This API is used for GIF Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgGIFEncode( szInFile, szOutFile );
		*
		* @endcode
		*/
	static SMPInt ImgGIFEncode(const SMPString* szInFile,const SMPString* szOutFile);

	/**
		* This API is used for BMP Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile
		* @param	[IN] nWidth
		* @param	[IN] nHeight		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgBMPEncode( szInFile, szOutFile, 0, 0 );
		*
		* @endcode
		*/
	static SMPInt ImgBMPEncode(const SMPString* szInFile,const SMPString* szOutFile,SMPUint nWidth,SMPUint nHeight);

	/**
		* This API is used for JPG Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile
		* @param	[IN] nWidth
		* @param	[IN] nHeight		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgJPGEncode( szInFile, szOutFile, 0, 0 );
		*
		* @endcode
		*/
	static SMPInt ImgJPGEncode(const SMPString* szInFile,const SMPString* szOutFile,SMPUint nWidth,SMPUint nHeight);

	/**
		* This API is used for PNG Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile
		* @param	[IN] nWidth
		* @param	[IN] nHeight		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgPNGEncode( szInFile, szOutFile, 0, 0 );
		*
		* @endcode
		*/
	static SMPInt ImgPNGEncode(const SMPString* szInFile,const SMPString* szOutFile,SMPUint nWidth,SMPUint nHeight);

	/**
		* This API is used for GIF Image encoding.
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile
		* @param	[IN] nWidth
		* @param	[IN] nHeight		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	ImgGIFEncode( szInFile, szOutFile, 0, 0 );
		*
		* @endcode
		*/
	static SMPInt ImgGIFEncode(const SMPString* szInFile,const SMPString* szOutFile,SMPUint nWidth,SMPUint nHeight);

	/**
		* This API is used for Image resizing Unused by this class
		*
		* @param	[IN] szInFile
		* @param	[IN] szOutFile
		* @param	[IN] nWidth
		* @param	[IN] nHeight		
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		*
		* @endcode
		*/
	static SMPInt ImgResize(const SMPString* szInFile,const SMPString* szOutFile,SMPUint nWidth,SMPUint nHeight);

	/**
		* This API is used for Image resizing Unused by this class
		*
		* @param	[IN] szInFile
		* @param	[IN] szData
		* @param	[IN] nSize
		*
		* @return 	Returns CORE_SUCCESS in case of Success. Otherwise returns CORE_FAILED.
		*
		* @ingroup	DLNACodec
		*
		* <p><b>Example:</b>
		* @code
		*	
		*	
		* @endcode
		*/
	static SMPInt CreateOutFile(const SMPString* szOutFile, SMPUint8* szData,SMPUint32 nSize);
};

#endif // DLNACodec_H

