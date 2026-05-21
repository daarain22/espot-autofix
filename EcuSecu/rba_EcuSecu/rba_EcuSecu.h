/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_EcuSecu$
* $Class_____:H$
* $Name______:rba_EcuSecu$
* $Variant___:AR40.3.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_ECUSECU_H
#define RBA_ECUSECU_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#include "rba_EcuSecu_CryObj_Cfg.h"         // required for prototype declaration of rba_EcuSecu_Init_Proc()

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

#define RBA_ECUSECU_CKR_OK                                0x00000000
#define RBA_ECUSECU_CKR_CANCEL                            0x00000001
#define RBA_ECUSECU_CKR_HOST_MEMORY                       0x00000002
#define RBA_ECUSECU_CKR_SLOT_ID_INVALID                   0x00000003

/*
**********************************************************************************************************************
* The #defines *_CKx_* are "derived from RSA Security Inc. PKCS #11 Cryptographic Token Interface (Cryptoki)"
* https://www.emc.com/emc-plus/rsa-labs/standards-initiatives/pkcs-11-cryptographic-token-interface-standard.htm
* The disclaimer from RSA Security Inc. allows to use the provided header files or its contents
**********************************************************************************************************************
*/

/* CKR_FLAGS_INVALID was removed for v2.0 */

/* RBA_ECUSECU_CKR_GENERAL_ERROR and RBA_ECUSECU_CKR_FUNCTION_FAILED are new for v2.0 */
#define RBA_ECUSECU_CKR_GENERAL_ERROR                     0x00000005
#define RBA_ECUSECU_CKR_FUNCTION_FAILED                   0x00000006

/* RBA_ECUSECU_CKR_ARGUMENTS_BAD, RBA_ECUSECU_CKR_NO_EVENT, RBA_ECUSECU_CKR_NEED_TO_CREATE_THREADS,
 * and RBA_ECUSECU_CKR_CANT_LOCK are new for v2.01 */
#define RBA_ECUSECU_CKR_ARGUMENTS_BAD                     0x00000007
#define RBA_ECUSECU_CKR_NO_EVENT                          0x00000008
#define RBA_ECUSECU_CKR_NEED_TO_CREATE_THREADS            0x00000009
#define RBA_ECUSECU_CKR_CANT_LOCK                         0x0000000A

#define RBA_ECUSECU_ATTRIBUTE_READ_ONLY                   0x00000010
#define RBA_ECUSECU_CKR_ATTRIBUTE_SENSITIVE               0x00000011
#define RBA_ECUSECU_CKR_ATTRIBUTE_TYPE_INVALID            0x00000012
#define RBA_ECUSECU_CKR_ATTRIBUTE_VALUE_INVALID           0x00000013
#define RBA_ECUSECU_CKR_DATA_INVALID                      0x00000020
#define RBA_ECUSECU_CKR_DATA_LEN_RANGE                    0x00000021
#define RBA_ECUSECU_CKR_DEVICE_ERROR                      0x00000030
#define RBA_ECUSECU_CKR_DEVICE_MEMORY                     0x00000031
#define RBA_ECUSECU_CKR_DEVICE_REMOVED                    0x00000032
#define RBA_ECUSECU_CKR_ENCRYPTED_DATA_INVALID            0x00000040
#define RBA_ECUSECU_CKR_ENCRYPTED_DATA_LEN_RANGE          0x00000041
#define RBA_ECUSECU_CKR_FUNCTION_CANCELED                 0x00000050
#define RBA_ECUSECU_CKR_FUNCTION_NOT_PARALLEL             0x00000051

/* RBA_ECUSECU_CKR_FUNCTION_NOT_SUPPORTED is new for v2.0 */
#define RBA_ECUSECU_CKR_FUNCTION_NOT_SUPPORTED            0x00000054

#define RBA_ECUSECU_CKR_KEY_HANDLE_INVALID                0x00000060

/* CKR_KEY_SENSITIVE was removed for v2.0 */

#define RBA_ECUSECU_CKR_KEY_SIZE_RANGE                    0x00000062
#define RBA_ECUSECU_CKR_KEY_TYPE_INCONSISTENT             0x00000063

/* RBA_ECUSECU_CKR_KEY_NOT_NEEDED, RBA_ECUSECU_CKR_KEY_CHANGED, RBA_ECUSECU_CKR_KEY_NEEDED,
 * RBA_ECUSECU_CKR_KEY_INDIGESTIBLE, RBA_ECUSECU_CKR_KEY_FUNCTION_NOT_PERMITTED,
 * RBA_ECUSECU_CKR_KEY_NOT_WRAPPABLE, and RBA_ECUSECU_CKR_KEY_UNEXTRACTABLE are new for
 * v2.0 */
#define RBA_ECUSECU_CKR_KEY_NOT_NEEDED                    0x00000064
#define RBA_ECUSECU_CKR_KEY_CHANGED                       0x00000065
#define RBA_ECUSECU_CKR_KEY_NEEDED                        0x00000066
#define RBA_ECUSECU_CKR_KEY_INDIGESTIBLE                  0x00000067
#define RBA_ECUSECU_CKR_KEY_FUNCTION_NOT_PERMITTED        0x00000068
#define RBA_ECUSECU_CKR_KEY_NOT_WRAPPABLE                 0x00000069
#define RBA_ECUSECU_CKR_KEY_UNEXTRACTABLE                 0x0000006A

#define RBA_ECUSECU_CKR_MECHANISM_INVALID                 0x00000070
#define RBA_ECUSECU_CKR_MECHANISM_PARAM_INVALID           0x00000071

/* CKR_OBJECT_CLASS_INCONSISTENT and CKR_OBJECT_CLASS_INVALID
 * were removed for v2.0 */
#define RBA_ECUSECU_CKR_OBJECT_HANDLE_INVALID             0x00000082
#define RBA_ECUSECU_CKR_OPERATION_ACTIVE                  0x00000090
#define RBA_ECUSECU_CKR_OPERATION_NOT_INITIALIZED         0x00000091
#define RBA_ECUSECU_CKR_PIN_INCORRECT                     0x000000A0
#define RBA_ECUSECU_CKR_PIN_INVALID                       0x000000A1
#define RBA_ECUSECU_CKR_PIN_LEN_RANGE                     0x000000A2

/* RBA_ECUSECU_CKR_PIN_EXPIRED and RBA_ECUSECU_CKR_PIN_LOCKED are new for v2.0 */
#define RBA_ECUSECU_CKR_PIN_EXPIRED                       0x000000A3
#define RBA_ECUSECU_CKR_PIN_LOCKED                        0x000000A4

#define RBA_ECUSECU_CKR_SESSION_CLOSED                    0x000000B0
#define RBA_ECUSECU_CKR_SESSION_COUNT                     0x000000B1
#define RBA_ECUSECU_CKR_SESSION_HANDLE_INVALID            0x000000B3
#define RBA_ECUSECU_CKR_SESSION_PARALLEL_NOT_SUPPORTED    0x000000B4
#define RBA_ECUSECU_CKR_SESSION_READ_ONLY                 0x000000B5
#define RBA_ECUSECU_CKR_SESSION_EXISTS                    0x000000B6

/* RBA_ECUSECU_CKR_SESSION_READ_ONLY_EXISTS and
 * RBA_ECUSECU_CKR_SESSION_READ_WRITE_SO_EXISTS are new for v2.0 */
#define RBA_ECUSECU_CKR_SESSION_READ_ONLY_EXISTS          0x000000B7
#define RBA_ECUSECU_CKR_SESSION_READ_WRITE_SO_EXISTS      0x000000B8

#define RBA_ECUSECU_CKR_SIGNATURE_INVALID                 0x000000C0
#define RBA_ECUSECU_CKR_SIGNATURE_LEN_RANGE               0x000000C1
#define RBA_ECUSECU_CKR_TEMPLATE_INCOMPLETE               0x000000D0
#define RBA_ECUSECU_CKR_TEMPLATE_INCONSISTENT             0x000000D1
#define RBA_ECUSECU_CKR_TOKEN_NOT_PRESENT                 0x000000E0
#define RBA_ECUSECU_CKR_TOKEN_NOT_RECOGNIZED              0x000000E1
#define RBA_ECUSECU_CKR_TOKEN_WRITE_PROTECTED             0x000000E2
#define RBA_ECUSECU_CKR_UNWRAPPING_KEY_HANDLE_INVALID     0x000000F0
#define RBA_ECUSECU_CKR_UNWRAPPING_KEY_SIZE_RANGE         0x000000F1
#define RBA_ECUSECU_CKR_UNWRAPPING_KEY_TYPE_INCONSISTENT  0x000000F2
#define RBA_ECUSECU_CKR_USER_ALREADY_LOGGED_IN            0x00000100
#define RBA_ECUSECU_CKR_USER_NOT_LOGGED_IN                0x00000101
#define RBA_ECUSECU_CKR_USER_PIN_NOT_INITIALIZED          0x00000102
#define RBA_ECUSECU_CKR_USER_TYPE_INVALID                 0x00000103

/* RBA_ECUSECU_CKR_USER_ANOTHER_ALREADY_LOGGED_IN and RBA_ECUSECU_CKR_USER_TOO_MANY_TYPES
 * are new to v2.01 */
