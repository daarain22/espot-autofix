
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
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoSigFsc_Prv.h"

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)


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


const rba_IoSigFsc_ConfigType rba_IoSigFsc_ConfigSet_4Cyl = 0;

#define RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_16
#include "rba_IoSigFsc_Cfg_MemMap.h"

#define  RBA_IOSIGFSC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

const rba_IoSigFsc_Prv_PbConfig_tst * const rba_IoSigFsc_Prv_IdArray_acpcst[RBA_IOSIGFSC_NR_OF_CONFIGSETS] =
{
    &rba_IoSigFsc_Prv_0_PbConfig_cst
};

const rba_IoSigFsc_Prv_PbConfig_tst rba_IoSigFsc_Prv_0_PbConfig_cst =
{
    &rba_IoSigFsc_Prv_0_HwConfig_cau8[0]
};

const uint8 rba_IoSigFsc_Prv_0_HwConfig_cau8[RBA_IOSIGFSC_NR_OF_HWCONFIG] =
{
    1,
    0,
    0,
    4,
    1,
    0,
    1,
    0
};

#define  RBA_IOSIGFSC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

#endif

