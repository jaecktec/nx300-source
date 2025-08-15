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
* Copyright (C) 2004 Samsung Elec
* All Rights Reserved.
*/

/*! @file		upnp_cds_db.h
*	@brief		Header file of CDS Database implementation
*	@version	1.0
*	@date		03/2004
*/

#ifndef UPNP_CDS_DB_H
#define UPNP_CDS_DB_H

#include "upnp_compatibility_layer.h"
#include "upnp_string.h"
#include "upnp_http.h"

#include "upnp_cds_db_object.h"


//#define GENERATE_OBJECT_ID 0
// special ID for specific custom navtree items
#define ACTIVY_ID 999999

/**
	The database is hold in memory.
	All items share the same base structure (DBObject).
	Dependend on the specific item the rest of the memory is overloaded
	with the specific structure DBObject, DBObject or DBObject.
	Therefore it is important that these structs all have the same
	top variables, as these share their memory.
	The Database is constructet like a tree, each level is hold in
	a linked list concatenated by pNextListItem.
	The next higher level is reached via pParent.
	Nodes which can have children are "Containers". They have a
	pFirstChild pointer.
*/


#define MUSIC_ROOT			01
#define PICTURE_ROOT		02
#define VIDEO_ROOT			03
#define RADIO_ROOT			04
#define VIDEO_LIVETV		05
#define RADIO_LIVERADIO     06
#define MUSIC_ALLTRACKS		10
#define MUSIC_PLAYLISTS		11
#define MUSIC_CUSTOM1		12
#define MUSIC_CUSTOM2		13
#define MUSIC_CUSTOM3		14
#define MUSIC_CUSTOM4		15
#define MUSIC_CUSTOM5		16
#define MUSIC_CUSTOM6		17
#define MUSIC_CUSTOM7		18
#define MUSIC_CUSTOM8		19
#define MUSIC_CUSTOM9		20
#define MUSIC_CUSTOM10		21
#define PICTURE_ALLPICTURES 30
#define PICTURE_CUSTOM1		31
#define PICTURE_CUSTOM2		32
#define PICTURE_CUSTOM3		33
#define PICTURE_CUSTOM4		34
#define PICTURE_CUSTOM5		35
#define VIDEO_ALLVIDEOS		50
#define VIDEO_CUSTOM1		51
#define VIDEO_CUSTOM2		52
#define VIDEO_CUSTOM3		53
#define VIDEO_CUSTOM4		54
#define VIDEO_CUSTOM5		55
#define RADIO_ALLSTATIONS	70

/*
  pointer to root container
*/
extern DBObject *g_db_root;

/*
  pointer to container of items
*/
extern DBObject *g_db_allTracks;

/*
  pointer to container of all music folders
*/
extern DBObject *g_db_musicFolders;
extern DBObject *g_db_music;
extern DBObject *g_db_playlist_last_played;
extern DBObject *g_db_playlist_most_played;

/*
  pointer to container of radio station
*/
extern DBObject *g_db_vTuner;
extern DBObject *g_db_radio;
extern DBObject *g_db_ownRadio;

/*
  pointer to container of playlists
*/
extern DBObject *g_db_playlists;


extern DBObject *g_db_pictures;
extern DBObject *g_db_allPictures;
extern DBObject *g_db_pictureTags;

extern DBObject *g_db_allVideos;
extern DBObject *g_db_videos;
extern DBObject *g_db_liveVideo;


extern int g_db_max_mem;


/**
	global system update id variable
*/
extern unsigned long g_nSystemUpdateID;

// for notifications that system update ID needs to be set
extern int g_bSystemChanged;


// last used object ID
extern long g_lastUsedObjectID;


#define MISSING_VALUE "Unknown"

/**
	db_get_item_by_id:
	includes a special translation layer for specific clients to translate object IDs
	e.g. a music client is always send to the Music subfolder when it tries to 
	browse on root
	@param IN strObjectID:	reuquested objectID (e.g. "0\muisc")
	@param IN pHTTP_Info:	HTTP info struct which holds information about the client
	@return:	found object
*/
DBObject *db_get_item_by_id(IN char *strObjectID,HTTP_Info *pHTTP_Info);


/**
	lock_db is used in the multitasking environment to get a
	lock on the Database so that it can be read or modified by
	one process only at a time. Internal a mutex is used to asure
	this critical handling.
	Use this if DB is changed / written
*/
void lock_db();

/**
	unlock_db is called to release the Database for other processes.
	The mutex is released so that another process can enter the
	critical path.
*/
void unlock_db();

/**
	upnp_cds_db_release:
	Free all memory which is allocated by the Database. Reset all pointers to NULL. 
*/
void upnp_cds_db_release();


/**
	upnp_cds_db_init:
	Initialises the Database structures and root pointers.
*/
void upnp_cds_db_init();
void upnp_cds_db_create_nodes();

/**
	db_get_filename_and_duration:
	Called by the HTTP server to translate an incoming resource URL to a filename.
	Due to security reasons the client never gets the filename or path to see. It only
	gets the objectID in the res part of the XML description.
*/
void db_get_filename_and_duration(IN char *strObjectID,
								  OUT char **strFilename, 
								  OUT long *nDuration,
								  IN HTTP_Info *pHTTP_Info);


