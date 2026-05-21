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

/*!
 * \rba_comp Port
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "Port.h"

#if (PORT_DEV_ERROR_DETECT == STD_ON)
#   include "Det.h"
#   if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION))
#       error "AUTOSAR major version undefined or mismatched"
#   endif
#   if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION))
#       error "AUTOSAR minor version undefined or mismatched"
#   endif
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

#if (PORT_VERSION_INFO_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Returns the version information of the Port module
 *
 * \param[in,out] VersionInfoPtr    Pointer where to store the version information of this module

 * \return        void
 *
 * \rba_example
 * \code
 * #include "port.h"
 * void main(void)
 * {
 *      Std_VersionInfoType VersionInfoPtr;
 *      Port_GetVersionInfo(&VersionInfoPtr);
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter PortVersionInfoApi is set to true
 ***************************************************************************************************
 */
void Port_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    if (VersionInfoPtr == NULL_PTR)
    {
#if (PORT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_GET_VERSION_INFO, PORT_E_PARAM_POINTER);
#endif
        return;
    }

    VersionInfoPtr->vendorID = PORT_VENDOR_ID;
    VersionInfoPtr->moduleID = PORT_MODULE_ID;
    VersionInfoPtr->sw_major_version = PORT_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = PORT_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = PORT_SW_PATCH_VERSION;
}
#endif

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
