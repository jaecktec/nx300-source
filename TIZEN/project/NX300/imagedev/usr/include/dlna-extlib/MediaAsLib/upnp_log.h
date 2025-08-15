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

/*! @file		upnp_log.h
*	@brief		Header file for logging feature
*	@version	1.0
*	@date		12/2004
*/


#ifndef UPNP_LOG_H
#define UPNP_LOG_H

/**
	enumeration of log levels
*/
typedef enum e_LOG_LEVEL {
	LOG_INFO,
	LOG_PROBLEM,
	LOG_ERROR,
	LOG_CRITICAL
} LOG_LEVEL;

/**
	enumeration of log sources
*/
typedef enum e_LOG_SOURCE {
	LOG_SYSTEM=1,
	LOG_SSDP=2,
	LOG_DB=4,
	LOG_HTTP=8,
	LOG_CLIENT_DB=16,
	LOG_EVENTING=32,
	LOG_XML=64,
	LOG_PLUGIN=128,
	LOG_SCAN=256
} LOG_SOURCE;


void upnp_log_set_mode(int nVerboseLevel);


void upnp_log_message(LOG_LEVEL logLevel,LOG_SOURCE logSource, char *strFormatString,...);


void upnp_log_dump(LOG_LEVEL logLevel,LOG_SOURCE logSource,char *pBuffer,int nSize);

/*
	upnp_log_init
	initialize logging functionality and open the log file
	@param strFilename: Name of the logfile. Can be NULL to use stdout/stderr
*/
void upnp_log_init();


/*
	upnp_log_exit
	terminate logging functionality and release resources 
*/
void upnp_log_exit();


char *upnp_log_get_filename();


void upnp_log_clear();

int upnp_log_enabled(int logSource);

void dark_log_init();


void dark_log_exit();

void dark_log(int i);

void dark_log_hitrate(unsigned int totalcall, unsigned int hit, unsigned int realbrowse);


void dark_log_full();

void dark_log_replace();
#endif

