/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_EcuSecu$
 * $Class_____:HT$
 * $Name______:rba_EcuSecu_CryObj_Cfg_Tmp$
 * $Variant___:AR40.1.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef rba_EcuSecu_CryObj_CFG_TMP_H
#define rba_EcuSecu_CryObj_CFG_TMP_H

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#if 0

/*PreDefined Objects enumerations*/
typedef enum
{
    rba_CryObj_MEDC17_PublicKey_1_e = 256,
    rba_CryObj_MEDC17_PublicKey_2_e = 257,
    rba_CryObj_MEDC17_PublicKey_3_e = 258,
    rba_CryObj_MEDC17_PublicKey_4_e = 259,
    rba_CryObj_Certificate_1_e = 265,
    rba_CryObj_Certificate_2_e = 266,
    rba_CryObj_Certificate_3_e = 267,
    rba_CryObj_Certificate_4_e = 268,
    rba_CryObj_MEDC17_SymmKey_1_e = 274,
    rba_CryObj_MEDC17_SymmKey_2_e = 275,
    rba_CryObj_MEDC17_SymmKey_3_e = 276,
    rba_CryObj_MEDC17_SymmKey_4_e = 277,
    rba_CryObj_OID_1_e = 283,
    rba_CryObj_OID_2_e = 284,
    rba_CryObj_OID_3_e = 285,
    rba_CryObj_OID_4_e = 286,
    rba_CryObj_RSAKey_128_1_e = 292,
    rba_CryObj_RSAKey_128_2_e = 293,
    rba_CryObj_RSAKey_128_3_e = 294,
    rba_CryObj_RSAKey_128_4_e = 295,
    rba_CryObj_RSAKey_128_5_e = 296,
    rba_CryObj_RSAKey_128_6_e = 297,
    rba_CryObj_RSAKey_256_1_e = 304,
    rba_CryObj_RSAKey_256_2_e = 305,
    rba_CryObj_RSAKey_256_3_e = 306,
    rba_CryObj_RSAKey_256_4_e = 307,
    rba_CryObj_RSAKey_256_5_e = 308,
    rba_CryObj_RSAKey_256_6_e = 309,
    rba_CryObj_SecData_256_1_1_e = 314,
    rba_CryObj_SecData_256_1_2_e = 315,
    rba_CryObj_SecData_256_1_3_e = 316,
    rba_CryObj_SecData_128_1_1_e = 322,
    rba_CryObj_SecData_128_1_2_e = 323,
    rba_CryObj_SecData_128_1_3_e = 324,
    rba_CryObj_SecData_64_1_1_e = 330,
    rba_CryObj_SecData_64_1_2_e = 331,
    rba_CryObj_SecData_64_1_3_e = 332,
    rba_CryObj_SecData_32_1_1_e = 338,
    rba_CryObj_SecData_32_1_2_e = 339,
    rba_CryObj_SecData_32_1_3_e = 340,
    rba_CryObj_SecData_256_2_1_e = 347,
    rba_CryObj_SecData_256_2_2_e = 348,
    rba_CryObj_SecData_128_2_1_e = 354,
    rba_CryObj_SecData_128_2_2_e = 355,
    rba_CryObj_SecData_64_2_1_e = 361,
    rba_CryObj_SecData_64_2_2_e = 362,
    rba_CryObj_SecData_32_2_1_e = 368,
    rba_CryObj_SecData_32_2_2_e = 369,
    rba_CryObj_MAC_TABLE_e = 373,
    rba_CryObj_AESKey_16_2_1_e = 378,
    rba_CryObj_AESKey_16_2_2_e = 379,
    rba_CryObj_AESKey_16_2_3_e = 380,
    rba_CryObj_AESKey_16_2_4_e = 381,
    rba_CryObj_AESKey_16_2_5_e = 382,
    rba_CryObj_AESKey_16_2_6_e = 383,
    rba_CryObj_AESKey_16_2_7_e = 384,
    rba_CryObj_AESKey_16_2_8_e = 385,
    rba_CryObj_AESKey_16_2_9_e = 386,
    rba_CryObj_AESKey_16_2_10_e = 387,
    rba_CryObj_AESKey_16_2_11_e = 388,
    rba_CryObj_AESKey_16_2_12_e = 389,
    rba_CryObj_AESKey_16_2_13_e = 390,
    rba_CryObj_AESKey_16_2_14_e = 391,
    rba_CryObj_AESKey_16_2_15_e = 392,
    rba_CryObj_AESKey_16_2_16_e = 393,
    rba_CryObj_AESKey_16_2_17_e = 394,
    rba_CryObj_AESKey_16_2_18_e = 395,
    rba_CryObj_AESKey_16_2_19_e = 396,
    rba_CryObj_AESKey_16_2_20_e = 397,
    rba_CryObj_AESKey_None_e = 416,
    rba_CryObj_AESKey_HW00_e = 417,
    rba_CryObj_AESKey_HW01_e = 418,
    rba_CryObj_AESKey_Master_e = 421,
    rba_CryObj_AESKey_SafeKey_e = 422,
    rba_CryObj_AESKey_UnsafeKey_e = 423,
    rba_CryObj_AESKey_Internal_Integrity_e = 432,
    rba_CryObj_AESKey_Internal_Encryption_e = 433,
    rba_CryObj_AESKey_Internal_RTTDMAC_e = 434,
    rba_CryObj_MAC_Admin_e = 448,
    rba_CryObj_PAVFlag_e = 449,
    rba_CryObj_SilentAlarm_1_e = 453,
    rba_CryObj_SilentAlarm_2_e = 454,
    rba_CryObj_SilentAlarm_3_e = 455,
    rba_CryObj_EventLogging_1_e = 464,
    rba_CryObj_EventLogging_2_e = 465,
    rba_CryObj_EventLogging_3_e = 466,
    rba_CryObj_EventLogging_4_e = 467,
    rba_CryObj_EventLogging_5_e = 468,
    rba_CryObj_EventLogging_General_e = 469,
    rba_CryObj_SwitchOver_e = 474,
    rba_CryObj_ErrLog_ExceptionData_e = 512
} rba_CryObj_xPreDefObject_ten;

