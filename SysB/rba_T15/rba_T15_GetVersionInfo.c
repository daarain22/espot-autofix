/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/**
 * \rba_comp rba_T15
 *  @{
 */
#include "Std_Types.h"
#include "rba_T15.h"


#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"


#ifdef RBA_T15_CFG_VERSION_INFO_API
/**
 * @brief Returns version and vendor info
 * @param Std_VersionInfoType *VersionInfoPtr
 * VersionInfoPtr-&gt;vendorID = VENDOR_ID
 * VersionInfoPtr-&gt;moduleID = MODULE_ID
 * VersionInfoPtr-&gt;sw_major_version = SW_MAJOR_VERSION
 * VersionInfoPtr-&gt;sw_minor_version = SW_MINOR_VERSION
 * VersionInfoPtr-&gt;sw_patch_version = SW_PATCH_VERSION
 *
 * This interface is availabe if enabled by configuration: "Version info API == TRUE"
 */
FUNC(void, AUTOMATIC) rba_T15_GetBSW_VersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    VersionInfoPtr->vendorID = RBA_T15_VENDOR_ID;
    VersionInfoPtr->moduleID = RBA_T15_MODULE_ID;
    VersionInfoPtr->sw_major_version = RBA_T15_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = RBA_T15_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = RBA_T15_SW_PATCH_VERSION;
}
#endif


#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/


