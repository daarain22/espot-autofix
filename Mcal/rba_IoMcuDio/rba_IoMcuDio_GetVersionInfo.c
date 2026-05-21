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

#include "rba_IoMcuDio.h"

#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUDIO_START_SEC_NORMAL_CODE
#include "rba_IoMcuDio_Cfg_MemMap.h"

#if (RBA_IOMCUDIO_CFG_VERSION_INFO_API == STD_ON)
void rba_IoMcuDio_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    if ( NULL_PTR == VersionInfoPtr )
    {
#if ( RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOMCUDIO_MODULE_ID,
                         RBA_IOMCUDIO_INSTANCE_ID,
                         RBA_IOMCUDIO_SERVICE_ID_GET_VERSION_INFO,
                         RBA_IOMCUDIO_E_PARAM_NULL );
#endif
    }
    else
    {
        VersionInfoPtr->vendorID = RBA_IOMCUDIO_VENDOR_ID;
        VersionInfoPtr->moduleID = RBA_IOMCUDIO_MODULE_ID;
        VersionInfoPtr->sw_major_version = RBA_IOMCUDIO_SW_MAJOR_VERSION;
        VersionInfoPtr->sw_minor_version = RBA_IOMCUDIO_SW_MINOR_VERSION;
        VersionInfoPtr->sw_patch_version = RBA_IOMCUDIO_SW_PATCH_VERSION;
    }
}
#endif

#define  RBA_IOMCUDIO_STOP_SEC_NORMAL_CODE
#include "rba_IoMcuDio_Cfg_MemMap.h"

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
