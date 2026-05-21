/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_EEPADAPTDGS_CFG_H
#define RBA_EEPADAPTDGS_CFG_H

#define EEP_ADAPTER_USED        1 /* this define is used to remove adapter code of Mx17 adapter */

/* add RAM-Mirror for old Mx17 Eep-Adapter */

/* *********************************************************************************************************************
 * Adapter to Mx17 native Eeprom driver for DGS-EC
 *
 *                                                       **     **
 *                                                      * *     * *
 *                                                     *  *******  *
 *                                                     *  *     *  *
 *                                                     *  *******  *
 *                                                      * *     * *
 *                                                       **     **
 *
  ******************************************************************************************************************* */

/* ********************************************************************************************************************
 * Blockname: Airbg
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    stCrshInfo_u8;
  uint8    stEngZrDet_u8;
  uint8    stFCMRep_u8;
  uint8    Eep_FillByte_u8;
} Eep_Airbg_t;

/* structure of block in Ram */
typedef struct{
  uint8    stCrshInfo_u8;
  uint8    stEngZrDet_u8;
  uint8    stFCMRep_u8;
  uint8    Eep_FillByte_u8;
  uint32  Eep_CheckSum_u32;
} Eep_AirbgRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    stCrshInfo_u8;
  uint8    stEngZrDet_u8;
  uint8    stFCMRep_u8;
  uint8    Eep_FillByte_u8;
   uint16 ContentHash_u16;
} Eep_FIR_Airbg_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_AIRBG_BLOCK_LENGTH_NOT_USE_IN_API	3

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_AIRBG 0,0,4
#define EEP_AIRBG_STCRSHINFO_U8	0,0,1
#define EEP_AIRBG_STENGZRDET_U8	0,1,1
#define EEP_AIRBG_STFCMREP_U8	0,2,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_AIRBG Eep_Ram_s.Airbg_s
#define EEP_DA_AIRBG_STCRSHINFO_U8    Eep_Ram_s.Airbg_s.stCrshInfo_u8
#define EEP_DA_AIRBG_STENGZRDET_U8    Eep_Ram_s.Airbg_s.stEngZrDet_u8
#define EEP_DA_AIRBG_STFCMREP_U8    Eep_Ram_s.Airbg_s.stFCMRep_u8


/* ********************************************************************************************************************
 * Blockname: APP
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    DiaDrft_u8;
  uint8    HiImpdSig1Det_u8;
  uint8    HiImpdSig2Det_u8;
  uint8    KDLRN_OLD_u8;
  sint16   KDLRN_s16;
  uint8    Eep_FillByte_au8[2];
} Eep_APP_t;

/* structure of block in Ram */
typedef struct{
  uint8    DiaDrft_u8;
  uint8    HiImpdSig1Det_u8;
  uint8    HiImpdSig2Det_u8;
  uint8    KDLRN_OLD_u8;
  sint16   KDLRN_s16;
  uint8    Eep_FillByte_au8[2];
} Eep_APPRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    DiaDrft_u8;
  uint8    HiImpdSig1Det_u8;
  uint8    HiImpdSig2Det_u8;
  uint8    KDLRN_OLD_u8;
  sint16   KDLRN_s16;
  uint8    Eep_FillByte_au8[2];
   uint16 ContentHash_u16;
} Eep_FIR_APP_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_APP_BLOCK_LENGTH_NOT_USE_IN_API	6

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_APP 1,0,8
#define EEP_APP_DIADRFT_U8	1,0,1
#define EEP_APP_HIIMPDSIG1DET_U8	1,1,1
#define EEP_APP_HIIMPDSIG2DET_U8	1,2,1
#define EEP_APP_KDLRN_OLD_U8	1,3,1
#define EEP_APP_KDLRN_S16	1,4,2


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_APP Eep_Ram_s.APP_s
#define EEP_DA_APP_DIADRFT_U8    Eep_Ram_s.APP_s.DiaDrft_u8
#define EEP_DA_APP_HIIMPDSIG1DET_U8    Eep_Ram_s.APP_s.HiImpdSig1Det_u8
#define EEP_DA_APP_HIIMPDSIG2DET_U8    Eep_Ram_s.APP_s.HiImpdSig2Det_u8
#define EEP_DA_APP_KDLRN_OLD_U8    Eep_Ram_s.APP_s.KDLRN_OLD_u8
#define EEP_DA_APP_KDLRN_S16    Eep_Ram_s.APP_s.KDLRN_s16


/* ********************************************************************************************************************
 * Blockname: UStbyDia
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    ctErr_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_UStbyDia_t;

/* structure of block in Ram */
typedef struct{
  uint8    ctErr_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_UStbyDiaRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    ctErr_u8;
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_UStbyDia_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_USTBYDIA_BLOCK_LENGTH_NOT_USE_IN_API	1

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_USTBYDIA 2,0,4
#define EEP_USTBYDIA_CTERR_U8	2,0,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_USTBYDIA Eep_Ram_s.UStbyDia_s
#define EEP_DA_USTBYDIA_CTERR_U8    Eep_Ram_s.UStbyDia_s.ctErr_u8


/* ********************************************************************************************************************
 * Blockname: BGFETH_FLDEV
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint32   LENTOTDSTHIETH_u32;
  uint32   LENTOTDSTHIETHRST_u32;
  uint32   LENTOTDSTLOETH_u32;
  uint32   LENTOTDSTLOETHRST_u32;
  uint32   LENTOTDSTETHUSEFAC_u32;
  uint32   LENTOTDST_u32;
} Eep_BGFETH_FLDEV_t;

/* structure of block in Ram */
typedef struct{
  uint32   LENTOTDSTHIETH_u32;
  uint32   LENTOTDSTHIETHRST_u32;
  uint32   LENTOTDSTLOETH_u32;
  uint32   LENTOTDSTLOETHRST_u32;
  uint32   LENTOTDSTETHUSEFAC_u32;
  uint32   LENTOTDST_u32;
} Eep_BGFETH_FLDEVRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint32   LENTOTDSTHIETH_u32;
  uint32   LENTOTDSTHIETHRST_u32;
  uint32   LENTOTDSTLOETH_u32;
  uint32   LENTOTDSTLOETHRST_u32;
  uint32   LENTOTDSTETHUSEFAC_u32;
  uint32   LENTOTDST_u32;
   uint16 ContentHash_u16;
} Eep_FIR_BGFETH_FLDEV_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_BGFETH_FLDEV_BLOCK_LENGTH_NOT_USE_IN_API	24

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_BGFETH_FLDEV 3,0,24
#define EEP_BGFETH_FLDEV_LENTOTDSTHIETH_U32	3,0,4
#define EEP_BGFETH_FLDEV_LENTOTDSTHIETHRST_U32	3,4,4
#define EEP_BGFETH_FLDEV_LENTOTDSTLOETH_U32	3,8,4
#define EEP_BGFETH_FLDEV_LENTOTDSTLOETHRST_U32	3,12,4
#define EEP_BGFETH_FLDEV_LENTOTDSTETHUSEFAC_U32	3,16,4
#define EEP_BGFETH_FLDEV_LENTOTDST_U32	3,20,4


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_BGFETH_FLDEV Eep_Ram_s.BGFETH_FLDEV_s
#define EEP_DA_BGFETH_FLDEV_LENTOTDSTHIETH_U32    Eep_Ram_s.BGFETH_FLDEV_s.LENTOTDSTHIETH_u32
#define EEP_DA_BGFETH_FLDEV_LENTOTDSTHIETHRST_U32    Eep_Ram_s.BGFETH_FLDEV_s.LENTOTDSTHIETHRST_u32
#define EEP_DA_BGFETH_FLDEV_LENTOTDSTLOETH_U32    Eep_Ram_s.BGFETH_FLDEV_s.LENTOTDSTLOETH_u32
#define EEP_DA_BGFETH_FLDEV_LENTOTDSTLOETHRST_U32    Eep_Ram_s.BGFETH_FLDEV_s.LENTOTDSTLOETHRST_u32
#define EEP_DA_BGFETH_FLDEV_LENTOTDSTETHUSEFAC_U32    Eep_Ram_s.BGFETH_FLDEV_s.LENTOTDSTETHUSEFAC_u32
#define EEP_DA_BGFETH_FLDEV_LENTOTDST_U32    Eep_Ram_s.BGFETH_FLDEV_s.LENTOTDST_u32


/* ********************************************************************************************************************
 * Blockname: BRKDD
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  sint16   RREDRAWZERO_s16;
  sint16   UREDRAWZERO_s16;
} Eep_BRKDD_t;

/* structure of block in Ram */
typedef struct{
  sint16   RREDRAWZERO_s16;
  sint16   UREDRAWZERO_s16;
} Eep_BRKDDRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  sint16   RREDRAWZERO_s16;
  sint16   UREDRAWZERO_s16;
   uint16 ContentHash_u16;
} Eep_FIR_BRKDD_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_BRKDD_BLOCK_LENGTH_NOT_USE_IN_API	4

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_BRKDD 4,0,4
#define EEP_BRKDD_RREDRAWZERO_S16	4,0,2
#define EEP_BRKDD_UREDRAWZERO_S16	4,2,2


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_BRKDD Eep_Ram_s.BRKDD_s
#define EEP_DA_BRKDD_RREDRAWZERO_S16    Eep_Ram_s.BRKDD_s.RREDRAWZERO_s16
#define EEP_DA_BRKDD_UREDRAWZERO_S16    Eep_Ram_s.BRKDD_s.UREDRAWZERO_s16


/* ********************************************************************************************************************
 * Blockname: BRKVD
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint16   CNTBRKPLAUS_u16;
  uint16   CNTBRKPLAUS1_u16;
  uint16   STMAXTEST_u16;
  uint16   STNPLTEST_u16;
} Eep_BRKVD_t;

/* structure of block in Ram */
typedef struct{
  uint16   CNTBRKPLAUS_u16;
  uint16   CNTBRKPLAUS1_u16;
  uint16   STMAXTEST_u16;
  uint16   STNPLTEST_u16;
} Eep_BRKVDRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint16   CNTBRKPLAUS_u16;
  uint16   CNTBRKPLAUS1_u16;
  uint16   STMAXTEST_u16;
  uint16   STNPLTEST_u16;
   uint16 ContentHash_u16;
} Eep_FIR_BRKVD_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_BRKVD_BLOCK_LENGTH_NOT_USE_IN_API	8

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_BRKVD 5,0,8
#define EEP_BRKVD_CNTBRKPLAUS_U16	5,0,2
#define EEP_BRKVD_CNTBRKPLAUS1_U16	5,2,2
#define EEP_BRKVD_STMAXTEST_U16	5,4,2
#define EEP_BRKVD_STNPLTEST_U16	5,6,2


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_BRKVD Eep_Ram_s.BRKVD_s
#define EEP_DA_BRKVD_CNTBRKPLAUS_U16    Eep_Ram_s.BRKVD_s.CNTBRKPLAUS_u16
#define EEP_DA_BRKVD_CNTBRKPLAUS1_U16    Eep_Ram_s.BRKVD_s.CNTBRKPLAUS1_u16
#define EEP_DA_BRKVD_STMAXTEST_U16    Eep_Ram_s.BRKVD_s.STMAXTEST_u16
#define EEP_DA_BRKVD_STNPLTEST_U16    Eep_Ram_s.BRKVD_s.STNPLTEST_u16


/* ********************************************************************************************************************
 * Blockname: CLTHAUTOSTRT
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    ctStrt_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_CLTHAUTOSTRT_t;

/* structure of block in Ram */
typedef struct{
  uint8    ctStrt_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_CLTHAUTOSTRTRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    ctStrt_u8;
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_CLTHAUTOSTRT_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_CLTHAUTOSTRT_BLOCK_LENGTH_NOT_USE_IN_API	1

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_CLTHAUTOSTRT 6,0,4
#define EEP_CLTHAUTOSTRT_CTSTRT_U8	6,0,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_CLTHAUTOSTRT Eep_Ram_s.CLTHAUTOSTRT_s
#define EEP_DA_CLTHAUTOSTRT_CTSTRT_U8    Eep_Ram_s.CLTHAUTOSTRT_s.ctStrt_u8


/* ********************************************************************************************************************
 * Blockname: CoVeh
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint16   stEEPMode_u16;
  uint8    Eep_GapByte0_au8[2];
  sint32   lAftsMode_s32;
} Eep_CoVeh_t;

/* structure of block in Ram */
/* block is not in RAM! */

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint16   stEEPMode_u16;
  uint8    Eep_GapByte0_au8[2];
  sint32   lAftsMode_s32;
   uint16 ContentHash_u16;
} Eep_FIR_CoVeh_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_COVEH_BLOCK_LENGTH_NOT_USE_IN_API	8

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_COVEH 7,0,8
#define EEP_COVEH_STEEPMODE_U16	7,0,2
#define EEP_COVEH_LAFTSMODE_S32	7,4,4


/* Defines, generated to be used as fast Eep-RAM access */
/* block is not in RAM! */

/* ********************************************************************************************************************
 * Blockname: CrCData
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    EEPMnSwt_u8;
  uint8    EEPMnSwtKomp_u8;
  uint8    Eep_FillByte_au8[2];
} Eep_CrCData_t;

/* structure of block in Ram */
typedef struct{
  uint8    EEPMnSwt_u8;
  uint8    EEPMnSwtKomp_u8;
  uint8    Eep_FillByte_au8[2];
} Eep_CrCDataRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    EEPMnSwt_u8;
  uint8    EEPMnSwtKomp_u8;
  uint8    Eep_FillByte_au8[2];
   uint16 ContentHash_u16;
} Eep_FIR_CrCData_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_CRCDATA_BLOCK_LENGTH_NOT_USE_IN_API	2

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_CRCDATA 8,0,4
#define EEP_CRCDATA_EEPMNSWT_U8	8,0,1
#define EEP_CRCDATA_EEPMNSWTKOMP_U8	8,1,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_CRCDATA Eep_Ram_s.CrCData_s
#define EEP_DA_CRCDATA_EEPMNSWT_U8    Eep_Ram_s.CrCData_s.EEPMnSwt_u8
#define EEP_DA_CRCDATA_EEPMNSWTKOMP_U8    Eep_Ram_s.CrCData_s.EEPMnSwtKomp_u8


/* ********************************************************************************************************************
 * Blockname: EnvramState
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  eep_uint64   EnvRamInfo_u64;
  uint32   GlobLayoutHash_u32;
  uint16   ctAbortedShutDown_u16;
  uint8    EnvRamHistMrk_u8;
  uint8    WriteBlock_u8;
} Eep_EnvramState_t;

/* structure of block in Ram */
/* block is not in RAM! */

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  eep_uint64   EnvRamInfo_u64;
  uint32   GlobLayoutHash_u32;
  uint16   ctAbortedShutDown_u16;
  uint8    EnvRamHistMrk_u8;
  uint8    WriteBlock_u8;
   uint16 ContentHash_u16;
} Eep_FIR_EnvramState_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_ENVRAMSTATE_BLOCK_LENGTH_NOT_USE_IN_API	16

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_ENVRAMSTATE 9,0,16
#define EEP_ENVRAMSTATE_ENVRAMINFO_U64	9,0,8
#define EEP_ENVRAMSTATE_GLOBLAYOUTHASH_U32	9,8,4
#define EEP_ENVRAMSTATE_CTABORTEDSHUTDOWN_U16	9,12,2
#define EEP_ENVRAMSTATE_ENVRAMHISTMRK_U8	9,14,1
#define EEP_ENVRAMSTATE_WRITEBLOCK_U8	9,15,1


/* Defines, generated to be used as fast Eep-RAM access */
/* block is not in RAM! */

