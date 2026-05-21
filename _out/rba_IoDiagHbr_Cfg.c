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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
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
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHbr.h"
#include "rba_IoDiagHbr_Prv.h"

#include "rba_IoExtL9959.h"
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoExtNull_IoDiagHbr.h"
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTNULL_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/*
**********************************************************************************************************************
* Variable
**********************************************************************************************************************
*/
/* Runtime diagnosis data */
#define  RBA_IODIAGHBR_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
rba_IoDiagHbr_SigDiagData_tst rba_IoDiagHbr_SigDiagData_ast [RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES];
#define  RBA_IODIAGHBR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H


/*
**********************************************************************************************************************
* Configuration data (constants)
**********************************************************************************************************************
*/
#define RBA_IODIAGHBR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
CONST(rba_IoDiagHbr_SigCfg_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED) rba_IoDiagHbr_DiagSignalConfig_cast[RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES] =
{
    { /* index 0 - entry used for call with signal w/o diagnosis configured */
        &rba_IoDiagHbr_DummyDeviceInterface_st,
        0,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        0x00
    },
    { /* index 1 - ThrVlv_O_T_B1(0) - rba_IoDiagHbr_ConfigSet_4Cyl */
        &rba_IoExtL9959_DiagInterface_cst, /* Device: L9959 */
        rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_ThrVlv_O_T_B1,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        0x00
    },
    { /* index 2 - TrbCh_O_T_B1(1) - rba_IoDiagHbr_ConfigSet_4Cyl */
        &rba_IoExtL9959_DiagInterface_cst, /* Device: L9959 */
        rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_TrbCh_O_T_B1,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        RBA_IODIAGHBR_CONF_NO_DEM_EVENT,
        0x00
    }
};
#define RBA_IODIAGHBR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H