// Length of rba_CryObj_MEDC17_PublicKey_1_e
#define RBA_CRYOBJ_MEDC17_PUBLICKEY_1_E_LEN 128
// Length of rba_CryObj_MEDC17_PublicKey_2_e
#define RBA_CRYOBJ_MEDC17_PUBLICKEY_2_E_LEN 128
// Length of rba_CryObj_MEDC17_PublicKey_3_e
#define RBA_CRYOBJ_MEDC17_PUBLICKEY_3_E_LEN 128
// Length of rba_CryObj_MEDC17_PublicKey_4_e
#define RBA_CRYOBJ_MEDC17_PUBLICKEY_4_E_LEN 128
// Length of rba_CryObj_MEDC17_SymmKey_1_e
#define RBA_CRYOBJ_MEDC17_SYMMKEY_1_E_LEN 16
// Length of rba_CryObj_MEDC17_SymmKey_2_e
#define RBA_CRYOBJ_MEDC17_SYMMKEY_2_E_LEN 16
// Length of rba_CryObj_MEDC17_SymmKey_3_e
#define RBA_CRYOBJ_MEDC17_SYMMKEY_3_E_LEN 16
// Length of rba_CryObj_MEDC17_SymmKey_4_e
#define RBA_CRYOBJ_MEDC17_SYMMKEY_4_E_LEN 16
// Length of rba_CryObj_RSAKey_128_1_e
#define RBA_CRYOBJ_RSAKEY_128_1_E_LEN 128
// Length of rba_CryObj_RSAKey_128_2_e
#define RBA_CRYOBJ_RSAKEY_128_2_E_LEN 128
// Length of rba_CryObj_RSAKey_128_3_e
#define RBA_CRYOBJ_RSAKEY_128_3_E_LEN 128
// Length of rba_CryObj_RSAKey_128_4_e
#define RBA_CRYOBJ_RSAKEY_128_4_E_LEN 128
// Length of rba_CryObj_RSAKey_128_5_e
#define RBA_CRYOBJ_RSAKEY_128_5_E_LEN 128
// Length of rba_CryObj_RSAKey_128_6_e
#define RBA_CRYOBJ_RSAKEY_128_6_E_LEN 128
// Length of rba_CryObj_RSAKey_256_1_e
#define RBA_CRYOBJ_RSAKEY_256_1_E_LEN 256
// Length of rba_CryObj_RSAKey_256_2_e
#define RBA_CRYOBJ_RSAKEY_256_2_E_LEN 256
// Length of rba_CryObj_RSAKey_256_3_e
#define RBA_CRYOBJ_RSAKEY_256_3_E_LEN 256
// Length of rba_CryObj_RSAKey_256_4_e
#define RBA_CRYOBJ_RSAKEY_256_4_E_LEN 256
// Length of rba_CryObj_RSAKey_256_5_e
#define RBA_CRYOBJ_RSAKEY_256_5_E_LEN 256
// Length of rba_CryObj_RSAKey_256_6_e
#define RBA_CRYOBJ_RSAKEY_256_6_E_LEN 256
// Length of rba_CryObj_SecData_256_1_1_e
#define RBA_CRYOBJ_SECDATA_256_1_1_E_LEN 256
// Length of rba_CryObj_SecData_256_1_2_e
#define RBA_CRYOBJ_SECDATA_256_1_2_E_LEN 256
// Length of rba_CryObj_SecData_256_1_3_e
#define RBA_CRYOBJ_SECDATA_256_1_3_E_LEN 256
// Length of rba_CryObj_SecData_128_1_1_e
#define RBA_CRYOBJ_SECDATA_128_1_1_E_LEN 128
// Length of rba_CryObj_SecData_128_1_2_e
#define RBA_CRYOBJ_SECDATA_128_1_2_E_LEN 128
// Length of rba_CryObj_SecData_128_1_3_e
#define RBA_CRYOBJ_SECDATA_128_1_3_E_LEN 128
// Length of rba_CryObj_SecData_64_1_1_e
#define RBA_CRYOBJ_SECDATA_64_1_1_E_LEN 64
// Length of rba_CryObj_SecData_64_1_2_e
#define RBA_CRYOBJ_SECDATA_64_1_2_E_LEN 64
// Length of rba_CryObj_SecData_64_1_3_e
#define RBA_CRYOBJ_SECDATA_64_1_3_E_LEN 64
// Length of rba_CryObj_SecData_32_1_1_e
#define RBA_CRYOBJ_SECDATA_32_1_1_E_LEN 32
// Length of rba_CryObj_SecData_32_1_2_e
#define RBA_CRYOBJ_SECDATA_32_1_2_E_LEN 32
// Length of rba_CryObj_SecData_32_1_3_e
#define RBA_CRYOBJ_SECDATA_32_1_3_E_LEN 32
// Length of rba_CryObj_SecData_256_2_1_e
#define RBA_CRYOBJ_SECDATA_256_2_1_E_LEN 256
// Length of rba_CryObj_SecData_256_2_2_e
#define RBA_CRYOBJ_SECDATA_256_2_2_E_LEN 256
// Length of rba_CryObj_SecData_128_2_1_e
#define RBA_CRYOBJ_SECDATA_128_2_1_E_LEN 128
// Length of rba_CryObj_SecData_128_2_2_e
#define RBA_CRYOBJ_SECDATA_128_2_2_E_LEN 128
// Length of rba_CryObj_SecData_64_2_1_e
#define RBA_CRYOBJ_SECDATA_64_2_1_E_LEN 64
// Length of rba_CryObj_SecData_64_2_2_e
#define RBA_CRYOBJ_SECDATA_64_2_2_E_LEN 64
// Length of rba_CryObj_SecData_32_2_1_e
#define RBA_CRYOBJ_SECDATA_32_2_1_E_LEN 32
// Length of rba_CryObj_SecData_32_2_2_e
#define RBA_CRYOBJ_SECDATA_32_2_2_E_LEN 32
// Length of rba_CryObj_MAC_TABLE_e
#define RBA_CRYOBJ_MAC_TABLE_E_LEN 272
// Length of rba_CryObj_AESKey_16_2_1_e
#define RBA_CRYOBJ_AESKEY_16_2_1_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_2_e
#define RBA_CRYOBJ_AESKEY_16_2_2_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_3_e
#define RBA_CRYOBJ_AESKEY_16_2_3_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_4_e
#define RBA_CRYOBJ_AESKEY_16_2_4_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_5_e
#define RBA_CRYOBJ_AESKEY_16_2_5_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_6_e
#define RBA_CRYOBJ_AESKEY_16_2_6_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_7_e
#define RBA_CRYOBJ_AESKEY_16_2_7_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_8_e
#define RBA_CRYOBJ_AESKEY_16_2_8_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_9_e
#define RBA_CRYOBJ_AESKEY_16_2_9_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_10_e
#define RBA_CRYOBJ_AESKEY_16_2_10_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_11_e
#define RBA_CRYOBJ_AESKEY_16_2_11_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_12_e
#define RBA_CRYOBJ_AESKEY_16_2_12_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_13_e
#define RBA_CRYOBJ_AESKEY_16_2_13_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_14_e
#define RBA_CRYOBJ_AESKEY_16_2_14_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_15_e
#define RBA_CRYOBJ_AESKEY_16_2_15_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_16_e
#define RBA_CRYOBJ_AESKEY_16_2_16_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_17_e
#define RBA_CRYOBJ_AESKEY_16_2_17_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_18_e
#define RBA_CRYOBJ_AESKEY_16_2_18_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_19_e
#define RBA_CRYOBJ_AESKEY_16_2_19_E_LEN 22
// Length of rba_CryObj_AESKey_16_2_20_e
#define RBA_CRYOBJ_AESKEY_16_2_20_E_LEN 22
// Length of rba_CryObj_AESKey_Internal_Integrity_e
#define RBA_CRYOBJ_AESKEY_INTERNAL_INTEGRITY_E_LEN 16
// Length of rba_CryObj_AESKey_Internal_Encryption_e
#define RBA_CRYOBJ_AESKEY_INTERNAL_ENCRYPTION_E_LEN 16
// Length of rba_CryObj_AESKey_Internal_RTTDMAC_e
#define RBA_CRYOBJ_AESKEY_INTERNAL_RTTDMAC_E_LEN 16
// Length of rba_CryObj_MAC_Admin_e
#define RBA_CRYOBJ_MAC_ADMIN_E_LEN 5
// Length of rba_CryObj_PAVFlag_e
#define RBA_CRYOBJ_PAVFLAG_E_LEN 1
// Length of rba_CryObj_SilentAlarm_1_e
#define RBA_CRYOBJ_SILENTALARM_1_E_LEN 6
// Length of rba_CryObj_SilentAlarm_2_e
#define RBA_CRYOBJ_SILENTALARM_2_E_LEN 6
// Length of rba_CryObj_SilentAlarm_3_e
#define RBA_CRYOBJ_SILENTALARM_3_E_LEN 6
// Length of rba_CryObj_EventLogging_1_e
#define RBA_CRYOBJ_EVENTLOGGING_1_E_LEN 21
// Length of rba_CryObj_EventLogging_2_e
#define RBA_CRYOBJ_EVENTLOGGING_2_E_LEN 21
// Length of rba_CryObj_EventLogging_3_e
#define RBA_CRYOBJ_EVENTLOGGING_3_E_LEN 21
// Length of rba_CryObj_EventLogging_4_e
#define RBA_CRYOBJ_EVENTLOGGING_4_E_LEN 21
// Length of rba_CryObj_EventLogging_5_e
#define RBA_CRYOBJ_EVENTLOGGING_5_E_LEN 21
// Length of rba_CryObj_EventLogging_General_e
#define RBA_CRYOBJ_EVENTLOGGING_GENERAL_E_LEN 6
// Length of rba_CryObj_SwitchOver_e
#define RBA_CRYOBJ_SWITCHOVER_E_LEN 40
// Length of rba_CryObj_ErrLog_ExceptionData_e
#define RBA_CRYOBJ_ERRLOG_EXCEPTIONDATA_E_LEN 56