/* ********************************************************************************************************************
 * Blockname: FactoryData
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    ProdProg_au8_au8[5];
  uint8    Reserve1_au8[2];
  uint8    ProdDateOne_au8[8];
  uint8    CsPdOne_u8;
  uint8    Reserved2_au8[2];
  uint8    ProdDateTwo_au8[8];
  uint8    SerialNum_au8[12];
  uint8    DswContNum_au8[10];
  uint8    HwLevel_u8;
  uint8    LpLevel_u8;
  uint8    FswMarker_au8[2];
  uint8    Reserved3_au8[12];
  uint8    Reserve2_au8[2];
  uint8    Fertigungsdatum1_au8[8];
  uint8    Versionierung_u8;
  uint8    SicherungBlock_au8[2];
  uint8    Fertigungsdatum2_au8[8];
  uint8    Seriennummer_au8[12];
  uint8    FSWContainer1_au8[10];
  uint8    HW_u8;
  uint8    LP_u8;
  uint8    D0D0_au8[2];
  uint8    TSWContainer_au8[10];
  uint8    DMC_au8[32];
  uint8    Aenderungsschein_au8[10];
  uint8    FSWContainer2_au8[10];
  uint8    HSMContainer_au8[10];
  uint8    Reserve3_au8[4];
  uint8    Eep_FillByte_u8;
} Eep_FactoryData_t;

/* structure of block in Ram */
typedef struct{
  uint8    ProdProg_au8_au8[5];
  uint8    Reserve1_au8[2];
  uint8    ProdDateOne_au8[8];
  uint8    CsPdOne_u8;
  uint8    Reserved2_au8[2];
  uint8    ProdDateTwo_au8[8];
  uint8    SerialNum_au8[12];
  uint8    DswContNum_au8[10];
  uint8    HwLevel_u8;
  uint8    LpLevel_u8;
  uint8    FswMarker_au8[2];
  uint8    Reserved3_au8[12];
  uint8    Reserve2_au8[2];
  uint8    Fertigungsdatum1_au8[8];
  uint8    Versionierung_u8;
  uint8    SicherungBlock_au8[2];
  uint8    Fertigungsdatum2_au8[8];
  uint8    Seriennummer_au8[12];
  uint8    FSWContainer1_au8[10];
  uint8    HW_u8;
  uint8    LP_u8;
  uint8    D0D0_au8[2];
  uint8    TSWContainer_au8[10];
  uint8    DMC_au8[32];
  uint8    Aenderungsschein_au8[10];
  uint8    FSWContainer2_au8[10];
  uint8    HSMContainer_au8[10];
  uint8    Reserve3_au8[4];
  uint8    Eep_FillByte_u8;
} Eep_FactoryDataRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    ProdProg_au8_au8[5];
  uint8    Reserve1_au8[2];
  uint8    ProdDateOne_au8[8];
  uint8    CsPdOne_u8;
  uint8    Reserved2_au8[2];
  uint8    ProdDateTwo_au8[8];
  uint8    SerialNum_au8[12];
  uint8    DswContNum_au8[10];
  uint8    HwLevel_u8;
  uint8    LpLevel_u8;
  uint8    FswMarker_au8[2];
  uint8    Reserved3_au8[12];
  uint8    Reserve2_au8[2];
  uint8    Fertigungsdatum1_au8[8];
  uint8    Versionierung_u8;
  uint8    SicherungBlock_au8[2];
  uint8    Fertigungsdatum2_au8[8];
  uint8    Seriennummer_au8[12];
  uint8    FSWContainer1_au8[10];
  uint8    HW_u8;
  uint8    LP_u8;
  uint8    D0D0_au8[2];
  uint8    TSWContainer_au8[10];
  uint8    DMC_au8[32];
  uint8    Aenderungsschein_au8[10];
  uint8    FSWContainer2_au8[10];
  uint8    HSMContainer_au8[10];
  uint8    Reserve3_au8[4];
  uint8    Eep_FillByte_u8;
   uint16 ContentHash_u16;
} Eep_FIR_FactoryData_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_FACTORYDATA_BLOCK_LENGTH_NOT_USE_IN_API	187

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_FACTORYDATA 10,0,188
#define EEP_FACTORYDATA_PRODPROG_AU8_AU8	10,0,5
#define EEP_FACTORYDATA_PRODPROG_AU8_A_0_U8    10,0,1
#define EEP_FACTORYDATA_PRODPROG_AU8_A_1_U8    10,1,1
#define EEP_FACTORYDATA_PRODPROG_AU8_A_2_U8    10,2,1
#define EEP_FACTORYDATA_PRODPROG_AU8_A_3_U8    10,3,1
#define EEP_FACTORYDATA_PRODPROG_AU8_A_4_U8    10,4,1
#define EEP_FACTORYDATA_RESERVE1_AU8	10,5,2
#define EEP_FACTORYDATA_RESERVE1_A_0_U8    10,5,1
#define EEP_FACTORYDATA_RESERVE1_A_1_U8    10,6,1
#define EEP_FACTORYDATA_PRODDATEONE_AU8	10,7,8
#define EEP_FACTORYDATA_PRODDATEONE_A_0_U8    10,7,1
#define EEP_FACTORYDATA_PRODDATEONE_A_1_U8    10,8,1
#define EEP_FACTORYDATA_PRODDATEONE_A_2_U8    10,9,1
#define EEP_FACTORYDATA_PRODDATEONE_A_3_U8    10,10,1
#define EEP_FACTORYDATA_PRODDATEONE_A_4_U8    10,11,1
#define EEP_FACTORYDATA_PRODDATEONE_A_5_U8    10,12,1
#define EEP_FACTORYDATA_PRODDATEONE_A_6_U8    10,13,1
#define EEP_FACTORYDATA_PRODDATEONE_A_7_U8    10,14,1
#define EEP_FACTORYDATA_CSPDONE_U8	10,15,1
#define EEP_FACTORYDATA_RESERVED2_AU8	10,16,2
#define EEP_FACTORYDATA_RESERVED2_A_0_U8    10,16,1
#define EEP_FACTORYDATA_RESERVED2_A_1_U8    10,17,1
#define EEP_FACTORYDATA_PRODDATETWO_AU8	10,18,8
#define EEP_FACTORYDATA_PRODDATETWO_A_0_U8    10,18,1
#define EEP_FACTORYDATA_PRODDATETWO_A_1_U8    10,19,1
#define EEP_FACTORYDATA_PRODDATETWO_A_2_U8    10,20,1
#define EEP_FACTORYDATA_PRODDATETWO_A_3_U8    10,21,1
#define EEP_FACTORYDATA_PRODDATETWO_A_4_U8    10,22,1
#define EEP_FACTORYDATA_PRODDATETWO_A_5_U8    10,23,1
#define EEP_FACTORYDATA_PRODDATETWO_A_6_U8    10,24,1
#define EEP_FACTORYDATA_PRODDATETWO_A_7_U8    10,25,1
#define EEP_FACTORYDATA_SERIALNUM_AU8	10,26,12
#define EEP_FACTORYDATA_SERIALNUM_A_0_U8    10,26,1
#define EEP_FACTORYDATA_SERIALNUM_A_1_U8    10,27,1
#define EEP_FACTORYDATA_SERIALNUM_A_2_U8    10,28,1
#define EEP_FACTORYDATA_SERIALNUM_A_3_U8    10,29,1
#define EEP_FACTORYDATA_SERIALNUM_A_4_U8    10,30,1
#define EEP_FACTORYDATA_SERIALNUM_A_5_U8    10,31,1
#define EEP_FACTORYDATA_SERIALNUM_A_6_U8    10,32,1
#define EEP_FACTORYDATA_SERIALNUM_A_7_U8    10,33,1
#define EEP_FACTORYDATA_SERIALNUM_A_8_U8    10,34,1
#define EEP_FACTORYDATA_SERIALNUM_A_9_U8    10,35,1
#define EEP_FACTORYDATA_SERIALNUM_A_10_U8    10,36,1
#define EEP_FACTORYDATA_SERIALNUM_A_11_U8    10,37,1
#define EEP_FACTORYDATA_DSWCONTNUM_AU8	10,38,10
#define EEP_FACTORYDATA_DSWCONTNUM_A_0_U8    10,38,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_1_U8    10,39,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_2_U8    10,40,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_3_U8    10,41,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_4_U8    10,42,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_5_U8    10,43,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_6_U8    10,44,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_7_U8    10,45,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_8_U8    10,46,1
#define EEP_FACTORYDATA_DSWCONTNUM_A_9_U8    10,47,1
#define EEP_FACTORYDATA_HWLEVEL_U8	10,48,1
#define EEP_FACTORYDATA_LPLEVEL_U8	10,49,1
#define EEP_FACTORYDATA_FSWMARKER_AU8	10,50,2
#define EEP_FACTORYDATA_FSWMARKER_A_0_U8    10,50,1
#define EEP_FACTORYDATA_FSWMARKER_A_1_U8    10,51,1
#define EEP_FACTORYDATA_RESERVED3_AU8	10,52,12
#define EEP_FACTORYDATA_RESERVED3_A_0_U8    10,52,1
#define EEP_FACTORYDATA_RESERVED3_A_1_U8    10,53,1
#define EEP_FACTORYDATA_RESERVED3_A_2_U8    10,54,1
#define EEP_FACTORYDATA_RESERVED3_A_3_U8    10,55,1
#define EEP_FACTORYDATA_RESERVED3_A_4_U8    10,56,1
#define EEP_FACTORYDATA_RESERVED3_A_5_U8    10,57,1
#define EEP_FACTORYDATA_RESERVED3_A_6_U8    10,58,1
#define EEP_FACTORYDATA_RESERVED3_A_7_U8    10,59,1
#define EEP_FACTORYDATA_RESERVED3_A_8_U8    10,60,1
#define EEP_FACTORYDATA_RESERVED3_A_9_U8    10,61,1
#define EEP_FACTORYDATA_RESERVED3_A_10_U8    10,62,1
#define EEP_FACTORYDATA_RESERVED3_A_11_U8    10,63,1
#define EEP_FACTORYDATA_RESERVE2_AU8	10,64,2
#define EEP_FACTORYDATA_RESERVE2_A_0_U8    10,64,1
#define EEP_FACTORYDATA_RESERVE2_A_1_U8    10,65,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_AU8	10,66,8
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_0_U8    10,66,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_1_U8    10,67,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_2_U8    10,68,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_3_U8    10,69,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_4_U8    10,70,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_5_U8    10,71,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_6_U8    10,72,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM1_A_7_U8    10,73,1
#define EEP_FACTORYDATA_VERSIONIERUNG_U8	10,74,1
#define EEP_FACTORYDATA_SICHERUNGBLOCK_AU8	10,75,2
#define EEP_FACTORYDATA_SICHERUNGBLOCK_A_0_U8    10,75,1
#define EEP_FACTORYDATA_SICHERUNGBLOCK_A_1_U8    10,76,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_AU8	10,77,8
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_0_U8    10,77,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_1_U8    10,78,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_2_U8    10,79,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_3_U8    10,80,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_4_U8    10,81,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_5_U8    10,82,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_6_U8    10,83,1
#define EEP_FACTORYDATA_FERTIGUNGSDATUM2_A_7_U8    10,84,1
#define EEP_FACTORYDATA_SERIENNUMMER_AU8	10,85,12
#define EEP_FACTORYDATA_SERIENNUMMER_A_0_U8    10,85,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_1_U8    10,86,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_2_U8    10,87,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_3_U8    10,88,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_4_U8    10,89,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_5_U8    10,90,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_6_U8    10,91,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_7_U8    10,92,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_8_U8    10,93,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_9_U8    10,94,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_10_U8    10,95,1
#define EEP_FACTORYDATA_SERIENNUMMER_A_11_U8    10,96,1
#define EEP_FACTORYDATA_FSWCONTAINER1_AU8	10,97,10
#define EEP_FACTORYDATA_FSWCONTAINER1_A_0_U8    10,97,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_1_U8    10,98,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_2_U8    10,99,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_3_U8    10,100,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_4_U8    10,101,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_5_U8    10,102,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_6_U8    10,103,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_7_U8    10,104,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_8_U8    10,105,1
#define EEP_FACTORYDATA_FSWCONTAINER1_A_9_U8    10,106,1
#define EEP_FACTORYDATA_HW_U8	10,107,1
#define EEP_FACTORYDATA_LP_U8	10,108,1
#define EEP_FACTORYDATA_D0D0_AU8	10,109,2
#define EEP_FACTORYDATA_D0D0_A_0_U8    10,109,1
#define EEP_FACTORYDATA_D0D0_A_1_U8    10,110,1
#define EEP_FACTORYDATA_TSWCONTAINER_AU8	10,111,10
#define EEP_FACTORYDATA_TSWCONTAINER_A_0_U8    10,111,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_1_U8    10,112,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_2_U8    10,113,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_3_U8    10,114,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_4_U8    10,115,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_5_U8    10,116,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_6_U8    10,117,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_7_U8    10,118,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_8_U8    10,119,1
#define EEP_FACTORYDATA_TSWCONTAINER_A_9_U8    10,120,1
#define EEP_FACTORYDATA_DMC_AU8	10,121,32
#define EEP_FACTORYDATA_DMC_A_0_U8    10,121,1
#define EEP_FACTORYDATA_DMC_A_1_U8    10,122,1
#define EEP_FACTORYDATA_DMC_A_2_U8    10,123,1
#define EEP_FACTORYDATA_DMC_A_3_U8    10,124,1
#define EEP_FACTORYDATA_DMC_A_4_U8    10,125,1
#define EEP_FACTORYDATA_DMC_A_5_U8    10,126,1
#define EEP_FACTORYDATA_DMC_A_6_U8    10,127,1
#define EEP_FACTORYDATA_DMC_A_7_U8    10,128,1
#define EEP_FACTORYDATA_DMC_A_8_U8    10,129,1
#define EEP_FACTORYDATA_DMC_A_9_U8    10,130,1
#define EEP_FACTORYDATA_DMC_A_10_U8    10,131,1
#define EEP_FACTORYDATA_DMC_A_11_U8    10,132,1
#define EEP_FACTORYDATA_DMC_A_12_U8    10,133,1
#define EEP_FACTORYDATA_DMC_A_13_U8    10,134,1
#define EEP_FACTORYDATA_DMC_A_14_U8    10,135,1
#define EEP_FACTORYDATA_DMC_A_15_U8    10,136,1
#define EEP_FACTORYDATA_DMC_A_16_U8    10,137,1
#define EEP_FACTORYDATA_DMC_A_17_U8    10,138,1
#define EEP_FACTORYDATA_DMC_A_18_U8    10,139,1
#define EEP_FACTORYDATA_DMC_A_19_U8    10,140,1
#define EEP_FACTORYDATA_DMC_A_20_U8    10,141,1
#define EEP_FACTORYDATA_DMC_A_21_U8    10,142,1
#define EEP_FACTORYDATA_DMC_A_22_U8    10,143,1
#define EEP_FACTORYDATA_DMC_A_23_U8    10,144,1
#define EEP_FACTORYDATA_DMC_A_24_U8    10,145,1
#define EEP_FACTORYDATA_DMC_A_25_U8    10,146,1
#define EEP_FACTORYDATA_DMC_A_26_U8    10,147,1
#define EEP_FACTORYDATA_DMC_A_27_U8    10,148,1
#define EEP_FACTORYDATA_DMC_A_28_U8    10,149,1
#define EEP_FACTORYDATA_DMC_A_29_U8    10,150,1
#define EEP_FACTORYDATA_DMC_A_30_U8    10,151,1
#define EEP_FACTORYDATA_DMC_A_31_U8    10,152,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_AU8	10,153,10
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_0_U8    10,153,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_1_U8    10,154,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_2_U8    10,155,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_3_U8    10,156,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_4_U8    10,157,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_5_U8    10,158,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_6_U8    10,159,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_7_U8    10,160,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_8_U8    10,161,1
#define EEP_FACTORYDATA_AENDERUNGSSCHEIN_A_9_U8    10,162,1
#define EEP_FACTORYDATA_FSWCONTAINER2_AU8	10,163,10
#define EEP_FACTORYDATA_FSWCONTAINER2_A_0_U8    10,163,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_1_U8    10,164,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_2_U8    10,165,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_3_U8    10,166,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_4_U8    10,167,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_5_U8    10,168,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_6_U8    10,169,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_7_U8    10,170,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_8_U8    10,171,1
#define EEP_FACTORYDATA_FSWCONTAINER2_A_9_U8    10,172,1
#define EEP_FACTORYDATA_HSMCONTAINER_AU8	10,173,10
#define EEP_FACTORYDATA_HSMCONTAINER_A_0_U8    10,173,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_1_U8    10,174,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_2_U8    10,175,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_3_U8    10,176,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_4_U8    10,177,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_5_U8    10,178,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_6_U8    10,179,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_7_U8    10,180,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_8_U8    10,181,1
#define EEP_FACTORYDATA_HSMCONTAINER_A_9_U8    10,182,1
#define EEP_FACTORYDATA_RESERVE3_AU8	10,183,4
#define EEP_FACTORYDATA_RESERVE3_A_0_U8    10,183,1
#define EEP_FACTORYDATA_RESERVE3_A_1_U8    10,184,1
#define EEP_FACTORYDATA_RESERVE3_A_2_U8    10,185,1
#define EEP_FACTORYDATA_RESERVE3_A_3_U8    10,186,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_FACTORYDATA Eep_Ram_s.FactoryData_s
#define EEP_DA_FACTORYDATA_PRODPROG_AU8_AU8    Eep_Ram_s.FactoryData_s.ProdProg_au8_au8
#define EEP_DA_FACTORYDATA_PRODPROG_AU8_A_0_U8    Eep_Ram_s.FactoryData_s.ProdProg_au8_au8[0]
#define EEP_DA_FACTORYDATA_PRODPROG_AU8_A_1_U8    Eep_Ram_s.FactoryData_s.ProdProg_au8_au8[1]
#define EEP_DA_FACTORYDATA_PRODPROG_AU8_A_2_U8    Eep_Ram_s.FactoryData_s.ProdProg_au8_au8[2]
#define EEP_DA_FACTORYDATA_PRODPROG_AU8_A_3_U8    Eep_Ram_s.FactoryData_s.ProdProg_au8_au8[3]
#define EEP_DA_FACTORYDATA_PRODPROG_AU8_A_4_U8    Eep_Ram_s.FactoryData_s.ProdProg_au8_au8[4]
#define EEP_DA_FACTORYDATA_RESERVE1_AU8    Eep_Ram_s.FactoryData_s.Reserve1_au8
#define EEP_DA_FACTORYDATA_RESERVE1_A_0_U8    Eep_Ram_s.FactoryData_s.Reserve1_au8[0]
#define EEP_DA_FACTORYDATA_RESERVE1_A_1_U8    Eep_Ram_s.FactoryData_s.Reserve1_au8[1]
#define EEP_DA_FACTORYDATA_PRODDATEONE_AU8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_0_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[0]
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_1_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[1]
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_2_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[2]
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_3_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[3]
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_4_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[4]
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_5_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[5]
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_6_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[6]
#define EEP_DA_FACTORYDATA_PRODDATEONE_A_7_U8    Eep_Ram_s.FactoryData_s.ProdDateOne_au8[7]
#define EEP_DA_FACTORYDATA_CSPDONE_U8    Eep_Ram_s.FactoryData_s.CsPdOne_u8
#define EEP_DA_FACTORYDATA_RESERVED2_AU8    Eep_Ram_s.FactoryData_s.Reserved2_au8
#define EEP_DA_FACTORYDATA_RESERVED2_A_0_U8    Eep_Ram_s.FactoryData_s.Reserved2_au8[0]
#define EEP_DA_FACTORYDATA_RESERVED2_A_1_U8    Eep_Ram_s.FactoryData_s.Reserved2_au8[1]
#define EEP_DA_FACTORYDATA_PRODDATETWO_AU8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_0_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[0]
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_1_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[1]
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_2_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[2]
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_3_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[3]
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_4_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[4]
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_5_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[5]
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_6_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[6]
#define EEP_DA_FACTORYDATA_PRODDATETWO_A_7_U8    Eep_Ram_s.FactoryData_s.ProdDateTwo_au8[7]
#define EEP_DA_FACTORYDATA_SERIALNUM_AU8    Eep_Ram_s.FactoryData_s.SerialNum_au8
#define EEP_DA_FACTORYDATA_SERIALNUM_A_0_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[0]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_1_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[1]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_2_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[2]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_3_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[3]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_4_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[4]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_5_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[5]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_6_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[6]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_7_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[7]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_8_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[8]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_9_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[9]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_10_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[10]
#define EEP_DA_FACTORYDATA_SERIALNUM_A_11_U8    Eep_Ram_s.FactoryData_s.SerialNum_au8[11]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_AU8    Eep_Ram_s.FactoryData_s.DswContNum_au8
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_0_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[0]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_1_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[1]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_2_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[2]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_3_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[3]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_4_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[4]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_5_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[5]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_6_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[6]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_7_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[7]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_8_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[8]
#define EEP_DA_FACTORYDATA_DSWCONTNUM_A_9_U8    Eep_Ram_s.FactoryData_s.DswContNum_au8[9]
#define EEP_DA_FACTORYDATA_HWLEVEL_U8    Eep_Ram_s.FactoryData_s.HwLevel_u8
#define EEP_DA_FACTORYDATA_LPLEVEL_U8    Eep_Ram_s.FactoryData_s.LpLevel_u8
#define EEP_DA_FACTORYDATA_FSWMARKER_AU8    Eep_Ram_s.FactoryData_s.FswMarker_au8
#define EEP_DA_FACTORYDATA_FSWMARKER_A_0_U8    Eep_Ram_s.FactoryData_s.FswMarker_au8[0]
#define EEP_DA_FACTORYDATA_FSWMARKER_A_1_U8    Eep_Ram_s.FactoryData_s.FswMarker_au8[1]
#define EEP_DA_FACTORYDATA_RESERVED3_AU8    Eep_Ram_s.FactoryData_s.Reserved3_au8
#define EEP_DA_FACTORYDATA_RESERVED3_A_0_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[0]
#define EEP_DA_FACTORYDATA_RESERVED3_A_1_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[1]
#define EEP_DA_FACTORYDATA_RESERVED3_A_2_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[2]
#define EEP_DA_FACTORYDATA_RESERVED3_A_3_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[3]
#define EEP_DA_FACTORYDATA_RESERVED3_A_4_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[4]
#define EEP_DA_FACTORYDATA_RESERVED3_A_5_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[5]
#define EEP_DA_FACTORYDATA_RESERVED3_A_6_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[6]
#define EEP_DA_FACTORYDATA_RESERVED3_A_7_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[7]
#define EEP_DA_FACTORYDATA_RESERVED3_A_8_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[8]
#define EEP_DA_FACTORYDATA_RESERVED3_A_9_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[9]
#define EEP_DA_FACTORYDATA_RESERVED3_A_10_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[10]
#define EEP_DA_FACTORYDATA_RESERVED3_A_11_U8    Eep_Ram_s.FactoryData_s.Reserved3_au8[11]
#define EEP_DA_FACTORYDATA_RESERVE2_AU8    Eep_Ram_s.FactoryData_s.Reserve2_au8
#define EEP_DA_FACTORYDATA_RESERVE2_A_0_U8    Eep_Ram_s.FactoryData_s.Reserve2_au8[0]
#define EEP_DA_FACTORYDATA_RESERVE2_A_1_U8    Eep_Ram_s.FactoryData_s.Reserve2_au8[1]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_AU8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_0_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[0]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_1_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[1]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_2_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[2]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_3_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[3]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_4_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[4]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_5_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[5]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_6_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[6]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM1_A_7_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum1_au8[7]
#define EEP_DA_FACTORYDATA_VERSIONIERUNG_U8    Eep_Ram_s.FactoryData_s.Versionierung_u8
#define EEP_DA_FACTORYDATA_SICHERUNGBLOCK_AU8    Eep_Ram_s.FactoryData_s.SicherungBlock_au8
#define EEP_DA_FACTORYDATA_SICHERUNGBLOCK_A_0_U8    Eep_Ram_s.FactoryData_s.SicherungBlock_au8[0]
#define EEP_DA_FACTORYDATA_SICHERUNGBLOCK_A_1_U8    Eep_Ram_s.FactoryData_s.SicherungBlock_au8[1]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_AU8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_0_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[0]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_1_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[1]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_2_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[2]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_3_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[3]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_4_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[4]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_5_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[5]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_6_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[6]
#define EEP_DA_FACTORYDATA_FERTIGUNGSDATUM2_A_7_U8    Eep_Ram_s.FactoryData_s.Fertigungsdatum2_au8[7]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_AU8    Eep_Ram_s.FactoryData_s.Seriennummer_au8
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_0_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[0]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_1_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[1]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_2_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[2]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_3_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[3]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_4_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[4]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_5_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[5]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_6_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[6]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_7_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[7]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_8_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[8]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_9_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[9]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_10_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[10]
#define EEP_DA_FACTORYDATA_SERIENNUMMER_A_11_U8    Eep_Ram_s.FactoryData_s.Seriennummer_au8[11]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_AU8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_0_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[0]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_1_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[1]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_2_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[2]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_3_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[3]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_4_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[4]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_5_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[5]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_6_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[6]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_7_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[7]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_8_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[8]
#define EEP_DA_FACTORYDATA_FSWCONTAINER1_A_9_U8    Eep_Ram_s.FactoryData_s.FSWContainer1_au8[9]
#define EEP_DA_FACTORYDATA_HW_U8    Eep_Ram_s.FactoryData_s.HW_u8
#define EEP_DA_FACTORYDATA_LP_U8    Eep_Ram_s.FactoryData_s.LP_u8
#define EEP_DA_FACTORYDATA_D0D0_AU8    Eep_Ram_s.FactoryData_s.D0D0_au8
#define EEP_DA_FACTORYDATA_D0D0_A_0_U8    Eep_Ram_s.FactoryData_s.D0D0_au8[0]
#define EEP_DA_FACTORYDATA_D0D0_A_1_U8    Eep_Ram_s.FactoryData_s.D0D0_au8[1]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_AU8    Eep_Ram_s.FactoryData_s.TSWContainer_au8
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_0_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[0]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_1_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[1]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_2_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[2]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_3_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[3]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_4_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[4]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_5_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[5]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_6_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[6]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_7_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[7]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_8_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[8]
#define EEP_DA_FACTORYDATA_TSWCONTAINER_A_9_U8    Eep_Ram_s.FactoryData_s.TSWContainer_au8[9]
#define EEP_DA_FACTORYDATA_DMC_AU8    Eep_Ram_s.FactoryData_s.DMC_au8
#define EEP_DA_FACTORYDATA_DMC_A_0_U8    Eep_Ram_s.FactoryData_s.DMC_au8[0]
#define EEP_DA_FACTORYDATA_DMC_A_1_U8    Eep_Ram_s.FactoryData_s.DMC_au8[1]
#define EEP_DA_FACTORYDATA_DMC_A_2_U8    Eep_Ram_s.FactoryData_s.DMC_au8[2]
#define EEP_DA_FACTORYDATA_DMC_A_3_U8    Eep_Ram_s.FactoryData_s.DMC_au8[3]
#define EEP_DA_FACTORYDATA_DMC_A_4_U8    Eep_Ram_s.FactoryData_s.DMC_au8[4]
#define EEP_DA_FACTORYDATA_DMC_A_5_U8    Eep_Ram_s.FactoryData_s.DMC_au8[5]
#define EEP_DA_FACTORYDATA_DMC_A_6_U8    Eep_Ram_s.FactoryData_s.DMC_au8[6]
#define EEP_DA_FACTORYDATA_DMC_A_7_U8    Eep_Ram_s.FactoryData_s.DMC_au8[7]
#define EEP_DA_FACTORYDATA_DMC_A_8_U8    Eep_Ram_s.FactoryData_s.DMC_au8[8]
#define EEP_DA_FACTORYDATA_DMC_A_9_U8    Eep_Ram_s.FactoryData_s.DMC_au8[9]
#define EEP_DA_FACTORYDATA_DMC_A_10_U8    Eep_Ram_s.FactoryData_s.DMC_au8[10]
#define EEP_DA_FACTORYDATA_DMC_A_11_U8    Eep_Ram_s.FactoryData_s.DMC_au8[11]
#define EEP_DA_FACTORYDATA_DMC_A_12_U8    Eep_Ram_s.FactoryData_s.DMC_au8[12]
#define EEP_DA_FACTORYDATA_DMC_A_13_U8    Eep_Ram_s.FactoryData_s.DMC_au8[13]
#define EEP_DA_FACTORYDATA_DMC_A_14_U8    Eep_Ram_s.FactoryData_s.DMC_au8[14]
#define EEP_DA_FACTORYDATA_DMC_A_15_U8    Eep_Ram_s.FactoryData_s.DMC_au8[15]
#define EEP_DA_FACTORYDATA_DMC_A_16_U8    Eep_Ram_s.FactoryData_s.DMC_au8[16]
#define EEP_DA_FACTORYDATA_DMC_A_17_U8    Eep_Ram_s.FactoryData_s.DMC_au8[17]
#define EEP_DA_FACTORYDATA_DMC_A_18_U8    Eep_Ram_s.FactoryData_s.DMC_au8[18]
#define EEP_DA_FACTORYDATA_DMC_A_19_U8    Eep_Ram_s.FactoryData_s.DMC_au8[19]
#define EEP_DA_FACTORYDATA_DMC_A_20_U8    Eep_Ram_s.FactoryData_s.DMC_au8[20]
#define EEP_DA_FACTORYDATA_DMC_A_21_U8    Eep_Ram_s.FactoryData_s.DMC_au8[21]
#define EEP_DA_FACTORYDATA_DMC_A_22_U8    Eep_Ram_s.FactoryData_s.DMC_au8[22]
#define EEP_DA_FACTORYDATA_DMC_A_23_U8    Eep_Ram_s.FactoryData_s.DMC_au8[23]
#define EEP_DA_FACTORYDATA_DMC_A_24_U8    Eep_Ram_s.FactoryData_s.DMC_au8[24]
#define EEP_DA_FACTORYDATA_DMC_A_25_U8    Eep_Ram_s.FactoryData_s.DMC_au8[25]
#define EEP_DA_FACTORYDATA_DMC_A_26_U8    Eep_Ram_s.FactoryData_s.DMC_au8[26]
#define EEP_DA_FACTORYDATA_DMC_A_27_U8    Eep_Ram_s.FactoryData_s.DMC_au8[27]
#define EEP_DA_FACTORYDATA_DMC_A_28_U8    Eep_Ram_s.FactoryData_s.DMC_au8[28]
#define EEP_DA_FACTORYDATA_DMC_A_29_U8    Eep_Ram_s.FactoryData_s.DMC_au8[29]
#define EEP_DA_FACTORYDATA_DMC_A_30_U8    Eep_Ram_s.FactoryData_s.DMC_au8[30]
#define EEP_DA_FACTORYDATA_DMC_A_31_U8    Eep_Ram_s.FactoryData_s.DMC_au8[31]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_AU8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_0_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[0]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_1_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[1]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_2_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[2]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_3_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[3]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_4_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[4]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_5_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[5]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_6_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[6]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_7_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[7]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_8_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[8]
#define EEP_DA_FACTORYDATA_AENDERUNGSSCHEIN_A_9_U8    Eep_Ram_s.FactoryData_s.Aenderungsschein_au8[9]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_AU8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_0_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[0]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_1_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[1]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_2_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[2]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_3_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[3]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_4_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[4]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_5_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[5]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_6_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[6]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_7_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[7]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_8_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[8]
#define EEP_DA_FACTORYDATA_FSWCONTAINER2_A_9_U8    Eep_Ram_s.FactoryData_s.FSWContainer2_au8[9]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_AU8    Eep_Ram_s.FactoryData_s.HSMContainer_au8
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_0_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[0]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_1_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[1]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_2_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[2]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_3_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[3]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_4_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[4]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_5_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[5]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_6_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[6]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_7_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[7]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_8_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[8]
#define EEP_DA_FACTORYDATA_HSMCONTAINER_A_9_U8    Eep_Ram_s.FactoryData_s.HSMContainer_au8[9]
#define EEP_DA_FACTORYDATA_RESERVE3_AU8    Eep_Ram_s.FactoryData_s.Reserve3_au8
#define EEP_DA_FACTORYDATA_RESERVE3_A_0_U8    Eep_Ram_s.FactoryData_s.Reserve3_au8[0]
#define EEP_DA_FACTORYDATA_RESERVE3_A_1_U8    Eep_Ram_s.FactoryData_s.Reserve3_au8[1]
#define EEP_DA_FACTORYDATA_RESERVE3_A_2_U8    Eep_Ram_s.FactoryData_s.Reserve3_au8[2]
#define EEP_DA_FACTORYDATA_RESERVE3_A_3_U8    Eep_Ram_s.FactoryData_s.Reserve3_au8[3]


