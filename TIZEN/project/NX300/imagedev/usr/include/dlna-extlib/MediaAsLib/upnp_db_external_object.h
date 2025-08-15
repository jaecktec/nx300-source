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

/*! @file		upnp_db_external_object.h
*	@brief		Header file of database object implementation for external object exchange
*	@version	1.0
*	@date		04/2006
*/

#ifndef UPNP_DB_EXTERNAL_OBJECT_H
#define UPNP_DB_EXTERNAL_OBJECT_H

// do not inlcude compatibility layer here as this file is part of external applications
//#include "../../common/upnp_compatibility_layer.h"
#ifdef TV_WIN32
#include <stdio.h>
#endif

#ifdef TV_UNIX
#include <stdio.h>
#endif

#ifdef TV_APPLE
#include <stdio.h>
#endif

#include "upnp_string.h"

#if defined (UPNP_MEDIASERVER) || defined (USE_UPNP_FILE)
#include "../../common/upnp_fileio.h"
#endif

#ifndef BYTE
#define BYTE unsigned char
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

// internal properties handled by database automatically
#define samsung_prop_id							1 
#define samsung_prop_parentID					2	
#define samsung_prop_class						3
#define samsung_prop_reference					4	// pointer to reference object
#define samsung_prop_refID						5	// id property of the item being referred to.
#define samsung_prop_restricted					6	// When true, ability to modify a given object is confined to the Content Directory.  
#define samsung_prop_childCount					7	// Child count for the object. Applies to containers only. set automatically
#define samsung_prop_searchable					8	// When true, the ability to perform a Search action under a container is enabled.
#define samsung_prop_samsung_containerChanged		9	// bool
#define samsung_prop_samsung_containerUpdateID	10	// long
#define samsung_prop_samsung_containerSorted		11  // bool
#define samsung_prop_res_extension				12	// file/url extension
#define samsung_prop_res_size_long				13  // Size in bytes of the resource as long

// properties which can be set and used e.g. by import plugins
#define samsung_prop_dc_title					20	// main title of the object
#define samsung_prop_dc_creator					21	// Primary content creator or owner of the object
#define samsung_prop_upnp_artist					22	// Name of an artist - always use with role=Performer here
#define samsung_prop_upnp_actor					23	// Name of an actor appearing in a video item
#define samsung_prop_upnp_author					24	// Name of an author - always use role=Composer here
#define samsung_prop_upnp_genre					25	// Name of the genre to which an object belongs
#define samsung_prop_upnp_album					26	// Title of the album to which the item belongs.
#define samsung_prop_upnp_album_artist			27	// Album Artist
#define samsung_prop_dc_description				28
#define samsung_prop_upnp_icon					29	// Some icon that a control point can use in its UI to display the content, e.g. a CNN logo for a Tuner channel. 
#define samsung_prop_upnp_originalTrackNumber	30	// Original track number on an audio CD or other medium
#define samsung_prop_samsung_playcount			31	// number of times an item was played
#define samsung_prop_samsung_personalRating		32	// value between 1 (like) to 5 (don't like)
#define samsung_prop_dc_date						33	// YYYY-MM-DD
#define samsung_prop_samsung_modificationTime		34	// long
#define samsung_prop_samsung_lastPlayedTime		35	// upnp_time_t / long
#define samsung_prop_samsung_albumArtOffset		36	// offset to album art - if there / for pictures used for thumbnails!
#define samsung_prop_samsung_albumArtLength		37	// length of album art - if there / for pictures used for thumbnails!
#define samsung_prop_samsung_albumArtResolution	38	// XxY resolution of the albumArt in pixels (typically image item or video item).  
#define samsung_prop_avkeywords					39	// Keywords
#define samsung_prop_orientation					40	// picture orientation
#define samsung_prop_tags						41	// picture tags, separated by / e.g. Persons/Familie/John
#define samsung_prop_samsung_compilation			42	// set to 1 if we have a compilation item

