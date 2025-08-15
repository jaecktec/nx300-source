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
* @file	ContentsResGenerator.h
* @brief	This class help make res information
* @author	ChulSeung Kim (charles0.kim@samsung.com)
* @version	$1.0$
*/


#ifndef CONTENTSRESGENERATOR_H
#define CONTENTSRESGENERATOR_H


#include "CDSHelper.h"


class ContentsEnumeratorArgument;


/**
* @brief This class help make res information
*
*/
class ContentsResGenerator
{

public :

	/**
	*    ContentsResGenerator Constructor
	*
	* @param      [in] char *urlBase, Content's URL Base (IP:Port)
	* @param      [in] ContentsEnumeratorArgument* cea, Content information
	* @return	None
	* @see
	* @remark	None
	*
	*/
	ContentsResGenerator(INCONST DMSAppString *urlBase,
		IN ContentsEnumeratorArgument* cea);

	/**
	*    ContentsResGenerator Destructor
	*
	* @param      [in]
	* @return	None
	* @see
	* @remark	None
	*
	*/
	~ContentsResGenerator();

	/**
	*    Set size information in res XML tag
	*
	* @param      [in] bool flag, TRUE : need, FALSE : not need
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void SetmbNeedSize(IN SMPBool flag)			{ mbNeedSize = flag; };

	/**
	*    Set Bitrate information in res XML tag
	*
	* @param      [in] bool flag, TRUE : need, FALSE : not need
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void SetmbNeedBitrate(IN SMPBool flag)		{ mbNeedBitrate = flag; };

	/**
	*    Set Duration information in res XML tag
	*
	* @param      [in] bool flag, TRUE : need, FALSE : not need
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void SetmbNeedDuration(IN SMPBool flag)		{ mbNeedDuration = flag; };

	/**
	*    Set Resolution information in res XML tag
	*
	* @param      [in] bool flag, TRUE : need, FALSE : not need
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void SetmbNeedResolution(IN SMPBool flag)		{ mbNeedResolution = flag; };

	/**
	*    Set ProtocolInfo information in res XML tag
	*
	* @param      [in] bool flag, TRUE : need, FALSE : not need
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void SetmbNeedProtocolInfo(IN SMPBool flag)	{ mbNeedProtocolInfo = flag; };

	/**
	*    Build JPEG res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt BuildJPEGRes(OUT DMSAppString **tagAttrib,
		OUT DMSAppString **tagValue);

	/**
	*    Build JPEG thumbnail res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt BuildJPEGThumbRes(OUT DMSAppString **tagAttrib,
		OUT DMSAppString **tagValue);

	/**
	*    Build JPEG screennail res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt BuildJPEGScreenRes(OUT DMSAppString **tagAttrib,
		OUT DMSAppString **tagValue);

	/**
	*    Build BuildAlbumArtRes res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DMSAPP_SUCCESS will return otherwise DMSAPP_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt BuildAlbumArtRes(OUT DMSAppString **tagAttrib,
		OUT DMSAppString **tagValue);

	/**
	*    Build Video res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt BuildVideoRes(OUT DMSAppString **tagAttrib,
		OUT DMSAppString **tagValue);

	/**
	*    Build Video thumbnail res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt BuildVideoThumbRes(OUT DMSAppString **tagAttrib,
		OUT DMSAppString **tagValue);
	
	/**
	*    Build MP3 res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt BuildMP3Res(OUT DMSAppString **tagAttrib,
		OUT DMSAppString **tagValue);

	/**
	*    Build Unknown content's res XML tag
	*
	* @param      [out] DMSAppString **tagAttrib, Res's attrib
	* @param      [out] DMSAppString **tagValue, Res's value
	* @return	int, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
//	SMPInt BuildUnknownRes(OUT DMSAppString **tagAttrib, OUT DMSAppString **tagValue);

    SMPVoid SetmURLBase(INCONST DMSAppString *urlBase);
    DMSAppString* getmURLBase();

private :

	/**
	*    Build content URI
	*
	* @param      [in] int contentLocation, content physical location
	* @param      [in] char *Option, options for DLNA streaming
	* @param      [out] char **contentURI, content URI for streaming
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void
		__BuildContentURI(IN SMPInt contentLocation,
		IN DMSAppString *Option,
		OUT DMSAppString **contentURI);

	/**
	*    Build transfer mode flags string
	*
	* @param      [out] char *strBuf, Buffer for flags
	* @param      [in] int bStreaming, Flag of using Streaming mode
	* @param      [in] int bInteractive, Flag of using Interactive mode
	* @param      [in] int bBackground, Flag of using Background mode
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void __BuildTransferModeFlags(OUT DMSAppString *strBuf,
		IN SMPInt bStreaming,
		IN SMPInt bInteractive,
		IN SMPInt bBackground);


	/**
	*    Build DLNA 4th field string
	*
	* @param      [in] const char *DLNA_PROFILE,
	* @param      [in] int bByteSeek, Support byte seek
	* @param      [in] int bTimeSeek, Support time seek
	* @param      [in] int bTranscoded, Transcoded
	* @param      [in] int bStreaming, Using Streaming mode transfer
	* @param      [in] int bInteractive, Using Interactive mode transfer
	* @param      [in] int bBackground, Using Background mode transfer
	* @param      [in] char *strPreFlags, Flags before 4th field
	* @param      [in] char *strExtraFlags, Flags after 4th field
	* @param      [out] char *str4thField, DLNA protocolInfo's 4th field
	* @param      [out] char *strUrlShort, DLNA Flags for URI	
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void __BuildDLNA4thField(const DMSAppString *DLNA_PROFILE,
		SMPInt bByteSeek,
		SMPInt bTimeSeek,
		SMPInt bTranscoded,
		SMPInt bStreaming,
		SMPInt bInteractive,
		SMPInt bBackground,
		DMSAppString *strPreFlags,
		DMSAppString *strExtraFlags,
		DMSAppString *str4thField,
		DMSAppString *strUrlShort);		// OUT

	/**
	*    Making extra flags for RES
	*
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void __SetExtraFlags();

	/**
	*    Make attributes of res XML tag
	*
	* @param      [in] char *str4thField str4thField, 4th field of contents
	* @param      [out] char **tagAttrib, Res XML tag attribute
	* @param	  [in] int attribSize, attribue buffer size
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void __BuildResAttributes(IN DMSAppString *str4thField,
		OUT DMSAppString **tagAttrib);

	void __BuildThumbnailAttributes(IN DMSAppString *str4thField,
		OUT DMSAppString **tagAttrib,
		IN const DMSAppString* pMIMETYPEString);
	
	/* Screennail */
	void __BuildScreennailAttributes(IN DMSAppString *str4thField,
		OUT DMSAppString **tagAttrib,
		IN const DMSAppString* pMIMETYPEString);
	