/* ********************************************************************************************************************
 * Blockname: CBData2
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    FlashSuccess_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_CBData2_t;

/* structure of block in Ram */
typedef struct{
  uint8    FlashSuccess_u8;
  uint8    Eep_FillByte_au8[3];
  uint32  Eep_CheckSum_u32;
} Eep_CBData2Ram_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    FlashSuccess_u8;
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_CBData2_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_CBDATA2_BLOCK_LENGTH_NOT_USE_IN_API	1

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_CBDATA2 11,0,4
#define EEP_CBDATA2_FLASHSUCCESS_U8	11,0,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_CBDATA2 Eep_Ram_s.CBData2_s
#define EEP_DA_CBDATA2_FLASHSUCCESS_U8    Eep_Ram_s.CBData2_s.FlashSuccess_u8


/* ********************************************************************************************************************
 * Blockname: I15031
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    CVN1_au8[4];
  uint8    CVN2_au8[4];
  uint8    CALID_au8[16];
  uint8    VIN_au8[17];
  uint8    Eep_FillByte_au8[3];
} Eep_I15031_t;

/* structure of block in Ram */
typedef struct{
  uint8    CVN1_au8[4];
  uint8    CVN2_au8[4];
  uint8    CALID_au8[16];
  uint8    VIN_au8[17];
  uint8    Eep_FillByte_au8[3];
} Eep_I15031Ram_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    CVN1_au8[4];
  uint8    CVN2_au8[4];
  uint8    CALID_au8[16];
  uint8    VIN_au8[17];
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_I15031_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_I15031_BLOCK_LENGTH_NOT_USE_IN_API	41

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_I15031 12,0,44
#define EEP_I15031_CVN1_AU8	12,0,4
#define EEP_I15031_CVN1_A_0_U8    12,0,1
#define EEP_I15031_CVN1_A_1_U8    12,1,1
#define EEP_I15031_CVN1_A_2_U8    12,2,1
#define EEP_I15031_CVN1_A_3_U8    12,3,1
#define EEP_I15031_CVN2_AU8	12,4,4
#define EEP_I15031_CVN2_A_0_U8    12,4,1
#define EEP_I15031_CVN2_A_1_U8    12,5,1
#define EEP_I15031_CVN2_A_2_U8    12,6,1
#define EEP_I15031_CVN2_A_3_U8    12,7,1
#define EEP_I15031_CALID_AU8	12,8,16
#define EEP_I15031_CALID_A_0_U8    12,8,1
#define EEP_I15031_CALID_A_1_U8    12,9,1
#define EEP_I15031_CALID_A_2_U8    12,10,1
#define EEP_I15031_CALID_A_3_U8    12,11,1
#define EEP_I15031_CALID_A_4_U8    12,12,1
#define EEP_I15031_CALID_A_5_U8    12,13,1
#define EEP_I15031_CALID_A_6_U8    12,14,1
#define EEP_I15031_CALID_A_7_U8    12,15,1
#define EEP_I15031_CALID_A_8_U8    12,16,1
#define EEP_I15031_CALID_A_9_U8    12,17,1
#define EEP_I15031_CALID_A_10_U8    12,18,1
#define EEP_I15031_CALID_A_11_U8    12,19,1
#define EEP_I15031_CALID_A_12_U8    12,20,1
#define EEP_I15031_CALID_A_13_U8    12,21,1
#define EEP_I15031_CALID_A_14_U8    12,22,1
#define EEP_I15031_CALID_A_15_U8    12,23,1
#define EEP_I15031_VIN_AU8	12,24,17
#define EEP_I15031_VIN_A_0_U8    12,24,1
#define EEP_I15031_VIN_A_1_U8    12,25,1
#define EEP_I15031_VIN_A_2_U8    12,26,1
#define EEP_I15031_VIN_A_3_U8    12,27,1
#define EEP_I15031_VIN_A_4_U8    12,28,1
#define EEP_I15031_VIN_A_5_U8    12,29,1
#define EEP_I15031_VIN_A_6_U8    12,30,1
#define EEP_I15031_VIN_A_7_U8    12,31,1
#define EEP_I15031_VIN_A_8_U8    12,32,1
#define EEP_I15031_VIN_A_9_U8    12,33,1
#define EEP_I15031_VIN_A_10_U8    12,34,1
#define EEP_I15031_VIN_A_11_U8    12,35,1
#define EEP_I15031_VIN_A_12_U8    12,36,1
#define EEP_I15031_VIN_A_13_U8    12,37,1
#define EEP_I15031_VIN_A_14_U8    12,38,1
#define EEP_I15031_VIN_A_15_U8    12,39,1
#define EEP_I15031_VIN_A_16_U8    12,40,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_I15031 Eep_Ram_s.I15031_s
#define EEP_DA_I15031_CVN1_AU8    Eep_Ram_s.I15031_s.CVN1_au8
#define EEP_DA_I15031_CVN1_A_0_U8    Eep_Ram_s.I15031_s.CVN1_au8[0]
#define EEP_DA_I15031_CVN1_A_1_U8    Eep_Ram_s.I15031_s.CVN1_au8[1]
#define EEP_DA_I15031_CVN1_A_2_U8    Eep_Ram_s.I15031_s.CVN1_au8[2]
#define EEP_DA_I15031_CVN1_A_3_U8    Eep_Ram_s.I15031_s.CVN1_au8[3]
#define EEP_DA_I15031_CVN2_AU8    Eep_Ram_s.I15031_s.CVN2_au8
#define EEP_DA_I15031_CVN2_A_0_U8    Eep_Ram_s.I15031_s.CVN2_au8[0]
#define EEP_DA_I15031_CVN2_A_1_U8    Eep_Ram_s.I15031_s.CVN2_au8[1]
#define EEP_DA_I15031_CVN2_A_2_U8    Eep_Ram_s.I15031_s.CVN2_au8[2]
#define EEP_DA_I15031_CVN2_A_3_U8    Eep_Ram_s.I15031_s.CVN2_au8[3]
#define EEP_DA_I15031_CALID_AU8    Eep_Ram_s.I15031_s.CALID_au8
#define EEP_DA_I15031_CALID_A_0_U8    Eep_Ram_s.I15031_s.CALID_au8[0]
#define EEP_DA_I15031_CALID_A_1_U8    Eep_Ram_s.I15031_s.CALID_au8[1]
#define EEP_DA_I15031_CALID_A_2_U8    Eep_Ram_s.I15031_s.CALID_au8[2]
#define EEP_DA_I15031_CALID_A_3_U8    Eep_Ram_s.I15031_s.CALID_au8[3]
#define EEP_DA_I15031_CALID_A_4_U8    Eep_Ram_s.I15031_s.CALID_au8[4]
#define EEP_DA_I15031_CALID_A_5_U8    Eep_Ram_s.I15031_s.CALID_au8[5]
#define EEP_DA_I15031_CALID_A_6_U8    Eep_Ram_s.I15031_s.CALID_au8[6]
#define EEP_DA_I15031_CALID_A_7_U8    Eep_Ram_s.I15031_s.CALID_au8[7]
#define EEP_DA_I15031_CALID_A_8_U8    Eep_Ram_s.I15031_s.CALID_au8[8]
#define EEP_DA_I15031_CALID_A_9_U8    Eep_Ram_s.I15031_s.CALID_au8[9]
#define EEP_DA_I15031_CALID_A_10_U8    Eep_Ram_s.I15031_s.CALID_au8[10]
#define EEP_DA_I15031_CALID_A_11_U8    Eep_Ram_s.I15031_s.CALID_au8[11]
#define EEP_DA_I15031_CALID_A_12_U8    Eep_Ram_s.I15031_s.CALID_au8[12]
#define EEP_DA_I15031_CALID_A_13_U8    Eep_Ram_s.I15031_s.CALID_au8[13]
#define EEP_DA_I15031_CALID_A_14_U8    Eep_Ram_s.I15031_s.CALID_au8[14]
#define EEP_DA_I15031_CALID_A_15_U8    Eep_Ram_s.I15031_s.CALID_au8[15]
#define EEP_DA_I15031_VIN_AU8    Eep_Ram_s.I15031_s.VIN_au8
#define EEP_DA_I15031_VIN_A_0_U8    Eep_Ram_s.I15031_s.VIN_au8[0]
#define EEP_DA_I15031_VIN_A_1_U8    Eep_Ram_s.I15031_s.VIN_au8[1]
#define EEP_DA_I15031_VIN_A_2_U8    Eep_Ram_s.I15031_s.VIN_au8[2]
#define EEP_DA_I15031_VIN_A_3_U8    Eep_Ram_s.I15031_s.VIN_au8[3]
#define EEP_DA_I15031_VIN_A_4_U8    Eep_Ram_s.I15031_s.VIN_au8[4]
#define EEP_DA_I15031_VIN_A_5_U8    Eep_Ram_s.I15031_s.VIN_au8[5]
#define EEP_DA_I15031_VIN_A_6_U8    Eep_Ram_s.I15031_s.VIN_au8[6]
#define EEP_DA_I15031_VIN_A_7_U8    Eep_Ram_s.I15031_s.VIN_au8[7]
#define EEP_DA_I15031_VIN_A_8_U8    Eep_Ram_s.I15031_s.VIN_au8[8]
#define EEP_DA_I15031_VIN_A_9_U8    Eep_Ram_s.I15031_s.VIN_au8[9]
#define EEP_DA_I15031_VIN_A_10_U8    Eep_Ram_s.I15031_s.VIN_au8[10]
#define EEP_DA_I15031_VIN_A_11_U8    Eep_Ram_s.I15031_s.VIN_au8[11]
#define EEP_DA_I15031_VIN_A_12_U8    Eep_Ram_s.I15031_s.VIN_au8[12]
#define EEP_DA_I15031_VIN_A_13_U8    Eep_Ram_s.I15031_s.VIN_au8[13]
#define EEP_DA_I15031_VIN_A_14_U8    Eep_Ram_s.I15031_s.VIN_au8[14]
#define EEP_DA_I15031_VIN_A_15_U8    Eep_Ram_s.I15031_s.VIN_au8[15]
#define EEP_DA_I15031_VIN_A_16_U8    Eep_Ram_s.I15031_s.VIN_au8[16]


