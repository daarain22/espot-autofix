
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

#ifndef RBA_IOSIGFSC_PBCFG_H
#define RBA_IOSIGFSC_PBCFG_H

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Defines
 **********************************************************************************************************************
*/
#define RBA_IOSIGFSC_NR_OF_CONFIGSETS                                1
#define RBA_IOSIGFSC_NR_OF_HWCONFIG                                  8

#define rba_IoSigFsc_Config_4Cyl                                     rba_IoSigFsc_ConfigSet_4Cyl
#define rba_IoSigFsc_Config                                          rba_IoSigFsc_ConfigSet_4Cyl


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Configuration data
 **********************************************************************************************************************
*/
#define RBA_IOSIGFSC_START_SEC_CONFIG_DATA_POSTBUILD_16
#include "rba_IoSigFsc_Cfg_MemMap.h"


extern const rba_IoSigFsc_ConfigType rba_IoSigFsc_ConfigSet_4Cyl;

#define RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_16
#include "rba_IoSigFsc_Cfg_MemMap.h"

#define  RBA_IOSIGFSC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

extern const rba_IoSigFsc_Prv_PbConfig_tst * const rba_IoSigFsc_Prv_IdArray_acpcst[RBA_IOSIGFSC_NR_OF_CONFIGSETS];

extern const rba_IoSigFsc_Prv_PbConfig_tst rba_IoSigFsc_Prv_0_PbConfig_cst;

extern const uint8 rba_IoSigFsc_Prv_0_HwConfig_cau8[RBA_IOSIGFSC_NR_OF_HWCONFIG];

#define  RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

#endif

#endif

