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
 * $Name______:rba_EcuSecu_CryObj_Cfg$
 * $Variant___:AR40.1.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef rba_EcuSecu_CryObj_CFG_H
#define rba_EcuSecu_CryObj_CFG_H

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/


/*These are alias to the User Defined Objects but the values are fixed by HSM and not decided by the user*/
typedef enum
{
//Alias for User Defined Enums 
    RBA_CRYOBJ_ALIAS_BOSCH_P_0_AUTH_PROG_MEDC17_V001_MX17PUBKEY_E = 256,
    RBA_CRYOBJ_ALIAS_BOSCH_COMMON_AUTH_TSW_MDG1_V001_MX17PUBKEY_E = 257,
    RBA_CRYOBJ_ALIAS_CERTIFICATE_1_CERT_E = 265,
    RBA_CRYOBJ_ALIAS_CERTIFICATE_2_CERT_E = 266,
    RBA_CRYOBJ_ALIAS_CERTIFICATE_3_CERT_E = 267,
    RBA_CRYOBJ_ALIAS_USERCERT_HSMUPLOAD_CERT_E = 268,
    RBA_CRYOBJ_ALIAS_BOSCH_P_0_AUTH_PROG_MEDC17_V001_SYMMKEY_E = 274,
    RBA_CRYOBJ_ALIAS_OID_1_OID_E = 283,
    RBA_CRYOBJ_ALIAS_OID2_OID_E = 284,
    RBA_CRYOBJ_ALIAS_RSA_KEY_3_RSAPUBKEY_E = 292,
    RBA_CRYOBJ_ALIAS_RSA_KEY_1_RSAPUBKEY_E = 304,
    RBA_CRYOBJ_ALIAS_RSA_KEY_2_RSAPUBKEY_E = 305,
    RBA_CRYOBJ_ALIAS_TEST_KEY_FOR_RSA_OAEP_RSAPUBKEY_E = 306,
    RBA_CRYOBJ_ALIAS_EXAMPLE_256_INDEX_1_SECDATA_E = 314,
    RBA_CRYOBJ_ALIAS_EXAMPLE_64_INDEX_1_SECDATA_E = 330,
    RBA_CRYOBJ_ALIAS_EXAMPLE_32_INDEX_1_SECDATA_E = 338,
    RBA_CRYOBJ_ALIAS_EXAMPLE_32_INDEX_2_SECDATA_E = 339,
    RBA_CRYOBJ_ALIAS_EXAMPLE_128_INDEX_1_SECDATA_E = 354,
    RBA_CRYOBJ_ALIAS_SHE_MASTER_KEY_AESKEY_E = 378,
    RBA_CRYOBJ_ALIAS_SHE_KEY_01_AESKEY_E = 381,
    RBA_CRYOBJ_ALIAS_SHE_KEY_02_AESKEY_E = 382,
    RBA_CRYOBJ_ALIAS_SHE_KEY_03_AESKEY_E = 383,
    RBA_CRYOBJ_ALIAS_SHE_KEY_09_AESKEY_E = 384,
    RBA_CRYOBJ_ALIAS_SHE_KEY_10_AESKEY_E = 385,
    RBA_CRYOBJ_ALIAS_TESTCD_KEY_0_FOR_POSITIVE_TESTS_AESKEY_E = 387,
    RBA_CRYOBJ_ALIAS_TESTCD_KEY_1_FOR_NEGATIVE_TESTS_AESKEY_E = 388,
    RBA_CRYOBJ_ALIAS_TESTCD_SIA_MASTER_KEY_AESKEY_E = 389,
    RBA_CRYOBJ_ALIAS_TESTCD_SIA_SLAVE_KEY_AESKEY_E = 390,
    RBA_CRYOBJ_ALIAS_NIST_SP800_108_KDF_TEST_KEY_AESKEY_E = 391,
    RBA_CRYOBJ_ALIAS_SECURE_BOOT_KEY_AESKEY_E = 395,
    RBA_CRYOBJ_ALIAS_PRNG_AES_IN_OFB_MODE_KEY_AESKEY_E = 396,
    RBA_CRYOBJ_ALIAS_NIST_SP800_38A_AESKEY_E = 397
} rba_CryObj_xAliasUsrDefObject_ten;

