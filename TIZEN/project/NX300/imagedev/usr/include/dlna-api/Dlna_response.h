
#ifndef __DLNA_RESPONSE_H__
#define __DLNA_RESPONSE_H__


void MrcpExceptionNotification(int nProfileID, SMPExceptionInfo pParamList);
void MrcpCommandResponse(int nConnectionID, const SMPChar* pActionname, SMP_ERROR_CODE nErr, SMPAppList* pParamList);
void MrcpDeviceStatusNotificationCallback(SMPInt nConnectionID, SMP_ERROR_CODE nErr, SMPInfo pEvent);
void MrcpDeviceInfoNotification(int nProfileID, SMPChar* nType , SMP_ERROR_CODE nErr, SMPAppList* pParamList);

#endif // __DLNA_RESPONSE_H__