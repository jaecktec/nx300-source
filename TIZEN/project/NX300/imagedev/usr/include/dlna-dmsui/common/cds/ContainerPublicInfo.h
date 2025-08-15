#ifndef CONTAINER_PUBLIC_INFO
#define CONTAINER_PUBLIC_INFO

#include "SMPDataTypeUI.h"
#include "DMSAppString.h"


class ContainerPublicInfo
{
public :


	ContainerPublicInfo(IN DMSAppString* ID, IN DMSAppString* parentID, IN DMSAppString* name, IN const DMSAppString* upnpClass, IN DMSAppString* restricted);


	~ContainerPublicInfo();


	SMPInt ConnectCE();//Should not be required

	DMSAppString* GetID ( );

	DMSAppString* GetParentID ( );

	DMSAppString* GetName ( );

	const DMSAppString* GetUPnPClass ( );

	DMSAppString* GetAccessRestriction();

public :


	DMSAppString *mID;


	DMSAppString *mParentID;


	DMSAppString *mName;


	const DMSAppString* mUPnPClass;


	DMSAppString* AccessRestriction;


};

#endif
