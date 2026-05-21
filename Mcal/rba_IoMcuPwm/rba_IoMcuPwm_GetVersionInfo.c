/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUPWM_START_SEC_CODE
#include RBA_IOMCUPWM_MEMMAP_H

#if (RBA_IOMCUPWM_CFG_VERSION_INFO_API == STD_ON)
    void rba_IoMcuPwm_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
    {
        VersionInfoPtr->vendorID = RBA_IOMCUPWM_VENDOR_ID;
        VersionInfoPtr->moduleID = RBA_IOMCUPWM_MODULE_ID;
    #if (STD_TYPES_AR_RELEASE_MAJOR_VERSION == 3)
        VersionInfoPtr->instanceID = RBA_IOMCUPWM_INSTANCE_ID;
    #endif
        VersionInfoPtr->sw_major_version = RBA_IOMCUPWM_SW_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version = RBA_IOMCUPWM_SW_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version = RBA_IOMCUPWM_SW_PATCH_VERSION;
    }
#endif

#define  RBA_IOMCUPWM_STOP_SEC_CODE
#include RBA_IOMCUPWM_MEMMAP_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
