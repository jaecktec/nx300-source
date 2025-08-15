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
 * @file	SMPAppList.h
 * @brief 	This file has declarations for the linked list concept. 
 * @author	Ganeshkumar T ( ganesh.kumar@samsung.com )
 * @version	$1.0$
 */

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/


#ifndef SMPAPPLIST_H
#define SMPAPPLIST_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
  * @defgroup SMPAPPLIST SMPAppList Structure
  */
  
/**
  * @brief Defining the TRUE value.
  */
#ifndef TRUE
#define	TRUE		1
#endif

/**
  * @brief Defining the FALSE value.
  */
#ifndef FALSE
#define	FALSE		0
#endif


/** 	 
 *  SMPApplist Structure typedef
 *
 * @ingroup SMPAPPLIST
 */
typedef struct stSMPAppList SMPAppList;


/**
 * SMPApplist Structure.
 * @ingroup SMPAPPLIST
 */
struct stSMPAppList
{
	void*		pvData;		/**< data node */
	SMPAppList*	pNext;		/**< next node pointer */
	SMPAppList*	pPrev;		/**< prev node pointer */
};


/**
  * This typedef defines the function called to remove the data item contained in the 
  * SMPApplist. This fucntion will be invoked to remove the data item on deletion.
  * @ingroup SMPAPPLIST
  */
typedef void (*SMPListItemFree)( void* pUserData );


/**
  * This function is used to generate a new SMPApplist.
  * @return Newly generated SMPApplist.
  * @ingroup SMPAPPLIST
  *
	*
	* <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*	SMPAppList *pArgList;
	*	pArgList = SMPListCreate();
	*
	*		....
	*	}
	*  @endcode
  */
SMPAppList*	SMPListCreate ( void );


/**
  * This function is used to add a new item to the given SMPAppList.
  *
  * @param pList
  *				[IN] The list to which the item is to be added.
  * @param pvListData
  *				[IN] The data item to be inserted in the list.
  * @return Success or Failure.
  * @ingroup SMPAPPLIST
  *
	* <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		pArgList = SMPListCreate();
	* 		SMPString* strUdn = new SMPString(_T("samsung123"));
	*		SMPListAddItem(pArgList, (SMPAny*)strUdn->GetString());
	*		....
	*	}
	*  @endcode
  */
int	SMPListAddItem ( SMPAppList* pList, void* pvListData );


/**
  * This function is used to delete an item from a given SMPAppList.
  *
  * @param pList
  *				[IN] The list from whichthe item is to be removed.
  * @param pvListData
  *				[IN] Item to be deleted.
  * @param fnListItemFree
  *				[IN] The function to be invoked to delete the item.
  * @return Success or Failure.
  * @ingroup SMPAPPLIST
    *
	* <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		stArgument* tempArg = NULL;
	*		pArgList = SMPListCreate();
	* 		SMPString* strUdn = new SMPString(_T("samsung123"));
	*		SMPListAddItem(pArgList, (SMPAny*)strUdn->GetString());
	*		tempArg = SMPListGetCurrentItemData(pArgList);
	*		SMPListDeleteItem ( &pArgList, tempArg, NULL );
	*		....
	*	}
	*  @endcode
  */
int	SMPListDeleteItem ( SMPAppList** pList, void* pvListData, SMPListItemFree fnListItemFree );


/**
  * This function is used retrieve the next item from the given SMPAppList.
  *
  * @param pList
  *				[IN] The list from which the item is to be retrieved.
  *
  * @return The next item on the list.
  * @ingroup SMPAPPLIST
  	* <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		SMPAny* tempNode;
	*		pArgList = SMPListCreate();
	* 		SMPString* strUdn = new SMPString(_T("samsung123"));
	*		SMPListAddItem(pArgList, (SMPAny*)strUdn->GetString());
	*		while(tempNode != NULL)
	*		{
	*			tempNode = SMPListGetNextItem(pArgList);
	*		}
	*		....
	*	}
	*  @endcode
  */
SMPAppList*	SMPListGetNextItem ( SMPAppList* pList );