/* ********************************************************************************************************************
 * Blockname: Diag_Data
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    GarageCode_au8[6];
  uint8    CodeTbl_au8[4];
  uint8    VarCodeLong_au8[8];
  uint16   VarCodeLongChsMon_u16;
  uint16   DiagSecAccLockCnt_u16;
  uint8    CVN1_au8[4];
  uint8    DiagSecAccAttemptCnt_u8;
  uint8    Eep_FillByte_u8;
} Eep_Diag_Data_t;

/* structure of block in Ram */
typedef struct{
  uint8    GarageCode_au8[6];
  uint8    CodeTbl_au8[4];
  uint8    VarCodeLong_au8[8];
  uint16   VarCodeLongChsMon_u16;
  uint16   DiagSecAccLockCnt_u16;
  uint8    CVN1_au8[4];
  uint8    DiagSecAccAttemptCnt_u8;
  uint8    Eep_FillByte_u8;
} Eep_Diag_DataRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    GarageCode_au8[6];
  uint8    CodeTbl_au8[4];
  uint8    VarCodeLong_au8[8];
  uint16   VarCodeLongChsMon_u16;
  uint16   DiagSecAccLockCnt_u16;
  uint8    CVN1_au8[4];
  uint8    DiagSecAccAttemptCnt_u8;
  uint8    Eep_FillByte_u8;
   uint16 ContentHash_u16;
} Eep_FIR_Diag_Data_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_DIAG_DATA_BLOCK_LENGTH_NOT_USE_IN_API	27

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_DIAG_DATA 13,0,28
#define EEP_DIAG_DATA_GARAGECODE_AU8	13,0,6
#define EEP_DIAG_DATA_GARAGECODE_A_0_U8    13,0,1
#define EEP_DIAG_DATA_GARAGECODE_A_1_U8    13,1,1
#define EEP_DIAG_DATA_GARAGECODE_A_2_U8    13,2,1
#define EEP_DIAG_DATA_GARAGECODE_A_3_U8    13,3,1
#define EEP_DIAG_DATA_GARAGECODE_A_4_U8    13,4,1
#define EEP_DIAG_DATA_GARAGECODE_A_5_U8    13,5,1
#define EEP_DIAG_DATA_CODETBL_AU8	13,6,4
#define EEP_DIAG_DATA_CODETBL_A_0_U8    13,6,1
#define EEP_DIAG_DATA_CODETBL_A_1_U8    13,7,1
#define EEP_DIAG_DATA_CODETBL_A_2_U8    13,8,1
#define EEP_DIAG_DATA_CODETBL_A_3_U8    13,9,1
#define EEP_DIAG_DATA_VARCODELONG_AU8	13,10,8
#define EEP_DIAG_DATA_VARCODELONG_A_0_U8    13,10,1
#define EEP_DIAG_DATA_VARCODELONG_A_1_U8    13,11,1
#define EEP_DIAG_DATA_VARCODELONG_A_2_U8    13,12,1
#define EEP_DIAG_DATA_VARCODELONG_A_3_U8    13,13,1
#define EEP_DIAG_DATA_VARCODELONG_A_4_U8    13,14,1
#define EEP_DIAG_DATA_VARCODELONG_A_5_U8    13,15,1
#define EEP_DIAG_DATA_VARCODELONG_A_6_U8    13,16,1
#define EEP_DIAG_DATA_VARCODELONG_A_7_U8    13,17,1
#define EEP_DIAG_DATA_VARCODELONGCHSMON_U16	13,18,2
#define EEP_DIAG_DATA_DIAGSECACCLOCKCNT_U16	13,20,2
#define EEP_DIAG_DATA_CVN1_AU8	13,22,4
#define EEP_DIAG_DATA_CVN1_A_0_U8    13,22,1
#define EEP_DIAG_DATA_CVN1_A_1_U8    13,23,1
#define EEP_DIAG_DATA_CVN1_A_2_U8    13,24,1
#define EEP_DIAG_DATA_CVN1_A_3_U8    13,25,1
#define EEP_DIAG_DATA_DIAGSECACCATTEMPTCNT_U8	13,26,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_DIAG_DATA Eep_Ram_s.Diag_Data_s
#define EEP_DA_DIAG_DATA_GARAGECODE_AU8    Eep_Ram_s.Diag_Data_s.GarageCode_au8
#define EEP_DA_DIAG_DATA_GARAGECODE_A_0_U8    Eep_Ram_s.Diag_Data_s.GarageCode_au8[0]
#define EEP_DA_DIAG_DATA_GARAGECODE_A_1_U8    Eep_Ram_s.Diag_Data_s.GarageCode_au8[1]
#define EEP_DA_DIAG_DATA_GARAGECODE_A_2_U8    Eep_Ram_s.Diag_Data_s.GarageCode_au8[2]
#define EEP_DA_DIAG_DATA_GARAGECODE_A_3_U8    Eep_Ram_s.Diag_Data_s.GarageCode_au8[3]
#define EEP_DA_DIAG_DATA_GARAGECODE_A_4_U8    Eep_Ram_s.Diag_Data_s.GarageCode_au8[4]
#define EEP_DA_DIAG_DATA_GARAGECODE_A_5_U8    Eep_Ram_s.Diag_Data_s.GarageCode_au8[5]
#define EEP_DA_DIAG_DATA_CODETBL_AU8    Eep_Ram_s.Diag_Data_s.CodeTbl_au8
#define EEP_DA_DIAG_DATA_CODETBL_A_0_U8    Eep_Ram_s.Diag_Data_s.CodeTbl_au8[0]
#define EEP_DA_DIAG_DATA_CODETBL_A_1_U8    Eep_Ram_s.Diag_Data_s.CodeTbl_au8[1]
#define EEP_DA_DIAG_DATA_CODETBL_A_2_U8    Eep_Ram_s.Diag_Data_s.CodeTbl_au8[2]
#define EEP_DA_DIAG_DATA_CODETBL_A_3_U8    Eep_Ram_s.Diag_Data_s.CodeTbl_au8[3]
#define EEP_DA_DIAG_DATA_VARCODELONG_AU8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8
#define EEP_DA_DIAG_DATA_VARCODELONG_A_0_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[0]
#define EEP_DA_DIAG_DATA_VARCODELONG_A_1_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[1]
#define EEP_DA_DIAG_DATA_VARCODELONG_A_2_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[2]
#define EEP_DA_DIAG_DATA_VARCODELONG_A_3_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[3]
#define EEP_DA_DIAG_DATA_VARCODELONG_A_4_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[4]
#define EEP_DA_DIAG_DATA_VARCODELONG_A_5_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[5]
#define EEP_DA_DIAG_DATA_VARCODELONG_A_6_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[6]
#define EEP_DA_DIAG_DATA_VARCODELONG_A_7_U8    Eep_Ram_s.Diag_Data_s.VarCodeLong_au8[7]
#define EEP_DA_DIAG_DATA_VARCODELONGCHSMON_U16    Eep_Ram_s.Diag_Data_s.VarCodeLongChsMon_u16
#define EEP_DA_DIAG_DATA_DIAGSECACCLOCKCNT_U16    Eep_Ram_s.Diag_Data_s.DiagSecAccLockCnt_u16
#define EEP_DA_DIAG_DATA_CVN1_AU8    Eep_Ram_s.Diag_Data_s.CVN1_au8
#define EEP_DA_DIAG_DATA_CVN1_A_0_U8    Eep_Ram_s.Diag_Data_s.CVN1_au8[0]
#define EEP_DA_DIAG_DATA_CVN1_A_1_U8    Eep_Ram_s.Diag_Data_s.CVN1_au8[1]
#define EEP_DA_DIAG_DATA_CVN1_A_2_U8    Eep_Ram_s.Diag_Data_s.CVN1_au8[2]
#define EEP_DA_DIAG_DATA_CVN1_A_3_U8    Eep_Ram_s.Diag_Data_s.CVN1_au8[3]
#define EEP_DA_DIAG_DATA_DIAGSECACCATTEMPTCNT_U8    Eep_Ram_s.Diag_Data_s.DiagSecAccAttemptCnt_u8


