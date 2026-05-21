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
#include "rba_IoDiagSmrtDev.h"

/*
**********************************************************************************************************************
* Configuration data (constant)
**********************************************************************************************************************
*/
#define RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGSMRTDEV_MEMMAP_H
CONST( rba_IoDiagSmrtDev_ConfigType, RBA_IODIAGSMRTDEV_CONST_8 ) rba_IoDiagSmrtDev_ConfigSet_4Cyl = 0;
#define RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGSMRTDEV_MEMMAP_H

#define RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGSMRTDEV_MEMMAP_H
CONST(rba_IoDiagSmrtDev_xPbConfig_tst, RBA_IODIAGSMRTDEV_CONST_UNSPECIFIED) rba_IoDiagSmrtDev_ConfigSet_cast[ RBA_IODIAGSMRTDEV_NUM_CONFIGSETS ] =
{
    {
        NULL_PTR
    }
};
#define RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGSMRTDEV_MEMMAP_H
