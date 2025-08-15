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
* Copyright (C) 2004,2005 Samsung Elec
* All Rights Reserved.
*/

/*! @file		scan_mpeg2ts.c
*	@brief		Implementation of mpeg2ts import handler
*	@version	1.0
*	@date		09/2009
*/

#ifndef SCAN_MP2TS_MEDIA_PARSER_H
#define SCAN_MP2TS_MEDIA_PARSER_H
//#include "scan_mp2ts.h"
//#include "upnp_util.h"
//#include "upnp_compatibility_layer.h"
//#include "upnp_log.h"
//#include "upnp_fileio.h"
//#include "upnp_util.h"

typedef enum{
	ASPECT_RATIO_FORBIDDEN=0,
	ASPECT_RATION_1_1,	
	ASPECT_RATION_4_3,
	ASPECT_RATION_16_9,
	ASPECT_RATION_2_22_1,
	ASPECT_RATION_RESERVED	
}AspectRatio;

typedef enum{
	MPEG_PROFILE_RESERVED=0,
	MPEG_PROFILE_HIGH=1,	
	MPEG_PROFILE_SCALABLE=2,
	MPEG_PROFILE_SNR_SCALABLE=3,
	MPEG_PROFILE_MAIN=4,
	MPEG_PROFILE_SIMPLE=5,
}mpegProfie;

typedef enum{
	MPEG_LEVEL_HIGH = 4,
	MPEG_LEVEL_HIGH_1440 = 6,	
	MPEG_LEVEL_MAIN=8,
	MPEG_LEVEL_LOW=10,
	MPEG_LEVEL_RESERVED
}mpegLevel;



typedef enum{
	AC3_SAMPLING_FREQ_48K=0,
	AC3_SAMPLING_FREQ_441K,
	AC3_SAMPLING_FREQ_32K,
	AC3_SAMPLING_FREQ_RES
}AC3SamplingFreq;


typedef enum{
	AC3_BITRATE_0=0,
	AC3_BITRATE_1,
	AC3_BITRATE_2,
	AC3_BITRATE_3,
	AC3_BITRATE_4,
	AC3_BITRATE_5,
	AC3_BITRATE_6,
	AC3_BITRATE_7,
	AC3_BITRATE_8,
	AC3_BITRATE_9,
	AC3_BITRATE_10,
	AC3_BITRATE_11,
	AC3_BITRATE_12,
	AC3_BITRATE_13,
	AC3_BITRATE_14,
	AC3_BITRATE_15,
	AC3_BITRATE_16,
	AC3_BITRATE_17,
	AC3_BITRATE_18,
	AC3_BITRATE_19,
	AC3_BITRATE_20,
	AC3_BITRATE_21,
	AC3_BITRATE_22,
	AC3_BITRATE_23,
	AC3_BITRATE_24,
	AC3_BITRATE_25,
	AC3_BITRATE_26,
	AC3_BITRATE_27,
	AC3_BITRATE_28,
	AC3_BITRATE_29,
	AC3_BITRATE_30,
	AC3_BITRATE_31,
	AC3_BITRATE_32,
	AC3_BITRATE_33,
	AC3_BITRATE_34
}ac3BitRate;


typedef enum{
	AC3_BSMOD_MAIN_AUDIO_SERVICE_COMPLETE_MAIN=0,
	AC3_BSMOD_MAIN_AUDIO_SERVICE_MUSIC_AND_EFFECTS,
	AC3_BSMOD_ASSOCIATED_SERVICE_VISUALLY_IMPAIRED,
	AC3_BSMOD_ASSOCIATED_SERVICE_HEARING_IMPAIRED,
	AC3_BSMOD_ASSOCIATED_SERVICE_DIALOG,
	AC3_BSMOD_ASSOCIATED_SERVICE_COMMENTRY,
	AC3_BSMOD_ASSOCIATED_SERVICE_EMERGENCY,
	AC3_BSMOD_ASSOCIATED_SERVICE_VOICEOVER=7,
	AC3_BSMOD_ASSOCIATED_SERVICE_KARAOKE=7,
	AC3_BSMOD_MAX
}AC3BsMod;


typedef struct{
	unsigned char audioCoding_Mode[10];
	unsigned int number_of_channels;
	unsigned char channel_order[30];
}AC3_AcMod;


typedef enum
{
	DLNA_VIDEO_TS_UNKNOWN,
	DLNA_VIDEO_SD,
	DLNA_VIDEO_SD_T,
	DLNA_VIDEO_SD_ISO,
	DLNA_VIDEO_HD,
	DLNA_VIDEO_HD_T,
	DLNA_VIDEO_HD_ISO,
	DLNA_VIDEO_CIF30,
	DLNA_VIDEO_CIF30_T,
	DLNA_VIDEO_CIF30_ISO
} mp2TS_dlna_video_t;