	/**
	*    This API makes attributes of res XML tag with additional information
	*
	* @param      [in] char *str4thField str4thField, 4th field of contents
	* @param      [out] char **tagAttrib, Res XML tag attribute
	* @return	void
	* @see
	* @remark	None
	*
	*/
	void __BuildExtraResAttributes(IN DMSAppString *str4thField,
		OUT DMSAppString **tagAttrib,
		IN DMSAppString *strAdditionalResInfo,
		IN const DMSAppString* pMIMETYPEString);

public :
	enum
	{
		CRG_ITEM_DISK,
		CRG_ITEM_EXT_CARD,
		CRG_ITEM_THUMB,
		CRG_ITEM_SCREEN /* Screennail */
	};

private :

	/**
	*    URLBase for content URI
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mURLBase;

	/**
	*    Content Information
	*
	* @see
	* @remark	None
	*
	*/
	ContentsEnumeratorArgument* mCEA;

	/**
	*    Flag for res attribute of size
	*
	* @see
	* @remark	None
	*
	*/
	SMPBool mbNeedSize;

	/**
	*    Flag for res attribute of Bitrate
	*
	* @see
	* @remark	None
	*
	*/
	SMPBool mbNeedBitrate;

	/**
	*    Flag for res attribute of Duration
	*
	* @see
	* @remark	None
	*
	*/
	SMPBool mbNeedDuration;

	/**
	*    Flag for res attribute of Resolution
	*
	* @see
	* @remark	None
	*
	*/
	SMPBool mbNeedResolution;

	/**
	*    Flag for res attribute of ProtocolInfo
	*
	* @see
	* @remark	None
	*
	*/
	SMPBool mbNeedProtocolInfo;

	/**
	*    Buffer for size attribute
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mszSize;

	/**
	*    Buffer for Bitrate attribute
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mszBitrate;

	/**
	*    Buffer for Duration attribute
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mszDuration;

	/**
	*    Buffer for Resolution attribute
	*
	* @see
	* @remark	None
	*
	*/
	DMSAppString *mszResolution;
	
	/**
	*    DMS Helper class, this class provides some string related DMS
	*
	* @see
	* @remark	None
	*
	*/
	CDSHelper* mpCDSHelper;
};


#endif

