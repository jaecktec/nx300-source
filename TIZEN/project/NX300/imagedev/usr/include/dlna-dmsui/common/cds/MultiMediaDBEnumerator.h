
#ifndef MULTI_MEDIA_DB_ENUMERATOR
#define MULTI_MEDIA_DB_ENUMERATOR


#include "ContentsEnumerator.h"
#include "SMPDataTypeUI.h"
#include "CDSTreeManager.h"


class MultiMediaDBEnumerator : public ContentsEnumerator
{
public: 

	MultiMediaDBEnumerator (IN DMSAppString* path, IN SMPUint category);

	~MultiMediaDBEnumerator ( ) ;

	SMPVoid SetContainerID(DMSAppString pContainerID);

	DMSAppString* GetContainerIDMA();

	SMPVoid GetContents(SMPUint nActionID,DMSAppString* pContainerID,SMPUint nStartIdx,SMPUint nCount,SMPBool bIncludeMetadata) ;

	static const DMSAppString* GetContentMIMEType(DMSAppString* fullPathName) ;

	SMPInt GetTotalMatches(SMPUint nActionID,DMSAppString* pContainerID);

	DMSCDSList* GetSubContainerList ( DMSAppString* pBaseContainerID ) ;

	SMPVoid CreateContent(SMPUint nActionID,DMSAppString* pPhysicalFullPath,DMSAppString* pContainerID,DMSAppString* pContentID,ContentsEnumeratorArgument* pCEA);  // TODO : define clearly

	SMPVoid ModifyEventReceived ( SMP_CDSEVENT_TYPE eType, DMSCDSList * pContainerIDList ) ; // TODO : define clearly

	SMPVoid GetContent(SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID,SMPBool bIncludeMetadata); // TODO : define clearly

	SMPVoid DestroyContent(SMPUint nActionID,DMSAppString* pContainerID,DMSAppString* pContentID); // TODO : define clearly

	SMPVoid ReserveNewContentID(SMPUint nActionID, ContentsEnumeratorArgument* pCEA); 

private:

	//UPnPHelper* mpUPnPHelper;

	DMSAppString *mpszPath;

	SMPUint mCategory;

	
	DMSAppString* mpszContainerID;
};

#endif