#define RBA_ECUSECU_CKR_USER_ANOTHER_ALREADY_LOGGED_IN    0x00000104
#define RBA_ECUSECU_CKR_USER_TOO_MANY_TYPES               0x00000105

#define RBA_ECUSECU_CKR_WRAPPED_KEY_INVALID               0x00000110
#define RBA_ECUSECU_CKR_WRAPPED_KEY_LEN_RANGE             0x00000112
#define RBA_ECUSECU_CKR_WRAPPING_KEY_HANDLE_INVALID       0x00000113
#define RBA_ECUSECU_CKR_WRAPPING_KEY_SIZE_RANGE           0x00000114
#define RBA_ECUSECU_CKR_WRAPPING_KEY_TYPE_INCONSISTENT    0x00000115
#define RBA_ECUSECU_CKR_RANDOM_SEED_NOT_SUPPORTED         0x00000120

/* These are new to v2.0 */
#define RBA_ECUSECU_CKR_RANDOM_NO_RNG                     0x00000121
/* RBA_ECUSECU_CKR_DOMAIN_PARAMS_INVALID is new for v2.11 */
#define RBA_ECUSECU_CKR_DOMAIN_PARAMS_INVALID             0x00000130
#define RBA_ECUSECU_CKR_BUFFER_TOO_SMALL                  0x00000150
#define RBA_ECUSECU_CKR_SAVED_STATE_INVALID               0x00000160
#define RBA_ECUSECU_CKR_INFORMATION_SENSITIVE             0x00000170
#define RBA_ECUSECU_CKR_STATE_UNSAVEABLE                  0x00000180

/* These are new to v2.01 */
#define RBA_ECUSECU_CKR_CRYPTOKI_NOT_INITIALIZED          0x00000190
#define RBA_ECUSECU_CKR_CRYPTOKI_ALREADY_INITIALIZED      0x00000191
#define RBA_ECUSECU_CKR_MUTEX_BAD                         0x000001A0
#define RBA_ECUSECU_CKR_MUTEX_NOT_LOCKED                  0x000001A1

#define RBA_ECUSECU_CKR_VENDOR_DEFINED                    0x80000000

// added VENDOR_DEFINED value for rba_EcuSecu_PKCS11Verify and other functions to indicate 'job is pending'
#define RBA_ECUSECU_CKR_JOB_PENDING                       0xA0000000
/* VENDOR_DEFINED value to indicate that the CoSecu result buffer in fixed RAM is too
 * small to hold the expected output */
#define RBA_ECUSECU_SHARED_BUFFER_TOO_SMALL               0xA0000001

/* The following classes of objects are defined: */
#define RBA_ECUSECU_CKO_DATA              0x00000000
#define RBA_ECUSECU_CKO_CERTIFICATE       0x00000001
#define RBA_ECUSECU_CKO_PUBLIC_KEY        0x00000002
#define RBA_ECUSECU_CKO_PRIVATE_KEY       0x00000003
#define RBA_ECUSECU_CKO_SECRET_KEY        0x00000004
/* CKO_HW_FEATURE and CKO_DOMAIN_PARAMETERS are new for v2.11 */
#define RBA_ECUSECU_CKO_HW_FEATURE        0x00000005
#define RBA_ECUSECU_CKO_DOMAIN_PARAMETERS 0x00000006
#define RBA_ECUSECU_CKO_VENDOR_DEFINED    0x80000000

/* The following certificate types are defined: */
#define RBA_ECUSECU_CKC_X_509           0x00000000
/* CKC_X_509_ATTR_CERT is new for v2.11 */
#define RBA_ECUSECU_CKC_X_509_ATTR_CERT 0x00000001
#define RBA_ECUSECU_CKC_VENDOR_DEFINED  0x80000000
//#define RBA_ECUSECU_CKC_CVCPROFILE1     (RBA_ECUSECU_CKC_VENDOR_DEFINED+1)


/* The following MGFs are defined */
/* RBA_ECUSECU_CKG_MGF1_SHA256, RBA_ECUSECU_CKG_MGF1_SHA384, and RBA_ECUSECU_CKG_MGF1_SHA512
 * are new for v2.20 */
#define RBA_ECUSECU_CKG_MGF1_SHA1                         0x00000001
#define RBA_ECUSECU_CKG_MGF1_SHA256                       0x00000002
#define RBA_ECUSECU_CKG_MGF1_SHA384                       0x00000003
#define RBA_ECUSECU_CKG_MGF1_SHA512                       0x00000004
/* SHA-224 is new for PKCS #11 v2.20 amendment 3 */
#define RBA_ECUSECU_CKG_MGF1_SHA224                       0x00000005

/* The following mechanism types are defined: */
#define RBA_ECUSECU_CKM_RSA_PKCS                          0x00000001
#define RBA_ECUSECU_CKM_RIPEMD160_RSA_PKCS                0x00000008
#define RBA_ECUSECU_CKM_SHA256_RSA_PKCS_PSS               0x00000043
#define RBA_ECUSECU_CKM_RIPEMD160                         0x00000240
#define RBA_ECUSECU_CKM_SHA256                            0x00000250
#define RBA_ECUSECU_CKM_AES_ECB                           0x00001081
#define RBA_ECUSECU_CKM_AES_CBC                           0x00001082
#define RBA_ECUSECU_CKM_AES_CBC_PAD                       0x00001085
#define RBA_ECUSECU_CKM_AES_CMAC                          0x0000108A
#define RBA_ECUSECU_CKM_MEDC17_AUTH                       0x80000008

/* The following attribute types are defined: */
#define RBA_ECUSECU_CKA_CLASS                             0x00000000
#define RBA_ECUSECU_CKA_TOKEN                             0x00000001
#define RBA_ECUSECU_CKA_PRIVATE                           0x00000002
#define RBA_ECUSECU_CKA_LABEL                             0x00000003
#define RBA_ECUSECU_CKA_APPLICATION                       0x00000010
#define RBA_ECUSECU_CKA_VALUE                             0x00000011
/* CKA_OBJECT_ID is new for v2.11 */
#define RBA_ECUSECU_CKA_OBJECT_ID                         0x00000012
#define RBA_ECUSECU_CKA_CERTIFICATE_TYPE                  0x00000080
#define RBA_ECUSECU_CKA_ISSUER                            0x00000081
#define RBA_ECUSECU_CKA_SERIAL_NUMBER                     0x00000082
/* CKA_AC_ISSUER, CKA_OWNER, CKA_ATTR_TYPES and CKA_TRUSTED are new for v2.11 */
#define RBA_ECUSECU_CKA_AC_ISSUER                         0x00000083
#define RBA_ECUSECU_CKA_OWNER                             0x00000084
#define RBA_ECUSECU_CKA_ATTR_TYPES                        0x00000085
#define RBA_ECUSECU_CKA_TRUSTED                           0x00000086



/* OpenSession callback parameters, not used but necessary for the interface */
#define RBA_ECUSECU_XAPPL                                 0x00
#define RBA_ECUSECU_XNOTIFY                               0x00

/* Definitions for rba_EcuSecu_HostFlashOperations() */
/* Function Parameter - Caller_ID */
#define RBA_ECUSECU_HOSTFLASHOPERATIONS         0x1C
#define RBA_ECUSECU_CALLER_ID_BOOT_CTRL         RBA_MEMLAY_IB_BOOTCTRL_SUBID
#define RBA_ECUSECU_CALLER_ID_CB                RBA_MEMLAY_IB_CB0_SUBID
#define RBA_BLOCK_ID_TSW                        0xA0

/* Function Parameter - Operation */
#define RBA_ECUSECU_FLSOPS_STARTJUMPTORAM       0x00
#define RBA_ECUSECU_FLSOPS_CHECKJUMPTORAM       0x01
#define RBA_ECUSECU_FLSOPS_STARTJUMPTOFLS       0x02
#define RBA_ECUSECU_FLSOPS_CHECKJUMPTOFLS       0x03

/* Return values */
#define RBA_ECUSECU_FLASHOPS_OK                 E_OK
#define RBA_ECUSECU_FLASHOPS_NOK                E_NOT_OK
#define RBA_ECUSECU_FLASHOPS_PENDING            0x02

/* CoSecu return values: 0xC0 defines CoSecu namespace   */
/* return values derived from PKCS11 error codes (same LSB) */
#define RBA_ECUSECU_CSC_OK                               0xC0000000UL
#define RBA_ECUSECU_CSC_GENERAL_ERROR                    0xC0000005UL
#define RBA_ECUSECU_CSC_FUNCTION_FAILED                  0xC0000006UL
#define RBA_ECUSECU_CSC_ARGUMENTS_BAD                    0xC0000007UL
#define RBA_ECUSECU_CSC_DATA_INVALID                     0xC0000020UL
#define RBA_ECUSECU_CSC_DATA_LEN_RANGE                   0xC0000021UL
#define RBA_ECUSECU_CSC_ENCRYPTED_DATA_INVALID           0xC0000040UL
#define RBA_ECUSECU_CSC_ENCRYPTED_DATA_LEN_RANGE         0xC0000041UL
#define RBA_ECUSECU_CSC_FUNCTION_NOT_SUPPORTED           0xC0000054UL
#define RBA_ECUSECU_CSC_KEY_HANDLE_INVALID               0xC0000060UL
#define RBA_ECUSECU_CSC_DATA_HANDLE_INVALID              0xC0000064UL
#define RBA_ECUSECU_CSC_MECHANISM_INVALID                0xC0000070UL
#define RBA_ECUSECU_CSC_MECHANISM_PARAM_INVALID          0xC0000071UL
#define RBA_ECUSECU_CSC_OPERATION_NOT_INITIALIZED        0xC0000091UL
#define RBA_ECUSECU_CSC_SESSION_HANDLE_INVALID           0xC00000B3UL
#define RBA_ECUSECU_CSC_SIGNATURE_INVALID                0xC00000C0UL
#define RBA_ECUSECU_CSC_SIGNATURE_LEN_RANGE              0xC00000C1UL
#define RBA_ECUSECU_CSC_BUFFER_TOO_SMALL                 0xC0000150UL
#define RBA_ECUSECU_CSC_CRYPTOKI_NOT_INITIALIZED         0xC0000190UL

