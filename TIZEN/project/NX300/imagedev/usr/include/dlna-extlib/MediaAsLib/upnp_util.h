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

/*! @file		upnp_util.h
*	@brief		Header file utility function library
*	@version	1.0
*	@date		04/2004
*/
#ifndef UPNP_UTIL_H
#define UPNP_UTIL_H

#include "upnp_compatibility_layer.h"

/*
// server identification string
#ifdef TV_UNIX
#define UPNP_SERVER_ID "Linux/2.x.x, UPnP/1.0, Samsung UPnP SDK/1.0"
#endif 

#ifdef TV_WIN32
#define UPNP_SERVER_ID "Windows NT/5.0, UPnP/1.0, Samsung UPnP SDK/1.0"
#endif

#ifndef UPNP_SERVER_ID
#define UPNP_SERVER_ID "OSCL/1.0, UPnP/1.0, Samsung UPnP SDK/1.0"
#endif
*/


#ifdef TV_WIN32
void upnp_util_SetThreadExecutionState();
#endif


size_t upnp_wcslen(UNICHAR *strIn);

// get all IP addresses of the system
void upnp_get_interfaces(int *nInterfaceCount,char pIPaddressArray[][MAX_IP_SIZE],int nMaxCount);


// get the nth protocol info field, delimiter is ':'
char *upnp_get_protocolInfoField(char *strProtocolInfo,int nField,int *nFieldLen);


// constructs and returns a UDN
char *upnp_get_udn();

// get the MAC address of the device
void upnp_get_mac(unsigned char *strMAC);

	// returns date in GMT format
void upnp_date_getGMT(IN OUT char *strBuf, IN int nBufLen); 

// for CreateObject
void upnp_date_getGMT_forName(IN OUT char *strBuf, IN int nBufLen);

void upnp_date_formatGMT(IN upnp_time_t nTime,IN OUT char *strBuf, IN int nBufLen); 


// change lower/uppercase writing and prepend standard string like "The"
char *upnp_clean_and_standardize_string(char *strIn,unsigned char bCleanString);


int hexchar_to_i(char hexChar);

unsigned int upnp_atoui(char *strIn);

void upnp_date_convertToGMT(IN upnp_time_t *nTime,IN OUT char *strBuf, IN int nBufLen);

char *upnp_util_create_tempfilename();

#endif

