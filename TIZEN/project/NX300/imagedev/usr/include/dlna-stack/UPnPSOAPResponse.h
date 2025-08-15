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
 * @file	UPnPSOAPResponse.h
 * @brief 	This file has declarations for UPnPSOAPResponse Class.
 * @author	Kim ( charles0.kim@samsung.com )
 * @version	$1.0$ 
 */
 
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef UPNPSOAPRESPONSE_H
#define UPNPSOAPRESPONSE_H

#include "CommPAL.h"


class UPnPSOAPResponse  
{

public:

	/**
		* @brief	Default constructor for UPnPSOAPResponse Class.
		*
		* @param	SMPVoid
		*
		* @return 	None
		*
		* @ingroup	UPnPSOAPResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    UPnPSOAPResponse ( SMPVoid );

 	/**
		* @brief	Destructor for UPnPSOAPResponse Class.
		*
		* @param	SMPVoid
		*
		* @return 	None
		*
		* @ingroup	UPnPSOAPResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    ~UPnPSOAPResponse ( SMPVoid );


public:

    /**
		* @brief	Getter of Socket
		*
		* @param 	SMPVoid 
		*
		* @return 	Socket Handle
		*
		* @ingroup	UPnPSOAPResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    HSMPSocket GetSocket ( SMPVoid ) const;

	/**
		* @brief	Setter of Socket
		*
		* @param 	[in] Socket Handle
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    SMPVoid	SetSocket ( HSMPSocket p_hSocket );

	/**
		* @brief	Getter of Action Name
		*
		* @param 	SMPVoid 
		*
		* @return 	Action Name
		*
		* @ingroup	UPnPSOAPResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    SMPString* GetActionName ( SMPVoid ) const;

	/**
		* @brief	Setter of Action Name
		*
		* @param 	[in] Action Name
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    SMPVoid SetActionName ( SMPString* p_pActionName );

	/**
		* @brief	Getter of Argument List
		*
		* @param 	SMPVoid 
		*
		* @return 	Argument List
		*
		* @ingroup	UPnPSOAPResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

    SMPList* GetOutArgumentList ( SMPVoid ) const;

	/**
		* @brief	Setter of Argument List
		*
		* @param 	[in] Argument List
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
		
    SMPVoid SetOutArgumentList ( SMPList* p_pOutArgumentList );

	/**
		* @brief	Getter of Service type
		*
		* @param 	SMPVoid 
		*
		* @return 	Service Type
		*
		* @ingroup	UPnPSOAPResponse
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/
	
    SMPString* GetServiceType ( SMPVoid ) const;

	/**
		* @brief	Setter of Service Type
		*
		* @param 	[in] Service Type
		*
		* @return 	SMPVoid
		*
		* @ingroup	UPnPSOAPRequest
		*
		*
		* <p><b>Example:</b>
		* @code
		*
		*
		* @endcode
		*/

    SMPVoid SetServiceType ( SMPString* p_pServiceType );


protected:

    HSMPSocket hSocket;		//## attribute hSocket

    SMPString* pActionName;		//## attribute pActionName

    SMPList* pOutArgumentList;		//## attribute pOutArgumentList

    SMPString* pServiceType;		//## attribute pServiceType


};


#endif // UPNPSOAPRESPONSE_H

