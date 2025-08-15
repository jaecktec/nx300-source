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

/*! @file		upnp_cds_file.h
*	@brief		Header file for persistence API of CDS Database
*	@version	1.0
*	@date		10/2004
*/

#ifndef UPNP_CDS_DB_FILE_H
#define UPNP_CDS_DB_FILE_H

#include "upnp_cds_db.h"

extern upnp_time_t g_lastScanStart;
extern upnp_time_t g_lastScanEnd;

// rc codes for res checks - depending of a res exists under the contentdirs 
#define	RES_VALID    1
#define RES_DISABLED 2
#define RES_INVALID  3
#define RES_HTTP	 4

// read main db file
void upnp_cds_db_main_db_read(int *nStatus);

// free a record on, used when a object is modified to free the old record
void upnp_cds_db_main_db_free_record(unsigned long nRecord);

// add object by string - used by create object
DBObject *upnp_cds_db_main_db_add_object_by_string(UPnPString *strObject,unsigned long nRecord);

// store a record /serialized object - used by create object
unsigned long upnp_cds_db_main_db_store(char *strValue,size_t nLength);


// read all import files
void upnp_cds_db_read(int *nStatus,upnp_time_t t_now);

// init resources
void upnp_cds_db_file_init();

// cleanup
void upnp_cds_db_file_exit();


//void upnp_cds_db_file_create_id_by_res(IN char *strRes,IN OBJECTTYPE nClass,IN char cObjectSource,
//									   OUT unsigned int *pObjectID,OUT long *pResPos);

ID upnp_cds_db_file_get_id_by_res(char *strRes);


char *upnp_cds_db_file_get_res(ID nID);


// trigger rebuild DB
void upnp_cds_db_rebuild();

// trigger rescan
void upnp_cds_db_trigger_rescan();

// get rescan times
void upnp_cds_db_scan_times(upnp_time_t *tStart,upnp_time_t *tEnd);

void db_activate_shadow_removal();

void db_remove_shadow_files(int *nServer_running,upnp_time_t t_now);

void upnp_cds_db_initial_check(); 

void upnp_cds_db_trigger_file_check();

void upnp_cds_db_main_db_update_header();

void upnp_cds_db_file_add_res_hash(unsigned long nRecord, char *strRes);

// check if the res nRecord points to is still ok
// return TRUE if yes, FALSE otherwise
int upnp_cds_db_main_check_res(unsigned long nRecord); 

// update a record / object without changing the main record number
void upnp_cds_db_file_update_object(unsigned long nRecord,UPnPString *strPayload);

int res_exists_and_is_under_contentdir(char *strResource,OBJECTTYPE nClass);


// add object directly to DB
void db_createobject_add_to_db(DBCreateObject *pObject);


// track content dir scan times
void set_cdir_scan_time(char *strDir,upnp_time_t tScanTime);

upnp_time_t get_cdir_scan_time(char* strDir);

void validate_cdir_scan_times();


void upnp_cds_db_read_files(int *nStatus);

void unlock_db_file();
void lock_db_file();

#endif // UPNP_CDS_DB_FILE_H
