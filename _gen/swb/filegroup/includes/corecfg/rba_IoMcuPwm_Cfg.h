/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
</RBHead>*/

#ifndef RBA_IOMCUPWM_CFG_H
#define RBA_IOMCUPWM_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "Pwm.h"
#if (!defined(PWM_AR_RELEASE_MAJOR_VERSION) || \
        (PWM_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PWM_AR_RELEASE_MINOR_VERSION) || \
        (PWM_AR_RELEASE_MINOR_VERSION != RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOMCUPWM_MEMMAP_H                   "Pwm_Cfg_MemMap.h"

#define RBA_IOMCUPWM_CFG_VERSION_INFO_API STD_ON
#define RBA_IOMCUPWM_CFG_DEV_ERROR_DETECT STD_ON


#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_KPE_O_P              PwmConf_PwmChannel_KPE_O_P
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_TrbCh_O_T_B1         PwmConf_PwmChannel_TrbCh_O_T_B1
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_Adc_Trigger_Background PwmConf_PwmChannel_Adc_Trigger_Background
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_PortPhaIntkB1        PwmConf_PwmChannel_PortPhaIntkB1
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_EngSpd_O_P           PwmConf_PwmChannel_EngSpd_O_P
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_rba_IoExtCj135_Clock PwmConf_PwmChannel_rba_IoExtCj135_Clock
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_Fan0_O_P             PwmConf_PwmChannel_Fan0_O_P
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_ThrVlv_O_T_B1        PwmConf_PwmChannel_ThrVlv_O_T_B1
#define rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_P_TEV                PwmConf_PwmChannel_P_TEV


#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
