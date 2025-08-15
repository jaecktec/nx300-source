/*
 *  drm-service
 *
 * Copyright (c) 2000 - 2011 Samsung Electronics Co., Ltd. All rights reserved.
 *
 * Contact: Seokkyu Jang <seokkyu.jang@samsung.com>
 * Contact: Sangil Yoon <si83.yoon@samsung.com>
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

#ifndef __DRM_PR_MTP_H__
#define __DRM_PR_MTP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "drm-pr-mtp-types.h"

/*===========================================================================

						DRM PR-MTP service layer API

===========================================================================*/

/**   
 * An application can Get PlayReady handle for MTP operations 
 * This API MUST be called when MTP want to use Playready features for the first time.
 * This API MUST be called only once for one MTP session 
 *
 * @param[in/out]  handlePr     Playready Handle for MTP operations
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure
 * @remarks   Memory is allocated for handlePr internally which MUST be freed by calling drm_pr_mtp_deinit
 * @see        
 * @since          1.0
 */
long drm_pr_mtp_init(DRM_PLAYREADY_MTP_HANDLE *handlePr);

/**   
 * An application can Get Secure Time Challenge 
 * This API should be called when MTP receives OpCode = 0x9101
 * 
 * @param[in]  	handlePr     		Playready Handle for MTP operations 
 * @param[out]  	pMtpData     		start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + secure clock challenge)
 * @param[out]  	plenMtpData     	pointer to MTP Data Length = (length of UsbGenericContainerHeader + length of secure clock challenge)
 
 * @return  	This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   Memory is allocated for pMtpData internally which MUST be freed when it is not needed
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9101
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				SecureTimeChallenge
 * Data Direction  			Responder to initiator (R -> I)
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_getsecuretimechallenge(DRM_PLAYREADY_MTP_HANDLE handlePr,
											   unsigned char **pMtpData,
											   unsigned int *plenMtpData);

/**   
 * An application can Set Secure Time Response 
 * This API should be called when MTP receives OpCode = 0x9102
 *
 * @param[in]  	handlePr     			Playready Handle for MTP operations 
 * @param[in]  	pSecTimeResp     		pointer to the Secure Clock Response to be processed by the device
 * @param[in]  	lenSecTimeResp     	length of the Secure Clock Response 
 * @param[out]  	pdrResponse     		Contains the failure code if any while processing
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9102
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				SecureTimeResponse
 * Data Direction  			Initiator to responder (I -> R)
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_setsecuretimeresponse(DRM_PLAYREADY_MTP_HANDLE handlePr,
											  unsigned char *pSecTimeResp,
											  unsigned int lenSecTimeResp,
											  long *pdrResponse);

/**   
 * An application can Set Licence Response
 * This API should be called when MTP receives OpCode = 0x9103
 *
 * @param[in]  	handlePr     		Playready Handle for MTP operations
 * @param[in]  	pLicenseResp     	pointer to the Licence Acquisition Response to be processed by the device
 * @param[in]  	lenLicenseResp	Length of License Response

 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   Use the same API for OpCode  0x9113 also
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9103
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				LicenseResponse
 * Data Direction  			I -> R
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_setlicenseresponse(DRM_PLAYREADY_MTP_HANDLE handlePr,
										  unsigned char *pLicenseResp,
										  unsigned int lenLicenseResp);

/**   
 * An application can Get Sync List 
 * This API should be called when MTP receives OpCode = 0x9104
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in]  pRequest     Contains the Sync List Request parameters
 * @param[out]  pResponse     Contains the Sync List Response parameters
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   Memory is allocated for pResponse->pMtpData internally which MUST be freed when it is not needed
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9104
 * Operation Parameter 1	 MaxCountRemaining
 * Operation Parameter 2	 MaxHoursRemaining
 * Operation Parameter 3	 StartingIndex
 * Operation Parameter 4	 ItemsToProcess
 * Operation Parameter 5	 None
 * Data	 				SyncList
 * Data Direction  			R -> I
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 NextStartingIndex
 * Response Parameter 3	 ItemsProcessed
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_getsynclist(DRM_PLAYREADY_MTP_HANDLE handlePr,
								PR_SyncListRequestData *pRequest,
								PR_SyncListResponseData *pResponse);

/**   
 * An application can send Meter Challenge Query 
 * This API should be called when MTP receives OpCode = 0x9105
 *

 * @param[in]  pMeterChalQuery     	Contains the Meter Challenge Query - Meter Certificate
 * @param[in]  lenMeterChalQuery     	length of the Meter Challenge Query - Meter Certificate
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   Use the same API for opcode 0x9114 also
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9105
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				MeterChallengeQuery 
 * Data Direction  			I -> R
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_sendmeterchallengequery(unsigned char *pMeterChalQuery,
												 unsigned int lenMeterChalQuery);

/**   
 * An application can Get Meter Challenge
 * This API should be called when MTP receives OpCode = 0x9106
 *
 * @param[in]  	handlePr     		Playready Handle for MTP operations
 * @param[out]	pMtpData			start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + meter challenge)
 * @param[out] 	plenMtpData		pointer to MTP Data Length = (length of UsbGenericContainerHeader + length of meter challenge)

 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   1.Memory is allocated for pMtpData internally which MUST be freed when it is not needed
 *			2. Use the same API for opcode 0x9115 also
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9106
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				MeterChallenge 
 * Data Direction  			R -> I
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_getmeterchallenge(DRM_PLAYREADY_MTP_HANDLE handlePr,
										 unsigned char **pMtpData,
										 unsigned int *plenMtpData);

/**   
 * An application can Set Meter Response
 * This API should be called when MTP receives OpCode = 0x9107
 *
 * @param[in]  	handlePr     				Playready Handle for MTP operations
 * @param[in]  	pMeterResp     			Contains the Metering Response
 * @param[in]  	lenMeterResp     			Length of the Metering Response 
 * @param[out]  	pMeterResponseFlags     	A bit in the MeterResponseFlags is set to inform the caller that another Meter Data call cycle is suggested

 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   Use the same API for opcode 0x9116 also
 * @see        
 * @since          1.0

 * @MTP Desc
 * Operation Code  		0x9107
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				MeterResponse 
 * Data Direction  			I -> R
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 MeterResponseFlags
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_setmeterresponse(DRM_PLAYREADY_MTP_HANDLE handlePr,
										unsigned char *pMeterResp,
										unsigned int lenMeterResp,
										unsigned int *pMeterResponseFlags);

/**   
 * An application can Clean Data Store on the device
 * This API should be called when MTP receives OpCode = 0x9108
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in]  CleaningFlags     Currently undefined
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9108
 * Operation Parameter 1	 CleaningFlags
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				None 
 * Data Direction  			N/A
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_cleandatastore(DRM_PLAYREADY_MTP_HANDLE handlePr,
									 void *CleaningFlags);

/**   
 * An application can Get Licence State
 * This API should be called when MTP receives OpCode = 0x9109
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in]  pStateQueryData     Contains StateQueryData in XML Format
 * @param[in]  lenStateQueryData     length  of StateQueryData in XML Format
 * @param[out]  pCategory     Enum specifying the Licence Category State
 * @param[out]  ReservedData     Currently Undefined
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 * @MTP Desc
 * Operation Code  		0x9109
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				StateQueryData 
 * Data Direction  			I -> R
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 Category
 * Response Parameter 3	 0
 * Response Parameter 4	 0
 * Response Parameter 5	 ReservedData
 */
