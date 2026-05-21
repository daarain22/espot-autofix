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
 *************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwr_Prv.h"

#include "rba_IoExtCj950.h"
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtL9959.h"
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

// Pointer to power supply device interface
const rba_IoSigPwr_PwrDeviceInterface_tst * const rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst = &rba_IoExtCy327_PwrInterface_cst;

// Array of pointers to the PVMT device interfaces
const rba_IoSigPwr_PvmtInterface_tst * const rba_IoSigPwr_Cfg_PvmtInterfaces_acpcst[2] =
{
    &rba_IoExtCj950_PvmtInterface_cst,
    &rba_IoExtL9959_PvmtInterface_cst
};
// Array of support info for SetAbeImpact feature
const boolean rba_IoSigPwr_Cfg_Pvmt_SetAbeImpact_cab[2] =
{
    TRUE,
    FALSE
};
// Array of support info for DevicePvmtSupport feature
const boolean rba_IoSigPwr_Cfg_Pvmt_DevPvmtSupport_cab[2] =
{
    TRUE,
    TRUE
};
// Pointer to sensor supply device interface
const rba_IoSigPwr_SensSplyInterface_tst * const rba_IoSigPwr_Cfg_SensSplyInterfaces_acpcst[RBA_IOSIGPWR_CFG_MAX_SENSSPLY_DEVICES] = 
{
    &rba_IoExtCy327_VltSplyCntrlInterface_cst
};

#define  RBA_IOSIGPWR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H