/* RTTD properties */
typedef struct
{
    /* Block Size */
    uint16 xBlockSize_u16;
    /* Debounce */
    uint8 xDebounce_u8;
    /* Delay */
    uint8 xDelay_u8;

} __attribute__((packed)) rba_CryObj_xRTTD_tst;

/*usages for cryptographic objects */
typedef enum
{
    RBA_CRYOBJ_CBPROGAUTH_E,
    RBA_CRYOBJ_HSMDUMP_E,
    RBA_CRYOBJ_SIGGENMEMLAY_E,
    RBA_CRYOBJ_RBPROGAUTH_E,
    RBA_CRYOBJ_SIGGENTSW_E,
    RBA_CRYOBJ_TSWPROGAUTH_E,
    RBA_CRYOBJ_TSWPROGAUTHMDG1_E,
    RBA_CRYOBJ_TSWPROGAUTHLEG_E
}rba_CryObj_xUsages_ten;

/* Usage Mapping */
typedef struct
{
    /* Usage */
    uint8 xUsage_u8;
    /* Number of entries */
    uint8 xNumMapEntries_u8;
    /* Index of the Array */
    uint8 xArrayIdx_u8;

} __attribute__((packed)) rba_CryObj_xUsageMap_tst;

/* Usage Cryptographic objects array entry type */
typedef struct
{
    /* User defined ID */
    sint16 xUserDefId_s16;
    /* Object Type */
    uint8 xObjType_u8;

} __attribute__((packed)) rba_CryObj_xUsageMapArrayType_tst;

