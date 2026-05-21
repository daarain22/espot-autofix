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

#ifndef RBA_IOSIGPWR_PRV_H
#define RBA_IOSIGPWR_PRV_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigPwr.h"

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)
#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) || (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) || (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "EcuM.h"
#if (!defined(ECUM_AR_RELEASE_MAJOR_VERSION) || (ECUM_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(ECUM_AR_RELEASE_MINOR_VERSION) || (ECUM_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Private structure
//---------------------------------------------------------------------------------------------------------------------
//! \brief Private structure
typedef struct
{
    rba_IoSigPwr_WakeupSource_ten   stWakeupSource_en;    //!< Wakeup source.
    uint32                          stWakeupSources_u32;  //!< Bit layout of wakeup sources.
} rba_IoSigPwr_PrvVar_tst;

//---------------------------------------------------------------------------------------------------------------------
// Extern declarations
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOSIGPWR_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

// Private structure containing the wakeup source of the Stabi
extern rba_IoSigPwr_PrvVar_tst      rba_IoSigPwr_PrvVar_st;

#define  RBA_IOSIGPWR_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#define  RBA_IOSIGPWR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

// Pointer to the power supply device interface
extern const rba_IoSigPwr_PwrDeviceInterface_tst * const rba_IoSigPwr_Prv_PwrDeviceInterface_cpcst;

#    if ( RBA_IOSIGPWR_CFG_DIAG_API == STD_ON )
// Pointer to the power supply device interface
extern const rba_IoDiagPwr_DeviceInterfaceMrly_tst * const rba_IoSigPwr_Prv_MrlyDeviceInterface_cpcst;

// Pointer to the power supply device interface
extern const rba_IoDiagPwr_DeviceInterfaceVltSply_tst * const rba_IoSigPwr_Prv_VltSplyDeviceInterface_cpcst;
#    endif // ( RBA_IOSIGPWR_CFG_DIAG_API == STD_ON )

#define  RBA_IOSIGPWR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

#  endif // (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)
#endif // #ifndef RBA_IOSIGPWR_PRV_H
