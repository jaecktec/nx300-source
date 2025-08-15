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
* @file	ContainerInfo.h
* @brief	
* @author	Bharadwaj J(bharadwaj.j@samsung.com)
* @version	$1.0$
*/


#ifndef CONTAINER_INFO
#define CONTAINER_INFO

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"

class ContentsEnumerator;


/**
* @brief This class use for initialize CE
*
*/
class ContentsEnumeratorInitInfo
{
public :
	ContentsEnumeratorInitInfo()
	{
		path = NULL;
		category = 0;
		entry = 0;
	}
	~ContentsEnumeratorInitInfo()
	{
		if(path)
		{
			delete (path);
			path = NULL;
		}
	}
public :
	DMSAppString *path;
	SMPUint category;
	SMPUint entry;
};


class ContainerInfo
{

public :

	/**
	*    ContainerInfo Constructor
	*
	* @param      [in] char* ID, Container ID
	* @param      [in] char* parentID, Container's parent ID
	* @param      [in] char* name, Container name
	* @param      [in] const char* upnpClass, Container class
	* @param      [in] ContentsEnumeratorInitInfo* ceaInfo, Initial value of container
	* @return	None
	* @see
	* @remark	None
	*
	*/
    ContainerInfo(IN DMSAppString* ID,
		IN DMSAppString* parentID,
		IN DMSAppString* name,
		IN const DMSAppString* upnpClass,
		IN ContentsEnumeratorInitInfo* ceaInfo,
		IN DMSAppString* restricted);

	/**
	*    ContainerInfo Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
    ~ContainerInfo();

	/**
	*    Initialize CE class.
	*
	* @param      [in]
	* @param      [out]
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt ConnectCE(ContentsEnumerator* pCE);

	ContentsEnumerator* GetCE ( ); 
	
	DMSAppString* GetID ( );

	DMSAppString* GetParentID ( );

	DMSAppString* GetName ( );

	const DMSAppString* GetUPnPClass ( );

	ContentsEnumeratorInitInfo* ReadCEInfo ( );

	DMSAppString* GetAccessRestriction();

	
private :

	/**
	*    Container ID
	*
	* @see
	* @remark	None
	*
	*/
    DMSAppString *mID;

	/**
	*    Parent ID of container
	*
	* @see
	* @remark	None
	*
	*/
    DMSAppString *mParentID;

	/**
	*    Name of CDS Container
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mName;

	/**
	*    UPnP class name of container
	*
	* @see
	* @remark	None
	*
	*/
	const DMSAppString* mUPnPClass;

	/**
	*    SQL query message to get Item that inside of this container.
	*
	* @see
	* @remark	None
	*
	*/
    ContentsEnumeratorInitInfo* mCEInfo;

//Addition in new design. Previously mCEID (int)  was used to differentiate bw one CE and another.
    ContentsEnumerator* mCE;

	DMSAppString* AccessRestriction;

};


#endif

