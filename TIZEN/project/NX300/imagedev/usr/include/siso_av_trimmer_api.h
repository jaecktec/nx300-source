/*
 *  Video player
*
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
*
 * Contact: JongDong Lee <jongdong.lee@samsung.com>, ChangSun Lee <cs78.lee@samsung.com>
*
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
*
 * http://www.apache.org/licenses/LICENSE-2.0
*
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
*
 */



/* Provide C linkage for symbols declared here .. */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
#include "siso_av_ves_util.h"


typedef void  * SISO_AV_TRIMMER;

/*============================ ENUM DEFINITIONS ============================*/
typedef enum
{
	SISO_AV_TRIMMER_SUCCESS = 0, 		/*If trimming is success*/
	SISO_AV_TRIMMER_INVALID_FILE,	/*If the input file is of invalid format (for codec or file format like AVI, WMV etc)*/
	SISO_AV_TRIMMER_UNKNOWN_ERROR, /*If any other type of error is encountered in trimming*/
	SISO_AV_TRIMMING_CANCEL_SUCCESS,/*If cancel trimming is success*/
	SISO_AV_TRIMMING_CANCEL_ERROR	/*If any other type of error is encountered while cancelling the trimming*/

} SISO_AV_TRIMMER_STATUS;


/*============================ FUNCTION HEADER ===============================
*
* Function Name  : siso_av_trim_file
*
* Description    :This API will trim the file based on start and end time
*
* Input(s)       : avTrimmer -> AV trimmer context, initialized by the A-V Trimmer
*			: inputFile -> input file name
*			: outputFile ->  output file name
*			: startTime -> trim position start time in mille seconds
*			: endTime -> trim position end time in mille seconds
*
* Value Returned : SISO_AV_TRIMMER_SUCCESS -> If trimming is success
*			     : SISO_AV_TRIMMER_INVALID_FILE -> If the input file is of invalid format (for codec or file format like AVI, WMV etc)
*			     : SISO_AV_TRIMMER_UNKNOWN_ERROR -> If any other type of error is encountered in trimming
*
============================================================================*/
SISO_AV_TRIMMER_STATUS
siso_av_trim_file
(
SISO_AV_TRIMMER *avTrimmer,
avtChar *inputFile,
avtChar *outputFile,
avtInt32 startTime,
avtInt32 endTime
);


/*============================ FUNCTION HEADER ===============================
*
* Function Name  : siso_av_cancel_trimming
*
* Description    :	This API will cancel or stop the trimming operation
*
* Input(s)       :avTrimmer -> AV trimmer context
*
*
* Value Returned : SISO_AV_TRIMMING_ CANCEL_SUCCESS -> If cancel trimming is success
*			     : SISO_AV_TRIMMING_CANCEL_ERROR -> If any other type of error is encountered while cancelling the trimming
*
============================================================================*/
SISO_AV_TRIMMER_STATUS
siso_av_cancel_trimming
(

SISO_AV_TRIMMER avTrimmer
);

#ifdef __cplusplus
}
#endif /* __cplusplus */