/* ********************************************************************************************************************
 * Blockname: DynTst_Dia
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint16   ctBREPLAU_u16;
  uint16   ctERR1_u16;
  uint8    stNPLTST_u8;
  uint8    stMAXTST_u8;
  uint8    Eep_FillByte_au8[2];
} Eep_DynTst_Dia_t;

/* structure of block in Ram */
typedef struct{
  uint16   ctBREPLAU_u16;
  uint16   ctERR1_u16;
  uint8    stNPLTST_u8;
  uint8    stMAXTST_u8;
  uint8    Eep_FillByte_au8[2];
} Eep_DynTst_DiaRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint16   ctBREPLAU_u16;
  uint16   ctERR1_u16;
  uint8    stNPLTST_u8;
  uint8    stMAXTST_u8;
  uint8    Eep_FillByte_au8[2];
   uint16 ContentHash_u16;
} Eep_FIR_DynTst_Dia_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_DYNTST_DIA_BLOCK_LENGTH_NOT_USE_IN_API	6

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_DYNTST_DIA 14,0,8
#define EEP_DYNTST_DIA_CTBREPLAU_U16	14,0,2
#define EEP_DYNTST_DIA_CTERR1_U16	14,2,2
#define EEP_DYNTST_DIA_STNPLTST_U8	14,4,1
#define EEP_DYNTST_DIA_STMAXTST_U8	14,5,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_DYNTST_DIA Eep_Ram_s.DynTst_Dia_s
#define EEP_DA_DYNTST_DIA_CTBREPLAU_U16    Eep_Ram_s.DynTst_Dia_s.ctBREPLAU_u16
#define EEP_DA_DYNTST_DIA_CTERR1_U16    Eep_Ram_s.DynTst_Dia_s.ctERR1_u16
#define EEP_DA_DYNTST_DIA_STNPLTST_U8    Eep_Ram_s.DynTst_Dia_s.stNPLTST_u8
#define EEP_DA_DYNTST_DIA_STMAXTST_U8    Eep_Ram_s.DynTst_Dia_s.stMAXTST_u8


/* ********************************************************************************************************************
 * Blockname: Veh_Swt
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    VarDat_0_ab8[60];
} Eep_Veh_Swt_t;

/* structure of block in Ram */
typedef struct{
  uint8    VarDat_0_ab8[60];
} Eep_Veh_SwtRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    VarDat_0_ab8[60];
   uint16 ContentHash_u16;
} Eep_FIR_Veh_Swt_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_VEH_SWT_BLOCK_LENGTH_NOT_USE_IN_API	60

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_VEH_SWT 15,0,60
#define EEP_VEH_SWT_VARDAT_0_AB8	15,0,60
#define EEP_VEH_SWT_VARDAT_0_A_0_B8    15,0,1
#define EEP_VEH_SWT_VARDAT_0_A_1_B8    15,1,1
#define EEP_VEH_SWT_VARDAT_0_A_2_B8    15,2,1
#define EEP_VEH_SWT_VARDAT_0_A_3_B8    15,3,1
#define EEP_VEH_SWT_VARDAT_0_A_4_B8    15,4,1
#define EEP_VEH_SWT_VARDAT_0_A_5_B8    15,5,1
#define EEP_VEH_SWT_VARDAT_0_A_6_B8    15,6,1
#define EEP_VEH_SWT_VARDAT_0_A_7_B8    15,7,1
#define EEP_VEH_SWT_VARDAT_0_A_8_B8    15,8,1
#define EEP_VEH_SWT_VARDAT_0_A_9_B8    15,9,1
#define EEP_VEH_SWT_VARDAT_0_A_10_B8    15,10,1
#define EEP_VEH_SWT_VARDAT_0_A_11_B8    15,11,1
#define EEP_VEH_SWT_VARDAT_0_A_12_B8    15,12,1
#define EEP_VEH_SWT_VARDAT_0_A_13_B8    15,13,1
#define EEP_VEH_SWT_VARDAT_0_A_14_B8    15,14,1
#define EEP_VEH_SWT_VARDAT_0_A_15_B8    15,15,1
#define EEP_VEH_SWT_VARDAT_0_A_16_B8    15,16,1
#define EEP_VEH_SWT_VARDAT_0_A_17_B8    15,17,1
#define EEP_VEH_SWT_VARDAT_0_A_18_B8    15,18,1
#define EEP_VEH_SWT_VARDAT_0_A_19_B8    15,19,1
#define EEP_VEH_SWT_VARDAT_0_A_20_B8    15,20,1
#define EEP_VEH_SWT_VARDAT_0_A_21_B8    15,21,1
#define EEP_VEH_SWT_VARDAT_0_A_22_B8    15,22,1
#define EEP_VEH_SWT_VARDAT_0_A_23_B8    15,23,1
#define EEP_VEH_SWT_VARDAT_0_A_24_B8    15,24,1
#define EEP_VEH_SWT_VARDAT_0_A_25_B8    15,25,1
#define EEP_VEH_SWT_VARDAT_0_A_26_B8    15,26,1
#define EEP_VEH_SWT_VARDAT_0_A_27_B8    15,27,1
#define EEP_VEH_SWT_VARDAT_0_A_28_B8    15,28,1
#define EEP_VEH_SWT_VARDAT_0_A_29_B8    15,29,1
#define EEP_VEH_SWT_VARDAT_0_A_30_B8    15,30,1
#define EEP_VEH_SWT_VARDAT_0_A_31_B8    15,31,1
#define EEP_VEH_SWT_VARDAT_0_A_32_B8    15,32,1
#define EEP_VEH_SWT_VARDAT_0_A_33_B8    15,33,1
#define EEP_VEH_SWT_VARDAT_0_A_34_B8    15,34,1
#define EEP_VEH_SWT_VARDAT_0_A_35_B8    15,35,1
#define EEP_VEH_SWT_VARDAT_0_A_36_B8    15,36,1
#define EEP_VEH_SWT_VARDAT_0_A_37_B8    15,37,1
#define EEP_VEH_SWT_VARDAT_0_A_38_B8    15,38,1
#define EEP_VEH_SWT_VARDAT_0_A_39_B8    15,39,1
#define EEP_VEH_SWT_VARDAT_0_A_40_B8    15,40,1
#define EEP_VEH_SWT_VARDAT_0_A_41_B8    15,41,1
#define EEP_VEH_SWT_VARDAT_0_A_42_B8    15,42,1
#define EEP_VEH_SWT_VARDAT_0_A_43_B8    15,43,1
#define EEP_VEH_SWT_VARDAT_0_A_44_B8    15,44,1
#define EEP_VEH_SWT_VARDAT_0_A_45_B8    15,45,1
#define EEP_VEH_SWT_VARDAT_0_A_46_B8    15,46,1
#define EEP_VEH_SWT_VARDAT_0_A_47_B8    15,47,1
#define EEP_VEH_SWT_VARDAT_0_A_48_B8    15,48,1
#define EEP_VEH_SWT_VARDAT_0_A_49_B8    15,49,1
#define EEP_VEH_SWT_VARDAT_0_A_50_B8    15,50,1
#define EEP_VEH_SWT_VARDAT_0_A_51_B8    15,51,1
#define EEP_VEH_SWT_VARDAT_0_A_52_B8    15,52,1
#define EEP_VEH_SWT_VARDAT_0_A_53_B8    15,53,1
#define EEP_VEH_SWT_VARDAT_0_A_54_B8    15,54,1
#define EEP_VEH_SWT_VARDAT_0_A_55_B8    15,55,1
#define EEP_VEH_SWT_VARDAT_0_A_56_B8    15,56,1
#define EEP_VEH_SWT_VARDAT_0_A_57_B8    15,57,1
#define EEP_VEH_SWT_VARDAT_0_A_58_B8    15,58,1
#define EEP_VEH_SWT_VARDAT_0_A_59_B8    15,59,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_VEH_SWT Eep_Ram_s.Veh_Swt_s
#define EEP_DA_VEH_SWT_VARDAT_0_AB8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8
#define EEP_DA_VEH_SWT_VARDAT_0_A_0_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[0]
#define EEP_DA_VEH_SWT_VARDAT_0_A_1_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[1]
#define EEP_DA_VEH_SWT_VARDAT_0_A_2_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[2]
#define EEP_DA_VEH_SWT_VARDAT_0_A_3_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[3]
#define EEP_DA_VEH_SWT_VARDAT_0_A_4_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[4]
#define EEP_DA_VEH_SWT_VARDAT_0_A_5_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[5]
#define EEP_DA_VEH_SWT_VARDAT_0_A_6_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[6]
#define EEP_DA_VEH_SWT_VARDAT_0_A_7_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[7]
#define EEP_DA_VEH_SWT_VARDAT_0_A_8_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[8]
#define EEP_DA_VEH_SWT_VARDAT_0_A_9_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[9]
#define EEP_DA_VEH_SWT_VARDAT_0_A_10_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[10]
#define EEP_DA_VEH_SWT_VARDAT_0_A_11_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[11]
#define EEP_DA_VEH_SWT_VARDAT_0_A_12_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[12]
#define EEP_DA_VEH_SWT_VARDAT_0_A_13_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[13]
#define EEP_DA_VEH_SWT_VARDAT_0_A_14_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[14]
#define EEP_DA_VEH_SWT_VARDAT_0_A_15_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[15]
#define EEP_DA_VEH_SWT_VARDAT_0_A_16_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[16]
#define EEP_DA_VEH_SWT_VARDAT_0_A_17_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[17]
#define EEP_DA_VEH_SWT_VARDAT_0_A_18_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[18]
#define EEP_DA_VEH_SWT_VARDAT_0_A_19_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[19]
#define EEP_DA_VEH_SWT_VARDAT_0_A_20_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[20]
#define EEP_DA_VEH_SWT_VARDAT_0_A_21_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[21]
#define EEP_DA_VEH_SWT_VARDAT_0_A_22_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[22]
#define EEP_DA_VEH_SWT_VARDAT_0_A_23_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[23]
#define EEP_DA_VEH_SWT_VARDAT_0_A_24_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[24]
#define EEP_DA_VEH_SWT_VARDAT_0_A_25_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[25]
#define EEP_DA_VEH_SWT_VARDAT_0_A_26_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[26]
#define EEP_DA_VEH_SWT_VARDAT_0_A_27_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[27]
#define EEP_DA_VEH_SWT_VARDAT_0_A_28_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[28]
#define EEP_DA_VEH_SWT_VARDAT_0_A_29_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[29]
#define EEP_DA_VEH_SWT_VARDAT_0_A_30_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[30]
#define EEP_DA_VEH_SWT_VARDAT_0_A_31_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[31]
#define EEP_DA_VEH_SWT_VARDAT_0_A_32_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[32]
#define EEP_DA_VEH_SWT_VARDAT_0_A_33_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[33]
#define EEP_DA_VEH_SWT_VARDAT_0_A_34_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[34]
#define EEP_DA_VEH_SWT_VARDAT_0_A_35_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[35]
#define EEP_DA_VEH_SWT_VARDAT_0_A_36_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[36]
#define EEP_DA_VEH_SWT_VARDAT_0_A_37_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[37]
#define EEP_DA_VEH_SWT_VARDAT_0_A_38_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[38]
#define EEP_DA_VEH_SWT_VARDAT_0_A_39_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[39]
#define EEP_DA_VEH_SWT_VARDAT_0_A_40_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[40]
#define EEP_DA_VEH_SWT_VARDAT_0_A_41_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[41]
#define EEP_DA_VEH_SWT_VARDAT_0_A_42_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[42]
#define EEP_DA_VEH_SWT_VARDAT_0_A_43_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[43]
#define EEP_DA_VEH_SWT_VARDAT_0_A_44_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[44]
#define EEP_DA_VEH_SWT_VARDAT_0_A_45_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[45]
#define EEP_DA_VEH_SWT_VARDAT_0_A_46_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[46]
#define EEP_DA_VEH_SWT_VARDAT_0_A_47_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[47]
#define EEP_DA_VEH_SWT_VARDAT_0_A_48_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[48]
#define EEP_DA_VEH_SWT_VARDAT_0_A_49_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[49]
#define EEP_DA_VEH_SWT_VARDAT_0_A_50_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[50]
#define EEP_DA_VEH_SWT_VARDAT_0_A_51_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[51]
#define EEP_DA_VEH_SWT_VARDAT_0_A_52_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[52]
#define EEP_DA_VEH_SWT_VARDAT_0_A_53_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[53]
#define EEP_DA_VEH_SWT_VARDAT_0_A_54_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[54]
#define EEP_DA_VEH_SWT_VARDAT_0_A_55_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[55]
#define EEP_DA_VEH_SWT_VARDAT_0_A_56_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[56]
#define EEP_DA_VEH_SWT_VARDAT_0_A_57_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[57]
#define EEP_DA_VEH_SWT_VARDAT_0_A_58_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[58]
#define EEP_DA_VEH_SWT_VARDAT_0_A_59_B8    Eep_Ram_s.Veh_Swt_s.VarDat_0_ab8[59]


