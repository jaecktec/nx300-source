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
* ContentsEnumeratorArgument.cpp
* @author	Bharadwaj J (bharadwaj.j@samsung.com)
* @version	$1.0$
*/

#ifndef CONTENTSENUMERATORARGUMENT_H
#define CONTENTSENUMERATORARGUMENT_H

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"
#include "CDSHelper.h"


class ContentsEnumeratorArgument
{

public :

	/**
	*    ContentsEnumeratorArgument Constructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	ContentsEnumeratorArgument();

#if defined( _USE_PERFORMANCE_ENHANCEMENT_ )
	//merge_check
	//add copy constructor
	//for using meta data from system... it will istead of ScanDir add by jaekyung on 2012/08/16
	ContentsEnumeratorArgument(const ContentsEnumeratorArgument &p);
#endif

	/**
	*    ContentsEnumeratorArgument Destructor
	*
	* @return	None
	* @see
	* @remark	None
	*
	*/
	~ContentsEnumeratorArgument();

	/**
	*    Clear all arguments
	*
	* @return	SMPInt, If success, DLNA_SUCCESS will return otherwise DLNA_FAILED or etc will return.
	* @see
	* @remark	None
	*
	*/
	SMPInt ClearArgument();

public :
	enum
	{
		// CONTENTS TYPE
		CEA_CATEGORY_NONE = 0,
		CEA_CATEGORY_IMAGE,
		CEA_CATEGORY_MUSIC,
		CEA_CATEGORY_MOVIE,
/*
		CEA_CATEGORY_CONTAINER = 10,
		CEA_CATEGORY_CONTAINER_MUSIC,
		CEA_CATEGORY_CONTAINER_PICTURE,
		CEA_CATEGORY_CONTAINER_VIDEO,
		CEA_CATEGORY_CONTAINER_MUSICALBUM,
		CEA_CATEGORY_CONTAINER_PHOTOALBUM,
*/
		// OBJECT TYPE
		CEA_ITEM = 50,
		CEA_CONTAINER,
	};

	enum	// CODEC TYPE
	{
		CEA_MIME_NONE						= 0x00000000,
		CEA_AUDIO_REAL				= 0x00000001,
		CEA_AUDIO_AMR					= 0x00000002,		// AMR
		CEA_AUDIO_G723_1				= 0x00000004,		// G723.1
		CEA_AUDIO_MP3					= 0x00000008,		// MP3
		CEA_AUDIO_AAC					= 0x00000010,		// AAC
		CEA_AUDIO_MIDI				= 0x00000020,		// MIDI
		CEA_AUDIO_MMF					= 0x00000040,		// MMF
		CEA_AUDIO_MMF_PHRASE_L1		= 0x00000080,		// YAMAHA Phrase L1
		CEA_AUDIO_ADPCM				= 0x00000100,		// ADPCM
		CEA_AUDIO_WAVE				= 0x00000200,		// WAVE
		CEA_AUDIO_IMELODY				= 0x00000400,		// IMELODY
		CEA_AUDIO_DTMF_TONE			= 0x00000800,		// DTMF
		CEA_AUDIO_DTMF_TONE_ID		= 0x00001000,
		CEA_AUDIO_DTMF_TONE_FREQ		= 0x00002000,
		CEA_AUDIO_DTMF_SOUND_ID		= 0x00004000,
		CEA_AUDIO_DTMF_TONE_FLEX		= 0x00008000	,		// DTMF
		CEA_AUDIO_MPEG4				= 0x00010000,		// MPEG4 audio
		CEA_AUDIO_SPM					= 0x00020000,		// SPM(SP-MIDI)
		CEA_AUDIO_PCM					= 0x00040000,
		CEA_AUDIO_XMF					= 0x00080000,    		// XMF
		CEA_AUDIO_WMA					= 0x00100000,		//jaehee
		CEA_VIDEO_H263				= 0x00400000,		// H.26L
		CEA_VIDEO_WMV					= 0x00800000,		//for wmv
		CEA_VIDEO_MPEG4				= 0x02000000,		// MPEG4 video
		CEA_VIDEO_AVI					= 0x04000000,		// MPEG4 video
		CEA_VIDEO_MPEG1				= 0x08000000,		// MPEG4 video
		CEA_VIDEO_REAL				= 0x10000000,
		CEA_VIDEO_PVX					= 0x20000000,            // for Fast Track .PVX type 2005.03.15
		CEA_VIDEO_DVB					= 0x40000000,		// for DVB-H Player (HB,kwon 2005.11.30)
		CEA_VIDEO_H264				= 0x80000000,		// MPEG4 video

