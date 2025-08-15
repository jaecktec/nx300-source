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

/*! @file		upnp_cds_db_object.h
*	@brief		Header file of CDS Database object implementation
*	@version	1.0
*	@date		03/2006
*/

#ifndef UPNP_CDS_DB_OBJECT_H
#define UPNP_CDS_DB_OBJECT_H

#include "upnp_compatibility_layer.h"
#include "upnp_db_external_object.h"


struct st_DBObject;


typedef union u_ID {
	struct {
		unsigned int nID:27;
		unsigned int nType:5;
	} id_bits;
	unsigned int id;
} ID;



typedef struct st_DBProperty {
	short propertyName;
	union u_Value {
		char *string;
		long number;
		char flag;
		struct st_DBObject *pObject;
	} value;
} DBProperty;


typedef struct st_DBObject {
	// mandatory properties
	ID   nObjectID;
	struct st_DBObject *pParent;
	char *strTitle;
	// optional properties
	DBProperty *pProperties;
	short  nNumberOfProperties;
	short  nTrack;  // most often used sort criteria!
} DBObject;


typedef struct st_DBReference {
	ID   nObjectID;
	DBObject *pParent;
	DBObject *pReferencedItem;
} DBReference;


typedef struct st_DBPlaylistItem {
	ID   nObjectID;
	DBObject *pParent;
	DBObject *pReferencedItem;
	short	  nTrack;
} DBPlaylistItem;


typedef struct bitfield_updateID {
	unsigned int nID:27;
	unsigned int bRestricted:1;
	unsigned int bIsChanged:1;
	unsigned int bIsSorted:1;
	unsigned int unused:2;
} UPDATEID;


typedef struct st_DBContainer {
	ID   nObjectID;
	DBObject *pParent;
	char *strTitle;
	int nChildCount;
	UPDATEID nUpdateID;
	DBObject **pChilds;
} DBContainer;



#define STRING_PROPERTY   1
#define LONG_PROPERTY     2
#define FLAG_PROPERTY     3
#define SPECIAL_PROPERTY  4

#define FIRST_CONTAINER_ID 100


#define db_object_get_objecttype(__OBJECT__) ((OBJECTTYPE)(__OBJECT__->nObjectID.id_bits.nType))
#define db_object_is_container(__OBJECT__) IS_CONTAINER(db_object_get_objecttype(__OBJECT__))
#define db_object_is_item(__OBJECT__) IS_ITEM(db_object_get_objecttype(__OBJECT__))
#define db_object_is_reference(__OBJECT__) IS_REFERENCE(db_object_get_objecttype(__OBJECT__))


ID string_to_ID(char *strObjectID);

void ID_to_string(ID nID,char *strBuffer,size_t nBufLen);

ID record_to_id(unsigned long nRecord,OBJECTTYPE nClass);

unsigned long id_to_record(ID nID);

unsigned int db_object_get_next_free_id(OBJECTTYPE nClass);

unsigned int db_object_get_last_used_id(OBJECTTYPE nClass);

void db_object_set_last_used_id(unsigned int nID,OBJECTTYPE nClass);

void db_object_reset_used_ids();

long db_object_get_used_mem();

int db_object_property_type(short propertyName);

int db_object_convert_createobject_to_object(DBCreateObject *pCreateObject,DBObject *pObject);

void db_object_add_to_list(DBObject *pParent,DBObject *pObject);

int db_object_exists_in_list(DBObject *pParent,DBObject *pObject);

DBObject *db_object_find_in_list(DBObject *pParent,ID nObjectID);

void db_object_empty_container(DBObject *pNode);

void db_object_remove_from_list(DBObject *pParent,DBObject *pObject);

void db_object_release_items_from_list(DBObject *pParent);

DBObject *db_object_get_next_from_list(DBObject *pParent,int nIndex);

void db_object_free(DBObject *pObject);

void db_object_release_tree(DBObject *pNode);

DBObject *db_object_create();

DBObject *db_create_item(char *strTitle,ID nObjectID);

DBObject *db_create_container(char *strTitle,OBJECTTYPE nClass,unsigned int nObjectID,int bRestricted);

DBObject *db_create_reference(DBObject *pItem);

DBObject *db_create_playlistitem(DBObject *pItem,int nTrack);

long db_calc_res_checksum(char *strRes);

int db_object_resource_equal(DBObject *pObject,char *strResource);

char *db_object_get_class(DBObject *pObject);


char *db_object_get_string_prop(DBObject *pObject,short propertyName);

char db_object_get_char_prop(DBObject *pObject,short propertyName);

long db_object_get_number_prop(DBObject *pObject,short propertyName);

DBObject *db_object_get_pointer_prop(DBObject *pObject,short propertyName);

int db_object_set_string_prop(DBObject *pObject,short propertyName,char *strValue);

int db_object_set_char_prop(DBObject *pObject,short propertyName,char nValue);

int db_object_set_number_prop(DBObject *pObject,short propertyName,long nValue);

int db_object_set_pointer_prop(DBObject *pObject,short propertyName,DBObject *pValue);

void db_object_increase_number_prop(DBObject *pObject,short propertyName);

void db_object_decrease_number_prop(DBObject *pObject,short propertyName);

UPnPString *db_object_serialize(DBObject *pObject,char *strRes);

#endif