/* Common table entry type */
typedef struct
{
    /* Predefined Object */
    uint16 xPreDefObj_u16;
    /* Object Type */
    uint8 xObjType_u8;
    /* Link to the type specific object */
    const void* xProp_pv;

} __attribute__((packed)) rba_CryObj_xMasterTabEntry_tst;

/* EcuSecu Configuration structure */
typedef struct
{
    /*Configuration flags*/
    uint8 stFlags_u8;
    /*Number of configured Cryptographic Objects*/
    uint8 nrCryptObjs_u8;
    /*Number of entries in the Mapping array structure*/
    uint8 nrUsageMapping_u8;
    /*Not used*/
    uint8 xUnused1_u8;
    /*Maximum wait in HSM RAM*/
    uint16 xRAMOSWait_u16;
    /*RTTD parameters*/
    rba_CryObj_xRTTD_tst rba_CryObj_xRTTD_st;
    /*Usage Mapping*/
    /*Always use nrUsageMapping_u8 for the correct size of the array*/
    const rba_CryObj_xUsageMap_tst (*rba_CryObj_xUsageMap_pcast)[];
    const rba_CryObj_xUsageMapArrayType_tst (*rba_CryObj_xUsageMapCryObj_pcast)[];
    /*CRC32 digest of all the config data */
    const uint32* rba_CryObj_xCrc32Digest_pu32;
    /*Always use nrCryptObjs_u8 for the correct size of the array*/
    /*Master Array with all the user configured cryptographic objects*/
    /* MISRA Constraint 0642 VIOLATION: Cannot know the size of the array as it is generated during the MX18 build
    Should be changed into a pointer later on to avoid the MISRA warning*/
    const rba_CryObj_xMasterTabEntry_tst xCryptObjs_s[];
} __attribute__((packed)) rba_EcuSecuHSM_xConfig_tst;