		CEA_IMAGE_JPEG				= 0x8000008,
		CEA_IMAGE_BMP,
		CEA_IMAGE_GIF,
		CEA_IMAGE_PNG,

		CEA_AUDIO_AAC_ADTS,
		CEA_AUDIO_OGG
	};

	enum	// Video Profile (H.264)
	{
		CEA_VIDEO_PROFILE_NONE = -1,
		CEA_VIDEO_PROFILE_MP4_SIMPLE = 0,									
		CEA_VIDEO_PROFILE_MP4_SIMPLE_SCALABLE ,						
		CEA_VIDEO_PROFILE_MP4_CORE,									
		CEA_VIDEO_PROFILE_MP4_MAIN,
		CEA_VIDEO_PROFILE_MP4_NBIT,									
		CEA_VIDEO_PROFILE_MP4_SCALABLE_TEXTURE,						
		CEA_VIDEO_PROFILE_MP4_SIMPLE_FACE_ANI,					
		CEA_VIDEO_PROFILE_MP4_BASIC_ANI_TEXTURE, 				
		CEA_VIDEO_PROFILE_MP4_HYBRIDE ,								
		CEA_VIDEO_PROFILE_MP4_ADVANCED_REAL_TIME_SIMPLE,			
		CEA_VIDEO_PROFILE_MP4_CORE_SCALABLE,							
		CEA_VIDEO_PROFILE_MP4_ADVANCED_CODING_EFFICIENTCY,			
		CEA_VIDEO_PROFILE_MP4_ADVANCED_CORE,							
		CEA_VIDEO_PROFILE_MP4_ADVANCED_SCALABLE_TEXTURE,			
		CEA_VIDEO_PROFILE_MP4_SIMPLE_STUDIO ,					
		CEA_VIDEO_PROFILE_MP4_ADVANCED_SIMPLE,						

		CEA_VIDEO_PROFILE_MP4_SIMPLE_FBA,							
		CEA_VIDEO_PROFILE_MP4_CORE_STUDIO, 							
		CEA_VIDEO_PROFILE_MP4_FINE_GRANULARITY_SCALABLE,			
		CEA_VIDEO_PROFILE_MP4_PROFILE_END = CEA_VIDEO_PROFILE_MP4_FINE_GRANULARITY_SCALABLE,

		CEA_VIDEO_PROFILE_H263_BASELINE,				//19
		CEA_VIDEO_PROFILE_H263_PROFILE1,
		CEA_VIDEO_PROFILE_H263_PROFILE2,
		CEA_VIDEO_PROFILE_H263_PROFILE3,
		CEA_VIDEO_PROFILE_H263_PROFILE4,
		CEA_VIDEO_PROFILE_H263_PROFILE5,
		CEA_VIDEO_PROFILE_H263_PROFILE6,
		CEA_VIDEO_PROFILE_H263_PROFILE7,
		CEA_VIDEO_PROFILE_H263_PROFILE8,

		CEA_VIDEO_PROFILE_H263_PROFILE_END = CEA_VIDEO_PROFILE_H263_PROFILE8,

		CEA_VIDEO_PROFILE_H264_BASELINE,				//28
		CEA_VIDEO_PROFILE_H264_MAIN,
		CEA_VIDEO_PROFILE_H264_EXTENDED,
		CEA_VIDEO_PROFILE_H264_HIGH,
		CEA_VIDEO_PROFILE_H264_HIGH10,
		CEA_VIDEO_PROFILE_H264_HIGH422,
		CEA_VIDEO_PROFILE_H264_HIGH444,
		CEA_VIDEO_PROFILE_H264_PROFILE_END = CEA_VIDEO_PROFILE_H264_HIGH444,

		CEA_VIDEO_PROFILE_RESERVED =98,					//3				
		CEA_VIDEO_PROFILE_UNKNOWN =99	
	};