/* EcuSecu-specific return values (no corresponding PKCS11 error code) */
#define RBA_ECUSECU_CSC_INIT_OK                          0xC1000000UL
#define RBA_ECUSECU_CSC_ALREADY_INIT                     0xC1000001UL
#define RBA_ECUSECU_CSC_NO_EMPTY_CONTEXT                 0xC1000002UL
#define RBA_ECUSECU_CSC_REQ_SESSION_ALREADY_OPEN         0xC1000003UL
#define RBA_ECUSECU_CSC_JOB_PENDING                      0xC1000004UL
#define RBA_ECUSECU_CSC_JOBLIST_FULL                     0xC1000005UL
#define RBA_ECUSECU_CSC_VERIFYUPDATE_ERROR               0xC1000006UL
#define RBA_ECUSECU_CSC_DIGESTUPDATE_ERROR               0xC1000007UL
#define RBA_ECUSECU_CSC_DIGESTFINAL_ERROR                0xC1000008UL
#define RBA_ECUSECU_CSC_VERIFYRECOVER_ERROR              0xC1000009UL
#define RBA_ECUSECU_CSC_DATA_MISSING                     0xC100000AUL
#define RBA_ECUSECU_CSC_OPERATION_DENIED                 0xC100000BUL
#define RBA_ECUSECU_CSC_SHARED_BUFFER_TOO_SMALL          0xC100000CUL
#define RBA_ECUSECU_CSC_DECRYPTUPDATE_ERROR              0xC100000DUL
#define RBA_ECUSECU_CSC_LOG_DATA_PENDING                 0xC100000EUL
#define RBA_ECUSECU_CSC_STRDATA_NO_INIT_VALUES           0xC100000FUL

#define RBA_ECUSECU_CSC_HSMSHE_KEY_NOT_AVAILABLE         0xC10000A1UL
#define RBA_ECUSECU_CSC_HSMSHE_KEY_INVALID               0xC10000A2UL
#define RBA_ECUSECU_CSC_HSMSHE_KEY_EMPTY                 0xC10000A3UL
#define RBA_ECUSECU_CSC_HSMSHE_KEY_WRITE_PROTECTED       0xC10000A4UL
#define RBA_ECUSECU_CSC_HSMSHE_KEY_UPDATE_ERROR          0xC10000A5UL
#define RBA_ECUSECU_CSC_HSMSHE_MEMORY_FAILURE            0xC10000A6UL
#define RBA_ECUSECU_CSC_HSMSHE_KEY_AVAILABLE             0xC10000A7UL

#define RBA_ECUSECU_CSC_SWITCHOVER_INVALID_CERTDATA      0xC10000B0UL
#define RBA_ECUSECU_CSC_SWITCHOVER_CERT_INVALID          0xC10000B1UL
#define RBA_ECUSECU_CSC_SWITCHOVER_INVALID_TOKENDATA     0xC10000B2UL
#define RBA_ECUSECU_CSC_SWITCHOVER_TOKEN_INVALID         0xC10000B3UL
#define RBA_ECUSECU_CSC_SWITCHOVER_INVALID_MODE          0xC10000B4UL
#define RBA_ECUSECU_CSC_SWITCHOVER_EEP_ERROR             0xC10000B5UL

#define RBA_ECUSECU_CSC_HSMSHE_KEY_SLOT_EMPTY            0x00
#define RBA_ECUSECU_CSC_HSMSHE_KEY_SLOT_NOT_EMPTY        0x01
#define RBA_ECUSECU_CSC_HSMSHE_KEY_TEST_ERROR            0x02

#define RBA_ECUSECU_CSC_LOG_DATA_OK                      E_OK
#define RBA_ECUSECU_CSC_LOG_DATA_NOK                     E_NOT_OK
#define RBA_ECUSECU_LOG_DATA_SILENTALARM_ID              0x00
#define RBA_ECUSECU_LOG_DATA_EVENTLOGGING_ID             0x01
#define RBA_ECUSECU_LOG_DATA_ENC_DISABLE                 0x00
#define RBA_ECUSECU_LOG_DATA_ENC_ENABLE                  0x01
/* key derivation mechanism */
#define RBA_ECUSECU_CSC_KDF_CTR_CMAC_AES                 0xC1003000UL

/*
 * Definition of the EcuSecu-specific Memlay Info-Block Ids
 * It is recommended to use these defines rather than the memlay-generated ones.
 * (memlay generates defines only for IDs < 0x100)
 */
#define RBA_ECUSECU_IBID_VERSION                        0x10
#define RBA_ECUSECU_IBID_INIT_IBID                      0x11
#define RBA_ECUSECU_IBID_SECFLASH_INITOFFSET            0x12
#define RBA_ECUSECU_IBID_SECFLASH_INIT                  0x13
#define RBA_ECUSECU_IBID_SECFLASH_UPDATE                0x14
#define RBA_ECUSECU_IBID_SECFLASH_FINIAL                0x15
#define RBA_ECUSECU_IBID_SECUACC_GENERATERANDOM         0x16
#define RBA_ECUSECU_IBID_SECUACC_VERIFY                 0x17
#define RBA_ECUSECU_IBID_GETECUMODE                     0x18
#define RBA_ECUSECU_IBID_COSECU_JOBLIST                 0x19
#define RBA_ECUSECU_IBID_COSECU_HSMUPTIMECT             0x1A
#define RBA_ECUSECU_IBID_HEXVERSION                     0x1B
#define RBA_ECUSECU_IBID_HOSTFLASHOPERATION             0x1C
#define RBA_ECUSECU_IBID_GETEXTINFO                     0x1D
#define RBA_ECUSECU_IBID_GETHSMSTARTADDR                0x1E
#define RBA_ECUSECU_IBID_PKCS11_INIT                    0x20
#define RBA_ECUSECU_IBID_PKCS11_OPENSESSION             0x21
#define RBA_ECUSECU_IBID_PKCS11_CLOSESESSION            0x22
#define RBA_ECUSECU_IBID_PKCS11_VERIFYINIT              0x23
#define RBA_ECUSECU_IBID_PKCS11_VERIFY                  0x24
#define RBA_ECUSECU_IBID_PKCS11_VERIFYUPDATE            0x25
#define RBA_ECUSECU_IBID_PKCS11_VERIFYFINAL             0x26
#define RBA_ECUSECU_IBID_PKCS11_GENERATERANDOM          0x27
#define RBA_ECUSECU_IBID_PKCS11_DECRYPTINIT             0x28
#define RBA_ECUSECU_IBID_PKCS11_DECRYPT                 0x29
#define RBA_ECUSECU_IBID_PKCS11_ENCRYPTINIT             0x2A
#define RBA_ECUSECU_IBID_PKCS11_ENCRYPT                 0x2B
#define RBA_ECUSECU_IBID_PKCS11_DIGESTINIT              0x2C
#define RBA_ECUSECU_IBID_PKCS11_DIGESTUPDATE            0x2D
#define RBA_ECUSECU_IBID_PKCS11_DIGESTFINAL             0x2E
#define RBA_ECUSECU_IBID_SWID                           0x2F
#define RBA_ECUSECU_IBID_DME_VARIANT_INFOBLOCK          0x30
#define RBA_ECUSECU_IBID_PKCS11_SIGNINIT                0x31
#define RBA_ECUSECU_IBID_PKCS11_SIGNUPDATE              0x32
#define RBA_ECUSECU_IBID_PKCS11_SIGNFINAL               0x33
#define RBA_ECUSECU_IBID_PKCS11_SIGN                    0x34
#define RBA_ECUSECU_IBID_PKCS11_ENCRYPTUPDATE           0x35
#define RBA_ECUSECU_IBID_PKCS11_ENCRYPTFINAL            0x36
#define RBA_ECUSECU_IBID_PKCS11_DECRYPTUPDATE           0x37
#define RBA_ECUSECU_IBID_PKCS11_DECRYPTFINAL            0x38
#define RBA_ECUSECU_IBID_UNLOCK_MEMORY                  0x39
#define RBA_ECUSECU_IBID_COSECU_UPDATEKEY               0x3A
#define RBA_ECUSECU_IBID_COSECU_CHECKKEY                0x3B
#define RBA_ECUSECU_IBID_COSECU_SETKEYSTATUS            0x3C
#define RBA_ECUSECU_IBID_COSECU_GETKEYSTATUS            0x3D
#define RBA_ECUSECU_IBID_COSECU_RESETKEYSTATUS          0x3E
#define RBA_ECUSECU_IBID_COSECU_ENCRYPTKEY              0x3F
#define RBA_ECUSECU_IBID_SWITCHOVER                     0x40
#define RBA_ECUSECU_IBID_COSECU_STOREDATA               0x41
#define RBA_ECUSECU_IBID_COSECU_READDATA                0x42
#define RBA_ECUSECU_IBID_COSECU_SHELOADKEY              0x43
#define RBA_ECUSECU_IBID_STARTREPROG                    0x44
#define RBA_ECUSECU_IBID_GETLOGDATA                     0x51
#define RBA_ECUSECU_IBID_ASWPARAM                       0x50
#define RBA_ECUSECU_IBID_RTTDSTATE                      0x100
#define RBA_ECUSECU_IBID_ECUSECUSRV_CFGSTART            0x101
#define RBA_ECUSECU_IBID_ECUSECUHSM_CFGSTART            0x102
#define RBA_ECUSECU_IBID_PAVSTART                       0x103
#define RBA_ECUSECU_IBID_TESTCD_SRV                     0x104



