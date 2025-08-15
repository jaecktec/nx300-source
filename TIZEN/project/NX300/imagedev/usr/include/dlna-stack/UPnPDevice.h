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
* @file		UPnPDevice.h
* @brief		Manage the information related to Control Device, i.e. device specs and service specs.
* @author	Balasubramaniyan R
* @version	$1.0$
*/

/**
* 	   Author				ChangeDescription
*   
*  
*  
*  
*/

#ifndef UPnPDevice_H
#define UPnPDevice_H

/* Header files included */
#include "UPnPService.h"
#include "UPnPAction.h"
#include "UPnPIcon.h"
#include "XMLUtils.h"
// edward 2012.08.13 code fix for porting from D3 to linux
//#include "SMPUncopyable.h"


typedef struct
{
	SMPString* pTagName;
	SMPString* pTagValue;
}stDescField;
/**
  * @brief	 This class serves as a main class for storing UPnP control device information. DMS/DMC can use this store
  * information regarding an UPnP Device. One instance will be created for DMS. DMC will create as many instances
  * as the number of devices detected. This class serves as a root class. This contains branches as UPnPService classes.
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
//class UPnPDevice : private SMPUncopyable
class UPnPDevice
{

////    Constructors and destructors    ////
public :
	/**
	 * This is the constructor
	 * @param      [in] pszConfigFileName - The filename of DMS config file. DMC will pass NULL
	 * @param      [out] None
	 * @return	SMPVoid
	 * @see		None
	 * @remark	File name is complete path C:\DMS\DeviceDesc\DeviceDesc.xml
	 *
	 */
	UPnPDevice ( const SMPString* pszDeviceDescPath = NULL );

	/**
	 *  This is the destructor
	 * @param      [in] None
	 * @param      [out] None
	 * @return	SMPVoid
	 * @see		None
	 * @remark	None
	 *
	 */
	virtual ~UPnPDevice ( SMPVoid );


