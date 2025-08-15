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

#ifndef __DRM_PR_MTP_TYPES_H__
#define __DRM_PR_MTP_TYPES_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stddef.h>

#define PR_MAX_LENGTH_VENDOR_EXTENSION_DESC 256

#define PR_MTP_S_BASECODE                          0xC000
#define PR_MTP_E_BASECODE                          0xC000
#define PR_MTP_E_PK_BASECODE                       0xA000

/* PlayReady Handle for MTP operation */
typedef void *DRM_PLAYREADY_MTP_HANDLE;

typedef struct {
	/* DRM_APP_CONTEXT sepcific Data */
	void *pAppContext;

	/* DRM PlayReady Revocation Buffer */
	unsigned char *RevocationBuffer;

} DRM_PR_MTP_HANDLE;

/* ============================================================
**
** Standard Success values
**
** ============================================================
*/

#define PR_MTP_SUCCESS                             (0x00000000L)
#define PR_MTP_S_FALSE                             (0x00000001L)
#define PR_MTP_S_MORE_DATA                         (0x00000002L)

/*
 * MessageId: PR_MTP_E_OUTOFMEMORY
 *
 * MessageText:
 *
 * Insufficient resources exist to complete the request.
 *
 */
#define PR_MTP_E_OUTOFMEMORY                (0x80000002L)

/*
 * MessageId: PR_MTP_E_NOTIMPL
 *
 * MessageText:
 *
 * The requested operation is not implemented.
 *
 */
#define PR_MTP_E_NOTIMPL                    (0x80004001L)

/*
 * MessageId: PR_MTP_E_FAIL
 *
 * MessageText:
 *
 * The requested operation failed.
 *
 */
#define PR_MTP_E_FAIL                       (0x80004005L)

/* ============================================================
**
** Error messages shared with Win32 (0x8007xxxx)
**
** ============================================================
*/

/*
 * MessageId: PR_MTP_E_WIN32_FILE_NOT_FOUND
 *
 * MessageText:
 *
 * The system cannot find the file specified.
 *
 */
#define PR_MTP_E_WIN32_FILE_NOT_FOUND       (0x80070002L)

/*
 * MessageId: PR_MTP_E_WIN32_NO_MORE_FILES
 *
 * MessageText:
 *
 * There are no more files.
 *
 */
#define PR_MTP_E_WIN32_NO_MORE_FILES        (0x80070012L)

/*
 * MessageId: PR_MTP_E_INVALIDARG
 *
 * MessageText:
 *
 * The parameter is incorrect.
 *
 */
#define PR_MTP_E_INVALIDARG                 (0x80070057L)

/*
 * MessageId: PR_MTP_E_BUFFERTOOSMALL
 *
 * MessageText:
 *
 * The data area passed to a function is too small.
 *
 */
#define PR_MTP_E_BUFFERTOOSMALL             (0x8007007AL)

/*
 * MessageId: PR_MTP_E_NOMORE
 *
 * MessageText:
 *
 * No more data is available.
 *
 */
#define PR_MTP_E_NOMORE                     (0x80070103L)

/*
 * MessageId: PR_MTP_E_ARITHMETIC_OVERFLOW
 *
 * MessageText:
 *
 * Arithmetic result exceeded maximum value.
 *
 */
#define PR_MTP_E_ARITHMETIC_OVERFLOW        (0x80070216L)

/*
 * MessageId: PR_MTP_E_INVALID_COMMAND_LINE
 *
 * MessageText:
 *
 * Invalid command line argument.
 *
 */
#define PR_MTP_E_INVALID_COMMAND_LINE       (0x80070667L)

/* ============================================================
**
** Error messages shared with COM Storage (mostly file errors)
** (0x8003xxxx)
**
** ============================================================
*/

/*
 * MessageId: PR_MTP_E_FILENOTFOUND
 *
 * MessageText:
 *
 * A requested file could not be found.
 *
 */
#define PR_MTP_E_FILENOTFOUND               (0x80030002L)

/*
 * MessageId: PR_MTP_E_FILEOPEN
 *
 * MessageText:
 *
 * A request failed due to a file being open.
 *
 */
#define PR_MTP_E_FILEOPEN                   (0x8003006EL)

/* ============================================================
**
** NetShow Errors from NsError.h (0xc00Dxxxx)
**
** ============================================================
*/

/*
 * MessageId: PR_MTP_E_PARAMETERS_MISMATCHED
 *
 * MessageText:
 *
 * A problem has occurred in the Digital Rights Management component.
 *
 */
#define PR_MTP_E_PARAMETERS_MISMATCHED      (0xC00D272FL)

/*
 * MessageId: PR_MTP_E_FAILED_TO_STORE_LICENSE
 *
 * MessageText:
 *
 * License storage is not working.
 *
 */
#define PR_MTP_E_FAILED_TO_STORE_LICENSE    (0xC00D2712L)

/*
 * MessageId: PR_MTP_E_NOT_ALL_STORED
 *
 * MessageText:
 *
 * Some of the licenses could not be stored.
 *
 */
#define PR_MTP_E_NOT_ALL_STORED             (0xC00D275FL)

/* ============================================================
**
** Vista crypto errors, 0x80040e80-0x80040e8f.
**
** ============================================================
*/

/*
 * MessageId: PR_MTP_E_VERIFICATION_FAILURE
 *
 * MessageText:
 *
 * Validation of a Longhorn certificate failed.
 *
 */
#define PR_MTP_E_VERIFICATION_FAILURE       (0x80040E80L)

/*
 * MessageId: PR_MTP_E_RSA_SIGNATURE_ERROR
 *
 * MessageText:
 *
 * Error in RSA(PSS) signature.
 *
 */
#define PR_MTP_E_RSA_SIGNATURE_ERROR        (0x80040E82L)

/*
 * MessageId: PR_MTP_E_BAD_RSA_EXPONENT
 *
 * MessageText:
 *
 * An incorrect RSA exponent was supplied for a public key.
 *
 */
#define PR_MTP_E_BAD_RSA_EXPONENT           (0x80040E86L)

/*
 * MessageId: PR_MTP_E_P256_CONVERSION_FAILURE
 *
 * MessageText:
 *
 * An error occurred while converting between P256 types.
 *
 */
#define PR_MTP_E_P256_CONVERSION_FAILURE    (0x80040E87L)

/*
 * MessageId: PR_MTP_E_P256_PKCRYPTO_FAILURE
 *
 * MessageText:
 *
 * An error occurred in an asymmetric P256 cryptographic operation.
 *
 */
#define PR_MTP_E_P256_PKCRYPTO_FAILURE      (0x80040E88L)

/*
 * MessageId: PR_MTP_E_P256_PLAINTEXT_MAPPING_FAILURE
 *
 * MessageText:
 *
 * An error occurred while attempting to map a plaintext array to a EC Point: There is no conversion for this byte array to a EC Point.
 *
 */
#define PR_MTP_E_P256_PLAINTEXT_MAPPING_FAILURE (0x80040E89L)

/*
 * MessageId: PR_MTP_E_P256_INVALID_SIGNATURE
 *
 * MessageText:
 *
 * The ECDSA signature to be verified was not a valid signature format.
 *
 */
#define PR_MTP_E_P256_INVALID_SIGNATURE     (0x80040E8AL)

/*
 * MessageId: PR_MTP_E_P256_ECDSA_VERIFICATION_ERROR
 *
 * MessageText:
 *
 * The ECDSA verification algorithm encountered an unknown error.
 *
 */
#define PR_MTP_E_P256_ECDSA_VERIFICATION_ERROR (0x80040E8BL)

/*
 * MessageId: PR_MTP_E_P256_ECDSA_SIGNING_ERROR
 *
 * MessageText:
 *
 * The ECDSA signature algorithm encountered an unknown error.
 *
 */
#define PR_MTP_E_P256_ECDSA_SIGNING_ERROR   (0x80040E8CL)

/*
 * MessageId: PR_MTP_E_P256_HMAC_KEYGEN_FAILURE
 *
 * MessageText:
 *
 * Could not generate a valid HMAC key under constraint where CK || HMACK is a valid x coord on the EC (P256).
 *
 */
#define PR_MTP_E_P256_HMAC_KEYGEN_FAILURE   (0x80040E8DL)

/* ============================================================
**
** IContentHeader errors: error codes from PR_MTP_E_CH_BASECODE+0
** to PR_MTP_E_CH_BASECODE+0xFF, 0x80041100-0x800411ff.
**
** ============================================================
*/

#define PR_MTP_E_CH_BASECODE                (0x80041100L)

/*
 * MessageId: PR_MTP_E_CH_VERSION_MISSING
 *
 * MessageText:
 *
 * Missing content header version.
 *
 */
#define PR_MTP_E_CH_VERSION_MISSING         (0x80041103L)

/*
 * MessageId: PR_MTP_E_CH_KID_MISSING
 *
 * MessageText:
 *
 * Missing KID attribute in content header.
 *
 */
#define PR_MTP_E_CH_KID_MISSING             (0x80041104L)

/*
 * MessageId: PR_MTP_E_CH_LAINFO_MISSING
 *
 * MessageText:
 *
 * Missing LAINFO attribute in content header.
 *
 */
#define PR_MTP_E_CH_LAINFO_MISSING          (0x80041105L)

/*
 * MessageId: PR_MTP_E_CH_CHECKSUM_MISSING
 *
 * MessageText:
 *
 * Missing content header checksum.
 *
 */
#define PR_MTP_E_CH_CHECKSUM_MISSING        (0x80041106L)

/*
 * MessageId: PR_MTP_E_CH_ATTR_MISSING
 *
 * MessageText:
 *
 * Missing content header attribute.
 *
 */
#define PR_MTP_E_CH_ATTR_MISSING            (0x80041107L)

/*
 * MessageId: PR_MTP_E_CH_INVALID_HEADER
 *
 * MessageText:
 *
 * Invalid content header.
 *
 */
#define PR_MTP_E_CH_INVALID_HEADER          (0x80041108L)

/*
 * MessageId: PR_MTP_E_CH_INVALID_CHECKSUM
 *
 * MessageText:
 *
 * Invalid checksum in the header.
 *
 */
#define PR_MTP_E_CH_INVALID_CHECKSUM        (0x80041109L)

/*
 * MessageId: PR_MTP_E_CH_UNABLE_TO_VERIFY
 *
 * MessageText:
 *
 * Unable to verify signature of content header.
 *
 */
#define PR_MTP_E_CH_UNABLE_TO_VERIFY        (0x8004110AL)

/*
 * MessageId: PR_MTP_E_CH_UNSUPPORTED_VERSION
 *
 * MessageText:
 *
 * Unsupported content header version.
 *
 */
#define PR_MTP_E_CH_UNSUPPORTED_VERSION     (0x8004110BL)

/*
 * MessageId: PR_MTP_E_CH_UNSUPPORTED_HASH_ALGORITHM
 *
 * MessageText:
 *
 * Unsupported hash algorithm.
 *
 */
#define PR_MTP_E_CH_UNSUPPORTED_HASH_ALGORITHM (0x8004110CL)

/*
 * MessageId: PR_MTP_E_CH_UNSUPPORTED_SIGN_ALGORITHM
 *
 * MessageText:
 *
 * Unsupported signature algorithm.
 *
 */
#define PR_MTP_E_CH_UNSUPPORTED_SIGN_ALGORITHM (0x8004110DL)

/*
 * MessageId: PR_MTP_E_CH_BAD_KEY
 *
 * MessageText:
 *
 * Invalid key.
 *
 */
#define PR_MTP_E_CH_BAD_KEY                 (0x8004110EL)

/*
 * MessageId: PR_MTP_E_CH_INCOMPATIBLE_HEADER_TYPE
 *
 * MessageText:
 *
 * Incompatible content header type.
 *
 */
#define PR_MTP_E_CH_INCOMPATIBLE_HEADER_TYPE (0x8004110FL)

/*
 * MessageId: PR_MTP_E_HEADER_ALREADY_SET
 *
 * MessageText:
 *
 * Content header type is already set. Reinitialize is required.
 *
 */
#define PR_MTP_E_HEADER_ALREADY_SET         (0x80041110L)

/*
 * MessageId: PR_MTP_E_CH_NOT_SIGNED
 *
 * MessageText:
 *
 * The header was not signed.
 *
 */
#define PR_MTP_E_CH_NOT_SIGNED              (0x80041113L)

/*
 * MessageId: PR_MTP_E_CH_UNKNOWN_ERROR
 *
 * MessageText:
 *
 * Unknown Error.
 *
 */
#define PR_MTP_E_CH_UNKNOWN_ERROR           (0x80041116L)

/* ============================================================
**
** License parsing results: error codes from 0x80041200-0x800412ff.
**
** ============================================================
*/

#define PR_MTP_LIC_BASECODE           (0x80041200L)

/*
 * MessageId: PR_MTP_LIC_INIT_FAILURE
 *
 * MessageText:
 *
 *	PR_MTP_LIC_INIT_FAILURE
 *
 */
#define PR_MTP_LIC_INIT_FAILURE                 (0x80041201L)

/*
 * MessageId: PR_MTP_LIC_LICENSE_NOTSET
 *
 * MessageText:
 *
 *	PR_MTP_LIC_LICENSE_NOTSET
 *
 */
#define PR_MTP_LIC_LICENSE_NOTSET               (0x80041202L)

/*
 * MessageId: PR_MTP_LIC_PARAM_NOT_OPTIONAL
 *
 * MessageText:
 *
 *	PR_MTP_LIC_PARAM_NOT_OPTIONAL
 *
 */
#define PR_MTP_LIC_PARAM_NOT_OPTIONAL           (0x80041203L)

/*
 * MessageId: PR_MTP_LIC_MEMORY_ALLOCATION_ERROR
 *
 * MessageText:
 *
 *  PR_MTP_LIC_MEMORY_ALLOCATION_ERROR
 *
 */
#define PR_MTP_LIC_MEMORY_ALLOCATION_ERROR      (0x80041204L)

/*
 * MessageId: PR_MTP_LIC_INVALID_LICENSE
 *
 * MessageText:
 *
 *  PR_MTP_LIC_INVALID_LICENSE
 *
 */
#define PR_MTP_LIC_INVALID_LICENSE              (0x80041205L)

/*
 * MessageId: PR_MTP_LIC_FIELD_MISSING
 *
 * MessageText:
 *
 *  PR_MTP_LIC_FIELD_MISSING
 *
 */
#define PR_MTP_LIC_FIELD_MISSING                (0x80041206L)

/*
 * MessageId: PR_MTP_LIC_UNSUPPORTED_VALUE
 *
 * MessageText:
 *
 *  PR_MTP_LIC_UNSUPPORTED_VALUE
 *
 */
#define PR_MTP_LIC_UNSUPPORTED_VALUE            (0x80041207L)

/*
 * MessageId: PR_MTP_LIC_UNKNOWN_ERROR
 *
 * MessageText:
 *
 *  PR_MTP_LIC_UNKNOWN_ERROR
 *
 */
#define PR_MTP_LIC_UNKNOWN_ERROR                (0x80041208L)

/*
 * MessageId: PR_MTP_LIC_INVALID_REVLIST
 *
 * MessageText:
 *
 *  PR_MTP_LIC_INVALID_REVLIST
 *
 */
#define PR_MTP_LIC_INVALID_REVLIST              (0x80041209L)

/*
 * MessageId: PR_MTP_LIC_EXPIRED_CERT
 *
 * MessageText:
 *
 *  PR_MTP_LIC_EXPIRED_CERT
 *
 */
#define PR_MTP_LIC_EXPIRED_CERT                 (0x8004120AL)

/* ============================================================
**
** Expression evaluator results: error codes from 0x80041400-0x800414ff.
**
** ============================================================
*/

#define PR_MTP_CPRMEXP_BASECODE       (0x80041400L)

/*
 * MessageId: PR_MTP_CPRMEXP_NOERROR
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_NOERROR
 *
 */
#define PR_MTP_CPRMEXP_NOERROR                  (0x00041400L)

/*
 * MessageId: PR_MTP_CPRMEXP_PARAM_NOT_OPTIONAL
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_PARAM_NOT_OPTIONAL
 *
 */
#define PR_MTP_CPRMEXP_PARAM_NOT_OPTIONAL       (0x80041401L)

/*
 * MessageId: PR_MTP_CPRMEXP_MEMORY_ALLOCATION_ERROR
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_MEMORY_ALLOCATION_ERROR
 *
 */
#define PR_MTP_CPRMEXP_MEMORY_ALLOCATION_ERROR  (0x80041402L)

/*
 * MessageId: PR_MTP_CPRMEXP_NO_OPERANDS_IN_EXPRESSION
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_NO_OPERANDS_IN_EXPRESSION
 *
 */
#define PR_MTP_CPRMEXP_NO_OPERANDS_IN_EXPRESSION (0x80041403L)

/*
 * MessageId: PR_MTP_CPRMEXP_INVALID_TOKEN
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_INVALID_TOKEN
 *
 */
#define PR_MTP_CPRMEXP_INVALID_TOKEN            (0x80041404L)

/*
 * MessageId: PR_MTP_CPRMEXP_INVALID_CONSTANT
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_INVALID_CONSTANT
 *
 */
