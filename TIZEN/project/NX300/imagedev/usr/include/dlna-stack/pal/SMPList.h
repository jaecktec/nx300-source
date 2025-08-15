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
  * @file		SMPList.h
  * @brief		This file defines a the linked list with all actions related to list like add node, delete node, traverse the list, etc.,.
  * @author	Ganesh
  * @version	$1.0$ 
  */

/**
  * 	Author 					ChangeDescription
  *     ========                =================
  *  
  *  
  *  
  */

#ifndef SMPLIST_H
#define SMPLIST_H



#ifdef __cplusplus
extern "C" {
#endif

#include "SMPType.h"

#ifndef TRUE
 #define	TRUE		1
#endif

#ifndef FALSE
 #define	FALSE		0
#endif

/**
* @brief ListItem Structure
*
* This structure stores the linked list data structure.
* @ingroup	SMPList
*/
typedef struct stListItem ListItem;

/**
* @brief ListItem Structure
*
* This structure stores the linked list data structure.
* @ingroup	SMPList
*/
struct stListItem
{
	/** Data of the node */
	SMPAny*		pvData;
	/** Pointer of the next node */
	ListItem*		pNext;	
	/** Pointer of the previous node */
	ListItem*		pPrev;		
};

/**
* This is a callback function is used to free the memory allocated for the data of a node.
*The node/nodes are freed by DeleteCurrentItem/RemoveAllListItem. But the data is freed using this function pointer.
*
* @param	pUserData - void pointer data to free by user.
*
* @return 	None
*
* @see		DeleteCurrentItem, RemoveAllListItem
*
* @ingroup	SMPList
*
* <p><b>Example:</b>
* @code
*
*	SMPList	*pNewList = new SMPList ( );
*	SMPInt			*pData = MemAlloc ( sizeof ( int ) );
*
*	*pData = 10;
*	pNewList->AddItem (  pData );
*	....
*	pNewList->RemoveAllListItem ( FreeListData );
*
*
*	void FreeListData ( void *pvData )
*	{
*		MemFree ( pvData );
*	}
* @endcode
*
*/
//typedef SMPInt (*ListItemFree)( SMPAny* pUserData );

/**
* This class provides the handling of the linked list data structure.
* @ingroup	SMPList
*/

class SMPList
{
	private:
		ListItem*	pFirst; /* First item of the list*/
		ListItem*	pLast; /* Last item of the list*/
		ListItem*	pCurr; /* Current item of the list*/
		SMPInt		nSize; /* Size of the list*/
		typedef SMPInt (*ListItemFree)( SMPAny* pUserData );
		
	public:

		/**
		* This function is constructor for SMPList
		*
		* @param	Void
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*
		* @endcode
		*
		*/
		SMPList ( );

		/**
		* This function is destructor for SMPList
		*
		* @param	Void
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	delete 	pNewList;
		* @endcode
		*
		*/
		~SMPList ( );

		/**
		* This function adds the given data into the list.
		*
		* @param	pvListData
		*				[IN] Any datatype pointer to add in the list.
		*
		* @return 	This function returns FALSE when its fails. Otherwise return TRUE.
		*
		* @see		DeleteItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pTemp = ( SMPInt* ) SMPMemAlloc ( sizeof ( SMPInt ) );
		*	...
		*	pNewList->AddItem ( ( SMPAny* ) pTemp );
		*
		* @endcode
		*
		*/
		SMPInt	AddItem ( SMPAny* pvListData );

		/**
		* This function adds the given data into the list before the current node.
		*
		* @param	pvListData
		*				[IN] Any datatype pointer to add in the list.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		DeleteItem, AddItem, AddItemAfterCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pTemp = ( SMPInt* ) SMPMemAlloc ( sizeof ( SMPInt ) );
		*	...
		*	pNewList->AddItemBeforeCurrentNode ( ( SMPAny* ) pTemp );
		*
		* @endcode
		*
		*/
		SMPInt	AddItemBeforeCurrentNode( SMPAny* pvListData );

		/**
		* This function adds the given data into the list after the current node.
		*
		* @param	pvListData
		*				[IN] Any datatype pointer to add in the list.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		DeleteItem, AddItem, AddItemBeforeCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pTemp = ( SMPInt* ) SMPMemAlloc ( sizeof ( SMPInt ) );
		*	...
		*	pNewList->AddItemAfterCurrentNode ( ( SMPAny* ) pTemp );
		*
		* @endcode
		*
		*/
		SMPInt	AddItemAfterCurrentNode( SMPAny* pvListData );

		/**
		* This function deletes the given data node from the list. The data should be deleted by the user.
		*
		* @param	pvListData
		*				[IN] Pointer to delete from the list.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pTemp = ( SMPInt* ) SMPMemAlloc ( sizeof ( SMPInt ) );
		*	...
		*	pNewList->DeleteItem ( ( SMPAny* ) pTemp );
		*	SMPMemFree ( pTemp );
		*
		* @endcode
		*/
		SMPInt	DeleteItem ( SMPAny* pvListData );

		/**
		* This function deletes the current node from the list. The data should be deleted by the user in the callback.
		*
		* @param	fnListItemFree
		*				[IN] Callback function will call for delete the data.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	...
		*	pNewList->DeleteItem ( FreeListItem );
		*
		*	SMPInt FreeListItem ( SMPAny* pvData )
		*	{
		*		SMPMemFree ( pvData );
		*		Return FALSE;
		*	}
		* @endcode
		*/
		SMPInt	DeleteCurrentItem ( ListItemFree fnListItemFree );

		/**
		* This function deletes the current item from the list.
		*
		* @param	pListItem
		*				[IN] ListItem to delete from the list.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	ListItem	*pListItem;
		*	...
		*	pListItem = pNewList->ReadFistItem ( );
		*	pNewList->DeleteCurrentItem ( pListItem );
		*
		* @endcode
		*/
		SMPInt	DeleteCurrentItem ( ListItem* pListItem );

		/**
		* This function gets the current item from the list.
		*
		* @param	None
		*
		* @return 	This function returns ListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	ListItem	*pListItem;
		*	...
		*	pListItem = pNewList->ReadFistItem ( );
		*
		* @endcode
		*/
		ListItem*	ReadFirstItem ( SMPVoid );

		/**
		* This function gets the last item from the list.
		*
		* @param	None
		*
		* @return 	This function returns ListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	ListItem	*pListItem;
		*	...
		*	pListItem = pNewList->ReadLastItem ( );
		*
		* @endcode
		*/
		ListItem*	ReadLastItem ( SMPVoid );

		/**
		* This function gets the current item from the list.
		*
		* @param	None
		*
		* @return 	This function returns ListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	ListItem	*pListItem;
		*	...
		*	pListItem = pNewList->ReadCurrentItem ( );
		*
		* @endcode
		*/
		ListItem*	ReadCurrentItem ( SMPVoid );

		/**
		* This function gets the next item from the list.
		*
		* @param	None
		*
		* @return 	This function returns ListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	ListItem	*pListItem;
		*	...
		*	pListItem = pNewList->ReadNextItem ( );
		*
		* @endcode
		*/
		ListItem*	ReadNextItem ( SMPVoid );

		/**
		* This function gets the previous item from the list.
		*
		* @param	None
		*
		* @return 	This function returns ListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	ListItem	*pListItem;
		*	...
		*	pListItem = pNewList->ReadPreviousItem ( );
		*
		* @endcode
		*/
		ListItem*	ReadPreviousItem ( SMPVoid );

		/**
		* This function changes the fisrt item as a currently selected item of the list.
		*
		* @param	None
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	...
		*	pNewList->SetFirstItemToCurrentItem ( );
		*
		* @endcode
		*/
		SMPInt	SetFirstItemToCurrentItem ( SMPVoid );

		/**
		* This function changes the last item as a currently selected item of the list.
		*
		* @param	None
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	...
		*	pNewList->SetLastItemToCurrentItem ( );
		*
		* @endcode
		*/
		SMPInt	SetLastItemToCurrentItem ( SMPVoid );

		/**
		* This function gets the number node available in the list.
		*
		* @param	None
		*
		* @return 	This function returns the number node available in the list.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		nSize;
		*	...
		*	nSize = pNewList->Size ( );
		*
		* @endcode
		*/
		SMPInt	Size ( SMPVoid );


		/**
		* This function deletes all the nodes from the list. This function is assumed that the data memory is allocated using SMPMemAloc().
		* So the data will be freed using SMPMemFree().
		*
		* @param	None
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	...
		*	pNewList->FreeAllListItem ( );
		*
		* @endcode
		*/
		SMPInt	FreeAllListItem ( SMPVoid );

		/**
		* This function deletes all the node from the list. The data should be deleted by the user in the callback.
		*
		* @param	fnListItemFree
		*				[IN] Callback function will call for delete the data.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	...
		*	pNewList->RemoveAllListItem ( FreeListItem );
		*
		*	SMPInt FreeListItem ( SMPAny* pvData )
		*	{
		*		SMPMemFree ( pvData );
		*		Return FALSE;
		*	}
		* @endcode
		*/
		SMPInt	RemoveAllListItem ( ListItemFree fnListItemFree );

		/**
		* This function gets the fist item data from the list.
		*
		* @param	None
		*
		* @return 	This function returns pointer of the data when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pInt;
		*	...
		*	pInt = ( SMPInt* ) pNewList->ReadFirstItemData ( );
		*
		* @endcode
		*/
		SMPAny*	ReadFirstItemData ( SMPVoid );

		/**
		* This function gets the last item data from the list.
		*
		* @param	None
		*
		* @return 	This function returns pointer of the data when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pInt;
		*	...
		*	pInt = ( SMPInt* ) pNewList->ReadLastItemData ( );
		*
		* @endcode
		*/
		SMPAny*	ReadLastItemData ( SMPVoid );

		/**
		* This function gets the current item data from the list.
		*
		* @param	None
		*
		* @return 	This function returns pointer of the data when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pInt;
		*	...
		*	pInt = ( SMPInt* ) pNewList->ReadCurrentItemData ( );
		*
		* @endcode
		*/
		SMPAny*	ReadCurrentItemData ( SMPVoid );

		/**
		* This function gets the next item data from the list.
		*
		* @param	None
		*
		* @return 	This function returns pointer of the data when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pInt;
		*	...
		*	pInt = ( SMPInt* ) pNewList->ReadNextItemData ( );
		*
		* @endcode
		*/
		SMPAny*	ReadNextItemData ( SMPVoid );

		/**
		* This function gets the previous item data from the list.
		*
		* @param	None
		*
		* @return 	This function returns pointer of the data when its succeed. Otherwise return NULL.
		*
		* @ingroup	SMPList
		*
		* <p><b>Example:</b>
		* @code
		*	SMPList	*pNewList = new SMPList ();
		*	SMPInt		*pInt;
		*	...
		*	pInt = ( SMPInt* ) pNewList->ReadPreviousItemData ( );
		*
		* @endcode
		*/
		SMPAny*	ReadPreviousItemData ( SMPVoid );

};

#ifdef __cplusplus
	}
#endif

#endif /* SMPLIST_H */

