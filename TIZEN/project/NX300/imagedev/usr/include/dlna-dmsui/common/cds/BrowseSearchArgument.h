/*
* Samsung UPnP Framework ver 1.1 developed by TNR&D, Multimedia Lab
* =========================================================
* Copyright
* All rights reserved.
*
* This software is the confidential and proprietary information
* of Samsung Electronics, Inc. ("Confidential Information").  You
* shall not disclose such Confidential Information and shall use
* it only in accordance with the terms of the license agreement
* you entered into with Samsung.
*/

/**
* @file	BrowseSearchArgument.h
* @brief	
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/


#ifndef BROWSE_SEARCH_ARGUMENT_H
#define BROWSE_SEARCH_ARGUMENT_H

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"

//----------------------------------------------------------------------------
// BrowseSearchArgument.h
//----------------------------------------------------------------------------

/**
* @brief TODO
*
* This class kind of arguments structure for Browse, Search Action.
* Class is better method than structure when we need to allocation/deallocation memory for char pointer variable.
*/
class BrowseSearchArgument
{

public :

	/**
	*    BrowseSearchArgument Constructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	BrowseSearchArgument();

	/**
	*    BrowseSearchArgument Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	~BrowseSearchArgument();

	//Getters and Setters
	
	SMPInt GetReturnedCount ( ) ;

	SMPVoid SetReturnedCount ( SMPInt retCount );

	SMPInt GetRequestedCount ( ) ;

	SMPVoid SetRequestedCount ( SMPInt reqCount );

	SMPInt GetStartIndex ( ) ;

	SMPVoid SetStartIndex ( SMPInt startIndex );

	SMPInt GetTotalMatches ( ) ;

	SMPVoid SetTotalMatches ( SMPInt totalMatches );

	SMPInt GetUpdateID ( ) ;

	SMPVoid SetUpdateID ( SMPInt updateID );

	const DMSAppString* GetFilter ( ) ;

	SMPVoid SetFilter ( DMSAppString* filter ) ;

	const DMSAppString* GetContainerID ( ) ;

	SMPVoid SetContainerID ( DMSAppString* containerID ) ;

	const DMSAppString* GetParentContainerID ( ) ;

	SMPVoid SetParentContainerID ( DMSAppString* parentContainerID ) ;

	const DMSAppString* GetQueryString ( ) ;

	SMPVoid SetQueryString ( DMSAppString* queryString ) ;
	
	const DMSAppString* GetSortCriteria ( ) ;

	SMPVoid SetSortCriteria ( DMSAppString* sortCriteria ) ;
	
	const DMSAppString* GetBaseURL ( ) ;

	SMPVoid SetBaseURL ( DMSAppString* baseURL ) ;

private :

	/**
	* @brief A_ARG_TYPE_Count
	*
	* Number of objects returned in this result. If BrowseMetadata is specified in the BrowseFlags, then NumberReturned = 1
	*
	* @see
	* @remark	None
	*
	*/
	SMPInt mNumberReturned;

	/**
	* @brief A_ARG_TYPE_Count
	* Requested number of entries under the object specified by ObjectID.
	* RequestedCount =0 indicates request all entries.
	*
	* @see
	* @remark	None
	*
	*/
    SMPInt mRequestedCount;

	/**
	* @brief A_ARG_TYPE_Index
	*
	* Starting zero based offset to enumerate children under the container specified by ObjectID. Must be 0 if BrowseFlag is equal to
	* BrowseMetadata.
	*
	* @see
	* @remark	None
	*
	*/
    SMPInt mStartingIndex;

	/*
	* @brief A_ARG_TYPE_Count
	*
	* If BrowseMetadata is specified in the BrowseFlags then TotalMatches = 1,
	* else if BrowseDirectChildren is specified in the BrowseFlags then
	* TotalMatches = total number of objects in the container specified for the
	* Browse() action (independent of the starting index specified by the StartingIndex argument).
	* If the CDS cannot compute TotalMatches and NumberReturned is not equal to zero, then TotalMatches = 0.
	* If the CDS cannot compute TotalMatches and NumberReturned is equal to zero, then the CDS should return an error code 720.
	*
	* @see
	* @remark	None
	*
	*/
    SMPInt mTotalMatches;