/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

#define RBA_ECUSECU_CK_PTR *

/* An unsigned 8-bit value */
typedef unsigned char     RBA_ECUSECU_CK_BYTE;

/* An unsigned 8-bit character */
typedef RBA_ECUSECU_CK_BYTE           RBA_ECUSECU_CK_CHAR;

/* An unsigned value, at least 32 bits long */
typedef unsigned long int RBA_ECUSECU_CK_ULONG;

/* A signed value, the same size as a RBA_ECUSECU_CK_ULONG */
/* RBA_ECUSECU_CK_LONG is new for v2.0 */
typedef long int          RBA_ECUSECU_CK_LONG;

/* At least 32 bits; each bit is a Boolean flag */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_FLAGS;


typedef RBA_ECUSECU_CK_BYTE     RBA_ECUSECU_CK_PTR   RBA_ECUSECU_CK_BYTE_PTR;
typedef RBA_ECUSECU_CK_CHAR     RBA_ECUSECU_CK_PTR   RBA_ECUSECU_CK_CHAR_PTR;

typedef RBA_ECUSECU_CK_ULONG    RBA_ECUSECU_CK_PTR   RBA_ECUSECU_CK_ULONG_PTR;
typedef void        RBA_ECUSECU_CK_PTR   RBA_ECUSECU_CK_VOID_PTR;

/* Pointer to a RBA_ECUSECU_CK_VOID_PTR-- i.e., pointer to pointer to void */
typedef RBA_ECUSECU_CK_VOID_PTR RBA_ECUSECU_CK_PTR CK_VOID_PTR_PTR;


typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_SLOT_ID;

typedef RBA_ECUSECU_CK_SLOT_ID RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_SLOT_ID_PTR;


/* RBA_ECUSECU_CK_SESSION_HANDLE is a Cryptoki-assigned value that
 * identifies a session */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_SESSION_HANDLE;

typedef RBA_ECUSECU_CK_SESSION_HANDLE RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_SESSION_HANDLE_PTR;


/* RBA_ECUSECU_CK_USER_TYPE enumerates the types of Cryptoki users */
/* RBA_ECUSECU_CK_USER_TYPE has been changed from an enum to a RBA_ECUSECU_CK_ULONG for
 * v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_USER_TYPE;



/* RBA_ECUSECU_CK_STATE enumerates the session states */
/* RBA_ECUSECU_CK_STATE has been changed from an enum to a RBA_ECUSECU_CK_ULONG for
 * v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_STATE;


/**
* RBA_ECUSECU_CK_SESSION_INFO provides information about a session
*/
typedef struct
{
    RBA_ECUSECU_CK_SLOT_ID    slotID;
    RBA_ECUSECU_CK_STATE      state;
    RBA_ECUSECU_CK_FLAGS      flags;          /* see below */

    /**< ulDeviceError was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
    RBA_ECUSECU_CK_ULONG      ulDeviceError;  /**< device-dependent error code */
} RBA_ECUSECU_CK_SESSION_INFO;

typedef RBA_ECUSECU_CK_SESSION_INFO RBA_ECUSECU_CK_PTR CK_SESSION_INFO_PTR;


/* RBA_ECUSECU_CK_OBJECT_HANDLE is a token-specific identifier for an object  */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_OBJECT_HANDLE;

typedef RBA_ECUSECU_CK_OBJECT_HANDLE RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_OBJECT_HANDLE_PTR;


/* RBA_ECUSECU_CK_OBJECT_CLASS is a value that identifies the classes (or
 * types) of objects that Cryptoki recognizes.  It is defined
 * as follows: */
/* RBA_ECUSECU_CK_OBJECT_CLASS was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for
 * v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_OBJECT_CLASS;



typedef RBA_ECUSECU_CK_OBJECT_CLASS RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_OBJECT_CLASS_PTR;

/* RBA_ECUSECU_CK_HW_FEATURE_TYPE is a value that identifies a hardware
 * feature type of a device. This is new for v2.11.
 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_HW_FEATURE_TYPE;


/* RBA_ECUSECU_CK_KEY_TYPE is a value that identifies a key type */
/* RBA_ECUSECU_CK_KEY_TYPE was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_KEY_TYPE;

/* RBA_ECUSECU_CK_CERTIFICATE_TYPE is a value that identifies a certificate type */
/* RBA_ECUSECU_CK_CERTIFICATE_TYPE was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_CERTIFICATE_TYPE;


/* RBA_ECUSECU_CK_ATTRIBUTE_TYPE is a value that identifies an attribute type */
/* RBA_ECUSECU_CK_ATTRIBUTE_TYPE was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_ATTRIBUTE_TYPE;


/**
* RBA_ECUSECU_CK_ATTRIBUTE is a structure that includes the type, length and value of an attribute
*/
typedef struct
{
    RBA_ECUSECU_CK_ATTRIBUTE_TYPE type;
    RBA_ECUSECU_CK_VOID_PTR       pValue;

    /**< ulValueLen went from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
    RBA_ECUSECU_CK_ULONG          ulValueLen;  /**< in bytes */
} RBA_ECUSECU_CK_ATTRIBUTE;

typedef RBA_ECUSECU_CK_ATTRIBUTE RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_ATTRIBUTE_PTR;


/* RBA_ECUSECU_CK_MECHANISM_TYPE is a value that identifies a mechanism type */
/* RBA_ECUSECU_CK_MECHANISM_TYPE was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_MECHANISM_TYPE;


typedef RBA_ECUSECU_CK_MECHANISM_TYPE RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_MECHANISM_TYPE_PTR;

/**
* RBA_ECUSECU_CK_MECHANISM is a structure that specifies a particular mechanism.
*/
typedef struct
{
    RBA_ECUSECU_CK_MECHANISM_TYPE mechanism;
    RBA_ECUSECU_CK_VOID_PTR       pParameter;

    /**< ulParameterLen was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
    RBA_ECUSECU_CK_ULONG          ulParameterLen;  /**< in bytes */
} RBA_ECUSECU_CK_MECHANISM;

typedef RBA_ECUSECU_CK_MECHANISM RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_MECHANISM_PTR;

/**
* RBA_ECUSECU_CK_MECHANISM_INFO provides information about a particular mechanism.
*/
typedef struct
{
    RBA_ECUSECU_CK_ULONG    ulMinKeySize;
    RBA_ECUSECU_CK_ULONG    ulMaxKeySize;
    RBA_ECUSECU_CK_FLAGS    flags;
} RBA_ECUSECU_CK_MECHANISM_INFO;


typedef RBA_ECUSECU_CK_MECHANISM_INFO RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_MECHANISM_INFO_PTR;


/* RBA_ECUSECU_CK_RV is a value that identifies the return value of a Cryptoki function */
/* RBA_ECUSECU_CK_RV was changed from CK_USHORT to RBA_ECUSECU_CK_ULONG for v2.0 */
typedef RBA_ECUSECU_CK_ULONG          RBA_ECUSECU_CK_RV;

/* CK_RSA_PKCS_OAEP_MGF_TYPE is new for v2.10.
 * CK_RSA_PKCS_OAEP_MGF_TYPE  is used to indicate the Message
 * Generation Function (MGF) applied to a message block when
 * formatting a message block for the PKCS #1 OAEP encryption
 * scheme. */
typedef RBA_ECUSECU_CK_ULONG RBA_ECUSECU_CK_RSA_PKCS_MGF_TYPE;

typedef RBA_ECUSECU_CK_RSA_PKCS_MGF_TYPE RBA_ECUSECU_CK_PTR RBA_ECUSECU_CK_RSA_PKCS_MGF_TYPE_PTR;


/* RBA_ECUSECU_CK_RSA_PKCS_PSS_PARAMS is new for v2.11.
 * RBA_ECUSECU_CK_RSA_PKCS_PSS_PARAMS provides the parameters to the
 * CKM_RSA_PKCS_PSS mechanism(s). */
