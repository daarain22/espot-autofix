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
#ifndef RBA_IODIAGADAPT_PMD_CFG_H
#define RBA_IODIAGADAPT_PMD_CFG_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagAdapt_Pmd.h"
#include "rba_IoDiagAdapt_Prv.h"


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* PMD signal defines (for use in rba_IoDiagAdapt_dekon.h) */
#define rba_IoDiagAdapt_PmdSignal_rba_IoExtCj135_HtrCtrl0       0
#define rba_IoDiagAdapt_PmdSignal_A_S_EKPR                      1
#define rba_IoDiagAdapt_PmdSignal_A_S_LDP                       2
#define rba_IoDiagAdapt_PmdSignal_EMDmp0_O_D                    3
#define rba_IoDiagAdapt_PmdSignal_EMDmp1_O_D                    4
#define rba_IoDiagAdapt_PmdSignal_HEGO_adS2B1HtrPs              5
#define rba_IoDiagAdapt_PmdSignal_OILPCTL_O_D                   6
#define rba_IoDiagAdapt_PmdSignal_P_LBK                         7
#define rba_IoDiagAdapt_PmdSignal_P_SUV                         8
#define rba_IoDiagAdapt_PmdSignal_SCtPmp2_O_D                   9
#define rba_IoDiagAdapt_PmdSignal_Stm_PwrStg1                   10
#define rba_IoDiagAdapt_PmdSignal_Stm_PwrStg2                   11
#define rba_IoDiagAdapt_PmdSignal_EngSpd_O_P                    12
#define rba_IoDiagAdapt_PmdSignal_Fan0_O_P                      13
#define rba_IoDiagAdapt_PmdSignal_KPE_O_P                       14
#define rba_IoDiagAdapt_PmdSignal_P_TEV                         15
#define rba_IoDiagAdapt_PmdSignal_PortPhaIntkB1                 16

/* PMD signal information defines */
#define RBA_IODIAGADAPT_PMD_SIGNAL_COUNT                        17

/*
 **********************************************************************************************************************
 * Configuration data (constant)
 **********************************************************************************************************************
*/
#define RBA_IODIAGADAPT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGADAPT_MEMMAP_H
extern CONST( Pmd_SignalInfo_t, RBA_IODIAGADAPT_CONST_UNSPECIFIED ) Pmd_SignalInfo_cast[ RBA_IODIAGADAPT_PMD_SIGNAL_COUNT ];
#define RBA_IODIAGADAPT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGADAPT_MEMMAP_H


#endif /* RBA_IODIAGADAPT_PMD_CFG_H */

/*
*! @}
*/
