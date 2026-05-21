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

#ifndef RBA_IOSIGIFADAPT_OBS_H
#define RBA_IOSIGIFADAPT_OBS_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigIfAdapt_Cfg_Obs.h"

#if (RBA_IOSIGIFADAPT_CFG_OBS_ACTIVE == STD_ON)

#include "rba_IoSigObs.h"
#if (!defined(RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

// Error masks
#define OBS_ERR_MASK__UPDATED              RBA_IOSIGOBS_DIAG_E_MASK_UPDATED
#define OBS_ERR_MASK__ALL_OK               RBA_IOSIGOBS_DIAG_E_ALL_OK
#define OBS_ERR_MASK__UNDEFINED_SIGNAL     RBA_IOSIGOBS_DIAG_E_MASK_UNDEFINED_SIGNAL
#define OBS_ERR_MASK__NOT_IMPLEMENTED      RBA_IOSIGOBS_DIAG_E_MASK_NOT_IMPLEMENTED
#define OBS_ERR_MASK__VALUE_ERRONEOUS      RBA_IOSIGOBS_DIAG_E_MASK_VALUE_ERRONEOUS
#define OBS_ERR_MASK__SENSOR_DEFECT        RBA_IOSIGOBS_DIAG_E_MASK_SENSOR_DEFECT
#define OBS_ERR_MASK__VALUE_TOO_HIGH       RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_HIGH
#define OBS_ERR_MASK__VALUE_TOO_LOW        RBA_IOSIGOBS_DIAG_E_MASK_VALUE_TOO_LOW
#define OBS_SPI_ERR_MASK__CRC_ERROR        RBA_IOSIGOBS_DIAG_E_MASK_SPI_CRC_ERROR
#define OBS_SPI_ERR_MASK__SHORT_TO_GROUND  RBA_IOSIGOBS_DIAG_E_MASK_SPI_SHORT_TO_GROUND
#define OBS_SPI_ERR_MASK__SHORT_TO_VDD     RBA_IOSIGOBS_DIAG_E_MASK_SPI_SHORT_TO_SUPPLY
#define OBS_SPI_ERR_MASK__QUEUE_FULL       RBA_IOSIGOBS_DIAG_E_MASK_SPI_QUEUE_FULL
#define OBS_ERR_MASK__SENSOR_NOT_PRESENT   RBA_IOSIGOBS_DIAG_E_MASK_SENSOR_NOT_PRESENT

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern boolean Obs_Get          (uint16 idSignal_u16, sint32* value_ps32);
extern boolean Obs_GetRaw       (uint16 idSignal_u16, uint32* value_pu32);
extern uint32  Obs_GetErrorInfo (uint16 idSignal_u16);
extern boolean Obs_Reset        (uint16 idSignal_u16);

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H


#endif /* (RBA_IOSIGIFADAPT_CFG_OBS_ACTIVE == STD_ON) */

#endif