/*User defined enumerations*/
typedef enum
{
    //User Defined Enums 
    RBA_CRYOBJ_CERTIFICATE_3_CERT_E = 0,
    RBA_CRYOBJ_OID_1_OID_E = 0,
    RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_MX17PUBKEY_E = 0,
    RBA_CRYOBJ_CERTIFICATE_2_CERT_E = 1,
    RBA_CRYOBJ_OID2_OID_E = 1,
    RBA_CRYOBJ_EXAMPLE_32_INDEX_1_SECDATA_E = 1,
    RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_SYMMKEY_E = 1,
    RBA_CRYOBJ_SHE_MASTER_KEY_AESKEY_E = 1,
    RBA_CRYOBJ_EXAMPLE_64_INDEX_1_SECDATA_E = 2,
    RBA_CRYOBJ_CERTIFICATE_1_CERT_E = 2,
    RBA_CRYOBJ_BOSCH_COMMON_AUTH_TSW_MDG1_V001_MX17PUBKEY_E = 2,
    RBA_CRYOBJ_EXAMPLE_128_INDEX_1_SECDATA_E = 3,
    RBA_CRYOBJ_RSA_KEY_2_RSAPUBKEY_E = 3,
    RBA_CRYOBJ_SHE_KEY_01_AESKEY_E = 4,
    RBA_CRYOBJ_EXAMPLE_256_INDEX_1_SECDATA_E = 4,
    RBA_CRYOBJ_SHE_KEY_02_AESKEY_E = 5,
    RBA_CRYOBJ_EXAMPLE_32_INDEX_2_SECDATA_E = 5,
    RBA_CRYOBJ_RSA_KEY_3_RSAPUBKEY_E = 6,
    RBA_CRYOBJ_SHE_KEY_03_AESKEY_E = 6,
    RBA_CRYOBJ_RSA_KEY_1_RSAPUBKEY_E = 7,
    RBA_CRYOBJ_TEST_KEY_FOR_RSA_OAEP_RSAPUBKEY_E = 11,
    RBA_CRYOBJ_SHE_KEY_09_AESKEY_E = 12,
    RBA_CRYOBJ_SHE_KEY_10_AESKEY_E = 13,
    RBA_CRYOBJ_USERCERT_HSMUPLOAD_CERT_E = 17,
    RBA_CRYOBJ_SECURE_BOOT_KEY_AESKEY_E = 23,
    RBA_CRYOBJ_PRNG_AES_IN_OFB_MODE_KEY_AESKEY_E = 24,
    RBA_CRYOBJ_NIST_SP800_38A_AESKEY_E = 25,
    RBA_CRYOBJ_TESTCD_KEY_0_FOR_POSITIVE_TESTS_AESKEY_E = 30,
    RBA_CRYOBJ_TESTCD_KEY_1_FOR_NEGATIVE_TESTS_AESKEY_E = 31,
    RBA_CRYOBJ_TESTCD_SIA_MASTER_KEY_AESKEY_E = 40,
    RBA_CRYOBJ_TESTCD_SIA_SLAVE_KEY_AESKEY_E = 41,
    RBA_CRYOBJ_NIST_SP800_108_KDF_TEST_KEY_AESKEY_E = 44
} rba_CryObj_xUsrDefObject_ten;

