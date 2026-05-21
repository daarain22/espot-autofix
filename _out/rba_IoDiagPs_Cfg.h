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
#ifndef RBA_IODIAGPS_CFG_H
#define RBA_IODIAGPS_CFG_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs_Types.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Software versions */
#define RBA_IODIAGPS_SW_MAJOR_VERSION                           6
#define RBA_IODIAGPS_SW_MINOR_VERSION                           17
#define RBA_IODIAGPS_SW_PATCH_VERSION                           0

#define RBA_IODIAGPS_MEMMAP_H "rba_IoDiagPs_Cfg_MemMap.h"

/* Enables the component */
#define RBA_IODIAGPS_CFG_MODULE_ACTIVE        STD_ON

/* Enables/disables the version info API */
#define RBA_IODIAGPS_VERSION_INFO_API                           STD_ON

/* Enables/disables the development error detection functionality */
#define RBA_IODIAGPS_DEV_ERROR_DETECT                           STD_ON

/* Enables/disables signal routing for Dio signals */
#define RBA_IODIAGPS_CFG_SIGDIO_CALIBRATION_SUPPORT             STD_OFF

/* Enables/disables signal routing for Pwm signals */
#define RBA_IODIAGPS_CFG_SIGPWM_CALIBRATION_SUPPORT             STD_OFF

/* Defines */
#define RBA_IODIAGPS_NUM_SIGNALS_PWM                            6
#define RBA_IODIAGPS_NUM_SIGNALS_DIO                            41
#define RBA_IODIAGPS_NUM_SIGNALS_CDRV                           1
#define RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO                   12
#define RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM                   6
#define RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV                  2

/* Cdrv signal defines */
#define rba_IoDiagPsConf_rba_IoDiagPs_SignalCdrv_rba_IoExtCj135_HtrCtrl0 0



/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
extern CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) rba_IoDiagPs_DiagSignalConfigDio_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO];
extern CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) rba_IoDiagPs_DiagSignalConfigPwm_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM];
extern CONST(rba_IoDiagPs_SigCfgCdrv_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) rba_IoDiagPs_DiagSignalConfigCdrv_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV];
#define RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
extern VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPs_DioDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO];
extern VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPs_PwmDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM];
extern VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPs_CdrvDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV];
#define RBA_IODIAGPS_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

#endif /* RBA_IODIAGPS_CFG_H */

/*
*! @}
*/
