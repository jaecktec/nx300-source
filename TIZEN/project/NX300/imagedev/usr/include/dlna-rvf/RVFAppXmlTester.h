/*
  * Samsung UPnP Framework ver 1.1
  * Copyright (c) 2008 TNR&D, Multimedia Lab, Samsung Electronics, Inc.
  * All right reserved.
  *
  * This software is the confidential and proprietary information
  * of Samsung Electronics, Inc. ("Confidential Information"). You
  * shall not disclose such Confidential Information and shall use
  * it only in accordance with the terms of the license agreement
  * you entered into with Samsung Electronics.
  */

/**
  * @file		SMPFile.h
  * @brief		This file has defines and prototypes of Abtract Data Types and others.
  * @author	Bharadwaj J ( bharadwaj.j@samsung.com )
  * @version	$1.0$
  */

#ifndef RVFAPPXMLTESTER_H
#define RVFAPPXMLTESTER_H

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"

//	typedef struct XmlFileInfo
//	{
//	    const SMPChar*			pszFileName;
//	    const unsigned char*	pszFileData;
//	    const SMPUint64			nFileSize;
//	}DMSAppXmlFileInfo;

typedef enum 
{
	DLNARVF_DEVICE_DISCRIPTION,   
	DLNARVF_CDS_DISCRIPTION, 
	DLNARVF_CMS_DISCRIPTION, 	
} DLNARVF_DESCRIOPTION_TYPE;

/*
 *  함수명 : RVFAppCheckFileState
 *  파라미터:  pDescFilePath  -  파일패스  e.g "/config/RVF/"
 *             
 *  리턴 :    result -TRUE : 성공
 *               false - FALSE : 실패
 *  설명:
 *      RVF  Device Discriptor가 없는 경우 이를 생성한다. 서비스 디스크립터도  함께  생성한다. 
 */
SMPBool RVFAppCheckFileState( SMPChar* pDescFilePath );

/*
 *  함수명 : RVFGetDeviceDescriptionFilename
 *  파라미터:  nType   -  Descriotion File 명 
 *             pModel  -  설정할 모델 
 *             
 *  리턴 :    
 *      Description File 명 
 *  설명:
 *      RVF  Device Discriptor 파일명을 얻어온다 
 */
SMPChar* RVFGetDeviceDescriptionFilename (DLNARVF_DESCRIOPTION_TYPE nType);

#endif //RVFAPPXMLTESTER_H