// Data length for RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_MX17PUBKEY_E
#define RBA_CRYOBJ_RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_MX17PUBKEY_E_LEN  128
// Data length for RBA_CRYOBJ_BOSCH_COMMON_AUTH_TSW_MDG1_V001_MX17PUBKEY_E
#define RBA_CRYOBJ_RBA_CRYOBJ_BOSCH_COMMON_AUTH_TSW_MDG1_V001_MX17PUBKEY_E_LEN  128
//     RBA_CRYOBJ_CERTIFICATE_1_CERT_E subject length
#define RBA_CRYOBJ_RBA_CRYOBJ_CERTIFICATE_1_CERT_E_SUBJECT_LEN  30
//     RBA_CRYOBJ_CERTIFICATE_1_CERT_E certificate length
#define RBA_CRYOBJ_RBA_CRYOBJ_CERTIFICATE_1_CERT_E_CERT_LEN  671
//     RBA_CRYOBJ_CERTIFICATE_2_CERT_E subject length
#define RBA_CRYOBJ_RBA_CRYOBJ_CERTIFICATE_2_CERT_E_SUBJECT_LEN  28
//     RBA_CRYOBJ_CERTIFICATE_2_CERT_E certificate length
#define RBA_CRYOBJ_RBA_CRYOBJ_CERTIFICATE_2_CERT_E_CERT_LEN  669
//     RBA_CRYOBJ_CERTIFICATE_3_CERT_E subject length
#define RBA_CRYOBJ_RBA_CRYOBJ_CERTIFICATE_3_CERT_E_SUBJECT_LEN  24
//     RBA_CRYOBJ_CERTIFICATE_3_CERT_E certificate length
#define RBA_CRYOBJ_RBA_CRYOBJ_CERTIFICATE_3_CERT_E_CERT_LEN  659
//     RBA_CRYOBJ_USERCERT_HSMUPLOAD_CERT_E subject length
#define RBA_CRYOBJ_RBA_CRYOBJ_USERCERT_HSMUPLOAD_CERT_E_SUBJECT_LEN  34
//     RBA_CRYOBJ_USERCERT_HSMUPLOAD_CERT_E certificate length
#define RBA_CRYOBJ_RBA_CRYOBJ_USERCERT_HSMUPLOAD_CERT_E_CERT_LEN  686
// Data length for RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_SYMMKEY_E
#define RBA_CRYOBJ_RBA_CRYOBJ_BOSCH_P_0_AUTH_PROG_MEDC17_V001_SYMMKEY_E_LEN  16
// Data length for RBA_CRYOBJ_OID_1_OID_E
#define RBA_CRYOBJ_RBA_CRYOBJ_OID_1_OID_E_LEN  15
// Data length for RBA_CRYOBJ_OID2_OID_E
#define RBA_CRYOBJ_RBA_CRYOBJ_OID2_OID_E_LEN  16
// Data length for RBA_CRYOBJ_RSA_KEY_3_RSAPUBKEY_E
#define RBA_CRYOBJ_RBA_CRYOBJ_RSA_KEY_3_RSAPUBKEY_E_LEN  128
// Data length for RBA_CRYOBJ_RSA_KEY_1_RSAPUBKEY_E
#define RBA_CRYOBJ_RBA_CRYOBJ_RSA_KEY_1_RSAPUBKEY_E_LEN  256
// Data length for RBA_CRYOBJ_RSA_KEY_2_RSAPUBKEY_E
#define RBA_CRYOBJ_RBA_CRYOBJ_RSA_KEY_2_RSAPUBKEY_E_LEN  256
// Data length for RBA_CRYOBJ_TEST_KEY_FOR_RSA_OAEP_RSAPUBKEY_E
#define RBA_CRYOBJ_RBA_CRYOBJ_TEST_KEY_FOR_RSA_OAEP_RSAPUBKEY_E_LEN  256
// Data length for RBA_CRYOBJ_EXAMPLE_256_INDEX_1_SECDATA_E
#define RBA_CRYOBJ_RBA_CRYOBJ_EXAMPLE_256_INDEX_1_SECDATA_E_LEN  256
// Data length for RBA_CRYOBJ_EXAMPLE_64_INDEX_1_SECDATA_E
#define RBA_CRYOBJ_RBA_CRYOBJ_EXAMPLE_64_INDEX_1_SECDATA_E_LEN  64
// Data length for RBA_CRYOBJ_EXAMPLE_32_INDEX_1_SECDATA_E
#define RBA_CRYOBJ_RBA_CRYOBJ_EXAMPLE_32_INDEX_1_SECDATA_E_LEN  32
// Data length for RBA_CRYOBJ_EXAMPLE_32_INDEX_2_SECDATA_E
#define RBA_CRYOBJ_RBA_CRYOBJ_EXAMPLE_32_INDEX_2_SECDATA_E_LEN  32
// Data length for RBA_CRYOBJ_EXAMPLE_128_INDEX_1_SECDATA_E
#define RBA_CRYOBJ_RBA_CRYOBJ_EXAMPLE_128_INDEX_1_SECDATA_E_LEN  128
// Data length for RBA_CRYOBJ_SHE_MASTER_KEY_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_SHE_MASTER_KEY_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_SHE_KEY_01_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_SHE_KEY_01_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_SHE_KEY_02_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_SHE_KEY_02_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_SHE_KEY_03_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_SHE_KEY_03_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_SHE_KEY_09_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_SHE_KEY_09_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_SHE_KEY_10_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_SHE_KEY_10_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_TESTCD_KEY_0_FOR_POSITIVE_TESTS_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_TESTCD_KEY_0_FOR_POSITIVE_TESTS_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_TESTCD_KEY_1_FOR_NEGATIVE_TESTS_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_TESTCD_KEY_1_FOR_NEGATIVE_TESTS_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_TESTCD_SIA_MASTER_KEY_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_TESTCD_SIA_MASTER_KEY_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_TESTCD_SIA_SLAVE_KEY_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_TESTCD_SIA_SLAVE_KEY_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_NIST_SP800_108_KDF_TEST_KEY_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_NIST_SP800_108_KDF_TEST_KEY_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_SECURE_BOOT_KEY_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_SECURE_BOOT_KEY_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_PRNG_AES_IN_OFB_MODE_KEY_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_PRNG_AES_IN_OFB_MODE_KEY_AESKEY_E_LEN  22
// Data length for RBA_CRYOBJ_NIST_SP800_38A_AESKEY_E. 16 byte Key and 6 byte admin data
#define RBA_CRYOBJ_RBA_CRYOBJ_NIST_SP800_38A_AESKEY_E_LEN  22

