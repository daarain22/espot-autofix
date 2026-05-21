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

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/
#ifndef RBA_IODIAGPS_PBCFG_H
#define RBA_IODIAGPS_PBCFG_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_NUM_CONFIGSETS                             1
#define rba_IoDiagPs_Config                                     rba_IoDiagPs_ConfigSet_4Cyl


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
/* Extern declarations of post-build config set ID */
#define RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPS_MEMMAP_H
extern CONST( rba_IoDiagPs_ConfigType, RBA_IODIAGPS_CONST_8 ) rba_IoDiagPs_ConfigSet_4Cyl;
#define RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPS_MEMMAP_H

/* Extern declarations of post-build data sets */
#define RBA_IODIAGPS_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
extern CONST( rba_IoDiagPs_xPbConfig_tst, RBA_IODIAGPS_CONST_UNSPECIFIED ) rba_IoDiagPs_ConfigSet_cast[ RBA_IODIAGPS_NUM_CONFIGSETS ];
#define RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

#endif /* RBA_IODIAGPS_PBCFG_H */

/*
*! @}
*/
