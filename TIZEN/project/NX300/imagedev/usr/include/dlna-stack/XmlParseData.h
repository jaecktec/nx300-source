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
* @file		XmlparserData.h
* @brief		XML Parser can read or write XML data. This module has a characteristic of SAX Parser,
*			which can easily select the upper, lower, parent or children node by APIs.
* @author		Hochul Shin ( darkblue@samsung.com )
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/


#ifndef _XMLPARSEDATA_H_
#define _XMLPARSEDATA_H_


#include "EmbeddedXmlParser.h"

#include "Xmldef.h"







class XmlparserClass
{
public:
	/** This function allocates memory of the given size. User should copy the xml data into this memory. The SMPXmlParser will then parse the xml data present in this memory. */
static SMPString* XmlParserGetBufferToWrite(SMPXmlParser* xmlParser, SMPInt nLen);

/** Initializes the internal SMPXmlParser structures and starts parsing the xml data. */
static SMPInt	XmlParserInit(SMPXmlParser* xmlParser);


static SMPXmlParser* XmlParserGetDomMA(SMPString* szBuffer);
/** Frees the resources allocated to a given node. */
static void XmlParserFreeNode(NodeXml* pNode);

/** Gets the root node of the xml data. */
static NodeXml* XmlParserGetFirstNode(SMPXmlParser* xmlParser);

/** Gets the next node of the current xml data. */
static NodeXml* XmlParserGetNextNode(SMPXmlParser* xmlParser);

/** Gets the child node of the current xml data. */
static NodeXml* XmlParserGetChildNode(SMPXmlParser* xmlParser);

/** One step back to the parent node from the current node. */
static void XmlParserStepBackToParentNode(SMPXmlParser* xmlParser);

/** Frees the internally allocated resources. */
static void XmlParserDestroy(SMPXmlParser* xmlParser);

/** Helper function to read a xml file. */
static SMPInt XmlParserReadFile(SMPXmlParser* xmlParser, const SMPString* inFile);

static void
CreateNodeData(SMPXmlParser* xmlParser, NodeXml** pNode, struct DomNode* pDataNode);



static DomNodeList*
GetElementsByTagNameDomElement (struct DomNode *Element,SMPString* TagName );


static DomNodeList*
GetElementsByTagNameDomDocument ( struct DomNode *Document,	SMPString* TagName);


static DomNode *
GetFirstChildDomDocument(struct DomNode *Document);


static SMPString*
GetAttributeDomElement (	struct DomNode *CurrNode, SMPString* AttrName);


~XmlparserClass() ;


private:
		XmlparserClass() ;
	static void
	StringTrimRightLeft(SMPString** szTrim);

};



#endif /*_XML_PARSER_H_*/

