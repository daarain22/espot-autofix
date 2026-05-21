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

#ifndef RBA_IODIAGSMRTDEV_PBCFG_H
#define RBA_IODIAGSMRTDEV_PBCFG_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagSmrtDev.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_IODIAGSMRTDEV_NUM_CONFIGSETS                        1
#define rba_IoDiagSmrtDev_Config                                rba_IoDiagSmrtDev_ConfigSet_4Cyl

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/* Extern declarations of post-build config set ID */
#define RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGSMRTDEV_MEMMAP_H
extern CONST( rba_IoDiagSmrtDev_ConfigType, RBA_IODIAGSMRTDEV_CONST_8 ) rba_IoDiagSmrtDev_ConfigSet_4Cyl;
#define RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGSMRTDEV_MEMMAP_H

/* Extern declarations of post-build data sets */
#define RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGSMRTDEV_MEMMAP_H
extern CONST( rba_IoDiagSmrtDev_xPbConfig_tst, RBA_IODIAGSMRTDEV_CONST_UNSPECIFIED ) rba_IoDiagSmrtDev_ConfigSet_cast[ RBA_IODIAGSMRTDEV_NUM_CONFIGSETS ];
#define RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGSMRTDEV_MEMMAP_H

#endif /* RBA_IODIAGSMRTDEV_PBCFG_H */