#define PR_MTP_CPRMEXP_INVALID_CONSTANT         (0x80041405L)

/*
 * MessageId: PR_MTP_CPRMEXP_INVALID_VARIABLE
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_INVALID_VARIABLE
 *
 */
#define PR_MTP_CPRMEXP_INVALID_VARIABLE         (0x80041406L)

/*
 * MessageId: PR_MTP_CPRMEXP_INVALID_FUNCTION
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_INVALID_FUNCTION
 *
 */
#define PR_MTP_CPRMEXP_INVALID_FUNCTION         (0x80041407L)

/*
 * MessageId: PR_MTP_CPRMEXP_INVALID_ARGUMENT
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_INVALID_ARGUMENT
 *
 */
#define PR_MTP_CPRMEXP_INVALID_ARGUMENT         (0x80041408L)

/*
 * MessageId: PR_MTP_CPRMEXP_INVALID_CONTEXT
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_INVALID_CONTEXT
 *
 */
#define PR_MTP_CPRMEXP_INVALID_CONTEXT          (0x80041409L)

/*
 * MessageId: PR_MTP_CPRMEXP_ENDOFBUFFER
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_ENDOFBUFFER
 *
 */
#define PR_MTP_CPRMEXP_ENDOFBUFFER              (0x8004140AL)

/*
 * MessageId: PR_MTP_CPRMEXP_MISSING_OPERAND
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_MISSING_OPERAND
 *
 */
#define PR_MTP_CPRMEXP_MISSING_OPERAND          (0x8004140BL)

/*
 * MessageId: PR_MTP_CPRMEXP_OVERFLOW
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_OVERFLOW
 *
 */
#define PR_MTP_CPRMEXP_OVERFLOW                 (0x8004140CL)

/*
 * MessageId: PR_MTP_CPRMEXP_UNDERFLOW
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_UNDERFLOW
 *
 */
#define PR_MTP_CPRMEXP_UNDERFLOW                (0x8004140DL)

/*
 * MessageId: PR_MTP_CPRMEXP_INCORRECT_NUM_ARGS
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_INCORRECT_NUM_ARGS
 *
 */
#define PR_MTP_CPRMEXP_INCORRECT_NUM_ARGS       (0x8004140EL)

/*
 * MessageId: PR_MTP_CPRMEXP_VARIABLE_EXPECTED
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_VARIABLE_EXPECTED
 *
 */
#define PR_MTP_CPRMEXP_VARIABLE_EXPECTED        (0x8004140FL)

/*
 * MessageId: PR_MTP_CPRMEXP_RETRIEVAL_FAILURE
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_RETRIEVAL_FAILURE
 *
 */
#define PR_MTP_CPRMEXP_RETRIEVAL_FAILURE        (0x80041410L)

/*
 * MessageId: PR_MTP_CPRMEXP_UPDATE_FAILURE
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_UPDATE_FAILURE
 *
 */
#define PR_MTP_CPRMEXP_UPDATE_FAILURE           (0x80041411L)

/*
 * MessageId: PR_MTP_CPRMEXP_STRING_UNTERMINATED
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_STRING_UNTERMINATED
 *
 */
#define PR_MTP_CPRMEXP_STRING_UNTERMINATED      (0x80041412L)

/*
 * MessageId: PR_MTP_CPRMEXP_UPDATE_UNSUPPORTED
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_UPDATE_UNSUPPORTED
 *
 */
#define PR_MTP_CPRMEXP_UPDATE_UNSUPPORTED       (0x80041413L)

/*
 * MessageId: PR_MTP_CPRMEXP_ISOLATED_OPERAND_OR_OPERATOR
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_ISOLATED_OPERAND_OR_OPERATOR
 *
 */
#define PR_MTP_CPRMEXP_ISOLATED_OPERAND_OR_OPERATOR (0x80041414L)

/*
 * MessageId: PR_MTP_CPRMEXP_UNMATCHED
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_UNMATCHED
 *
 */
#define PR_MTP_CPRMEXP_UNMATCHED                (0x80041415L)

/*
 * MessageId: PR_MTP_CPRMEXP_WRONG_TYPE_OPERAND
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_WRONG_TYPE_OPERAND
 *
 */
#define PR_MTP_CPRMEXP_WRONG_TYPE_OPERAND       (0x80041416L)

/*
 * MessageId: PR_MTP_CPRMEXP_TOO_MANY_OPERANDS
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_TOO_MANY_OPERANDS
 *
 */
#define PR_MTP_CPRMEXP_TOO_MANY_OPERANDS        (0x80041417L)

/*
 * MessageId: PR_MTP_CPRMEXP_UNKNOWN_PARSE_ERROR
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_UNKNOWN_PARSE_ERROR
 *
 */
#define PR_MTP_CPRMEXP_UNKNOWN_PARSE_ERROR      (0x80041418L)

/*
 * MessageId: PR_MTP_CPRMEXP_UNSUPPORTED_FUNCTION
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_UNSUPPORTED_FUNCTION
 *
 */
#define PR_MTP_CPRMEXP_UNSUPPORTED_FUNCTION     (0x80041419L)

/*
 * MessageId: PR_MTP_CPRMEXP_CLOCK_REQUIRED
 *
 * MessageText:
 *
 *  PR_MTP_CPRMEXP_CLOCK_REQUIRED
 *
 */
#define PR_MTP_CPRMEXP_CLOCK_REQUIRED           (0x8004141AL)

/* ============================================================
**
** Legacy errors: error codes from 0x80048000-0x800480ff.
**
** ============================================================
*/

#define PR_MTP_E_LEGACY_BASECODE                (0x80048000L)

/*
 * MessageId: PR_MTP_E_LIC_KEY_DECODE_FAILURE
 *
 * MessageText:
 *
 * Key decode failure.
 *
 */
#define PR_MTP_E_LIC_KEY_DECODE_FAILURE     (0x80048007L)

/*
 * MessageId: PR_MTP_E_LIC_SIGNATURE_FAILURE
 *
 * MessageText:
 *
 * License signature failure.
 *
 */
#define PR_MTP_E_LIC_SIGNATURE_FAILURE      (0x80048008L)

/*
 * MessageId: PR_MTP_E_LIC_KEY_AND_CERT_MISMATCH
 *
 * MessageText:
 *
 * Key and cert mismatch.
 *
 */
#define PR_MTP_E_LIC_KEY_AND_CERT_MISMATCH  (0x80048013L)

/*
 * MessageId: PR_MTP_E_KEY_MISMATCH
 *
 * MessageText:
 *
 * A public/private keypair is mismatched.
 *
 */
#define PR_MTP_E_KEY_MISMATCH               (0x80048014L)

/*
 * MessageId: PR_MTP_E_INVALID_SIGNATURE
 *
 * MessageText:
 *
 * License signature failure.
 *
 */
#define PR_MTP_E_INVALID_SIGNATURE          (0x800480CFL)

/*
 * MessageId: PR_MTP_E_SYNC_ENTRYNOTFOUND
 *
 * MessageText:
 *
 * An entry was not found in the sync store.
 *
 */
#define PR_MTP_E_SYNC_ENTRYNOTFOUND         (0x800480D0L)

/*
 * MessageId: PR_MTP_E_STACKTOOSMALL
 *
 * MessageText:
 *
 * The stack supplied to the DRM API was too small.
 *
 */
#define PR_MTP_E_STACKTOOSMALL              (0x800480D1L)

/*
 * MessageId: PR_MTP_E_CIPHER_NOTINITIALIZED
 *
 * MessageText:
 *
 * The DRM Cipher routines were not correctly initialized before calling encryption/decryption routines.
 *
 */
#define PR_MTP_E_CIPHER_NOTINITIALIZED      (0x800480D2L)

/*
 * MessageId: PR_MTP_E_DECRYPT_NOTINITIALIZED
 *
 * MessageText:
 *
 * The DRM decrypt routines were not correctly initialized before trying to decrypt data.
 *
 */
#define PR_MTP_E_DECRYPT_NOTINITIALIZED     (0x800480D3L)

/*
 * MessageId: PR_MTP_E_SECURESTORE_LOCKNOTOBTAINED
 *
 * MessageText:
 *
 * Before reading or writing data to securestore in raw mode, first the lock must be obtained using PR_MTP_SST_OpenData.
 *
 */
#define PR_MTP_E_SECURESTORE_LOCKNOTOBTAINED (0x800480D4L)

/*
 * MessageId: PR_MTP_E_PKCRYPTO_FAILURE
 *
 * MessageText:
 *
 * An error occurred in an asymmetric cryptographic operation.
 *
 */
#define PR_MTP_E_PKCRYPTO_FAILURE           (0x800480D5L)

/*
 * MessageId: PR_MTP_E_INVALID_DSTSLOTSIZE
 *
 * MessageText:
 *
 * Invalid DST slot size is specified.
 *
 */
#define PR_MTP_E_INVALID_DSTSLOTSIZE        (0x800480D6L)

/* ============================================================
**
** DRM utility results: error codes from 0x80049000-0x800490ff.
**
** ============================================================
*/

#define PR_MTP_DRMUTIL_BASECODE       (0x80049000L)

/*
 * MessageId: PR_MTP_DRMUTIL_UNSUPPORTED_VERSION
 *
 * MessageText:
 *
 *  PR_MTP_DRMUTIL_UNSUPPORTED_VERSION
 *
 */
#define PR_MTP_DRMUTIL_UNSUPPORTED_VERSION      (0x80049005L)

/*
 * MessageId: PR_MTP_DRMUTIL_EXPIRED_CERT
 *
 * MessageText:
 *
 *  PR_MTP_DRMUTIL_EXPIRED_CERT
 *
 */
#define PR_MTP_DRMUTIL_EXPIRED_CERT             (0x80049006L)

/*
 * MessageId: PR_MTP_DRMUTIL_INVALID_CERT
 *
 * MessageText:
 *
 *  PR_MTP_DRMUTIL_INVALID_CERT
 *
 */
#define PR_MTP_DRMUTIL_INVALID_CERT             (0x80049007L)

/* ============================================================
**
** PK specific errors (from 0x8004a000 to 0x8004bfff)
**
** ============================================================
*/

/*
 * MessageId: PR_MTP_E_DEVICE_NOT_REGISTERED
 *
 * MessageText:
 *
 * The DEVICEID does not exist in the device store
 *
 */
#define PR_MTP_E_DEVICE_NOT_REGISTERED      (0x8004A000L)

/*
 * MessageId: PR_MTP_E_TOO_MANY_INCLUSION_GUIDS
 *
 * MessageText:
 *
 * The license contained more than DRM_MAX_INCLUSION_GUIDS entries in its inclusion list
 *
 */
#define PR_MTP_E_TOO_MANY_INCLUSION_GUIDS   (0x8004A001L)

/*
 * MessageId: PR_MTP_E_REVOCATION_GUID_NOT_RECOGNIZED
 *
 * MessageText:
 *
 * The revocation list type GUID was not recognized
 *
 */
#define PR_MTP_E_REVOCATION_GUID_NOT_RECOGNIZED (0x8004A002L)

/*
 * MessageId: PR_MTP_E_LIC_CHAIN_TOO_DEEP
 *
 * MessageText:
 *
 * The license chained deeper than this implementation can handle
 *
 */
#define PR_MTP_E_LIC_CHAIN_TOO_DEEP         (0x8004A003L)

/*
 * MessageId: PR_MTP_E_DEVICE_SECURITY_LEVEL_TOO_LOW
 *
 * MessageText:
 *
 * The security level of the remote device is too low to receive the license
 *
 */
#define PR_MTP_E_DEVICE_SECURITY_LEVEL_TOO_LOW (0x8004A004L)

/*
 * MessageId: PR_MTP_E_DST_BLOCK_CACHE_CORRUPT
 *
 * MessageText:
 *
 * The block header cache returned invalid data
 *
 */
#define PR_MTP_E_DST_BLOCK_CACHE_CORRUPT    (0x8004A005L)

/*
 * MessageId: PR_MTP_E_CONTRACT_FAILED
 *
 * MessageText:
 *
 * The error code returned by the API is not present in the contract
 *
 */
#define PR_MTP_E_CONTRACT_FAILED            (0x8004A006L)

/*
 * MessageId: PR_MTP_E_DST_BLOCK_CACHE_MISS
 *
 * MessageText:
 *
 * The block header cache didn't contain the requested block header
 *
 */
#define PR_MTP_E_DST_BLOCK_CACHE_MISS       (0x8004A007L)

/*
 * MessageId: PR_MTP_E_INVALID_METERRESPONSE_SIGNATURE
 *
 * MessageText:
 *
 * Invalid signature in meter response
 *
 */
#define PR_MTP_E_INVALID_METERRESPONSE_SIGNATURE (0x8004A013L)

/*
 * MessageId: PR_MTP_E_INVALID_LICENSE_REVOCATION_LIST_SIGNATURE
 *
 * MessageText:
 *
 * Invalid signature in license revocation list.
 *
 */
#define PR_MTP_E_INVALID_LICENSE_REVOCATION_LIST_SIGNATURE (0x8004A014L)

/*
 * MessageId: PR_MTP_E_INVALID_METERCERT_SIGNATURE
 *
 * MessageText:
 *
 * Invalid signature in metering certificate
 *
 */
#define PR_MTP_E_INVALID_METERCERT_SIGNATURE (0x8004A015L)

/*
 * MessageId: PR_MTP_E_METERSTORE_DATA_NOT_FOUND
 *
 * MessageText:
 *
 * Metering data slot not found due to bad data in response file
 *
 */
#define PR_MTP_E_METERSTORE_DATA_NOT_FOUND  (0x8004A016L)

/*
 * MessageId: PR_MTP_E_NO_LICENSES_TO_SYNC
 *
 * MessageText:
 *
 * No more licenses to sync
 *
 */
#define PR_MTP_E_NO_LICENSES_TO_SYNC        (0x8004A017L)

/*
 * MessageId: PR_MTP_E_INVALID_REVOCATION_LIST
 *
 * MessageText:
 *
 * The revocation list version does not match the current revocation version
 *
 */
#define PR_MTP_E_INVALID_REVOCATION_LIST    (0x8004A018L)

/*
 * MessageId: PR_MTP_E_ENVELOPE_CORRUPT
 *
 * MessageText:
 *
 * The envelope archive or file is corrupt
 *
 */
#define PR_MTP_E_ENVELOPE_CORRUPT           (0x8004A019L)

/*
 * MessageId: PR_MTP_E_ENVELOPE_FILE_NOT_COMPATIBLE
 *
 * MessageText:
 *
 * The envelope file is not compatible with this version of the porting kit
 *
 */
#define PR_MTP_E_ENVELOPE_FILE_NOT_COMPATIBLE (0x8004A01AL)

/*
 * MessageId: PR_MTP_E_EXTENDED_RESTRICTION_NOT_UNDERSTOOD
 *
 * MessageText:
 *
 * An extensible restriction was not understood by the app, and is mark as being required
 *
 */
#define PR_MTP_E_EXTENDED_RESTRICTION_NOT_UNDERSTOOD (0x8004A01BL)

/*
 * MessageId: PR_MTP_E_INVALID_SLK
 *
 * MessageText:
 *
 * An ILA SLK (symmetric session key) was found, but did not contain valid data
 *
 */
#define PR_MTP_E_INVALID_SLK                (0x8004A01CL)

/* ============================================================
**
** Drm Core errors (from 0x8004c000 to 0x8004dfff)
**
** ============================================================
*/

/*
 * MessageId: PR_MTP_E_DEVICENOTINIT
 *
 * MessageText:
 *
 * This device has not been initialized against a DRM init service
 *
 */
#define PR_MTP_E_DEVICENOTINIT              (0x8004C001L)

/*
 * MessageId: PR_MTP_E_DRMNOTINIT
 *
 * MessageText:
 *
 * The app has not call DRM_Init properly
 *
 */
#define PR_MTP_E_DRMNOTINIT                 (0x8004C002L)

/*
 * MessageId: PR_MTP_E_INVALIDRIGHT
 *
 * MessageText:
 *
 * A right in the license in invalid
 *
 */
#define PR_MTP_E_INVALIDRIGHT               (0x8004C003L)

/*
 * MessageId: PR_MTP_E_INCOMPATABLELICENSESIZE
 *
 * MessageText:
 *
 * The size of the license is incompatable. DRM doesn't understand this license
 *
 */
#define PR_MTP_E_INCOMPATABLELICENSESIZE    (0x8004C004L)

/*
 * MessageId: PR_MTP_E_INVALIDLICENSEFLAGS
 *
 * MessageText:
 *
 * The flags in the license are invalid. DRM either doesn't understand them or they are conflicting
 *
 */
#define PR_MTP_E_INVALIDLICENSEFLAGS        (0x8004C005L)

/*
 * MessageId: PR_MTP_E_INVALIDLICENSE
 *
 * MessageText:
 *
 * The license is invalid
 *
 */
#define PR_MTP_E_INVALIDLICENSE             (0x8004C006L)

/*
 * MessageId: PR_MTP_E_CONDITIONFAIL
 *
 * MessageText:
 *
 * A condition in the license failed to pass
 *
 */
