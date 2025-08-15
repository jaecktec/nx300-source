
#ifndef DMSAPPMAKEDOMTREE_H
#define DMSAPPMAKEDOMTREE_H



#include "DMSAppXmldef.h"

#define UP    1
#define DOWN  2

//#define true	1		Conflicting declaration : Vijay
//#define false  -1


/* --------------------------------- *
 *  Node Table Management Functions  *
 * --------------------------------- */


class DMSAppMakeDomTreeClass
{

public:

	static struct DMSAppDomNode * AllocateANode (struct DomParser *CParser) ;


	/* Node Interfaces */


	static struct DMSAppDomNode *InsertBeforeDomNode (	struct DMSAppDomNode *ParentNode,
						struct DMSAppDomNode *NewChildNode,
						struct DMSAppDomNode *OldChildNode) ;
	static struct DMSAppDomNode *ReplaceChildDomNode (	struct DMSAppDomNode *ParentNode,
						struct DMSAppDomNode *NewChildNode,
						struct DMSAppDomNode *OldChildNode) ;
	static SMPBool HasChildNodesDomNode (	struct DMSAppDomNode *ParentNode ) ;

	static DMSAppString* GetNodeNameDomNode ( 	struct DMSAppDomNode *Node) ;
	static DMSAppString* GetNodeValueDomNode (	struct DMSAppDomNode *Node) ;
	static DMSAppString* SetNodeValueDomNode (	struct DMSAppDomNode *Node, DMSAppString* NodeValue) ;
	static SMPInt GetNodeTypeDomNode ( 	struct DMSAppDomNode *Node) ;
	static struct DMSAppDomNode *GetParentNodeDomNode (	struct DMSAppDomNode *ChildNode) ;
	static DomNodeList* GetChildNodesDomNode (	struct DMSAppDomNode *ParentNode) ;
	static struct DMSAppDomNode *GetFirstChildDomNode (	struct DMSAppDomNode *ParentNode) ;
	static DomNamedNodeMap *GetAttributesDomNode (	struct DMSAppDomNode *Node) ;



	/* --------------------- *
		Document Interfaces
	 * --------------------- */

	static struct DMSAppDomNode *CreateDocumentDomDocument (	struct DomParser *CParser) ;
	static struct DMSAppDomNode *CreateElementDomDocument (	struct DMSAppDomNode *Document,
							DMSAppString* TagName) ;
	static struct DMSAppDomNode *CreateTextNodeDomDocument (	struct DMSAppDomNode *Document,
							DMSAppString* String) ;
	static struct DMSAppDomNode *CreateAttributeDomDocument (	struct DMSAppDomNode *Document,
							DMSAppString* AttrName) ;
	static DomNodeList* GetElementsByTagNameDomDocument ( struct DMSAppDomNode *Document,
								DMSAppString* TagName) ;
	static struct DMSAppDomNode * GetDocumentElementDomDocument ( struct DMSAppDomNode *Document) ;
	static struct DMSAppDomNode * InsertBeforeDomDocument (	struct DMSAppDomNode *Document,
							struct DMSAppDomNode *NewChild,
							struct DMSAppDomNode *OldChild) ;
	static struct DMSAppDomNode * GetFirstChildDomDocument (	struct DMSAppDomNode *Document) ;

	static void FreeDomDocument (	DomDocument *Document) ;
	static void FreeDomNodeRecursively (struct DMSAppDomNode *Node) ;


	/* -------------------- *
		Element Interfaces
	 * -------------------- */


	static DMSAppString*  GetAttributeDomElement (	struct DMSAppDomNode *CurrNode, DMSAppString* AttrName) ;
	static void SetAttributeDomElement (	struct DMSAppDomNode *CurrNode,
					DMSAppString* AttrName,
					DMSAppString* AttrValue) ;
	static void RemoveAttributeDomElement ( struct DMSAppDomNode *CurrNode, DMSAppString* AttrName) ;
	static DomNodeList*  GetElementsByTagNameDomElement (struct DMSAppDomNode *CurrNode, DMSAppString* TagName) ;


	/* -------------------- *
		NodeList Interface
	 * -------------------- */

	static struct DMSAppDomNode * ItemDomNodeList (DomNodeList* NodeList, SMPInt index) ;
	static SMPInt GetLengthDomNodeList (DomNodeList* NodeList) ;
	static void FreeDomNodeList (DomNodeList* NodeList) ;


	/* ------------------------ *
		NamedNodeMap Interface
	 * ------------------------ */

	static struct DMSAppDomNode * GetNamedItemDomNamedNodeMap (DomNamedNodeMap *NodeMap, DMSAppString* TagName) ;
	static struct DMSAppDomNode * ItemDomNamedNodeMap (DomNamedNodeMap *NodeMap, SMPInt index) ;
	static SMPInt GetLengthDomNamedNodeMap (DomNamedNodeMap *NodeMap) ;
	static void FreeDomNamedNodeMap (DomNamedNodeMap *NodeMap) ;


	/* --------------- *
		Dom Utilities
	 * --------------- */

	static DMSAppString*  MakeXmlDataFromDomTree (struct DMSAppDomNode *Node, DMSAppString* buffer) ;
	static SMPInt ClearDomNode (	struct DomParser *CParser,
				struct DMSAppDomNode   *Node) ;
	static  DMSAppDomNode *RemoveChildDomNode (struct DMSAppDomNode *ParentNode,
						struct DMSAppDomNode *ChildNode) ;


	~DMSAppMakeDomTreeClass() ;
	static void FreeDomNode (struct DMSAppDomNode *CurrNode) ;

	private:
	DMSAppMakeDomTreeClass();
public:
	static SMPInt malCnt;
	static SMPInt freeCnt;



};


#endif //DMSAPPMAKEDOMTREE_H


