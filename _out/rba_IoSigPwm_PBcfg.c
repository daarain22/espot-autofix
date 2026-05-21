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


#include "rba_IoExtCj950.h"
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_Pwm.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Postbuild Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define RBA_IOSIGPWM_START_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H
// Index of data set "rba_IoSigPwm_ConfigSet_4Cyl"
const rba_IoSigPwm_ConfigType rba_IoSigPwm_ConfigSet_4Cyl = 0;
#define RBA_IOSIGPWM_STOP_SEC_CONFIG_DATA_POSTBUILD_8
#include RBA_IOSIGPWM_CFG_MEMMAP_H

#define  RBA_IOSIGPWM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H


// Array of descriptors of all signals used in data set "rba_IoSigPwm_ConfigSet_4Cyl"
static const rba_IoSigPwm_SignalConfig_tst rba_IoSigPwm_ConfigSet_4CylSignalDescs_acst[RBA_IOSIGPWM_CFG_NUM_SIGNALS] =
{
    {
        // Signal "EngSpd_O_P"
        RBA_IOSIGPWM_CFG_DEVICE_TYPE_CJ950,
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_EngSpd_O_P
    },
    {
        // Signal "Fan0_O_P"
        RBA_IOSIGPWM_CFG_DEVICE_TYPE_CJ950,
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_Fan0_O_P
    },
    {
        // Signal "KPE_O_P"
        RBA_IOSIGPWM_CFG_DEVICE_TYPE_CJ950,
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_KPE_O_P
    },
    {
        // Signal "P_TEV"
        RBA_IOSIGPWM_CFG_DEVICE_TYPE_CJ950,
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_P_TEV
    },
    {
        // Signal "PortPhaIntkB1"
        RBA_IOSIGPWM_CFG_DEVICE_TYPE_CJ950,
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_PortPhaIntkB1
    },
    {
        // Signal "PortPhaOutlB1"
        RBA_IOSIGPWM_CFG_DEVICE_TYPE_NULL,
        rba_IoExtNullConf_rba_IoExtNull_SignalPwm_PortPhaOutlB1
    }
};

// Array with all configured post build data sets
const rba_IoSigPwm_PbConfig_tst rba_IoSigPwm_PbConfigTable_ast[RBA_IOSIGPWM_NUM_CONFIGSETS] =
{
    {
        rba_IoSigPwm_ConfigSet_4CylSignalDescs_acst
    }
};


#define  RBA_IOSIGPWM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGPWM_CFG_MEMMAP_H