////    Operations    ////
public:

	/**
	 * This function returns the UPNPService list. This list contains information aout all the services
	 * within this device
	 * @param      [in] None
	 * @return	DLNAList*
	 * @see		GetUPnPService
	 * @remark	None
	 *
	 */
	SMPList* GetUPnPServiceList ( SMPVoid ) const;

	/**
	 * This returns the reference of UPnPService for the service that corresponds to a given event URL
	 * @param      [in] szEventURL - The event URL
	 * @return	UPnPService*
	 * @see		GetUPnPServiceList
	 * @remark	None
	 *
	 */
	UPnPService* GetUPnPService ( const SMPString* szEventURL );

	/**
	 * This functions adds an UPnPService into this device instance
	 * @param      [in] pUPnPService -the swervice instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		RemoveUPnPService
	 * @remark	None
	 *
	 */
	SMPInt AddUPnPService ( UPnPService* pUPnPService );

	/**
	 * This functions removes an UPnP service.
	 * @param      [in] pUPnPService -the swervice instance
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		AddUPnPService
	 * @remark	None
	 *
	 */
	SMPInt RemoveUPnPService ( UPnPService* pUPnPService );

	/**
	 * This deletes all the service instances within the device
	 * @param      [in] None
	 * @return	int
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt RemoveUPnPServiceList ( SMPVoid );

	SMPInt RemoveAdditionalFieldsList();
	/**
	 * This constructs the UPnPService*
	 * @param      [in] None
	 * @return	UPnPService*
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPService* ConstructUPnPService ( SMPVoid );

	/**
	 * This returns UPnPService* based on ServiceType string from the services of this UPnPDevice
	 * @param      [in] pszServiceType -the service type
	 * @return	UPnPService*
	 * @see		FindServiceById
	 * @remark	None
	 *
	 */
	UPnPService* FindServiceByType ( SMPString* pszServiceType );

	/**
	 * This returns UPnPService* based on ServiceID string from the services of this UPnPDevice
	 * @param      [in] pszServiceId - the service ID
	 * @return	UPnPService*
	 * @see		FindServiceByType
	 * @remark	This function takes two strings: For eg: either "urn:upnp-org:serviceId:DimmingService.0001" or "DimmingService"
	 *
	 */
	UPnPService* FindServiceById ( SMPString* pszServiceId );
	/**
	* @param      [in]
	* @return
	* @warning	None
	* @exception	None
	* @see		None
	* @remark	None
	*
	*/
	UPnPService* FindServiceByName(SMPString* pszServiceName);

	/**
	 * This functions returns the list of the Icon instances for this UPnPDevice
	 * @param      [in] None
	 * @return	DLNAList*
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPList* GetDeviceIconList ( SMPVoid ) const;

	/**
	 * To add a UPnPIcon* instance to UPnPDevice
	 * @param      [in] pIcon - the instance of UPnPIcon
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		RemoveDeviceIcon
	 * @remark	None
	 *
	 */
	SMPInt AddDeviceIcon ( UPnPIcon* pIcon );

	/**
	 * to remove an icon information from a device.
	 * @param      [in] pIcon - the instance of UPnPIcon
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		AddDeviceIcon
	 * @remark	None
	 *
	 */
	SMPInt RemoveDeviceIcon ( UPnPIcon* pIcon );

	/**
	 * This removes the device icon list from the device
	 * @param      [in] None
	 * @return	int ( DLNA_FAILED/DLNA_SUCCESS )
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt RemoveDeviceIconList ( SMPVoid );

	/**
	 * This constructs an icon instance
	 * @param      [in] None
	 * @return	UPnPIcon*
	 * @see		None
	 * @remark	None
	 *
	 */
	UPnPIcon* ConstructDeviceIcon ( SMPVoid );

	SMPList* GetUPnPDeviceList() const;

	UPnPDevice* GetUPnPDevice(const SMPString* szUDN);

	SMPInt AddUPnPDevice(UPnPDevice* pUPnPDevice);

	SMPInt RemoveUPnPDevice(UPnPDevice* pUPnPDevice);

	SMPInt RemoveUPnPDeviceList(SMPVoid);
	
	SMPString* GetRemoteUIDescFileForIP(SMPString* pReqRecvOnIpAddress);

	/**
	 * This returns the description file xml. This function could be used for both service and device description
	 * @param      [in] pszDescFileUrl - url of the description file.
	 * @return	char* - the description file buffer
	 * @see		None
	 * @remark	This function could be used by the http server to send the description buffer
	 *
	 */
	SMPString* GetDescXML ( SMPString* pszDescFileUrl ,SMPString* pReqRecvOnIpAddress);

	/**
	 * This returns the description file size. This function could be used for both service and device description
	 * @param      [in] pszDescFileUrl - url of the description file.
	 * @return	int - file size
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt GetDescXMLSize ( SMPString* pszDescFileUrl ) const;

	/**
	 * This function returns the device description URL
	 * @param      [in] None
	 * @return	char*
	 * @see		SetDescriptionURL
	 * @remark	This is used by http server
	 *
	 */
	SMPString* GetDescriptionURL ( SMPVoid ) const;

	/**
	 * This function sets device description URL
	 * @param      [in] pszDescriptionURL - the URL
	 * @return	SMPVoid
	 * @see		GetDescriptionURL
	 * @remark	None
	 *
	 */
	SMPVoid SetDescriptionURL ( SMPString* pszDescriptionURL );

	/**
	 * This returns minor version of device spec
	 * @param      [in] None
	 * @return	char*
	 * @see		SetSpecMinorVer
	 * @remark	None
	 *
	 */
	SMPString* GetSpecMinorVer ( SMPVoid ) const;

	/**
	 * This sets the device spec minor version
	 * @param      [in] pszSpecMinorVer -the minor version
	 * @return	SMPVoid
	 * @see		GetSpecMinorVer
	 * @remark	None
	 *
	 */
	SMPVoid SetSpecMinorVer ( SMPString* pszSpecMinorVer );

	/**
	 * This function returns device spec major version
	 * @param      [in] None
	 * @return	char*
	 * @see		SetSpecMajorVer
	 * @remark	None
	 *
	 */
	SMPString* GetSpecMajorVer ( SMPVoid ) const;

	/**
	 * This function sets the device spec major version.
	 * @param      [in] pszSpecMajorVer
	 * @return	SMPVoid
	 * @see		GetSpecMajorVer
	 * @remark	None
	 *
	 */
	SMPVoid SetSpecMajorVer ( SMPString* pszSpecMajorVer );

	/**
	 * This function returns the information about Dlna Doc
	 * @param      [in] None
	 * @return	char*
	 * @see		SetDlnaDoc
	 * @remark	None
	 *
	 */
	SMPString* GetDlnaDoc ( SMPVoid ) const;

	/**
	 * This function sets the DlnaDoc information
	 * @param      [in] pszDlnaDoc
	 * @return	SMPVoid
	 * @see		GetDlnaDoc
	 * @remark	None
	 *
	 */
	SMPVoid SetDlnaDoc ( SMPString* pszDlnaDoc );

	/**
	 * This function returns the dlna capabilities of the device
	 * @param      [in] None
	 * @return	char* - NULL if no capabilities
	 * @see		SetDlnaCapabilities
	 * @remark	None
	 *
	 */
	SMPString* GetDlnaCapabilities ( SMPVoid ) const;

	/**
	 * This sets the dlna capabilities of the device
	 * @param      [in] pszDlnaCapabilities
	 * @return	SMPVoid
	 * @see		GetDlnaCapabilities
	 * @remark	None
	 *
	 */
	SMPVoid SetDlnaCapabilities ( SMPString* pszDlnaCapabilities );

	/**
	 * This returns the device type of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetDeviceType
	 * @remark	None
	 *
	 */
	SMPString* GetDeviceType ( SMPVoid ) const;

	/**
	 * This returns the device type of the device ignoring the version information
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetDeviceType
	 * @remark	None
	 *
	 */
	SMPString* GetDeviceTypeWithoutVersion ( SMPVoid ) const;

	/**
	 * This sets the device type of the device
	 * @param      [in] None
	 * @return	SMPVoid
	 * @see		GetDeviceType
	 * @remark	None
	 *
	 */
	SMPVoid SetDeviceType ( SMPString* pszDeviceType );

	/**
	 * This returns the Friendly Name of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetFriendlyName
	 * @remark	None
	 *
	 */
	SMPString* GetFriendlyName ( SMPVoid ) const;

	/**
	 * This sets the Friendly Name of the device
	 * @param      [in] pszFriendlyName
	 * @return	SMPVoid
	 * @see		GetFriendlyName
	 * @remark	None
	 *
	 */
	SMPVoid SetFriendlyName ( SMPString* pszFriendlyName );

	/**
	 * This returns the Manufacturer of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetManufacturer
	 * @remark	None
	 *
	 */
	SMPString* GetManufacturer ( SMPVoid ) const;

	/**
	 * This sets the Manufacturer of the device
	 * @param      [in] pszManufacturer
	 * @return	SMPVoid
	 * @see		GetManufacturer
	 * @remark	None
	 *
	 */
	SMPVoid SetManufacturer ( SMPString* pszManufacturer );

	/**
	 * This returns the Manufacturer Url of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetManufacturerUrl
	 * @remark	None
	 *
	 */
	SMPString* GetManufacturerUrl ( SMPVoid ) const;

	/**
	 * This sets the Manufacturer Url of the device
	 * @param      [in] pszManufacturerUrl
	 * @return	SMPVoid
	 * @see		GetManufacturerUrl
	 * @remark	None
	 *
	 */
	SMPVoid SetManufacturerUrl ( SMPString* pszManufacturerUrl );

	/**
	 * This returns the Model Description of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetModelDescription
	 * @remark	None
	 *
	 */
	SMPString* GetModelDescription ( SMPVoid ) const;

	/**
	 * This sets the Model Description of the device
	 * @param      [in] pszModelDescription
	 * @return	SMPVoid
	 * @see		GetModelDescription
	 * @remark	None
	 *
	 */
	SMPVoid SetModelDescription ( SMPString* pszModelDescription );

	/**
	 * This returns the Model Name of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetModelName
	 * @remark	None
	 *
	 */
	SMPString* GetModelName ( SMPVoid ) const;

	/**
	 * This sets the Model Name of the device
	 * @param      [in] pszModelName
	 * @return	SMPVoid
	 * @see		GetModelName
	 * @remark	None
	 *
	 */
	SMPVoid SetModelName ( SMPString* pszModelName );

	/**
	 * This returns the Model Number of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetModelNumber
	 * @remark	None
	 *
	 */
	SMPString* GetModelNumber ( SMPVoid ) const;

	/**
	 * This sets the Model Number of the device
	 * @param      [in] pszModelNumber
	 * @return	SMPVoid
	 * @see		GetModelNumber
	 * @remark	None
	 *
	 */
	SMPVoid SetModelNumber ( SMPString* pszModelNumber );

	/**
	 * This returns the Model Url of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetModelUrl
	 * @remark	None
	 *
	 */
	SMPString* GetModelUrl ( SMPVoid ) const;

	/**
	 * This sets the Model Url of the device
	 * @param      [in] pszModelUrl
	 * @return	SMPVoid
	 * @see		GetModelUrl
	 * @remark	None
	 *
	 */
	SMPVoid SetModelUrl ( SMPString* pszModelUrl );

	/**
	 * This returns the Device UDN of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetDeviceUDN
	 * @remark	None
	 *
	 */
	SMPString* GetDeviceUDN ( SMPVoid ) const;

	/**
	 * This sets the Device UDN of the device
	 * @param      [in] pszDeviceUDN
	 * @return	SMPVoid
	 * @see		GetDeviceUDN
	 * @remark	None
	 *
	 */
	SMPVoid SetDeviceUDN ( SMPString* pszDeviceUDN );

	/**
	* This returns the Location of the device
	* @param      [in] None
	* @return	SMPString* - NULL on failure
	* @see		SetLocation
	* @remark	None
	*
	*/
	SMPString* GetLocation ( SMPVoid ) const;

	/**
	* This sets the Location of the device
	* @param      [in] pszLocation
	* @return	SMPVoid
	* @see		GetLocation
	* @remark	None
	*
	*/
	SMPVoid SetLocation ( SMPString* pszLocation );

	/**
	 * This returns the Url Base of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetUrlBase
	 * @remark	None
	 *
	 */
	SMPString* GetUrlBase ( SMPVoid ) const;

	/**
	 * This sets the Url Base of the device
	 * @param      [in] pszUrlBase
	 * @return	SMPVoid
	 * @see		GetUrlBase
	 * @remark	None
	 *
	 */
	SMPVoid SetUrlBase ( SMPString* pszUrlBase );

	/**
	 * This returns the UPC of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetUPC
	 * @remark	None
	 *
	 */
	SMPString* GetUPC ( SMPVoid ) const;

	/**
	 * This sets the UPC of the device
	 * @param      [in] pszUPC
	 * @return	SMPVoid
	 * @see		GetUPC
	 * @remark	None
	 *
	 */
	SMPVoid SetUPC ( SMPString* pszUPC );


	/**
	 * This returns the Serial Number of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetSerialNumber
	 * @remark	None
	 *
	 */
	SMPString* GetSerialNumber ( SMPVoid ) const;

	/**
	 * This sets the Serial Number of the device
	 * @param      [in] pszSerial
	 * @return	SMPVoid
	 * @see		GetSerialNumber
	 * @remark	None
	 *
	 */
	SMPVoid SetSerialNumber ( SMPString* pszSerial );


	/**
	 * This returns the Presentation URL of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetPresentationURL
	 * @remark	None
	 *
	 */
	SMPString* GetPresentationURL ( SMPVoid ) const;

	/**
	 * This sets the Presentation URL of the device
	 * @param      [in] pszPresentationURL
	 * @return	SMPVoid
	 * @see		GetPresentationURL
	 * @remark	None
	 *
	 */
	SMPVoid SetPresentationURL ( SMPString* pszPresentationURL );

	/**
	 * This returns the Device IP of the device
	 * @param      [in] None
	 * @return	char* - NULL on failure
	 * @see		SetDeviceIP
	 * @remark	None
	 *
	 */
	SMPString* GetDeviceIP ( SMPVoid ) const;

	/**
	 * This sets the Device IP of the device
	 * @param      [in] pszDeviceIP
	 * @return	SMPVoid
	 * @see		GetDeviceIP
	 * @remark	None
	 *
	 */
	SMPVoid SetDeviceIP ( SMPString* pszDeviceIP );

	/**
	 * This returns the port of the device
	 * @param      [in] None
	 * @return	int
	 * @see		SetDevicePort
	 * @remark	This is used by the http server to know the port of the DMS
	 *
	 */
	SMPInt GetDevicePort ( SMPVoid ) const;

	/**
	 * This sets the device port of DMS
	 * @param      [in] DevicePort
	 * @return	SMPVoid
	 * @see		GetDevicePort
	 * @remark	This is used by the http server to know the port of the DMS
	 *
	 */
	SMPVoid SetDevicePort ( SMPInt DevicePort );

	/**
	 * This returns the Max Age of the device
	 * @param      [in] None
	 * @return	int
	 * @see		SetMaxAge
	 * @remark	None
	 *
	 */
	SMPInt GetMaxAge ( SMPVoid );

	/**
	 * This sets the Max Age of DMS
	 * @param      [in] maxAge
	 * @return	SMPVoid
	 * @see		GetDevicePort
	 * @remark	None
	 *
	 */
	SMPVoid SetMaxAge ( SMPInt maxAge );

	/**
	 * This function parses the device description file, populates the device, service information
	 * @param      [in] pXmlData - the xml buffer
	 * @param      [in] isDMS - the variable which is used to distinguish between DMS & DMC parsing
	 * @return	int error value
	 * @see		None
	 * @remark	None
	 *
	 */
	SMPInt ParseDeviceDescFile (SMPString* pXmlData = NULL, SMPBool isFileDescription = FALSE);

	/**
	* @param      [in]
	* @return	int
	* @warning	None
	* @exception	None
	* @see		None
	* @remark
	*
	*/
	SMPInt ModifyPropertyofDeviceDescFile(SMPString *pTag, SMPString *pValue, SMPString* pStartOffsetKeyword);

	/**
	* This function is used for the embedded devices . In the embedded device hierarchy some devices may be of non-DLNA type.
	* @param      [in] pTargetDeviceType - The device Type 
	* @return	SMPBool
	* @warning	None
	* @exception	None
	* @see		None
	* @remark
	*
	*/
	SMPBool IsValidChildAvailable(SMPString* pTargetDeviceType);

	/**
	* This function is used find whether a particular service is within this device
	* @param      [in] pService - The service string
	* @return	SMPBool
	* @warning	None
	* @exception	None
	* @see		None
	* @remark	This is used in case of Control Actions. To check whether the service accompanying a action is valid or not
	*
	*/
	SMPBool IsServiceValid(SMPString* pService);	

	SMPString* GetDescFieldValue(SMPString* FieldName);//Manjunath::

	SMPString* GetDescFieldValue(SMPString* pServiceName, SMPString* FieldName);
		
	SMPString* GetDescriptionTagValue(SMPString* FieldName);

	/*
	* This function used to get device description xml data\n
	*
	* @param	None
	* @return 	SMPString if there is not data, NULL will be returned.
	* @see
	* @remark	None
	*/
	SMPChar* GetDescriptionXMLDataMA();	

	/**
	* @brief: this function is used to get the validity of the device.
	*/
	SMPBool GetDeviceValidity( SMPVoid );

	/**
	* @brief: this function is used to set the validity of the device.
	*/
	SMPVoid SetDeviceValidity( SMPBool nValid);