/* EcuSecuSrv Configuration structure */
typedef struct
{
    /*Configuration flags*/
    uint8 stFlags_u8;
    /*Number of configured Cryptographic Objects*/
    uint8 nrCryptObjs_u8;
    /*Number of entries in the Mapping array structure*/
    uint8 nrUsageMapping_u8;
    /*Not used*/
    uint8 xUnused1_u8;
    /*clock Frequency divider for JDP*/
    uint32 xFreqDiv_u32;

} __attribute__((packed)) rba_EcuSecuSrv_xConfig_tst;


/*Types of cryptographic objects */
typedef enum
{
    RBA_CRYOBJ_AESKEY_E,
    RBA_CRYOBJ_CERTIFICATE_E,
    RBA_CRYOBJ_MEDC17_PUBLICKEY_E,
    RBA_CRYOBJ_MEDC17_SYMMETKEY_E,
    RBA_CRYOBJ_OBJECT_IDENTIFIER_E,
    RBA_CRYOBJ_RSAKEY_E,
    RBA_CRYOBJ_SECRETDATA_E
}rba_CryObj_xTypes_ten;

/*Types of AES Algorithm*/
typedef enum
{
    RBA_CRYOBJ_AES_ECB_128_E,
    RBA_CRYOBJ_AES_CBC_128_E,
    RBA_CRYOBJ_AES_OFB_128_E,
    RBA_CRYOBJ_AES_CFB_128_E,
    RBA_CRYOBJ_AES_CTR_128_E,
    RBA_CRYOBJ_AES_XTS_128_E,
    RBA_CRYOBJ_AES_CMAC_128_E,
    RBA_CRYOBJ_AES_GCM_128_E
}rba_CryObj_xAlgoIdent_ten;

