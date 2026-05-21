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
 * \rba_comp rba_MRly
 *  @{
 */

#include "Std_Types.h"
#include "rba_MRly.h"
#include "rba_MRly_Cfg.h"

#ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
#include "Det.h"

// error ids
    #define RBA_MRLY_DET_ERROR_NULL_POINTER       (0)    //!< NULL POINTER ERROR

#endif


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H


#ifdef RBA_MRLY_CFG_VERSION_INFO_API
FUNC(void, AUTOMATIC) rba_MRly_GetBSW_VersionInfo(Std_VersionInfoType *VersionInfoPtr)
{

    if(VersionInfoPtr == NULL_PTR)
    {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
        Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_GETVERSIONINFO_SERVICE_ID,
                RBA_MRLY_DET_ERROR_NULL_POINTER);
        #endif
    }

    else
    {
        VersionInfoPtr->vendorID = RBA_MRLY_VENDOR_ID;
        VersionInfoPtr->moduleID = RBA_MRLY_MODULE_ID;
        VersionInfoPtr->sw_major_version = RBA_MRLY_SW_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version = RBA_MRLY_SW_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version = RBA_MRLY_SW_PATCH_VERSION;
    }
}
#endif


#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/


