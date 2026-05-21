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

#include "rba_IoSigPwr.h"

#include "rba_IoExtCj950.h"
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtL9959.h"
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGPWR_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H

// Array of descriptors for all PVMT signals used in data set "rba_IoSigPwr_ConfigSet_4Cyl"
static const rba_IoSigPwr_PvmtSignalConfig_tst rba_IoSigPwr_ConfigSet_4Cyl_SignalDescsPvmt_acst[1] =
{
    {
        // Signal rba_IoSigPwr_SignalPvmtMain (main PVMT signal)
        rba_IoExtL9959Conf_rba_IoExtL9959_SignalPvmt_rba_IoSigPwr_SignalPvmtMain,
        RBA_IOSIGPWR_CFG_PVMT_DEVICE_TYPE_L9959,
    }
};


// Configuration for data set "rba_IoSigPwr_ConfigSet_4Cyl"
static const rba_IoSigPwr_SensSplySignalConfig_tst rba_IoSigPwr_ConfigSet_4Cyl_SensSply_acst[RBA_IOSIGPWR_NUM_VLTSPLY_4CYL] =
{
    {
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS1,
        RBA_IOSIGPWR_CFG_SENSSPLY_DEVICE_CY327
    },
    {
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS2,
        RBA_IOSIGPWR_CFG_SENSSPLY_DEVICE_CY327
    },
    {
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS3,
        RBA_IOSIGPWR_CFG_SENSSPLY_DEVICE_CY327
    }
};
// Configuration for data set "rba_IoSigPwr_ConfigSet_4Cyl"
const rba_IoSigPwr_ConfigType rba_IoSigPwr_ConfigSet_4Cyl =
{
    rba_IoSigPwr_ConfigSet_4Cyl_SensSply_acst,
    rba_IoSigPwr_ConfigSet_4Cyl_SignalDescsPvmt_acst,
    1
};


#define  RBA_IOSIGPWR_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOSIGPWR_CFG_MEMMAP_H
