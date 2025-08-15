/////////////////////////////////////////////////////////////////////////////
//
//  LensCodeSet.h
//
//  SAMSUNG Digital Imaging CO.,LTD. PROPRIETARY INFORMATION.
//  The following contains information proprietary to
//  SAMSUNG Digital Imaging CO.,LTD., and may not be copied
//  nor disclosed except upon written agreement
//  by SAMSUNG Digital Imaging CO.,LTD..
//
//  Copyright (C) 2009 SAMSUNG Digital Imaging CO.,LTD. All rights reserved.
//
//!	@file		LensCodeSet.h
//!	@brief
//!	@author		euihwa.noh
//!	@date		updating history
//! -			2009/03/17 1st version
/////////////////////////////////////////////////////////////////////////////

#include "LensVersion.h"

#ifndef __LENS_CODE_SET_H__
#define __LENS_CODE_SET_H__

#define CLASSIFICATION_MASK                             0xF000

#define CHECKMOUNTCMD                                   0xAA55

#define COMMAND_CLASSIFICATION                          0x1000

#define GET_UNIT_INFO                                   0x1001
#define RESET_UNIT                                      0x1004
#define GET_ACTUATOR_STATUS                             0x1005
#define GET_PROPERTY_DESC                               0x1006
#define GET_PROPERTY_VALUE                              0x1007
#define SET_PROPERTY_VALUE                              0x1008
#define RESET_PROPERTY                                  0x1009
#define GET_SPECIFIC_DATA_DESC                          0x100C
#define READ_SPECIFIC_DATA                              0x100D
#define WRITE_SPECIFIC_DATA                             0x100E
#define SYNC_SPECIFIC_DATA                              0x100F
#define REGISTER_SYNC_EVENT                             0x1010
#define DRIVE_FOCUS                                     0x1101
#define DRIVE_IRIS                                      0x1102
#define DRIVE_ZOOM                                      0x1103
#define DRIVE_OIS										0x1104
#ifdef LENS_SPEC_VER1010
#define DRIVE_THREE_DIM_APPARATUS						0x1105
#endif
#ifdef LENS_SPEC_VER1014
#define SUSPEND_TRACKING_ACTIONS						0x1106
#define RESUME_TRACKING_ACTIONS							0x1107
#define PROHIBIT_LENS_ACTUATOR_INIT						0x1109
#endif
// lens adjust code -[
#define ADJUSTMENT_CLASSIFICATION						0xf000
#define READ_ZOOM_ADC									0xf703
#define OIS_ADJ											0xfa01
#define OIS_RUN											0xfa02
#define WRITE_ADJUSTDATA								0xfa03
#define READ_ADJUSTDATA									0xfa04
#define OIS_RETURN										0xfa05

#define GET_ZOOM_ADC									0xf713
#define WRITE_AF_MTF_DATA								0xf700
#define READ_AF_MTF_DATA								0xf710
#define GET_CUR_ZOOM_REAL_ADC							0xf7f0

#define WRITE_COLORADJUSTDATA							0xf706
#define WRITE_DELTAIBADJUSTDATA							0xf708

#define DISPLAY_SERIALNUMBER 							0xf717
#define DISPLAY_ADJUST_SERIAL							0xf718   //[JSH]2011.10.20
#define DISPLAY_PROCESS_MARK							0xf71a

#define MRSENSOR_SETTING								0xf70e

// lens adjust code -]


// FW Update op code 
#define FWUPDATE_START									0x3000
#define FWUPDATE_END									0x3010

 // error code
#define LC_RESPONSE_CLASSIFICATION                      0x2000
#define LC_OK                                           0x2001
#define LC_GENERAL_ERROR                                0x2002
#define LC_OPERATION_NOT_SUPPORTED                      0x2005
#define LC_PARAMETER_NOT_SUPPORTED                      0x2006
#define LC_DEVICEPROP_NOT_SUPPORTED                     0x200A
#define LC_ACCESS_DENIED                                0x200F
#define LC_INVALID_CODE_FORMAT                          0x2016
#define LC_DEVICE_BUSY                                  0x2019
#define LC_INVALID_DEVICEPROP_FORMAT                    0x201B
#define LC_INVALID_DEVICEPROP_VALUE                     0x201C
#define LC_INVALID_PARAMETER                            0x201D
#define LC_SPECFICDATA_NOT_SUPPORTED                    0x2030
#define LC_INVALID_SPECFICDATA_FORMAT                   0x2031
#define LC_INVALID_SPECFICDATA_VALUE                    0x2032

// error code - fw update 
#define LC_READING_ERROR								0x20FC
#define LC_WRITING_ERROR								0x20FD
#define LC_ERASING_ERROR								0x20FE
#define LC_COMMUNICATION_ERROR							0x20FF

//property code
#define LC_PROPERTY_CLASSIFICATION                      0x5000
#define LC_COMMUNICATION_MODE							0x5001
#define LC_ELECTRIC_MF_PERMISSION                       0x5002
#define LC_FOCUS_MODE                                   0x5003
#define LC_FOCUS_LIMIT                                  0x5004
#define LC_TILT_FUNCTION                                0x5005
#define LC_SHIFT_FUNCTION                               0x5006
#define LC_FOCUS_POSITION                               0x5007
#define LC_ZOOM_POINT                                   0x5008
#define LC_IRIS_POINT                                   0x5009
#define LC_OIS_AVAILABILITY 							0x500A
#define LC_TEMPERATURE									0x500B
#define LC_ZOOM_TRACKING_PERMISSION						0x500C