/* ********************************************************************************************************************
 * Blockname: DRVPRGSWT
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    DRVPRGSWT_NUMEEP_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_DRVPRGSWT_t;

/* structure of block in Ram */
typedef struct{
  uint8    DRVPRGSWT_NUMEEP_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_DRVPRGSWTRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    DRVPRGSWT_NUMEEP_u8;
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_DRVPRGSWT_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_DRVPRGSWT_BLOCK_LENGTH_NOT_USE_IN_API	1

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_DRVPRGSWT 16,0,4
#define EEP_DRVPRGSWT_DRVPRGSWT_NUMEEP_U8	16,0,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_DRVPRGSWT Eep_Ram_s.DRVPRGSWT_s
#define EEP_DA_DRVPRGSWT_DRVPRGSWT_NUMEEP_U8    Eep_Ram_s.DRVPRGSWT_s.DRVPRGSWT_NUMEEP_u8


/* ********************************************************************************************************************
 * Blockname: EEPData2
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    HW_Idx_au8[8];
  uint8    Factory_ID_au8[3];
  uint8    SerialNum_au8[12];
  uint8    Unused_au8[89];
} Eep_EEPData2_t;

/* structure of block in Ram */
/* block is not in RAM! */

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    HW_Idx_au8[8];
  uint8    Factory_ID_au8[3];
  uint8    SerialNum_au8[12];
  uint8    Unused_au8[89];
   uint16 ContentHash_u16;
} Eep_FIR_EEPData2_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_EEPDATA2_BLOCK_LENGTH_NOT_USE_IN_API	112

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_EEPDATA2 17,0,112
#define EEP_EEPDATA2_HW_IDX_AU8	17,0,8
#define EEP_EEPDATA2_HW_IDX_A_0_U8    17,0,1
#define EEP_EEPDATA2_HW_IDX_A_1_U8    17,1,1
#define EEP_EEPDATA2_HW_IDX_A_2_U8    17,2,1
#define EEP_EEPDATA2_HW_IDX_A_3_U8    17,3,1
#define EEP_EEPDATA2_HW_IDX_A_4_U8    17,4,1
#define EEP_EEPDATA2_HW_IDX_A_5_U8    17,5,1
#define EEP_EEPDATA2_HW_IDX_A_6_U8    17,6,1
#define EEP_EEPDATA2_HW_IDX_A_7_U8    17,7,1
#define EEP_EEPDATA2_FACTORY_ID_AU8	17,8,3
#define EEP_EEPDATA2_FACTORY_ID_A_0_U8    17,8,1
#define EEP_EEPDATA2_FACTORY_ID_A_1_U8    17,9,1
#define EEP_EEPDATA2_FACTORY_ID_A_2_U8    17,10,1
#define EEP_EEPDATA2_SERIALNUM_AU8	17,11,12
#define EEP_EEPDATA2_SERIALNUM_A_0_U8    17,11,1
#define EEP_EEPDATA2_SERIALNUM_A_1_U8    17,12,1
#define EEP_EEPDATA2_SERIALNUM_A_2_U8    17,13,1
#define EEP_EEPDATA2_SERIALNUM_A_3_U8    17,14,1
#define EEP_EEPDATA2_SERIALNUM_A_4_U8    17,15,1
#define EEP_EEPDATA2_SERIALNUM_A_5_U8    17,16,1
#define EEP_EEPDATA2_SERIALNUM_A_6_U8    17,17,1
#define EEP_EEPDATA2_SERIALNUM_A_7_U8    17,18,1
#define EEP_EEPDATA2_SERIALNUM_A_8_U8    17,19,1
#define EEP_EEPDATA2_SERIALNUM_A_9_U8    17,20,1
#define EEP_EEPDATA2_SERIALNUM_A_10_U8    17,21,1
#define EEP_EEPDATA2_SERIALNUM_A_11_U8    17,22,1
#define EEP_EEPDATA2_UNUSED_AU8	17,23,89
#define EEP_EEPDATA2_UNUSED_A_0_U8    17,23,1
#define EEP_EEPDATA2_UNUSED_A_1_U8    17,24,1
#define EEP_EEPDATA2_UNUSED_A_2_U8    17,25,1
#define EEP_EEPDATA2_UNUSED_A_3_U8    17,26,1
#define EEP_EEPDATA2_UNUSED_A_4_U8    17,27,1
#define EEP_EEPDATA2_UNUSED_A_5_U8    17,28,1
#define EEP_EEPDATA2_UNUSED_A_6_U8    17,29,1
#define EEP_EEPDATA2_UNUSED_A_7_U8    17,30,1
#define EEP_EEPDATA2_UNUSED_A_8_U8    17,31,1
#define EEP_EEPDATA2_UNUSED_A_9_U8    17,32,1
#define EEP_EEPDATA2_UNUSED_A_10_U8    17,33,1
#define EEP_EEPDATA2_UNUSED_A_11_U8    17,34,1
#define EEP_EEPDATA2_UNUSED_A_12_U8    17,35,1
#define EEP_EEPDATA2_UNUSED_A_13_U8    17,36,1
#define EEP_EEPDATA2_UNUSED_A_14_U8    17,37,1
#define EEP_EEPDATA2_UNUSED_A_15_U8    17,38,1
#define EEP_EEPDATA2_UNUSED_A_16_U8    17,39,1
#define EEP_EEPDATA2_UNUSED_A_17_U8    17,40,1
#define EEP_EEPDATA2_UNUSED_A_18_U8    17,41,1
#define EEP_EEPDATA2_UNUSED_A_19_U8    17,42,1
#define EEP_EEPDATA2_UNUSED_A_20_U8    17,43,1
#define EEP_EEPDATA2_UNUSED_A_21_U8    17,44,1
#define EEP_EEPDATA2_UNUSED_A_22_U8    17,45,1
#define EEP_EEPDATA2_UNUSED_A_23_U8    17,46,1
#define EEP_EEPDATA2_UNUSED_A_24_U8    17,47,1
#define EEP_EEPDATA2_UNUSED_A_25_U8    17,48,1
#define EEP_EEPDATA2_UNUSED_A_26_U8    17,49,1
#define EEP_EEPDATA2_UNUSED_A_27_U8    17,50,1
#define EEP_EEPDATA2_UNUSED_A_28_U8    17,51,1
#define EEP_EEPDATA2_UNUSED_A_29_U8    17,52,1
#define EEP_EEPDATA2_UNUSED_A_30_U8    17,53,1
#define EEP_EEPDATA2_UNUSED_A_31_U8    17,54,1
#define EEP_EEPDATA2_UNUSED_A_32_U8    17,55,1
#define EEP_EEPDATA2_UNUSED_A_33_U8    17,56,1
#define EEP_EEPDATA2_UNUSED_A_34_U8    17,57,1
#define EEP_EEPDATA2_UNUSED_A_35_U8    17,58,1
#define EEP_EEPDATA2_UNUSED_A_36_U8    17,59,1
#define EEP_EEPDATA2_UNUSED_A_37_U8    17,60,1
#define EEP_EEPDATA2_UNUSED_A_38_U8    17,61,1
#define EEP_EEPDATA2_UNUSED_A_39_U8    17,62,1
#define EEP_EEPDATA2_UNUSED_A_40_U8    17,63,1
#define EEP_EEPDATA2_UNUSED_A_41_U8    17,64,1
#define EEP_EEPDATA2_UNUSED_A_42_U8    17,65,1
#define EEP_EEPDATA2_UNUSED_A_43_U8    17,66,1
#define EEP_EEPDATA2_UNUSED_A_44_U8    17,67,1
#define EEP_EEPDATA2_UNUSED_A_45_U8    17,68,1
#define EEP_EEPDATA2_UNUSED_A_46_U8    17,69,1
#define EEP_EEPDATA2_UNUSED_A_47_U8    17,70,1
#define EEP_EEPDATA2_UNUSED_A_48_U8    17,71,1
#define EEP_EEPDATA2_UNUSED_A_49_U8    17,72,1
#define EEP_EEPDATA2_UNUSED_A_50_U8    17,73,1
#define EEP_EEPDATA2_UNUSED_A_51_U8    17,74,1
#define EEP_EEPDATA2_UNUSED_A_52_U8    17,75,1
#define EEP_EEPDATA2_UNUSED_A_53_U8    17,76,1
#define EEP_EEPDATA2_UNUSED_A_54_U8    17,77,1
#define EEP_EEPDATA2_UNUSED_A_55_U8    17,78,1
#define EEP_EEPDATA2_UNUSED_A_56_U8    17,79,1
#define EEP_EEPDATA2_UNUSED_A_57_U8    17,80,1
#define EEP_EEPDATA2_UNUSED_A_58_U8    17,81,1
#define EEP_EEPDATA2_UNUSED_A_59_U8    17,82,1
#define EEP_EEPDATA2_UNUSED_A_60_U8    17,83,1
#define EEP_EEPDATA2_UNUSED_A_61_U8    17,84,1
#define EEP_EEPDATA2_UNUSED_A_62_U8    17,85,1
#define EEP_EEPDATA2_UNUSED_A_63_U8    17,86,1
#define EEP_EEPDATA2_UNUSED_A_64_U8    17,87,1
#define EEP_EEPDATA2_UNUSED_A_65_U8    17,88,1
#define EEP_EEPDATA2_UNUSED_A_66_U8    17,89,1
#define EEP_EEPDATA2_UNUSED_A_67_U8    17,90,1
#define EEP_EEPDATA2_UNUSED_A_68_U8    17,91,1
#define EEP_EEPDATA2_UNUSED_A_69_U8    17,92,1
#define EEP_EEPDATA2_UNUSED_A_70_U8    17,93,1
#define EEP_EEPDATA2_UNUSED_A_71_U8    17,94,1
#define EEP_EEPDATA2_UNUSED_A_72_U8    17,95,1
#define EEP_EEPDATA2_UNUSED_A_73_U8    17,96,1
#define EEP_EEPDATA2_UNUSED_A_74_U8    17,97,1
#define EEP_EEPDATA2_UNUSED_A_75_U8    17,98,1
#define EEP_EEPDATA2_UNUSED_A_76_U8    17,99,1
#define EEP_EEPDATA2_UNUSED_A_77_U8    17,100,1
#define EEP_EEPDATA2_UNUSED_A_78_U8    17,101,1
#define EEP_EEPDATA2_UNUSED_A_79_U8    17,102,1
#define EEP_EEPDATA2_UNUSED_A_80_U8    17,103,1
#define EEP_EEPDATA2_UNUSED_A_81_U8    17,104,1
#define EEP_EEPDATA2_UNUSED_A_82_U8    17,105,1
#define EEP_EEPDATA2_UNUSED_A_83_U8    17,106,1
#define EEP_EEPDATA2_UNUSED_A_84_U8    17,107,1
#define EEP_EEPDATA2_UNUSED_A_85_U8    17,108,1
#define EEP_EEPDATA2_UNUSED_A_86_U8    17,109,1
#define EEP_EEPDATA2_UNUSED_A_87_U8    17,110,1
#define EEP_EEPDATA2_UNUSED_A_88_U8    17,111,1


/* Defines, generated to be used as fast Eep-RAM access */
/* block is not in RAM! */

/* ********************************************************************************************************************
 * Blockname: RunIn
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint16   EngDa_lRunIn_u16;
  uint8    EngDa_stRunIn_u8;
  uint8    Eep_FillByte_u8;
} Eep_RunIn_t;

/* structure of block in Ram */
typedef struct{
  uint16   EngDa_lRunIn_u16;
  uint8    EngDa_stRunIn_u8;
  uint8    Eep_FillByte_u8;
  uint32  Eep_CheckSum_u32;
} Eep_RunInRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint16   EngDa_lRunIn_u16;
  uint8    EngDa_stRunIn_u8;
  uint8    Eep_FillByte_u8;
   uint16 ContentHash_u16;
} Eep_FIR_RunIn_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_RUNIN_BLOCK_LENGTH_NOT_USE_IN_API	3

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_RUNIN 18,0,4
#define EEP_RUNIN_ENGDA_LRUNIN_U16	18,0,2
#define EEP_RUNIN_ENGDA_STRUNIN_U8	18,2,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_RUNIN Eep_Ram_s.RunIn_s
#define EEP_DA_RUNIN_ENGDA_LRUNIN_U16    Eep_Ram_s.RunIn_s.EngDa_lRunIn_u16
#define EEP_DA_RUNIN_ENGDA_STRUNIN_U8    Eep_Ram_s.RunIn_s.EngDa_stRunIn_u8


/* ********************************************************************************************************************
 * Blockname: EngECU
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  sint32   SOTLOAD_s32;
} Eep_EngECU_t;

/* structure of block in Ram */
typedef struct{
  sint32   SOTLOAD_s32;
  uint32  Eep_CheckSum_u32;
} Eep_EngECURam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  sint32   SOTLOAD_s32;
   uint16 ContentHash_u16;
} Eep_FIR_EngECU_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_ENGECU_BLOCK_LENGTH_NOT_USE_IN_API	4

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_ENGECU 19,0,4
#define EEP_ENGECU_SOTLOAD_S32	19,0,4


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_ENGECU Eep_Ram_s.EngECU_s
#define EEP_DA_ENGECU_SOTLOAD_S32    Eep_Ram_s.EngECU_s.SOTLOAD_s32