#define PR_MTP_E_CONDITIONFAIL              (0x8004C007L)

/*
 * MessageId: PR_MTP_E_CONDITIONNOTSUPPORTED
 *
 * MessageText:
 *
 * A condition in the license is not supported by this verison of DRM
 *
 */
#define PR_MTP_E_CONDITIONNOTSUPPORTED      (0x8004C008L)

/*
 * MessageId: PR_MTP_E_LICENSEEXPIRED
 *
 * MessageText:
 *
 * The license has expired either by depleting a play count or via an end time.
 *
 */
#define PR_MTP_E_LICENSEEXPIRED             (0x8004C009L)

/*
 * MessageId: PR_MTP_E_LICENSENOTYETVALID
 *
 * MessageText:
 *
 * The license start time had not come to pass yet.
 *
 */
#define PR_MTP_E_LICENSENOTYETVALID         (0x8004C00AL)

/*
 * MessageId: PR_MTP_E_RIGHTSNOTAVAILABLE
 *
 * MessageText:
 *
 * The rights the app has requested are not available in the license
 *
 */
#define PR_MTP_E_RIGHTSNOTAVAILABLE         (0x8004C00BL)

/*
 * MessageId: PR_MTP_E_LICENSEMISMATCH
 *
 * MessageText:
 *
 * The license content id/ sku id doesn't match that requested by the app
 *
 */
#define PR_MTP_E_LICENSEMISMATCH            (0x8004C00CL)

/*
 * MessageId: PR_MTP_E_WRONGTOKENTYPE
 *
 * MessageText:
 *
 * The token parameter was of an incompatible type.
 *
 */
#define PR_MTP_E_WRONGTOKENTYPE             (0x8004C00DL)

/*
 * MessageId: PR_MTP_E_NORIGHTSREQUESTED
 *
 * MessageText:
 *
 * The app has not requested any rights before trying to bind
 *
 */
#define PR_MTP_E_NORIGHTSREQUESTED          (0x8004C00EL)

/*
 * MessageId: PR_MTP_E_LICENSENOTBOUND
 *
 * MessageText:
 *
 * A license has not been bound to. Decrypt can not happen without a successful bind call
 *
 */
#define PR_MTP_E_LICENSENOTBOUND            (0x8004C00FL)

/*
 * MessageId: PR_MTP_E_HASHMISMATCH
 *
 * MessageText:
 *
 * A Keyed Hash check failed.
 *
 */
#define PR_MTP_E_HASHMISMATCH               (0x8004C010L)

/*
 * MessageId: PR_MTP_E_INVALIDTIME
 *
 * MessageText:
 *
 * A time structure is invalid
 *
 */
#define PR_MTP_E_INVALIDTIME                (0x8004C011L)

/*
 * MessageId: PR_MTP_E_LICENSESTORENOTFOUND
 *
 * MessageText:
 *
 * The external license store was not found
 *
 */
#define PR_MTP_E_LICENSESTORENOTFOUND       (0x8004C012L)

/*
 * MessageId: PR_MTP_E_LICENSENOTFOUND
 *
 * MessageText:
 *
 * A license was not found in the external license store
 *
 */
#define PR_MTP_E_LICENSENOTFOUND            (0x8004C013L)

/*
 * MessageId: PR_MTP_E_LICENSEVERSIONNOTSUPPORTED
 *
 * MessageText:
 *
 * The DRM license version is not supported by the DRM version on the device.
 *
 */
#define PR_MTP_E_LICENSEVERSIONNOTSUPPORTED (0x8004C014L)

/*
 * MessageId: PR_MTP_E_INVALIDBINDID
 *
 * MessageText:
 *
 * The bind id is invalid.
 *
 */
#define PR_MTP_E_INVALIDBINDID              (0x8004C015L)

/*
 * MessageId: PR_MTP_E_UNSUPPORTEDALGORITHM
 *
 * MessageText:
 *
 * The encryption algorithm required for this operation is not supported.
 *
 */
#define PR_MTP_E_UNSUPPORTEDALGORITHM       (0x8004C016L)

/*
 * MessageId: PR_MTP_E_ALGORITHMNOTSET
 *
 * MessageText:
 *
 * The encryption algorithm required for this operation is not supported.
 *
 */
#define PR_MTP_E_ALGORITHMNOTSET            (0x8004C017L)

/*
 * MessageId: PR_MTP_E_LICENSESERVERNEEDSKEY
 *
 * MessageText:
 *
 * The license server needs a version of the device bind key from the init service.
 *
 */
#define PR_MTP_E_LICENSESERVERNEEDSKEY      (0x8004C018L)

/*
 * MessageId: PR_MTP_E_INVALIDLICENSESTORE
 *
 * MessageText:
 *
 * The license store version number is incorrect, or the store is invalid in some other way.
 *
 */
#define PR_MTP_E_INVALIDLICENSESTORE        (0x8004C019L)

/*
 * MessageId: PR_MTP_E_FILEREADERROR
 *
 * MessageText:
 *
 * There was an error reading a file.
 *
 */
#define PR_MTP_E_FILEREADERROR              (0x8004C01AL)

/*
 * MessageId: PR_MTP_E_FILEWRITEERROR
 *
 * MessageText:
 *
 * There was an error writing a file.
 *
 */
#define PR_MTP_E_FILEWRITEERROR             (0x8004C01BL)

/*
 * MessageId: PR_MTP_E_CLIENTTIMEINVALID
 *
 * MessageText:
 *
 * The time/clock on the device is not in sync with the license server within tolerance.
 *
 */
#define PR_MTP_E_CLIENTTIMEINVALID          (0x8004C01CL)

/*
 * MessageId: PR_MTP_E_DSTSTOREFULL
 *
 * MessageText:
 *
 * The data store is full.
 *
 */
#define PR_MTP_E_DSTSTOREFULL               (0x8004C01DL)

/*
 * MessageId: PR_MTP_E_NOXMLOPENTAG
 *
 * MessageText:
 *
 * XML open tag not found
 *
 */
#define PR_MTP_E_NOXMLOPENTAG               (0x8004C01EL)

/*
 * MessageId: PR_MTP_E_NOXMLCLOSETAG
 *
 * MessageText:
 *
 * XML close tag not found
 *
 */
#define PR_MTP_E_NOXMLCLOSETAG              (0x8004C01FL)

/*
 * MessageId: PR_MTP_E_INVALIDXMLTAG
 *
 * MessageText:
 *
 * Invalid XML tag
 *
 */
#define PR_MTP_E_INVALIDXMLTAG              (0x8004C020L)

/*
 * MessageId: PR_MTP_E_NOXMLCDATA
 *
 * MessageText:
 *
 * No XML CDATA found
 *
 */
#define PR_MTP_E_NOXMLCDATA                 (0x8004C021L)

/*
 * MessageId: PR_MTP_E_DSTNAMESPACEFULL
 *
 * MessageText:
 *
 * No more room for DST Namespace
 *
 */
#define PR_MTP_E_DSTNAMESPACEFULL           (0x8004C022L)

/*
 * MessageId: PR_MTP_E_DSTNAMESPACENOTFOUND
 *
 * MessageText:
 *
 * No DST Namespace found
 *
 */
#define PR_MTP_E_DSTNAMESPACENOTFOUND       (0x8004C023L)

/*
 * MessageId: PR_MTP_E_DSTSLOTNOTFOUND
 *
 * MessageText:
 *
 * DST Dataslot not found
 *
 */
#define PR_MTP_E_DSTSLOTNOTFOUND            (0x8004C024L)

/*
 * MessageId: PR_MTP_E_DSTSLOTEXIST
 *
 * MessageText:
 *
 * DST Dataslot already exists
 *
 */
#define PR_MTP_E_DSTSLOTEXIST               (0x8004C025L)

/*
 * MessageId: PR_MTP_E_DSTCORRUPTED
 *
 * MessageText:
 *
 * The data store is corrupted
 *
 */
#define PR_MTP_E_DSTCORRUPTED               (0x8004C026L)

/*
 * MessageId: PR_MTP_E_DSTSEEKERROR
 *
 * MessageText:
 *
 * There was an error attempting to seek in the Data Store
 *
 */
#define PR_MTP_E_DSTSEEKERROR               (0x8004C027L)

/*
 * MessageId: PR_MTP_E_DSTNAMESPACEINUSE
 *
 * MessageText:
 *
 * No DST Namespace in use
 *
 */
#define PR_MTP_E_DSTNAMESPACEINUSE          (0x8004C028L)

/*
 * MessageId: PR_MTP_E_INVALID_SECURESTORE_PASSWORD
 *
 * MessageText:
 *
 * The password used to open the secure store key was not able to validate the secure store hash.
 *
 */
#define PR_MTP_E_INVALID_SECURESTORE_PASSWORD (0x8004C029L)

/*
 * MessageId: PR_MTP_E_SECURESTORE_CORRUPT
 *
 * MessageText:
 *
 * The secure store is corrupt
 *
 */
#define PR_MTP_E_SECURESTORE_CORRUPT        (0x8004C02AL)

/*
 * MessageId: PR_MTP_E_SECURESTORE_FULL
 *
 * MessageText:
 *
 * The current secure store key is full. No more data can be added.
 *
 */
#define PR_MTP_E_SECURESTORE_FULL           (0x8004C02BL)

/*
 * MessageId: PR_MTP_E_NOACTIONINLICENSEREQUEST
 *
 * MessageText:
 *
 * No action(s) added for license request
 *
 */
#define PR_MTP_E_NOACTIONINLICENSEREQUEST   (0x8004C02CL)

/*
 * MessageId: PR_MTP_E_DUPLICATEDHEADERATTRIBUTE
 *
 * MessageText:
 *
 * Duplicated attribute in Header
 *
 */
#define PR_MTP_E_DUPLICATEDHEADERATTRIBUTE  (0x8004C02DL)

/*
 * MessageId: PR_MTP_E_NOKIDINHEADER
 *
 * MessageText:
 *
 * No KID attribute in Header
 *
 */
#define PR_MTP_E_NOKIDINHEADER              (0x8004C02EL)

/*
 * MessageId: PR_MTP_E_NOLAINFOINHEADER
 *
 * MessageText:
 *
 * No LAINFO attribute in Header
 *
 */
#define PR_MTP_E_NOLAINFOINHEADER           (0x8004C02FL)

/*
 * MessageId: PR_MTP_E_NOCHECKSUMINHEADER
 *
 * MessageText:
 *
 * No Checksum attribute in Header
 *
 */
#define PR_MTP_E_NOCHECKSUMINHEADER         (0x8004C030L)

/*
 * MessageId: PR_MTP_E_DSTBLOCKMISMATCH
 *
 * MessageText:
 *
 * DST block mismatch
 *
 */
#define PR_MTP_E_DSTBLOCKMISMATCH           (0x8004C031L)

/*
 * MessageId: PR_MTP_E_BACKUP_EXISTS
 *
 * MessageText:
 *
 * Backup file already exist.
 *
 */
#define PR_MTP_E_BACKUP_EXISTS              (0x8004C032L)

/*
 * MessageId: PR_MTP_E_LICENSE_TOOLONG
 *
 * MessageText:
 *
 * License size is too long
 *
 */
#define PR_MTP_E_LICENSE_TOOLONG            (0x8004C033L)

/*
 * MessageId: PR_MTP_E_DSTEXISTS
 *
 * MessageText:
 *
 * A DST already exists in the specified location
 *
 */
#define PR_MTP_E_DSTEXISTS                  (0x8004C034L)

/*
 * MessageId: PR_MTP_E_INVALIDDEVICECERTIFICATE
 *
 * MessageText:
 *
 * The device certificate is invalid.
 *
 */
#define PR_MTP_E_INVALIDDEVICECERTIFICATE   (0x8004C035L)

/*
 * MessageId: PR_MTP_E_DSTLOCKFAILED
 *
 * MessageText:
 *
 * Locking a segment of the DST failed.
 *
 */
#define PR_MTP_E_DSTLOCKFAILED              (0x8004C036L)

/*
 * MessageId: PR_MTP_E_FILESEEKERROR
 *
 * MessageText:
 *
 * File Seek Error
 *
 */
#define PR_MTP_E_FILESEEKERROR              (0x8004C037L)

/*
 * MessageId: PR_MTP_E_DSTNOTLOCKEDEXCLUSIVE
 *
 * MessageText:
 *
 * Existing lock is not exclusive
 *
 */
#define PR_MTP_E_DSTNOTLOCKEDEXCLUSIVE      (0x8004C038L)

/*
 * MessageId: PR_MTP_E_DSTEXCLUSIVELOCKONLY
 *
 * MessageText:
 *
 * Only exclusive lock is accepted
 *
 */
#define PR_MTP_E_DSTEXCLUSIVELOCKONLY       (0x8004C039L)

/*
 * MessageId: PR_MTP_E_DSTRESERVEDKEYDETECTED
 *
 * MessageText:
 *
 * DST reserved key value detected in UniqueKey
 *
 */
#define PR_MTP_E_DSTRESERVEDKEYDETECTED     (0x8004C03AL)

/*
 * MessageId: PR_MTP_E_V1_NOT_SUPPORTED
 *
 * MessageText:
 *
 * V1 Lic Acquisition is not supported
 *
 */
#define PR_MTP_E_V1_NOT_SUPPORTED           (0x8004C03BL)

/*
 * MessageId: PR_MTP_E_HEADER_NOT_SET
 *
 * MessageText:
 *
 * Content header is not set
 *
 */
#define PR_MTP_E_HEADER_NOT_SET             (0x8004C03CL)

/*
 * MessageId: PR_MTP_E_NEEDDEVCERTINDIV
 *
 * MessageText:
 *
 * The device certificate is template. It need Devcert Indiv
 *
 */
#define PR_MTP_E_NEEDDEVCERTINDIV           (0x8004C03DL)

/*
 * MessageId: PR_MTP_E_MACHINEIDMISMATCH
 *
 * MessageText:
 *
 * The device has Machine Id different from that in devcert.
 *
 */
#define PR_MTP_E_MACHINEIDMISMATCH          (0x8004C03EL)

/*
 * MessageId: PR_MTP_E_CLK_INVALID_RESPONSE
 *
 * MessageText:
 *
 * The secure clock response is invalid.
 *
 */
#define PR_MTP_E_CLK_INVALID_RESPONSE       (0x8004C03FL)

/*
 * MessageId: PR_MTP_E_CLK_INVALID_DATE
 *
 * MessageText:
 *
 * The secure clock response is invalid.
 *
 */
#define PR_MTP_E_CLK_INVALID_DATE           (0x8004C040L)

/*
 * MessageId: PR_MTP_E_CLK_UNSUPPORTED_VALUE
 *
 * MessageText:
 *
 * The secure clock response has unsupported value.
 *
 */
#define PR_MTP_E_CLK_UNSUPPORTED_VALUE      (0x8004C041L)

/*
 * MessageId: PR_MTP_E_INVALIDDEVICECERTIFICATETEMPLATE
 *
 * MessageText:
 *
 * The device certificate is invalid.
 *
 */
#define PR_MTP_E_INVALIDDEVICECERTIFICATETEMPLATE (0x8004C042L)

/*
 * MessageId: PR_MTP_E_DEVCERTEXCEEDSIZELIMIT
 *
 * MessageText:
 *
 * The device certificate exceeds max size
 *
 */
#define PR_MTP_E_DEVCERTEXCEEDSIZELIMIT     (0x8004C043L)

/*
 * MessageId: PR_MTP_E_DEVCERTTEMPLATEEXCEEDSSIZELIMIT
 *
 * MessageText:
 *
 * The device certificate template exceeds max size
 *
 */
#define PR_MTP_E_DEVCERTTEMPLATEEXCEEDSSIZELIMIT (0x8004C044L)

/*
 * MessageId: PR_MTP_E_DEVCERTREADERROR
 *
 * MessageText:
 *
 * Can't get the device certificate
 *
 */
#define PR_MTP_E_DEVCERTREADERROR           (0x8004C045L)

/*
 * MessageId: PR_MTP_E_DEVCERTWRITEERROR
 *
 * MessageText:
 *
 * Can't store the device certificate
 *
 */
#define PR_MTP_E_DEVCERTWRITEERROR          (0x8004C046L)

/*
 * MessageId: PR_MTP_E_PRIVKEYREADERROR
 *
 * MessageText:
 *
 * Can't get device private key
 *
 */
#define PR_MTP_E_PRIVKEYREADERROR           (0x8004C047L)

/*
 * MessageId: PR_MTP_E_PRIVKEYWRITEERROR
 *
 * MessageText:
 *
 * Can't store device private key
 *
 */
#define PR_MTP_E_PRIVKEYWRITEERROR          (0x8004C048L)

/*
 * MessageId: PR_MTP_E_DEVCERTTEMPLATEREADERROR
 *
 * MessageText:
 *
 * Can't get the device certificate template
 *
 */
#define PR_MTP_E_DEVCERTTEMPLATEREADERROR   (0x8004C049L)

/*
 * MessageId: PR_MTP_E_CLK_NOT_SUPPORTED
 *
 * MessageText:
 *
 * The secure clock is not supported.
 *
 */
