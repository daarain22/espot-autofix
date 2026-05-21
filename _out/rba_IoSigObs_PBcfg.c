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

#include "rba_IoSigObs.h"

#include "rba_IoExtNull_Obs.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtSmp480.h"
#if (!defined(RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTSMP480_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTSMP480_AR_RELEASE_MINOR_VERSION != RBA_IOSIGOBS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------
#if (RBA_IOSIGOBS_CFG_MODULE_ACTIVE == STD_ON)


#define  RBA_IOSIGOBS_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGOBS_CFG_MEMMAP_H

// Array of descriptors for all signals used in data set "rba_IoSigObs_ConfigSet_4Cyl"
static const rba_IoSigObs_SignalConfig_tst rba_IoSigObs_ConfigSet_4Cyl_SignalDescs_acst[RBA_IOSIGOBS_NUM_SIGNALS] =
{
    {
        // Signal I_D_PENV
        &rba_IoExtSmp480_Interface_cst,
        rba_IoSigObs_Pres_e,
        rba_IoSigObs_OneToOne_e,
        rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_PENV
    },
    {
        // Signal I_D_PENV_Plaus
        &rba_IoExtSmp480_Interface_cst,
        rba_IoSigObs_Pres_e,
        rba_IoSigObs_OneToOne_e,
        rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_PENV_Plaus
    },
    {
        // Signal I_D_TECU
        &rba_IoExtSmp480_Interface_cst,
        rba_IoSigObs_Temp_e,
        rba_IoSigObs_OneToOne_e,
        rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_TECU
    },
    {
        // Signal I_D_TECU_Plaus
        &rba_IoExtSmp480_Interface_cst,
        rba_IoSigObs_Temp_e,
        rba_IoSigObs_OneToOne_e,
        rba_IoExtSmp480Conf_rba_IoExtSmp480_SignalObs_I_D_TECU_Plaus
    }
};

// Configuration for data set "rba_IoSigObs_ConfigSet_4Cyl"
const rba_IoSigObs_ConfigType rba_IoSigObs_ConfigSet_4Cyl =
{
    rba_IoSigObs_ConfigSet_4Cyl_SignalDescs_acst
};

#define  RBA_IOSIGOBS_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGOBS_CFG_MEMMAP_H


#endif