long drm_pr_mtp_getlicensestate(DRM_PLAYREADY_MTP_HANDLE handlePr,
									 unsigned char *pStateQueryData,
									 unsigned int lenStateQueryData,
									 PR_DRM_LICENSE_STATE_CATEGORY *pCategory,
									 void *ReservedData);

/**   
 * An application can send WMDRMPD Command to the device
 * This API should be called when MTP receives OpCode = 0x910A
 *
 * @param[in]  	handlePr     			Playready Handle for MTP operations
 * @param[in]  	pRequestArgument     	Contains Request Argument parameters
 * @param[in]  	pRequestData     		Contains data that is specific to the operation being requested
 * @param[in]  	lenRequestData     	length of data that is specific to the operation being requested
 * @param[out]  	pResponseResult     	Contains Reponse Result parameters
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x910A
 * Operation Parameter 1	 Operation Code
 * Operation Parameter 2	 RequestArgument1
 * Operation Parameter 3	 RequestArgument2
 * Operation Parameter 4	 RequestArgument3
 * Operation Parameter 5	 RequestArgument4
 * Data	 				RequestData 
 * Data Direction  			I -> R
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 ResponseResult1
 * Response Parameter 3	 ResponseResult2
 * Response Parameter 4	 ResponseResult3
 * Response Parameter 5	 ResponseResult4
 */
long drm_pr_mtp_sendwmdrmpdcommand(DRM_PLAYREADY_MTP_HANDLE handlePr,
												PR_WMDRMPDRequestData *pRequestArgument,
												unsigned char *pRequestData,
												unsigned int lenRequestData,
												PR_WMDRMPDResponseData *pResponseResult);

