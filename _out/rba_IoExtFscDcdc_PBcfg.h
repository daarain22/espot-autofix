/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 </RBHead>*/

#ifndef RBA_IOEXTFSCDCDC_PBCFG_H
#define RBA_IOEXTFSCDCDC_PBCFG_H

/* ------------------------------------------------------------------------------------------------------------------ */
/*  General defines                                                                                                   */
/* ------------------------------------------------------------------------------------------------------------------ */
#define RBA_IOEXTFSCDCDC_ACTIVE                                      
#define RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT                        STD_ON
#define RBA_IOEXTFSCDCDC_CFG_VERSION_INFO_API                        STD_ON


#ifdef RBA_IOEXTFSCDCDC_ACTIVE

/* ------------------------------------------------------------------------------------------------------------------ */
/*  Global stuff                                                                                                      */
/* ------------------------------------------------------------------------------------------------------------------ */
#define RBA_IOEXTFSCDCDC_DUMMY                                       0
#define RBA_IOEXTFSCDCDC_DIAG                                        0
#define RBA_IOEXTFSCDCDC_CERR                                        1
#define RBA_IOEXTFSCDCDC_NUM_PB                                      1u
#define RBA_IOEXTFSCDCDC_ALL_NUM_UNIT                                1
#define RBA_IOEXTFSCDCDC_C0_NUM_UNIT                                 1

#define RBA_IOEXTFSCDCDC_C0_D0_GAIN                                  12530
#define RBA_IOEXTFSCDCDC_C0_D0_SHUNT                                 10
#define RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMACT                          0
#define RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMDEACT                        0

#define RBA_IOEXTFSCDCDC_NUM_PARAMETER_INIT_MAX                      5
#define RBA_IOEXTFSCDCDC_NUM_PARAMETER_VAR_MAX                       8
#define RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX                       29
#define RBA_IOEXTFSCDCDC_LD0_NUM_METHOD_INIT                         5
#define RBA_IOEXTFSCDCDC_LD0_NUM_SIGNAL                              29

#define rba_IoExtFscDcdc_Config                                      rba_IoExtFscDcdc_ConfigSet_4Cyl

/* ------------------------------------------------------------------------------------------------------------------ */
/* METHOD Buffer adresses                                                                                             */
/* ------------------------------------------------------------------------------------------------------------------ */
#define RBA_IOEXTFSCDCDC_C0_D0_ACT_ADR_OFFS                          RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ1_CH2
#define RBA_IOEXTFSCDCDC_C0_D0_CHRGCURR_ADR_OFFS                     RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_CHRGCURR_DEV0CH2_4Cyl
#define RBA_IOEXTFSCDCDC_C0_D0_DIAG_ADR_OFFS                         RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ1_CH2
#define RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMACT_ADR_OFFS                 RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_PWMCHRGTMACT_DEV0CH2_4Cyl
#define RBA_IOEXTFSCDCDC_C0_D0_PWMCHRGTMDEACT_ADR_OFFS               RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_PWMCHRGTMDEACT_DEV0CH2_4Cyl
#define RBA_IOEXTFSCDCDC_C0_D0_SETPNTVOLT_ADR_OFFS                   RBA_IOEXTFSCSRV_DRAMWORD_ADDR_DCDC_SETPNTVOLT_DEV0CH2_4Cyl