typedef struct
{
    RBA_ECUSECU_CK_MECHANISM_TYPE    hashAlg;
    RBA_ECUSECU_CK_RSA_PKCS_MGF_TYPE mgf;
    RBA_ECUSECU_CK_ULONG             sLen;
} RBA_ECUSECU_CK_RSA_PKCS_PSS_PARAMS;

typedef RBA_ECUSECU_CK_RSA_PKCS_PSS_PARAMS RBA_ECUSECU_CK_PTR CK_RSA_PKCS_PSS_PARAMS_PTR;

// RBA_PKCS11_TYPES_H


// CertParse
#define RBA_ECUSECU_CKA_VENDOR_DEFINED     0x80000000

// CertParse
#define RBA_ECUSECU_CKC_CVCPROFILE1     (RBA_ECUSECU_CKC_VENDOR_DEFINED+1)

// CertParse
#define RBA_ECUSECU_CKM_SHA256_RSA_PKCS_PSS_SHA256_CVCPROFILE1   0x80000009
#define RBA_ECUSECU_CKM_RSA_PKCS_PSS_SHA256_CVCPROFILE1          0x80000010



typedef struct
{
    RBA_ECUSECU_CK_MECHANISM_TYPE       hashAlg;
    RBA_ECUSECU_CK_RSA_PKCS_MGF_TYPE    mgf;
    RBA_ECUSECU_CK_ULONG                sLen;
    RBA_ECUSECU_CK_BYTE_PTR             pAuthorizationOid;
    RBA_ECUSECU_CK_ULONG                pAuthorizationOidLen;
    RBA_ECUSECU_CK_BYTE_PTR             pAuthorizationValue;
    RBA_ECUSECU_CK_BYTE_PTR             pAuthorizationMask;
    RBA_ECUSECU_CK_ULONG                pAuthorizationValueLen;
} RBA_ECUSECU_CK_RSA_PKCS_PSS_SHA256_CVCPROFILE1_PARAMS;

/* EcuMode Defines */

/* HSM Machine States */
#define RBA_ECUSECU_ECUMODE_STHSM_IDLE                  ((uint8)0x00)
#define RBA_ECUSECU_ECUMODE_STHSM_INIT                  ((uint8)0x01)
#define RBA_ECUSECU_ECUMODE_STHSM_ACTIVE                ((uint8)0x02)
#define RBA_ECUSECU_ECUMODE_STHSM_FINAL                 ((uint8)0x03)
#define RBA_ECUSECU_ECUMODE_STHSM_PROG_ASW              ((uint8)0x04)
#define RBA_ECUSECU_ECUMODE_STHSM_PROG_HSM              ((uint8)0x05)

/* EcuSecuSrv Machine States */
#define RBA_ECUSECU_ECUMODE_STSRV_IDLE                  ((uint8)0x00)
#define RBA_ECUSECU_ECUMODE_STSRV_INIT                  ((uint8)0x01)
#define RBA_ECUSECU_ECUMODE_STSRV_ACTIVE                ((uint8)0x02)
#define RBA_ECUSECU_ECUMODE_STSRV_FINAL                 ((uint8)0x03)
#define RBA_ECUSECU_ECUMODE_STSRV_STOPPED               ((uint8)0x04)

/* stateExtInfo_u8 Bits definitions */
#define RBA_ECUSECU_ECUMODE_BIT_SWOVRMODE               0
#define RBA_ECUSECU_ECUMODE_BIT_TSTSERMODE              1
#define RBA_ECUSECU_ECUMODE_BIT_TRUSTEDMODE             2
#define RBA_ECUSECU_ECUMODE_BIT_CFGMISMATCH             3

/* EcuMode Extended information API defines */

#define RBA_ECUSECU_ECUMODE_L_EXTDATA                   16

/* command definition */
#define RBA_ECUSECU_ECUMODE_C_NONE                      ((uint8)0)
#define RBA_ECUSECU_ECUMODE_C_TSW_TESTKEY               ((uint8)1)
#define RBA_ECUSECU_ECUMODE_C_TSW_CLEARKEY              ((uint8)2)
#define RBA_ECUSECU_ECUMODE_C_TSW_GETPROTST             ((uint8)3)
#define RBA_ECUSECU_ECUMODE_C_TSW_GETPAVST              ((uint8)4)
#define RBA_ECUSECU_ECUMODE_C_TSW_GETPAVLOG             ((uint8)5)
#define RBA_ECUSECU_ECUMODE_C_UPLOAD_PFLASH0            ((uint8)6)
#define RBA_ECUSECU_ECUMODE_C_UPLOAD_PFLASH1            ((uint8)7)
#define RBA_ECUSECU_ECUMODE_C_UPLOAD_DFLASH             ((uint8)8)
#define RBA_ECUSECU_ECUMODE_C_UPLOAD_CONTINUE           ((uint8)9)
#define RBA_ECUSECU_ECUMODE_C_TSW_GETSYSVER             ((uint8)10)
#define RBA_ECUSECU_ECUMODE_C_GETECUMODE                ((uint8)11)
#define RBA_ECUSECU_ECUMODE_C_CHKCFGVER                 ((uint8)12)

/* status definition */
#define RBA_ECUSECU_ECUMODE_ST_PENDING                  ((uint8)1)
#define RBA_ECUSECU_ECUMODE_ST_OK                       ((uint8)2)
#define RBA_ECUSECU_ECUMODE_ST_NOK                      ((uint8)3)

/* error code definition */
#define RBA_ECUSECU_ECUMODE_EC_CMDERR                   ((uint8)1)
#define RBA_ECUSECU_ECUMODE_EC_CMDUNKNOWN               ((uint8)2)
#define RBA_ECUSECU_ECUMODE_EC_VERMISMATCH              ((uint8)3)

/* TSW Protection functions specific error codes */
#define RBA_ECUSECU_ECUMODE_EC_TSWPAV_NO_DATA           ((uint8)0x80)


/* EcuMode Types */

typedef struct
{
    uint8   stateHSM_u8;
    uint8   stateEcuSecuSrv_u8;
    uint8   stateExtInfo_u8;
    uint8   reserved2_u8;
    uint32  upTimeHSM_u32;
} rba_EcuSecu_EcuMode_StM_tst;

typedef enum
{
    RBA_ECUSECU_ECUMODE_APPLICATION_E   = 0,
    RBA_ECUSECU_ECUMODE_SERIAL_E        = 1
} rba_EcuSecu_EcuMode_t;

typedef struct
{
    /*
     * TSW vs EcuSecu versions compatibility strategy:
     *  - pre-R0.10.0 EcuSecu Releases support pre-R0.10.0 TSW versions (old unversioned structure format)
        - pre-R0.10.0 EcuSecu Releases support post-R0.10.0 TSW versions (pre-R0.10.0 section frozen)
        - post-R0.10.0 EcuSecu Releases support different post-R0.10.0 TSW versions (post-R0.10.0 versioned section)
    */
    // >>>> pre-R0.10.0 section start (backward-compatibility): no change allowed in this section
    uint8   command_u8;                                     // command identifier
    union {                                                 // command parameters and/or results
        uint8   data_au8[RBA_ECUSECU_ECUMODE_L_EXTDATA];    // simple command use case
        void*   param_pv;                                   // complex command use case: extended parameters structure
    };
    uint8   length_u8;                                      // length of the data (in/out)
    uint8   status_u8;                                      // command execution status
    // <<<< pre-R0.10.0 section end (backward-compatibility)

    // >>>> post-R0.10.0 section start: future changes in this section only, after size_u16 field
    uint16  size_u16;                                       // identifier of the structure version
    // <<<< post-R0.10.0 section end
} __attribute__((packed)) rba_EcuSecu_EcuMode_ExtInfo_tst;  // <packed> required to ensure backward-compatibility


/* reserved data field for TSW logistic data            */
#define RBA_ECUMODE_PAVDATA_TSWDATA_LEN    6

/* length of controller serial number in bytes          */
#define RBA_ECUMODE_PAVDATA_CPUSN_LEN      32

/* length of RB serial number in bytes                  */
#define RBA_ECUMODE_PAVDATA_RBSN_LEN       16

/* PAV logistics data structure */
typedef struct {
    uint8 struct_version_u8;
    uint8 ecuseculib_version_u8;

    uint8 tswdata_field_au8[RBA_ECUMODE_PAVDATA_TSWDATA_LEN];
    uint8 RBSN_au8[RBA_ECUMODE_PAVDATA_RBSN_LEN];
    uint8 CPUSN_au8[RBA_ECUMODE_PAVDATA_CPUSN_LEN];
} rba_EcuSecu_EcuMode_LogData_tst;

/** EcuMode_Upload result states */
typedef enum
{
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_BUFFER_NOT_VALID_E = 0,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_BUFFER_NOT_VALID_DATA_LEFT_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_BUFFER_VALID_DATA_LEFT_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_BUFFER_VALID_NO_MORE_DATA_LEFT_E,
	RBA_ECUSECU_ECUMODE_UPLOAD_ST_USER_AUTH_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_USERCERT_SELECTION_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_HOLDERREF_DECODE_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_HOLDERREF_PARSE_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_AES_INIT_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_AES_ENC_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_TRNG_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_RSA_CERT_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_RSA_ENC_FAILED_E,
    RBA_ECUSECU_ECUMODE_UPLOAD_ST_BUFFER_SIZE_E
} rba_EcuSecu_EcuMode_Upload_State_ten;

