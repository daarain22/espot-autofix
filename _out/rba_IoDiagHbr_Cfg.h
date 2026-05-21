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

#ifndef RBA_IODIAGHBR_CFG_H
#define RBA_IODIAGHBR_CFG_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHbr_Types.h"


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

/* Software versions */
#define RBA_IODIAGHBR_SW_MAJOR_VERSION                          6
#define RBA_IODIAGHBR_SW_MINOR_VERSION                          14
#define RBA_IODIAGHBR_SW_PATCH_VERSION                          0

/* Name of the file containing the memory mapping for this module */
#define RBA_IODIAGHBR_MEMMAP_H "rba_IoDiagHbr_Cfg_MemMap.h"

/* Enables the component */
#define RBA_IODIAGHBR_CFG_MODULE_ACTIVE        STD_ON

/* Enables/disables the version info API */
#define RBA_IODIAGHBR_VERSION_INFO_API                          STD_ON

/* Enables/disables the development error detection functionality */
#define RBA_IODIAGHBR_DEV_ERROR_DETECT                          STD_ON

/* Defines */
#define RBA_IODIAGHBR_NUM_SIGNALS                               2
#define RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES                      3


/*
**********************************************************************************************************************
* Configuration data (constants)
**********************************************************************************************************************
*/
#define RBA_IODIAGHBR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
extern CONST(rba_IoDiagHbr_SigCfg_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED)
rba_IoDiagHbr_DiagSignalConfig_cast[RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES];
#define RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H


#endif /* RBA_IODIAGHBR_CFG_H */


