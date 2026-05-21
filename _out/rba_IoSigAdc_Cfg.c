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

#include "rba_IoSigAdc.h"
#include "rba_IoSigAdc_Prv.h"

#include "rba_IoMcuAdc.h"
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_Adc.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H

const rba_IoSigAdc_DeviceInterface_tst * const rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[2] =
{
    &rba_IoMcuAdc_DeviceInterface_cst,
    &rba_IoExtNull_AdcInterface_cst
};

#define  RBA_IOSIGADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGADC_CFG_MEMMAP_H
