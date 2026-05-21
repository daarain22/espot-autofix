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
#ifndef RBA_IODIAGPWR_CFG_H
#define RBA_IODIAGPWR_CFG_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr_Types.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Software versions */
#define RBA_IODIAGPWR_SW_MAJOR_VERSION                          6
#define RBA_IODIAGPWR_SW_MINOR_VERSION                          7
#define RBA_IODIAGPWR_SW_PATCH_VERSION                          0

#define RBA_IODIAGPWR_MEMMAP_H "rba_IoDiagPwr_Cfg_MemMap.h"

/* Enables the component */
#define RBA_IODIAGPWR_CFG_MODULE_ACTIVE        STD_ON

/* Enables/disables the version info API */
#define RBA_IODIAGPWR_VERSION_INFO_API                          STD_ON

/* Enables/disables the development error detection functionality */
#define RBA_IODIAGPWR_DEV_ERROR_DETECT                          STD_ON

/* Defines */
#define RBA_IODIAGPWR_NUM_SIGNALS_VLTSPLY                       3u
#define RBA_IODIAGPWR_NUM_SIGNALS_MRLY                          1u
#define RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY                 2
#define RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY              4



/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
extern CONST(rba_IoDiagPwr_SigCfgMrly_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) rba_IoDiagPwr_DiagSignalConfigMrly_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY];
extern CONST(rba_IoDiagPwr_SigCfgVltSply_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) rba_IoDiagPwr_DiagSignalConfigVltSply_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY];
#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
extern VAR(rba_IoDiagPwr_SigValMrly_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPwr_MrlyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY];
extern VAR(rba_IoDiagPwr_SigValVltSply_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPwr_VltSplyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY];
#define RBA_IODIAGPWR_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H


#endif /* RBA_IODIAGPWR_CFG_H */

/*
*! @}
*/