/**
  * This function is used to retrieve the previous item from the given SMPAppList.
  *
  * @param pList
  *				[IN] The list from which the item is to be retrieved.
  * @return The previous item on the list.
  * @ingroup SMPAPPLIST
    	* <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		SMPAny* tempNode;
	*		pArgList = SMPListCreate();
	* 		SMPString* strUdn = new SMPString(_T("samsung123"));
	*		SMPListAddItem(pArgList, (SMPAny*)strUdn->GetString());
	*		while(tempNode != NULL)
	*		{
	*			tempNode = SMPListGetPreviousItem(pArgList);
	*		}
	*		....
	*	}
	*  @endcode
  */
SMPAppList*	SMPListGetPreviousItem ( SMPAppList* pList );


/**
  * This function is used retrieve data in next item from the given SMPAppList.
  *
  * @param pList
  *				[IN] The list from which the item is to be retrieved.
  * @return Pointer to the data.
  * @ingroup SMPAPPLIST
    * <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		SMPAny* tempNode;
	*		stArgument* tempArg = NULL;
	*		pArgList = SMPListCreate();
	* 		SMPString* strUdn = new SMPString(_T("samsung123"));
	*		SMPListAddItem(pArgList, (SMPAny*)strUdn->GetString());
	*		while(tempNode != NULL)
	*		{
	*			tempArg = SMPListGetNextItemData(pArgList);
	*		}
	*		....
	*	}
	*  @endcode
  */
void*	SMPListGetNextItemData ( SMPAppList* pList );


/**
  * This function is used retrieve data in previous item from the given SMPAppList.
  *
  * @param pList
  *				[IN] The list from which the item is to be retrieved.
  * @return Pointer to the data.
  * @ingroup SMPAPPLIST
        	* <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		SMPAny* tempNode;
	*		stArgument* tempArg = NULL;
	*		pArgList = SMPListCreate();
	* 		SMPString* strUdn = new SMPString(_T("samsung123"));
	*		SMPListAddItem(pArgList, (SMPAny*)strUdn->GetString());
	*		while(tempNode != NULL)
	*		{
	*			tempArg = SMPListGetPreviousItemData(pArgList);
	*		}
	*		....
	*	}
	*  @endcode
  */
void*	SMPListGetPreviousItemData ( SMPAppList* pList );


/**
  * This function is used to "free" all the items in the given SMPAppList.
  *
  * @param pList
  *				[IN] The list which is to be freed.
  * @return Success or Failure.
  * @ingroup SMPAPPLIST
  * <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		pArgList = SMPListCreate();
	*		....
	*		....
	*		SMPListFreeAllListItem(pArgList);
	*	}
	*  @endcode
  */
int	SMPListFreeAllListItem ( SMPAppList* pList );


/**
  * This function is used to remove all the items from the given list.
  *
  * @param pList
  *				[IN] The list which is to be freed.
  * @param fnListItemFree
  *				[IN] The function to be invoked to remove the data items.
  * @return Success or Failure.
  * @ingroup SMPAPPLIST
    * <p><b>Example: </b></p>
	*
	* @code
	* {
	*	void freeArgList(void* userdata){
	*		stArgument* tempArg = NULL;
	*		tempArg = (stArgument*)userdata;
	*		free(tempArg);
	*	}
	*	.......
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		pArgList = SMPListCreate();
	*		....
	*		....
	*		SMPListRemoveAllListItem(pArgList, freeArgList);
	*	}
	* }
	*  @endcode
  */
int	SMPListRemoveAllListItem ( SMPAppList* pList,  SMPListItemFree fnListItemFree );


/**
  * This function is used to retrieve the data in the current item in given SMPAppList.
  *
  * @param pList
  *				[IN] The list from which the item is to be retrieved.
  * @return Pointer to the data.
  * @ingroup SMPAPPLIST
  * <p><b>Example: </b></p>
	*
	* @code
	* 	{
	*		.....
	*		SMPAppList *pArgList;
	*		SMPAny* tempNode;
	*		stArgument* tempArg = NULL;
	*		pArgList = SMPListCreate();
	* 		SMPString* strUdn = new SMPString(_T("samsung123"));
	*		SMPListAddItem(pArgList, (SMPAny*)strUdn->GetString());
	*		while(tempNode != NULL)
	*		{
	*			tempArg = SMPListGetCurrentItemData(pArgList);
	*		}
	*		....
	*	}
	*  @endcode
  */
void* SMPListGetCurrentItemData ( SMPAppList* pList );

#ifdef __cplusplus
	}
#endif

#endif /* SMPAPPLIST_H */