#define PR_MTP_E_CLK_NOT_SUPPORTED          (0x8004C04AL)

/*
 * MessageId: PR_MTP_E_DEVCERTINDIV_NOT_SUPPORTED
 *
 * MessageText:
 *
 * The Devcert Indiv is not supported.
 *
 */
#define PR_MTP_E_DEVCERTINDIV_NOT_SUPPORTED (0x8004C04BL)

/*
 * MessageId: PR_MTP_E_METERING_NOT_SUPPORTED
 *
 * MessageText:
 *
 * The Metering is not supported.
 *
 */
#define PR_MTP_E_METERING_NOT_SUPPORTED     (0x8004C04CL)

/*
 * MessageId: PR_MTP_E_CLK_RESETSTATEREADERROR
 *
 * MessageText:
 *
 * Can not read Secure clock Reset State.
 *
 */
#define PR_MTP_E_CLK_RESETSTATEREADERROR    (0x8004C04DL)

/*
 * MessageId: PR_MTP_E_CLK_RESETSTATEWRITEERROR
 *
 * MessageText:
 *
 * Can not write Secure clock Reset State.
 *
 */
#define PR_MTP_E_CLK_RESETSTATEWRITEERROR   (0x8004C04EL)

/*
 * MessageId: PR_MTP_E_XMLNOTFOUND
 *
 * MessageText:
 *
 * a required XML tag was not found
 *
 */
#define PR_MTP_E_XMLNOTFOUND                (0x8004C04FL)

/*
 * MessageId: PR_MTP_E_METERING_WRONG_TID
 *
 * MessageText:
 *
 * wrong TID sent on metering response
 *
 */
#define PR_MTP_E_METERING_WRONG_TID         (0x8004C050L)

/*
 * MessageId: PR_MTP_E_METERING_INVALID_COMMAND
 *
 * MessageText:
 *
 * wrong command sent on metering response
 *
 */
#define PR_MTP_E_METERING_INVALID_COMMAND   (0x8004C051L)

/*
 * MessageId: PR_MTP_E_METERING_STORE_CORRUPT
 *
 * MessageText:
 *
 * The metering store is corrupt
 *
 */
#define PR_MTP_E_METERING_STORE_CORRUPT     (0x8004C052L)

/*
 * MessageId: PR_MTP_E_CERTIFICATE_REVOKED
 *
 * MessageText:
 *
 * A certificate given to DRM was revoked.
 *
 */
#define PR_MTP_E_CERTIFICATE_REVOKED        (0x8004C053L)

/*
 * MessageId: PR_MTP_E_CRYPTO_FAILED
 *
 * MessageText:
 *
 * A cryptographic operation failed.
 *
 */
#define PR_MTP_E_CRYPTO_FAILED              (0x8004C054L)

/*
 * MessageId: PR_MTP_E_STACK_CORRUPT
 *
 * MessageText:
 *
 * The stack allocator context is corrupt. Likely a buffer overrun problem.
 *
 */
#define PR_MTP_E_STACK_CORRUPT              (0x8004C055L)

/*
 * MessageId: PR_MTP_E_UNKNOWN_BINDING_KEY
 *
 * MessageText:
 *
 * A matching binding key could not be found for the license.
 *
 */
#define PR_MTP_E_UNKNOWN_BINDING_KEY        (0x8004C056L)

/*
 * MessageId: PR_MTP_E_V1_LICENSE_CHAIN_NOT_SUPPORTED
 *
 * MessageText:
 *
 * License chaining with V1 content is not supported.
 *
 */
#define PR_MTP_E_V1_LICENSE_CHAIN_NOT_SUPPORTED (0x8004C057L)

/*
 * MessageId: PR_MTP_E_WRONG_TOKEN_TYPE
 *
 * MessageText:
 *
 * The wrong type of token was used.
 *
 */
#define PR_MTP_E_WRONG_TOKEN_TYPE           (0x8004C058L)

/*
 * MessageId: PR_MTP_E_POLICY_METERING_DISABLED
 *
 * MessageText:
 *
 * Metering code was called but metering is disabled by group or user policy
 *
 */
#define PR_MTP_E_POLICY_METERING_DISABLED   (0x8004C059L)

/*
 * MessageId: PR_MTP_E_POLICY_ONLINE_DISABLED
 *
 * MessageText:
 *
 * online communication is disabled by group policy
 *
 */
#define PR_MTP_E_POLICY_ONLINE_DISABLED     (0x8004C05AL)

/*
 * MessageId: PR_MTP_E_CLK_NOT_SET
 *
 * MessageText:
 *
 * License may be there but can not be used as secure clock not set.
 *
 */
#define PR_MTP_E_CLK_NOT_SET                (0x8004C05BL)

/*
 * MessageId: PR_MTP_E_NO_CLK_SUPPORTED
 *
 * MessageText:
 *
 * This device does not support any Clock. So time bound licenses can not be played
 *
 */
#define PR_MTP_E_NO_CLK_SUPPORTED           (0x8004C05CL)

/*
 * MessageId: PR_MTP_E_NO_URL
 *
 * MessageText:
 *
 * Can not find URL info.
 *
 */
#define PR_MTP_E_NO_URL                     (0x8004C05DL)

/*
 * MessageId: PR_MTP_E_UNKNOWN_DEVICE_PROPERTY
 *
 * MessageText:
 *
 * Unknown device property.
 *
 */
#define PR_MTP_E_UNKNOWN_DEVICE_PROPERTY    (0x8004C05EL)

/*
 * MessageId: PR_MTP_E_METERING_MID_MISMATCH
 *
 * MessageText:
 *
 * The metering ID is not same in Metering Cert and metering response data
 *
 */
#define PR_MTP_E_METERING_MID_MISMATCH      (0x8004C05FL)

/*
 * MessageId: PR_MTP_E_METERING_RESPONSE_DECRYPT_FAILED
 *
 * MessageText:
 *
 * The encrypted section of metering response can not be decrypted
 *
 */
#define PR_MTP_E_METERING_RESPONSE_DECRYPT_FAILED (0x8004C060L)

/*
 * MessageId: PR_MTP_E_RIV_TOO_SMALL
 *
 * MessageText:
 *
 * RIV on the machine is too small.
 *
 */
#define PR_MTP_E_RIV_TOO_SMALL              (0x8004C063L)

/*
 * MessageId: PR_MTP_E_STACK_ALREADY_INITIALIZED
 *
 * MessageText:
 *
 * DRM_STK_Init called for initialized stack
 *
 */
#define PR_MTP_E_STACK_ALREADY_INITIALIZED  (0x8004C064L)

/*
 * MessageId: PR_MTP_E_DEVCERT_REVOKED
 *
 * MessageText:
 *
 * The device certificate given to DRM is revoked.
 *
 */
#define PR_MTP_E_DEVCERT_REVOKED            (0x8004C065L)

/*
 * MessageId: PR_MTP_E_OEM_RSA_DECRYPTION_ERROR
 *
 * MessageText:
 *
 * Error in OEM RSA Decryption.
 *
 */
#define PR_MTP_E_OEM_RSA_DECRYPTION_ERROR   (0x8004C066L)

/*
 * MessageId: PR_MTP_E_INVALID_DEVSTORE_ATTRIBUTE
 *
 * MessageText:
 *
 * Invalid device attributes in the device store
 *
 */
#define PR_MTP_E_INVALID_DEVSTORE_ATTRIBUTE (0x8004C067L)

/*
 * MessageId: PR_MTP_E_INVALID_DEVSTORE_ENTRY
 *
 * MessageText:
 *
 * The device store data entry is corrupted
 *
 */
#define PR_MTP_E_INVALID_DEVSTORE_ENTRY     (0x8004C068L)

/*
 * MessageId: PR_MTP_E_OEM_RSA_ENCRYPTION_ERROR
 *
 * MessageText:
 *
 * Error in OEM RSA Encryption process
 *
 */
#define PR_MTP_E_OEM_RSA_ENCRYPTION_ERROR   (0x8004C069L)

/*
 * MessageId: PR_MTP_E_DSTNAMESPACEEXIST
 *
 * MessageText:
 *
 * The DST Namespace already exists.
 *
 */
#define PR_MTP_E_DSTNAMESPACEEXIST          (0x8004C06AL)

/*
 * MessageId: PR_MTP_E_PERF_SCOPING_ERROR
 *
 * MessageText:
 *
 * Error in performance scope context
 *
 */
#define PR_MTP_E_PERF_SCOPING_ERROR         (0x8004C06BL)

/*
 * MessageId: PR_MTP_E_PRECISION_ARITHMETIC_FAIL
 *
 * MessageText:
 *
 * Operation involving multiple precision arithmetic fails
 *
 */
#define PR_MTP_E_PRECISION_ARITHMETIC_FAIL  (0x8004C06CL)

/*
 * MessageId: PR_MTP_E_OEM_RSA_INVALID_PRIVATE_KEY
 *
 * MessageText:
 *
 * Invalid private key.
 *
 */
#define PR_MTP_E_OEM_RSA_INVALID_PRIVATE_KEY (0x8004C06DL)

/*
 * MessageId: PR_MTP_E_NO_OPL_CALLBACK
 *
 * MessageText:
 *
 * There is no callback function to process the output restrictions specified in the license
 *
 */
#define PR_MTP_E_NO_OPL_CALLBACK            (0x8004C06EL)

/*
 * MessageId: PR_MTP_E_INVALID_PLAYREADY_OBJECT
 *
 * MessageText:
 *
 * Structure of PlayReady object is invalid
 *
 */
#define PR_MTP_E_INVALID_PLAYREADY_OBJECT   (0x8004C06FL)

/*
 * MessageId: PR_MTP_E_DUPLICATE_LICENSE
 *
 * MessageText:
 *
 * There is already a license in the store with the same KID & LID
 *
 */
#define PR_MTP_E_DUPLICATE_LICENSE          (0x8004C070L)

/*
 * MessageId: PR_MTP_E_REVOCATION_NOT_SUPPORTED
 *
 * MessageText:
 *
 * Device does not support revocation, while revocation data was placed into license policy structure.
 *
 */
#define PR_MTP_E_REVOCATION_NOT_SUPPORTED   (0x8004C071L)

/*
 * MessageId: PR_MTP_E_RECORD_NOT_FOUND
 *
 * MessageText:
 *
 * Record with requested type was not found in PlayReady object.
 *
 */
#define PR_MTP_E_RECORD_NOT_FOUND           (0x8004C072L)

/*
 * MessageId: PR_MTP_E_BUFFER_BOUNDS_EXCEEDED
 *
 * MessageText:
 *
 * An array is being referenced outside of it's bounds.
 *
 */
#define PR_MTP_E_BUFFER_BOUNDS_EXCEEDED     (0x8004C073L)

/* ------------------------------------------------------------
**
** License revocation errors: error codes from PR_MTP_E_BASECODE+0xA0 (+160) to
** PR_MTP_E_BASECODE+0xBF, 0x8004c0a0-0x8004c0bf.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_LRB_BASECODE                      PR_MTP_E_BASECODE+0xA0

/*
 * MessageId: PR_MTP_E_LRB_NOLGPUBKEY
 *
 * MessageText:
 *
 * LRB does not contain a valid LGPUBKEY.
 *
 */
#define PR_MTP_E_LRB_NOLGPUBKEY             (0x8004C0A0L)

/*
 * MessageId: PR_MTP_E_LRB_INVALIDSIGNATURE
 *
 * MessageText:
 *
 * Signature inside LRB is invalid.
 *
 */
#define PR_MTP_E_LRB_INVALIDSIGNATURE       (0x8004C0A1L)

/*
 * MessageId: PR_MTP_E_LRB_LGPUBKEY_MISMATCH
 *
 * MessageText:
 *
 * LRB is signed with a pubkey different from LGPUBKEY
 *
 */
#define PR_MTP_E_LRB_LGPUBKEY_MISMATCH      (0x8004C0A2L)

/*
 * MessageId: PR_MTP_E_LRB_INVALIDLICENSEDATA
 *
 * MessageText:
 *
 * LRB is signed with a pubkey different from LGPUBKEY
 *
 */
#define PR_MTP_E_LRB_INVALIDLICENSEDATA     (0x8004C0A3L)

/* ------------------------------------------------------------
**
** License evaluator errors: error codes from PR_MTP_E_BASECODE+0xC0 to
** PR_MTP_E_BASECODE+0xDF, 0x8004c0c0-0x8004c0df.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_LICEVAL_BASECODE                  PR_MTP_E_BASECODE+0xC0

/*
 * MessageId: PR_MTP_E_LICEVAL_LICENSE_NOT_SUPPLIED
 *
 * MessageText:
 *
 * License not supplied in the liceval context
 *
 */
#define PR_MTP_E_LICEVAL_LICENSE_NOT_SUPPLIED (0x8004C0C0L)

/*
 * MessageId: PR_MTP_E_LICEVAL_KID_MISMATCH
 *
 * MessageText:
 *
 * Mismatch between KID from header and the one inside license
 *
 */
#define PR_MTP_E_LICEVAL_KID_MISMATCH       (0x8004C0C1L)

/*
 * MessageId: PR_MTP_E_LICEVAL_LICENSE_REVOKED
 *
 * MessageText:
 *
 * License for this content has been revoked
 *
 */
#define PR_MTP_E_LICEVAL_LICENSE_REVOKED    (0x8004C0C2L)

/*
 * MessageId: PR_MTP_E_LICEVAL_UPDATE_FAILURE
 *
 * MessageText:
 *
 * Failed to update content revocation
 *
 */
#define PR_MTP_E_LICEVAL_UPDATE_FAILURE     (0x8004C0C3L)

/*
 * MessageId: PR_MTP_E_LICEVAL_REQUIRED_REVOCATION_LIST_NOT_AVAILABLE
 *
 * MessageText:
 *
 * Failed to update content revocation
 *
 */
#define PR_MTP_E_LICEVAL_REQUIRED_REVOCATION_LIST_NOT_AVAILABLE (0x8004C0C4L)

/* ------------------------------------------------------------
**
** XMR parser and builder errors: error codes from PR_MTP_E_BASECODE+0xE0 to
** PR_MTP_E_BASECODE+0xFF, 0x8004c0e0-0x8004c0ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_XMR_BASECODE                      PR_MTP_E_BASECODE+0xE0

/*
 * MessageId: PR_MTP_E_XMR_OBJECT_ALREADY_EXISTS
 *
 * MessageText:
 *
 * XMR builder context already has this object.
 *
 */
#define PR_MTP_E_XMR_OBJECT_ALREADY_EXISTS  (0x8004C0E0L)

/*
 * MessageId: PR_MTP_E_XMR_OBJECT_NOTFOUND
 *
 * MessageText:
 *
 * XMR object was not found.
 *
 */
#define PR_MTP_E_XMR_OBJECT_NOTFOUND        (0x8004C0E1L)

/*
 * MessageId: PR_MTP_E_XMR_REQUIRED_OBJECT_MISSING
 *
 * MessageText:
 *
 * XMR license doesn't have one or more required objects.
 *
 */
#define PR_MTP_E_XMR_REQUIRED_OBJECT_MISSING (0x8004C0E2L)

/*
 * MessageId: PR_MTP_E_XMR_INVALID_UNKNOWN_OBJECT
 *
 * MessageText:
 *
 * Invalid unknown object
 *
 */
#define PR_MTP_E_XMR_INVALID_UNKNOWN_OBJECT (0x8004C0E3L)

/*
 * MessageId: PR_MTP_E_XMR_LICENSE_BINDABLE
 *
 * MessageText:
 *
 * XMR license does not contain the Cannot Bind right
 *
 */
#define PR_MTP_E_XMR_LICENSE_BINDABLE       (0x8004C0E4L)

/*
 * MessageId: PR_MTP_E_XMR_LICENSE_NOT_BINDABLE
 *
 * MessageText:
 *
 * XMR license cannot be bound to because of the Cannot Bind right
 *
 */
#define PR_MTP_E_XMR_LICENSE_NOT_BINDABLE   (0x8004C0E5L)

/*
 * MessageId: PR_MTP_E_XMR_UNSUPPORTED_XMR_VERSION
 *
 * MessageText:
 *
 * The version of XMR license is not supported for the current action
 *
 */
#define PR_MTP_E_XMR_UNSUPPORTED_XMR_VERSION (0x8004C0E6L)

/* ------------------------------------------------------------
**
** CRL parsing and validation errors: error codes from PR_MTP_E_BASECODE+0x100 to
** PR_MTP_E_BASECODE+0x1FF, 0x8004c100-0x8004c1ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_CRL_BASECODE                  PR_MTP_E_BASECODE+0x100

/*
 * MessageId: PR_MTP_E_NOT_CRL_BLOB
 *
 * MessageText:
 *
 * CRL blob provided for parsing does not start with CBLB. It means file is not CRL blob at all.
 *
 */
#define PR_MTP_E_NOT_CRL_BLOB               (0x8004C100L)

/*
 * MessageId: PR_MTP_E_BAD_CRL_BLOB
 *
 * MessageText:
 *
 * The file is structured as CRL blob, but there is some error in file structure or one of CRLs inside is invalid.
 *
 */
