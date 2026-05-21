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

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
/*!
 * \rba_comp Mcu
 *  @{
 */
#include "Mcu.h"

#if (MCU_DEV_ERROR_DETECT == STD_ON)
#   include "Det.h"
#   if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != MCU_AR_RELEASE_MAJOR_VERSION))
#       error "AUTOSAR major version undefined or mismatched"
#   endif
#   if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != MCU_AR_RELEASE_MINOR_VERSION))
#       error "AUTOSAR minor version undefined or mismatched"
#   endif
#endif

#if (MCU_VERSION_INFO_API == STD_ON)

#define MCU_START_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"
/*!
 ***************************************************************************************************
 * \brief Returns the version information of the Mcu module
 *
 * \param[in,out] VersionInfo   Pointer where to store the version information of this module
 *
 * \return                      void
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 * void main(void)
 * {
 *      Std_VersionInfoType VersionInfo;
 *      Mcu_GetVersionInfo(&VersionInfo);
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter McuVersionInfoApi is set to true
 ***************************************************************************************************
 */

void Mcu_GetVersionInfo(Std_VersionInfoType* VersionInfo)
{
    if (VersionInfo == NULL_PTR)
    {
#if (MCU_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(MCU_MODULE_ID, MCU_INSTANCE_ID, MCU_SERVICE_ID_GET_VERSION_INFO, MCU_E_PARAM_POINTER);
#endif
        return;
    }

    VersionInfo->vendorID = MCU_VENDOR_ID;
    VersionInfo->moduleID = MCU_MODULE_ID;
    VersionInfo->sw_major_version = MCU_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version = MCU_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version = MCU_SW_PATCH_VERSION;
}

#define MCU_STOP_SEC_NORMAL_CODE
#include "Mcu_Cfg_MemMap.h"

#endif

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
