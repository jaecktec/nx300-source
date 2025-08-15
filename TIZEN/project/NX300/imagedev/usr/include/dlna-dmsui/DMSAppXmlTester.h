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

#ifndef DMSAPPXMLTESTER_H
#define DMSAPPXMLTESTER_H

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"

typedef enum
{
	DLNADMS_DEVICE_DISCRIPTION,
	DLNADMS_CDS_DISCRIPTION,
	DLNADMS_CMS_DISCRIPTION,
} DLNADMS_DESCRIOPTION_TYPE;

typedef struct XmlFileInfo
{
    const SMPChar*			pszFileName;
    const unsigned char*	pszFileData;
    const SMPUint64			nFileSize;
}DMSAppXmlFileInfo;

SMPBool DMSAppCheckFileState( SMPChar* pDescFilePath );

SMPChar* DMSGetDeviceDescriptionFilename( DLNADMS_DESCRIOPTION_TYPE nType );

#endif //DMSAPPXMLTESTER_H
