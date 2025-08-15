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
 * This file implements the linked list like add node, delete node, traverse the list, etc.,.
 * @name		DMSCDSList.h
 * @author		Ganesh
 * @version	$1.0$
 */

#ifndef DMSCDSLIST_H
#define DMSCDSLIST_H



#ifdef __cplusplus
extern "C" {
#endif

#include "SMPDataTypeUI.h"

#ifndef TRUE
 #define	TRUE		1
#endif

#ifndef FALSE
 #define	FALSE		0
#endif

/**
* @brief DMSCDSListItem Structure
*
* This structure stores the linked list data structure.
* @ingroup	DMSCDSList
*/
typedef struct stDMSCDSListItem DMSCDSListItem;

/**
* @brief DMSCDSListItem Structure
*
* This structure stores the linked list data structure.
* @ingroup	DMSCDSList
*/
struct stDMSCDSListItem
{
	/** Data of the node */
	SMPAny*		pvData;
	/** Pointer of the next node */
	DMSCDSListItem*		pNext;	
	/** Pointer of the previous node */
	DMSCDSListItem*		pPrev;		
};

/**
* This is a callback function is used to free the memory allocated for the data of a node.
*The node/nodes are freed by DeleteCurrentItem/RemoveAllDMSCDSListItem. But the data is freed using this function pointer.
*
* @param	pUserData - void pointer data to free by user.
*
* @return 	None
*
* @see		DeleteCurrentItem, RemoveAllDMSCDSListItem
*
* @ingroup	DMSCDSList
*
* <p><b>Example:</b>
* @code
*
*	DMSCDSList	*pNewList = new DMSCDSList ( );
*	SMPInt			*pData = DMSAppMemAllocMA ( sizeof ( int ) );
*
*	*pData = 10;
*	pNewList->AddItem (  pData );
*	....
*	pNewList->RemoveAllDMSCDSListItem ( FreeListData );
*
*
*	void FreeListData ( void *pvData )
*	{
*		MemFree ( pvData );
*	}
* @endcode
*
*/
//typedef SMPInt (*DMSCDSListItemFree)( SMPAny* pUserData );

/**
* This class provides the handling of the linked list data structure.
* @ingroup	DMSCDSList
*/

class DMSCDSList
{
	private:
		DMSCDSListItem*	pFirst; /* First item of the list*/
		DMSCDSListItem*	pLast; /* Last item of the list*/
		DMSCDSListItem*	pCurr; /* Current item of the list*/
		SMPInt		nSize; /* Size of the list*/
		typedef SMPInt (*DMSCDSListItemFree)( SMPAny* pUserData );
		
	public:
		DMSCDSList ( );
		~DMSCDSList ( );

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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	SMPInt		*pTemp = ( SMPInt* ) DMSAppMemAlloc ( sizeof ( SMPInt ) );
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	SMPInt		*pTemp = ( SMPInt* ) DMSAppMemAlloc ( sizeof ( SMPInt ) );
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	SMPInt		*pTemp = ( SMPInt* ) DMSAppMemAlloc ( sizeof ( SMPInt ) );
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	SMPInt		*pTemp = ( SMPInt* ) DMSAppMemAlloc ( sizeof ( SMPInt ) );
		*	...
		*	pNewList->DeleteItem ( ( SMPAny* ) pTemp );
		*	DMSAppMemFree ( pTemp );
		*
		* @endcode
		*/
		SMPInt	DeleteItem ( SMPAny* pvListData );

		/**
		* This function deletes the current node from the list. The data should be deleted by the user in the callback.
		*
		* @param	fnDMSCDSListItemFree
		*				[IN] Callback function will call for delete the data.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	...
		*	pNewList->DeleteItem ( FreeDMSCDSListItem );
		*
		*	SMPInt FreeDMSCDSListItem ( SMPAny* pvData )
		*	{
		*		DMSAppMemFree ( pvData );
		*		Return FALSE;
		*	}
		* @endcode
		*/
		SMPInt	DeleteCurrentItem ( DMSCDSListItemFree fnDMSCDSListItemFree );

		/**
		* This function deletes the current item from the list.
		*
		* @param	pDMSCDSListItem
		*				[IN] DMSCDSListItem to delete from the list.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	DMSCDSListItem	*pDMSCDSListItem;
		*	...
		*	pDMSCDSListItem = pNewList->ReadFistItem ( );
		*	pNewList->DeleteCurrentItem ( pDMSCDSListItem );
		*
		* @endcode
		*/
		SMPInt	DeleteCurrentItem ( DMSCDSListItem* pDMSCDSListItem );

		/**
		* This function gets the current item from the list.
		*
		* @param	None
		*
		* @return 	This function returns DMSCDSListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	DMSCDSListItem	*pDMSCDSListItem;
		*	...
		*	pDMSCDSListItem = pNewList->ReadFistItem ( );
		*
		* @endcode
		*/
		DMSCDSListItem*	ReadFirstItem ( SMPVoid );

		/**
		* This function gets the last item from the list.
		*
		* @param	None
		*
		* @return 	This function returns DMSCDSListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	DMSCDSListItem	*pDMSCDSListItem;
		*	...
		*	pDMSCDSListItem = pNewList->ReadLastItem ( );
		*
		* @endcode
		*/
		DMSCDSListItem*	ReadLastItem ( SMPVoid );

		/**
		* This function gets the current item from the list.
		*
		* @param	None
		*
		* @return 	This function returns DMSCDSListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	DMSCDSListItem	*pDMSCDSListItem;
		*	...
		*	pDMSCDSListItem = pNewList->ReadCurrentItem ( );
		*
		* @endcode
		*/
		DMSCDSListItem*	ReadCurrentItem ( SMPVoid );

		/**
		* This function gets the next item from the list.
		*
		* @param	None
		*
		* @return 	This function returns DMSCDSListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	DMSCDSListItem	*pDMSCDSListItem;
		*	...
		*	pDMSCDSListItem = pNewList->ReadNextItem ( );
		*
		* @endcode
		*/
		DMSCDSListItem*	ReadNextItem ( SMPVoid );

		/**
		* This function gets the previous item from the list.
		*
		* @param	None
		*
		* @return 	This function returns DMSCDSListItem pointer when its succeed. Otherwise return NULL.
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	DMSCDSListItem	*pDMSCDSListItem;
		*	...
		*	pDMSCDSListItem = pNewList->ReadPreviousItem ( );
		*
		* @endcode
		*/
		DMSCDSListItem*	ReadPreviousItem ( SMPVoid );

		/**
		* This function changes the fisrt item as a currently selected item of the list.
		*
		* @param	None
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	SMPInt		nSize;
		*	...
		*	nSize = pNewList->Size ( );
		*
		* @endcode
		*/
		SMPInt	Size ( SMPVoid );

		/**
		* This function deletes all the nodes from the list.
		*
		* @param	None
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	...
		*	pNewList->DeleteAllDMSCDSListItem ( );
		*
		* @endcode
		*/
		//SMPInt	DeleteAllDMSCDSListItem ( SMPVoid );

		/**
		* This function deletes all the nodes from the list. This function is assumed that the data memory is allocated using DMSAppMemAloc().
		* So the data will be freed using DMSAppMemFree().
		*
		* @param	None
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	...
		*	pNewList->FreeAllDMSCDSListItem ( );
		*
		* @endcode
		*/
		SMPInt	FreeAllDMSCDSListItem ( SMPVoid );

		/**
		* This function deletes all the node from the list. The data should be deleted by the user in the callback.
		*
		* @param	fnDMSCDSListItemFree
		*				[IN] Callback function will call for delete the data.
		*
		* @return 	This function returns FALSE when its succeed. Otherwise return TRUE.
		*
		* @see		AddItem, AddItemBeforeCurrentNode, AddItemAfterCurrentNode
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
		*	...
		*	pNewList->RemoveAllDMSCDSListItem ( FreeDMSCDSListItem );
		*
		*	SMPInt FreeDMSCDSListItem ( SMPAny* pvData )
		*	{
		*		DMSAppMemFree ( pvData );
		*		Return FALSE;
		*	}
		* @endcode
		*/
		SMPInt	RemoveAllListItem ( DMSCDSListItemFree fnDMSCDSListItemFree );

		/**
		* This function gets the fist item data from the list.
		*
		* @param	None
		*
		* @return 	This function returns pointer of the data when its succeed. Otherwise return NULL.
		*
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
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
		* @ingroup	DMSCDSList
		*
		* <p><b>Example:</b>
		* @code
		*	DMSCDSList	*pNewList = new DMSCDSList ();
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

#endif // DMSCDSLIST_H