/**
 * EcuMode_Upload control data structure
 * Since the upload function is called as an EcuMode_GetExtInfo job, this structure data
 * is used as parameter param_p of structure rba_EcuMode_ExtInfo_tst
 * @see rba_EcuMode_ExtInfo_tst.param_p
 */
typedef struct {
    uint8* pUserCert_pu8;                            /**< must be filled by user: Pointer to user certificate */
    uint8* dataBuffer_pu8;                           /**< written by HSM with number of bufferWrittenBytes_u16 bytes,
                                                            size must be >= 256 Byte */
    uint16 lenUserCert_u16;                          /**< length of RSA public key (in bytes) */
    uint16 bufferSize_u16;                           /**< must be filled by user */
    uint16 bufferWrittenBytes_u16;                   /**< written by HSM */
    rba_EcuSecu_EcuMode_Upload_State_ten  status_en; /**< written by HSM, (should be initialised by user to
														  RBA_ECUSECU_ECUMODE_UPLOAD_ST_BUFFER_NOT_VALID_E = 0)*/
} rba_EcuSecu_EcuMode_UploadData_tst;

/* Type definitions for RBA_ECUMODE_C_CHKCFGVER GetExtInfo sub-command */
typedef enum
{
    RBA_ECUSECU_ECUMODE_CHKCFG_ST_UNDEF_E = 0,
    RBA_ECUSECU_ECUMODE_CHKCFG_ST_OK_E,
    RBA_ECUSECU_ECUMODE_CHKCFG_ST_NOK_E
} rba_EcuSecu_EcuMode_ChkCfg_Status_ten;

/**
 * EcuMode_ChkCfg control data structure
 * Since the upload function is called as an EcuMode_GetExtInfo job, this structure data
 * is used as parameter param_p of structure rba_EcuMode_ExtInfo_tst
 * @see rba_EcuMode_ExtInfo_tst.param_p
 */
typedef struct {
    uint32                                  numExpCfgCrc_u32;           // expected value for the configuration CRC (in)
    rba_EcuSecu_EcuMode_ChkCfg_Status_ten   status_en;                  // end result of the configuration check (out)
} rba_EcuSecu_EcuMode_ChkCfg_Data_tst;


/* slot id's for MDG1 */
#define RBA_ECUSECU_SLOT_HSM1                    0x8000 /* 1000 0000 0000 0000 */

/* session id's for MDG1 */
#define RBA_ECUSECU_CKF_RW_SESSION               0x00000002UL
                                                               // True if the session is read write; false if the
                                                               // session is read-only
#define RBA_ECUSECU_CKF_SERIAL_SESSION           0x00000004UL
                                                               // This flag is provided for backward compatibility, and
                                                               //should always be set to true

#define RBA_ECUSECU_XSESSFLGS_PRNG      RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION
#define RBA_ECUSECU_XSESSFLGS_AES       RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION
#define RBA_ECUSECU_XSESSFLGS_ENCRYPT   RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION
#define RBA_ECUSECU_XSESSFLGS_DECRYPT   RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION
#define RBA_ECUSECU_XSESSFLGS_DIGCOMP   RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION
#define RBA_ECUSECU_XSESSFLGS_VERIFY    RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION
#define RBA_ECUSECU_XSESSFLGS_SIGN      RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION
#define RBA_ECUSECU_XSESSFLGS_SHE_LOADKEY    RBA_ECUSECU_CKF_RW_SESSION|RBA_ECUSECU_CKF_SERIAL_SESSION

typedef enum
{
    RBA_ECUSECU_SECUACC_OK_E      = E_OK,
    RBA_ECUSECU_SECUACC_NOT_OK_E  = E_NOT_OK,
    RBA_ECUSECU_SECUACC_PENDING_E = 0x02
} rba_EcuSecu_SecuAcc_stRetVal_te;

/* Symmetric Keys Status definitions (mostly for SIA use case) */
#define RBA_ECUSECU_KEY_STATUS_UNKNOWN  ((uint8)0)
#define RBA_ECUSECU_KEY_STATUS_BLANK    ((uint8)1)
#define RBA_ECUSECU_KEY_STATUS_SET      ((uint8)2)
#define RBA_ECUSECU_KEY_STATUS_RESET    ((uint8)3)



typedef enum {
    RBA_ECUSECU_SECUFLASH_DECRYPTFUNC_UPDATE_E = 0
   ,RBA_ECUSECU_SECUFLASH_DECRYPTFUNC_FINAL_E  = 1

} rba_EcuSecu_SecuFlash_DecryptFunc_ten;


typedef enum {
    RBA_ECUSECU_SECUFLASH_OK_E                    = 0x00
   ,RBA_ECUSECU_SECUFLASH_PENDING_E               = 0x01
   ,RBA_ECUSECU_SECUFLASH_PARAMERR_NULL_PTR_E     = 0x10
   ,RBA_ECUSECU_SECUFLASH_PARAMERR_RAMCODESIZE_E  = 0x11
   ,RBA_ECUSECU_SECUFLASH_OPENSESSION_FAILED_E    = 0x12
   ,RBA_ECUSECU_SECUFLASH_DIGESTINIT_FAILED_E     = 0x13
   ,RBA_ECUSECU_SECUFLASH_HSM2RAM_FAILED_E        = 0x14
   ,RBA_ECUSECU_SECUFLASH_INVALID_SESSION_E       = 0x15
   ,RBA_ECUSECU_SECUFLASH_INVALID_SESSIONHANDLE_E = 0x16
   ,RBA_ECUSECU_SECUFLASH_BUFFERSIZE_EXCEEDED_E   = 0x17
   ,RBA_ECUSECU_SECUFLASH_NOT_INITIALIZED_E       = 0x80
   ,RBA_ECUSECU_SECUFLASH_HSM_NOT_IN_RAMMODE_E    = 0x81
   ,RBA_ECUSECU_SECUFLASH_INVALID_DECRYPTFUNC_E   = 0x82
   ,RBA_ECUSECU_SECUFLASH_ERROR_E                 = 0xFF

} rba_EcuSecu_SecuFlash_ReturnTypes_ten;

#define RBA_ECUSECU_SECUFLASH_MAX_BUFFERSIZE  256   /* Byte */

#define RBA_ECUSECU_SECUFLASH_RAMMODE_RAMSIZE 4096  /* Byte */


/*
 * **********************************************************************************************************************
 * Unlock API
 * **********************************************************************************************************************
 */
/**
 * common EcuSecu result codes
 */
typedef enum
{
    RBA_ECUSECU_RC_OK_E = 0,    //!< Result OK
    RBA_ECUSECU_RC_NOK_E,       //!< Result NOT OK
    RBA_ECUSECU_RC_PENDING_E    //!< Result pending
} rba_EcuSecu_ResultCode_ten;

/**
 * Memory protection type bit numbers
 */
typedef enum
{
    RBA_ECUSECU_UNLOCK_READPROT_BP_E = 0,   //!< memory READ protection  (BIT 0)
    RBA_ECUSECU_UNLOCK_WRITEPROT_BP_E       //!< memory WRITE protection (BIT 1)
} rba_EcuSecu_Unlock_MemProt_BitNums_ten;

/** Bit mask for READ protection */
#define RBA_ECUSECU_UNLOCK_MEMPROTECT_READ_MSK      ( 1 << RBA_ECUSECU_UNLOCK_READPROT_BP_E )
/** Bit mask for WRITE protection */
#define RBA_ECUSECU_UNLOCK_MEMPROTECT_WRITE_MSK     ( 1 << RBA_ECUSECU_UNLOCK_WRITEPROT_BP_E )
/** Bit mask for READ/WRITE protection */
#define RBA_ECUSECU_UNLOCK_MEMPROTECT_READWRITE_MSK ( RBA_ECUSECU_UNLOCK_MEMPROTECT_READ_MSK | RBA_ECUSECU_UNLOCK_MEMPROTECT_WRITE_MSK )

/* function type definitions */

typedef
uint32 (rba_EcuSecu_UnlockMemory_tfct) ( uint32 adrStart_u32
                                       , uint32 length_u32
                                       , uint8 mskLockTypes_u8
                                       );


/*
 * **********************************************************************************************************************
 * Switchover API
 * **********************************************************************************************************************
 */
typedef enum {
    RBA_ECUSECU_SWITCHOVER_ST_OK_E                  = 0
   ,RBA_ECUSECU_SWITCHOVER_ST_PENDING_E             = 1
   ,RBA_ECUSECU_SWITCHOVER_E_FAILED_E               = 0x80
   ,RBA_ECUSECU_SWITCHOVER_E_INVALID_FUNCID_E       = 0x81
   ,RBA_ECUSECU_SWITCHOVER_E_INPUTPARAM_INVALID_E   = 0x82
   ,RBA_ECUSECU_SWITCHOVER_E_OUTPUTPARAM_INVALID_E  = 0x83
   ,RBA_ECUSECU_SWITCHOVER_E_OTHER_OP_PENDING_E     = 0x84

   ,RBA_ECUSECU_SWITCHOVER_INVALID_CERTDATA_E       = 0xC10000B0
   ,RBA_ECUSECU_SWITCHOVER_CERT_INVALID_E           = 0xC10000B1
   ,RBA_ECUSECU_SWITCHOVER_INVALID_TOKENDATA_E      = 0xC10000B2
   ,RBA_ECUSECU_SWITCHOVER_TOKEN_INVALID_E          = 0xC10000B3
   ,RBA_ECUSECU_SWITCHOVER_INVALID_MODE_E           = 0xC10000B4
   ,RBA_ECUSECU_SWITCHOVER_EEP_ERROR_E              = 0xC10000B5

   ,RBA_ECUSECU_SWITCHOVER_E_UNSPECIFIED_E          = 0xFFFFFFFF
} rba_EcuSecu_Switchover_ResultType_ten ;


