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

#ifndef RBA_IOSIGADC_H
#define RBA_IOSIGADC_H

// Module IDs
#define RBA_IOSIGADC_VENDOR_ID                   (6)
#define RBA_IOSIGADC_MODULE_ID                   (254)
#define RBA_IOSIGADC_INSTANCE_ID                 (3)

// Autosar versions
#define RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGADC_AR_RELEASE_REVISION_VERSION (2)

// Constant values used
#define RBA_IOSIGADC_DEFAULT_VALUE               (0u)
#define RBA_IOSIGADC_DIVISION_FACTOR             (0x80000000u)   // Macro to define 2^31
#define RBA_IOSIGADC_DMA_RESULT_BUFFER_VALUE     (0xFFFFu)       // Dummy value in the result buffer of DMA mode signals

// Macros to denote the Request Compatibility
// RBA_IOSIGADC_OLD - Mcal version lesser than BC : Mcal / 1.12.0; 0
// RBA_IOSIGADC_NEW - Mcal version greater than or equal to BC : Mcal / 1.12.0; 0
#define RBA_IOSIGADC_NEW                         (1)
#define RBA_IOSIGADC_OLD                         (0)

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


#include "rba_IoSigAdc_Cfg.h"
#include "Rte_rba_IoSigAdc_Type.h"
#include "rba_IoSigAdc_Types.h"

#if (RBA_IOSIGADC_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoSigAdc_PBcfg.h"


#if (RBA_IOSIGADC_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
        (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
        (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#endif


//-------------------------------------------------------------------------------------------------------------------
// Code
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

#if (RBA_IOSIGADC_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigAdc_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

extern void rba_IoSigAdc_Init(const rba_IoSigAdc_ConfigType* PbConfig_pcst);
extern Std_ReturnType rba_IoSigAdc_MoInitCheck(const rba_IoSigAdc_ConfigType* PbConfig_pcst);

extern Std_ReturnType rba_IoSigAdc_Get(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
        rba_IoSigAdc_stSignal_ts16 *strVal_ps16 );
extern Std_ReturnType rba_IoSigAdc_GetRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
        rba_IoSigAdc_stSignal_ts16 *strVal_ps16 );
extern Std_ReturnType rba_IoSigAdc_GetRawRatio(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
        rba_IoSigAdc_stSignal_ts16 *strVal_ps16 );
extern Std_ReturnType rba_IoSigAdc_GetReference(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
        rba_IoSigAdc_stSignal_ts16 *strVal_ps16);
extern Std_ReturnType rba_IoSigAdc_ForceLow(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
extern Std_ReturnType rba_IoSigAdc_Release(rba_IoSigAdc_idSignal_tu16 idSignal_u16);

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_NEW)
extern Std_ReturnType rba_IoSigAdc_StartConversion(rba_IoSigAdc_idSignal_tu16 idSignal_u16);
#endif

// function for BSW and Complex Drivers usage - not for ASW
extern Std_ReturnType rba_IoSigAdc_ConvertExt(rba_IoSigAdc_idSignal_tu16 idSignal_u16,
        uint16 convertExtValue_u16, rba_IoSigAdc_stSignal_ts16 *strVal_ps16);

#define  RBA_IOSIGADC_STOP_SEC_CODE
#include RBA_IOSIGADC_CFG_MEMMAP_H

#endif

#endif
