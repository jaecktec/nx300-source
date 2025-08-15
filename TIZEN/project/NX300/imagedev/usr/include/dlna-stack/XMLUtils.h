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
* @file		XMLUtils.h
* @brief		
* @author	 Wonshik Yoon (wonshik.yoon@samsung.com)
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef _XML_UTILS_H_
#define _XML_UTILS_H_


#include "BasicPAL.h"
#include "SMPXmlTypes.h"


SMPXmlParser* SMPXmlParserGetDomMA(SMPString* pXmlData);
/** Frees the resources allocated to a given node. */
SMPVoid SMPXmlParserFreeNode(SMPNodeXml* pNode);

/** Gets the root node of the xml data. */
SMPNodeXml* SMPXmlParserGetFirstNode(SMPXmlParser* xmlParser);

/** Gets the next node of the current xml data. */
SMPNodeXml* SMPXmlParserGetNextNode(SMPXmlParser* xmlParser);

/** Gets the child node of the current xml data. */
SMPNodeXml* SMPXmlParserGetChildNode(SMPXmlParser* xmlParser);

/** One step back to the parent node from the current node. */
SMPVoid SMPXmlParserStepBackToParentNode(SMPXmlParser* xmlParser);

/** Frees the internally allocated resources. */
SMPVoid SMPXmlParserDestroy( SMPXmlParser* xmlParser);

SMPString* SMPXmlGetAttribute (SMPNodeXml* CurrNode, SMPString* AttrName) ;

SMPString* SMPXmlGetAttributeChar(SMPNodeXml* CurrNode, const SMPChar* AttrName);

SMPString* SMPXmlGetAttributeName (SMPNodeXml* CurrNode, SMPString* AttrName) ;

SMPInt SMPXmlGetCurrentNodeChildCount ( SMPXmlParser* xmlParser );

SMPInt SMPXmlGetCurNodeFirstChildType ( SMPXmlParser* xmlParser );

#endif /* _XML_UTILS_H_ */