typedef enum {
    RBA_ECUSECU_SWITCHOVER_FUNC_GET_CHALLENGE_E  = 1
   ,RBA_ECUSECU_SWITCHOVER_FUNC_VALIDATE_TOKEN_E = 2
   ,RBA_ECUSECU_SWITCHOVER_FUNC_STORE_TOKEN_E    = 3
   ,RBA_ECUSECU_SWITCHOVER_FUNC_CLR_TOKEN_E      = 4
   ,RBA_ECUSECU_SWITCHOVER_FUNC_GETMODE_E        = 5
} rba_EcuSecu_Switchover_FuncID_ten;


typedef enum {
    RBA_ECUSECU_SWITCHOVER_INACTIVE_E  = 0
   ,RBA_ECUSECU_SWITCHOVER_RB_E        = 1
   ,RBA_ECUSECU_SWITCHOVER_CUST0_E     = 2
   ,RBA_ECUSECU_SWITCHOVER_CUST1_E     = 3
   ,RBA_ECUSEUC_SWITCHOVER_CUST2_255_E = 4
} rba_EcuSecu_SwitchoverType_ten;


typedef struct {
    uint16 structSize_u16;
    uint8  switchoverType_u8; /* one of rba_EcuSecu_SwitchoverType_ten */
    uint8  switchoverCustSubtype_u8;
} rba_EcuSecu_Switchover_GetChallenge_InData_tst;

#define RBA_ECUSECU_SWITCHOVER_CHALLENGEBUFFER_SIZE    40 /* length of challenge in bytes */

typedef struct {
    uint16 structSize_u16;
    uint16 challengeDataUsedBytes_u16;
    uint8  challengeData_au8[RBA_ECUSECU_SWITCHOVER_CHALLENGEBUFFER_SIZE];
} rba_EcuSecu_Switchover_GetChallenge_OutData_tst;



typedef struct {
    uint16 structSize_u16;
    uint16 dataLen_u16;
    uint8* data_pu8;
} rba_EcuSecu_Switchover_ValidateToken_InData_tst;

typedef struct {
    uint16 structSize_u16;
    uint8  switchoverType_u8; /* one of rba_EcuSecu_SwitchoverType_ten */
    uint8  switchoverCustSubtype_u8;
} rba_EcuSecu_Switchover_ValidateToken_OutData_tst;



typedef struct {
    uint16 structSize_u16;
    uint8  switchoverType_u8; /* one of rba_EcuSecu_SwitchoverType_ten */
    uint8  switchoverCustSubtype_u8;
} rba_EcuSecu_Switchover_GetMode_OutData_tst;


/* function type definitions */

/* generic switchover API */
typedef rba_EcuSecu_Switchover_ResultType_ten rba_EcuSecu_Switchover_tfct( rba_EcuSecu_Switchover_FuncID_ten funcID_en
                                                   , void* inputdata_p
                                                   , void* outputdata_p
                                                   );

/* function specific switchover APIs */
typedef rba_EcuSecu_Switchover_ResultType_ten (rba_EcuSecu_Switchover_GetChallenge_tfct) (
                                                                           rba_EcuSecu_Switchover_FuncID_ten                 funcID_en
                                                                         , rba_EcuSecu_Switchover_GetChallenge_InData_tst  * inData_pst
                                                                         , rba_EcuSecu_Switchover_GetChallenge_OutData_tst * outData_pst
                                                                         );


typedef rba_EcuSecu_Switchover_ResultType_ten (rba_EcuSecu_Switchover_ValidateToken_tfct) (
                                                                            rba_EcuSecu_Switchover_FuncID_ten                  funcID_en
                                                                          , rba_EcuSecu_Switchover_ValidateToken_InData_tst  * inData_pst
                                                                          , rba_EcuSecu_Switchover_ValidateToken_OutData_tst * outData_pst
                                                                          );

typedef rba_EcuSecu_Switchover_ResultType_ten (rba_EcuSecu_Switchover_StoreToken_tfct) (
                                                                         rba_EcuSecu_Switchover_FuncID_ten funcID_en
                                                                       , void* unusedInData_pst
                                                                       , void* unusedOutData_pst
                                                                       );

typedef rba_EcuSecu_Switchover_ResultType_ten (rba_EcuSecu_Switchover_ClearToken_tfct) (
                                                                         rba_EcuSecu_Switchover_FuncID_ten funcID_en
                                                                       , void* unusedInData_pst
                                                                       , void* unusedOutData_pst
                                                                       );

typedef rba_EcuSecu_Switchover_ResultType_ten (rba_EcuSecu_Switchover_GetMode_tfct) (
                                                                      rba_EcuSecu_Switchover_FuncID_ten funcID_en
                                                                    , void* unusedInData_pst
                                                                    , rba_EcuSecu_Switchover_GetMode_OutData_tst * outData_pst
                                                                    );

/*
**********************************************************************************************************************
All Functions are exported in the infotable of the memory block with subid ECUSECUSRV0. For the right acess
you have to get the right function pointer from the internal infotable.

Here a sequence how to call the function "rba_EcuSecu_PKCS11OpenSession" which has the infotable id RBA_MEMLAY_PKCS11_OPENSESSION (0x21)
in the info table of EcuSecuSrv RBA_MEMLAY_IB_ECUSECUSRV0_SUBID (ID=>0x20):

result_u32 = rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_PKCS11_OPENSESSION, &Ptr);

retGetInfo_pv = rba_MemLay_GetAddresPtrFromInfotableEntry(Ptr);

ad_rba_EcuSecu_PKCS11OpenSession_pfn = (uint32(*)(uint32, uint32, uint32, uint32, uint32*))retGetInfo_pv;

result_u32 = ad_rba_EcuSecu_PKCS11OpenSession_pfn(DIGEST_TEST_SLOT_ID,
												  DIGEST_TEST_XSESSFLGS,
                                                  PKCS11_XAPPL,
                                                  PKCS11_XNOTIFY,
                                                  &xSessHndl_u32);


**********************************************************************************************************************
*/

/*
 *********************************************************************
 * Prototypes
 *********************************************************************
 */

typedef
void (rba_EcuSecu_Init_tfct) (void);


/* ********************************************************************************************************************
 * SecuFlash prototypes
 *
 * ********************************************************************************************************************
 */
typedef
Std_ReturnType  (rba_EcuSecu_SecuFlashInitOffset_tfct) ( uint32 adFlashStart_u32
                                                       , uint32 numLength_u32
                                                       , uint32 offset
                                                       , uint32* adRamForRamcode_pu32
                                                       , uint32  lengthRamForRamcode_u32
                                                       );

typedef
rba_EcuSecu_SecuFlash_ReturnTypes_ten (rba_EcuSecu_SecuFlashInit_tfct)( uint32 adFlashStart_u32
                                                                      , uint32 numLength_u32
                                                                      , uint32* adRamForRamcode_pu32
                                                                      , uint32  lengthRamForRamcode_u32
                                                                      );

typedef
rba_EcuSecu_SecuFlash_ReturnTypes_ten (rba_EcuSecu_SecuFlashUpdate_tfct)( uint8 data_au8[RBA_ECUSECU_SECUFLASH_MAX_BUFFERSIZE]
                                                                        , uint32 numBytesInBuffer_u32
                                                                        );

typedef
rba_EcuSecu_SecuFlash_ReturnTypes_ten (rba_EcuSecu_SecuFlashFinal_tfct)( void );


typedef
rba_EcuSecu_SecuFlash_ReturnTypes_ten (rba_EcuSecu_SecuFlash_Decrypt_tfct)
                                                      ( rba_EcuSecu_SecuFlash_DecryptFunc_ten decryptFunc_en
                                                      , RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                      , RBA_ECUSECU_CK_BYTE_PTR xEncData_pu8
                                                      , RBA_ECUSECU_CK_ULONG numEncDataLen_u32
                                                      , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                                      , RBA_ECUSECU_CK_ULONG_PTR numDataLen_pu32
                                                      );
typedef
uint32  (rba_EcuSecu_SecuAccGenerateRandom_tfct)( uint8 idPK_u8
                                                , uint8* xSeed_pu8
                                                , uint32 numSeedMaxLength_u32
                                                , uint32* numSeedLength_pu32
                                                );

typedef
uint32  (rba_EcuSecu_SecuAccVerify_tfct)( uint8 idPK_u8
                                        , uint8* xKey_pu8
                                        , uint32 numKeyLength_u32
                                        );



typedef
uint32 rba_EcuSecu_EcuMode_GetEcuMode_tfct (rba_EcuSecu_EcuMode_StM_tst *rba_EcuMode_stSM_pst);



