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

#include "rba_IoSigHbr.h"

#include "rba_IoExtL9959.h"
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_Hbr.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGHBR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGHBR_MEMMAP_H


// Array of descriptors of all signals used in data set "rba_IoSigHbr_ConfigSet_4Cyl"
static const rba_IoSigHbr_SignalConfig_tst rba_IoSigHbr_ConfigSet_4CylSignalDescs_acst[2] =
{
    {
        // Signal "ThrVlv_O_T_B1"
        RBA_IOSIGHBR_CFG_DEVICE_TYPE_L9959,
        rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_ThrVlv_O_T_B1,
        FALSE,
        FALSE
    },
    {
        // Signal "TrbCh_O_T_B1"
        RBA_IOSIGHBR_CFG_DEVICE_TYPE_L9959,
        rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_TrbCh_O_T_B1,
        FALSE,
        FALSE
    }
};


const rba_IoSigHbr_ConfigType rba_IoSigHbr_ConfigSet_4Cyl =
{
    &rba_IoSigHbr_ConfigSet_4CylSignalDescs_acst[0]
};


#define  RBA_IOSIGHBR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGHBR_MEMMAP_H