#define  RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_32
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Configuration set identifiers                                                                                      */
/* ------------------------------------------------------------------------------------------------------------------ */
extern CONST(rba_IoExtFscDcdc_ConfigType, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_ConfigSet_4Cyl;

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_32
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Postbuild configuration sets                                                                                       */
/* ------------------------------------------------------------------------------------------------------------------ */
extern CONST(rba_IoExtFscDcdc_Pb_tst, RBA_IOEXTFSCDCDC_CONST)  rba_IoExtFscDcdc_Pb_cast[RBA_IOEXTFSCDCDC_NUM_PB];

/* ------------------------------------------------------------------------------------------------------------------ */
/* Signal information unit/device                                                                                     */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Logical unit 0 used for C0_D0 */
extern CONST(rba_IoExtFscDcdc_Signal_tst, RBA_IOEXTFSCDCDC_CONST)  rba_IoExtFscDcdc_LD0_Signal_cast[RBA_IOEXTFSCDCDC_LD0_NUM_SIGNAL];

/* ------------------------------------------------------------------------------------------------------------------ */
/* Units (assignment to configuration sets)                                                                           */
/* ------------------------------------------------------------------------------------------------------------------ */
extern CONSTP2CONST(rba_IoExtFscDcdc_UnitC_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_C0_Unit_capst[RBA_IOEXTFSCDCDC_C0_NUM_UNIT];

/* ------------------------------------------------------------------------------------------------------------------ */
/* Unit specific information and methods                                                                              */
/* ------------------------------------------------------------------------------------------------------------------ */
extern CONST(rba_IoExtFscDcdc_UnitC_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_C0_D0_Unit_cst;

extern CONST(uint16, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_C0_D0_UnitAdrOffs_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_VAR_MAX];

extern CONST(rba_IoExtFscDcdc_UnitMethod_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_D0_UnitMethod_cst;

extern CONST(rba_IoExtFscDcdc_InitMethod_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_D0_MethodIdInit_ca[RBA_IOEXTFSCDCDC_NUM_PARAMETER_INIT_MAX];


/* ------------------------------------------------------------------------------------------------------------------ */
/* Function pointer tables for invalid signal, variable signal, constant signal and logical configuration             */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Function pointer table for invalid signal                                                                          */
extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblNOK_st;
/* Function pointer table for variable signal                                                                         */
extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblVar_st;
/* Function pointer table for constant signal                                                                         */
extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblConst_st;
/* Function pointer table for diagnosis / error interface                                                             */
extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_xFctPtrTblDiag_st;
/* Function pointer table for logical configuration 0 and variable signal                                             */
extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblVar_st;
/* Function pointer table for logical configuration 0 and constant signal                                             */
extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblConst_st;
/* Function pointer table for logical configuration 0 and diagnosis signal                                            */
extern CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblDiag_st;

/* ------------------------------------------------------------------------------------------------------------------ */
/* Parameter pointer tables for logical devices and logical configuration                                             */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Logical parameter pointer table 0 used for C0_D0 */
extern CONSTP2CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LD0_xParaFctPtrTbl_cacpst[RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX];
/* Logical parameter pointer table 1 used for LC0 */
extern CONSTP2CONST(rba_IoExtFscDcdc_xFctPtrTbl_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LD1_xParaFctPtrTbl_cacpst[RBA_IOEXTFSCDCDC_NUM_PARAMETER_ALL_MAX];

/* ------------------------------------------------------------------------------------------------------------------ */
/* Device pointer tables for assignment of logical devices to logical configuration                                   */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Logical device pointer table 0 used for C0 */
extern CONSTP2VAR(rba_IoExtFscDcdc_xParaFctPtrTbl_tcpcst, AUTOMATIC, RBA_IOEXTFSCDCDC_CONST) rba_IoExtFscDcdc_LC0_xFctPtrTblCfg_cacpa[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT + 1];


#define  RBA_IOEXTFSCDCDC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Pointer to selected postbuild configuration                                                                        */
/* ------------------------------------------------------------------------------------------------------------------ */
extern P2CONST(rba_IoExtFscDcdc_Pb_tst, AUTOMATIC, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_Pb_pcst;

#define  RBA_IOEXTFSCDCDC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Device specific working buffer                                                                                     */
/* ------------------------------------------------------------------------------------------------------------------ */
extern VAR(rba_IoExtFscDcdc_Unit_tst, RBA_IOEXTFSCDCDC_VAR)  rba_IoExtFscDcdc_Unit_ast[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT];

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Functions used for simultaneous access to all devices                                                              */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Simultaneous access function for GetDiagCerr used for LC0 / C0 */
extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_GetDiagCerr(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(uint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDiagInfo_cpu32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
);

/* Simultaneous access function for GetVarFunc used for LC0 / C0 */
extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_GetVarFunc(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
);

/* Simultaneous access function for GetVarVal used for LC0 / C0 */
extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_GetVarVal(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xDest_cps32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
);

/* Simultaneous access function for IniVarVal used for LC0 / C0 */
extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_IniVarVal(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xValue_s32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
);

/* Simultaneous access function for SetVarFunc used for LC0 / C0 */
extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_LC0_SetVarFunc(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xValue_s32,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
);


#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Callback wrapper for each device                                                                                   */
/* ------------------------------------------------------------------------------------------------------------------ */
/* Callback wrapper (PWMCHRGTMACT) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_PWMCHRGTMACT_IniProc_CallbackWrapper(
    void
);

/* Callback wrapper (PWMCHRGTMDEACT) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_PWMCHRGTMDEACT_IniProc_CallbackWrapper(
    void
);

/* Callback wrapper (SETPNTVOLT) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_SETPNTVOLT_IniProc_CallbackWrapper(
    void
);

/* Callback wrapper (ACT) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_ACT_IniProc_CallbackWrapper(
    void
);

/* Callback wrapper (CHRGCURR) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_CHRGCURR_IniProc_CallbackWrapper(
    void
);

/* Callback wrapper (DiagProc) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_DiagProc_CallbackWrapper(
    void
);

/* Callback wrapper (GetVarFunc) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_GetVarFunc_CallbackWrapper(
    void
);

/* Callback wrapper (GetVarFuncAll) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_GetVarFuncAll_CallbackWrapper(
    void
);

/* Callback wrapper (SetVarFunc) for device 0 */
extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_D0_SetVarFunc_CallbackWrapper(
    void
);

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Interfaces                                                                                                         */
/* ------------------------------------------------------------------------------------------------------------------ */
#define rba_IoExtFscDcdc_InitVar(parameter, xValue_s32)       RBA_IOEXTFSCDCDC_INIVAR_##parameter(xValue_s32)
#define rba_IoExtFscDcdc_SetVar(parameter, xValue_s32)        RBA_IOEXTFSCDCDC_SETVAR_##parameter(xValue_s32)
#define rba_IoExtFscDcdc_GetVar(parameter, dest_ps32)         RBA_IOEXTFSCDCDC_GETVAR_##parameter(dest_ps32)
#define rba_IoExtFscDcdc_GetDiag(parameter, dest_pu32)        RBA_IOEXTFSCDCDC_GETDIAG_##parameter(dest_pu32)
#define rba_IoExtFscDcdc_GetConfig(parameter, dest_ps32)      RBA_IOEXTFSCDCDC_GETCONFIG_##parameter(dest_ps32)

/* Parameter indicies for access to signal and function pointer tables                                                */
#define RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX                  0u
#define RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX                1u
#define RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX                    2u
#define RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX                           3u
#define RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURR_IDX                      4u
#define RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX                   5u
#define RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX                          6u
#define RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX                   7u
#define RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX                     8u
#define RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX                9u
#define RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX                  10u
#define RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX                    11u
#define RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX                   12u
#define RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX                       13u
#define RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX                     14u
#define RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX                    15u
#define RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX                 16u
#define RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX                    17u
#define RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX                   18u
#define RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX                        19u
#define RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX                 20u
#define RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX                     21u
#define RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX                        22u
#define RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX           23u
#define RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX               24u
#define RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX                 25u
#define RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_TOLR_IDX              26u
#define RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_TOLR_IDX               27u
#define RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_TOLR_IDX              28u


/* ------------------------------------------------------------------------------------------------------------------ */
/* OLD style redefines                                                                                                */
/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: PWMCHRGTMACT - PWM On period, used for PWM mode of regulation during booster phase */
#define RBA_IOEXTFSCDCDC_INIVAR_PWMCHRGTMACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWMCHRGTMACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWMCHRGTMACT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: PWMCHRGTMDEACT - PWM Off period, used for PWM mode of regulation during booster phase */
#define RBA_IOEXTFSCDCDC_INIVAR_PWMCHRGTMDEACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWMCHRGTMDEACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWMCHRGTMDEACT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: SETPNTVOLT - setpoint voltage for DCDC operations */
#define RBA_IOEXTFSCDCDC_INIVAR_SETPNTVOLT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SETPNTVOLT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SETPNTVOLT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: ACT - bit-coded status information of the DCDC converter, 0 means off, 1 means on (Bit 0: DCDC 0 ; Bit 1: DCDC 1 */
#define RBA_IOEXTFSCDCDC_INIVAR_ACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ACT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: CHRGCURRMIN - minimal charge current for DCDC coil */
#define RBA_IOEXTFSCDCDC_INIVAR_CHRGCURRMIN(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_CHRGCURRMIN(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_CHRGCURRMIN(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: CHRGCURRMAX - maximal charge current for DCDC coil */
#define RBA_IOEXTFSCDCDC_INIVAR_CHRGCURRMAX(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_CHRGCURRMAX(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_CHRGCURRMAX(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SLEWRLSON - Driver slew-rate LSx switch ON (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SLEWRLSON(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SLEWRLSON(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SLEWRLSON(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SOFTSLEWRLSOFF - Driver slew-rate LSx switch OFF value for soft start in async_vds modes (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SOFTSLEWRLSOFF(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SOFTSLEWRLSOFF(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SOFTSLEWRLSOFF(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: PWRUPTIMEMAX - Power up max time, if DCDC is not active within this time then the error bit is set */
#define RBA_IOEXTFSCDCDC_INIVAR_PWRUPTIMEMAX(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWRUPTIMEMAX(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWRUPTIMEMAX(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SLEWRLSOFF - Driver slew-rate LSx switch OFF (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SLEWRLSOFF(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SLEWRLSOFF(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SLEWRLSOFF(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SWITCHDELAY - Delay time for switching of async mode on / current thresholds (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_SWITCHDELAY(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SWITCHDELAY(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SWITCHDELAY(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BMFTYPE - Boost voltage measurement filter type (reset/decrease) */
#define RBA_IOEXTFSCDCDC_INIVAR_BMFTYPE(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BMFTYPE(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BMFTYPE(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: DRVENCTRL - Drive Enable behaviour of DCDC convert (dependent/independent) */
#define RBA_IOEXTFSCDCDC_INIVAR_DRVENCTRL(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_DRVENCTRL(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_DRVENCTRL(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BSTCURMAX2 - Max current while double booster phase of injection */
#define RBA_IOEXTFSCDCDC_INIVAR_BSTCURMAX2(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BSTCURMAX2(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BSTCURMAX2(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SETPNTVOLTMAX - maximum allowed setpoint voltage for DCDC operations */
#define RBA_IOEXTFSCDCDC_INIVAR_SETPNTVOLTMAX(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SETPNTVOLTMAX(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SETPNTVOLTMAX(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BSTCURMAX1 - Max current while single booster phase of injection */
#define RBA_IOEXTFSCDCDC_INIVAR_BSTCURMAX1(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BSTCURMAX1(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BSTCURMAX1(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: DIAGBSTVOLT - Boost voltage diagnosis threshold (mV) */
#define RBA_IOEXTFSCDCDC_INIVAR_DIAGBSTVOLT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_DIAGBSTVOLT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_DIAGBSTVOLT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BMFTIM - Boost voltage measurement filter time in (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_BMFTIM(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BMFTIM(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BMFTIM(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SOFTSLEWRLSON - Driver slew-rate LSx switch ON value for soft start in async_vds modes (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SOFTSLEWRLSON(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SOFTSLEWRLSON(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SOFTSLEWRLSON(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: ASYNCMODE - Defines Dcdc control mode */
#define RBA_IOEXTFSCDCDC_INIVAR_ASYNCMODE(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ASYNCMODE(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ASYNCMODE(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: PWMACT - Information of the PWM activation for DCDC converter ( 1 = PWM mode for DCDC is Active; 0 not active) */
#define RBA_IOEXTFSCDCDC_INIVAR_PWMACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWMACT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWMACT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: ASYNCVDSDIAGTIMEOUT - Diagnosis timeout value used for async vds external mode (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_ASYNCVDSDIAGTIMEOUT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ASYNCVDSDIAGTIMEOUT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ASYNCVDSDIAGTIMEOUT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: ASYNCVDSTIMEOUT - Vds timeout value used for async vds mode (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_ASYNCVDSTIMEOUT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ASYNCVDSTIMEOUT(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ASYNCVDSTIMEOUT(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SOFTSLEWDELAY - Time which is waited after first switching of FET before normal slew-rate is reactivated (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_SOFTSLEWDELAY(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX]->xInit_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SOFTSLEWDELAY(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX]->xSet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SOFTSLEWDELAY(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* config: CHRGCURRMAX_TOLR - tolerance for maximum charge current */
#define RBA_IOEXTFSCDCDC_GETCONFIG_CHRGCURRMAX_TOLR(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_TOLR_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_TOLR_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* config: SETPNTVOLT_TOLR - tolerance for setpoint voltage */
#define RBA_IOEXTFSCDCDC_GETCONFIG_SETPNTVOLT_TOLR(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_TOLR_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_TOLR_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* config: CHRGCURRMIN_TOLR - tolerance for minimal charge current */
#define RBA_IOEXTFSCDCDC_GETCONFIG_CHRGCURRMIN_TOLR(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[1][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_TOLR_IDX]->xGet_pfct \
    (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_TOLR_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )


/* ------------------------------------------------------------------------------------------------------------------ */
/* DIAG */
#define RBA_IOEXTFSCDCDC_GETDIAG_DIAG(dest_pu32) \
        ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[2][RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX]->xDiag_pfct \
        (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_DIAG, (dest_pu32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )
#define RBA_IOEXTFSCDCDC_GETDIAG_CERR(dest_pu32) \
        ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[2][RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX]->xDiag_pfct \
        (RBA_IOEXTFSCDCDC_DUMMY, RBA_IOEXTFSCDCDC_CERR, (dest_pu32), RBA_IOEXTFSCDCDC_MODE_MULTI ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* NEW style redefines for unit 0                                                                                     */
/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: PWMCHRGTMACT_0 - PWM On period, used for PWM mode of regulation during booster phase */
#define RBA_IOEXTFSCDCDC_INIVAR_PWMCHRGTMACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWMCHRGTMACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWMCHRGTMACT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: PWMCHRGTMDEACT_0 - PWM Off period, used for PWM mode of regulation during booster phase */
#define RBA_IOEXTFSCDCDC_INIVAR_PWMCHRGTMDEACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWMCHRGTMDEACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWMCHRGTMDEACT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMCHRGTMDEACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: SETPNTVOLT_0 - setpoint voltage for DCDC operations */
#define RBA_IOEXTFSCDCDC_INIVAR_SETPNTVOLT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SETPNTVOLT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SETPNTVOLT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: ACT_0 - bit-coded status information of the DCDC converter, 0 means off, 1 means on (Bit 0: DCDC 0 ; Bit 1: DCDC 1 */
#define RBA_IOEXTFSCDCDC_INIVAR_ACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ACT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: CHRGCURRMIN_0 - minimal charge current for DCDC coil */
#define RBA_IOEXTFSCDCDC_INIVAR_CHRGCURRMIN_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_CHRGCURRMIN_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_CHRGCURRMIN_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* variable: CHRGCURRMAX_0 - maximal charge current for DCDC coil */
#define RBA_IOEXTFSCDCDC_INIVAR_CHRGCURRMAX_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_CHRGCURRMAX_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_CHRGCURRMAX_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SLEWRLSON_0 - Driver slew-rate LSx switch ON (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SLEWRLSON_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SLEWRLSON_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SLEWRLSON_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSON_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SOFTSLEWRLSOFF_0 - Driver slew-rate LSx switch OFF value for soft start in async_vds modes (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SOFTSLEWRLSOFF_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SOFTSLEWRLSOFF_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SOFTSLEWRLSOFF_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSOFF_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: PWRUPTIMEMAX_0 - Power up max time, if DCDC is not active within this time then the error bit is set */
#define RBA_IOEXTFSCDCDC_INIVAR_PWRUPTIMEMAX_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWRUPTIMEMAX_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWRUPTIMEMAX_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWRUPTIMEMAX_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SLEWRLSOFF_0 - Driver slew-rate LSx switch OFF (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SLEWRLSOFF_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SLEWRLSOFF_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SLEWRLSOFF_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SLEWRLSOFF_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SWITCHDELAY_0 - Delay time for switching of async mode on / current thresholds (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_SWITCHDELAY_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SWITCHDELAY_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SWITCHDELAY_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SWITCHDELAY_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BMFTYPE_0 - Boost voltage measurement filter type (reset/decrease) */
#define RBA_IOEXTFSCDCDC_INIVAR_BMFTYPE_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BMFTYPE_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BMFTYPE_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BMFTYPE_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: DRVENCTRL_0 - Drive Enable behaviour of DCDC convert (dependent/independent) */
#define RBA_IOEXTFSCDCDC_INIVAR_DRVENCTRL_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_DRVENCTRL_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_DRVENCTRL_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_DRVENCTRL_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BSTCURMAX2_0 - Max current while double booster phase of injection */
#define RBA_IOEXTFSCDCDC_INIVAR_BSTCURMAX2_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BSTCURMAX2_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BSTCURMAX2_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX2_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SETPNTVOLTMAX_0 - maximum allowed setpoint voltage for DCDC operations */
#define RBA_IOEXTFSCDCDC_INIVAR_SETPNTVOLTMAX_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SETPNTVOLTMAX_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SETPNTVOLTMAX_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLTMAX_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BSTCURMAX1_0 - Max current while single booster phase of injection */
#define RBA_IOEXTFSCDCDC_INIVAR_BSTCURMAX1_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BSTCURMAX1_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BSTCURMAX1_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BSTCURMAX1_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: DIAGBSTVOLT_0 - Boost voltage diagnosis threshold (mV) */
#define RBA_IOEXTFSCDCDC_INIVAR_DIAGBSTVOLT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_DIAGBSTVOLT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_DIAGBSTVOLT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_DIAGBSTVOLT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: BMFTIM_0 - Boost voltage measurement filter time in (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_BMFTIM_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_BMFTIM_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_BMFTIM_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_BMFTIM_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SOFTSLEWRLSON_0 - Driver slew-rate LSx switch ON value for soft start in async_vds modes (1500000,300000,50000,25000)V/ns */
#define RBA_IOEXTFSCDCDC_INIVAR_SOFTSLEWRLSON_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SOFTSLEWRLSON_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SOFTSLEWRLSON_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWRLSON_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: ASYNCMODE_0 - Defines Dcdc control mode */
#define RBA_IOEXTFSCDCDC_INIVAR_ASYNCMODE_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ASYNCMODE_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ASYNCMODE_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCMODE_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: PWMACT_0 - Information of the PWM activation for DCDC converter ( 1 = PWM mode for DCDC is Active; 0 not active) */
#define RBA_IOEXTFSCDCDC_INIVAR_PWMACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_PWMACT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_PWMACT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_PWMACT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: ASYNCVDSDIAGTIMEOUT_0 - Diagnosis timeout value used for async vds external mode (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_ASYNCVDSDIAGTIMEOUT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ASYNCVDSDIAGTIMEOUT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ASYNCVDSDIAGTIMEOUT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSDIAGTIMEOUT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: ASYNCVDSTIMEOUT_0 - Vds timeout value used for async vds mode (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_ASYNCVDSTIMEOUT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_ASYNCVDSTIMEOUT_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_ASYNCVDSTIMEOUT_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_ASYNCVDSTIMEOUT_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* constant: SOFTSLEWDELAY_0 - Time which is waited after first switching of FET before normal slew-rate is reactivated (ns) */
#define RBA_IOEXTFSCDCDC_INIVAR_SOFTSLEWDELAY_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX]->xInit_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_SETVAR_SOFTSLEWDELAY_0(xValue_s32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX]->xSet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX, (xValue_s32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETVAR_SOFTSLEWDELAY_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SOFTSLEWDELAY_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* config: CHRGCURRMAX_TOLR_0 - tolerance for maximum charge current */
#define RBA_IOEXTFSCDCDC_GETCONFIG_CHRGCURRMAX_TOLR_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_TOLR_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMAX_TOLR_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* config: SETPNTVOLT_TOLR_0 - tolerance for setpoint voltage */
#define RBA_IOEXTFSCDCDC_GETCONFIG_SETPNTVOLT_TOLR_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_TOLR_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_SETPNTVOLT_TOLR_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* config: CHRGCURRMIN_TOLR_0 - tolerance for minimal charge current */
#define RBA_IOEXTFSCDCDC_GETCONFIG_CHRGCURRMIN_TOLR_0(dest_ps32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_TOLR_IDX]->xGet_pfct \
    ( 0, RBA_IOEXTFSCDCDC_PARAMETER_CHRGCURRMIN_TOLR_IDX, (dest_ps32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )

/* ------------------------------------------------------------------------------------------------------------------ */
/* DIAG */#define RBA_IOEXTFSCDCDC_GETDIAG_DIAG_0(dest_pu32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX]->xDiag_pfct \
    ( 0, RBA_IOEXTFSCDCDC_DIAG, (dest_pu32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )
#define RBA_IOEXTFSCDCDC_GETDIAG_CERR_0(dest_pu32) \
    ( rba_IoExtFscDcdc_Pb_pcst->xPtrTable_cpcap[0][RBA_IOEXTFSCDCDC_PARAMETER_DIAG_IDX]->xDiag_pfct \
    ( 0, RBA_IOEXTFSCDCDC_CERR, (dest_pu32), RBA_IOEXTFSCDCDC_MODE_SINGLE ) )


/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

/* RBA_IOEXTFSCDCDC_PBCFG_H */
#endif
