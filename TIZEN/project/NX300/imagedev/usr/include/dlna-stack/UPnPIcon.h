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
 * @file		UPnPIcon.h
 * @brief 		Manage the information related to Icon
 * @author  	Balasubramaniyan R
 * @version 	$1.0$
 */
 
/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef UPnP_Icon_H
#define UPnP_Icon_H

#include "SMPString.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"



/**
  * @brief	 This class serves as a main class for storing UPnP Icon information
  *
  * @par Functions:
  * @par Interface:
  * @par Sequence:
  * @par Example
  * @code
  * @endcode
  * @see
  * @author Balasubramaniyan R
  */


// edward 2012.08.13 code fix for porting from D3 to linux
//class UPnPIcon : private SMPUncopyable
class UPnPIcon
{
///    Constructors and destructors    ////
public :
	/**
	 * This is the constructor
	 * @param      [in] None
	 * @return	void
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPIcon();

	/**
	 * This is the destructor
	 * @param      [in] None
	 * @return	void
	 * @see		None
	 * @remark	None
	 *
	 */
	~UPnPIcon();


////    Additional operations    ////
public :
	/**
	 * This returns the mime type of this icon
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetMimeType
	 * @remark	None
	 *
	 */
	SMPString* GetMimeType( SMPVoid ) const;

	/**
	 * This function sets the Mime Type of this icon
	 * @param      [in] pszMimeType
	 * @return	void
	 * @see		GetMimeType
	 * @remark	None
	 *
	 */
	SMPVoid SetMimeType(const SMPString* pszMimeType);

	/**
	 * This returns the Width of this icon
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetWidth
	 * @remark	None
	 *
	 */
	SMPString* GetWidth( SMPVoid ) const;

	/**
	 * This function sets the Width of this icon
	 * @param      [in] pszWidth
	 * @return	void
	 * @see		GetWidth
	 * @remark	None
	 *
	 */
	SMPVoid SetWidth(const SMPString* pszWidth);

	/**
	 * This returns the Height of this icon
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetHeight
	 * @remark	None
	 *
	 */
	SMPString* GetHeight( SMPVoid ) const;

	/**
	 * This function sets the Height of this icon
	 * @param      [in] pszHeight
	 * @return	void
	 * @see		GetHeight
	 * @remark	None
	 *
	 */
	SMPVoid SetHeight(const SMPString* pszHeight);

	/**
	 * This returns the Depth of this icon
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetDepth
	 * @remark	None
	 *
	 */
	SMPString* GetDepth( SMPVoid ) const;

	/**
	 * This function sets the Depth of this icon
	 * @param      [in] pszDepth
	 * @return	void
	 * @see		GetDepth
	 * @remark	None
	 *
	 */
	SMPVoid SetDepth(const SMPString* pszDepth);

	/**
	 * This returns the Url of this icon
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetUrl
	 * @remark	None
	 *
	 */
	SMPString* GetUrl( SMPVoid ) const;

	/**
	 * This function sets the Url of this icon
	 * @param      [in] pszUrl
	 * @return	void
	 * @see		GetUrl
	 * @remark	None
	 *
	 */
	void SetUrl(const SMPString* pszUrl);


	/**
	 * This returns the URI of the icon exposed to the CP's.
	 * @param      [in] None
	 * @return	URI - NULL on failure
	 * @see		SetAppURI
	 * @remark	None
	 *
	 */
	SMPString* GetExposedURI( SMPVoid ) const;
	

	/**
	 * This function is to set the URI exposed to the external UPnP CP's.
	 * @param   URI
	 * @return	Void
	 * @see		
	 * @remark	None
	 *
	 */
	void SetExposedURI(const SMPString* pszUrl);

	/**
	 * This function reads the mime type
	 * @param   SMPVoid
	 * @return	Mime Type
	 * @see		
	 * @remark	None
	 *
	 */
	 
	const SMPString* ReadMimeType( SMPVoid );

	/**
	 * This function reads the width of the icon
	 * @param   SMPVoid
	 * @return	icon width
	 * @see		
	 * @remark	None
	 *
	 */	

	const SMPString* ReadWidth( SMPVoid );

	/**
	 * This function reads the height of the icon
	 * @param   SMPVoid
	 * @return	icon height
	 * @see		
	 * @remark	None
	 *
	 */	

	const SMPString* ReadHeight( SMPVoid );

	/**
	 * This function reads the depth of the icon
	 * @param   SMPVoid
	 * @return	icon depth
	 * @see		
	 * @remark	None
	 *
	 */	

	const SMPString* ReadDepth( SMPVoid );

	/**
	 * This function reads the width of the icon
	 * @param   SMPVoid
	 * @return	icon URL
	 * @see		
	 * @remark	None
	 *
	 */	
	 
	const SMPString* ReadUrl( SMPVoid );

	const SMPString* ReadExposedURI( SMPVoid );

////    Attributes    ////
private:

	/**
	* @brief
	*/
	SMPString* mpszMimeType;

	/**
	* @brief
	*/
	SMPString* mpszWidth;

	/**
	* @brief
	*/
	SMPString* mpszHeight;

	/**
	* @brief
	*/
	SMPString* mpszDepth;

	/**
	* @brief
	*/
	SMPString* mpszUrl;

	/**
	* @brief
	*/
	SMPString* mpszAppURI;
	
};


#endif // UPnP_Icon_H


