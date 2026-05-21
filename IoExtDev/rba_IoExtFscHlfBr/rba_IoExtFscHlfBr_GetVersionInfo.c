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
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
*/

#include "rba_IoExtFscHlfBr.h"
#include "rba_IoExtFscHlfBr_Prv.h"

#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

#if(RBA_IOEXTFSCHLFBR_CFG_VERSION_INFO_API == STD_ON)

#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_GetVersionInfo - return version info
 *
 *  \param   *versionInfo_cpst  - pointer to user buffer
 *                                buffer will be updated by the function with
 *                                vendor ID
 *                                module ID
 *                                SW version numbers (major, minor, and patch versions) of this module
 *  \return  void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_GetVersionInfo(Std_VersionInfoType * const versionInfo_cpst)
{
    if ( NULL_PTR == versionInfo_cpst )
    {
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_GETVERSIONINFO,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    else
    {
        versionInfo_cpst->vendorID = RBA_IOEXTFSCHLFBR_VENDOR_ID;
        versionInfo_cpst->moduleID = RBA_IOEXTFSCHLFBR_MODULE_ID;
        versionInfo_cpst->sw_major_version = RBA_IOEXTFSCHLFBR_SW_MAJOR_VERSION;
        versionInfo_cpst->sw_minor_version = RBA_IOEXTFSCHLFBR_SW_MINOR_VERSION;
        versionInfo_cpst->sw_patch_version = RBA_IOEXTFSCHLFBR_SW_PATCH_VERSION;
    }
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_VERSION_INFO_API */


#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
