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

#include "rba_IoSigIcu_Prv.h"

#include "rba_IoMcuIcu.h"
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_Icu.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGICU_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H

const rba_IoSigIcu_DeviceInterface_tst * const rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast[RBA_IOSIGICU_CFG_NUM_DEVICES] =
{
    &rba_IoMcuIcu_DeviceInterface_cst,
    &rba_IoExtNull_IcuInterface_cst
};

#define  RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H