// info about the filename / special content resource
#define samsung_prop_res							60	// Resource, typically a media file, associated with the object. 
#define samsung_prop_res_size					61	// Size in bytes of the resource
#define samsung_prop_res_duration				62	// Time duration of the playback of the  resource, at normal speed
#define samsung_prop_res_bitrate					63	// Bitrate in bytes/seconds of the encoding of the resource
#define samsung_prop_res_sampleFrequency			64	// Sample frequency of the audio in HZ.
#define samsung_prop_res_bitsPerSample			65	// Encoding characteristic of the resource
#define samsung_prop_res_nrAudioChannels			66	// Number of audio channels, e.g., 1 for mono, 2 for stereo, 6 for Dolby Surround
#define samsung_prop_res_resolution				67	// XxY resolution of the resource in pixels (typically image item or video item).  640x480
#define samsung_prop_res_colorDepth				68	// Encoding characteristic of the resource.
#define samsung_prop_res_protocol				69	// source protocol (HTTP, DISK, FTP...) - one character see defines below
#define samsung_prop_res_importUri				70	// URI via which the resource can be imported to the CDS 
#define samsung_prop_res_srt						71	// if subtitle file (.srt) exists for this movie (same filename as movie file except .srt extension) set this to 1
#define samsung_prop_res_chapter_file			72	// filename of a DVD chapter (.vob)
#define samsung_prop_res_chapter_number			73	// chapter number
#define samsung_prop_res_chapter_offset			74	// byte offset at the vob
#define samsung_prop_res_chapter_duration		75	// chapter duration in ms

#define samsung_prop_upnp_DVDRegionCode			76  // Region code of the DVD disc 
#define samsung_prop_samsung_number_of_discs		77	// total number of discs in a set
#define samsung_prop_samsung_number_of_this_disc	78	// number of this discs of a set
#define samsung_prop_samsung_disc_side			79	// for double sided DVD discs

#define samsung_prop_samsung_aspect_ratio			80	// 16:9, 4:3
#define samsung_prop_res_bitrate_constant		81	// variable Bitrate

#define samsung_prop_samsung_DLNA_profile			82	// DLNA profile for this content
#define samsung_prop_samsung_DLNA_managed			83	// DLNA managed bitset

// ripped movie
// case 1: one single file + srt file
//         sample startrek.mpg + startrek.srt
// case 2: ripped DVD directory 
//		   RES elem is name of directory
//         each chapter comes with filename + offset


//  samsung_prop_last


// list of properties which can be updated with update object
typedef struct st_UPDATEABLE_PROPS {
	int nPropID;
	char *strPropname;
} UPDATEABLE_PROPS;


extern UPDATEABLE_PROPS g_updateableProps[];
 /*
 
UPDATEABLE_PROPS g_updateableProps[] =
{
	{ samsung_prop_dc_title, "dc:title" },
	{ samsung_prop_samsung_personalRating, "pv:rating" },
	{ 0, NULL }
};
*/


// non used properties for later extensions
/*
  samsung_prop_artist_role,                // Role of the artist in the work
  samsung_prop_actor_role,                 // Role of the actor in the work
  samsung_prop_author_role,                // Role of the author in the work
  samsung_prop_upnp_producer,              // Name of producer of e.g., a movie or CD
  samsung_prop_upnp_director,              // Name of the director of the video content item (e.g., the movie)
  samsung_prop_dc_publisher,
  samsung_prop_dc_contributor,
  samsung_prop_upnp_playlist,              // Name of a playlist to which the item belongs
  samsung_prop_upnp_albumArtURI,           // Reference to album art.
  samsung_prop_upnp_artistDiscographyURI,  // Reference to artist discography. 
  samsung_prop_upnp_lyricsURI,             // Reference to lyrics of the song or of the whole album. 
  samsung_prop_dc_relation, 
  samsung_prop_upnp_longDescription,       // A few lines of description of the content item (longer than DublinCore’s description element
  samsung_prop_upnp_radioCallSign,         // Radio station call sign, e.g. “KSJO?  samsung_prop_upnp_radioStationID,        // Some identification, e.g. ?07.7? broadcast frequency of the radio station
  samsung_prop_upnp_radioBand,             // Radio station frequency band. Recommended values are “AM? “FM? “Shortwave? “Internet? “Satellite? 
  samsung_prop_upnp_channelNr,             // Used for identification of tuner channels themselves, or information associated with a piece of recorded content
  samsung_prop_upnp_channelName,           // Used for identification of channels themselves, or information associated with a piece of recorded content
  samsung_prop_upnp_scheduledStartTime,    // ISO 8601, of the form  yyyy-mm-ddThh_mm_ss. 
  samsung_prop_upnp_scheduledEndTime,      // ISO 8601, of the form  yyyy-mm-ddThh_mm_ss. 
  samsung_prop_upnp_region,                // Some identification of the region, associated with the ‘source?of the object, e.g. “US?  samsung_prop_upnp_rating,                // Rating of the object’s resource, for ‘parental control?filtering purposes, such as “R? “PG-13? “X? etc.,.
  samsung_prop_dc_rights, 
  samsung_prop_upnp_toc,                   // Identifier of an audio CD. 
  samsung_prop_upnp_userAnnotation,        // General-purpose tag where a user can annotate an object with some user-specific information
  samsung_prop_res_protocolInfo,           // a string that identifies the recommended HTTP protocol for transmitting  the resource 
  samsung_prop_res_protection,             // Some identification of a protection system used for the  resource .
*/


