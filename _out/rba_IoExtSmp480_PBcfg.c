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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480_Prv.h"

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

// Array of descriptors for all signals used in data set "rba_IoExtSmp480_ConfigSet_4Cyl"
const rba_IoExtSmp480_SignalConfig_tst rba_IoExtSmp480_ConfigSet_4Cyl_SignalDescs_acst[RBA_IOEXTSMP480_CFG_NUM_SIGNALS] =
{
    {
        // Signal I_D_PENV
        rba_IoSigObs_Pres_e,
        0
    },
    {
        // Signal I_D_PENV_Plaus
        rba_IoSigObs_Pres_e,
        0
    },
    {
        // Signal I_D_TECU
        rba_IoSigObs_Temp_e,
        0
    },
    {
        // Signal I_D_TECU_Plaus
        rba_IoSigObs_Temp_e,
        0
    },
};

// Array of descriptors for all devices used in data set "rba_IoExtSmp480_ConfigSet_4Cyl"
const rba_IoExtSmp480_DeviceConfig_tst rba_IoExtSmp480_ConfigSet_4Cyl_DeviceDescs_acst[1] =
{
    {
        // Device SMP480_01
        RBA_IOEXTSMP480_CFG_SMP480_01
    },
};

// Array with all configured post build data sets
const rba_IoExtSmp480_PbConfig_tst rba_IoExtSmp480_PbConfigTable_ast[RBA_IOEXTSMP480_NUM_CONFIGSETS] =
{
    {
        // Configuration for data set "rba_IoExtSmp480_ConfigSet_4Cyl"
        rba_IoExtSmp480_ConfigSet_4Cyl_SignalDescs_acst,
        rba_IoExtSmp480_ConfigSet_4Cyl_DeviceDescs_acst,
        1    
    }
};

// indexes of config-sets
// 4Cyl post-build config set
const rba_IoExtSmp480_ConfigType rba_IoExtSmp480_ConfigSet_4Cyl = 0;

#define  RBA_IOEXTSMP480_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
