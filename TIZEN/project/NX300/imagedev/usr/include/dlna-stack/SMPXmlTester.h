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

#ifndef SMPXMLTESTER_H
#define SMPXMLTESTER_H

#include "SMPDataTypeUI.h"
#include "SMPString.h"

typedef struct ProfileXmlFileInfo
{
    const SMPChar*			pszFileName;
    const unsigned char*	pszFileData;
    const SMPUint64			nFileSize;
}SMPXmlFileInfo;

SMPBool SMPCheckFileState( SMPChar* pDescFilePath, const SMPXmlFileInfo* pXmlFileInfo );

#endif //SMPXMLTESTER_H