	enum	// Audio Profile (MPEG4 Audio)
	{
		CEA_MP4_AUIDO_OBJECT_NONE,
		CEA_MP4_AUIDO_OBJECT_MAIN,
		CEA_MP4_AUIDO_OBJECT_LC,
		CEA_MP4_AUIDO_OBJECT_SSR,
		CEA_MP4_AUIDO_OBJECT_LTP,
		CEA_MP4_AUIDO_OBJECT_SBR,
		CEA_MP4_AUIDO_OBJECT_SCALABLE,
		CEA_MP4_AUIDO_OBJECT_TWINVQ,
		CEA_MP4_AUIDO_OBJECT_CELP,
		CEA_MP4_AUIDO_OBJECT_HVXC,
		CEA_MP4_AUIDO_OBJECT_TTSI = 12,
		CEA_MP4_AUIDO_OBJECT_MAIN_SYN,
		CEA_MP4_AUIDO_OBJECT_WAVE_SYN,
		CEA_MP4_AUIDO_OBJECT_MIDI,
		CEA_MP4_AUIDO_OBJECT_FX,
		CEA_MP4_AUIDO_OBJECT_ER_LC,
		CEA_MP4_AUIDO_OBJECT_ER_LTP=19,
		CEA_MP4_AUIDO_OBJECT_ER_SCALABLE,
		CEA_MP4_AUIDO_OBJECT_ER_TWINVQ,
		CEA_MP4_AUIDO_OBJECT_ER_BSAC,
		CEA_MP4_AUIDO_OBJECT_ER_LD,
		CEA_MP4_AUIDO_OBJECT_ER_CELP,
		CEA_MP4_AUIDO_OBJECT_ER_HVXC,
		CEA_MP4_AUIDO_OBJECT_ER_HILN,
		CEA_MP4_AUIDO_OBJECT_ER_PRAMETIC,
		CEA_MP4_AUIDO_OBJECT_SSC,
		CEA_MP4_AUIDO_OBJECT_DST=35,
		CEA_MP4_AUIDO_OBJECT_TYPE_END_LINE = CEA_MP4_AUIDO_OBJECT_DST,
		CEA_MP4_AUIDO_OBJECT_RESERVED,
		CEA_MP4_AUIDO_OBJECT_UNKNOWN

	};	 	//ISO/IEC 14496-3:2001/Amd.6:2005(E)

private:
	
	SMPInt objectType;			/* container or item */
	SMPInt contentType;		/* Image, Audio, Video */
	SMPInt codecType;			/* content CODEC type */

	DMSAppString *ID;				/* content ID */
	DMSAppString *parentID;			/* content parent ID */

	DMSAppString *childCount;		/* container child count*/
	DMSAppString *importURI;		/* item import URI  */
	DMSAppString *DLNAPN;			/* DLNA profile name */
	DMSAppString *mimetypeString;			/* content MIMETYPE string */

	/************************************************************************/
	/* COMMON METADATA                                                      */
	/************************************************************************/
	DMSAppString *title;			/* content title */
	DMSAppString *creator;			/* content creator */
	DMSAppString *author;			/* content author for A, V */
	DMSAppString *album;			/* content album */
	DMSAppString *date;				/* content date */
	DMSAppString *description;		/* content description */
	DMSAppString *duration;			/* content duration for A, V */
	DMSAppString *genre;			/* content genre for A, V */
	DMSAppString *resolution;		/* content resolution for I, V */
	SMPInt width;				/* content width */
	SMPInt height;				/* content height */

	DMSAppString *filePath;			/* content physical path */
	DMSAppString *fileName;			/* content file name*/
	DMSAppString *fileExtension;	/* content file extension*/
	DMSAppString *size;				/* content file size */
	DMSAppString *uri;			/* content physical path */	

	/************************************************************************/
	/* IMAGE METADATA                                                       */
	/************************************************************************/
	//char *tag;			/* content tag? */
	DMSAppString *thumburi;			/* content physical path */	
	SMPInt nThumbnailOffset;
	SMPInt nThumbnailSize;
	SMPInt nThumbnailHeight;
	SMPInt nThumbnailWidth;	

	/* Screennail */
	DMSAppString *screenuri;		/* content physical path */	
	SMPInt nScreennailOffset;
	SMPInt nScreennailSize;
	SMPInt nScreennailHeight;
	SMPInt nScreennailWidth;

	/************************************************************************/
	/* AUDIO METADATA                                                       */
	/************************************************************************/
	SMPInt audioProfile;				/* content audio profile */
	DMSAppString *artist;					/* content artist */
	DMSAppString *trackNumber;				/* content track number */
	DMSAppString *audioBitrate;				/* content audioBitrate */
	SMPInt audioChannelsNumber;		/* content audio channel number */
	DMSAppString *audioSampleFrequency;		/* content frequency */
	DMSAppString *audioBitPerSample;		/* content bit per sample */
	SMPBool bAlbumArt;						/* includes AlbumArt */
	SMPUint nAlbumArtHeight;				/* AlbumArt height */
	SMPUint nAlbumArtWidth;					/* AlbumArt width */