	/**
	* @brief A_ARG_TYPE_UpdateID
	* ContainerUpdateID (see Terms, sec. 2.5.21)of the container being described if a container is specified in ObjectID. If the control point has an 
	* UpdateID for the container that is not equal to the UpdateID last returned, then the control point should refresh all its state relative to that container. If
	* the ObjectID is zero, then the UpdateID returned is SystemUpdateID (see sec. 2.5.20).
	*
	* @see
	* @remark	None
	*
	*/
    SMPInt mUpdateID;

	/**
	* @brief A_ARG_TYPE_Filter
	*
	* This variable is used in conjunction with those actions that include a Filter parameter. The commaseparated
	* list of property specifiers (including namespaces) indicates which metadata properties are to be
	* returned in the results from browsing or searching.
	* Both properties represented in CDS query results as XML elements, as well as properties represented as
	* element attributes, may be included in the comma-separated list.
	* If the Filter parameter is equal to ¡a*¡t, all properties are returned.
	* As a rule, all required properties are returned, but no optional properties will be returned unless explicitly
	* requested in the filter.
	* A CDS must always respond to Search() and Browse() requests with valid DIDL-Lite in the Result
	* parameter. Individual properties specified in the comma-separated filter list that would result in an invalid
	* DIDL-Lite Result are selectively ignored by the CDS.
	* By the same token, individual properties NOT specified in the comma-separated Filter list that are required
	* for a valid DIDL-Lite Result are automatically included. For example, since title is a required property for
	* both item and container objects, the <dc:title> element would automatically be included in all <item>s
	*
	* @see
	* @remark	None
	*
	*/
    DMSAppString *mFilter;

	/**
	* @brief A_ARG_TYPE_ObjectID
	*
	* Object currently being browsed. An ObjectID value of zero corresponds to
	* the root object of the Content Directory.
	*
	* @see
	* @remark	None
	*
	*/
    DMSAppString *mID;

	/**
	* @brief Parent container ID
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mParentID;

	/**
	* @brief Browse : A_ARG_TYPE_BrowseFlag
	*		 Search : A_ARG_TYPE_SearchCriteria
	*
	* [Browse]
	* This variable is used in conjunction with the browse actions. A BrowseFlag parameter specifies a browse
	* option to be used for browsing the Content Directory. Valid values are:
	* ? BrowseMetadata - this indicates that the properties of the object specified by the ObjectID parameter will be returned in the result.
	* ? BrowseDirectChildren - this indicates that first level objects under the object specified by ObjectID parameter will be returned in the result, as well as the metadata of all objects specified.
	*
	* [Search]
	* please refer to 2.5.5. A_ARG_TYPE_SearchCriteria in ContentDirectory 1.0 document
	*
	* @see
	* @remark	None
	*
	*/
    DMSAppString *mQueryString;

	/**
	* @brief A_ARG_TYPE_SortCriteria
	*
	* This variable is used in conjunction with those actions that include a SortCriteria parameter.
	* A_ARG_TYPE_SortCriteria is CSV list of signed property names, where signed means preceded by ¡y+¡®
	* or ¡o-¡¡ sign. The ¡h+¡¡ and ¡n-¡¡ indicate the sort is in ascending or descending order, respectively, with regard
	* to the value of its associated property. Properties appear in the list in order of descending sort priority. For
	* example, a value of "+upnp:artist,-dc:date,+dc:title" would sort first on artist in ascending order, then
	* within each artist by date in descending order (most recent first) and finally by title in ascending order. An
	* empty string indicates no sorting requested.
	* Note that only properties available in SortCapabilities can be sorted on.
	*
	* @see
	* @remark	None
	*
	*/
    DMSAppString *mSortCriteria;

	/**
	* @brief Content's URL Base for making URI
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mURLBase;
};


#endif

