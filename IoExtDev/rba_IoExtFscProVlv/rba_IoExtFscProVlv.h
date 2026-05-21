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

#ifndef RBA_IOEXTFSCPROVLV_H
#define RBA_IOEXTFSCPROVLV_H

/* Module IDs */
#define RBA_IOEXTFSCPROVLV_VENDOR_ID   (6)
#define RBA_IOEXTFSCPROVLV_MODULE_ID   (254)
#define RBA_IOEXTFSCPROVLV_INSTANCE_ID (210)

/* Autosar versions */
#define RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTFSCPROVLV_AR_RELEASE_REVISION_VERSION (2)

/* Software versions */
#define RBA_IOEXTFSCPROVLV_SW_MAJOR_VERSION (1)
#define RBA_IOEXTFSCPROVLV_SW_MINOR_VERSION (1)
#define RBA_IOEXTFSCPROVLV_SW_PATCH_VERSION (0)

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

/* Standard types */
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Fsc service library */
#include "rba_IoExtFscSrv.h"
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Deviation from coding guidelines: rba_IoExtFscSrv.h included before rba_IoExtFscProVlv_Types.h:        */
/* rba_IoExtFscProVlv_commonErrors_en used in rba_IoExtFscProVlv_Types.h is defined in rba_IoExtFscSrv.h. */
/* Issue was discussed with author of coding guidelines, there are also other modules with this problem.  */
/* Maybe coding guidelines will be changed -> for now, it is OK to do it this way.                        */
#include "rba_IoExtFscProVlv_Types.h"

#include "rba_IoExtFscProVlv_Cfg.h"
#include "rba_IoExtFscProVlv_PBcfg.h"

/* Include rba_IoExtFscProVlv_Cfg.h before */
#ifdef RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE

/*
 **********************************************************************************************************************
 * Macros
 **********************************************************************************************************************
 */

/* Service IDs */
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_GETVERSIONINFO    0x01
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_INIT              0x10
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_PROCINIEND        0x11
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_PROC              0x12
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_GETDIAG           0x21
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_GETCERR           0x22
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_SETPARAMETER      0x30
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_GETPARAMETER      0x31
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_INITPARAMETER     0x32
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_SETDATASET        0x33
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_GETDATASET        0x34
#define RBA_IOEXTFSCPROVLV_SERVICE_ID_INITDATASET       0x35

/* Det IDs */
#define RBA_IOEXTFSCPROVLV_DET_ID_PROC_INI_MISSING      0x01
#define RBA_IOEXTFSCPROVLV_DET_ID_PBS_INIT_MISSING      0x02
#define RBA_IOEXTFSCPROVLV_DET_ID_INI_TIMING            0x03
#define RBA_IOEXTFSCPROVLV_DET_ID_MODULE_DEACTIVATED    0x04
#define RBA_IOEXTFSCPROVLV_DET_ID_INIT_FAILED           0x05
#define RBA_IOEXTFSCPROVLV_DET_ID_SYNC_TASK_TOO_EARLY   0x06
#define RBA_IOEXTFSCPROVLV_DET_ID_SPIINIT               0x07
#define RBA_IOEXTFSCPROVLV_DET_ID_SPIREQ                0x08
#define RBA_IOEXTFSCPROVLV_DET_ID_SPITX                 0x09

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

/* Scheduled process */
extern void rba_IoExtFscProVlv_Proc (void);

/* Init function */
extern void rba_IoExtFscProVlv_Init(const rba_IoExtFscProVlv_ConfigType * xCfg_pcen);

/* Check post-build selection */
extern Std_ReturnType rba_IoExtFscProVlv_MoInitCheck(const rba_IoExtFscProVlv_ConfigType * xCfg_pcen);

/* Init process */
extern void rba_IoExtFscProVlv_ProcIniEnd (void);

/* Interface to the version information of this module or device */
extern void rba_IoExtFscProVlv_GetVersionInfo(Std_VersionInfoType * const versionInfo_cpst);

/* Interface methods, not to be used directly! See rba_IoSigFsc for external interfaces! */
extern Std_ReturnType rba_IoExtFscProVlv_SetDataset    (uint8 idxSigAlias_u8,
                                                        uint8 idxPara_u8,
                                                        const void * xDSetPhys_pcv);
extern Std_ReturnType rba_IoExtFscProVlv_SetParameter  (uint8 idxSigAlias_u8,
                                                        uint8 idxPara_u8,
                                                        sint32 xPhysVal_s32);
extern Std_ReturnType rba_IoExtFscProVlv_InitDataset   (uint8 idxSigAlias_u8,
                                                        uint8 idxPara_u8,
                                                        const void * xDSetPhys_pcv);
extern Std_ReturnType rba_IoExtFscProVlv_InitParameter (uint8 idxSigAlias_u8,
                                                        uint8 idxPara_u8,
                                                        sint32 xPhysVal_s32);
extern Std_ReturnType rba_IoExtFscProVlv_GetDataset    (uint8 idxSigAlias_u8,
                                                        uint8 idxPara_u8,
                                                        void * xDSetPhys_pv );
extern Std_ReturnType rba_IoExtFscProVlv_GetParameter  (uint8 idxSigAlias_u8,
                                                        uint8 idxPara_u8,
                                                        sint32 * xDest_ps32);
extern Std_ReturnType rba_IoExtFscProVlv_GetDiagFlags  (uint8 idxSigAlias_u8, uint32 * xDest_pu32);
extern Std_ReturnType rba_IoExtFscProVlv_GetCErr       (uint8 idxSigAlias_u8, uint32 * xDest_pu32);

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

/*
 **********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************
 */

/* SPI communication buffers */
#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
extern rba_IoExtFscProVlv_DSetInt_tst rba_IoExtFscProVlv_ComBufSetDSet_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern rba_IoExtFscProVlv_DSetInt_tst rba_IoExtFscProVlv_ComBufGetDSet_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern rba_IoExtFscProVlv_MeasmtInt_tst rba_IoExtFscProVlv_ComBufGetMeasmtInt_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"
extern uint16 rba_IoExtFscProVlv_xComBufGetStatusReg_au16[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern uint16 rba_IoExtFscProVlv_xComBufSetPara_au16[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern uint16 rba_IoExtFscProVlv_xComBufGetPara_au16[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
extern uint16 rba_IoExtFscProVlv_xComBufDRamInit_au16[RBA_IOEXTFSCPROVLV_MAX_DRAMINITWORDS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
#endif /* RBA_IOEXTFSCPROVLV_H */
