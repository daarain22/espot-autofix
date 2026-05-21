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
 * \rba_comp rba_IoExtFscDosVlv
 *  @{
 */

#ifndef RBA_IOEXTFSCDOSVLV_H
#define RBA_IOEXTFSCDOSVLV_H

/* Module IDs */
#define RBA_IOEXTFSCDOSVLV_VENDOR_ID   (6)
#define RBA_IOEXTFSCDOSVLV_MODULE_ID   (254)
#define RBA_IOEXTFSCDOSVLV_INSTANCE_ID (191)

/* Autosar versions */
#define RBA_IOEXTFSCDOSVLV_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTFSCDOSVLV_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTFSCDOSVLV_AR_RELEASE_REVISION_VERSION (2)

/* Software versions */
#define RBA_IOEXTFSCDOSVLV_SW_MAJOR_VERSION (2)
#define RBA_IOEXTFSCDOSVLV_SW_MINOR_VERSION (4)
#define RBA_IOEXTFSCDOSVLV_SW_PATCH_VERSION (0)

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtFscSrv.h"
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* deviation from coding guidelines: rba_IoExtFscSrv.h included before rba_IoExtFscDosVlv_Types.h: */
/* rba_IoExtFscDosVlv_commonErrors_en used in rba_IoExtFscDosVlv_Types.h is defined in rba_IoExtFscSrv.h */
/* issue was discussed with author of coding guidelines, there are also other modules with this problem */
/* maybe coding guidelines will be changed -> for now, it is ok to do it this way */
#include "rba_IoExtFscDosVlv_Types.h"

#include "rba_IoExtFscDosVlv_Cfg.h"
#include "rba_IoExtFscDosVlv_PBcfg.h"

#ifdef RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE /* include rba_IoExtFscDosVlv_Cfg.h before! */

/*
 ***************************************************************************************************
 * Macros
 ***************************************************************************************************
 */

/* Service IDs */
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_GETVERSIONINFO    0x01
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_INIT              0x10
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_PROCINIEND        0x11
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_DIAGPROC          0x12
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_MOINITCHECK       0x13
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_GETDIAG           0x21
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_GETCERR           0x22
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_SETPARAMETER      0x30
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_GETPARAMETER      0x31
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_INITPARAMETER     0x32
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_SETDATASET        0x33
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_GETDATASET        0x34
#define RBA_IOEXTFSCDOSVLV_SERVICE_ID_INITDATASET       0x35

/* Det IDs */
#define RBA_IOEXTFSCDOSVLV_DET_ID_PROC_INI_MISSING      0x01
#define RBA_IOEXTFSCDOSVLV_DET_ID_PBS_INIT_MISSING      0x02
#define RBA_IOEXTFSCDOSVLV_DET_ID_INI_TIMING            0x03
#define RBA_IOEXTFSCDOSVLV_DET_ID_MODULE_DEACTIVATED    0x04
#define RBA_IOEXTFSCDOSVLV_DET_ID_INIT_FAILED           0x05
#define RBA_IOEXTFSCDOSVLV_DET_ID_SYNC_TASK_TOO_EARLY   0x06
#define RBA_IOEXTFSCDOSVLV_DET_ID_SPIINIT               0x07
#define RBA_IOEXTFSCDOSVLV_DET_ID_SPIREQ                0x08
#define RBA_IOEXTFSCDOSVLV_DET_ID_SPITX                 0x09
#define RBA_IOEXTFSCDOSVLV_DET_ID_VALDIFF               0x0A

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

/* Scheduled process */
extern void rba_IoExtFscDosVlv_Proc (void);

/* Init processes */
extern void rba_IoExtFscDosVlv_Init (const rba_IoExtFscDosVlv_ConfigType * const xCfg_cpcen);
extern void rba_IoExtFscDosVlv_ProcIniEnd (void);

/* Init check for monitoring */
extern Std_ReturnType rba_IoExtFscDosVlv_MoInitCheck    ( const rba_IoExtFscDosVlv_ConfigType* idxPB_cpcu8 );

/* Interface to the version information of this module or device */
extern void rba_IoExtFscDosVlv_GetVersionInfo           ( Std_VersionInfoType * const versionInfo_cpst );

/* Interface methods, not to be used directly! See rba_IoSigFsc for external interfaces! */
extern Std_ReturnType rba_IoExtFscDosVlv_SetDataset     ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, const void * const xDSetPhys_cpcv );
extern Std_ReturnType rba_IoExtFscDosVlv_SetParameter   ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, const sint32 xPhysVal_cs32 );
extern Std_ReturnType rba_IoExtFscDosVlv_InitDataset    ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, const void * const xDSetPhys_cpcv );
extern Std_ReturnType rba_IoExtFscDosVlv_InitParameter  ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, const sint32 xPhysVal_cs32 );
extern Std_ReturnType rba_IoExtFscDosVlv_GetDataset     ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, void * const xDSetPhys_cpv );
extern Std_ReturnType rba_IoExtFscDosVlv_GetParameter   ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, sint32 * const xDest_cps32 );
extern Std_ReturnType rba_IoExtFscDosVlv_GetSigDiag     ( const uint8 idxSig_cu8, uint32 * const xDest_cpu32 );
extern Std_ReturnType rba_IoExtFscDosVlv_GetCErr        ( const uint8 idxDev_cu8, uint32 * const xDest_cpu32 );

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

/*
 ***************************************************************************************************
 * Global variables
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"
extern rba_IoExtFscDosVlv_xDatasetHex_tst rba_IoExtFscDosVlv_xComBufSetSignalDSet_ast[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
extern rba_IoExtFscDosVlv_xDatasetHex_tst rba_IoExtFscDosVlv_xComBufGetSignalDSet_ast[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscDosVlv_MemMap.h"
extern uint16 rba_IoExtFscDosVlv_xComBufGetStatusReg_au16[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
extern uint16 rba_IoExtFscDosVlv_xComBufSetSignalPara_au16[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
extern uint16 rba_IoExtFscDosVlv_xComBufGetSignalPara_au16[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
extern uint16 rba_IoExtFscDosVlv_xComBufDRamInit_au16[RBA_IOEXTFSCDOSVLV_MAX_DRAMINITWORDS];
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscDosVlv_MemMap.h"

#define RBA_IOEXTFSCDOSVLV_START_SEC_PBS_CLEARED_8
#include "rba_IoExtFscDosVlv_MemMap.h"
extern uint8 rba_IoExtFscDosVlv_nrCfgSet_u8;
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_PBS_CLEARED_8
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */
#endif /* RBA_IOEXTFSCDOSVLV_H */

/*! @} */