	/************************************************************************/
	/* VIDEO METADATA                                                       */
	/************************************************************************/
	SMPInt videoProfile;				/* content video profile */
	SMPFloat videoLevel;				/* content video level */
	SMPInt videoFrameRate;				/* content video frame rate */
	SMPFloat videoBitrate;				/* content video bitrate */
	
	CDSHelper* mpCDSHelper;

public:

//****Getter Functions

	SMPInt GetObjectType();			/* container or item */
	SMPInt GetContentType();		/* Image, Audio, Video */
	SMPInt GetCodecType();			/* content CODEC type */

	DMSAppString* GetContentID();				/* content ID */
	DMSAppString* GetContentParentID();			/* content parent ID */

	DMSAppString* GetChildCount();		/* container child count*/
	DMSAppString* GetImportURI();		/* item import URI  */
	DMSAppString* GetDLNAPN();			/* DLNA profile name */

	/************************************************************************/
	/* COMMON METADATA                                                      */
	/************************************************************************/
	DMSAppString* GetTitle();			/* content title */
	DMSAppString* GetCreator();			/* content creator */
	DMSAppString* GetAuthor();			/* content author for A, V */
	DMSAppString* GetAlbum();			/* content album */
	DMSAppString* GetDate();				/* content date */
	DMSAppString* GetDescription();		/* content description */
	DMSAppString* GetDuration();			/* content duration for A, V */
	DMSAppString* GetGenre();			/* content genre for A, V */
	DMSAppString* GetResolution();		/* content resolution for I, V */
	SMPInt GetWidth();				/* content width */
	SMPInt GetHeight();				/* content height */

	DMSAppString* GetFilePath();			/* content physical path */
	DMSAppString* GetUri();			/* content physical path */	
	DMSAppString* GetFileName();			/* content file name*/
	DMSAppString* GetFileExtension();	/* content file extension*/
	DMSAppString* GetSize();				/* content file size */

	/************************************************************************/
	/* IMAGE METADATA                                                       */
	/************************************************************************/
	//char *tag;			/* content tag? */
	DMSAppString* GetThumbUri();			/* content physical path */	
	SMPInt GetThumbnailOffset();				
	SMPInt GetThumbnailSize();
	SMPInt GetThumbnailHeight();
	SMPInt GetThumbnailWidth();	

	/* Screennail */
	DMSAppString* GetScreenUri();			/* content physical path */	
	SMPInt GetScreennailOffset();				
	SMPInt GetScreennailSize();
	SMPInt GetScreennailHeight();
	SMPInt GetScreennailWidth();	

	/************************************************************************/
	/* AUDIO METADATA                                                       */
	/************************************************************************/
	SMPInt GetAudioProfile();				/* content audio profile */
	DMSAppString* GetArtist();					/* content artist */
	DMSAppString* GetTrackNumber();				/* content track number */
	DMSAppString* GetAudioBitrate();				/* content audioBitrate */
	SMPInt GetAudioChannelsNumber();		/* content audio channel number */
	DMSAppString* GetAudioSampleFrequency();		/* content frequency */
	DMSAppString* GetAudioBitPerSample();		/* content bit per sample */
	SMPBool GetAlbumArtIncludeFlag();
	SMPUint GetAlbumArtHeight();
	SMPUint GetAlbumArtWidht();

	/************************************************************************/
	/* VIDEO METADATA                                                       */
	/************************************************************************/
	SMPInt GetVideoProfile();				/* content video profile */
	SMPFloat GetVideoLevel();				/* content video level */
	SMPInt GetVideoFrameRate();				/* content video frame rate */
	SMPFloat GetVideoBitrate();				/* content video bitrate */

	DMSAppString* GetMimeTypeString();			/* content MIMETYPE string */	

//***Setter Functions

	SMPVoid SetObjectType(SMPInt nObjType);			/* container or item */
	SMPVoid SetContentType(SMPInt nContentType);		/* Image, Audio, Video */
	SMPVoid SetCodecType(SMPInt nCodecType);			/* content CODEC type */

	SMPVoid SetContentID(DMSAppString* nContentID);				/* content ID */
	SMPVoid SetContentParentID(DMSAppString* nContParentID);			/* content parent ID */

