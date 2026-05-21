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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigPwm_Prv.h"

#include "rba_IoExtCj950.h"
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_Pwm.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

const rba_IoSigPwm_DeviceInterface_tst * const rba_IoSigPwm_Cfg_DeviceInterfaces_cpcast[RBA_IOSIGPWM_CFG_NUM_DEVICES] =
{
    &rba_IoExtCj950_PwmInterface_cst,
    &rba_IoExtNull_PwmInterface_cst,
    &rba_IoMcuPwm_DeviceInterface_cst
};

#define  RBA_IOSIGPWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