// simple name value list for new objects
typedef struct st_DBCreateObject {
	short propertyName;
	int bStackMem;
	char *strValue;
	struct st_DBCreateObject *pNext;
} DBCreateObject;


// !!! changed by chg after OSCL port
typedef enum e_ObjectType {
	OBJECT_CONTAINER,  // must be 0 - first elem - for root
	OBJECT_CONTAINER_PLAYLIST,
	OBJECT_CONTAINER_MUSIC,
	OBJECT_CONTAINER_PICTURE,
	OBJECT_CONTAINER_VIDEO,
	OBJECT_CONTAINER_MUSIC_ALBUM,
	OBJECT_CONTAINER_PHOTO_ALBUM,
	OBJECT_CONTAINER_MUSIC_ARTIST,
	OBJECT_CONTAINER_MUSIC_GENRE,
	OBJECT_CONTAINER_FOLDER,
	OBJECT_CONTAINER_STORAGE,  // always have this as LAST container enume value!
	OBJECT_ITEM,
	OBJECT_ITEM_PHOTO,
	OBJECT_ITEM_TRACK,
	OBJECT_ITEM_RADIO, // for Internet Radio
	OBJECT_ITEM_MOVIE,
	OBJECT_ITEM_FOLLOWME,
	OBJECT_ITEM_VIDEOBROADCAST,
	OBJECT_ITEM_RADIOBROADCAST,  // for live radio over DVB
	OBJECT_ITEM_PLAYLISTITEM,  // all enums >= OBJECT_ITEM_PLAYLISTITEM are considered to be a reference
	OBJECT_REFERENCE,
	OBJECT_DELETED_ITEM,
	OBJECT_OBJECTTYPE_MAX
} OBJECTTYPE;

#define IS_CONTAINER(__OBJECTTYPE__) (__OBJECTTYPE__<=OBJECT_CONTAINER_STORAGE)
#define IS_REFERENCE(__OBJECTTYPE__) ((__OBJECTTYPE__>=OBJECT_ITEM_PLAYLISTITEM)&&(__OBJECTTYPE__<=OBJECT_REFERENCE))
#define IS_ITEM(__OBJECTTYPE__) ((__OBJECTTYPE__>OBJECT_CONTAINER_STORAGE)&&(__OBJECTTYPE__<OBJECT_ITEM_PLAYLISTITEM))



#define SOURCE_DISK			'd'
//#define SOURCE_CONTENTDIR	'c'
#define SOURCE_HTTP			'h'
#define SOURCE_FTP			'f'
#define SOURCE_FOLLOWME		't' 
#define SOURCE_LIVETV		'l' 
#define SOURCE_LIVERADIO	'r'
//#define SOURCE_3RD_PARTY_DB	'3'

#define STACK_MEM  1
#define HEAP_MEM   0


#define COMPILATION_ARTIST "Various"

void db_object_release_createobject(DBCreateObject *pObject);

DBCreateObject *db_object_createobject_add_prop(DBCreateObject *pObject,short propName,char *propValue,int bStackMem);

#if defined (UPNP_MEDIASERVER) || defined (USE_UPNP_FILE)
void db_createobject_save(DBCreateObject *pObject,UPNP_FILE *fo);
#endif


void db_createobject_save_stdio(DBCreateObject *pObject,FILE *fo);


// return a property 
char *db_object_createobject_get_prop(DBCreateObject *pObject,short propName);

// serialize a DBCreateObject
UPnPString *db_createobject_serialize(DBCreateObject *pObject);

int is_music_class(OBJECTTYPE nClass);
int is_picture_class(OBJECTTYPE nClass);
int is_video_class(OBJECTTYPE nClass);

#endif