typedef
void rba_EcuSecu_EcuMode_GetExtInfotfct (rba_EcuSecu_EcuMode_ExtInfo_tst *rba_EcuMode_ExtInfo_pst);



typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11Initialize_tfct)(RBA_ECUSECU_CK_VOID_PTR pInitArgs_pv);

typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11OpenSession_tfct)( RBA_ECUSECU_CK_SLOT_ID numSlotID_u32
                                                      , RBA_ECUSECU_CK_FLAGS xSessFlgs_u32
                                                      , uint32 xAppl_u32
                                                      , uint32 xNotify_u32
                                                      , RBA_ECUSECU_CK_SESSION_HANDLE_PTR xSessHndl_pu32
                                                      );

typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11CloseSession_tfct)(RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32);


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11CreateObject_tfct)(  RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                       , RBA_ECUSECU_CK_ATTRIBUTE_PTR xTemplate_pu32
                                                       , RBA_ECUSECU_CK_ULONG xCount_u32
                                                       , RBA_ECUSECU_CK_OBJECT_HANDLE_PTR xKeyHndl_pu32
                                                       );

typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11DestroyObject_tfct)(  RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                        , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_au32
                                                        );

typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11VerifyInit_tfct)( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                     , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                                     , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                                     );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11Verify_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                  , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                                  , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                                  , RBA_ECUSECU_CK_BYTE_PTR xSignature_pu8
                                                  , RBA_ECUSECU_CK_ULONG numSigLen_u32
                                                  );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11VerifyUpdate_tfct)( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                       , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                                       , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                                       );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11VerifyFinal_tfct)( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                      , RBA_ECUSECU_CK_BYTE_PTR xSignature_pu8
                                                      , RBA_ECUSECU_CK_ULONG numSigLen_u32
                                                      );


typedef
RBA_ECUSECU_CK_RV(rba_EcuSecu_PKCS11GenerateRandom_tfct)( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                        , RBA_ECUSECU_CK_BYTE_PTR xRandomData_pu8
                                                        , RBA_ECUSECU_CK_ULONG numRandomLen_u32
                                                        );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11DecryptInit_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                       , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                                       , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                                       );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11Decrypt_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                   , RBA_ECUSECU_CK_BYTE_PTR xEncData_pu8
                                                   , RBA_ECUSECU_CK_ULONG numEncDataLen_u32
                                                   , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                                   , RBA_ECUSECU_CK_ULONG_PTR numDataLen_pu32
                                                   );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11EncryptInit_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                       , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                                       , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                                       );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11Encrypt_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                   , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                                   , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                                   , RBA_ECUSECU_CK_BYTE_PTR xEncData_pu8
                                                   , RBA_ECUSECU_CK_ULONG_PTR numEncDataLen_pu32
                                                   );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11DigestInit_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                      , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                                      );


typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11DigestUpdate_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                        , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                                        , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                                        );

typedef
RBA_ECUSECU_CK_RV (rba_EcuSecu_PKCS11DigestFinal_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                                       , RBA_ECUSECU_CK_BYTE_PTR xDigest_pu8
                                                       , RBA_ECUSECU_CK_ULONG_PTR numDigestLen_pu32
                                                       );


typedef
uint32 (rba_EcuSecu_PKCS11SignInit_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                         , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                         , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                         );


typedef
uint32 (rba_EcuSecu_PKCS11SignUpdate_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                           , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                           , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                           );


typedef
uint32 (rba_EcuSecu_PKCS11SignFinal_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                          , RBA_ECUSECU_CK_BYTE_PTR xSignature_pu8
                                          , RBA_ECUSECU_CK_ULONG_PTR numSignatureLen_pu32
                                          );


typedef
uint32 (rba_EcuSecu_PKCS11Sign_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                     , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xSignature_pu8
                                     , RBA_ECUSECU_CK_ULONG_PTR numSignatureLen_pu32
                                     );


typedef
uint32 (rba_EcuSecu_PKCS11EncryptUpdate_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                              , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                              , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                              , RBA_ECUSECU_CK_BYTE_PTR xEncData_pu8
                                              , RBA_ECUSECU_CK_ULONG_PTR numEncDataLen_pu32
                                              );


typedef
uint32 (rba_EcuSecu_PKCS11EncryptFinal_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                             , RBA_ECUSECU_CK_BYTE_PTR xEncData_pu8
                                             , RBA_ECUSECU_CK_ULONG_PTR numEncDataLen_pu32
                                             );


typedef
uint32 (rba_EcuSecu_PKCS11DecryptFinal_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                             , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                             , RBA_ECUSECU_CK_ULONG_PTR numDataLen_pu32
                                             );


typedef
uint32 (rba_EcuSecu_PKCS11DecryptUpdate_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                              , RBA_ECUSECU_CK_BYTE_PTR xEncData_pu8
                                              , RBA_ECUSECU_CK_ULONG numEncDataLen_u32
                                              , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                              , RBA_ECUSECU_CK_ULONG_PTR numDataLen_pu32
                                              );


typedef
uint32 (rba_EcuSecu_UpdateKey_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                    , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                    , RBA_ECUSECU_CK_BYTE_PTR baseKeyPtr_pu8
                                    , RBA_ECUSECU_CK_ULONG lenBaseKey_u32
                                    , RBA_ECUSECU_CK_ATTRIBUTE_PTR newKeyTempl_ps
                                    , RBA_ECUSECU_CK_ULONG numTemplAttributes_u32
                                    , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                    );


typedef
uint32 (rba_EcuSecu_CheckKey_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                   , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                   , RBA_ECUSECU_CK_BYTE_PTR baseKeyPtr_pu8
                                   , RBA_ECUSECU_CK_ULONG lenBaseKey_u32
                                   , RBA_ECUSECU_CK_ATTRIBUTE_PTR keyTempl_ps
                                   , RBA_ECUSECU_CK_ULONG numTemplAttributes_u32
                                   , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                   );


typedef
uint32 (rba_EcuSecu_EncryptKey_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                     , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                     , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                     , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                     , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndlData_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xEncData_pu8
                                     , RBA_ECUSECU_CK_ULONG_PTR numEncDataLen_pu32
                                     );


typedef
uint32 (rba_EcuSecu_SetKeyStatus_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                       , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                       );


typedef
uint32 (rba_EcuSecu_GetKeyStatus_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                       , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                       , RBA_ECUSECU_CK_ULONG_PTR result_pu32
                                       );


typedef
uint32 (rba_EcuSecu_ResetKeyStatus_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                         , RBA_ECUSECU_CK_MECHANISM_PTR xMech_ps
                                         , RBA_ECUSECU_CK_BYTE_PTR baseKeyPtr_pu8
                                         , RBA_ECUSECU_CK_ULONG lenBaseKey_u32
                                         , RBA_ECUSECU_CK_ATTRIBUTE_PTR keyTempl_ps
                                         , RBA_ECUSECU_CK_ULONG numTemplAttributes_u32
                                         , RBA_ECUSECU_CK_OBJECT_HANDLE xKeyHndl_u32
                                         );


typedef
uint32 (rba_EcuSecu_StoreData_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                    , RBA_ECUSECU_CK_OBJECT_HANDLE xDataHndl_u32
                                    , RBA_ECUSECU_CK_ULONG numDataOffs_u32
                                    , RBA_ECUSECU_CK_ULONG numDataLen_u32
                                    , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                    );


typedef
uint32 (rba_EcuSecu_ReadData_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                   , RBA_ECUSECU_CK_OBJECT_HANDLE xDataHndl_u32
                                   , RBA_ECUSECU_CK_ULONG numDataOffs_u32
                                   , RBA_ECUSECU_CK_ULONG numDataLen_pu32
                                   , RBA_ECUSECU_CK_BYTE_PTR xData_pu8
                                   );


typedef
uint32 (rba_EcuSecu_SheLoadKey_tfct) ( RBA_ECUSECU_CK_SESSION_HANDLE xSessHndl_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xDataM1_pu8
                                     , RBA_ECUSECU_CK_ULONG numDataM1Len_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xDataM2_pu8
                                     , RBA_ECUSECU_CK_ULONG numDataM2Len_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xDataM3_pu8
                                     , RBA_ECUSECU_CK_ULONG numDataM3Len_u32
                                     , RBA_ECUSECU_CK_BYTE_PTR xDataM4_pu8
                                     , RBA_ECUSECU_CK_ULONG_PTR numDataM4Len_pu32
                                     , RBA_ECUSECU_CK_BYTE_PTR xDataM5_pu8
                                     , RBA_ECUSECU_CK_ULONG_PTR numDataM5Len_pu32
                                     );


typedef
uint32 (rba_EcuSecu_GetHSMStartAddress_tfct) (void);


typedef
uint8 (rba_EcuSecu_HostFlashOperations_tfct) ( uint8 Caller_ID_u8
                                             , uint8 Operation_u8
                                             );

typedef
uint32 (rba_EcuSecu_GetLogData_tfct) (uint8 idLogType_u8, uint8* xResultBuf_pu8, uint8 swtEncryptLog_u8);

/* RBA_ECUSECU_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
