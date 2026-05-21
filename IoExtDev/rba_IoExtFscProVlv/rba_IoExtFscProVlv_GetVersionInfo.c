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

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

/* Own interface */
#include "rba_IoExtFscProVlv.h"
#if (!defined(RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Include rba_IoExtFscProVlv.h before */
#ifdef RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE

/* Private header files */
#include "rba_IoExtFscProVlv_Cfg_SchM.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#if (RBA_IOEXTFSCPROVLV_CFG_VERSION_INFO_API == STD_ON)
/*!
 **********************************************************************************************************************
 * \brief Get the version info for this component
 * \param [out] versionInfo_cpst the address to where the version info will be written
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_GetVersionInfo(Std_VersionInfoType * const versionInfo_cpst)
{
    versionInfo_cpst->vendorID = RBA_IOEXTFSCPROVLV_VENDOR_ID;
    versionInfo_cpst->moduleID = RBA_IOEXTFSCPROVLV_MODULE_ID;
    versionInfo_cpst->sw_major_version = RBA_IOEXTFSCPROVLV_SW_MAJOR_VERSION;
    versionInfo_cpst->sw_minor_version = RBA_IOEXTFSCPROVLV_SW_MINOR_VERSION;
    versionInfo_cpst->sw_patch_version = RBA_IOEXTFSCPROVLV_SW_PATCH_VERSION;
}
#endif /* RBA_IOEXTFSCPROVLV_CFG_VERSION_INFO_API == STD_ON */

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
