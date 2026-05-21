/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

#ifndef RBA_IOEXTFSCINJS_H
#define RBA_IOEXTFSCINJS_H

/* Module IDs */
#define RBA_IOEXTFSCINJS_VENDOR_ID   (6)
#define RBA_IOEXTFSCINJS_MODULE_ID   (254)
#define RBA_IOEXTFSCINJS_INSTANCE_ID (193)

/* Autosar versions */
#define RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTFSCINJS_AR_RELEASE_REVISION_VERSION (2)

/* Software versions */
#define RBA_IOEXTFSCINJS_SW_MAJOR_VERSION (5)
#define RBA_IOEXTFSCINJS_SW_MINOR_VERSION (14)
#define RBA_IOEXTFSCINJS_SW_PATCH_VERSION (0)

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtFscSrv.h"
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* deviation from coding guidelines: rba_IoExtFscSrv.h included before rba_IoExtFscInjS_Types.h: */
/* rba_IoExtFscInjS_commonErrors_en used in rba_IoExtFscInjS_Types.h is defined in rba_IoExtFscSrv.h */
/* issue was discussed with author of coding guidelines, there are also other modules with this problem */
/* maybe coding guidelines will be changed -> for now, it is ok to do it this way */
#include "rba_IoExtFscInjS_Types.h"

#include "rba_IoExtFscInjS_Cfg.h"
#include "rba_IoExtFscInjS_PBcfg.h"

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE /* include rba_IoExtFscInjS_Cfg.h before! */

/*
 ***************************************************************************************************
 * Macros
 ***************************************************************************************************
 */

/* Service IDs */
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETVERSIONINFO          0x01
#define RBA_IOEXTFSCINJS_SERVICE_ID_INIT                    0x10
#define RBA_IOEXTFSCINJS_SERVICE_ID_PROCINIEND              0x11
#define RBA_IOEXTFSCINJS_SERVICE_ID_DIAGPROC                0x12
#define RBA_IOEXTFSCINJS_SERVICE_ID_MOINITCHECK             0x13
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETINJDIAG              0x21
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETCERR                 0x22
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETCONFIG               0x23
#define RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBALPARAMETER      0x30
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBALPARAMETER      0x31
#define RBA_IOEXTFSCINJS_SERVICE_ID_INITGLOBALPARAMETER     0x32
#define RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBALDATASET        0x33
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBALDATASET        0x34
#define RBA_IOEXTFSCINJS_SERVICE_ID_INITGLOBALDATASET       0x35
#define RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBDSETSEL          0x36
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBDSETSEL          0x37
#define RBA_IOEXTFSCINJS_SERVICE_ID_INITGLOBDSETSEL         0x38
#define RBA_IOEXTFSCINJS_SERVICE_ID_SETINJSACT              0x39
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETINJSACT              0x3A
#define RBA_IOEXTFSCINJS_SERVICE_ID_INITINJSACT             0x3B
#define RBA_IOEXTFSCINJS_SERVICE_ID_SETDIAGACT              0x3C
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETDIAGACT              0x3D
#define RBA_IOEXTFSCINJS_SERVICE_ID_INITDIAGACT             0x3E
#define RBA_IOEXTFSCINJS_SERVICE_ID_GETTICOUNTER            0x3F

/* Det IDs */
#define RBA_IOEXTFSCINJS_DET_ID_PROC_INI_MISSING            0x01
#define RBA_IOEXTFSCINJS_DET_ID_PBS_INIT_MISSING            0x02
#define RBA_IOEXTFSCINJS_DET_ID_INI_TIMING                  0x03
#define RBA_IOEXTFSCINJS_DET_ID_MODULE_DEACTIVATED          0x04
#define RBA_IOEXTFSCINJS_DET_ID_INIT_FAILED                 0x05
#define RBA_IOEXTFSCINJS_DET_ID_SYNC_TASK_TOO_EARLY         0x06
#define RBA_IOEXTFSCINJS_DET_ID_SPIINIT                     0x07
#define RBA_IOEXTFSCINJS_DET_ID_SPIREQ                      0x08
#define RBA_IOEXTFSCINJS_DET_ID_SPITX                       0x09
#define RBA_IOEXTFSCINJS_DET_ID_VALDIFF                     0x0A
#define RBA_IOEXTFSCINJS_DET_ID_TICOUNTOVR                  0x0B

/*
 ***************************************************************************************************
 * Extern declarations - public functions
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"
/* scheduled proceses */
extern void  rba_IoExtFscInjS_DiagProc(void);
#define RBA_IOEXTFSCINJS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/* Init proceses */
extern void rba_IoExtFscInjS_Init                           ( const rba_IoExtFscInjS_ConfigType * const xCfg_cpcen );
extern void rba_IoExtFscInjS_ProcIniEnd                     ( void );

