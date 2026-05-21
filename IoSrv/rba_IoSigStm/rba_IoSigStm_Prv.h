/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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

#ifndef RBA_IOSIGSTM_PRV_H
#define RBA_IOSIGSTM_PRV_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigStm.h"

#if (RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
     (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
     (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)

// Service IDs
#define RBA_IOSIGSTM_SERVICE_ID_SWITCHON         0x01 // Service ID of the rba_IoSigStm_SwitchOn API
#define RBA_IOSIGSTM_SERVICE_ID_SWITCHOFF        0x02 // Service ID of the rba_IoSigStm_SwitchOff API
#define RBA_IOSIGSTM_SERVICE_ID_GETPSSTATE       0X03 // Service ID of the rba_IoSigStm_GetPsState API
#define RBA_IOSIGSTM_SERVICE_ID_GETSTARTSIG      0x04 // Service ID of the rba_IoSigStm_GetStartSig API
#define RBA_IOSIGSTM_SERVICE_ID_GETSTARTLATCH    0x05 // Service ID of the rba_IoSigStm_GetStartLatch API
#define RBA_IOSIGSTM_SERVICE_ID_SETSTARTLATCH    0x06 // Service ID of the rba_IoSigStm_SetStartLatch API
#define RBA_IOSIGSTM_SERVICE_ID_GETKL15          0x07 // Service ID of the rba_IoSigStm_GetKl15 API
#define RBA_IOSIGSTM_SERVICE_ID_GETLOCK          0x08 // Service ID of the rba_IoSigStm_GetLock API
#define RBA_IOSIGSTM_SERVICE_ID_GETWDA           0x09 // Service ID of the rba_IoSigStm_GetWda API
#define RBA_IOSIGSTM_SERVICE_ID_GET_VERSION_INFO 0x0A // Service ID of the rba_IoSigStm_GetVersionInfo API
#define RBA_IOSIGSTM_SERVICE_ID_INIT             0x0B // Service ID of the rba_IoSigStm_Init API
#define RBA_IOSIGSTM_SERVICE_ID_GETTHOLDSTAT     0x0C // Service ID of the rba_IoSigStm_GetTholdStat API
#define RBA_IOSIGSTM_SERVICE_ID_GETHTO           0x0D // Service ID of the rba_IoSigStm_GetHto API
#define RBA_IOSIGSTM_SERVICE_ID_SETHTO           0x0E // Service ID of the rba_IoSigStm_SetHto API

// Error codes
#define RBA_IOSIGSTM_E_PARAM_INVALID_ID             0x01 // Parameter error: invalid signal id
#define RBA_IOSIGSTM_E_PARAM_INVALID_PTR            0x02 // Parameter error: invalid pointer to get signal state
#define RBA_IOSIGSTM_E_PARAM_INVALID_STATE          0x03 // Parameter error: invalid state to set a signal
#define RBA_IOSIGSTM_E_SEQ_REINIT                   0x04 // Sequence error: init API invoked more than once
#define RBA_IOSIGSTM_E_SEQ_NO_INIT                  0x05 // Sequence error: module not initialized yet
#define RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED  0x06 // Parameter error: un configured signal id
#define RBA_IOSIGSTM_E_PARAM_OUT_OF_RANGE           0x07 // Parameter error: Init value out of range

#endif

#define RBA_IOSIGSTM_NUMBER_OF_PS_STAGES                   2

/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

#define  RBA_IOSIGSTM_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigStm_PbConfig_tst *rba_IoSigStm_Prv_PbConfig_pcst;

#define  RBA_IOSIGSTM_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif //(RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)

#endif