/*Types of AES Check modes*/
typedef enum
{
    rba_CryObj_AESKey_Allowed_e,
    rba_CryObj_AESKey_Forbidden_e
}rba_CryObj_xCheckModes_ten;

/* AES specific properties */
typedef struct
{
    /* AES Algorithm Type */
    uint8 xAESAlgo_u8;
    /* Check mode */
    uint8 xAESCkMode_u8;
    /* User defined ID */
    sint16 xUserDefId_s16;
    /* Master Key */
    uint16 xMasterKey_u16;
    /* Encryption Key */
    uint16 xEncrKey_u16;
    /* Pointer to the Test String with status byte*/
    const uint8* xAESTestString_pu8;

} __attribute__((packed)) rba_CryObj_xAESTabEntry_tst;

/* MEDC17 Public Keys specific properties */
typedef struct
{
    uint32 nrExponent_u32;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 xModSize_u8;
    const uint8* xModulus_pau8;

} __attribute__((packed)) rba_CryObj_xPubKeyTabEntry_tst;

/* MEDC17 Symmetric Keys specific properties */
typedef struct
{
    uint32 nrExponent_u32;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 xModSize_u8;
    const uint8* xModulus_pau8;

}__attribute__((packed)) rba_CryObj_xSymmTabEntry_tst;

/*Certificate Class*/
typedef enum
{
    rba_CryObj_Certificate_Root_e,
    rba_CryObj_Certificate_User_e
}rba_CryObj_xCertClass_ten;

/* Certificate specific properties */
typedef struct
{
    uint16 nrSubjectSize_u16;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 const* xSubject_pau8;
    uint16 nrCertSize_u16;
    uint8 const* xCertifcate_pau8;
    uint8 xCertFlags_u8;

} __attribute__((packed)) rba_CryObj_xCertTabEntry_tst;

/* OID Table specific properties */
typedef struct
{
     uint16 nrCodedOIDSize_u16;
     /* User defined ID */
     sint16 xUserDefId_s16;
     uint8 const* xCodedOID_pau8;
}__attribute__((packed)) rba_CryObj_xOIDTabEntry_tst;

/* RSA Table specific properties */
typedef struct
{
    uint16 nrRSAKeySize_u16;
    uint16 nrRSAExSize_u16;
    /* User defined ID */
    sint16 xUserDefId_s16;
    uint8 const* xRSAKey_pau8;
    uint8 const* xRSAEx_pau8;

}__attribute__((packed)) rba_CryObj_xRSATabEntry_tst;