/* Init check for monitoring */
extern Std_ReturnType rba_IoExtFscInjS_MoInitCheck          ( const rba_IoExtFscInjS_ConfigType* idxPB_cpcu8 );

/* Interface to the version information of this module or device */
extern void rba_IoExtFscInjS_GetVersionInfo                 ( Std_VersionInfoType * const versionInfo_cpst );

/* Interface methods */
extern Std_ReturnType rba_IoExtFscInjS_SetGlobalDataset     ( const uint8 idxParaDataset_cu8, const void * const xDSetPhys_cpcv );
extern Std_ReturnType rba_IoExtFscInjS_InitGlobalDataset    ( const uint8 idxParaDataset_cu8, const void * const xDSetPhys_cpcv );
extern Std_ReturnType rba_IoExtFscInjS_GetGlobalDataset     ( const uint8 idxParaDataset_cu8, void * const xDSetPhys_cpv );

extern Std_ReturnType rba_IoExtFscInjS_SetGlobalParameter   ( const uint8 idxParameter_cu8, const sint32 xPhysval_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_InitGlobalParameter  ( const uint8 idxParameter_cu8, const sint32 xPhysval_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_GetGlobalParameter   ( const uint8 idxParameter_cu8, sint32 * const xDest_cps32 );

extern Std_ReturnType rba_IoExtFscInjS_SetGlobDSetSel       ( const sint32 xDSetSelWord_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_InitGlobDSetSel      ( const sint32 xDSetSelWord_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_GetGlobDSetSel       ( sint32 * const xDest_cps32 );

extern Std_ReturnType rba_IoExtFscInjS_SetAct               ( const sint32 stAct_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_InitAct              ( const sint32 stAct_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_GetAct               ( sint32 * const xGetActPtr_ps32 );

extern Std_ReturnType rba_IoExtFscInjS_SetDiagAct           ( const sint32 stDiagAct_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_InitDiagAct          ( const sint32 stDiagAct_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_GetDiagAct           ( sint32 * const stDiagAct_ps32 );

extern Std_ReturnType rba_IoExtFscInjS_SetTiCounter         ( const sint32 xDest_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_InitTiCounter        ( const sint32 xDest_cs32 );
extern Std_ReturnType rba_IoExtFscInjS_GetTiCounter         ( sint32* const xDest_cps32 );

extern Std_ReturnType rba_IoExtFscInjS_GetInjDiag           ( const uint8 idxSignal_cu8, uint32 * const xDest_cpu32 );
extern Std_ReturnType rba_IoExtFscInjS_GetCErr              ( const uint8 idxDev_cu8, uint32 * const xDest_cpu32 );

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Global variables
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
extern rba_IoExtFscInjS_xDatasetHex_tst     rba_IoExtFscInjS_xComBufSetGlobDSet_st;
extern rba_IoExtFscInjS_xDatasetHex_tst     rba_IoExtFscInjS_xComBufGetGlobDSet_ast[RBA_IOEXTFSCINJS_MAX_DRAMINSTS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
extern uint16                               rba_IoExtFscInjS_xComBufSetGlobPara_u16;
extern uint16                               rba_IoExtFscInjS_xComBufGetTiCounter_u16;
extern uint16                               rba_IoExtFscInjS_xComBufGetGlobPara_au16[RBA_IOEXTFSCINJS_MAX_DRAMINSTS];
extern uint16                               rba_IoExtFscInjS_xComBufSetBankPara_au16[RBA_IOEXTFSCINJS_MAX_BANKS];
extern uint16                               rba_IoExtFscInjS_xComBufGetBankPara_au16[RBA_IOEXTFSCINJS_MAX_BANKS];
extern uint16                               rba_IoExtFscInjS_xComBufDRamInit_au16[RBA_IOEXTFSCINJS_MAX_DRAMINITWORDS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
extern rba_IoExtFscInjS_xDiagData_tst       rba_IoExtFscInjS_xComBufGetDiagData_st;
extern uint16                               rba_IoExtFscInjS_xComBufGetStatusReg_u16;
extern uint16                               rba_IoExtFscInjS_xComBufSetDiagData_u16;
extern uint16                               rba_IoExtFscInjS_xComBufSetCtrlReg_u16;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_8
#include "rba_IoExtFscInjS_MemMap.h"
extern uint8                                rba_IoExtFscInjS_nrCfgSet_u8;
#define RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_8
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */
#endif /* RBA_IOEXTFSCINJS_H */

/*! @} */
