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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuIcu.h"
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_Icu.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Rte_rba_IoSigIcu.h"
#include "rba_IoSigIcu_Cfg_Cbk.h"
#include "Icu_Cbk.h"

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define RBA_IOSIGICU_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGICU_CFG_MEMMAP_H
// Index of data set "rba_IoSigIcu_ConfigSet_4Cyl"
const rba_IoSigIcu_ConfigType rba_IoSigIcu_ConfigSet_4Cyl = 0;
#define RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGICU_CFG_MEMMAP_H

#define  RBA_IOSIGICU_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H


// Array of descriptors of all signals used in data set "rba_IoSigIcu_ConfigSet_4Cyl"
static const rba_IoSigIcu_SignalConfig_tst rba_IoSigIcu_ConfigSet_4CylSignalDescs_acst[RBA_IOSIGICU_CFG_NUM_SIGNALS] =
{
    {
        // Signal "AirCClnt_I_P"
        RBA_IOSIGICU_CFG_DEVICE_TYPE_NULL,
        rba_IoExtNullConf_rba_IoExtNull_SignalIcu_AirCClnt_I_P
    },
    {
        // Signal "AltIO_I_P"
        RBA_IOSIGICU_CFG_DEVICE_TYPE_NULL,
        rba_IoExtNullConf_rba_IoExtNull_SignalIcu_AltIO_I_P
    },
    {
        // Signal "E_F_FETH"
        RBA_IOSIGICU_CFG_DEVICE_TYPE_ICU,
        rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_E_F_FETH
    },
    {
        // Signal "E_F_HFM1"
        RBA_IOSIGICU_CFG_DEVICE_TYPE_ICU,
        rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_E_F_HFM1
    },
    {
        // Signal "E_T_TAB1"
        RBA_IOSIGICU_CFG_DEVICE_TYPE_NULL,
        rba_IoExtNullConf_rba_IoExtNull_SignalIcu_E_T_TAB1
    },
    {
        // Signal "GbxNPos_I_P"
        RBA_IOSIGICU_CFG_DEVICE_TYPE_ICU,
        rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_GbxNPos_I_P
    }
};

// Array with all configured post build data sets
const rba_IoSigIcu_PbConfig_tst rba_IoSigIcu_PbConfigTable_ast[RBA_IOSIGICU_NUM_CONFIGSETS] =
{
    {
        rba_IoSigIcu_ConfigSet_4CylSignalDescs_acst
    }
};


#define  RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGICU_CFG_MEMMAP_H

#define  RBA_IOSIGICU_START_SEC_CALLOUT_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H

// There is no Callback function
#define  RBA_IOSIGICU_STOP_SEC_CALLOUT_CODE
#include RBA_IOSIGICU_CFG_MEMMAP_H