/* Secret Data specific properties */
typedef struct
{
    uint16 nrSecretDataSize_u16;
    /* User defined ID */
    sint16 xUserDefId_s16;
    /* Test data from User*/
    uint8 const* xTestData_pau8;
    /* Init data as fill bytes incase the FEE block is corrupt*/
    uint8 const* xInitData_pau8;

} __attribute__((packed)) rba_CryObj_xSecDataTabEntry_tst;

/* Table of static properties for each cryptographic object */
typedef struct
{
    /*FEE presistent ID */
    uint16 xFEEPersistentID_u16;
    /* Predefined Object */
    uint16 xPreDefObj_u16;
    /* FEE Index */
    uint16 idxFEE_u16;
    /* FEE Length */
    uint16 nrFEESize_u16;
    /* Actual Length */
    uint16 nrSize_u16;
    /* Flags: Each bit has a special significance*/
    /* Bit 0 :: 1 - Stored in FEE */
    uint32 flgProp_u32;

} __attribute__((packed)) rba_CryObj_xProp_tst;

/*PreDefined Objects static properties */
extern const rba_CryObj_xProp_tst rba_CryObj_xProp_s[91];

/*EcuSecuHSM configuration structure */
extern const rba_EcuSecuHSM_xConfig_tst rba_EcuSecuHSM_xConfig_cs;

/*EcuSecuSrv configuration structure */
extern const rba_EcuSecuSrv_xConfig_tst rba_EcuSecuSrv_xConfig_cs;

/*Usage Mapping*/
/*Always use nrUsageMapping_u8 for the correct size of the array*/
extern const rba_CryObj_xUsageMap_tst rba_CryObj_xUsageMap_cast[];
extern const rba_CryObj_xUsageMapArrayType_tst rba_CryObj_xUsageMapCryObj_cast[];



// Masks required to access the Flag information in rba_CryObj_xProp_tst
#define RBA_CRYOBJ_FLAG_INFEE ((uint32)1 <<  0)
#define RBA_CRYOBJ_FLAG_INT_CRYOBJ_FEE ((uint32)1 <<  1)


/* RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_MX17PUBKEY_E Public Key Modulus */
extern const uint8 xPubKeyModulus0_au8[128];

/* RBA_CRYOBJ_BOSCH_COMMON_AUTH_TSW_MDG1_V001_MX17PUBKEY_E Public Key Modulus */
extern const uint8 xPubKeyModulus1_au8[128];

/* RBA_CRYOBJ_CERTIFICATE_1_CERT_E certificate subject */
extern const uint8 xCertSubject0_au8[30];

/* RBA_CRYOBJ_CERTIFICATE_1_CERT_E certificate content */
extern const uint8 xCertContent0_au8[671];

/* RBA_CRYOBJ_CERTIFICATE_2_CERT_E certificate subject */
extern const uint8 xCertSubject1_au8[28];

/* RBA_CRYOBJ_CERTIFICATE_2_CERT_E certificate content */
extern const uint8 xCertContent1_au8[669];

/* RBA_CRYOBJ_CERTIFICATE_3_CERT_E certificate subject */
extern const uint8 xCertSubject2_au8[24];

/* RBA_CRYOBJ_CERTIFICATE_3_CERT_E certificate content */
extern const uint8 xCertContent2_au8[659];

/* RBA_CRYOBJ_USERCERT_HSMUPLOAD_CERT_E certificate subject */
extern const uint8 xCertSubject3_au8[34];

/* RBA_CRYOBJ_USERCERT_HSMUPLOAD_CERT_E certificate content */
extern const uint8 xCertContent3_au8[686];

/* RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_SYMMKEY_E Symmetric Key Modulus */
extern const uint8 xSymmKeyModulus0_au8[16];

/* RBA_CRYOBJ_OID_1_OID_E OID coded*/
extern const uint8 xOIDCoded0_au8[15];

/* RBA_CRYOBJ_OID2_OID_E OID coded*/
extern const uint8 xOIDCoded1_au8[16];

/* RBA_CRYOBJ_RSA_KEY_3_RSAPUBKEY_E RSA Key content */
extern const uint8 xRSAKey0_au8[128];

