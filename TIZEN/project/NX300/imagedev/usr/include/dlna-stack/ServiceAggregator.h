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
* @file		ServiceAggregator.h
* @brief	
* @author	Balasubramaniyan R
* @version	$1.0$
*/

/**
* 	   Author									ChangeDescription
*   
*	
*  
*/

#ifndef ServiceAggregator_H
#define ServiceAggregator_H


#include "SMPList.h"
#include "Service.h"
#include "CoreErrorCode.h"
#include "BasicPAL.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


/**
* @brief This class manages the service objects
*
*/
// edward 2012.08.13 code fix for porting from D3 to linux
//class ServiceAggregator : private SMPUncopyable
class ServiceAggregator
{

public :

	/**
	 * @brief ~ServiceAggregator
	 *		Destructor
	 *
	 * @param      [in] none
	 * @param      [out] none
	 * @return	 none
	 * @see
	 * @remark	   None
	 *
	 */
	~ServiceAggregator ( SMPVoid );

	/**
	 * @brief ServiceAggregator
	 *		Constructor
	 *
	 * @param      [in] none
	 * @param      [out] none
	 * @return	 none
	 * @see
	 * @remark	   None
	 *
	 */
	ServiceAggregator ( SMPVoid );

	ServiceAggregator ( SMPString *pName );

	/**
	 * @brief AddService
	 *		To add a service to the aggregator
	 *
	 * @param      [in] pService - Service to be added
	 * @param      [out] none
	 * @return	   CORE_ERROR_CODE - status
	 * @see
	 * @remark	   None
	 *
	 */
	CORE_ERROR_CODE AddService ( Service *pService );

	/**
	 * @brief RemoveService
	 *		To Remove the service based on the service
	 *
	 * @param      [in] Service - service which has to be removed.
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - status
	 * @see
	 * @remark	   None
	 *
	 */
	CORE_ERROR_CODE RemoveService ( Service *Service );

	/**
	 * @brief RemoveServiceBySocket
	 *		To Remove the service based on the socket fd
	 *
	 * @param      [in] hsd - socket fd
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - status
	 * @see
	 * @remark	   None
	 *
	 */
	CORE_ERROR_CODE RemoveServiceBySocket ( HSMPSocket hsd );

	/**
	 * @brief RemoveServiceByUniqueID
	 *		To Remove the service based on the unique id
	 *
	 * @param      [in] pUniqueID - unique id
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - status
	 * @see
	 * @remark	   None
	 *
	 */
	CORE_ERROR_CODE RemoveServiceByUniqueID ( SMPString* pUniqueID );

	/**
	 * @brief RemoveServiceByServiceID
	 *		To Remove the service based on the service id
	 *
	 * @param      [in] serviceID - service id
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - status
	 * @see
	 * @remark	   None
	 *
	 */
	CORE_ERROR_CODE RemoveServiceByServiceID ( SMPUint serviceID );

	/**
	 * @brief FindServiceBySocket
	 *		To Find the service based on socket fd
	 *
	 * @param      [in] hsd - socket fd
	 * @param      [out] none
	 * @return	 Service* - Service object
	 * @see
	 * @remark	   None
	 *
	 */
	Service* FindServiceBySocket ( HSMPSocket hsd );

	/**
	 * @brief FindServiceByUniqueID
	 *		To Find the service based on unique Id
	 *
	 * @param      [in] pUniqueID - unique id
	 * @param      [out] none
	 * @return	 Service* - Service object
	 * @see
	 * @remark	   None
	 *
	 */
	Service* FindServiceByUniqueID ( SMPString* pUniqueID );

	/**
	 * @brief FindServiceByServiceID
	 *		To Find the service based on service ID
	 *
	 * @param      [in] serviceID - service ID
	 * @param      [out] none
	 * @return	 Service* - Service object
	 * @see
	 * @remark	   None
	 *
	 */
	Service* FindServiceByServiceID ( SMPUint serviceID );

	/**
	 * @brief RemoveAllServices
	 *		To Remove all the services
	 *
	 * @param      [in] none
	 * @param      [out] none
	 * @return	 CORE_ERROR_CODE - status
	 * @see
	 * @remark	   None
	 *
	 */
	CORE_ERROR_CODE RemoveAllServices ( SMPVoid );

	/**
	* @brief RemoveAllServicesWithSocketClosing
	*		To Remove all the services With Socket Closing
	*
	* @param      [in] none
	* @param      [out] none
	* @return	 CORE_ERROR_CODE - status
	* @see
	* @remark	   None
	*
	*/
	CORE_ERROR_CODE RemoveAllServicesWithSocketClosing ( SMPVoid );

private :
	SMPVoid PrintService ( SMPVoid );

	/**
	 * @brief ListItemFree
	 *		To free the items
	 *
	 * @param      [in] pUserData - data which has to freed.
	 * @param      [out] none
	 * @return	 int - status
	 * @see
	 * @remark	   None
	 *
	 */
	static SMPInt ListItemFree ( SMPAny* pUserData );

	/**
	* @brief ListItemFreeWithSocketClosing
	*		To free the items With Socket Closing
	*
	* @param      [in] pUserData - data which has to freed.
	* @param      [out] none
	* @return	 int - status
	* @see
	* @remark	   None
	*
	*/
	static SMPInt ListItemFreeWithSocketClosing ( SMPAny* pUserData );

	/**
	 * @brief mpServiceList To Hold the service list
	 */
	SMPList* mpServiceList;

	/**
	 * @brief miServiceCount To Hold the service count
	 */
	SMPInt miServiceCount;

	SMPString* profileName;
};

#endif // ServiceAggregator_H

