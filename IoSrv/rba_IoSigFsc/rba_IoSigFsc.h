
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

#ifndef RBA_IOSIGFSC_H
#define RBA_IOSIGFSC_H


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_IOSIGFSC_VENDOR_ID   (6)
#define RBA_IOSIGFSC_MODULE_ID   (254)
#define RBA_IOSIGFSC_INSTANCE_ID (6)

#define RBA_IOSIGFSC_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGFSC_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGFSC_AR_RELEASE_REVISION_VERSION (2)

#define RBA_IOSIGFSC_SW_MAJOR_VERSION (6)
#define RBA_IOSIGFSC_SW_MINOR_VERSION (15)
#define RBA_IOSIGFSC_SW_PATCH_VERSION (0)

#define RBA_IOSIGFSC_SERVICE_ID_GET_VERSION_INFO    0x01 // Service ID of the rba_IoSigFsc_GetVersionInfo API
#define RBA_IOSIGFSC_SERVICE_ID_INIT                0x02 // Service ID of the rba_IoSigFsc_Init API
#define RBA_IOSIGFSC_SERVICE_ID_GET_CONFIG          0x03 // Service ID of the rba_IoSigFsc_GetConfig API

#define RBA_IOSIGFSC_E_PARAM_SIGNAL                 0x01 // Parameter error: invalid signal index
#define RBA_IOSIGFSC_E_PARAM_CONFIG                 0x02 // Parameter error: invalid pointer to configuration data
#define RBA_IOSIGFSC_E_PARAM_OUT_OF_RANGE           0x03 // Parameter error: out of range
#define RBA_IOSIGFSC_E_SEQ_NO_INIT                  0x10 // Sequence error: module not initialized yet
#define RBA_IOSIGFSC_E_SEQ_REINIT                   0x11 // Sequence error: init API invoked more than once


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGFSC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGFSC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigFsc_Types.h"

#include "rba_IoSigFsc_Cfg.h"
#include "rba_IoSigFsc_PbCfg.h"

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)


#if (RBA_IOSIGFSC_CFG_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGFSC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGFSC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

// function macro
#define rba_IoSigFsc_Det_ReportError( serviceId, errorId ) \
        (void)Det_ReportError( RBA_IOSIGFSC_MODULE_ID, RBA_IOSIGFSC_INSTANCE_ID, (serviceId), (errorId) )

#else

// define an empty macro
#define rba_IoSigFsc_Det_ReportError( serviceId, errorId ) \
        (void)(serviceId);                                 \
        (void)(errorId)

#endif

#include "rba_IoExtFscSrv.h"


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
#define  RBA_IOSIGFSC_START_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

extern void rba_IoSigFsc_Init(const rba_IoSigFsc_ConfigType * PbConfig_pcu16);

#if (RBA_IOSIGFSC_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigFsc_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

#define  RBA_IOSIGFSC_STOP_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"


LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxInitVar( rba_IoSigFsc_Signal_ten xSignal_en, sint32  xValue_s32  );
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxSetVar(  rba_IoSigFsc_Signal_ten xSignal_en, sint32  xValue_s32  );
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetVar(  rba_IoSigFsc_Signal_ten xSignal_en, sint32* xValue_ps32 );

LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxInitDSet( rba_IoSigFsc_Signal_ten xSignal_en, const void* xDataSource_pv);
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxSetDSet ( rba_IoSigFsc_Signal_ten xSignal_en, const void* xDataSource_pv);
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetDSet ( rba_IoSigFsc_Signal_ten xSignal_en,       void* xDataDest_pv  );

LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetDiag( rba_IoSigFsc_Signal_ten xSignal_en, uint32* xValue_pu32 );

LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetConfig( rba_IoSigFsc_Signal_ten xSignal_en, sint32* xValue_ps32 );

#include "rba_IoSigFsc_Cfg_Inl.h"

#endif

#endif