/**   
 * An application can send WMDRMPD Request to the device
 * This API should be called when MTP receives OpCode = 0x910B
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in]  pRequestArgument     Contains Request Argument parameters
 * @param[out]  	pMtpData     		start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + Response Data)
 * @param[out]  	plenMtpData     	pointer to MTP Data Length = (length of UsbGenericContainerHeader + length of Response Data)
 * @param[out]  pResponseResult     Contains Reponse Result parameters
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x910B
 * Operation Parameter 1	 Operation Code
 * Operation Parameter 2	 RequestArgument1
 * Operation Parameter 3	 RequestArgument2
 * Operation Parameter 4	 RequestArgument3
 * Operation Parameter 5	 RequestArgument4
 * Data	 				ResponseData 
 * Data Direction  			R -> I
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 ResponseResult1
 * Response Parameter 3	 ResponseResult2
 * Response Parameter 4	 ResponseResult3
 * Response Parameter 5	 ResponseResult4
 */
long drm_pr_mtp_sendwmdrmpdrequest(DRM_PLAYREADY_MTP_HANDLE handlePr,
											 PR_WMDRMPDRequestData *pRequestArgument,
											 unsigned char **pMtpData,
											 unsigned int *plenMtpData,
											 PR_WMDRMPDResponseData *pResponseResult);

/**   
 * An application can send Join Domain Challenge Query
 * This API should be called when MTP receives OpCode = 0x910C
 *
 * @param[in]  pJoinDomainChalQuery     	Contains Join Domain Challenge Query in XML format
 * @param[in]  lenJoinDomainChalQuery    	length of Join Domain Challenge Query in XML format
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x910C
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				JoinDomainChallengeQuery 
 * Data Direction  			I -> R
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_sendjoindomainchallengequery(unsigned char *pJoinDomainChalQuery,
													   unsigned int lenJoinDomainChalQuery);

/**   
 * An application can Get Join Domain Challenge
 * This API should be called when MTP receives OpCode = 0x910D
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[out]	 pMtpData			 start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + Join Domain challenge)
  * @param[out] 	 plenMtpData		 pointer to MTP Data Length = (length of UsbGenericContainerHeader + length of Join Domain challenge)
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   pJoinDomainChal is allocated memory internally which MUST be freed when it is not needed
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x910D
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				JoinDomainChallenge 
 * Data Direction  			Responder to initiator (R -> I)
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_getjoindomainchallenge(DRM_PLAYREADY_MTP_HANDLE handlePr,
											   unsigned char **pMtpData,
											   unsigned int *plenMtpData);

/**   
 * An application can Set Join Domain Response
 * This API should be called when MTP receives OpCode = 0x910E
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in]  pJoinDomainResp     Contains Join Domain Response to be processed by the device
 * @param[in]  lenJoinDomainResp     length of Join Domain Response to be processed by the device
 * @param[out]  pdrResponse     Contains the failure code if any while processing
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x910E
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				JoinDomainResponse 
 * Data Direction  			Initiator to responder (I -> R)
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_setjoindomainresponse(DRM_PLAYREADY_MTP_HANDLE handlePr,
											  unsigned char *pJoinDomainResp,
											  unsigned int lenJoinDomainResp,
											  long *pdrResponse);

/**   
 * An application can send Leave Domain Challenge Query
 * This API should be called when MTP receives OpCode = 0x910F
 *

 * @param[in]  pLeaveDomainChalQuery     Contains Leave Domain Challenge Query in XML format
 * @param[in]  lenLeaveDomainChalQuery     length of Leave Domain Challenge Query in XML format
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x910F
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				LeaveDomainChallengeQuery 
 * Data Direction  			Responder to initiator (R -> I) Mahendra:but it should be I->R.Need to check with Microsoft
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_sendleavedomainchallengequery(unsigned char *pLeaveDomainChalQuery,
														 unsigned int lenLeaveDomainChalQuery);

/**   
 * An application can Get Leave Domain Challenge
 * This API should be called when MTP receives OpCode = 0x9110
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[out]  	pMtpData     		start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + Leave Domain challenge)
 * @param[out]  	plenMtpData     	pointer to MTP Data Length = (length of UsbGenericContainerHeader + length of Leave Domain challenge)

 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   pLeaveDomainChal is allocated memory internally which MUST be freed when it is not needed
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9110
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				LeaveDomainChallenge 
 * Data Direction  			Responder to initiator (R -> I)
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_getleavedomainchallenge(DRM_PLAYREADY_MTP_HANDLE handlePr,
												unsigned char **pMtpData,
												unsigned int *plenMtpData);

/**   
 * An application can Set Leave Domain Response
  * This API should be called when MTP receives OpCode = 0x9111
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in]  pLeaveDomainResp     Contains Leave Domain Response to be processed by the device
 * @param[in]  lenLeaveDomainResp     length of Leave Domain Response to be processed by the device
 * @param[out]  pdrResponse     Contains the failure code if any while processing
 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9111
 * Operation Parameter 1	 None
 * Operation Parameter 2	 None
 * Operation Parameter 3	 None
 * Operation Parameter 4	 None
 * Operation Parameter 5	 None
 * Data	 				LeaveDomainResponse 
 * Data Direction  			Initiator to responder (I -> R)
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_setleavedomainresponse(DRM_PLAYREADY_MTP_HANDLE handlePr,
												unsigned char *pLeaveDomainResp,
												unsigned int lenLeaveDomainResp,
												long *pdrResponse);

/**   
 * An application can Get Domain Certificate
 * This API should be called when MTP receives OpCode = 0x9112
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in]  pRequestData     Contains Domain Certificate Request parameters
 * @param[out]  	pMtpData     		start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + Domain Certificate)
 * @param[out]  	plenMtpData     	pointer to MTP Data Length = (length of UsbGenericContainerHeader + length of Domain Certificate)

 
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure which has to be filled in the response parameter 1 in MTP Data
 * @remarks   pDomainCert is allocated memory internally which MUST be freed after reading the buffer into the MTP Data
 * @see        
 * @since          1.0
 
 * @MTP Desc
 * Operation Code  		0x9112
 * Operation Parameter 1	 RequestFlags
 * Operation Parameter 2	 AccountID bytes 0..3 <or> Index
 * Operation Parameter 3	 AccountID bytes 4..7 <or> None
 * Operation Parameter 4	 AccountID bytes 8..11 <or> None
 * Operation Parameter 5	 AccountID bytes 12..15 <or> None
 * Data	 				DomainCertificate 
 * Data Direction  			Responder to initiator (R -> I)
 * ResponseCode Options	 See Responses.
 * Response Parameter 1	 DRM_RESULT
 * Response Parameter 2	 None
 * Response Parameter 3	 None
 * Response Parameter 4	 None
 * Response Parameter 5	 None
 */
