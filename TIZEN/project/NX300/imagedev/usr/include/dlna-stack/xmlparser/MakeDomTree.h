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
  * @file		MakeDomTree.h
  * @brief		This file contains the declarations of the class MakeDomTreeClass
  * @author	Hochul Shin ( darkblue@samsung.com )
  * @version	$1.0$
  */

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef MAKEDOMTREE_H
#define MAKEDOMTREE_H

#include "Xmldef.h"

#define UP    1
#define DOWN  2

//#define true	1			Conflicting declaration: Vijay 
//#define false  -1


/* --------------------------------- *
 *  Node Table Management Functions  *
 * --------------------------------- */


class MakeDomTreeClass
{

public:

	static struct DomNode * AllocateANode (struct DomParser *CParser) ;


	/* Node Interfaces */


	static struct DomNode *InsertBeforeDomNode (	struct DomNode *ParentNode,
						struct DomNode *NewChildNode,
						struct DomNode *OldChildNode) ;
	static struct DomNode *ReplaceChildDomNode (	struct DomNode *ParentNode,
						struct DomNode *NewChildNode,
						struct DomNode *OldChildNode) ;
	static SMPBool HasChildNodesDomNode (	struct DomNode *ParentNode ) ;

	static SMPString* GetNodeNameDomNode ( 	struct DomNode *Node) ;
	static SMPString* GetNodeValueDomNode (	struct DomNode *Node) ;
	static SMPString* SetNodeValueDomNode (	struct DomNode *Node, SMPString* NodeValue) ;
	static SMPInt GetNodeTypeDomNode ( 	struct DomNode *Node) ;
	static struct DomNode *GetParentNodeDomNode (	struct DomNode *ChildNode) ;
	static DomNodeList* GetChildNodesDomNode (	struct DomNode *ParentNode) ;
	static struct DomNode *GetFirstChildDomNode (	struct DomNode *ParentNode) ;
	static DomNamedNodeMap *GetAttributesDomNode (	struct DomNode *Node) ;



	/* --------------------- *
		Document Interfaces
	 * --------------------- */

	static struct DomNode *CreateDocumentDomDocument (	struct DomParser *CParser) ;
	static struct DomNode *CreateElementDomDocument (	struct DomNode *Document,
							SMPString* TagName) ;
	static struct DomNode *CreateTextNodeDomDocument (	struct DomNode *Document,
							SMPString* String) ;
	static struct DomNode *CreateAttributeDomDocument (	struct DomNode *Document,
							SMPString* AttrName) ;
	static DomNodeList* GetElementsByTagNameDomDocument ( struct DomNode *Document,
								SMPString* TagName) ;
	static struct DomNode * GetDocumentElementDomDocument ( struct DomNode *Document) ;
	static struct DomNode * InsertBeforeDomDocument (	struct DomNode *Document,
							struct DomNode *NewChild,
							struct DomNode *OldChild) ;
	static struct DomNode * GetFirstChildDomDocument (	struct DomNode *Document) ;

	static void FreeDomDocument (	DomDocument *Document) ;
	static void FreeDomNodeRecursively (struct DomNode *Node) ;


	/* -------------------- *
		Element Interfaces
	 * -------------------- */


	static SMPString*  GetAttributeDomElement (	struct DomNode *CurrNode, SMPString* AttrName) ;
	static void SetAttributeDomElement (	struct DomNode *CurrNode,
					SMPString* AttrName,
					SMPString* AttrValue) ;
	static void RemoveAttributeDomElement ( struct DomNode *CurrNode, SMPString* AttrName) ;
	static DomNodeList*  GetElementsByTagNameDomElement (struct DomNode *CurrNode, SMPString* TagName) ;


	/* -------------------- *
		NodeList Interface
	 * -------------------- */

	static struct DomNode * ItemDomNodeList (DomNodeList* NodeList, SMPInt index) ;
	static SMPInt GetLengthDomNodeList (DomNodeList* NodeList) ;
	static void FreeDomNodeList (DomNodeList* NodeList) ;


	/* ------------------------ *
		NamedNodeMap Interface
	 * ------------------------ */

	static struct DomNode * GetNamedItemDomNamedNodeMap (DomNamedNodeMap *NodeMap, SMPString* TagName) ;
	static struct DomNode * ItemDomNamedNodeMap (DomNamedNodeMap *NodeMap, SMPInt index) ;
	static SMPInt GetLengthDomNamedNodeMap (DomNamedNodeMap *NodeMap) ;
	static void FreeDomNamedNodeMap (DomNamedNodeMap *NodeMap) ;


	/* --------------- *
		Dom Utilities
	 * --------------- */

	static SMPString*  MakeXmlDataFromDomTree (struct DomNode *Node, SMPString* buffer) ;
	static SMPInt ClearDomNode ( struct DomNode   *Node) ;
	static  DomNode *RemoveChildDomNode (struct DomNode *ParentNode,
						struct DomNode *ChildNode) ;


	~MakeDomTreeClass() ;
	static void FreeDomNode (struct DomNode *CurrNode) ;

	private:
	MakeDomTreeClass();
public:
	static SMPInt malCnt;
	static SMPInt freeCnt;



};


#endif /*MAKEDOMTREE_H*/