/**
	db_get_filename_and_albumart:
	Called by the HTTP server to get the albumart info it needs to serve.
*/
void db_get_filename_and_albumart(IN char *strObjectID,
								  OUT char **strFilename, 
								  OUT long *pOffset,
								  OUT long *pLength,
								  IN HTTP_Info *pHTTP_Info);

/**
	db_get_description:
	@param IN strObjectID:		objectID of the item for which the filename is to be retrieved
	@return the pointer to the description. 
  	The memory is allocated and owned by the item, so do not free this pointer!
*/
char *db_get_description(IN char *strObjectID);

/**
	db_build_m3u:
	Called by the HTTP server for dynamic generation of playlist files for containers
	@param IN strObjectID:	objectID of the container
	@param IN pHTTP_Info:	baseinfo on HTTP server
	@return dynamic created m3u
*/
UPnPString *db_build_m3u(IN char *strObjectID,IN HTTP_Info *pHTTP_Info);

/**
	db_check_for_existence:
	Called to check if a pointer to an item is still valid.
*/
DBObject *db_check_for_existence(DBObject *pItem,char *strObjectID);

/**
	db_coin_xml_item:
	Translates a pointer to a Database object to the according XML sructure.
	Only properties which are part of the filter or which are mandatory are
	coined in the XML. The XML is appended to the incoming XML document and
	returned as new document.
	@param IN pXMLResponse:	Pointer to the existing XML document whee this one has to be appended
	@param IN pItem:		Pointer to Database object which is translated to XML
	@param IN strFilter:	Filter string of UPnP action to decide which properties are coined
	@param IN pHTTP_Info:	pointer to filled in HTTP info struct
	@return pointer to new XML document 
*/
UPnPString *db_coin_xml_item(UPnPString *pXMLResponse,DBObject *pItem,char *strFilter,
							 IN HTTP_Info *pHTTP_Info);

/**
	db_update_object:
	Checks if a possible update from item attributes is possible and then sets the new value of the corresponding
	item attribute.
	@param IN strObjectID:	objectID of the item for which the attribute should be changed
	@param IN strAttribute:	attribute of the item which has changed
	@param IN strOldValue:	old value of the attribute, necessary to check against a possible out of sync
	@param IN strNewValue:	new value of the attribute
	@return integer returns the success or an soap error as an integer code
*/
int db_update_object(IN char *strObjectID, IN char *strAttribute, IN char *strOldValue, IN char *strNewValue,IN HTTP_Info *pHTTP_Info);

/*
	Called to check if a container allready exists. This is needed when
	the music tree is generated and a container like an album has to be generated.
	If the album contains more than one song it should only be generated once.
	If the object exists under the search root container, a pointer to the object
	is returned.
*/
DBObject *db_find_container(char *strTitle,DBObject *pList);


void db_add_object_to_playlist(DBObject *pObject,
							   DBObject *pContainer,
							   int nTrack);


DBObject *db_add_object(DBCreateObject *pObject,
						char *strRes,
						OBJECTTYPE nClass,
						unsigned long nRecord,
						char *strObject,
						size_t nLen);


void db_event_update_ids(upnp_time_t t_now);

void db_remove_all_empty_container();

int db_get_number_of_songs();
int db_get_number_of_pictures();
int db_get_number_of_videos();
int db_get_number_of_radiostations();

// increase playcount and set last played time
//void db_file_streamed(IN char *strObjectID); 


// for api output
UPnPString *db_coin_text_item(UPnPString *strIN, long nObjectID, longlong nPos);	


/*
	db_add_tag
	adds one tag to the current XML document
	@param pXMLDoc: pointer to current XML document
	@param strTagName:  name of the tag to be added
	@param strTagValue: value of the tag to be added
	@param bToUtf8: convert value to UTF-8 (TRUE) or from UTF-8 (FALSEE)
	@return pointer to new XML document
*/
UPnPString *db_add_tag(IN UPnPString *pXMLDoc, IN char *strTagName, IN char *strTagAttrib, IN char *strTagValue, IN boolean bToUtf8);


void db_delete_item(DBObject *pItem);

void db_remove_references(DBObject *pContainer,DBObject *pItem);

void db_update_filename(IN char *strObjectID,IN char *strFilename);  // and size and modification time


int db_remove_this_file(char *strRes);

void db_delete_importuri(IN char *strObject,IN HTTP_Info *pHTTP_Info);


// remove all children
void db_empty_container(DBObject *pContainer);

// translate ID to XML / exported ID
void db_coin_id(DBObject *pItem,char *strBuffer,size_t nBufLen);


DBObject *db_item_exists(char *strRes);


DBObject *db_get_pItem_by_id(ID nID);


DBObject *db_find_playlist_container_slash_separated(char *strContainer,DBObject *pParent);

void db_empty_playlist_container_slash_separated(char *strContainer,DBObject *pParent);


//int res_exists_and_is_under_contentdir(char *strResource,OBJECTTYPE nClass);

void db_final_delete_items();


upnp_time_t upnp_cds_db_get_last_updatetime();


long db_get_managed(IN char *strObjectID,IN HTTP_Info *pHTTP_Info);

void db_activate_shadow_removal();

#ifdef ACTIVY
// chg 20 Juli 2006 - added
int db_add_followme_entry();
int db_remove_followme_entry();
#endif


#endif