protected :

	SMPInt __ParserDescription( SMPXmlParser *xp, SMPBool isFileDescription );

	SMPInt __UpdateAdditionalFieldsInDescFile( SMPXmlParser* xp, SMPNodeXml* pChildNode );

	SMPInt __ParseService( SMPBool isFileDescription, SMPXmlParser * xp, UPnPDevice* pDevice = NULL  );

	SMPInt __ParseIcon( SMPXmlParser * xp, UPnPDevice* pDevice = NULL  );

	void __ParseSpecVersion( SMPXmlParser * xp );

	/**
	* @brief
	*/
	SMPString* __GetServiceDescFile ( SMPString* pszUrl ) const;

	/**
	* @brief
	*/
	SMPInt __GetServiceDescFileSize ( SMPString* pszUrl ) const;

	/**
	* @param      [in] strFullServiceTypeString
	* @return		serviceType
	* @warning	serviceType will be allocated in memory, so a caller must free the memory
	*
	*/
	SMPString* __extractServiceType ( const SMPString *strFullServiceTypeString );

	/**
	* @param      [in] strFullServiceTypeString
	* @return		serviceType
	* @warning	serviceType will be allocated in memory, so a caller must free the memory
	*
	*/
	SMPString* __extractServiceName(const SMPString *strFullServiceTypeString);

	/**
	* @param      [in] strFullServiceTypeString
	* @return		serviceVersion
	* @warning	serviceVersion will be allocated in memory, so a caller must free the memory
	*
	*/
	SMPString* __extractServiceVersion ( const SMPString *strFullServiceTypeString );

	SMPInt __AddEmbeddedDevice(SMPXmlParser * xp, UPnPDevice* pParentDevice = NULL );

	SMPVoid InitializeUPnPDevice( const SMPString* pszDescriptionPath );

	SMPVoid TerminateUPnPDevice();

	SMPInt 	StoreDeviceDescriptionIntoTheFile();

	SMPVoid __ClearVolatileData();
	
