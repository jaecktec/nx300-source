/*
 * Project Name: Storage Management
 *
 * Copyright 2011 by Samsung Electronics, Inc.
 * All rights reserved.
 *
 * Project Description:
 *   Storage Management for Camera system. 
 * Author:
 *   Nandan Chaturbhuj (n.chaturbhuj@samsung.com)
*/

#ifndef _C_STORAGE_INTERFACE_H_
#define _C_STORAGE_INTERFACE_H_

#include <string>
#include <CStorageDevice.h>

#ifdef __arm__
	#include <diosal/fx_semaphore.h>
#else

#endif


enum eStorageInterfaceInfo
{
	STORAGE_NONE,
	STORAGE_MEDIA_PRESENT,
	STORAGE_MEDIA_WRITE_PROTECTED,
	STORAGE_MOUNT_PATH,
	STORAGE_CLUSTER_SIZE,
	STORAGE_MAX_FILENAME_LENGTH,
	STORAGE_MEDIA_MOUNTED,
	STORAGE_NUMBER_OF_PARTITION_SECTORS,
	STORAGE_TOTAL_NUMBER_OF_SECTORS,
	STORAGE_SECTOR_SIZE,
	STORAGE_FILESYSTEM_TYPE,
	STORAGE_NUMBER_OF_CLUSTERS,
	STORAGE_NUMBER_OF_FREE_CLUSTERS,
	STORAGE_NUMBER_OF_USED_CLUSTERS,
	STORAGE_TOTAL_SIZE,
	STORAGE_FREE_SPACE,
	STORAGE_ERROR_STATE,
	STORAGE_MAX_FILE_SIZE,
	STORAGE_ALL
};

enum eStorageState
{
	STORAGE_STATE_INSERTED = STORAGE_MEDIA_STATE_INSERTED,
	STORAGE_STATE_REMOVED = STORAGE_MEDIA_STATE_REMOVED
};

enum eStorageWriteProtect
{
	STORAGE_WRITE_PROTECTED = 0,
	STORAGE_WRITABLE = 1
};

typedef	void (*fp_Callback)( int p1 );

struct tStorageDeviceList
{
	CStorageDevice* device;
	tStorageDeviceList* next;
};

struct tStorageInfo
{
	eStorageState 		present;
	eStorageWriteProtect 	writeProtected;
	char 				mntPath[50];
	unsigned int 			clusterSize;
	unsigned int 			maxFileNameLength;
	unsigned int 			isMounted;
	unsigned int 			partitionSectors;
	unsigned int 			numberOfSectors;
	unsigned int 			sectorSize;
	unsigned int 			fileSystemType;
	unsigned int 			numberOfClusters;
	unsigned int 			numberOfFreeClusters;
	unsigned int 			numberOfUsedClusters;
	unsigned int 			errorState;
	unsigned long long 	freeSpace;
	unsigned long long 	totalSize;
	unsigned long long 	maxFileSize;
};

struct msgBuf
{
	int 					cmd;
	char 				mtext[DEFAULT_SECTOR_SIZE];
	unsigned long long		param;
	unsigned long			param2;
	unsigned long			param3;
	unsigned long long		resp;
	tStorageInfo			info;
};


class CStorageInterface
{
public:
	bool						m_daemon;
	static CStorageInterface* 	GetInstance(eStorageID Id = STORAGE_ID_NONE, bool async = false, fp_Callback callfunc = NULL);
	void 					Stop(eStorageID Id = STORAGE_ID_ALL);
	eStorageID 				GetPrimaryUserStorage();
	void 					GetStorageInfo(eStorageID Id, eStorageInterfaceInfo type, ... );
	bool 					Format(eStorageID Id);
	unsigned int 				ReadSector(	eStorageID Id,
											unsigned int sectorNumber, 
											unsigned int numberOfSectors, 
											unsigned char *data);
	unsigned int 				WriteSector(	eStorageID Id,
											unsigned int sectorNumber, 
											unsigned int numberOfSectors, 
											unsigned char *data);
	void 					RegisterCallback(	eStorageID Id,
													eStorageState state, 
													fp_Storage_call_back func,
													int param );

	static void 				RegisterListnerCallback(fp_StorageListner_call_back func);
	void 					Performance(eStorageID Id);


private:
	static CStorageInterface* 	m_pInstance;
	tStorageDeviceList*		m_deviceList;
	msgBuf* 					m_pbuf;
	msgBuf* 					m_pbuf2;
	bool 					m_formatRet;
	eStorageID 				m_storageTypeRet;
	unsigned int 				m_uintPtr;
	eStorageState				m_eStorageStatePtr;
	eStorageWriteProtect		m_eStorageWriteProtectPtr;
	unsigned long long			m_ullPtr;
	fp_Storage_call_back 		m_callBacks[STORAGE_ID_ALL][2];
	int 						m_callBackPrm[STORAGE_ID_ALL][2];
	static void*				m_asyncLock;
	static eStorageID			m_asyncID;
	static fp_Callback			m_asyncCallback;
	static bool 				m_running;

	void						Initialize(eStorageID Id, bool async, fp_Callback callfunc);
	bool						Add(eStorageID Id, bool async, fp_Callback callfunc);
	void						AddDevice(unsigned short index) throw (std::bad_alloc&);
	CStorageDevice*			GetDevice(eStorageID Id);
	void 					messenger();
	static void				Update(std::string &deviceStr, eStorageMediaState state);
							CStorageInterface();
	virtual 					~CStorageInterface();
	msgBuf*					getAddr();
	static void*				asyncThreadFunc(void*);

	#ifdef __arm__
		static fx_semaphore 	m_async_thread_stop_sem;
	#else
		static void* 			m_async_thread_stop_sem;
	#endif

};  

#endif //_C_STORAGE_INTERFACE_H_