long drm_pr_mtp_getdomaincertificate(DRM_PLAYREADY_MTP_HANDLE handlePr,
									       PR_DomainCertRequestData *pRequestData,
									       unsigned char **pMtpData,
									       unsigned int *plenMtpData);

/**   
 * An application can Get Device Property Description
 * This API should be called when MTP receives OpCode = 0x1014
 *
 * @param[in]  handlePr     Playready Handle for MTP operations
 * @param[in/out]  pDevicePropDesc     Based on pDevicePropDesc->DevicePropCode, pDevicePropDesc->pMtpData is filled with respective property values
 *								   which has to be filled into appropriate MTP structure for DevicePropDesc
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure
 * @remarks   pDevicePropDesc->pMtpData is allocated memory internally which MUST be freed when it is not needed
 * @see        
 * @since          1.0
 * @MTP Desc(Example for SecureTime)
 *  Field	 				Size (bytes)	 		Value
 * Device Property Code	 	2	 			0xD101
 * Datatype	 				2	 			0x4004
 * Get/Set 					1	 			0x00
 * Default Value	 			4			       0x00000000 (Null Array)
 * Current Value	 			DTS 			Array containing the Secure Time XML document
 * Form Flag	 				1	 			0x00
 */

long drm_pr_mtp_getdevicepropdesc(DRM_PLAYREADY_MTP_HANDLE handlePr,
										  PR_DevicePropDesc *pDevicePropDesc);

/**   
 * An application can release PlayReady handle for MTP operations 
 * This API MUST be called when MTP want to close MTP session.
 * This API MUST be called only once for one MTP session 
 *
 * @param[in/out]  handlePr     Playready Handle for MTP operations
 * @return  This function returns PR_MTP_SUCCESS on success or other values on failure
 * @remarks   
 * @see 		drm_pr_mtp_init       
 * @since          1.0
 */
long drm_pr_mtp_deinit(DRM_PLAYREADY_MTP_HANDLE *handlePr);

#ifdef __cplusplus
}
#endif
#endif/*__DRM_PR_MTP_H__*/
