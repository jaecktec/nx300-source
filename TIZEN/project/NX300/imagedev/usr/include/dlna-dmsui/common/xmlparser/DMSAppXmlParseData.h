/**
 * @brief XML Parser can read or write XML data. This module has a characteristic of SAX Parser,
	which can easily select the upper, lower, parent or children node by APIs.

 */





#ifndef DMAPPXMLPARSEDATA_H_
#define DMAPPXMLPARSEDATA_H_


#include "DMSAppEmbeddedXmlParser.h"

#include "DMSAppXmldef.h"







class DMSAppXmlparserClass
{
public:
	/** This function allocates memory of the given size. User should copy the xml data into this memory. The DMSAppXmlParser will then parse the xml data present in this memory. */
static DMSAppString* XmlParserGetBufferToWrite(DMSAppXmlParser* xmlParser, SMPInt nLen);

/** Initializes the internal DMSAppXmlParser structures and starts parsing the xml data. */
static SMPInt	XmlParserInit(DMSAppXmlParser* xmlParser);


static DMSAppXmlParser* XmlParserGetDomMA(DMSAppString* szBuffer);
/** Frees the resources allocated to a given node. */
static void XmlParserFreeNode(NodeXml* pNode);

/** Gets the root node of the xml data. */
static NodeXml* XmlParserGetFirstNode(DMSAppXmlParser* xmlParser);

/** Gets the next node of the current xml data. */
static NodeXml* XmlParserGetNextNode(DMSAppXmlParser* xmlParser);

/** Gets the child node of the current xml data. */
static NodeXml* XmlParserGetChildNode(DMSAppXmlParser* xmlParser);

/** One step back to the parent node from the current node. */
static void XmlParserStepBackToParentNode(DMSAppXmlParser* xmlParser);

/** Frees the internally allocated resources. */
static void XmlParserDestroy(DMSAppXmlParser* xmlParser);

/** Helper function to read a xml file. */
static SMPInt XmlParserReadFile(DMSAppXmlParser* xmlParser, const DMSAppString* inFile);

static void
CreateNodeData(DMSAppXmlParser* xmlParser, NodeXml** pNode, struct DMSAppDomNode* pDataNode);



static DomNodeList*
GetElementsByTagNameDomElement (struct DMSAppDomNode *Element,DMSAppString* TagName );


static DomNodeList*
GetElementsByTagNameDomDocument ( struct DMSAppDomNode *Document,	DMSAppString* TagName);


static DMSAppDomNode *
GetFirstChildDomDocument(struct DMSAppDomNode *Document);


static DMSAppString*
GetAttributeDomElement (	struct DMSAppDomNode *CurrNode, DMSAppString* AttrName);


~DMSAppXmlparserClass() ;


private:
		DMSAppXmlparserClass() ;
	static void
	StringTrimRightLeft(DMSAppString** szTrim);

};



#endif // DMAPPXMLPARSEDATA_H_