/* RBA_CRYOBJ_RSA_KEY_3_RSAPUBKEY_E RSA Key Exponent */
extern const uint8 xRSAKeyExp0_au8[3];

/* RBA_CRYOBJ_RSA_KEY_1_RSAPUBKEY_E RSA Key content */
extern const uint8 xRSAKey1_au8[256];

/* RBA_CRYOBJ_RSA_KEY_1_RSAPUBKEY_E RSA Key Exponent */
extern const uint8 xRSAKeyExp1_au8[3];

/* RBA_CRYOBJ_RSA_KEY_2_RSAPUBKEY_E RSA Key content */
extern const uint8 xRSAKey2_au8[256];

/* RBA_CRYOBJ_RSA_KEY_2_RSAPUBKEY_E RSA Key Exponent */
extern const uint8 xRSAKeyExp2_au8[3];

/* RBA_CRYOBJ_TEST_KEY_FOR_RSA_OAEP_RSAPUBKEY_E RSA Key content */
extern const uint8 xRSAKey3_au8[256];

/* RBA_CRYOBJ_TEST_KEY_FOR_RSA_OAEP_RSAPUBKEY_E RSA Key Exponent */
extern const uint8 xRSAKeyExp3_au8[3];


/* RBA_CRYOBJ_EXAMPLE_256_INDEX_1_SECDATA_E Secret Data Init values */
extern const uint8 xSecDataInitData0_au8[256];


/* RBA_CRYOBJ_EXAMPLE_64_INDEX_1_SECDATA_E Secret Data Init values */
extern const uint8 xSecDataInitData1_au8[64];


/* RBA_CRYOBJ_EXAMPLE_32_INDEX_1_SECDATA_E Secret Data Init values */
extern const uint8 xSecDataInitData2_au8[32];

/* RBA_CRYOBJ_TESTCD_SIA_MASTER_KEY_AESKEY_E AES Test Key content */
extern const uint8 xAESTestKey8_au8[22];

/* RBA_CRYOBJ_NIST_SP800_108_KDF_TEST_KEY_AESKEY_E AES Test Key content */
extern const uint8 xAESTestKey10_au8[22];

/* RBA_CRYOBJ_SECURE_BOOT_KEY_AESKEY_E AES Test Key content */
extern const uint8 xAESTestKey11_au8[22];

/* RBA_CRYOBJ_PRNG_AES_IN_OFB_MODE_KEY_AESKEY_E AES Test Key content */
extern const uint8 xAESTestKey12_au8[22];

/* RBA_CRYOBJ_NIST_SP800_38A_AESKEY_E AES Test Key content */
extern const uint8 xAESTestKey13_au8[22];


/*Properties of MEDC17 Public Keys Cryptographic Objects*/
extern const rba_CryObj_xPubKeyTabEntry_tst rba_CryObj_xPubKey_acs[2];


/*Properties of AES Cryptographic Objects*/
extern const rba_CryObj_xAESTabEntry_tst rba_CryObj_xAES_acs[14];


/*Properties of certificate Cryptographic Objects*/
extern const rba_CryObj_xCertTabEntry_tst rba_CryObj_xCert_acs[4];


/*Properties of MEDC17 Symmetric Keys Cryptographic Objects*/
extern const rba_CryObj_xSymmTabEntry_tst rba_CryObj_xSymmKey_acs[1];


/*Properties of OID Cryptographic Objects*/
extern const rba_CryObj_xOIDTabEntry_tst rba_CryObj_xOID_acs[2];


/*Properties of RSA Cryptographic Objects*/
extern const rba_CryObj_xRSATabEntry_tst rba_CryObj_xRSA_acs[4];


/*Properties of Secret Data Cryptographic Objects*/
extern const rba_CryObj_xSecDataTabEntry_tst rba_CryObj_xSecData_acs[5];


/*Properties of CRC32 Digest Object*/
extern const uint32 rba_CryObj_xCrc32Digest_u32;


#endif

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
