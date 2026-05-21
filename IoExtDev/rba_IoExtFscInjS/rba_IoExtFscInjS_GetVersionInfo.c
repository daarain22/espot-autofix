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
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE /* include rba_IoExtFscInjS.h before! */

#include "rba_IoExtFscInjS_Cfg_SchM.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#if (RBA_IOEXTFSCINJS_CFG_VERSION_INFO_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Get the version info for this component
 * \param [out] versionInfo_cpst the address to where the version info will be written
 ***************************************************************************************************
 */
void rba_IoExtFscInjS_GetVersionInfo( Std_VersionInfoType * const versionInfo_cpst )
{
    versionInfo_cpst->vendorID = RBA_IOEXTFSCINJS_VENDOR_ID;
    versionInfo_cpst->moduleID = RBA_IOEXTFSCINJS_MODULE_ID;
    versionInfo_cpst->sw_major_version = RBA_IOEXTFSCINJS_SW_MAJOR_VERSION;
    versionInfo_cpst->sw_minor_version = RBA_IOEXTFSCINJS_SW_MINOR_VERSION;
    versionInfo_cpst->sw_patch_version = RBA_IOEXTFSCINJS_SW_PATCH_VERSION;
}
#endif /* RBA_IOEXTFSCINJS_CFG_VERSION_INFO_API == STD_ON */

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
