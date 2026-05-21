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
 *! \rba_comp rba_IoDiagAdapt
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "pmd.h"
#include "rba_IoDiagAdapt_Pmd_Cfg.h"



/*
 **********************************************************************************************************************
 * Configuration data (constant)
 **********************************************************************************************************************
*/
#define RBA_IODIAGADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGADAPT_MEMMAP_H
CONST(Pmd_SignalInfo_t, RBA_IODIAGADAPT_CONST_UNSPECIFIED) Pmd_SignalInfo_cast[ RBA_IODIAGADAPT_PMD_SIGNAL_COUNT ] =
{
    { /* rba_IoExtCj135_HtrCtrl0 */
        0,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_CDRV
    },
    { /* A_S_EKPR */
        3,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* A_S_LDP */
        4,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* EMDmp0_O_D */
        23,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* EMDmp1_O_D */
        24,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* HEGO_adS2B1HtrPs */
        29,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* OILPCTL_O_D */
        30,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* P_LBK */
        33,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* P_SUV */
        34,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* SCtPmp2_O_D */
        35,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* Stm_PwrStg1 */
        37,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* Stm_PwrStg2 */
        38,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO
    },
    { /* EngSpd_O_P */
        0,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM
    },
    { /* Fan0_O_P */
        1,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM
    },
    { /* KPE_O_P */
        2,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM
    },
    { /* P_TEV */
        3,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM
    },
    { /* PortPhaIntkB1 */
        4,
        RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM
    }
};
#define RBA_IODIAGADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGADAPT_MEMMAP_H

//! @}
