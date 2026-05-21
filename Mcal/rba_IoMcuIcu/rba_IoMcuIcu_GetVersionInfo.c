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

#include "rba_IoMcuIcu.h"
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUICU_START_SEC_CODE
#include RBA_IOMCUICU_MEMMAP_H

#if (RBA_IOMCUICU_CFG_VERSION_INFO_API == STD_ON)
    void rba_IoMcuIcu_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
    {
        VersionInfoPtr->vendorID = RBA_IOMCUICU_VENDOR_ID;
        VersionInfoPtr->moduleID = RBA_IOMCUICU_MODULE_ID;
    #if (STD_TYPES_AR_RELEASE_MAJOR_VERSION == 3)
        VersionInfoPtr->instanceID = RBA_IOMCUICU_INSTANCE_ID;
    #endif
        VersionInfoPtr->sw_major_version = RBA_IOMCUICU_SW_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version = RBA_IOMCUICU_SW_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version = RBA_IOMCUICU_SW_PATCH_VERSION;
    }
#endif

#define  RBA_IOMCUICU_STOP_SEC_CODE
#include RBA_IOMCUICU_MEMMAP_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
