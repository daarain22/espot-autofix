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

/*****************************************************************************************************************/
/* Includes                                                                                                      */
/*****************************************************************************************************************/

#include "rba_IoSigIfAdapt_PwmIn.h"

#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE == STD_ON)
#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK > 0)

#define  RBA_IOSIGIFADAPT_START_SEC_CONST_32
#include RBA_IOSIGIFADAPT_MEMMAP_H

CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TerrMin_cu32 = 8000uL;
CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TerrMax_cu32 = 14000uL;
CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TinitMin_cu32 = 860000uL;
CONST(uint32, RBA_IOSIGIFADAPT_CONST_32) rba_IoSigIfAdapt_IcuMok_Cfg_TinitMax_cu32 = 980000uL;

#define  RBA_IOSIGIFADAPT_STOP_SEC_CONST_32
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H

VAR(rba_IoSigIfAdapt_IcuMok_Cfg_tcst, RBA_IOSIGIFADAPT_CONFIG_DATA_UNSPECIFIED)rba_IoSigIfAdapt_IcuMok_CfgData_cast[RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK] =
{
};

#define  RBA_IOSIGIFADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H


#define  RBA_IOSIGIFADAPT_START_SEC_CALLOUT_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#define  RBA_IOSIGIFADAPT_STOP_SEC_CALLOUT_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_NUM_MOK */

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Ini(void)
{
}

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H


#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE */
