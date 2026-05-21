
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
#include "rba_IoExtLib.h"


#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#if (RBA_IOEXTLIB_CFG_VERSION_INFO_API == STD_ON)
/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_GetVersionInfo
 * Return the Version Info
 *
 * \param [out]  *VersionInfo_cpst    = Pointer to version info
 *
 *
 * \return    void
 *
 ***************************************************************************************************
 */

FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_GetVersionInfo(
     CONSTP2VAR(Std_VersionInfoType, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) VersionInfo_cpst
)
{
    VersionInfo_cpst->vendorID = RBA_IOEXTLIB_VENDOR_ID;
    VersionInfo_cpst->moduleID = RBA_IOEXTLIB_MODULE_ID;
    VersionInfo_cpst->sw_major_version = RBA_IOEXTLIB_SW_MAJOR_VERSION;
    VersionInfo_cpst->sw_minor_version = RBA_IOEXTLIB_SW_MINOR_VERSION;
    VersionInfo_cpst->sw_patch_version = RBA_IOEXTLIB_SW_PATCH_VERSION;
}
#endif

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#endif

