/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtFscInjS_Cfg_SchM.h"
#include "rba_IoExtFscInjS_Prv.h"

/*
 ***************************************************************************************************
 * This is part of our interface for selecting the PBS config set. It is used by EcuM
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"
const rba_IoExtFscInjS_ConfigType rba_IoExtFscInjS_ConfigSet_4Cyl = rba_IoExtFscInjS_ConfigSet_4Cyl_en;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Array definitions
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static const rba_IoExtFscInjS_xUsedChannelInfo_tst rba_IoExtFscInjS_xUsedChannelInfo_ConfigSet_4Cyl_cast [RBA_IOEXTFSCINJS_NUM_USED_CHANNELS_CONFIGSET_4CYL] =
{
    {
       0x0c03, /* uint16 startRegMask_u16 */
       0,      /* uint8  idxDev_u8       */
       1       /* uint8  idxCh_u8        */
    }
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static const rba_IoExtFscInjS_xInjectorInfo_tst rba_IoExtFscInjS_xInjectorInfo_ConfigSet_4Cyl_cast [RBA_IOEXTFSCINJS_NUM_INJECTORS_CONFIGSET_4CYL] =
{
    {
       0,  /* uint16 idxStartRegBitPos_u16 */
       0,  /* uint8  idxUsedCh_u8          */
       0,  /* uint8  idxBank_u8            */
       0   /* uint8  idxRelNum_u8          */
    },
    {
       1,  /* uint16 idxStartRegBitPos_u16 */
       0,  /* uint8  idxUsedCh_u8          */
       0,  /* uint8  idxBank_u8            */
       1   /* uint8  idxRelNum_u8          */
    },
    {
       10, /* uint16 idxStartRegBitPos_u16 */
       0,  /* uint8  idxUsedCh_u8          */
       1,  /* uint8  idxBank_u8            */
       0   /* uint8  idxRelNum_u8          */
    },
    {
       11, /* uint16 idxStartRegBitPos_u16 */
       0,  /* uint8  idxUsedCh_u8          */
       1,  /* uint8  idxBank_u8            */
       1   /* uint8  idxRelNum_u8          */
    }
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static const rba_IoExtFscInjS_xBankInfo_tst rba_IoExtFscInjS_xBankInfo_ConfigSet_4Cyl_cast [RBA_IOEXTFSCINJS_NUM_BANKS_CONFIGSET_4CYL] =
{
    {
       RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ0_CH1,                 /* uint16                     xAdrStatusReg_u16         */
       RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ0_CH1,                   /* uint16                     xAdrCtrlReg_u16           */
       29,                                                          /* uint16                     xRelAdrDiagData_u16       */
       29,                                                          /* uint16                     xRelAdrDiagStatus_u16     */
       24,                                                          /* uint16                     xRelAdrDSetSel_u16        */
       28,                                                          /* uint16                     xRelAdrTiCounter_u16      */
       0,                                                           /* uint8                      idxDev_u8                 */
       1,                                                           /* uint8                      idxCh_u8                  */
       0,                                                           /* uint8                      idxSeq_u8                 */
       0,                                                           /* uint8                      idxDRamInstInfo_u8        */
       0,                                                           /* uint8                      idxFirstSig_u8            */
       1,                                                           /* uint8                      idxLastSig_u8             */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETBANKPARA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetBankPara_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETBANKPARA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetBankPara_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG,   /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetStReg_en     */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETCTRLREG,     /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetCrReg_en     */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetDiagData_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetDiagData_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER    /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetTiCounter_en */
    },
    {
       RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ1_CH1,                 /* uint16                     xAdrStatusReg_u16         */
       RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ1_CH1,                   /* uint16                     xAdrCtrlReg_u16           */
       38,                                                          /* uint16                     xRelAdrDiagData_u16       */
       38,                                                          /* uint16                     xRelAdrDiagStatus_u16     */
       33,                                                          /* uint16                     xRelAdrDSetSel_u16        */
       37,                                                          /* uint16                     xRelAdrTiCounter_u16      */
       0,                                                           /* uint8                      idxDev_u8                 */
       1,                                                           /* uint8                      idxCh_u8                  */
       1,                                                           /* uint8                      idxSeq_u8                 */
       0,                                                           /* uint8                      idxDRamInstInfo_u8        */
       2,                                                           /* uint8                      idxFirstSig_u8            */
       3,                                                           /* uint8                      idxLastSig_u8             */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETBANKPARA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetBankPara_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETBANKPARA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetBankPara_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG,   /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetStReg_en     */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETCTRLREG,     /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetCrReg_en     */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetDiagData_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA,    /* rba_IoExtFscSrv_MethodId_t idxSpiMethSetDiagData_en  */
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER    /* rba_IoExtFscSrv_MethodId_t idxSpiMethGetTiCounter_en */
    }
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_16
#include "rba_IoExtFscInjS_MemMap.h"
static const uint16 rba_IoExtFscInjS_xInitDRamInst0_ConfigSet_4Cyl_cau16 [47] =
{
    0x704f,    /* 0:0x00 : DSet0_BCURH_BCURL         Boost phase current limits for 2 point governor                        */
    0x0d97,    /* 0:0x01 : DSet0_BLNGTH_EOC          Duration of boost phase                                                */
    0x6446,    /* 0:0x02 : DSet0_HCURH_HCURL         Hold phase current limits for 2 point governor                         */
    0x0002,    /* 0:0x03 : DSet0_NOFBCYCL            Number of boost cycles, or 0 if the boost phase is time controlled     */
    0x5648,    /* 0:0x04 : DSet0_PCURH_PCURL         Pull phase current limits for 2 point governor                         */
    0x0dff,    /* 0:0x05 : DSet0_PLNGTH_EOC          Duration of pull phase                                                 */
    0x6a5c,    /* 0:0x06 : DSet1_BCURH_BCURL         Boost phase current limits for 2 point governor                        */
    0x0b3f,    /* 0:0x07 : DSet1_BLNGTH_EOC          Duration of boost phase                                                */
    0x5537,    /* 0:0x08 : DSet1_HCURH_HCURL         Hold phase current limits for 2 point governor                         */
    0x0001,    /* 0:0x09 : DSet1_NOFBCYCL            Number of boost cycles, or 0 if the boost phase is time controlled     */
    0x4f42,    /* 0:0x0a : DSet1_PCURH_PCURL         Pull phase current limits for 2 point governor                         */
    0x0ba7,    /* 0:0x0b : DSet1_PLNGTH_EOC          Duration of pull phase                                                 */
    0x7756,    /* 0:0x0c : DSet2_BCURH_BCURL         Boost phase current limits for 2 point governor                        */
    0x0fef,    /* 0:0x0d : DSet2_BLNGTH_EOC          Duration of boost phase                                                */
    0x7255,    /* 0:0x0e : DSet2_HCURH_HCURL         Hold phase current limits for 2 point governor                         */
    0x0003,    /* 0:0x0f : DSet2_NOFBCYCL            Number of boost cycles, or 0 if the boost phase is time controlled     */
    0x5c4f,    /* 0:0x10 : DSet2_PCURH_PCURL         Pull phase current limits for 2 point governor                         */
    0x1057,    /* 0:0x11 : DSet2_PLNGTH_EOC          Duration of pull phase                                                 */
    0x7756,    /* 0:0x12 : DSet3_BCURH_BCURL         Boost phase current limits for 2 point governor                        */
    0x0fef,    /* 0:0x13 : DSet3_BLNGTH_EOC          Duration of boost phase                                                */
    0x7255,    /* 0:0x14 : DSet3_HCURH_HCURL         Hold phase current limits for 2 point governor                         */
    0x0003,    /* 0:0x15 : DSet3_NOFBCYCL            Number of boost cycles, or 0 if the boost phase is time controlled     */
    0x5c4f,    /* 0:0x16 : DSet3_PCURH_PCURL         Pull phase current limits for 2 point governor                         */
    0x1057,    /* 0:0x17 : DSet3_PLNGTH_EOC          Duration of pull phase                                                 */
    0x0000,    /* 0:0x18 : Seq0_DSetSel              Seq0 DataSet select                                                    */
    0x0000,    /* 0:0x19 : Seq0_ctAct                Seq0 Actuation counter                                                 */
    0x0000,    /* 0:0x1a : Seq0_ctDiagInt            Seq0 Diagnostic int counter                                            */
    0x0000,    /* 0:0x1b : Seq0_ctTst                Seq0 Test actuation counter                                            */
    0x0000,    /* 0:0x1c : Seq0_tiAct                Seq0 Sum of injection duration TiCounter                               */
    0x0000,    /* 0:0x1d : Seq0Diag_Status           Seq0 Diag Status word                                                  */
    0x0000,    /* 0:0x1e : Seq0Diag_TestResult1      Seq0 Diag Timstamp 1                                                   */
    0x0000,    /* 0:0x1f : Seq0Diag_TestResult2      Seq0 Diag Timstamp 2                                                   */
    0x0000,    /* 0:0x20 : Seq0Diag_TestResult3      Seq0 Diag Timstamp 3                                                   */
    0x0000,    /* 0:0x21 : Seq1_DSetSel              Seq1 DataSet select                                                    */
    0x0000,    /* 0:0x22 : Seq1_ctAct                Seq1 Actuation counter                                                 */
    0x0000,    /* 0:0x23 : Seq1_ctDiagInt            Seq1 Diagnostic int counter                                            */
    0x0000,    /* 0:0x24 : Seq1_ctTst                Seq1 Test actuation counter                                            */
    0x0000,    /* 0:0x25 : Seq1_tiAct                Seq1 Sum of injection duration TiCounter                               */
    0x0000,    /* 0:0x26 : Seq1Diag_Status           Seq1 Diag Status word                                                  */
    0x0000,    /* 0:0x27 : Seq1Diag_TestResult1      Seq1 Diag Timstamp 1                                                   */
    0x0000,    /* 0:0x28 : Seq1Diag_TestResult2      Seq1 Diag Timstamp 2                                                   */
    0x0000,    /* 0:0x29 : Seq1Diag_TestResult3      Seq1 Diag Timstamp 3                                                   */
    0x0013,    /* 0:0x2a : FD1ACTMEASDLY_EOC         [Calculated] EOC value for FD1ACTMEASDLY                               */
    0x002b,    /* 0:0x2b : FD1MEASDLY_EOC            [Calculated] EOC value for FD1MEASDLY                                  */
    0x0025,    /* 0:0x2c : FD1MEASLSOFF_EOC          [Calculated] EOC value for FD1MEASLSOFF                                */
    0x0000,    /* 0:0x2d : FD1SKIP                   Skip fast decay one phase                                              */
    0x05c9     /* 0:0x2e : FD2LNGTH_EOC              [Calculated] EOC value for FD2LNGTH                                    */
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_8
#include "rba_IoExtFscInjS_MemMap.h"
static const uint8 rba_IoExtFscInjS_xParaVarAddrDRamInst0_ConfigSet_4Cyl_cau8 [RBA_IOEXTFSCINJS_NUM_PARA_VAR_CONFIGSET_4CYL] =
{
    42,   /* FD1ACTMEASDLY_EOC    */
    43,   /* FD1MEASDLY_EOC       */
    44,   /* FD1MEASLSOFF_EOC     */
    45,   /* FD1SKIP              */
    46    /* FD2LNGTH_EOC         */
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_8
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_8
#include "rba_IoExtFscInjS_MemMap.h"
static const uint8 rba_IoExtFscInjS_xParaVarGrpAddrDRamInst0_ConfigSet_4Cyl_cau8 [RBA_IOEXTFSCINJS_NUM_PARA_VARGRP_CONFIGSET_4CYL] =
{
    0,    /* DSet0                */
    6,    /* DSet1                */
    12,   /* DSet2                */
    18    /* DSet3                */
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_8
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static const rba_IoExtFscInjS_xDRamInstInfo_tst rba_IoExtFscInjS_xDRamInstInfo_ConfigSet_4Cyl_cast [RBA_IOEXTFSCINJS_NUM_DRAMINSTS_CONFIGSET_4CYL] =
{
    /* DRAM Instance 0 on DEV0CH1 using SEQ0 */ 
    {
       rba_IoExtFscInjS_xInitDRamInst0_ConfigSet_4Cyl_cau16,                  /* xDramInstInitContent_pcau16 */ 
       rba_IoExtFscInjS_xParaVarAddrDRamInst0_ConfigSet_4Cyl_cau8,            /* xParaVarAddr_pcau8          */ 
       rba_IoExtFscInjS_xParaVarGrpAddrDRamInst0_ConfigSet_4Cyl_cau8,         /* xParaVarGrpAddr_pcau8       */ 
       RBA_IOEXTFSCSRV_DRAMBASE_InjS_DEV0CH1_4Cyl,                            /* xDRamInstBaseAddr_u16       */ 
       0,                                                                     /* idxDRamInstInitBufStart_u16 */ 
       47,                                                                    /* xDramInstSize_u16           */ 
       0,                                                                     /* idxDev_u8                   */ 
       1,                                                                     /* idxCh_u8                    */ 
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0,    /* idxSpiMethGlobSetDSet_en    */ 
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0,    /* idxSpiMethGlobGetDSet_en    */ 
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0,    /* idxSpiMethGlobSetPara_en    */ 
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0,    /* idxSpiMethGlobGetPara_en    */ 
       RBA_IOEXTFSCSRV_METHODID_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0            /* idxSpiMethInit_en           */ 
    }
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_32
#include "rba_IoExtFscInjS_MemMap.h"
static const sint32 rba_IoExtFscInjS_xParaConst_ConfigSet_4Cyl_cas32 [RBA_IOEXTFSCINJS_NUM_PARA_CONST_CONFIGSET_4CYL] =
{
    4,    /* ACTDLYHSBS_EOC       */
    0x03, /* ALLINJ_BANK0         */
    0x0c, /* ALLINJ_BANK1         */
    0,    /* BANK_INJ0            */
    0,    /* BANK_INJ1            */
    1,    /* BANK_INJ2            */
    1,    /* BANK_INJ3            */
    1,    /* DACTDLYHSLS_EOC      */
    0,    /* DEV_NUM_INJ0         */
    0,    /* DEV_NUM_INJ1         */
    0,    /* DEV_NUM_INJ2         */
    0,    /* DEV_NUM_INJ3         */
    167,  /* FD1ACTMEASDLY_TOLR   */
    167,  /* FD1MEASDLY_TOLR      */
    167,  /* FD1MEASLSOFF_TOLR    */
    167,  /* FD2LNGTH_TOLR        */
    2000, /* FD2LSOFF             */
    75,   /* IBOOSTMAX_TOLR       */
    75,   /* IBOOSTMIN_TOLR       */
    33,   /* IHOLDMAX_TOLR        */
    33,   /* IHOLDMIN_TOLR        */
    75,   /* IPULLMAX_TOLR        */
    75,   /* IPULLMIN_TOLR        */
    167,  /* MEASLNGTH_TOLR       */
    7000, /* MEASSMPL             */
    20,   /* PRETIM               */
    833,  /* PRSMPL1              */
    6833, /* PRSMPL2              */
    167,  /* TIBOOST_TOLR         */
    167   /* TIPULL_TOLR          */
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_32
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_32
#include "rba_IoExtFscInjS_MemMap.h"
static const rba_IoExtFscInjS_ParaCbk_tpfct rba_IoExtFscInjS_xParaCbk_ConfigSet_4Cyl_catpfct [RBA_IOEXTFSCINJS_NUM_PARA_CBK_CONFIGSET_4CYL] =
{
     NULL_PTR                                          /* parameter w/o cbk    */
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_32
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static const rba_IoExtFscInjS_ParaInfo_tst rba_IoExtFscInjS_xParaInfo_ConfigSet_4Cyl_cast [RBA_IOEXTFSCINJS_NUM_PARA_CONFIGSET_4CYL] =
{
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_INVALID,           /* xType_en                 [0] INVALID */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VARGRP_INTF_DSET,  /* xType_en                   [1] DSet0 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VARGRP_INTF_DSET,  /* xType_en                   [2] DSet1 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        1,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VARGRP_INTF_DSET,  /* xType_en                   [3] DSet2 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        2,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VARGRP_INTF_DSET,  /* xType_en                   [4] DSet3 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        3,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR,      /* xType_en       [5] FD1ACTMEASDLY_EOC */
        RBA_IOEXTFSCINJS_UNIT_NS,                     /* xUnit_en                             */
        5,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR,      /* xType_en          [6] FD1MEASDLY_EOC */
        RBA_IOEXTFSCINJS_UNIT_NS,                     /* xUnit_en                             */
        11,                                           /* xRTOffset_s16                        */
        1,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR,      /* xType_en        [7] FD1MEASLSOFF_EOC */
        RBA_IOEXTFSCINJS_UNIT_NS,                     /* xUnit_en                             */
        5,                                            /* xRTOffset_s16                        */
        2,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR,      /* xType_en                 [8] FD1SKIP */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        3,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR,      /* xType_en            [9] FD2LNGTH_EOC */
        RBA_IOEXTFSCINJS_UNIT_NS,                     /* xUnit_en                             */
        19,                                           /* xRTOffset_s16                        */
        4,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_VAR,    /* xType_en         [10] ACTDLYHSBS_EOC */
        RBA_IOEXTFSCINJS_UNIT_NS,                     /* xUnit_en                             */
        2,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en           [11] ALLINJ_BANK0 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        1,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en           [12] ALLINJ_BANK1 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        2,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en              [13] BANK_INJ0 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        3,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en              [14] BANK_INJ1 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        4,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en              [15] BANK_INJ2 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        5,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en              [16] BANK_INJ3 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        6,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_VAR,    /* xType_en        [17] DACTDLYHSLS_EOC */
        RBA_IOEXTFSCINJS_UNIT_NS,                     /* xUnit_en                             */
        5,                                            /* xRTOffset_s16                        */
        7,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en           [18] DEV_NUM_INJ0 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        8,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en           [19] DEV_NUM_INJ1 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        9,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en           [20] DEV_NUM_INJ2 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        10,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en           [21] DEV_NUM_INJ3 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        11,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en     [22] FD1ACTMEASDLY_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        12,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en        [23] FD1MEASDLY_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        13,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en      [24] FD1MEASLSOFF_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        14,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en          [25] FD2LNGTH_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        15,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en               [26] FD2LSOFF */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        16,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en         [27] IBOOSTMAX_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        17,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en         [28] IBOOSTMIN_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        18,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en          [29] IHOLDMAX_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        19,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en          [30] IHOLDMIN_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        20,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en          [31] IPULLMAX_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        21,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en          [32] IPULLMIN_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        22,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en         [33] MEASLNGTH_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        23,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en               [34] MEASSMPL */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        24,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en                 [35] PRETIM */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        25,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en                [36] PRSMPL1 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        26,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en                [37] PRSMPL2 */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        27,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en           [38] TIBOOST_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        28,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG, /* xType_en            [39] TIPULL_TOLR */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        29,                                           /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_ACT,      /* xType_en                    [40] ACT */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_OTHER,             /* xType_en               [41] DIAG_ACT */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_OTHER,             /* xType_en                [42] DSETSEL */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    },
    {
        RBA_IOEXTFSCINJS_PARA_TYPE_OTHER,             /* xType_en              [43] TICOUNTER */
        RBA_IOEXTFSCINJS_UNIT_NONE,                   /* xUnit_en                             */
        0,                                            /* xRTOffset_s16                        */
        0,                                            /* xValueIdx_u8                         */
        0                                             /* xCallbackIdx_u8                      */
    }
};

#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CONST_32
#include "rba_IoExtFscInjS_MemMap.h"
#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_32
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Array mapping
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
 static const rba_IoExtFscInjS_xConfigArray_tst rba_IoExtFscInjS_xConfigArray_cast [RBA_IOEXTFSCINJS_MAX_CONFIGSET_INJS] = 
{
    { /* _ConfigSet_4Cyl */
        rba_IoExtFscInjS_xBankInfo_ConfigSet_4Cyl_cast,              /* rba_IoExtFscInjS_xBankInfo_cast */
        rba_IoExtFscInjS_xDRamInstInfo_ConfigSet_4Cyl_cast,          /* rba_IoExtFscInjS_xDRamInstInfo_cast */
        rba_IoExtFscInjS_xInjectorInfo_ConfigSet_4Cyl_cast,          /* rba_IoExtFscInjS_xInjectorInfo_cast */
        rba_IoExtFscInjS_xParaCbk_ConfigSet_4Cyl_catpfct,            /* rba_IoExtFscInjS_xParaCbk_catpfct */
        rba_IoExtFscInjS_xParaConst_ConfigSet_4Cyl_cas32,            /* rba_IoExtFscInjS_xParaConst_cas32 */
        rba_IoExtFscInjS_xParaInfo_ConfigSet_4Cyl_cast,              /* rba_IoExtFscInjS_xParaInfo_cast */
        rba_IoExtFscInjS_xUsedChannelInfo_ConfigSet_4Cyl_cast        /* rba_IoExtFscInjS_xUsedChannelInfo_cast */
    } 
};
#define RBA_IOEXTFSCINJS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Array pointer init function
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
void rba_IoExtFscInjS_InitArrays (const uint8 xCfg_u8)
{
    if ( xCfg_u8 < RBA_IOEXTFSCINJS_MAX_CONFIGSET_INJS )
    {
        rba_IoExtFscInjS_xBankInfo_cast = 
        rba_IoExtFscInjS_xConfigArray_cast[xCfg_u8].rba_IoExtFscInjS_xBankInfo_cast;
        rba_IoExtFscInjS_xDRamInstInfo_cast = 
        rba_IoExtFscInjS_xConfigArray_cast[xCfg_u8].rba_IoExtFscInjS_xDRamInstInfo_cast;
        rba_IoExtFscInjS_xInjectorInfo_cast = 
        rba_IoExtFscInjS_xConfigArray_cast[xCfg_u8].rba_IoExtFscInjS_xInjectorInfo_cast;
        rba_IoExtFscInjS_xParaCbk_catpfct = 
        rba_IoExtFscInjS_xConfigArray_cast[xCfg_u8].rba_IoExtFscInjS_xParaCbk_catpfct;
        rba_IoExtFscInjS_xParaConst_cas32 = 
        rba_IoExtFscInjS_xConfigArray_cast[xCfg_u8].rba_IoExtFscInjS_xParaConst_cas32;
        rba_IoExtFscInjS_xParaInfo_cast = 
        rba_IoExtFscInjS_xConfigArray_cast[xCfg_u8].rba_IoExtFscInjS_xParaInfo_cast;
        rba_IoExtFscInjS_xUsedChannelInfo_cast = 
        rba_IoExtFscInjS_xConfigArray_cast[xCfg_u8].rba_IoExtFscInjS_xUsedChannelInfo_cast;
    }
}
#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

