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
 *************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCj135
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if ( RBA_IOEXTCJ135_MAX_NUM_DEV > 0 )
#if ( RBA_IOEXTCJ135_CFG_VERSION_INFO_API == STD_ON )
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns the version information of this module.
//
//! This function returns
//! - vendor ID
//! - module ID and
//! - SW version numbers (major, minor, and patch versions)
//! of this module.
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync
//
//! \param [out] VersionInfoPtr Pointer to the structure which receives the version info
//---------------------------------------------------------------------------------------------------------------------

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetVersionInfo( CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) VersionInfo_cpst)
{
    if ( NULL_PTR == VersionInfo_cpst )
    {
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_GET_VERSION_INFO,RBA_IOEXTCJ135_E_PARAM_NULL, 0)
    }
    else
    {
        VersionInfo_cpst->vendorID         = RBA_IOEXTCJ135_VENDOR_ID;
        VersionInfo_cpst->moduleID         = RBA_IOEXTCJ135_MODULE_ID;
        VersionInfo_cpst->sw_major_version = RBA_IOEXTCJ135_SW_MAJOR_VERSION;
        VersionInfo_cpst->sw_minor_version = RBA_IOEXTCJ135_SW_MINOR_VERSION;
        VersionInfo_cpst->sw_patch_version = RBA_IOEXTCJ135_SW_PATCH_VERSION;
    }
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#endif
#endif

//! @}
