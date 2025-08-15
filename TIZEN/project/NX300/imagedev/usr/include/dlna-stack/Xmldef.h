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
* @file		Xmldef.h
* @brief		This file has XML definitions.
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

 
#ifndef _XML_DEF_H_
#define _XML_DEF_H_

#include "SMPType.h"
#include "SMPString.h"


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*
typedef char DomString ;
typedef struct DomNode DomDocument ;
typedef struct DomNode DomNodeList ;
typedef struct DomNode DomNamedNodeMap ;
*/

typedef SMPString DomString;
#define DomDocument	struct DomNode
#define DomNodeList	struct DomNode
#define DomNamedNodeMap	struct DomNode

struct DomParser 
{
	SMPChar	*CurrPtr ;
	SMPChar	*BuffBeginPtr ;
	SMPChar	*BuffEndPtr ;

	SMPChar	*Token ;
	SMPInt  	 TokenLen ;
	SMPInt		 Depth ;

	SMPInt  	 ErrorCode ;

	DomDocument 	*Document ;
} ;

struct DomNode 
{
	DomString	*NodeName ;
	DomString	*NodeValue ;
	SMPInt	 	NodeType ;

	struct DomNode	*ParentNode ;

	SMPInt		 NumberOfChild ;
	struct DomNode	*FirstChild ;
	struct DomNode	*LastChild ;

	struct DomNode	*PreviousSibling ;
	struct DomNode	*NextSibling ;

	SMPInt		NumberOfAttribute ;
	struct DomNode  *Attribute ;

	DomDocument	*OwnerDocument ;
	struct DomParser *OwnerParser ;
} ;

/* ------------------------- *
 * Definition of Token Types *
 * ------------------------- */
/* This values will be used for return value
   from primitive Tokenizer */
#define PARSER_SUCCESS  (1)
#define PARSER_ERROR		(-1)  /* Error Occurred !! */
#define IT_IS_OK	(0)   /* Everything is O.K. */
#define PI_TAG		(1)   /* "<?" */
#define PI_TAG_END	(2)   /* "?>" */
#define COMMENT_TAG	(3)   /* "<!--" */
#define COMMENT_TAG_END (4)   /* "-->" */
#define QUOTE		(5)   /* '\'' */
#define DOUBLE_QUOTE	(6)   /* '\"' */
#define EQUAL		(7)   /* '=' */
#define STRING		(8)   /* General Text Strings */
#define BEGIN_TAG	(9)   /* '<' */
#define BEGIN_TAG2	(10)  /* "</" */
#define END_TAG		(11)  /* '>' */
#define END_TAG2	(12)  /* "/>" */
#define SPACE		(13)  /* ' ' or similar characters */
#define COMMENT_CDATA	(14)   /* "<!--" */
#define COMMENT_CDATA_END (15)   /* "-->" */

/* -------------------------- *
 *  Definition of Node Types  *
 * -------------------------- */

#define UNDEFINED	(0)
#define ELEMENT		(1)
#define ATTR		(2)
#define PARSER_TEXT		(3)
#define CDATASECTION	(4)
#define ENTITYREFERENCE (5)
#define ENTITY		(6)
#define PROCESSINGINSTRUCTION (7)
#define COMMENT		(8)
#define DOCUMENT	(9)
#define DOCUMENTTYPE	(10)
#define DOCUMENTFRAGMENT (11)
#define NOTATION	(12)




/* Private Definition for NodeList / NamedNodeMap */

#define NODELIST	(88)
#define NAMEDNODEMAP	(99)


enum XMLAbsError
{
	E_XML_SUCCESS = 0,
	E_XML_FAIL	 = 1
};

/** Represents an XML Node */
typedef struct _NodeXml
{
	/** Node Name */
	SMPString* _name;
	/** Node Attribute */
	SMPString** _attr;
	/** Node Value */
	SMPString* _value;

} NodeXml;
/** @brief The structure that holds the state information of the SMPXmlParser.
 */
typedef struct _XmlParser
{
	/**
	domparser structure
	*/
	struct DomParser _myCParser ;

	/**
		buffer
	*/
	SMPString* _buffer;


	/**
		buffer len
	*/
	SMPInt _len;


	/**
		current node
	*/
	struct DomNode* _currNode;

	/**
		Parent node
	*/
	struct DomNode* _parentNode;

} SMPXmlParser;

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /*_XML_DEF_H_*/