////    Attributes    ////
protected :
	/**
	* @brief	This member variable has description file location path.
	* ex) "/user/DLNA/description "
	*/
	SMPString* mpszDescriptionPath;
	/**
	* @brief
	*/
	SMPString* mpszDescriptionURL;
	/**
	* @brief
	*/
	SMPString* mpszSpecMinorVer;

	/**
	* @brief
	*/
	SMPString* mpszSpecMajorVer;

	/**
	* @brief
	*/
	SMPString* mpszDlnaDoc;

	/**
	* @brief
	*/
	SMPString* mpszDlnaCapabilities;

	/**
	* @brief
	*/
	SMPString* mpszDeviceType;

	/**
	* @brief
	*/
	SMPString* mpszFriendlyName;

	/**
	* @brief
	*/
	SMPString* mpszManufacturer;

	/**
	* @brief
	*/
	SMPString* mpszManufacturerUrl;

	/**
	* @brief
	*/
	SMPString* mpszModelDescription;

	/**
	* @brief
	*/
	SMPString* mpszModelName;

	/**
	* @brief
	*/
	SMPString* mpszModelNumber;

	/**
	* @brief
	*/
	SMPString* mpszModelUrl;

	/**
	* @brief
	*/
	SMPString* mpszUDN;

	/**
	* @brief
	*/
	SMPString* mpszLocation;

	/**
	* @brief
	*/
	SMPString* mpszUrlBase;

	/**
	* @brief
	*/
	SMPString* mpszUPC;

	/**
	* @brief
	*/
	SMPString* mpszSerialNumber;

	/**
	* @brief
	*/
	SMPString* mpszPresentationUrl;

	/**
	* @brief This has been stored here for supporting DMC.
	*/
	SMPString* mpszDeviceIp;

	/**
	* @brief This has been stored here for supporting DMC.
	*/
	SMPInt mDevicePort;

	/**
	* @brief
	*/
	SMPList* mpIconList;

	/**
	* @brief
	*/
	SMPList* mpServList;

	/**
	* @brief
	*/
	SMPInt mMaxAge;

	/**
	* @brief This list is used to store the embedded devices within the device
	*/
	SMPList* mpDeviceList;

	/**
	* @brief 
	*/
	SMPList* mpAdditionalFiledsInDescFile;

	/**
	* @brief Validity of the device. Used for rescan.
	*/
	SMPBool bDevValid;


	/**
	* @brief Full description file 
	*/
	SMPString *mFullDescriptionFile;

};

#endif