#define PR_MTP_E_BAD_CRL_BLOB               (0x8004C101L)

/* ------------------------------------------------------------
**
** Device certificate errors: error codes from PR_MTP_E_BASECODE+0x200 to
** PR_MTP_E_BASECODE+0x4FF, 0x8004c200-0x8004c2ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_CERT_BASECODE                  PR_MTP_E_BASECODE+0x200

/*
 * MessageId: PR_MTP_E_INVALID_DEVCERT_ATTRIBUTE
 *
 * MessageText:
 *
 * The attributes in the Device certificate are invalid
 *
 */
#define PR_MTP_E_INVALID_DEVCERT_ATTRIBUTE  (0x8004C200L)

/* ------------------------------------------------------------
**
** Test errors: error codes from PR_MTP_E_BASECODE+0x300 to
** PR_MTP_E_BASECODE+0x3E7, 0x8004c300-0x8004c3e7.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_TEST_BASECODE        PR_MTP_E_BASECODE+0x300
#define PR_MTP_S_TEST_BASECODE        PR_MTP_S_BASECODE+0x300

/*
 * MessageId: PR_MTP_S_TEST_SKIP_FILE
 *
 * MessageText:
 *
 * Skip processing this file, not an eror.
 *
 */
#define PR_MTP_S_TEST_SKIP_FILE             (0x0004C300L)

/*
 * MessageId: PR_MTP_E_TEST_PKCRYPTO_FAILURE
 *
 * MessageText:
 *
 * Error in PK encryption/decryption crypto test cases.
 *
 */
#define PR_MTP_E_TEST_PKCRYPTO_FAILURE      (0x8004C300L)

/*
 * MessageId: PR_MTP_E_TEST_PKSIGN_VERIFY_ERROR
 *
 * MessageText:
 *
 * Digital signature verification failed.
 *
 */
#define PR_MTP_E_TEST_PKSIGN_VERIFY_ERROR   (0x8004C301L)

/*
 * MessageId: PR_MTP_E_TEST_ENCRYPT_ERROR
 *
 * MessageText:
 *
 * Error in encryption of cipher text.
 *
 */
#define PR_MTP_E_TEST_ENCRYPT_ERROR         (0x8004C302L)

/*
 * MessageId: PR_MTP_E_TEST_RC4KEY_FAILED
 *
 * MessageText:
 *
 * RC4 key failed during crypto operations.
 *
 */
#define PR_MTP_E_TEST_RC4KEY_FAILED         (0x8004C303L)

/*
 * MessageId: PR_MTP_E_TEST_DECRYPT_ERROR
 *
 * MessageText:
 *
 * Error in cipher text decryption.
 *
 */
#define PR_MTP_E_TEST_DECRYPT_ERROR         (0x8004C304L)

/*
 * MessageId: PR_MTP_E_TEST_DESKEY_FAILED
 *
 * MessageText:
 *
 * Decrypted data not equal to original data in a DES operation.
 *
 */
#define PR_MTP_E_TEST_DESKEY_FAILED         (0x8004C305L)

/*
 * MessageId: PR_MTP_E_TEST_CBC_INVERSEMAC_FAILURE
 *
 * MessageText:
 *
 * Decrypted data not equal to original in Inverse MAC operation.
 *
 */
#define PR_MTP_E_TEST_CBC_INVERSEMAC_FAILURE (0x8004C306L)

/*
 * MessageId: PR_MTP_E_TEST_HMAC_FAILURE
 *
 * MessageText:
 *
 * Error in hashed data in HMAC operation.
 *
 */
#define PR_MTP_E_TEST_HMAC_FAILURE          (0x8004C307L)

/*
 * MessageId: PR_MTP_E_TEST_INVALIDARG
 *
 * MessageText:
 *
 * Error in the number of arguments or argument data in Test files.
 *
 */
#define PR_MTP_E_TEST_INVALIDARG            (0x8004C308L)

/*
 * MessageId: PR_MTP_E_TEST_DEVICE_PRIVATE_KEY_INCORRECTLY_STORED
 *
 * MessageText:
 *
 * DRMManager context should not contain the device private key.
 *
 */
#define PR_MTP_E_TEST_DEVICE_PRIVATE_KEY_INCORRECTLY_STORED (0x8004C30AL)

/*
 * MessageId: PR_MTP_E_TEST_DRMMANAGER_CONTEXT_NULL
 *
 * MessageText:
 *
 * DRMManager context is NULL.
 *
 */
#define PR_MTP_E_TEST_DRMMANAGER_CONTEXT_NULL (0x8004C30BL)

/*
 * MessageId: PR_MTP_E_TEST_UNEXPECTED_REVINFO_RESULT
 *
 * MessageText:
 *
 * Revocation cache result was not as expected.
 *
 */
#define PR_MTP_E_TEST_UNEXPECTED_REVINFO_RESULT (0x8004C30CL)

/*
 * MessageId: PR_MTP_E_TEST_RIV_MISMATCH
 *
 * MessageText:
 *
 * Revocation Info Version(RIV) mismatch.
 *
 */
#define PR_MTP_E_TEST_RIV_MISMATCH          (0x8004C30DL)

/*
 * MessageId: PR_MTP_E_TEST_URL_ERROR
 *
 * MessageText:
 *
 * There is an error in the URL from the challenge generated.
 *
 */
#define PR_MTP_E_TEST_URL_ERROR             (0x8004C310L)

/*
 * MessageId: PR_MTP_E_TEST_MID_MISMATCH
 *
 * MessageText:
 *
 * The MIDs returned from the DRM_MANAGER_CONTEXT does not match the test input.
 *
 */
#define PR_MTP_E_TEST_MID_MISMATCH          (0x8004C311L)

/*
 * MessageId: PR_MTP_E_TEST_METER_CERTIFICATE_MISMATCH
 *
 * MessageText:
 *
 * The input data does not match with the Metering certificate returned from the license.
 *
 */
#define PR_MTP_E_TEST_METER_CERTIFICATE_MISMATCH (0x8004C312L)

/*
 * MessageId: PR_MTP_E_TEST_LICENSE_STATE_MISMATCH
 *
 * MessageText:
 *
 * The input data and license state returned from the license do not match.
 *
 */
#define PR_MTP_E_TEST_LICENSE_STATE_MISMATCH (0x8004C313L)

/*
 * MessageId: PR_MTP_E_TEST_SOURCE_ID_MISMATCH
 *
 * MessageText:
 *
 * The input data and license state returned from the license do not match.
 *
 */
#define PR_MTP_E_TEST_SOURCE_ID_MISMATCH    (0x8004C316L)

/*
 * MessageId: PR_MTP_E_TEST_UNEXPECTED_LICENSE_COUNT
 *
 * MessageText:
 *
 * The input data and the number of license from the KID do not match.
 *
 */
#define PR_MTP_E_TEST_UNEXPECTED_LICENSE_COUNT (0x8004C317L)

/*
 * MessageId: PR_MTP_E_TEST_UNEXPECTED_DEVICE_PROPERTY
 *
 * MessageText:
 *
 * Unknown device property.
 *
 */
#define PR_MTP_E_TEST_UNEXPECTED_DEVICE_PROPERTY (0x8004C318L)

/*
 * MessageId: PR_MTP_E_TEST_DRMMANAGER_MISALIGNED_BYTES
 *
 * MessageText:
 *
 * Error due to misalignment of bytes.
 *
 */
#define PR_MTP_E_TEST_DRMMANAGER_MISALIGNED_BYTES (0x8004C319L)

/*
 * MessageId: PR_MTP_E_TEST_LICENSE_RESPONSE_ERROR
 *
 * MessageText:
 *
 * The license response callbacks did not provide the expected data.
 *
 */
#define PR_MTP_E_TEST_LICENSE_RESPONSE_ERROR (0x8004C31AL)

/*
 * MessageId: PR_MTP_E_TEST_OPL_MISMATCH
 *
 * MessageText:
 *
 * The minimum levels of the compressed/uncompressed Digital and Analog Video do not match the OPL.
 *
 */
#define PR_MTP_E_TEST_OPL_MISMATCH          (0x8004C31BL)

/*
 * MessageId: PR_MTP_E_TEST_INVALID_OPL_CALLBACK
 *
 * MessageText:
 *
 * The callback type supplied is not valid.
 *
 */
#define PR_MTP_E_TEST_INVALID_OPL_CALLBACK  (0x8004C31CL)

/*
 * MessageId: PR_MTP_E_TEST_INCOMPLETE
 *
 * MessageText:
 *
 * The test function failed to complete.
 *
 */
#define PR_MTP_E_TEST_INCOMPLETE            (0x8004C31DL)

/*
 * MessageId: PR_MTP_E_TEST_UNEXPECTED_OUTPUT
 *
 * MessageText:
 *
 * The output of the function being tested does not match the expected output.
 *
 */
#define PR_MTP_E_TEST_UNEXPECTED_OUTPUT     (0x8004C31EL)

/*
 * MessageId: PR_MTP_E_TEST_DLA_NO_CONTENT_HEADER
 *
 * MessageText:
 *
 * Content Header Information was not retrieved correctly in DLA Sync Tests.
 *
 */
#define PR_MTP_E_TEST_DLA_NO_CONTENT_HEADER (0x8004C31FL)

/*
 * MessageId: PR_MTP_E_TEST_DLA_CONTENT_HEADER_FOUND
 *
 * MessageText:
 *
 * Content Header Information was found when it should not have been in DLA Sync Tests.
 *
 */
#define PR_MTP_E_TEST_DLA_CONTENT_HEADER_FOUND (0x8004C320L)

/*
 * MessageId: PR_MTP_E_TEST_SYNC_LSD_INCORRECT
 *
 * MessageText:
 *
 * DRM_SNC_GetSyncStoreEntry returned incorrect License State Data.
 *
 */
#define PR_MTP_E_TEST_SYNC_LSD_INCORRECT    (0x8004C321L)

/*
 * MessageId: PR_MTP_E_TEST_TOO_SLOW
 *
 * MessageText:
 *
 * The performance test failed because DRM took longer than its maximum time.
 *
 */
#define PR_MTP_E_TEST_TOO_SLOW              (0x8004C322L)

/*
 * MessageId: PR_MTP_E_TEST_LICENSESTORE_NOT_OPEN
 *
 * MessageText:
 *
 * The License Store contexts in the App Manager context are not open.
 *
 */
#define PR_MTP_E_TEST_LICENSESTORE_NOT_OPEN (0x8004C323L)

/*
 * MessageId: PR_MTP_E_TEST_DEVICE_NOT_INITED
 *
 * MessageText:
 *
 * The device instance has not been initialized prior to use.
 *
 */
#define PR_MTP_E_TEST_DEVICE_NOT_INITED     (0x8004C324L)

/*
 * MessageId: PR_MTP_E_TEST_VARIABLE_NOT_SET
 *
 * MessageText:
 *
 * A global variable needed for test execution has not been set correctly.
 *
 */
#define PR_MTP_E_TEST_VARIABLE_NOT_SET      (0x8004C325L)

/*
 * MessageId: PR_MTP_E_TEST_NOMORE
 *
 * MessageText:
 *
 * The same as PR_MTP_E_NOMORE, only explicitly used in test code.
 *
 */
#define PR_MTP_E_TEST_NOMORE                (0x8004C326L)

/*
 * MessageId: PR_MTP_E_TEST_FILE_LOAD_ERROR
 *
 * MessageText:
 *
 * There was an error loading a test data file.
 *
 */
#define PR_MTP_E_TEST_FILE_LOAD_ERROR       (0x8004C327L)

/*
 * MessageId: PR_MTP_E_TEST_LICENSE_ACQ_FAILED
 *
 * MessageText:
 *
 * The attempt to acquire a license failed.
 *
 */
#define PR_MTP_E_TEST_LICENSE_ACQ_FAILED    (0x8004C328L)

/*
 * MessageId: PR_MTP_E_TEST_UNSUPPORTED_FILE_FORMAT
 *
 * MessageText:
 *
 * A file format is being used which is not supported by the test function.
 *
 */
#define PR_MTP_E_TEST_UNSUPPORTED_FILE_FORMAT (0x8004C329L)

/*
 * MessageId: PR_MTP_E_TEST_PARSING_ERROR
 *
 * MessageText:
 *
 * There was an error parsing input parameter.
 *
 */
#define PR_MTP_E_TEST_PARSING_ERROR         (0x8004C32AL)

/*
 * MessageId: PR_MTP_E_TEST_NOTIMPL
 *
 * MessageText:
 *
 * The specified test API is not implemented.
 *
 */
#define PR_MTP_E_TEST_NOTIMPL               (0x8004C32BL)

/*
 * MessageId: PR_MTP_E_TEST_VARIABLE_NOTFOUND
 *
 * MessageText:
 *
 * The specified test varaible was not found in the shared variable table.
 *
 */
#define PR_MTP_E_TEST_VARIABLE_NOTFOUND     (0x8004C32CL)

/*
 * MessageId: PR_MTP_E_TEST_VARIABLE_LISTFULL
 *
 * MessageText:
 *
 * The shared test variable table is full.
 *
 */
#define PR_MTP_E_TEST_VARIABLE_LISTFULL     (0x8004C32DL)

/*
 * MessageId: PR_MTP_E_TEST_UNEXPECTED_CONTENT_PROPERTY
 *
 * MessageText:
 *
 * Unknown content property.
 *
 */
#define PR_MTP_E_TEST_UNEXPECTED_CONTENT_PROPERTY (0x8004C32EL)

/*
 * MessageId: PR_MTP_E_TEST_PRO_HEADER_NOT_SET
 *
 * MessageText:
 *
 * PlayReady Object Header not set.
 *
 */
#define PR_MTP_E_TEST_PRO_HEADER_NOT_SET    (0x8004C32FL)

/*
 * MessageId: PR_MTP_E_TEST_NON_PRO_HEADER_TYPE
 *
 * MessageText:
 *
 * Incompatible header - PlayReady Object Header expected.
 *
 */
#define PR_MTP_E_TEST_NON_PRO_HEADER_TYPE   (0x8004C330L)

/*
 * MessageId: PR_MTP_E_TEST_INVALID_DEVICE_WRAPPER
 *
 * MessageText:
 *
 * The Device Simulator Device Wrapper is not valid.
 *
 */
#define PR_MTP_E_TEST_INVALID_DEVICE_WRAPPER (0x8004C331L)

/*
 * MessageId: PR_MTP_E_TEST_INVALID_WMDM_WRAPPER
 *
 * MessageText:
 *
 * The Device Simulator WMDM Wrapper is not valid.
 *
 */
#define PR_MTP_E_TEST_INVALID_WMDM_WRAPPER  (0x8004C332L)

/*
 * MessageId: PR_MTP_E_TEST_INVALID_WPD_WRAPPER
 *
 * MessageText:
 *
 * The Device Simulator WPD Wrapper is not valid.
 *
 */
#define PR_MTP_E_TEST_INVALID_WPD_WRAPPER   (0x8004C333L)

/*
 * MessageId: PR_MTP_E_TEST_INVALID_FILE
 *
 * MessageText:
 *
 * The data file given was invalid.
 *
 */
#define PR_MTP_E_TEST_INVALID_FILE          (0x8004C334L)

/*
 * MessageId: PR_MTP_E_TEST_PROPERTY_NOT_FOUND
 *
 * MessageText:
 *
 * The object did not have the property which was queried.
 *
 */
#define PR_MTP_E_TEST_PROPERTY_NOT_FOUND    (0x8004C335L)

/*
 * MessageId: PR_MTP_E_TEST_METERING_DATA_INCORRECT
 *
 * MessageText:
 *
 * The metering data reported is incorrect.
 *
 */
#define PR_MTP_E_TEST_METERING_DATA_INCORRECT (0x8004C336L)

/*
 * MessageId: PR_MTP_E_TEST_FILE_ALREADY_OPEN
 *
 * MessageText:
 *
 * The handle variable for a test file is not NULL. This indicates that a file was opened and not closed properly.
 *
 */
#define PR_MTP_E_TEST_FILE_ALREADY_OPEN     (0x8004C337L)

/*
 * MessageId: PR_MTP_E_TEST_FILE_NOT_OPEN
 *
 * MessageText:
 *
 * The handle variable for a test file is NULL. This indicates that a file was not opened.
 *
 */
#define PR_MTP_E_TEST_FILE_NOT_OPEN         (0x8004C338L)

/*
 * MessageId: PR_MTP_E_TEST_PICT_COLUMN_TOO_WIDE
 *
 * MessageText:
 *
 * The PICT input file contains a column which is too wide for the test parser to handle.
 *
 */
#define PR_MTP_E_TEST_PICT_COLUMN_TOO_WIDE  (0x8004C339L)

/*
 * MessageId: PR_MTP_E_TEST_PICT_COLUMN_MISMATCH
 *
 * MessageText:
 *
 * The PICT input file contains a row which doesn't have the same number of columns as the header row.
 *
 */
#define PR_MTP_E_TEST_PICT_COLUMN_MISMATCH  (0x8004C33AL)

/* ------------------------------------------------------------
**
** Errors of the range 0x8004c3e8-0x8004c3f8 (range is where
** *decimal* +1000 starts.
**
** ------------------------------------------------------------
*/