/* ********************************************************************************************************************
 * Blockname: FCACTKHEP
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    fcactkh_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_FCACTKHEP_t;

/* structure of block in Ram */
typedef struct{
  uint8    fcactkh_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_FCACTKHEPRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    fcactkh_u8;
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_FCACTKHEP_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_FCACTKHEP_BLOCK_LENGTH_NOT_USE_IN_API	1

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_FCACTKHEP 20,0,4
#define EEP_FCACTKHEP_FCACTKH_U8	20,0,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_FCACTKHEP Eep_Ram_s.FCACTKHEP_s
#define EEP_DA_FCACTKHEP_FCACTKH_U8    Eep_Ram_s.FCACTKHEP_s.fcactkh_u8


/* ********************************************************************************************************************
 * Blockname: QSCACTREEP
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  sint32   qscactre_s32;
} Eep_QSCACTREEP_t;

/* structure of block in Ram */
typedef struct{
  sint32   qscactre_s32;
} Eep_QSCACTREEPRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  sint32   qscactre_s32;
   uint16 ContentHash_u16;
} Eep_FIR_QSCACTREEP_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_QSCACTREEP_BLOCK_LENGTH_NOT_USE_IN_API	4

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_QSCACTREEP 21,0,4
#define EEP_QSCACTREEP_QSCACTRE_S32	21,0,4


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_QSCACTREEP Eep_Ram_s.QSCACTREEP_s
#define EEP_DA_QSCACTREEP_QSCACTRE_S32    Eep_Ram_s.QSCACTREEP_s.qscactre_s32


/* ********************************************************************************************************************
 * Blockname: GlbDa_Block
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  sint32   GlbDa_lTotDst_s32;
} Eep_GlbDa_Block_t;

/* structure of block in Ram */
typedef struct{
  sint32   GlbDa_lTotDst_s32;
  uint32  Eep_CheckSum_u32;
} Eep_GlbDa_BlockRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  sint32   GlbDa_lTotDst_s32;
   uint16 ContentHash_u16;
} Eep_FIR_GlbDa_Block_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_GLBDA_BLOCK_BLOCK_LENGTH_NOT_USE_IN_API	4

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_GLBDA_BLOCK 22,0,4
#define EEP_GLBDA_BLOCK_GLBDA_LTOTDST_S32	22,0,4


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_GLBDA_BLOCK Eep_Ram_s.GlbDa_Block_s
#define EEP_DA_GLBDA_BLOCK_GLBDA_LTOTDST_S32    Eep_Ram_s.GlbDa_Block_s.GlbDa_lTotDst_s32


/* ********************************************************************************************************************
 * Blockname: SLmpCtl_Oil
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  sint32   lvlSumOilShrtTAvrg_s32;
  sint16   lMlgMin_s16;
  sint16   lMlgMax_s16;
  sint16   lvlOilDyn_s16;
  sint16   lvlOilLimUp_mm_s16;
  sint16   sumFacQl_s16;
  sint16   lvlweightmax_s16;
  sint16   lvlmaxcycl_s16;
  sint16   lvlweightmin_s16;
  sint16   lvlmincycl_s16;
  sint16   lMlg_s16;
  sint16   lMlgDyn_s16;
  uint8    stOilDyn_u8;
  uint8    Eep_GapByte0_u8;
  sint16   lvlStatOld_s16;
  uint8    Eep_FillByte_au8[2];
} Eep_SLmpCtl_Oil_t;

/* structure of block in Ram */
typedef struct{
  sint32   lvlSumOilShrtTAvrg_s32;
  sint16   lMlgMin_s16;
  sint16   lMlgMax_s16;
  sint16   lvlOilDyn_s16;
  sint16   lvlOilLimUp_mm_s16;
  sint16   sumFacQl_s16;
  sint16   lvlweightmax_s16;
  sint16   lvlmaxcycl_s16;
  sint16   lvlweightmin_s16;
  sint16   lvlmincycl_s16;
  sint16   lMlg_s16;
  sint16   lMlgDyn_s16;
  uint8    stOilDyn_u8;
  uint8    Eep_GapByte0_u8;
  sint16   lvlStatOld_s16;
  uint8    Eep_FillByte_au8[2];
} Eep_SLmpCtl_OilRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  sint32   lvlSumOilShrtTAvrg_s32;
  sint16   lMlgMin_s16;
  sint16   lMlgMax_s16;
  sint16   lvlOilDyn_s16;
  sint16   lvlOilLimUp_mm_s16;
  sint16   sumFacQl_s16;
  sint16   lvlweightmax_s16;
  sint16   lvlmaxcycl_s16;
  sint16   lvlweightmin_s16;
  sint16   lvlmincycl_s16;
  sint16   lMlg_s16;
  sint16   lMlgDyn_s16;
  uint8    stOilDyn_u8;
  uint8    Eep_GapByte0_u8;
  sint16   lvlStatOld_s16;
  uint8    Eep_FillByte_au8[2];
   uint16 ContentHash_u16;
} Eep_FIR_SLmpCtl_Oil_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_SLMPCTL_OIL_BLOCK_LENGTH_NOT_USE_IN_API	30

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_SLMPCTL_OIL 23,0,32
#define EEP_SLMPCTL_OIL_LVLSUMOILSHRTTAVRG_S32	23,0,4
#define EEP_SLMPCTL_OIL_LMLGMIN_S16	23,4,2
#define EEP_SLMPCTL_OIL_LMLGMAX_S16	23,6,2
#define EEP_SLMPCTL_OIL_LVLOILDYN_S16	23,8,2
#define EEP_SLMPCTL_OIL_LVLOILLIMUP_MM_S16	23,10,2
#define EEP_SLMPCTL_OIL_SUMFACQL_S16	23,12,2
#define EEP_SLMPCTL_OIL_LVLWEIGHTMAX_S16	23,14,2
#define EEP_SLMPCTL_OIL_LVLMAXCYCL_S16	23,16,2
#define EEP_SLMPCTL_OIL_LVLWEIGHTMIN_S16	23,18,2
#define EEP_SLMPCTL_OIL_LVLMINCYCL_S16	23,20,2
#define EEP_SLMPCTL_OIL_LMLG_S16	23,22,2
#define EEP_SLMPCTL_OIL_LMLGDYN_S16	23,24,2
#define EEP_SLMPCTL_OIL_STOILDYN_U8	23,26,1
#define EEP_SLMPCTL_OIL_LVLSTATOLD_S16	23,28,2


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_SLMPCTL_OIL Eep_Ram_s.SLmpCtl_Oil_s
#define EEP_DA_SLMPCTL_OIL_LVLSUMOILSHRTTAVRG_S32    Eep_Ram_s.SLmpCtl_Oil_s.lvlSumOilShrtTAvrg_s32
#define EEP_DA_SLMPCTL_OIL_LMLGMIN_S16    Eep_Ram_s.SLmpCtl_Oil_s.lMlgMin_s16
#define EEP_DA_SLMPCTL_OIL_LMLGMAX_S16    Eep_Ram_s.SLmpCtl_Oil_s.lMlgMax_s16
#define EEP_DA_SLMPCTL_OIL_LVLOILDYN_S16    Eep_Ram_s.SLmpCtl_Oil_s.lvlOilDyn_s16
#define EEP_DA_SLMPCTL_OIL_LVLOILLIMUP_MM_S16    Eep_Ram_s.SLmpCtl_Oil_s.lvlOilLimUp_mm_s16
#define EEP_DA_SLMPCTL_OIL_SUMFACQL_S16    Eep_Ram_s.SLmpCtl_Oil_s.sumFacQl_s16
#define EEP_DA_SLMPCTL_OIL_LVLWEIGHTMAX_S16    Eep_Ram_s.SLmpCtl_Oil_s.lvlweightmax_s16
#define EEP_DA_SLMPCTL_OIL_LVLMAXCYCL_S16    Eep_Ram_s.SLmpCtl_Oil_s.lvlmaxcycl_s16
#define EEP_DA_SLMPCTL_OIL_LVLWEIGHTMIN_S16    Eep_Ram_s.SLmpCtl_Oil_s.lvlweightmin_s16
#define EEP_DA_SLMPCTL_OIL_LVLMINCYCL_S16    Eep_Ram_s.SLmpCtl_Oil_s.lvlmincycl_s16
#define EEP_DA_SLMPCTL_OIL_LMLG_S16    Eep_Ram_s.SLmpCtl_Oil_s.lMlg_s16
#define EEP_DA_SLMPCTL_OIL_LMLGDYN_S16    Eep_Ram_s.SLmpCtl_Oil_s.lMlgDyn_s16
#define EEP_DA_SLMPCTL_OIL_STOILDYN_U8    Eep_Ram_s.SLmpCtl_Oil_s.stOilDyn_u8
#define EEP_DA_SLMPCTL_OIL_LVLSTATOLD_S16    Eep_Ram_s.SLmpCtl_Oil_s.lvlStatOld_s16


/* ********************************************************************************************************************
 * Blockname: SLmpCtl_OilStatic
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  sint16   lvlStat_s16;
  sint16   lvlOilStatFlt_s16;
  uint8    stOilStatic_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_SLmpCtl_OilStatic_t;

/* structure of block in Ram */
typedef struct{
  sint16   lvlStat_s16;
  sint16   lvlOilStatFlt_s16;
  uint8    stOilStatic_u8;
  uint8    Eep_FillByte_au8[3];
} Eep_SLmpCtl_OilStaticRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  sint16   lvlStat_s16;
  sint16   lvlOilStatFlt_s16;
  uint8    stOilStatic_u8;
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_SLmpCtl_OilStatic_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_SLMPCTL_OILSTATIC_BLOCK_LENGTH_NOT_USE_IN_API	5

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_SLMPCTL_OILSTATIC 24,0,8
#define EEP_SLMPCTL_OILSTATIC_LVLSTAT_S16	24,0,2
#define EEP_SLMPCTL_OILSTATIC_LVLOILSTATFLT_S16	24,2,2
#define EEP_SLMPCTL_OILSTATIC_STOILSTATIC_U8	24,4,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_SLMPCTL_OILSTATIC Eep_Ram_s.SLmpCtl_OilStatic_s
#define EEP_DA_SLMPCTL_OILSTATIC_LVLSTAT_S16    Eep_Ram_s.SLmpCtl_OilStatic_s.lvlStat_s16
#define EEP_DA_SLMPCTL_OILSTATIC_LVLOILSTATFLT_S16    Eep_Ram_s.SLmpCtl_OilStatic_s.lvlOilStatFlt_s16
#define EEP_DA_SLMPCTL_OILSTATIC_STOILSTATIC_U8    Eep_Ram_s.SLmpCtl_OilStatic_s.stOilStatic_u8


/* ********************************************************************************************************************
 * Blockname: ThrVlv_OffsLrn
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint16   uElStopClsdSens1Frst_u16;
  uint16   uElStopClsdSens1_u16;
  uint16   uElStopClsdSens2Frst_u16;
  uint16   uElStopClsdSens2_u16;
  uint16   uLimpAirPosnSens1Frst_u16;
  uint16   uLimpAirPosnSens1_u16;
  uint16   uLimpAirPosnSens2Frst_u16;
  uint16   uLimpAirPosnSens2_u16;
  uint16   stOffsLrnFlg_u16;
  uint8    Eep_FillByte_au8[2];
} Eep_ThrVlv_OffsLrn_t;

/* structure of block in Ram */
typedef struct{
  uint16   uElStopClsdSens1Frst_u16;
  uint16   uElStopClsdSens1_u16;
  uint16   uElStopClsdSens2Frst_u16;
  uint16   uElStopClsdSens2_u16;
  uint16   uLimpAirPosnSens1Frst_u16;
  uint16   uLimpAirPosnSens1_u16;
  uint16   uLimpAirPosnSens2Frst_u16;
  uint16   uLimpAirPosnSens2_u16;
  uint16   stOffsLrnFlg_u16;
  uint8    Eep_FillByte_au8[2];
  uint32  Eep_CheckSum_u32;
} Eep_ThrVlv_OffsLrnRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint16   uElStopClsdSens1Frst_u16;
  uint16   uElStopClsdSens1_u16;
  uint16   uElStopClsdSens2Frst_u16;
  uint16   uElStopClsdSens2_u16;
  uint16   uLimpAirPosnSens1Frst_u16;
  uint16   uLimpAirPosnSens1_u16;
  uint16   uLimpAirPosnSens2Frst_u16;
  uint16   uLimpAirPosnSens2_u16;
  uint16   stOffsLrnFlg_u16;
  uint8    Eep_FillByte_au8[2];
   uint16 ContentHash_u16;
} Eep_FIR_ThrVlv_OffsLrn_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_THRVLV_OFFSLRN_BLOCK_LENGTH_NOT_USE_IN_API	18

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_THRVLV_OFFSLRN 25,0,20
#define EEP_THRVLV_OFFSLRN_UELSTOPCLSDSENS1FRST_U16	25,0,2
#define EEP_THRVLV_OFFSLRN_UELSTOPCLSDSENS1_U16	25,2,2
#define EEP_THRVLV_OFFSLRN_UELSTOPCLSDSENS2FRST_U16	25,4,2
#define EEP_THRVLV_OFFSLRN_UELSTOPCLSDSENS2_U16	25,6,2
#define EEP_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS1FRST_U16	25,8,2
#define EEP_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS1_U16	25,10,2
#define EEP_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS2FRST_U16	25,12,2
#define EEP_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS2_U16	25,14,2
#define EEP_THRVLV_OFFSLRN_STOFFSLRNFLG_U16	25,16,2


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_THRVLV_OFFSLRN Eep_Ram_s.ThrVlv_OffsLrn_s
#define EEP_DA_THRVLV_OFFSLRN_UELSTOPCLSDSENS1FRST_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uElStopClsdSens1Frst_u16
#define EEP_DA_THRVLV_OFFSLRN_UELSTOPCLSDSENS1_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uElStopClsdSens1_u16
#define EEP_DA_THRVLV_OFFSLRN_UELSTOPCLSDSENS2FRST_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uElStopClsdSens2Frst_u16
#define EEP_DA_THRVLV_OFFSLRN_UELSTOPCLSDSENS2_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uElStopClsdSens2_u16
#define EEP_DA_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS1FRST_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uLimpAirPosnSens1Frst_u16
#define EEP_DA_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS1_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uLimpAirPosnSens1_u16
#define EEP_DA_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS2FRST_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uLimpAirPosnSens2Frst_u16
#define EEP_DA_THRVLV_OFFSLRN_ULIMPAIRPOSNSENS2_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.uLimpAirPosnSens2_u16
#define EEP_DA_THRVLV_OFFSLRN_STOFFSLRNFLG_U16    Eep_Ram_s.ThrVlv_OffsLrn_s.stOffsLrnFlg_u16


/* ********************************************************************************************************************
 * Blockname: TrbCh_OffsLrn
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint16   uElStopClsdSens1Frst_u16;
  uint16   uElStopClsdSens1_u16;
  uint16   uElStopClsdSens1Min_u16;
  uint16   uElStopClsdSens1Max_u16;
  uint16   stOffsLrnFlg_u16;
  uint8    Eep_FillByte_au8[2];
} Eep_TrbCh_OffsLrn_t;

/* structure of block in Ram */
typedef struct{
  uint16   uElStopClsdSens1Frst_u16;
  uint16   uElStopClsdSens1_u16;
  uint16   uElStopClsdSens1Min_u16;
  uint16   uElStopClsdSens1Max_u16;
  uint16   stOffsLrnFlg_u16;
  uint8    Eep_FillByte_au8[2];
  uint32  Eep_CheckSum_u32;
} Eep_TrbCh_OffsLrnRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint16   uElStopClsdSens1Frst_u16;
  uint16   uElStopClsdSens1_u16;
  uint16   uElStopClsdSens1Min_u16;
  uint16   uElStopClsdSens1Max_u16;
  uint16   stOffsLrnFlg_u16;
  uint8    Eep_FillByte_au8[2];
   uint16 ContentHash_u16;
} Eep_FIR_TrbCh_OffsLrn_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_TRBCH_OFFSLRN_BLOCK_LENGTH_NOT_USE_IN_API	10

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_TRBCH_OFFSLRN 26,0,12
#define EEP_TRBCH_OFFSLRN_UELSTOPCLSDSENS1FRST_U16	26,0,2
#define EEP_TRBCH_OFFSLRN_UELSTOPCLSDSENS1_U16	26,2,2
#define EEP_TRBCH_OFFSLRN_UELSTOPCLSDSENS1MIN_U16	26,4,2
#define EEP_TRBCH_OFFSLRN_UELSTOPCLSDSENS1MAX_U16	26,6,2
#define EEP_TRBCH_OFFSLRN_STOFFSLRNFLG_U16	26,8,2


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_TRBCH_OFFSLRN Eep_Ram_s.TrbCh_OffsLrn_s
#define EEP_DA_TRBCH_OFFSLRN_UELSTOPCLSDSENS1FRST_U16    Eep_Ram_s.TrbCh_OffsLrn_s.uElStopClsdSens1Frst_u16
#define EEP_DA_TRBCH_OFFSLRN_UELSTOPCLSDSENS1_U16    Eep_Ram_s.TrbCh_OffsLrn_s.uElStopClsdSens1_u16
#define EEP_DA_TRBCH_OFFSLRN_UELSTOPCLSDSENS1MIN_U16    Eep_Ram_s.TrbCh_OffsLrn_s.uElStopClsdSens1Min_u16
#define EEP_DA_TRBCH_OFFSLRN_UELSTOPCLSDSENS1MAX_U16    Eep_Ram_s.TrbCh_OffsLrn_s.uElStopClsdSens1Max_u16
#define EEP_DA_TRBCH_OFFSLRN_STOFFSLRNFLG_U16    Eep_Ram_s.TrbCh_OffsLrn_s.stOffsLrnFlg_u16


