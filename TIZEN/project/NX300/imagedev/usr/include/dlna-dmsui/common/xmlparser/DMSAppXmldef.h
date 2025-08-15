
#ifndef DMSAPPXMLDEF_H
#define DMSAPPXMLDEF_H

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/*
typedef char DomString ;
typedef struct DMSAppDomNode DomDocument ;
typedef struct DMSAppDomNode DomNodeList ;
typedef struct DMSAppDomNode DomNamedNodeMap ;
*/

typedef DMSAppString DomString;
#define DomDocument	struct DMSAppDomNode
#define DomNodeList	struct DMSAppDomNode
#define DomNamedNodeMap	struct DMSAppDomNode

struct DomParser {
	SMPChar	*CurrPtr ;
	SMPChar	*BuffBeginPtr ;
	SMPChar	*BuffEndPtr ;

	SMPChar	*Token ;
	SMPInt  	 TokenLen ;
	SMPInt		 Depth ;

	SMPInt  	 ErrorCode ;

	DomDocument 	*Document ;
} ;

struct DMSAppDomNode {
	DomString	*NodeName ;
	DomString	*NodeValue ;
	SMPInt	 	NodeType ;

	struct DMSAppDomNode	*ParentNode ;

	SMPInt		 NumberOfChild ;
	struct DMSAppDomNode	*FirstChild ;
	struct DMSAppDomNode	*LastChild ;

	struct DMSAppDomNode	*PreviousSibling ;
	struct DMSAppDomNode	*NextSibling ;

	SMPInt		NumberOfAttribute ;
	struct DMSAppDomNode  *Attribute ;

	DomDocument	*OwnerDocument ;
	struct DomParser *OwnerParser ;
} ;

/* ------------------------- *
 * Definition of Token Types *
 * ------------------------- */
/* This values will be used for return value
   from primitive Tokenizer */
#define PARSER_SUCCESS  1
#define PARSER_ERROR		-1  /* Error Occurred !! */
#define IT_IS_OK	0   /* Everything is O.K. */
#define PI_TAG		1   /* "<?" */
#define PI_TAG_END	2   /* "?>" */
#define COMMENT_TAG	3   /* "<!--" */
#define COMMENT_TAG_END 4   /* "-->" */
#define QUOTE		5   /* '\'' */
#define DOUBLE_QUOTE	6   /* '\"' */
#define EQUAL		7   /* '=' */
#define STRING		8   /* General Text Strings */
#define BEGIN_TAG	9   /* '<' */
#define BEGIN_TAG2	10  /* "</" */
#define END_TAG		11  /* '>' */
#define END_TAG2	12  /* "/>" */
#define SPACE		13  /* ' ' or similar characters */
#define COMMENT_CDATA	14   /* "<!--" */
#define COMMENT_CDATA_END 15   /* "-->" */

/* -------------------------- *
 *  Definition of Node Types  *
 * -------------------------- */

#define UNDEFINED	0
#define ELEMENT		1
#define ATTR		2
#define PARSER_TEXT		3
#define CDATASECTION	4
#define ENTITYREFERENCE 5
#define ENTITY		6
#define PROCESSINGINSTRUCTION 7
#define COMMENT		8
#define DOCUMENT	9
#define DOCUMENTTYPE	10
#define DOCUMENTFRAGMENT 11
#define NOTATION	12




/* Private Definition for NodeList / NamedNodeMap */

#define NODELIST	88
#define NAMEDNODEMAP	99


enum XMLAbsError
{
	E_XML_SUCCESS = 0,
	E_XML_FAIL	 = 1
};

/** Represents an XML Node */
typedef struct _NodeXml
{
	/** Node Name */
	DMSAppString* _name;
	/** Node Attribute */
	DMSAppString** _attr;
	/** Node Value */
	DMSAppString* _value;

} NodeXml;
/** @brief The structure that holds the state information of the DMSAppXmlParser.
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
	DMSAppString* _buffer;


	/**
		buffer len
	*/
	SMPInt _len;


	/**
		current node
	*/
	struct DMSAppDomNode* _currNode;

	/**
		Parent node
	*/
	struct DMSAppDomNode* _parentNode;

} DMSAppXmlParser;

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif // DMSAPPXMLDEF_H