//#ifdef LENS_2ND_PHASE
#define LC_OPERATION_METHOD_PERMISSION					0x500D
#define LC_MF_RING_EVENT_PROHIBITION					0x500E
//#endif
#ifdef LENS_SPEC_VER1010
#define	LC_THREE_DIM_MODE								0x500F
#endif
#ifdef LENS_SPEC_VER1014
#define LC_ELECTRIC_ZOOM_PERMISSION						0x5010
#endif
#ifdef LENS_SPEC_VER1015
#define LC_ZOOM_POINT_DT								0x5011
#endif
#ifdef LENS_SPEC_VER1018
#define LC_IRIS_POINT_PHYSICAL							0x5012
#define LC_ZOOM_SPEED									0x5013
#define LC_MF_SENSITIVITY								0x5014
#endif


//specific data code
#define LC_SPDATA_CLASSIFICATION                        0x6000

#define LC_LENS_ID                                      0x6001
#define LC_LENS_TYPE	                                0x6002
#define LC_COMMUNICATION_CLOCK                          0x6003
#define LC_FOCUSING_SPEED								0x6004
#define LC_AFINF_POSITION								0x6005
#define LC_ANINF_POSITION_TEMP							0x6006
#define LC_FOCUSING_AMOUNT								0x6007
#define LC_AFNEAREST_MECHA_LIMIT						0x6008
#define LC_FOCUS_PATICULAR_ATTRIBUTE					0x6009
#define LC_FOCUS_BACKLASH								0x600A
#define LC_IRIS_SPEED									0x600B
#define LC_ACTUAL_FOCAL_LENGTH                          0x600C
#define LC_NOMINAL_FOCAL_LENGTH                         0x600D
#define LC_WIDE_ACTUAL_F_NUMBER							0x600E
#define LC_OPEN_ACTUAL_F_NUMBER							0x600F
#define LC_NORMINAL_F_NUMBER							0x6010
#define LC_OIS_COMPENSATION_ABILITY						0x6011
#define LC_K_VALUE                                      0x6012
#define LC_D_VALUE                                      0x6013
#define LC_DELTA_IB			                            0x6014
#define LC_DELTA_IB_OFFSET_COEFF                        0x6015
#define LC_T_NUMBER                                     0x6016
#define LC_EXT_PUPIL_POSITION                           0x6017
#define LC_IMAGE_CIRCLE                                 0x6018
#define LC_RELATIVE_ILLUMINANCE                         0x6019
#define LC_DISTORTION                                   0x601A
#define LC_LATERAL_CHROMATIC_ABERRATION                 0x601B
#define LC_COLOR_CONTRIBUTION                           0x601C
#define LC_DELTA_IB_F			                        0x601D

#ifdef LENS_SPEC_VER1007
#define LC_DELTA_AVCOEFF		                        0x601E
#define LC_FALSE_IRIS_COEFF		                        0x601F
#define LC_WIDE_ACTUAL_FNUMBER_FI                       0x6020
#define LC_OPEN_ACTUAL_FNUMBER_FI                       0x6021
#endif

#ifdef LENS_SPEC_VER1008
#define LC_FOCUS_RANGE_INFO								0x6022
#endif

#ifdef LENS_SPEC_VER1009
#define LC_FOCUS_LIMIT_INFO								0x6023
#endif
#ifdef LENS_SPEC_VER1011A
#define LC_EXT_PUPIL_POSITION_DT						0x6024
#define LC_RAY_ANGLE_EXT_PUPIL							0x6025
#endif
#ifdef LENS_SPEC_VER1012
#define LC_RELATIVEILLUMINANCE3D						0x6026
#define LC_WIDE_ACTUAL_F_NUMBER_3D						0x6027
#define LC_OPEN_ACTUAL_F_NUMBER_3D						0x6028
#define LC_NORMINAL_F_NUMBER_3D							0x6029
#define LC_T_NUMBER_3D									0x602A
#define LC_COLOR_CONTRIBUTION_3D						0x602B
#endif
#ifdef LENS_SPEC_VER1014
#define LC_RESEVED										0x602C
#endif
#ifdef LENS_SPEC_VER1015
#define LC_FOCUS_RANGE_INFO_DUPL						0x602D
#endif

#ifdef LENS_SPEC_VER1018
#define LC_LENS_SHUTTER_LI_CLOSING_TIME					0x602E
#endif

// other definitions.
#define MAX_PRM_DATA_LENGTH                             0xFF
#define LONG_CONTAINER_DESIGNATOR                       0xFF
#define HEADER_LENGTH                                   3
#define LONG_HEADER_LENGTH								7

#define LENS_MAX_BUF 									10*1024

#define LC_STATUS_CLASSIFICATION						0x7000
#define LC_FOCUS_ACTUATOR_STATUS						0x7001
#define	LC_IRIS_ACTUATOR_STATUS							0x7002
#define	LC_ZOOM_ACTUATOR_STATUS							0x7003
#define	LC_OIS_ACTUATOR_STATUS							0x7004
#ifdef LENS_SPEC_VER1010
#define	LC_THREE_DIM_ACTUAOR_STATUS						0x7005
#endif
#define LC_EVENT_CLASSIFICATION   						0x4000

#define LC_SYNC_EVENT									0x4001

//#ifdef LENS_2ND_PHASE
#define LC_OPERATING_METHOD_EVENT						0x4002
#define LC_MF_RING_EVENT								0x4003
//#endif
#ifdef LENS_SPEC_VER1014
#define LC_TRACKING_EVENT								0x4004
#endif


#endif
