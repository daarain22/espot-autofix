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

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"
#include "rba_IoDiagPs_Prv.h"

#include "rba_IoExtCj135_HtrStgDiag.h"
/* No AUTOSAR version check for the previous header due to use for Cdrv signals */
#include "rba_IoExtCj950.h"
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_IoDiagPs.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


/*
 **********************************************************************************************************************
 * Configuration data (constants)
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \
    rba_IoDiagPs_DiagSignalConfigDio_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO] =
{
    { /* index 0 - entry used for call with signal w/o diagnosis configured */
        &rba_IoDiagPs_DummyDeviceInterfaceDio_cst,
        0,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u
    },
    { /* index 1 - A_S_EKPR - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_EKPR,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 2 - A_S_LDP - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_LDP,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 3 - EMDmp0_O_D - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp0_O_D,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 4 - EMDmp1_O_D - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp1_O_D,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 5 - HEGO_adS2B1HtrPs - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_HEGO_adS2B1HtrPs,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 6 - OILPCTL_O_D - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_OILPCTL_O_D,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 7 - P_LBK - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_LBK,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 8 - P_SUV - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_SUV,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 9 - SCtPmp2_O_D - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_SCtPmp2_O_D,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 10 - Stm_PwrStg1 - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg1,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_NO_TSTPLS | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 11 - Stm_PwrStg2 - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_DioDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg2,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_NO_TSTPLS | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    }
};
CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \
    rba_IoDiagPs_DiagSignalConfigPwm_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM] =
{
    { /* index 0 - entry used for call with signal w/o diagnosis configured */
        &rba_IoDiagPs_DummyDeviceInterfacePwm_cst,
        0,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u
    },
    { /* index 1 - EngSpd_O_P - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_PwmDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_EngSpd_O_P,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 2 - Fan0_O_P - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_PwmDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_Fan0_O_P,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 3 - KPE_O_P - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_PwmDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_KPE_O_P,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 4 - P_TEV - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_PwmDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_P_TEV,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    },
    { /* index 5 - PortPhaIntkB1 - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj950_PwmDiagInterface_cst, /* Device: CJ950 */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_PortPhaIntkB1,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    }
};
CONST(rba_IoDiagPs_SigCfgCdrv_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \
    rba_IoDiagPs_DiagSignalConfigCdrv_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV] =
{
    { /* index 0 - entry used for call with signal w/o diagnosis configured */
        &rba_IoDiagPs_DummyDeviceInterfaceCdrv_cst,
        0,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u
    },
    { /* index 1 - rba_IoExtCj135_HtrCtrl0 - rba_IoDiagPs_ConfigSet_4Cyl */
        &rba_IoExtCj135_Cdrv_st, /* Device: CJ135 */
        rba_IoExtCj135Conf_rba_IoExtCj135_SignalCdrv_rba_IoExtCj135_HtrCtrl0,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        RBA_IODIAGPS_CONF_NO_DEM_EVENT,
        0x00u | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN
    }
};
#define RBA_IODIAGPS_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPs_DioDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO];
VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPs_PwmDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM];
VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) rba_IoDiagPs_CdrvDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV];
#define RBA_IODIAGPS_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

/*
*! @}
*/
