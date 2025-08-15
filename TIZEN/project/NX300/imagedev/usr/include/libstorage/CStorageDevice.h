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

#ifndef _C_STORAGE_DEVICE_H_
#define _C_STORAGE_DEVICE_H_

#include <string>

#include <CStorageConfig.h>

enum eStorageMediaState
{
	STORAGE_MEDIA_STATE_INSERTED,
	STORAGE_MEDIA_STATE_REMOVED,
	STORAGE_MEDIA_STATE_MAX
};


class CStorageInterface;

typedef	void (*fp_Storage_call_back)(int);
typedef	void (*fp_StorageListner_call_back)(std::string&, eStorageMediaState);

class CStorageDevice
{
	friend class CStorageInterface;

protected:
	CStorageDevice();
	virtual 				~CStorageDevice();

	virtual eStorageError 	Mount() = 0;
	virtual eStorageError 	Format() = 0;
	virtual int 			UnMount() = 0;
	virtual eStorageError 	Revalidate();

	void 				GetPath(char* path);
	eStorageID 			GetID();
	virtual bool 			IsMediaPresent();
	virtual bool 			IsMediaWriteProtected();
	virtual bool 			IsMediaMounted();

	void 				RegisterCallback(eStorageMediaState state, fp_Storage_call_back func, int param);

	unsigned long long 	GetTotalSize();
	unsigned long long 	GetFreeSpace();
	unsigned long long 	GetMaxFileSize();
	unsigned int 			GetNumberOfPartitionSector();
	unsigned int 			GetTotalNumberOfSector();
	unsigned int 			GetSectorSize();
	eStorageError 			GetMediaErrorState();

	eFileSystemType 		GetFileSystemType();
	unsigned int 			GetClusterSize();
	unsigned int 			GetNumberOfCluster();
	unsigned int 			GetFreeClusterCount();
	unsigned int 			GetFileClusterCount();
	unsigned int 			GetMaximumFilenameLength();

	virtual unsigned int 	ReadSector(	unsigned int sectorNumber, 
										unsigned int numberOfSectors, 
										unsigned char *data) = 0;
	virtual unsigned int 	WriteSector(	unsigned int sectorNumber, 
										unsigned int numberOfSectors, 
										unsigned char *data) = 0;

	void 				SetID(eStorageID id);
	void 				DeviceCallback(eStorageMediaState state);
	void 				Reset();
	virtual void 			Performance() = 0;
	
	std::string			m_fileSystemPath;
	std::string			m_devicePath;
	std::string			m_partitionPath;

	fp_Storage_call_back	m_callBackMedia[STORAGE_MEDIA_STATE_MAX];
	int					m_callBackMediaParam[STORAGE_MEDIA_STATE_MAX];

	eStorageID			m_storageId;
	eFileSystemType		m_type;					//// Type of filesystem , FAT type
	short				m_namelen;				//// Maximum length of filenames
	unsigned short		m_sectorSize;			//// Number of bytes in Sector
	unsigned int			m_numPartitionSectors;	//// Number of Sectors in partition
	unsigned int			m_numDeviceSectors;	//// Number of Sectors in device
	unsigned int			m_clusterSize;			//// Optimal transfer block size, cluster size in bytes
	unsigned int			m_clusterNumber;		//// Total data blocks in file system, total cluster count
	unsigned int			m_freeClusters;			//// Free cluster count
	unsigned int			m_usedClusters;			//// Used cluster count
	unsigned long long		m_freeSpace;			//// Free space in bytes
	unsigned int			m_reserveSpace;			//// Reserve space in bytes
	unsigned long long		m_totalSize;				//// Total capacity in bytes

	eStorageError			m_mediaCheckStatus;

private:	
	CStorageDevice(const CStorageDevice &);
	CStorageDevice& 		operator=(const CStorageDevice&);
	virtual void 			UpdateFileSystemData(bool all = true) = 0;
};  

#endif //_C_STORAGE_DEVICE_H_