typedef enum 
{
	DLNA_AUDIO_TS_UNKNOWN,
	DLNA_AUDIO_AAC,
	DLNA_AUDIO_AC3,
	DLNA_AUDIO_MPEG
} mp2TS_dlna_audio_t;

typedef struct 
{
	mp2TS_dlna_video_t 	videoType;
	mp2TS_dlna_audio_t	audioType;
}mp2TS_dlna_prop_t;

typedef struct
{
	mp2TS_dlna_video_t 	videoType;
	mp2TS_dlna_audio_t	audioType;
	char*				mimeType;
	char*				profile;
}mp2TS_dlna_profile_t;


typedef enum
{
	MPEG_AUDIO_LAYER_RESERVED=-1,
	MPEG_AUDIO_LAYER_I=0,
	MPEG_AUDIO_LAYER_II,
	MPEG_AUDIO_LAYER_III,
	MPEG_AUDIO_LAYER_MAX
} eMpegAudioLayerNo;

typedef enum
{
	MPEG_AUDIO_VERSION_1=0,
	MPEG_AUDIO_VERSION_2,
	MPEG_AUDIO_VERSION_2_5,
	MPEG_AUDIO_VERSION_MAX
} eMpegAudioVersionNo;

typedef enum
{
	BITRATE_INDEX_0=0,
	BITRATE_INDEX_1,
	BITRATE_INDEX_2,
	BITRATE_INDEX_3,
	BITRATE_INDEX_4,
	BITRATE_INDEX_5,
	BITRATE_INDEX_6,
	BITRATE_INDEX_7,
	BITRATE_INDEX_8,
	BITRATE_INDEX_9,
	BITRATE_INDEX_A,
	BITRATE_INDEX_B,
	BITRATE_INDEX_C,
	BITRATE_INDEX_D,
	BITRATE_INDEX_E,
	BITRATE_INDEX_F,
	BITRATE_INDEX_MAX
} eMpegAudioBitrateIndex;

typedef enum 
{
	AAC_PROFILE_MAIN,
	AAC_PROFILE_LC,
	AAC_PROFILE_SSR,
	AAC_PROFILE_RESERVED
} eAACAudioProfile;

typedef enum 
{
	MEDIA_TYPE_AUDIO = 0,
	MEDIA_TYPE_VIDEO
} eMediaType;

typedef struct 
{
	// Video related metadata
	mp2TS_dlna_video_t	dlnaVideoProfile;
	unsigned int				Width; 
	unsigned int				Height;		
	int				Profile;
	double			Level;
	double			Fps;
	long long		VideoTotalBytesSize;	
	unsigned int				VideoSampleNumber;	
	unsigned int				VideoBitrate;
} mp2ts_video_metadata_t;

typedef struct
{
	// Audio related metadata
	mp2TS_dlna_audio_t	dlnaAudioProfile;
	unsigned int				Bitrate;    
	unsigned int				Channels;   
	unsigned int				Frequency;
	short			balance;
} mp2ts_audio_metadata_t;

typedef struct
{
	eMediaType		mediaType;
	mp2ts_video_metadata_t 	videoDetails;
	mp2ts_audio_metadata_t	audioDetails;
} mp2ts_media_metadata_t;

typedef struct {
	// for Header parsing
	int					Track;
	long long			Pos;
	long long			Size;	
	int					IsCurrentTrakVideo;
	int					HaveVideo;
	//mp2TS_dlna_video_t	Video_type;   // this comes in videoDetails.dlnaVideoProfile
	int					HaveSound;
	//mp2TS_dlna_audio_t	Audio_type;	// this comes in audoDetails.dlnaAudioProfile
	mp2TS_dlna_prop_t	dlna_prop;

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
	long			ModificationTime;

	mp2ts_video_metadata_t 	videoDetails;
	mp2ts_audio_metadata_t	audioDetails;
} mp2TS_metadata_t;



void ISO_IEC_RESERVED_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_11172VIEO_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);
	
void ISO_IEC_13818_2_VIDEO_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_11172_AUDIO_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_3_AUDIO_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_1_PRIVATE_SECTIONS_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_1_PES_CONTAINING_PRIVATE_DATA_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13522_MHEG_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_1_ANNEX_A_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ITU_T_H222_1_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_6_TYPEA_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_6_TYPEB_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_6_TYPEC_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_6_TYPED_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_1_AUXILARY_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_13818_7_AUDIO_WITH_ADTS_TRANSPORT_SYNTAX_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);
	
void ISO_IEC_14496_VISUAL_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);
	
void ISO_IEC_14496_3_AUDIO_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);
	
void ISO_IEC_14496_1_SL_PACKTIZED_STREAM_IN_PES_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

void ISO_IEC_14496_1_SL_PACKTIZED_STREAM_IN_14496sec_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);
	
void ISO_IEC_13818_6_SYNC_DOWNLOAD_PROTOCOL_ParseFunc(int elementaryStreamId, mp2ts_media_metadata_t **ppMetaData);

#endif
