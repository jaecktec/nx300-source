/**
* This program is subject to copyright protection in
* accordance with the applicable law. It must not, except
* where allowed by law, by any means or in any form be
* reproduced, distributed or lent. Moreover, no part
* of the program may be used, viewed, printed, disassembled
* or otherwise interfered with in any form, except where
* allowed by law, without the express written consent
* of the copyright holder.
*
* Copyright (C) 2006 Samsung Elec
* All Rights Reserved.
*/

/*! @file		scan_m4a.h
*	@brief		Header file of m4a parser
*	@version	1.0
*	@date		07/2006
*/
#ifndef SCAN_M4A_H
#define SCAN_M4A_H


typedef enum {
	DLNA_VIDEO_UNKNOWN,
	DLNA_SP_LOB,
	DLNA_SP_L2,
	DLNA_SP_L3,
	DLNA_SP_L3_VGA,
	DLNA_ASP_L5,
	DLNA_ASP_L5_S0,
	DLNA_ASP_L4_S0,
	DLNA_H263_P0_L10,
	DLNA_H263_P3_L10,
	DLNA_CO,
	DLNA_MP_HD,
	DLNA_MP_SD,	
	DLNA_BL_L3L_SD,
	DLNA_BL_L3_SD,				// DLNA_BL_L3_SD is DLNA_BL_L3L_SD + 1
	DLNA_BL_CIF30,
	DLNA_BL_L2_CIF30,		// DLNA_BL_L2_CIF30 is DLNA_BL_CIF30 + 1
	DLNA_BL_CIF15,
	DLNA_BL_L12_CIF15,		// DLNA_BL_L12_CIF15 is DLNA_BL_CIF15 + 1
	DLNA_BL_L1B_QCIF
} mp4_dlna_video_t;

typedef enum {
	DLNA_TYPE_UNKNOWN,
	DLNA_TYPE_MPEG4_2,
	DLNA_TYPE_MPEG4_10,
	DLNA_TYPE_H263,
	DLNA_TYPE_MPEG2	
} mp4_dlna_video_type_t;

typedef enum {
	DLNA_PROFILE_UNKNOWN,
	DLNA_PROFILE_SP,
	DLNA_PROFILE_ASP,
	DLNA_PROFILE_H263,
	DLNA_PROFILE_CO,
	DLNA_PROFILE_MP,
	DLNA_PROFILE_BL
} mp4_dlna_video_profile_t;

typedef enum {
	DLNA_AUDIO_UNKNOWN,
	DLNA_AAC,
	DLNA_AAC_MULT5,
	DLNA_HEAAC,
	DLNA_HEAAC_MULT5,
	DLNA_ATRAC3plus,
	DLNA_AAC_LTP_STEREO,
	DLNA_MPEG1_L3,
	DLNA_MPEG2_L2,
	DLNA_AC3,
	DLNA_G726,
	DLNA_AMR,
	DLNA_AMR_WBplus,
	DLNA_BL_QCIF15,
	DLNA_HEACC_L2,
	DLNA_AAC_LTP,
	DLNA_AAC_LTP_MULT5,
	DLNA_AAC_LTP_MULT7,
	DLNA_BSAC,
	DLNA_BSAC_MULT5,

	DLNA_AAC_ADTS,		// MPEG-2 Audio AAC ADTS
	DLNA_HEAAC_ADTS,
} mp4_dlna_audio_t;

typedef enum {	
	DLNA_ONLY_UNKNOWN,
	DLNA_ONLY_AAC_ISO,
	DLNA_ONLY_AAC_ISO_320,
	DLNA_ONLY_AAC_ADTS,
	DLNA_ONLY_AAC_ADTS_320,
	DLNA_ONLY_AAC_MULT5_ISO,
	DLNA_ONLY_AAC_MULT5_ADTS,
	DLNA_ONLY_HEAAC_L2_ISO,
	DLNA_ONLY_HEAAC_L2_ISO_320,
	DLNA_ONLY_HEAAC_L2_ADTS,
	DLNA_ONLY_HEAAC_L2_ADTS_320,
	DLNA_ONLY_HEAAC_L3_ISO,
	DLNA_ONLY_HEAAC_L3_ADTS,
	DLNA_ONLY_HEAAC_MULT5_ISO,
	DLNA_ONLY_HEAAC_MULT5_ADTS,
	DLNA_ONLY_AAC_LTP_ISO,
	DLNA_ONLY_AAC_LTP_MULT5_ISO,
	DLNA_ONLY_AAC_LTP_MULT7_ISO,
	DLNA_ONLY_BSAC_ISO,
	DLNA_ONLY_BSAC_MULT5_ISO,	
} mp4_dlna_audio_only_t;

typedef struct {
	mp4_dlna_audio_only_t	aac;
	mp4_dlna_audio_t	audio;
} mp4_dlna_aac_profiles;

typedef enum {
	DLNA_SYSTEM_UNKNOWN,
	DLNA_MP4,
	DLNA_MPEG2_TS,
	DLNA_MPEG2_TS_T,
	DLNA_MPEG2_TS_ISO,
	DLNA_ASF,
	DLNA_3GPP,
	DLNA_SYS_ATRAC3plus, 
	DLNA_SYS_AMR,
	DLNA_SYS_AMR_WBplus
} mp4_dlna_system_t;

typedef struct {
	mp4_dlna_video_t	video;
	mp4_dlna_audio_t	audio;	
	mp4_dlna_system_t	system;
	mp4_dlna_audio_only_t audio_only;	// add for AAC
} mp4_dlna_prop_t;


typedef struct {
	mp4_dlna_video_t	video;
	mp4_dlna_system_t	system;
	mp4_dlna_audio_t	audio;
	const char *strProfile;
} mp4_dlna_profiles;

typedef struct {
	mp4_dlna_audio_only_t audio_only;
	const char *strProfile;
} mp4a_dlna_profiles;

typedef struct {

	// for Header parsing
	int				Track;
	long long		Pos;
	long long		Size;	
	int				IsCurrentTrakVideo;
	int				HaveVideo;
	int				Video_type;
	int				HaveSound;
	int				Audio_type;
	char			*pData;
	char			*pCompatibleBrands;
	mp4_dlna_prop_t	dlna_prop;

	// Common
	char			*pStrTitle;
	char			*pStrArtist;
	char			*pStrAlbum;
	char			*pStrGenre;
	char			*pStrComposer;
	char			*pStrDate;
	char			*pStrDuration;
	char			*LanguageCode;		// ISO_639-2/T 
	char			*HandlerType;

	double			MsDuration;
	int				AlbumArtOffset;
	int				AlbumArtLength;
	int				PartOfCompilation;
	long				ModificationTime;

	// Video 
	int				Width; 
	int				Height;		
	int				Profile;
	double			Level;
	double			Fps;
	longlong		VideoTotalBytesSize;	
	int				VideoSampleNumber;	
	int				VideoBitrate;

	// Audio
	int				Bitrate;    // not used (8/2006)
	int				Channels;   // not used (8/2006)
	int				Frequency;  // not used (8/2006)
	short			balance;	
} mp4_metadata_t;

void m4a_get_metadata(IN char *strFileName,OUT mp4_metadata_t *metadata);

void db_add_m4a(char *strFileName,int bIsCompilation);
 
#endif //_SCAN_M4A_H
