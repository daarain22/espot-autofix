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

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuAdc.h"
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUADC_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUADC_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//-------------------------------------------------------------------------------------------------------------------
// Code
//-------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUADC_START_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H

#if (RBA_IOMCUADC_CFG_VERSION_INFO_API == STD_ON)
  void rba_IoMcuAdc_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
  {
    VersionInfoPtr->vendorID         = RBA_IOMCUADC_VENDOR_ID;
    VersionInfoPtr->moduleID         = RBA_IOMCUADC_MODULE_ID;
    VersionInfoPtr->sw_major_version = RBA_IOMCUADC_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = RBA_IOMCUADC_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = RBA_IOMCUADC_SW_PATCH_VERSION;
  }
#endif

#define  RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL
#include RBA_IOMCUADC_MEMMAP_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
