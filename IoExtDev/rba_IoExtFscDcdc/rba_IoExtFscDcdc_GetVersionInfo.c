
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
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "rba_IoExtFscDcdc.h"

#ifdef RBA_IOEXTFSCDCDC_ACTIVE

#if(RBA_IOEXTFSCDCDC_CFG_VERSION_INFO_API == STD_ON)

#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/**
 ***************************************************************************************************
 *  \brief   rba_IoExtFscDcdc_GetVersionInfo - return version info
 *
 *  \param   *VersionInfo_cpst  - pointer to user buffer
 *                                buffer will be updated by the function with
 *                                vendor ID
 *                                module ID
 *                                SW version numbers (major, minor, and patch versions) of this module
 *  \return  void
 ***************************************************************************************************
 */
FUNC(void, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_GetVersionInfo(
    CONSTP2VAR(Std_VersionInfoType, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) VersionInfo_cpst
)
{
    VersionInfo_cpst->vendorID = RBA_IOEXTFSCDCDC_VENDOR_ID;
    VersionInfo_cpst->moduleID = RBA_IOEXTFSCDCDC_MODULE_ID;
    VersionInfo_cpst->sw_major_version = RBA_IOEXTFSCDCDC_SW_MAJOR_VERSION;
    VersionInfo_cpst->sw_minor_version = RBA_IOEXTFSCDCDC_SW_MINOR_VERSION;
    VersionInfo_cpst->sw_patch_version = RBA_IOEXTFSCDCDC_SW_PATCH_VERSION;
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

#endif /* RBA_IOEXTFSCDCDC_CFG_VERSION_INFO_API */

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

