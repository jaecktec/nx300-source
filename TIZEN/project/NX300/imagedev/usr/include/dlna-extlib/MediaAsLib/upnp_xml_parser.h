/**
* This program is subject to copyright protection in
* accordance with the applicable law. It must not, except
* where allowed by law, by any means or in any form be
* reproduced, distributed or lent. Moreover, no part
* of the program may be used, viewed, printed, disassembled
* or otherwise interfered with in any form, except where
* allowed by law, without the express written consent
* of the copyright holder.
*
* Copyright (C) 2004 Samsung Elec
* All Rights Reserved.
*/

/*! @file		upnp_xml_parser.h
*	@brief		Header file of hand crafted XML parser
*	@version	1.0
*	@date		04/2004
*/

#ifndef UPNP_XML_PARSER_H
#define UPNP_XML_PARSER_H

/*
	this struct is used to hold the list of attributes per tag
*/
typedef struct st_AttribList
{
	char *strName;
	char *strValue;
	struct st_AttribList *pNextAttrib;
} AttribList;


/*
	XML docs are stored in a hierarchical tree of these XMLNodes
	each Node has a Name, an optional value, optional subnodes and may have a next node
*/
typedef struct st_XMLNode
{
	char *strTag;
	char *strValue;
	AttribList *pAttributes;
	struct st_XMLNode *pNextNode;
	struct st_XMLNode *pFirstSubNode;
	int nSize;
} XMLNode;




/*
	upnp_xml_parse
	Parses the XML document and builds a tree in memory.
	has to be called once for every XML document.
	The XML document memory (pXML) can be released after this call!
	@param pXML: string buffer which holds the XML document
	@returns base node of XML document
*/
XMLNode *upnp_xml_parse(IN char *pXML);

#include "upnp_string.h"

XMLNode *upnp_xml_parse_Ex(IN char *pXML);		// for DIDL-Lite

int upnp_xml_make_metadata(XMLNode *pXMLSrc, UPnPString **strXMLDoc);

int upnp_xml_check_DIDL_value(IN char* pXMLProperty, IN char* pUTF8XMLValue);

/*
	upnp_xml_release
	Releases all memory allocated for the XML document
	@param pXMLNode: root node of XML document
*/
void upnp_xml_release(XMLNode *pXMLNode);


/*
	upnp_xml_find_tag_value
	search the XML document for the first occurance of the tag with the name Tagname
	and return the value of the corresponding node
	@param pXMLDoc:	   pointer to the root node of the XML document
	@param strTagname: name of the tag to search for
	@returns value of the tag or NULL if it does not exist
*/
char *upnp_xml_find_tag_value(IN XMLNode *pXMLDoc, IN char *strTagname);


/*
	upnp_xml_find_tag_value_int
	search the XML document for the first occurance of the tag with the name Tagname
	and return the value of the corresponding node
	@param pXMLDoc:	   pointer to the root node of the XML document
	@param strTagname: name of the tag to search for
	@returns value of the tag as integer
*/
int upnp_xml_find_tag_value_int(IN XMLNode *pXMLDoc, IN char *strTagname);


/*
	upnp_xml_find_tag
	search the XML document for the first occurance of the tag with the name Tagname
	and return the corresponding node
	@param pXMLDoc:	    pointer to the XML root Node
	@param strTagname:	name of the tag to search for
	@returns pointer to the tag (which is a XML Node)
*/
XMLNode *upnp_xml_find_tag(IN XMLNode *pXMLDoc, IN char *strTagname);


/*
	upnp_xml_find_next_tag
	search the XML document for the next occurance of the tag with the name Tagname
	and return the corresponding node
	@param pLastTag:	pointer to last Tag found (see upnp_xml_find_tag)
	@param strTagname:	name of the tag to search for
	@returns pointer to the tag (which is a XML Node)
*/
XMLNode *upnp_xml_find_next_tag(IN XMLNode *pLastTag, IN char *strTagname);


/*
	upnp_xml_find_attribute
	search the list of attributes for one specific attribute
	@param pAttribute:	  pointer to the attrib list (see XMLNode struct)
	@param strAttribName: name of the attribute to search for
	@returns pointer to the attribute
*/
AttribList *upnp_xml_find_attribute(IN AttribList *pAttribute, IN char *strAttribName);


/*
	upnp_xml_find_attribute_value
	search the list of attributes for one specific attribute and return it's value
	@param pTag:	      pointer to the tag (see XMLNode struct)
	@param strAttribName: name of the attribute to search for
	@returns value of the attribute or NULL if it does not exist
*/
char *upnp_xml_find_attribute_value(IN XMLNode *pTag, IN char *strAttribName);






/*
	helper functions
*/
/*
	upnp_xml_unescape
	Parses a XML value and replaces all escaped characters by their original
	Warning: This function changes the incoming value
	@param strValue: pointer to string in which the escape sequences are changed
*/
void upnp_xml_unescape(IN OUT char *strValue);


/*
	upnp_xml_escape
	Prepares a value to be placed in an XML document and inserts escape sequences where needed.
	As the escaped value is bigger the function allocates a new string for the return param,
	the caller has to free this memory later!
	@param strIn: Value which has to be escaped
	@param bEscapeNonASCII: set to true (1) to also escape non ASCII chars (UTF-8 compliant)
	@return prepared value for XML document
*/
char *upnp_xml_escape(IN char *strIn);


#endif