	SMPVoid SetChildCount(DMSAppString* nChildCount);		/* container child count*/
	SMPVoid SetImportURI(DMSAppString* sImportURI);		/* item import URI  */
	SMPVoid SetDLNAPN(DMSAppString* sdlnapn);			/* DLNA profile name */

	SMPVoid SetMimetypeString(DMSAppString* sMimetypeString);			/* content MIMETYPE string */	

	/************************************************************************/
	/* COMMON METADATA                                                      */
	/************************************************************************/
	SMPVoid SetTitle(DMSAppString* sTitle);			/* content title */
	SMPVoid SetCreator(DMSAppString* sCreator);			/* content creator */
	SMPVoid SetAuthor(DMSAppString* sAuthor);			/* content author for A, V */
	SMPVoid SetAlbum(DMSAppString* sAlbum);			/* content album */
	SMPVoid SetDate(DMSAppString* sDate);				/* content date */
	SMPVoid SetDescription(DMSAppString* sDescription);		/* content description */
	SMPVoid SetDuration(DMSAppString* sDuration);			/* content duration for A, V */
	SMPVoid SetGenre(DMSAppString* sGenre);			/* content genre for A, V */
	SMPVoid SetResolution(DMSAppString* sResolution);		/* content resolution for I, V */
	SMPVoid SetWidth(SMPInt nWidth);				/* content width */
	SMPVoid SetHeight(SMPInt nHeight);				/* content height */

	SMPVoid SetFilePath(DMSAppString* sFilePath);			/* content physical path */
	SMPVoid SetUri(DMSAppString* sUri);			/* the uri */	
	SMPVoid SetFileName(DMSAppString* sFileName);			/* content file name*/
	SMPVoid SetFileExtension(DMSAppString* sFileExtension);	/* content file extension*/
	SMPVoid SetSize(DMSAppString* sSize);				/* content file size */

	/************************************************************************/
	/* IMAGE METADATA                                                       */
	/************************************************************************/
	//char *tag;			/* content tag? */
	SMPVoid SetThumbUri(DMSAppString* sUri);			/* the uri */		
	SMPVoid SetThumbnailOffset(SMPInt thumbnailOffset);				
	SMPVoid SetThumbnailSize(SMPInt thumbnailSize);
	SMPVoid SetThumbnailHeight(SMPInt thumbnailHeight);
	SMPVoid SetThumbnailWidth(SMPInt thumbnailWidth);		

	/* Screennail */
	SMPVoid SetScreenUri(DMSAppString* sUri);			/* the uri */		
	SMPVoid SetScreennailOffset(SMPInt screennailOffset);	
	SMPVoid SetScreennailSize(SMPInt screennailSize);
	SMPVoid SetScreennailHeight(SMPInt screennailHeight);
	SMPVoid SetScreennailWidth(SMPInt screennailWidth);
	
	/************************************************************************/
	/* AUDIO METADATA                                                       */
	/************************************************************************/
	SMPVoid SetAudioProfile(SMPInt nAudioProfile);				/* content audio profile */
	SMPVoid SetArtist(DMSAppString* sArtist);					/* content artist */
	SMPVoid SetTrackNumber(DMSAppString* sTrackNumber);				/* content track number */
	SMPVoid SetAudioBitrate(DMSAppString* sAudioBitrate);				/* content audioBitrate */
	SMPVoid SetAudioChannelsNumber(SMPInt nAudioChannelsNumber);		/* content audio channel number */
	SMPVoid SetAudioSampleFrequency(DMSAppString* sAudioSampleFrequency);		/* content frequency */
	SMPVoid SetAudioBitPerSample(DMSAppString* sAudioBitPerSample);		/* content bit per sample */
	SMPVoid SetAlbumArtIncludeFlag(SMPBool bAlbumArt);
	SMPVoid SetAlbumArtHeight(SMPUint nAlbumArtHeight);
	SMPVoid SetAlbumArtWidht(SMPUint nAlbumArtWidth);

	/************************************************************************/
	/* VIDEO METADATA                                                       */
	/************************************************************************/
	SMPVoid SetVideoProfile(SMPInt nVideoProfile);				/* content video profile */
	SMPVoid SetVideoLevel(SMPFloat fVideoLevel);				/* content video level */
	SMPVoid SetVideoFrameRate(SMPInt nVideoFrameRate);				/* content video frame rate */
	SMPVoid SetVideoBitrate(SMPFloat fVideoBitrate);				/* content video bitrate */
};


#endif //CONTENTSENUMERATORARGUMENT_H
