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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
 </RBHead>*/

#ifndef RBA_IODIAGHBR_PBCFG_H
#define RBA_IODIAGHBR_PBCFG_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHbr.h"


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
#define RBA_IODIAGHBR_CONFIGSETCOUNT                            1
#define rba_IoDiagHbr_Config                                    rba_IoDiagHbr_ConfigSet_4Cyl


/*
**********************************************************************************************************************
* Configuration data (constants)
**********************************************************************************************************************
*/

/* Extern declarations of post-build config set ID */
#define RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGHBR_MEMMAP_H
extern CONST(rba_IoDiagHbr_ConfigType, RBA_IODIAGHBR_CONST_8) rba_IoDiagHbr_ConfigSet_4Cyl;
#define RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IODIAGHBR_MEMMAP_H

/* Extern declarations of post-build data sets */
#define RBA_IODIAGHBR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
extern CONST(rba_IoDiagHbr_PbConfig_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED)
rba_IoDiagHbr_ConfigSet_cast [RBA_IODIAGHBR_CONFIGSETCOUNT];
#define RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H


#endif /* RBA_IODIAGHBR_PBCFG_H */

