/**
 *  SmartArtAdapter.h
 *
 *  SAMSUNG YOKOHAMA RESEARCH INSTITUTE CO.,LTD. PROPRIETARY INFORMATION.
 *  The following contains information proprietary to
 *  SAMSUNG YOKOHAMA RESEARCH INSTITUTE CO.,LTD., and may not be copied
 *  nor disclosed except upon written agreement
 *  by SAMSUNG YOKOHAMA RESEARCH INSTITUTE CO.,LTD..
 *
 *  Copyright (C) 2012 SAMSUNG YOKOHAMA RESEARCH INSTITUTE CO.,LTD. All rights reserved.
 *
 *  @file       SmartArtAdapter.h
 *  @brief
 *  @author     s.nisio
 *  @date       2012/08/21
 *  @history    2012/08/21 1st version.
 */

#ifndef __CPRODUCTION_COMMMAND_ETC_H__
#define __CPRODUCTION_COMMMAND_ETC_H__

#include "pmode/plugin/IPModeWorker.h"
#include <pthread.h>

class CProductionCommandETC : public IPModeWorker
{

public:
	/***********************************************************************
	 * Constructor/Destructor
	 **********************************************************************/
	CProductionCommandETC();
	virtual ~CProductionCommandETC();
	/***********************************************************************
	 * public Data structures and enum's
	 **********************************************************************/

	
	/***********************************************************************
	 * public methods
	 **********************************************************************/
	
	virtual int ExecuteCommand(PM_COMMAND& tCommand);	
	void		Initialize(void);
	void		Finalize(void);
protected:
	/***********************************************************************
	 * protected Data structures and enum's
	 **********************************************************************/

	/***********************************************************************
	 * protected methods
	 **********************************************************************/
private:
	enum EAdjustStep
	{
		eADJ_READY = 1,
		eADJ_CIS_DOT_DATA_RECEIVE_CHECK,
		eADJ_CIS_DOT_DATA_RECEIVE,
		eADJ_CIS_DOT_DATA_CHECK,
		eADJ_CONTINUE,
		eADJ_MAX,
			
	};
	enum EPModeWorkingState
	{
		eSTATE_NONE = 0,
		eSTATE_NORMAL,
		eSTATE_DESTOYING,
		eSTATE_MAX,
			
	};
	ULONG		m_ulCisSN ;
	BYTE 		m_bChipVer;		
	BYTE 		m_bClampLevel ;	
	USHORT 		m_usPixelNumB ;	
	USHORT 		m_usPixelNumX ;	
	USHORT 		m_usPixelNumT ;
	USHORT 		m_usPixelNumS ;
	USHORT 		m_usPixelNumP ;
	USHORT 		m_usPixelNumL ;
	USHORT 		m_usPixelNumNch;
	ULONG  		m_ulAdjRcvDataBufSize; 
	USHORT* 	m_pusAdjRcvDataBuf; 
	bool 		m_blMeasureResult;
	pthread_t	m_iADCDisplayerThread;
	//PMode Working and not check	
	INT			m_iPModeWorkingState;
	
	typedef void*	(*THREAD_HANDLER)( void* );
	
	int cisDotDataAdjust(const PM_COMMAND& tCommand, INT iStartStep, INT iEndStep);
	int cisDotDataTransfer(const PM_COMMAND &tCommand, char* pchDataBuf, INT iSize);

	INT process_mark(const PM_COMMAND &tCommand);
	INT display_adc(const PM_COMMAND &tCommand);
	INT manual_mode(const PM_COMMAND &tCommand);
	INT pause(const PM_COMMAND &tCommand);
	INT product_number(const PM_COMMAND &tCommand);
	INT snapshot_command(const PM_COMMAND &tCommand);

	static void*	adcDisplayHandler(void* vpParam);

	void threadCreate(pthread_t& ID, THREAD_HANDLER pHandler, void* pvHandlerParam, INT iPriority);
	void threadDestroy(pthread_t& ID);
};

#endif /* __CPRODUCTION_COMMMAND_ETC_H__ */