/*
 * MessageId: PR_MTP_E_LOGICERR
 *
 * MessageText:
 *
 * DRM code has a logic error in it.  This result should never be returned.  There is an unhandled code path if it is returned.
 *
 */
#define PR_MTP_E_LOGICERR                   (0x8004C3E8L)

/*
 * MessageId: PR_MTP_E_INVALIDREVINFO
 *
 * MessageText:
 *
 * The device certificate is invalid.
 *
 */
#define PR_MTP_E_INVALIDREVINFO             (0x8004C3E9L)

/*
 * MessageId: PR_MTP_E_SYNCLISTNOTSUPPORTED
 *
 * MessageText:
 *
 * The device does not support synclist.
 *
 */
#define PR_MTP_E_SYNCLISTNOTSUPPORTED       (0x8004C3EAL)

/*
 * MessageId: PR_MTP_E_REVOCATION_BUFFERTOOSMALL
 *
 * MessageText:
 *
 * The revocation buffer is too small.
 *
 */
#define PR_MTP_E_REVOCATION_BUFFERTOOSMALL  (0x8004C3EBL)

/*
 * MessageId: PR_MTP_E_DEVICE_ALREADY_REGISTERED
 *
 * MessageText:
 *
 * There exists already a device in the device store with the same DEVICEID that was given.
 *
 */
#define PR_MTP_E_DEVICE_ALREADY_REGISTERED  (0x8004C3ECL)

/*
 * MessageId: PR_MTP_E_DST_NOT_COMPATIBLE
 *
 * MessageText:
 *
 * The data store version is incompatible with this version of DRM.
 *
 */
#define PR_MTP_E_DST_NOT_COMPATIBLE         (0x8004C3EDL)

/*
 * MessageId: PR_MTP_E_RSA_DECRYPTION_ERROR
 *
 * MessageText:
 *
 * The data block/Encoded message used in OAEP decoding is incorrect.
 *
 */
#define PR_MTP_E_RSA_DECRYPTION_ERROR       (0x8004C3F0L)

/*
 * MessageId: PR_MTP_E_OEM_RSA_MESSAGE_TOO_BIG
 *
 * MessageText:
 *
 * The base message buffer is larger than the given modulus.
 *
 */
#define PR_MTP_E_OEM_RSA_MESSAGE_TOO_BIG    (0x8004C3F1L)

/*
 * MessageId: PR_MTP_E_METERCERTNOTFOUND
 *
 * MessageText:
 *
 * The metering certificate was not found in the store.
 *
 */
#define PR_MTP_E_METERCERTNOTFOUND          (0x8004C3F2L)

/*
 * MessageId: PR_MTP_E_MODULAR_ARITHMETIC_FAILURE
 *
 * MessageText:
 *
 * A failure occurred in bignum modular arithmetic.
 *
 */
#define PR_MTP_E_MODULAR_ARITHMETIC_FAILURE (0x8004C3F3L)

/*
 * MessageId: PR_MTP_E_FEATURE_NOT_SUPPORTED
 *
 * MessageText:
 *
 * The feature is not supported in this release.
 *
 */
#define PR_MTP_E_FEATURE_NOT_SUPPORTED      (0x8004C3F4L)

/*
 * MessageId: PR_MTP_E_REVOCATION_INVALID_PACKAGE
 *
 * MessageText:
 *
 * The revocation package is invalid
 *
 */
#define PR_MTP_E_REVOCATION_INVALID_PACKAGE (0x8004C3F5L)

/* ------------------------------------------------------------
**
** Domain errors: error codes from PR_MTP_E_BASECODE+0x500 to
** PR_MTP_E_BASECODE+0x57F, 0x8004c500-0x8004c57f.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_DOMAIN_BASECODE       PR_MTP_E_BASECODE + 0x500

/*
 * MessageId: PR_MTP_E_DOMAIN_INVALID_GUID
 *
 * MessageText:
 *
 * Not a correct GUID.
 *
 */
#define PR_MTP_E_DOMAIN_INVALID_GUID        (0x8004C500L)

/*
 * MessageId: PR_MTP_E_DOMAIN_INVALID_CUSTOM_DATA_TYPE
 *
 * MessageText:
 *
 * Not a valid custom data type.
 *
 */
#define PR_MTP_E_DOMAIN_INVALID_CUSTOM_DATA_TYPE (0x8004C501L)

/*
 * MessageId: PR_MTP_E_DOMAIN_STORE_ADD_DATA
 *
 * MessageText:
 *
 * Failed to add data into the domain store.
 *
 */
#define PR_MTP_E_DOMAIN_STORE_ADD_DATA      (0x8004C502L)

/*
 * MessageId: PR_MTP_E_DOMAIN_STORE_GET_DATA
 *
 * MessageText:
 *
 * Failed to retrieve data from the domain store.
 *
 */
#define PR_MTP_E_DOMAIN_STORE_GET_DATA      (0x8004C503L)

/*
 * MessageId: PR_MTP_E_DOMAIN_STORE_DELETE_DATA
 *
 * MessageText:
 *
 * Failed to delete data from the domain store.
 *
 */
#define PR_MTP_E_DOMAIN_STORE_DELETE_DATA   (0x8004C504L)

/*
 * MessageId: PR_MTP_E_DOMAIN_STORE_OPEN_STORE
 *
 * MessageText:
 *
 * Failed to open the domain store.
 *
 */
#define PR_MTP_E_DOMAIN_STORE_OPEN_STORE    (0x8004C505L)

/*
 * MessageId: PR_MTP_E_DOMAIN_STORE_CLOSE_STORE
 *
 * MessageText:
 *
 * Failed to close the domain store.
 *
 */
#define PR_MTP_E_DOMAIN_STORE_CLOSE_STORE   (0x8004C506L)

/*
 * MessageId: PR_MTP_E_DOMAIN_BIND_LICENSE
 *
 * MessageText:
 *
 * Failed to bind to the domain license.
 *
 */
#define PR_MTP_E_DOMAIN_BIND_LICENSE        (0x8004C507L)

/*
 * MessageId: PR_MTP_E_DOMAIN_INVALID_CUSTOM_DATA
 *
 * MessageText:
 *
 * Not a valid custom data.
 *
 */
#define PR_MTP_E_DOMAIN_INVALID_CUSTOM_DATA (0x8004C508L)

/*
 * MessageId: PR_MTP_E_DOMAIN_NOT_FOUND
 *
 * MessageText:
 *
 * No domain information is found.
 *
 */
#define PR_MTP_E_DOMAIN_NOT_FOUND           (0x8004C509L)

/*
 * MessageId: PR_MTP_E_DOMAIN_INVALID_DOMKEYXMR_DATA
 *
 * MessageText:
 *
 * The domain join response contains invalid domain privkey XMR data.
 *
 */
#define PR_MTP_E_DOMAIN_INVALID_DOMKEYXMR_DATA (0x8004C50AL)

/* ------------------------------------------------------------
**
** PC errors returned by core logic: error codes from PR_MTP_E_BASECODE+0x580 to
** PR_MTP_E_BASECODE+0x5FF, 0x8004c580-0x8004c5ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_PC_BASECODE           PR_MTP_E_BASECODE + 0x580

/*
 * MessageId: PR_MTP_E_DEVICE_DOMAIN_JOIN_REQUIRED
 *
 * MessageText:
 *
 * This error code communicates to the application that the device is not a member of a domain. The app can uses this error code in turn to decide whether it needs to join the domain or not
 *
 */
#define PR_MTP_E_DEVICE_DOMAIN_JOIN_REQUIRED (0x8004C580L)

/* ------------------------------------------------------------
**
** Server errors returned by core logic: error codes from PR_MTP_E_BASECODE+0x600
** to PR_MTP_E_BASECODE+0x6FF, 0x8004c600-0x8004c6ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_SERVER_BASECODE       PR_MTP_E_BASECODE + 0x600

/*
 * MessageId: PR_MTP_E_SERVER_INTERNAL_ERROR
 *
 * MessageText:
 *
 * An internal server error occurred.
 *
 */
#define PR_MTP_E_SERVER_INTERNAL_ERROR      (0x8004C600L)

/*
 * MessageId: PR_MTP_E_SERVER_INVALID_MESSAGE
 *
 * MessageText:
 *
 * The message sent to the server was invalid.
 *
 */
#define PR_MTP_E_SERVER_INVALID_MESSAGE     (0x8004C601L)

/*
 * MessageId: PR_MTP_E_SERVER_DEVICE_LIMIT_REACHED
 *
 * MessageText:
 *
 * The device limit for the domain has been reached.
 *
 */
#define PR_MTP_E_SERVER_DEVICE_LIMIT_REACHED (0x8004C602L)

/*
 * MessageId: PR_MTP_E_SERVER_INDIV_REQUIRED
 *
 * MessageText:
 *
 * Individualization of the client is required.
 *
 */
#define PR_MTP_E_SERVER_INDIV_REQUIRED      (0x8004C603L)

/*
 * MessageId: PR_MTP_E_SERVER_SERVICE_SPECIFIC
 *
 * MessageText:
 *
 * An error specific to the service has occurred.
 *
 */
#define PR_MTP_E_SERVER_SERVICE_SPECIFIC    (0x8004C604L)

/*
 * MessageId: PR_MTP_E_SERVER_DOMAIN_REQUIRED
 *
 * MessageText:
 *
 * A Domain certificate is required.
 *
 */
#define PR_MTP_E_SERVER_DOMAIN_REQUIRED     (0x8004C605L)

/*
 * MessageId: PR_MTP_E_SERVER_RENEW_DOMAIN
 *
 * MessageText:
 *
 * The Domain certificate needs to be renewed.
 *
 */
#define PR_MTP_E_SERVER_RENEW_DOMAIN        (0x8004C606L)

/*
 * MessageId: PR_MTP_E_SERVER_UNKNOWN_METERINGID
 *
 * MessageText:
 *
 * The metering identifier is unknown.
 *
 */
#define PR_MTP_E_SERVER_UNKNOWN_METERINGID  (0x8004C607L)

/*
 * MessageId: PR_MTP_E_SERVER_COMPUTER_LIMIT_REACHED
 *
 * MessageText:
 *
 * The computer limit for the domain has been reached.
 *
 */
#define PR_MTP_E_SERVER_COMPUTER_LIMIT_REACHED (0x8004C608L)

/*
 * MessageId: PR_MTP_E_SERVER_PROTOCOL_FALLBACK
 *
 * MessageText:
 *
 * The client should fallback to the V2 license acquisition protocol.
 *
 */
#define PR_MTP_E_SERVER_PROTOCOL_FALLBACK   (0x8004C609L)

/*
 * MessageId: PR_MTP_E_SERVER_NOT_A_MEMBER
 *
 * MessageText:
 *
 * The client was removed from the domain in an offline fashion and thus still has a domain cert, but not a valid domain membership.
 *
 */
#define PR_MTP_E_SERVER_NOT_A_MEMBER        (0x8004C60AL)

/*
 * MessageId: PR_MTP_E_SERVER_PROTOCOL_VERSION_MISMATCH
 *
 * MessageText:
 *
 * The protocol version specified was not supported by the server.
 *
 */
#define PR_MTP_E_SERVER_PROTOCOL_VERSION_MISMATCH (0x8004C60BL)

/*
 * MessageId: PR_MTP_E_SERVER_UNKNOWN_ACCOUNTID
 *
 * MessageText:
 *
 * The account identifier is unknown.
 *
 */
#define PR_MTP_E_SERVER_UNKNOWN_ACCOUNTID   (0x8004C60CL)

/*
 * MessageId: PR_MTP_E_SERVER_PROTOCOL_REDIRECT
 *
 * MessageText:
 *
 * The account identifier is unknown.
 *
 */
#define PR_MTP_E_SERVER_PROTOCOL_REDIRECT   (0x8004C60DL)

/* ------------------------------------------------------------
** PR_MTP_E_BASECODE + 0x680 - PR_MTP_E_BASECODE + 0x6ff (0x8004c680-0x8004c6ff)
** are reserved for DRM Services.
**
** See multimedia\common\services\inc\svcerrors.h for Services error codes.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_SERVICES_BASECODE     (PR_MTP_E_BASECODE + 0x680)

/* ------------------------------------------------------------
**
** License acquisition protocol errors: error codes from PR_MTP_E_BASECODE+0x700
** to PR_MTP_E_BASECODE+0x77F, 0x8004c700-0x8004c77f.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_LICACQ_BASECODE       PR_MTP_E_BASECODE + 0x700

/*
 * MessageId: PR_MTP_E_LICACQ_TOO_MANY_LICENSES
 *
 * MessageText:
 *
 * There are too many licenses in the license response.
 *
 */
#define PR_MTP_E_LICACQ_TOO_MANY_LICENSES   (0x8004C700L)

/*
 * MessageId: PR_MTP_E_LICACQ_ACK_TRANSACTIONID_TOO_BIG
 *
 * MessageText:
 *
 * The Transaction ID specified by the server exceeds the allocated buffer.
 *
 */
#define PR_MTP_E_LICACQ_ACK_TRANSACTIONID_TOO_BIG (0x8004C701L)

/*
 * MessageId: PR_MTP_E_LICACQ_ACK_MESSAGE_NOT_CREATED
 *
 * MessageText:
 *
 * The license acquisition acknowledgement message could not be created.
 *
 */
#define PR_MTP_E_LICACQ_ACK_MESSAGE_NOT_CREATED (0x8004C702L)

/* ------------------------------------------------------------
**
** PlayReady initiator format errors: error codes from PR_MTP_E_BASECODE+0x780
** to PR_MTP_E_BASECODE+0x7FF, 0x8004c780-0x8004c7ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_INITIATORS_BASECODE      PR_MTP_E_BASECODE + 0x780

/*
 * MessageId: PR_MTP_E_INITIATORS_UNKNOWN_TYPE
 *
 * MessageText:
 *
 * The initiator type is unknown.
 *
 */
#define PR_MTP_E_INITIATORS_UNKNOWN_TYPE    (0x8004C780L)

/*
 * MessageId: PR_MTP_E_INITIATORS_INVALID_SERVICEID
 *
 * MessageText:
 *
 * The service ID data is not valid.
 *
 */
#define PR_MTP_E_INITIATORS_INVALID_SERVICEID (0x8004C781L)

/*
 * MessageId: PR_MTP_E_INITIATORS_INVALID_ACCOUNTID
 *
 * MessageText:
 *
 * The account ID data is not valid.
 *
 */
#define PR_MTP_E_INITIATORS_INVALID_ACCOUNTID (0x8004C782L)

/*
 * MessageId: PR_MTP_E_INITIATORS_INVALID_MID
 *
 * MessageText:
 *
 * The account ID data is not valid.
 *
 */
#define PR_MTP_E_INITIATORS_INVALID_MID     (0x8004C783L)

/*
 * MessageId: PR_MTP_E_INITIATORS_MISSING_DC_URL
 *
 * MessageText:
 *
 * Domain Controller URL is missing.
 *
 */
#define PR_MTP_E_INITIATORS_MISSING_DC_URL  (0x8004C784L)

/*
 * MessageId: PR_MTP_E_INITIATORS_MISSING_CONTENT_HEADER
 *
 * MessageText:
 *
 * Content header is missing.
 *
 */
#define PR_MTP_E_INITIATORS_MISSING_CONTENT_HEADER (0x8004C785L)

/*
 * MessageId: PR_MTP_E_INITIATORS_MISSING_LAURL_IN_CONTENT_HEADER
 *
 * MessageText:
 *
 * Missing license acquisition URL in content header.
 *
 */
#define PR_MTP_E_INITIATORS_MISSING_LAURL_IN_CONTENT_HEADER (0x8004C786L)

/*
 * MessageId: PR_MTP_E_INITIATORS_MISSING_METERCERT_URL
 *
 * MessageText:
 *
 * Meter certificate server URL is missing.
 *
 */
#define PR_MTP_E_INITIATORS_MISSING_METERCERT_URL (0x8004C787L)

/* ------------------------------------------------------------
**
** Binary certificate errors: error codes from PR_MTP_E_BASECODE+0x800
** to PR_MTP_E_BASECODE+0x8FF, 0x8004c800-0x8004c8ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_BCERT_BASECODE     PR_MTP_E_BASECODE + 0x800

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_SIGNATURE_TYPE
 *
 * MessageText:
 *
 * An invalid signature type was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_SIGNATURE_TYPE (0x8004C800L)

/*
 * MessageId: PR_MTP_E_BCERT_CHAIN_TOO_DEEP
 *
 * MessageText:
 *
 * There are, or there would be, too many certificates in the certificate chain
 *
 */
