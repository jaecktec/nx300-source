

#ifndef CDS_TREE_MANAGER_H
#define CDS_TREE_MANAGER_H

#include "DMSCDSList.h"
#include "CDSHelper.h"
#include "ContentsEnumeratorArgument.h"

class ContentsEnumerator;
class ContainerInfo;

typedef enum
{
	SMP_CDSEVENT_TYPE_CHANGED,
	SMP_CDSEVENT_TYPE_ADDED,
	SMP_CDSEVENT_TYPE_DELETED

}SMP_CDSEVENT_TYPE;


class ContainerEventListener
{
public:

	virtual SMPVoid Notify(SMP_CDSEVENT_TYPE eType,DMSCDSList* pContainerIDList) = 0;

	virtual SMPVoid Notify(SMP_CDSEVENT_TYPE eType,DMSAppString* pContainerID) = 0;

	SMPUint GetID(){return nID;}

	SMPVoid SetID ( SMPUint identifier ) {nID = identifier;}
	
private:
	
	SMPUint nID;
};

class ContentsEnumeratorEventListener
{
	virtual SMPVoid Notify(SMP_CDSEVENT_TYPE eType,DMSCDSList* pContainerIDList) = 0;

	virtual SMPVoid Notify(SMP_CDSEVENT_TYPE eType,DMSAppString* pContainerID) = 0;
};





class CDSTreeManager : public ContentsEnumeratorEventListener
{

public :

	static CDSTreeManager* GetInstance ( ) ;

	static SMPVoid DestroyInstance ( ) ;

	ContainerInfo* GetFirstContainerInformation(SMPUint nActionID);

	ContainerInfo* GetNextContainerInformation(SMPUint nActionID,DMSAppString* pCurrentContainerID);

	ContainerInfo* GetContainerInformation ( SMPUint nActionID, DMSAppString* pContainerID ) ;

	SMPInt GetTotalMatches ( DMSAppString* pContainerID , SMPUint ActionID ) ;

	SMPVoid RegisterUploadedContent(SMPUint nActionID,DMSAppString* pContentID,DMSAppString* pContainerID,DMSAppString* pContentPath, ContentsEnumeratorArgument* pCEA);

	SMPVoid DestroyContent(SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID);

	SMPVoid GetContent (SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID,SMPBool bIncludeMetadata);

	SMPVoid GetContents(SMPUint nActionID,DMSAppString* pContainerID,SMPUint nStartIdx,SMPUint nCount,SMPBool bIncludeMetadata);

	SMPBool RegisterContainerEventListener ( ContainerEventListener* pCEL ) ;

	SMPBool DeregisterContainerEventListener ( SMPUint identifier) ;

	DMSAppString* GetNewContainerIDMA();

	DMSAppString* AddNewContainerToListMA(SMPUint nActionID,DMSAppString* pContainerID, DMSAppString* pUPnPClass, DMSAppString* pDCTitle);
	
	DMSAppString* GetBasicViewInformationMA();

//Inherited from ContentsEnumeratorEventListener
public:

	SMPVoid Notify(SMP_CDSEVENT_TYPE eType,DMSCDSList* pContainerIDList);

	SMPVoid Notify(SMP_CDSEVENT_TYPE eType,DMSAppString* pContainerID);

	/**
	* This API is used to set the Default container values to the DMS.
	* This will modify the "DefaultContainer" field of UPnPConfig.xml confguration file.
	* The user can enable/disable, audio, video, image containers from the UI.
	* These new setting will apply the next DMS browse action.
	*
	* @return	None
	*
	* @param [in] nValue : non zero value if some  container are enabled. 0 if no container is enabled.
	*					LSB 3 bits are used, LSB 1 -for image, LSB 2 -for audio, LSB-3 for Video
	* @remark
	* @see SMPInitializeSMP
	* @ingroup SMPStartUpUI
	*
	*/
	SMPVoid  SetSetDefaultContainer(SMPInt nValue) ;

private :

	CDSTreeManager ( ) ;

	~CDSTreeManager ( ) ;

	SMPInt __InitContainerList ( ) ;

	ContentsEnumerator* __FindCEInstance ( DMSAppString* pContainerID ) ;

	SMPUint __MoveContentToPlatformStorage(DMSAppString* pContentPath);

private:
	
	DMSCDSList* mpContainerEventListenerList ;

	DMSCDSList* mpContainerList ;

	static CDSTreeManager* mpCDSTreeManager ;

	CDSHelper* mpCDSHelper;

	SMPUint DMSID;

	SMPUint ContainerID;

	SMPInt iDefaultContainerVal;

	DMSAppString* mpImageContainerID;

	DMSAppString* mpAudioContainerID;

	DMSAppString* mpVideoContainerID;
};

#endif