/* ********************************************************************************************************************
 * Blockname: SSwtSDat
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    VarDat_0_b8;
  uint8    Eep_FillByte_au8[3];
} Eep_SSwtSDat_t;

/* structure of block in Ram */
typedef struct{
  uint8    VarDat_0_b8;
  uint8    Eep_FillByte_au8[3];
  uint32  Eep_CheckSum_u32;
} Eep_SSwtSDatRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    VarDat_0_b8;
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_SSwtSDat_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_SSWTSDAT_BLOCK_LENGTH_NOT_USE_IN_API	1

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_SSWTSDAT 27,0,4
#define EEP_SSWTSDAT_VARDAT_0_B8	27,0,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_SSWTSDAT Eep_Ram_s.SSwtSDat_s
#define EEP_DA_SSWTSDAT_VARDAT_0_B8    Eep_Ram_s.SSwtSDat_s.VarDat_0_b8


/* ********************************************************************************************************************
 * Blockname: SupplyMem
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    SupplyRam_au8[13];
  uint8    Eep_FillByte_au8[3];
} Eep_SupplyMem_t;

/* structure of block in Ram */
/* block is not in RAM! */

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    SupplyRam_au8[13];
  uint8    Eep_FillByte_au8[3];
   uint16 ContentHash_u16;
} Eep_FIR_SupplyMem_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_SUPPLYMEM_BLOCK_LENGTH_NOT_USE_IN_API	13

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_SUPPLYMEM 28,0,16
#define EEP_SUPPLYMEM_SUPPLYRAM_AU8	28,0,13
#define EEP_SUPPLYMEM_SUPPLYRAM_A_0_U8    28,0,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_1_U8    28,1,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_2_U8    28,2,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_3_U8    28,3,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_4_U8    28,4,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_5_U8    28,5,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_6_U8    28,6,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_7_U8    28,7,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_8_U8    28,8,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_9_U8    28,9,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_10_U8    28,10,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_11_U8    28,11,1
#define EEP_SUPPLYMEM_SUPPLYRAM_A_12_U8    28,12,1


/* Defines, generated to be used as fast Eep-RAM access */
/* block is not in RAM! */

/* ********************************************************************************************************************
 * Blockname: AvsNoPostDrive
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  sint16   COME1_ADAP_VAL_s16;
  sint16   COME2_ADAP_VAL_s16;
  uint8    DummyElement_au8[36];
} Eep_AvsNoPostDrive_t;

/* structure of block in Ram */
typedef struct{
  sint16   COME1_ADAP_VAL_s16;
  sint16   COME2_ADAP_VAL_s16;
  uint8    DummyElement_au8[36];
} Eep_AvsNoPostDriveRam_t;

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  sint16   COME1_ADAP_VAL_s16;
  sint16   COME2_ADAP_VAL_s16;
  uint8    DummyElement_au8[36];
   uint16 ContentHash_u16;
} Eep_FIR_AvsNoPostDrive_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_AVSNOPOSTDRIVE_BLOCK_LENGTH_NOT_USE_IN_API	40

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_AVSNOPOSTDRIVE 29,0,40
#define EEP_AVSNOPOSTDRIVE_COME1_ADAP_VAL_S16	29,0,2
#define EEP_AVSNOPOSTDRIVE_COME2_ADAP_VAL_S16	29,2,2
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_AU8	29,4,36
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_0_U8    29,4,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_1_U8    29,5,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_2_U8    29,6,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_3_U8    29,7,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_4_U8    29,8,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_5_U8    29,9,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_6_U8    29,10,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_7_U8    29,11,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_8_U8    29,12,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_9_U8    29,13,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_10_U8    29,14,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_11_U8    29,15,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_12_U8    29,16,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_13_U8    29,17,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_14_U8    29,18,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_15_U8    29,19,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_16_U8    29,20,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_17_U8    29,21,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_18_U8    29,22,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_19_U8    29,23,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_20_U8    29,24,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_21_U8    29,25,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_22_U8    29,26,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_23_U8    29,27,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_24_U8    29,28,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_25_U8    29,29,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_26_U8    29,30,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_27_U8    29,31,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_28_U8    29,32,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_29_U8    29,33,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_30_U8    29,34,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_31_U8    29,35,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_32_U8    29,36,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_33_U8    29,37,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_34_U8    29,38,1
#define EEP_AVSNOPOSTDRIVE_DUMMYELEMENT_A_35_U8    29,39,1


/* Defines, generated to be used as fast Eep-RAM access */
#define EEP_DA_AVSNOPOSTDRIVE Eep_Ram_s.AvsNoPostDrive_s
#define EEP_DA_AVSNOPOSTDRIVE_COME1_ADAP_VAL_S16    Eep_Ram_s.AvsNoPostDrive_s.COME1_ADAP_VAL_s16
#define EEP_DA_AVSNOPOSTDRIVE_COME2_ADAP_VAL_S16    Eep_Ram_s.AvsNoPostDrive_s.COME2_ADAP_VAL_s16
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_AU8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_0_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[0]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_1_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[1]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_2_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[2]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_3_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[3]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_4_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[4]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_5_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[5]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_6_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[6]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_7_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[7]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_8_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[8]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_9_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[9]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_10_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[10]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_11_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[11]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_12_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[12]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_13_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[13]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_14_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[14]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_15_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[15]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_16_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[16]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_17_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[17]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_18_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[18]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_19_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[19]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_20_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[20]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_21_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[21]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_22_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[22]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_23_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[23]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_24_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[24]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_25_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[25]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_26_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[26]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_27_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[27]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_28_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[28]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_29_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[29]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_30_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[30]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_31_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[31]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_32_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[32]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_33_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[33]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_34_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[34]
#define EEP_DA_AVSNOPOSTDRIVE_DUMMYELEMENT_A_35_U8    Eep_Ram_s.AvsNoPostDrive_s.DummyElement_au8[35]


/* ********************************************************************************************************************
 * Blockname: DFES_Clear
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  eep_uint64   ChkSumPrgEvt_u64;
  uint16   LstVisibleClsMsk_u16;
  uint16   LstVisibleStMsk_u16;
  uint8    LstClrOrdEEPDltCnt_u8;
  uint8    stClearDTCOriginMskOrder_u8;
  uint8    Eep_FillByte_au8[2];
} Eep_DFES_Clear_t;

/* structure of block in Ram */
/* block is not in RAM! */

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  eep_uint64   ChkSumPrgEvt_u64;
  uint16   LstVisibleClsMsk_u16;
  uint16   LstVisibleStMsk_u16;
  uint8    LstClrOrdEEPDltCnt_u8;
  uint8    stClearDTCOriginMskOrder_u8;
  uint8    Eep_FillByte_au8[2];
   uint16 ContentHash_u16;
} Eep_FIR_DFES_Clear_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_DFES_CLEAR_BLOCK_LENGTH_NOT_USE_IN_API	14

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_DFES_CLEAR 30,0,16
#define EEP_DFES_CLEAR_CHKSUMPRGEVT_U64	30,0,8
#define EEP_DFES_CLEAR_LSTVISIBLECLSMSK_U16	30,8,2
#define EEP_DFES_CLEAR_LSTVISIBLESTMSK_U16	30,10,2
#define EEP_DFES_CLEAR_LSTCLRORDEEPDLTCNT_U8	30,12,1
#define EEP_DFES_CLEAR_STCLEARDTCORIGINMSKORDER_U8	30,13,1


/* Defines, generated to be used as fast Eep-RAM access */
/* block is not in RAM! */

/* ********************************************************************************************************************
 * Blockname: Envram
 ******************************************************************************************************************* */

/* structure of block in FLASH */
typedef struct{
  uint8    Envram_Array_u8_au8[10240];
} Eep_Envram_t;

/* structure of block in Ram */
/* block is not in RAM! */

/* structure of block in Flash for firstinitialization and replacement values */
typedef struct{
  uint8    Envram_Array_u8_au8[10240];
   uint16 ContentHash_u16;
} Eep_FIR_Envram_t;

/* Defines, generated to be used in function calls (Eep_Write, Eep_Read,...) */

/* Block length (including gap bytes, without fill bytes), dont use this macro in any Eep interface function and not for creation any data buffer for eep access */
#define EEP_ENVRAM_BLOCK_LENGTH_NOT_USE_IN_API	

/* Access-makros to be used as parameter for Eep-Interface functions */
#define EEP_ENVRAM 31,0,10240


/* Defines, generated to be used as fast Eep-RAM access */
/* block is not in RAM! */


/* *********************************************************************************************************************
 * Definition for EEPRAM
 ******************************************************************************************************************** */
typedef struct
{
  Eep_AirbgRam_t Airbg_s;
  Eep_APPRam_t APP_s;
  Eep_UStbyDiaRam_t UStbyDia_s;
  Eep_BGFETH_FLDEVRam_t BGFETH_FLDEV_s;
  Eep_BRKDDRam_t BRKDD_s;
  Eep_BRKVDRam_t BRKVD_s;
  Eep_CLTHAUTOSTRTRam_t CLTHAUTOSTRT_s;
  Eep_CrCDataRam_t CrCData_s;
  Eep_FactoryDataRam_t FactoryData_s;
  Eep_CBData2Ram_t CBData2_s;
  Eep_I15031Ram_t I15031_s;
  Eep_Diag_DataRam_t Diag_Data_s;
  Eep_DynTst_DiaRam_t DynTst_Dia_s;
  Eep_Veh_SwtRam_t Veh_Swt_s;
  Eep_DRVPRGSWTRam_t DRVPRGSWT_s;
  Eep_RunInRam_t RunIn_s;
  Eep_EngECURam_t EngECU_s;
  Eep_FCACTKHEPRam_t FCACTKHEP_s;
  Eep_QSCACTREEPRam_t QSCACTREEP_s;
  Eep_GlbDa_BlockRam_t GlbDa_Block_s;
  Eep_SLmpCtl_OilRam_t SLmpCtl_Oil_s;
  Eep_SLmpCtl_OilStaticRam_t SLmpCtl_OilStatic_s;
  Eep_ThrVlv_OffsLrnRam_t ThrVlv_OffsLrn_s;
  Eep_TrbCh_OffsLrnRam_t TrbCh_OffsLrn_s;
  Eep_SSwtSDatRam_t SSwtSDat_s;
  Eep_AvsNoPostDriveRam_t AvsNoPostDrive_s;
} Eep_Ram_t;

/* *********************************************************************************************************************
 * Definition for Firstinitialization-List
 ******************************************************************************************************************** */
typedef struct
{
  Eep_Airbg_t Airbg_s;
  Eep_UStbyDia_t UStbyDia_s;
  Eep_BRKDD_t BRKDD_s;
  Eep_CLTHAUTOSTRT_t CLTHAUTOSTRT_s;
  Eep_CoVeh_t CoVeh_s;
  Eep_EnvramState_t EnvramState_s;
  Eep_CBData2_t CBData2_s;
  Eep_I15031_t I15031_s;
  Eep_Diag_Data_t Diag_Data_s;
  Eep_DRVPRGSWT_t DRVPRGSWT_s;
  Eep_RunIn_t RunIn_s;
  Eep_EngECU_t EngECU_s;
  Eep_FCACTKHEP_t FCACTKHEP_s;
  Eep_QSCACTREEP_t QSCACTREEP_s;
  Eep_GlbDa_Block_t GlbDa_Block_s;
  Eep_SLmpCtl_Oil_t SLmpCtl_Oil_s;
  Eep_SLmpCtl_OilStatic_t SLmpCtl_OilStatic_s;
  Eep_SSwtSDat_t SSwtSDat_s;
  Eep_SupplyMem_t SupplyMem_s;
  Eep_AvsNoPostDrive_t AvsNoPostDrive_s;
  Eep_DFES_Clear_t DFES_Clear_s;
} Eep_FirstInitList_t;

/* *********************************************************************************************************************
 * Definition for Replacementvalue-List
 ******************************************************************************************************************** */
typedef struct
{
  Eep_Airbg_t Airbg_s;
  Eep_UStbyDia_t UStbyDia_s;
  Eep_BRKDD_t BRKDD_s;
  Eep_BRKVD_t BRKVD_s;
  Eep_CLTHAUTOSTRT_t CLTHAUTOSTRT_s;
  Eep_CoVeh_t CoVeh_s;
  Eep_EnvramState_t EnvramState_s;
  Eep_CBData2_t CBData2_s;
  Eep_I15031_t I15031_s;
  Eep_Diag_Data_t Diag_Data_s;
  Eep_DynTst_Dia_t DynTst_Dia_s;
  Eep_DRVPRGSWT_t DRVPRGSWT_s;
  Eep_RunIn_t RunIn_s;
  Eep_FCACTKHEP_t FCACTKHEP_s;
  Eep_QSCACTREEP_t QSCACTREEP_s;
  Eep_GlbDa_Block_t GlbDa_Block_s;
  Eep_SLmpCtl_Oil_t SLmpCtl_Oil_s;
  Eep_SLmpCtl_OilStatic_t SLmpCtl_OilStatic_s;
  Eep_ThrVlv_OffsLrn_t ThrVlv_OffsLrn_s;
  Eep_TrbCh_OffsLrn_t TrbCh_OffsLrn_s;
  Eep_SupplyMem_t SupplyMem_s;
  Eep_AvsNoPostDrive_t AvsNoPostDrive_s;
  Eep_DFES_Clear_t DFES_Clear_s;
} Eep_ReplaceList_t;

#define EEP_SIZE_BIGGEST_BLOCK  188       /* size of biggest block in byte (Envram is not considered) */
#define EEP_NUM_MX17_BLOCKS     32     /* total number of Mx17 Eep-Driver blocks */
#define EEP_ENVRAM_BLK_IDX      31      /* blockindex of the Envram */
extern boolean Avs_EepInitValue_AvsNoPostDrive(void);
extern boolean rba_EepAdaptDGS_EnvRamCB(void);


#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    extern Eep_Ram_t Eep_Ram_s;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

/* *********************************************************************************************************************
 * Extern declarations
 ******************************************************************************************************************** */

/* Extern declaration for diagnosis callback */
/* Diagnosis callback not used */

#endif /* RBA_EEPADAPTDGS_CFG_H */