#define PR_MTP_E_BCERT_CHAIN_TOO_DEEP       (0x8004C801L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_CERT_TYPE
 *
 * MessageText:
 *
 * An invalid certificate type was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_CERT_TYPE    (0x8004C802L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_FEATURE
 *
 * MessageText:
 *
 * An invalid feature entry was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_FEATURE      (0x8004C803L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_KEY_USAGE
 *
 * MessageText:
 *
 * An invalid public key usage was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_KEY_USAGE    (0x8004C804L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_SECURITY_VERSION
 *
 * MessageText:
 *
 * An invalid Indiv Box security version was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_SECURITY_VERSION (0x8004C805L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_KEY_TYPE
 *
 * MessageText:
 *
 * An invalid public key type was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_KEY_TYPE     (0x8004C806L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_KEY_LENGTH
 *
 * MessageText:
 *
 * An invalid public key length was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_KEY_LENGTH   (0x8004C807L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_MAX_LICENSE_SIZE
 *
 * MessageText:
 *
 * An invalid maximum license size value was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_MAX_LICENSE_SIZE (0x8004C808L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_MAX_HEADER_SIZE
 *
 * MessageText:
 *
 * An invalid maximum license header size value was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_MAX_HEADER_SIZE (0x8004C809L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_MAX_LICENSE_CHAIN_DEPTH
 *
 * MessageText:
 *
 * An invalid maximum license chain depth was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_MAX_LICENSE_CHAIN_DEPTH (0x8004C80AL)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_SECURITY_LEVEL
 *
 * MessageText:
 *
 * An invalid security level was encountered
 *
 */
#define PR_MTP_E_BCERT_INVALID_SECURITY_LEVEL (0x8004C80BL)

/*
 * MessageId: PR_MTP_E_BCERT_PRIVATE_KEY_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A private key for signing the certificate was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_PRIVATE_KEY_NOT_SPECIFIED (0x8004C80CL)

/*
 * MessageId: PR_MTP_E_BCERT_ISSUER_KEY_NOT_SPECIFIED
 *
 * MessageText:
 *
 * An issuer key was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_ISSUER_KEY_NOT_SPECIFIED (0x8004C80DL)

/*
 * MessageId: PR_MTP_E_BCERT_ACCOUNT_ID_NOT_SPECIFIED
 *
 * MessageText:
 *
 * An account ID was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_ACCOUNT_ID_NOT_SPECIFIED (0x8004C80EL)

/*
 * MessageId: PR_MTP_E_BCERT_SERVICE_ID_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A service provider ID was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_SERVICE_ID_NOT_SPECIFIED (0x8004C80FL)

/*
 * MessageId: PR_MTP_E_BCERT_CLIENT_ID_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A client ID was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_CLIENT_ID_NOT_SPECIFIED (0x8004C810L)

/*
 * MessageId: PR_MTP_E_BCERT_DOMAIN_URL_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A domain URL was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_DOMAIN_URL_NOT_SPECIFIED (0x8004C811L)

/*
 * MessageId: PR_MTP_E_BCERT_DOMAIN_URL_TOO_LONG
 *
 * MessageText:
 *
 * The domain URL contains too many ASCII characters
 *
 */
#define PR_MTP_E_BCERT_DOMAIN_URL_TOO_LONG  (0x8004C812L)

/*
 * MessageId: PR_MTP_E_BCERT_HARDWARE_ID_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A hardware ID was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_HARDWARE_ID_NOT_SPECIFIED (0x8004C813L)

/*
 * MessageId: PR_MTP_E_BCERT_HARDWARE_ID_TOO_LONG
 *
 * MessageText:
 *
 * A hardware ID is longer than the maximum supported bytes
 *
 */
#define PR_MTP_E_BCERT_HARDWARE_ID_TOO_LONG (0x8004C814L)

/*
 * MessageId: PR_MTP_E_BCERT_SERIAL_NUM_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A device serial number was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_SERIAL_NUM_NOT_SPECIFIED (0x8004C815L)

/*
 * MessageId: PR_MTP_E_BCERT_CERT_ID_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A certificate ID was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_CERT_ID_NOT_SPECIFIED (0x8004C816L)

/*
 * MessageId: PR_MTP_E_BCERT_PUBLIC_KEY_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A public key for the certificate was not provided to the builder or not found by the parser
 *
 */
#define PR_MTP_E_BCERT_PUBLIC_KEY_NOT_SPECIFIED (0x8004C817L)

/*
 * MessageId: PR_MTP_E_BCERT_KEY_USAGES_NOT_SPECIFIED
 *
 * MessageText:
 *
 * The public key usage information was not provided to the builder or not found by the parser
 *
 */
#define PR_MTP_E_BCERT_KEY_USAGES_NOT_SPECIFIED (0x8004C818L)

/*
 * MessageId: PR_MTP_E_BCERT_STRING_NOT_NULL_TERMINATED
 *
 * MessageText:
 *
 * Data string is not null-teminated
 *
 */
#define PR_MTP_E_BCERT_STRING_NOT_NULL_TERMINATED (0x8004C819L)

/*
 * MessageId: PR_MTP_E_BCERT_OBJECTHEADER_LEN_TOO_BIG
 *
 * MessageText:
 *
 * Object length in object header is too big
 *
 */
#define PR_MTP_E_BCERT_OBJECTHEADER_LEN_TOO_BIG (0x8004C81AL)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_ISSUERKEY_LENGTH
 *
 * MessageText:
 *
 * IssuerKey Length value is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_ISSUERKEY_LENGTH (0x8004C81BL)

/*
 * MessageId: PR_MTP_E_BCERT_BASICINFO_CERT_EXPIRED
 *
 * MessageText:
 *
 * Certificate is expired
 *
 */
#define PR_MTP_E_BCERT_BASICINFO_CERT_EXPIRED (0x8004C81CL)

/*
 * MessageId: PR_MTP_E_BCERT_UNEXPECTED_OBJECT_HEADER
 *
 * MessageText:
 *
 * Object header has unexpected values
 *
 */
#define PR_MTP_E_BCERT_UNEXPECTED_OBJECT_HEADER (0x8004C81DL)

/*
 * MessageId: PR_MTP_E_BCERT_ISSUERKEY_KEYINFO_MISMATCH
 *
 * MessageText:
 *
 * The cert's Issuer Key does not match key info in the next cert
 *
 */
#define PR_MTP_E_BCERT_ISSUERKEY_KEYINFO_MISMATCH (0x8004C81EL)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_MAX_KEY_USAGES
 *
 * MessageText:
 *
 * Number of key usage entries is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_MAX_KEY_USAGES (0x8004C81FL)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_MAX_FEATURES
 *
 * MessageText:
 *
 * Number of features is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_MAX_FEATURES (0x8004C820L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_CHAIN_HEADER_TAG
 *
 * MessageText:
 *
 * Cert chain header tag is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_CHAIN_HEADER_TAG (0x8004C821L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_CHAIN_VERSION
 *
 * MessageText:
 *
 * Cert chain version is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_CHAIN_VERSION (0x8004C822L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_CHAIN_LENGTH
 *
 * MessageText:
 *
 * Cert chain length value is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_CHAIN_LENGTH (0x8004C823L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_CERT_HEADER_TAG
 *
 * MessageText:
 *
 * Cert header tag is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_CERT_HEADER_TAG (0x8004C824L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_CERT_VERSION
 *
 * MessageText:
 *
 * Cert version is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_CERT_VERSION (0x8004C825L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_CERT_LENGTH
 *
 * MessageText:
 *
 * Cert length value is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_CERT_LENGTH  (0x8004C826L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_SIGNEDCERT_LENGTH
 *
 * MessageText:
 *
 * Length of signed portion of certificate is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_SIGNEDCERT_LENGTH (0x8004C827L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_PLATFORM_IDENTIFIER
 *
 * MessageText:
 *
 * An invalid Platform Identifier was specified
 *
 */
#define PR_MTP_E_BCERT_INVALID_PLATFORM_IDENTIFIER (0x8004C828L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_NUMBER_EXTDATARECORDS
 *
 * MessageText:
 *
 * An invalid number of extended data records
 *
 */
#define PR_MTP_E_BCERT_INVALID_NUMBER_EXTDATARECORDS (0x8004C829L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_EXTDATARECORD
 *
 * MessageText:
 *
 * An invalid extended data record
 *
 */
#define PR_MTP_E_BCERT_INVALID_EXTDATARECORD (0x8004C82AL)

/*
 * MessageId: PR_MTP_BCERT_EXTDATA_LENGTH_MUST_PRESENT
 *
 * MessageText:
 *
 * Extended data record length must be present.
 *
 */
#define PR_MTP_BCERT_EXTDATA_LENGTH_MUST_PRESENT (0x8004C82BL)

/*
 * MessageId: PR_MTP_BCERT_EXTDATA_PRIVKEY_MUST_PRESENT
 *
 * MessageText:
 *
 * Extended data record length must be present.
 *
 */
#define PR_MTP_BCERT_EXTDATA_PRIVKEY_MUST_PRESENT (0x8004C82CL)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_EXTDATA_LENGTH
 *
 * MessageText:
 *
 * Calculated and written extended data object lengths do not match.
 *
 */
#define PR_MTP_E_BCERT_INVALID_EXTDATA_LENGTH (0x8004C82DL)

/*
 * MessageId: PR_MTP_E_BCERT_EXTDATA_IS_NOT_PROVIDED
 *
 * MessageText:
 *
 * Extended data is not provided, the cert builder cannot write it.
 *
 */
#define PR_MTP_E_BCERT_EXTDATA_IS_NOT_PROVIDED (0x8004C82EL)

/*
 * MessageId: PR_MTP_E_BCERT_HWIDINFO_IS_MISSING
 *
 * MessageText:
 *
 * The PC certificate is correct but is not ready to use because has no HWID information
 *
 */
#define PR_MTP_E_BCERT_HWIDINFO_IS_MISSING  (0x8004C82FL)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_EXTDATA_SIGNED_LENGTH
 *
 * MessageText:
 *
 * Length of signed portion of extended data info is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_EXTDATA_SIGNED_LENGTH (0x8004C830L)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_EXTDATA_RECORD_TYPE
 *
 * MessageText:
 *
 * Extended data record type is invalid
 *
 */
#define PR_MTP_E_BCERT_INVALID_EXTDATA_RECORD_TYPE (0x8004C831L)

/*
 * MessageId: PR_MTP_E_BCERT_EXTDATAFLAG_CERT_TYPE_MISMATCH
 *
 * MessageText:
 *
 * Certificate of this type cannot have extended data flag set
 *
 */
#define PR_MTP_E_BCERT_EXTDATAFLAG_CERT_TYPE_MISMATCH (0x8004C832L)

/*
 * MessageId: PR_MTP_E_BCERT_METERING_ID_NOT_SPECIFIED
 *
 * MessageText:
 *
 * An metering ID was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_METERING_ID_NOT_SPECIFIED (0x8004C833L)

/*
 * MessageId: PR_MTP_E_BCERT_METERING_URL_NOT_SPECIFIED
 *
 * MessageText:
 *
 * A metering URL was not provided to the builder
 *
 */
#define PR_MTP_E_BCERT_METERING_URL_NOT_SPECIFIED (0x8004C834L)

/*
 * MessageId: PR_MTP_E_BCERT_METERING_URL_TOO_LONG
 *
 * MessageText:
 *
 * The metering URL contains too many ASCII characters
 *
 */
#define PR_MTP_E_BCERT_METERING_URL_TOO_LONG (0x8004C835L)

/*
 * MessageId: PR_MTP_E_BCERT_VERIFICATION_ERRORS
 *
 * MessageText:
 *
 * Verification errors are found while parsing cert chain
 *
 */
#define PR_MTP_E_BCERT_VERIFICATION_ERRORS  (0x8004C836L)

/*
 * MessageId: PR_MTP_E_BCERT_REQUIRED_KEYUSAGE_MISSING
 *
 * MessageText:
 *
 * Required key usage is missing
 *
 */
#define PR_MTP_E_BCERT_REQUIRED_KEYUSAGE_MISSING (0x8004C837L)

/*
 * MessageId: PR_MTP_E_BCERT_NO_PUBKEY_WITH_REQUESTED_KEYUSAGE
 *
 * MessageText:
 *
 * The certificate does not contain a public key with the requested key usage
 *
 */
#define PR_MTP_E_BCERT_NO_PUBKEY_WITH_REQUESTED_KEYUSAGE (0x8004C838L)

/*
 * MessageId: PR_MTP_E_BCERT_MANUFACTURER_STRING_TOO_LONG
 *
 * MessageText:
 *
 * The manufacturer string is too long
 *
 */
#define PR_MTP_E_BCERT_MANUFACTURER_STRING_TOO_LONG (0x8004C839L)

/*
 * MessageId: PR_MTP_E_BCERT_TOO_MANY_PUBLIC_KEYS
 *
 * MessageText:
 *
 * There are too many public keys in the certificate
 *
 */
#define PR_MTP_E_BCERT_TOO_MANY_PUBLIC_KEYS (0x8004C83AL)

/*
 * MessageId: PR_MTP_E_BCERT_OBJECTHEADER_LEN_TOO_SMALL
 *
 * MessageText:
 *
 * Object length in object header is too small
 *
 */
#define PR_MTP_E_BCERT_OBJECTHEADER_LEN_TOO_SMALL (0x8004C83BL)

/*
 * MessageId: PR_MTP_E_BCERT_INVALID_WARNING_DAYS
 *
 * MessageText:
 *
 * An invalid server certificate expiration warning days. Warning days must be greater than zero.
 *
 */
#define PR_MTP_E_BCERT_INVALID_WARNING_DAYS (0x8004C83CL)

/* ------------------------------------------------------------
**
** XML Signature/Encryption errors: error codes from PR_MTP_E_BASECODE+0x900
** to PR_MTP_E_BASECODE+0x9FF, 0x8004c900-0x8004c9ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_XMLSIG_BASECODE       PR_MTP_E_BASECODE + 0x900

/*
 * MessageId: PR_MTP_E_XMLSIG_ECDSA_VERIFY_FAILURE
 *
 * MessageText:
 *
 * Error in ECDSA signature verification.
 *
 */
#define PR_MTP_E_XMLSIG_ECDSA_VERIFY_FAILURE (0x8004C900L)

/*
 * MessageId: PR_MTP_E_XMLSIG_SHA_VERIFY_FAILURE
 *
 * MessageText:
 *
 * Error in SHA verification.
 *
 */
#define PR_MTP_E_XMLSIG_SHA_VERIFY_FAILURE  (0x8004C901L)

/*
 * MessageId: PR_MTP_E_XMLSIG_FORMAT
 *
 * MessageText:
 *
 * The format of XML signature or encryption segment is incorrect.
 *
 */
#define PR_MTP_E_XMLSIG_FORMAT              (0x8004C902L)

/*
 * MessageId: PR_MTP_E_XMLSIG_PUBLIC_KEY_ID
 *
 * MessageText:
 *
 * Invalud pre-shared public key ID.
 *
 */
#define PR_MTP_E_XMLSIG_PUBLIC_KEY_ID       (0x8004C903L)

/*
 * MessageId: PR_MTP_E_XMLSIG_INVALID_KEY_FORMAT
 *
 * MessageText:
 *
 * Invalid type of public/private key format.
 *
 */
#define PR_MTP_E_XMLSIG_INVALID_KEY_FORMAT  (0x8004C904L)

/*
 * MessageId: PR_MTP_E_XMLSIG_SHA_HASH_SIZE
 *
 * MessageText:
 *
 * Size of hash is unexpected.
 *
 */
#define PR_MTP_E_XMLSIG_SHA_HASH_SIZE       (0x8004C905L)

/*
 * MessageId: PR_MTP_E_XMLSIG_ECDSA_SIGNATURE_SIZE
 *
 * MessageText:
 *
 * Size of ECDSA signature is unexpected.
 *
 */
#define PR_MTP_E_XMLSIG_ECDSA_SIGNATURE_SIZE (0x8004C906L)

/* ------------------------------------------------------------
**
** UTF8 encoding errors: error codes from PR_MTP_E_BASECODE+0xA00
** to PR_MTP_E_BASECODE+0xAFF, 0x8004ca00-0x8004caff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_UTF_BASECODE       PR_MTP_E_BASECODE + 0xa00

/*
 * MessageId: PR_MTP_E_UTF_UNEXPECTED_END
 *
 * MessageText:
 *
 * Unexpected end of data in the middle of multibyte character.
 *
 */
#define PR_MTP_E_UTF_UNEXPECTED_END         (0x8004CA00L)

/*
 * MessageId: PR_MTP_E_UTF_INVALID_CODE
 *
 * MessageText:
 *
 * UTF character maps into a code with invalid value.
 *
 */
#define PR_MTP_E_UTF_INVALID_CODE           (0x8004CA01L)

/* ------------------------------------------------------------
**
** XML SOAP errors: error codes from PR_MTP_E_BASECODE+0xB00
** to PR_MTP_E_BASECODE+0xBFF, 0x8004cb00-0x8004cbff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_SOAPXML_BASECODE       PR_MTP_E_BASECODE + 0xb00

/*
 * MessageId: PR_MTP_E_SOAPXML_INVALID_STATUS_CODE
 *
 * MessageText:
 *
 * Status code contained in the server error response is invalid.
 *
 */
#define PR_MTP_E_SOAPXML_INVALID_STATUS_CODE (0x8004CB00L)

/*
 * MessageId: PR_MTP_E_SOAPXML_XML_FORMAT
 *
 * MessageText:
 *
 * Cannot parse out expected XML node.
 *
 */
#define PR_MTP_E_SOAPXML_XML_FORMAT         (0x8004CB01L)

/*
 * MessageId: PR_MTP_E_SOAPXML_WRONG_MESSAGE_TYPE
 *
 * MessageText:
 *
 * The message type associated with the soap message is wrong.
 *
 */
#define PR_MTP_E_SOAPXML_WRONG_MESSAGE_TYPE (0x8004CB02L)

/*
 * MessageId: PR_MTP_E_SOAPXML_SIGNATURE_MISSING
 *
 * MessageText:
 *
 * The message did not have a signature and needed one
 *
 */
#define PR_MTP_E_SOAPXML_SIGNATURE_MISSING  (0x8004CB03L)

/*
 * MessageId: PR_MTP_E_SOAPXML_PROTOCOL_NOT_SUPPORTED
 *
 * MessageText:
 *
 * The requested protocol is not supported by the DRM SOAP parser.
 *
 */
#define PR_MTP_E_SOAPXML_PROTOCOL_NOT_SUPPORTED (0x8004CB04L)

/* ------------------------------------------------------------
**
** Generic crypto errors: error codes from PR_MTP_E_BASECODE+0xC00
** to PR_MTP_E_BASECODE+0xCFF, 0x8004cc00-0x8004ccff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_CRYPTO_BASECODE       PR_MTP_E_BASECODE + 0xc00

/*
 * MessageId: PR_MTP_E_CRYPTO_PUBLIC_KEY_NOT_MATCH
 *
 * MessageText:
 *
 * The public key associated with an encrypted domain private from the server does not match any public key on the device.
 *
 */
#define PR_MTP_E_CRYPTO_PUBLIC_KEY_NOT_MATCH (0x8004CC00L)

/* ------------------------------------------------------------
**
** Secure tracing errors: error codes from PR_MTP_E_BASECODE+0xD00
** to PR_MTP_E_BASECODE+0xDFF, 0x8004cd00-0x8004cdff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_SECURETRACE_BASECODE       PR_MTP_E_BASECODE + 0xd00

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_BAD_GLOBAL_DATA_POINTER
 *
 * MessageText:
 *
 * The secure trace global data pointer is NULL
 *
 */
#define PR_MTP_E_SECURE_TRACE_BAD_GLOBAL_DATA_POINTER (0x8004CD00L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_INVALID_GLOBAL_DATA
 *
 * MessageText:
 *
 * The secure trace global data structure is invalid
 *
 */
#define PR_MTP_E_SECURE_TRACE_INVALID_GLOBAL_DATA (0x8004CD01L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_FORMATTING_ERROR
 *
 * MessageText:
 *
 * An error occured in formatting the trace message
 *
 */
#define PR_MTP_E_SECURE_TRACE_FORMATTING_ERROR (0x8004CD02L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_BAD_SCHEME_DATA_POINTER
 *
 * MessageText:
 *
 * A secure trace scheme data pointer is NULL
 *
 */
#define PR_MTP_E_SECURE_TRACE_BAD_SCHEME_DATA_POINTER (0x8004CD03L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_BAD_PER_THREAD_AES_DATA_POINTER
 *
 * MessageText:
 *
 * The secure trace per thread AES data pointer is NULL
 *
 */
#define PR_MTP_E_SECURE_TRACE_BAD_PER_THREAD_AES_DATA_POINTER (0x8004CD04L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_BAD_PER_THREAD_AES_BUFFER_POINTER
 *
 * MessageText:
 *
 * A secure trace per thread AES buffer pointer is NULL
 *
 */
#define PR_MTP_E_SECURE_TRACE_BAD_PER_THREAD_AES_BUFFER_POINTER (0x8004CD05L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_AES_INSUFFICIENT_BUFFER
 *
 * MessageText:
 *
 * There is no space left in the secure trace AES buffer
 *
 */
#define PR_MTP_E_SECURE_TRACE_AES_INSUFFICIENT_BUFFER (0x8004CD06L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_VERSION_MISMATCH
 *
 * MessageText:
 *
 * All drm dlls do not agree on the same secure trace version
 *
 */
#define PR_MTP_E_SECURE_TRACE_VERSION_MISMATCH (0x8004CD07L)

/*
 * MessageId: PR_MTP_E_SECURE_TRACE_UNEXPECTED_ERROR
 *
 * MessageText:
 *
 * An expected error was encountered in secure tracing system
 *
 */
#define PR_MTP_E_SECURE_TRACE_UNEXPECTED_ERROR (0x8004CD08L)

/* ------------------------------------------------------------
**
** NDT/NDR results: error codes from PR_MTP_E_BASECODE+0xE00
** to PR_MTP_E_BASECODE+0xEFF, 0x8004ce00-0x8004ceff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_ND_BASECODE           PR_MTP_E_BASECODE + 0xE00

/*
 * MessageId: PR_MTP_E_ND_MUST_REVALIDATE
 *
 * MessageText:
 *
 * The client must be revalidated before executing the intended operation.
 *
 */
#define PR_MTP_E_ND_MUST_REVALIDATE         (0x8004CE00L)

/*
 * MessageId: PR_MTP_E_ND_INVALID_MESSAGE
 *
 * MessageText:
 *
 * A received message is garbled.
 *
 */
#define PR_MTP_E_ND_INVALID_MESSAGE         (0x8004CE01L)

/*
 * MessageId: PR_MTP_E_ND_INVALID_MESSAGE_TYPE
 *
 * MessageText:
 *
 * A received message contains an invalid message type.
 *
 */
#define PR_MTP_E_ND_INVALID_MESSAGE_TYPE    (0x8004CE02L)

/*
 * MessageId: PR_MTP_E_ND_INVALID_MESSAGE_VERSION
 *
 * MessageText:
 *
 * A received message contains an invalid message version.
 *
 */
#define PR_MTP_E_ND_INVALID_MESSAGE_VERSION (0x8004CE03L)

/*
 * MessageId: PR_MTP_E_ND_INVALID_SESSION
 *
 * MessageText:
 *
 * The requested session is invalid.
 *
 */
#define PR_MTP_E_ND_INVALID_SESSION         (0x8004CE04L)

/*
 * MessageId: PR_MTP_E_ND_MEDIA_SESSION_LIMIT_REACHED
 *
 * MessageText:
 *
 * A new session cannot be opened because the maximum number of sessions has already been opened.
 *
 */
#define PR_MTP_E_ND_MEDIA_SESSION_LIMIT_REACHED (0x8004CE05L)

/*
 * MessageId: PR_MTP_E_ND_UNABLE_TO_VERIFY_PROXIMITY
 *
 * MessageText:
 *
 * The proximity detection procedure could not confirm that the receiver is near the transmitter in the network.
 *
 */
#define PR_MTP_E_ND_UNABLE_TO_VERIFY_PROXIMITY (0x8004CE06L)

/*
 * MessageId: PR_MTP_E_ND_INVALID_PROXIMITY_RESPONSE
 *
 * MessageText:
 *
 * The response to the proximity detection challenge is invalid.
 *
 */
#define PR_MTP_E_ND_INVALID_PROXIMITY_RESPONSE (0x8004CE07L)

/*
 * MessageId: PR_MTP_E_ND_DEVICE_LIMIT_REACHED
 *
 * MessageText:
 *
 * The maximum number of devices in use has been reached. Unable to open additional devices.
 *
 */
#define PR_MTP_E_ND_DEVICE_LIMIT_REACHED    (0x8004CE08L)

/*
 * MessageId: PR_MTP_E_ND_BAD_REQUEST
 *
 * MessageText:
 *
 * The message format is invalid.
 *
 */
#define PR_MTP_E_ND_BAD_REQUEST             (0x8004CE09L)

/*
 * MessageId: PR_MTP_E_ND_FAILED_SEEK
 *
 * MessageText:
 *
 * It is not possible to seek to the specified mark-in point.
 *
 */
#define PR_MTP_E_ND_FAILED_SEEK             (0x8004CE0AL)

/*
 * MessageId: PR_MTP_E_ND_INVALID_CONTEXT
 *
 * MessageText:
 *
 * Manager context or at least one of it's children is missing (or corrupt).
 *
 */
#define PR_MTP_E_ND_INVALID_CONTEXT         (0x8004CE0BL)

/* ------------------------------------------------------------
**
** ASF results: error codes from PR_MTP_E_BASECODE+0xF00
** to PR_MTP_E_BASECODE+0xFFF, 0x8004ce00-0x8004cfff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_ASF_BASECODE           PR_MTP_E_BASECODE + 0xF00

/* ASF Parsing Errors */
/* ------------------ */

/*
 * MessageId: PR_MTP_E_ASF_BAD_ASF_HEADER
 *
 * MessageText:
 *
 * The ASF file has a bad ASF header.
 *
 */
#define PR_MTP_E_ASF_BAD_ASF_HEADER         (0x8004CF00L)

/*
 * MessageId: PR_MTP_E_ASF_BAD_PACKET_HEADER
 *
 * MessageText:
 *
 * The ASF file has a bad packet header.
 *
 */
#define PR_MTP_E_ASF_BAD_PACKET_HEADER      (0x8004CF01L)

/*
 * MessageId: PR_MTP_E_ASF_BAD_PAYLOAD_HEADER
 *
 * MessageText:
 *
 * The ASF file has a bad payload header.
 *
 */
#define PR_MTP_E_ASF_BAD_PAYLOAD_HEADER     (0x8004CF02L)

/*
 * MessageId: PR_MTP_E_ASF_BAD_DATA_HEADER
 *
 * MessageText:
 *
 * The ASF file has a bad data header.
 *
 */
#define PR_MTP_E_ASF_BAD_DATA_HEADER        (0x8004CF03L)

/*
 * MessageId: PR_MTP_E_ASF_INVALID_OPERATION
 *
 * MessageText:
 *
 * The intended operation is invalid given the current processing state of the ASF file.
 *
 */
#define PR_MTP_E_ASF_INVALID_OPERATION      (0x8004CF04L)

/*
 * MessageId: PR_MTP_E_ASF_AES_PAYLOAD_FOUND
 *
 * MessageText:
 *
 * ND payload extension system found; the file may be encrypted with AES already.
 *
 */
#define PR_MTP_E_ASF_AES_PAYLOAD_FOUND      (0x8004CF05L)

/* ASF Muxing Errors */
/* ----------------- */

/*
 * MessageId: PR_MTP_E_ASF_INVALID_DATA
 *
 * MessageText:
 *
 * The packet is overstuffed with data.
 *
 */
#define PR_MTP_E_ASF_INVALID_DATA           (0x8004CF20L)

/*
 * MessageId: PR_MTP_E_ASF_TOO_MANY_PAYLOADS
 *
 * MessageText:
 *
 * The number of payloads in the packet is greater than the maximum allowed.
 *
 */
#define PR_MTP_E_ASF_TOO_MANY_PAYLOADS      (0x8004CF21L)

/*
 * MessageId: PR_MTP_E_ASF_BANDWIDTH_OVERRUN
 *
 * MessageText:
 *
 * An object is overflowing the leaky bucket.
 *
 */
#define PR_MTP_E_ASF_BANDWIDTH_OVERRUN      (0x8004CF22L)

/*
 * MessageId: PR_MTP_E_ASF_INVALID_STREAM_NUMBER
 *
 * MessageText:
 *
 * The stream number is invalid; it is either zero, greater than the maximum value allowed, or has no associated data.
 *
 */
#define PR_MTP_E_ASF_INVALID_STREAM_NUMBER  (0x8004CF23L)

/*
 * MessageId: PR_MTP_E_ASF_LATE_SAMPLE
 *
 * MessageText:
 *
 * A sample was encountered with a presentation time outside of the mux's send window.
 *
 */
#define PR_MTP_E_ASF_LATE_SAMPLE            (0x8004CF24L)

/*
 * MessageId: PR_MTP_E_ASF_NOT_ACCEPTING
 *
 * MessageText:
 *
 * The sample does not fit in the remaining payload space.
 *
 */
#define PR_MTP_E_ASF_NOT_ACCEPTING          (0x8004CF25L)

/*
 * MessageId: PR_MTP_E_ASF_UNEXPECTED
 *
 * MessageText:
 *
 * An unexpected error occurred.
 *
 */
#define PR_MTP_E_ASF_UNEXPECTED             (0x8004CF26L)

/* ------------------------------------------------------------
**
** Nonce store errors: error codes from PR_MTP_E_BASECODE+0x1000
** to PR_MTP_E_BASECODE+0x10FF, 0x8004d000-0x8004d0ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_NONCE_STORE_BASECODE       PR_MTP_E_BASECODE + 0x1000

/*
 * MessageId: PR_MTP_E_NONCE_STORE_TOKEN_NOT_FOUND
 *
 * MessageText:
 *
 * The matching nonce store token is not found.
 *
 */
#define PR_MTP_E_NONCE_STORE_TOKEN_NOT_FOUND (0x8004D000L)

/*
 * MessageId: PR_MTP_E_NONCE_STORE_OPEN_STORE
 *
 * MessageText:
 *
 * Fail to open nonce store.
 *
 */
#define PR_MTP_E_NONCE_STORE_OPEN_STORE     (0x8004D001L)

/*
 * MessageId: PR_MTP_E_NONCE_STORE_CLOSE_STORE
 *
 * MessageText:
 *
 * Fail to close nonce store.
 *
 */
#define PR_MTP_E_NONCE_STORE_CLOSE_STORE    (0x8004D002L)

/*
 * MessageId: PR_MTP_E_NONCE_STORE_ADD_LICENSE
 *
 * MessageText:
 *
 * There is already a license associated with the nonce store token.
 *
 */
#define PR_MTP_E_NONCE_STORE_ADD_LICENSE    (0x8004D003L)

/* ------------------------------------------------------------
**
** License Generation errors: error codes from PR_MTP_E_BASECODE+0x1100 to
** PR_MTP_E_BASECODE+0x11FF, 0x8004d100-0x8004d1ff.
**
** ------------------------------------------------------------
*/

#define PR_MTP_E_LICGEN_BASECODE                  PR_MTP_E_BASECODE+0x1100

/*
 * MessageId: PR_MTP_E_LICGEN_POLICY_NOT_SUPPORTED
 *
 * MessageText:
 *
 * The license generation policy combination is not supported.
 *
 */
#define PR_MTP_E_LICGEN_POLICY_NOT_SUPPORTED (0x8004D100L)

typedef enum {
	DRM_MTP_FALSE = 0,			  /**<false*/
	DRM_MTP_TRUE = 1,			  /**<true */
} DRM_MTP_BOOL;

typedef enum {
	PR_DRM_LICENSE_STATE_NORIGHT = 0,
	PR_DRM_LICENSE_STATE_UNLIM,
	PR_DRM_LICENSE_STATE_COUNT,
	PR_DRM_LICENSE_STATE_FROM,
	PR_DRM_LICENSE_STATE_UNTIL,
	PR_DRM_LICENSE_STATE_FROM_UNTIL,
	PR_DRM_LICENSE_STATE_COUNT_FROM,
	PR_DRM_LICENSE_STATE_COUNT_UNTIL,
	PR_DRM_LICENSE_STATE_COUNT_FROM_UNTIL,
	PR_DRM_LICENSE_STATE_EXPIRATION_AFTER_FIRSTUSE,
	PR_DRM_LICENSE_STATE_FORCE_SYNC,
} PR_DRM_LICENSE_STATE_CATEGORY;

typedef struct {
	unsigned int MaxCountRemaining;
	unsigned int MaxHoursRemaining;
	unsigned int StartingIndex;
	unsigned int ItemsToProcess;

} PR_SyncListRequestData;

typedef struct {
	/*start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + Sync list challenge) */
	unsigned char *pMtpData;

	/* MTP Data Length = (length of UsbGenericContainerHeader + length of Sync list challenge) */
	unsigned int lenMtpData;

	unsigned int NextStartingIndex;
	unsigned int ItemsProcessed;
} PR_SyncListResponseData;

typedef struct {
	unsigned int OperationCode;
	unsigned int RequestArgument1;
	unsigned int RequestArgument2;
	unsigned int RequestArgument3;
	unsigned int RequestArgument4;
} PR_WMDRMPDRequestData;

typedef struct {
	unsigned int ResponseResult1;
	unsigned int ResponseResult2;
	unsigned int ResponseResult3;
	unsigned int ResponseResult4;
} PR_WMDRMPDResponseData;

typedef struct {
	unsigned char RequestFlags;
	unsigned int AccountID1;
	unsigned int AccountID2;
	unsigned int AccountID3;
	unsigned int AccountID4;
} PR_DomainCertRequestData;

typedef struct {
	unsigned int DevicePropCode;
	unsigned int DataType;
	unsigned char GetSet;
	unsigned long DefaultValue;

	/* start pointer to MTP Data containing (buffer allocation for UsbGenericContainerHeader + current information requested ) */
	unsigned char *pMtpData;

	/* MTP Data Length = (length of UsbGenericContainerHeader + length of current information requested) */
	unsigned int lenMtpData;

	unsigned long GroupCode;

	unsigned char FormFlag;

} PR_DevicePropDesc;

#ifdef __cplusplus
}
#endif
#endif				/* __DRM_PR_MTP_TYPES_H__ */
