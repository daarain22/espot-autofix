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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"
#include "rba_IoDiagPwr_Prv.h"

#include "rba_IoExtCy327.h"
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


/*
 **********************************************************************************************************************
 * Configuration data (constants)
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
CONST(rba_IoDiagPwr_SigCfgMrly_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) \
    rba_IoDiagPwr_DiagSignalConfigMrly_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY] =
{
    { /* index 0 - entry used for call with signal w/o diagnosis configured */
        &rba_IoDiagPwr_DummyDeviceInterfaceMrly_cst,
        0,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        0x00u
    },
    { /* index 1 - rba_IoSigPwr_SignalMrly - rba_IoDiagPwr_ConfigSet_4Cyl */
        &rba_IoExtCy327_MrlyDiagInterface_cst, /* Device: CY327 */
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalMrly_rba_IoSigPwr_SignalMrly,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        0x00u
    }
};
CONST(rba_IoDiagPwr_SigCfgVltSply_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) \
    rba_IoDiagPwr_DiagSignalConfigVltSply_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY] =
{
    { /* index 0 - entry used for call with signal w/o diagnosis configured */
        &rba_IoDiagPwr_DummyDeviceInterfaceVltSply_cst,
        0,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        0x00u
    },
    { /* index 1 - rba_IoExtCy327_SignalVltSply_GS1 - rba_IoDiagPwr_ConfigSet_4Cyl */
        &rba_IoExtCy327_VltSplyDiagInterface_cst, /* Device: CY327 */
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS1,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        0x00u
    },
    { /* index 2 - rba_IoExtCy327_SignalVltSply_GS2 - rba_IoDiagPwr_ConfigSet_4Cyl */
        &rba_IoExtCy327_VltSplyDiagInterface_cst, /* Device: CY327 */
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS2,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        0x00u
    },
    { /* index 3 - rba_IoExtCy327_SignalVltSply_GS3 - rba_IoDiagPwr_ConfigSet_4Cyl */
        &rba_IoExtCy327_VltSplyDiagInterface_cst, /* Device: CY327 */
        rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS3,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        RBA_IODIAGPWR_CONF_NO_DEM_EVENT,
        0x00u
    }
};
#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
VAR(rba_IoDiagPwr_SigValMrly_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPwr_MrlyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY];
VAR(rba_IoDiagPwr_SigValVltSply_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPwr_VltSplyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY];
#define RBA_IODIAGPWR_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H


/*
*! @}
*/
