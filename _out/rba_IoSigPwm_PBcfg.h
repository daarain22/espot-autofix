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

#ifndef RBA_IOSIGPWM_PBCFG_H
#define RBA_IOSIGPWM_PBCFG_H

/*
 **********************************************************************************************************************
 * Defines
 **********************************************************************************************************************
*/

// Number of different post-build data sets
#define RBA_IOSIGPWM_NUM_CONFIGSETS                             1

// Additional post-build data set initialization structures
#define rba_IoSigPwm_Config                                     rba_IoSigPwm_ConfigSet_4Cyl
/*
 **********************************************************************************************************************
 * Postbuild Configuration data
 **********************************************************************************************************************
*/

// Extern declarations of post-build data sets
#define RBA_IOSIGPWM_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H
extern const rba_IoSigPwm_ConfigType rba_IoSigPwm_ConfigSet_4Cyl;
#define RBA_IOSIGPWM_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H

// Extern declarations of post-build data sets
#define  RBA_IOSIGPWM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H
extern const rba_IoSigPwm_PbConfig_tst rba_IoSigPwm_PbConfigTable_ast[RBA_IOSIGPWM_NUM_CONFIGSETS];
#define  RBA_IOSIGPWM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

#endif

