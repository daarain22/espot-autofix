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

#ifndef RBA_IOSIGIFADAPT_CFG_PWMOUT_H
#define RBA_IOSIGIFADAPT_CFG_PWMOUT_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "Std_Types.h"


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

#define RBA_IOSIGIFADAPT_CFG_PWMOUT_ACTIVE       STD_ON

// Signal names
#define EngSpd_O_P                               rba_IoSigPwmConf_rba_IoSigPwm_Signal_EngSpd_O_P
#define Fan0_O_P                                 rba_IoSigPwmConf_rba_IoSigPwm_Signal_Fan0_O_P
#define KPE_O_P                                  rba_IoSigPwmConf_rba_IoSigPwm_Signal_KPE_O_P
#define P_TEV                                    rba_IoSigPwmConf_rba_IoSigPwm_Signal_P_TEV
#define PortPhaIntkB1                            rba_IoSigPwmConf_rba_IoSigPwm_Signal_PortPhaIntkB1

#define EngSpd_O_P_cal                           PwmSignal_0_cal
#define Fan0_O_P_cal                             PwmSignal_1_cal
#define KPE_O_P_cal                              PwmSignal_2_cal
#define P_TEV_cal                                PwmSignal_3_cal
#define PortPhaIntkB1_cal                        PwmSignal_4_cal


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#define  RBA_IOSIGIFADAPT_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H

// Initialised calibration variables
extern Pwmout_appar_t PwmSignal_0_cal;
extern Pwmout_appar_t PwmSignal_1_cal;
extern Pwmout_appar_t PwmSignal_2_cal;
extern Pwmout_appar_t PwmSignal_3_cal;
extern Pwmout_appar_t PwmSignal_4_cal;

#define  RBA_IOSIGIFADAPT_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H


#endif
