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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/
#ifndef RBA_IODIAGPWR_PBCFG_H
#define RBA_IODIAGPWR_PBCFG_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_NUM_CONFIGSETS                            1
#define rba_IoDiagPwr_Config                                    rba_IoDiagPwr_ConfigSet_4Cyl


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
/* Extern declarations of post-build config set ID */
#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPWR_MEMMAP_H
extern CONST( rba_IoDiagPwr_ConfigType, RBA_IODIAGPWR_CONST_8 ) rba_IoDiagPwr_ConfigSet_4Cyl;
#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGPWR_MEMMAP_H

/* Extern declarations of post-build data sets */
#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
extern CONST( rba_IoDiagPwr_xPbConfig_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED ) rba_IoDiagPwr_ConfigSet_cast[ RBA_IODIAGPWR_NUM_CONFIGSETS ];
#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H


#endif /* RBA_IODIAGPWR_PBCFG_H */

/*
*! @}
*/