/*Content Identifier for ASW parameter array pointer */
#define RBA_ECUSECU_CONTIDENT_ASWPARAMPTR 0x50
/*Identifier for the Vehicle Identification Number*/
#define RBA_ECUSECU_VIN 0x00
/*Identifier for the Builder ID*/
#define RBA_ECUSECU_BUILDERID 0x01
/*Identifier for the Mileage*/
#define RBA_ECUSECU_MILEAGE 0x02
/*Identifier for the Date*/
#define RBA_ECUSECU_DATE 0x03
/*Identifier for the SW TT Number*/
#define RBA_ECUSECU_SWTTNUM 0x04
/*Identifier for the SW Version Number*/
#define RBA_ECUSECU_SWVERNUM 0x05
/*Identifier for the RSA Key version for Silent Alarm and Event logging*/
#define RBA_ECUSECU_KEYVERNUM 0x06
/*Total Array size location*/
#define RBA_ECUSECU_ARRSIZE 0x00

// Size of each parameter in bytes
#define RBA_ECUSECU_VIN_SIZE 17
#define RBA_ECUSECU_BUILDERID_SIZE 23
#define RBA_ECUSECU_MILEAGE_SIZE 3
#define RBA_ECUSECU_DATE_SIZE 2
#define RBA_ECUSECU_SWTTNUM_SIZE 11
#define RBA_ECUSECU_SWVERNUM_SIZE 4
#define RBA_ECUSECU_KEYVERNUM_SIZE 2
#define RBA_ECUSECU_ARRAYSIZE 1

// Add the size byte length and the identifier byte length to calculate the complete length of the array
#define RBA_ECUSECU_ADDSIZEIDENT(size) ((size) + 1 + 1)

// Total size of the rba_EcuSecu_Conf_ASWParam_au8 array.
// The total size entry at index 0 is also considered
#define RBA_ECUSECU_ASWPARAM_SIZE \
    RBA_ECUSECU_ARRAYSIZE + \
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_VIN_SIZE) + \
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_BUILDERID_SIZE) + \
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_MILEAGE_SIZE) + \
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_DATE_SIZE) + \
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_SWTTNUM_SIZE) + \
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_SWVERNUM_SIZE) + \
    RBA_ECUSECU_ADDSIZEIDENT(RBA_ECUSECU_KEYVERNUM_SIZE)


extern void rba_EcuSecu_100ms_Proc(void);
extern void rba_EcuSecu_Init_Proc(void);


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
