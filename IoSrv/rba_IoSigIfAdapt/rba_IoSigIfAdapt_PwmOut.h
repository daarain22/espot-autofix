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

#ifndef RBA_IOSIGIFADAPT_PWMOUT_H
#define RBA_IOSIGIFADAPT_PWMOUT_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoSigIfAdapt.h"

//---------------------------------------------------------------------------------------------------------------------
// Typedefs
//---------------------------------------------------------------------------------------------------------------------

// The order of the following structure elements violates the actual coding guide,
// but the order must be kept to be compatible to Mx17 ASW.
#ifndef __ASW_NAMES__
typedef struct
{
    sint16         Pwmout_tiPeriod;
    uint8          Pwmout_stLevel;
    sint16         Pwmout_rMaxDuty;
    sint16         Pwmout_rusPerUnit;
    sint16         Pwmout_tiPhase;
} Pwmout_appar_t;
#else
typedef struct
{
    sint16         tiPer_C;
    uint8          stLvl_C;
    sint16         rMaxDty_C;
    sint16         rPerUn_C;
    sint16         tiPh_C;
} Pwmout_appar_t;
#endif

#include "rba_IoSigIfAdapt_Cfg_PwmOut.h"

#if (RBA_IOSIGIFADAPT_CFG_PWMOUT_ACTIVE == STD_ON)

#include "rba_IoSigPwm.h"
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Macros / Defines
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOSIGIFADAPTPWMOUT_MAXDUTYCYCLE  0x8000   // As per Auosar Specification Max resolution of
                                                      // duty cycle is fixed as 0x8000
#define  PWMOUT_INV_E                         0x03    // For duty cycle inversion

#define Pwmout_Sig2Cal(a)                               (PwmSignal_##a##_cal)

#define Pwm_Out(idx, duty, calstruct)     PwmSetOutV4((idx),(duty), (calstruct))
#define PwmSetOut                         PwmSetOutDuty
#define PwmSetOutDuty(idx, duty)          (PwmSetOutV4((idx),(duty),&Pwmout_Sig2Cal(idx)))	   //gil2si
#define PwmSetOutImmediate(idx, duty)     (PwmSetOutV4Immediate((idx),(duty),&Pwmout_Sig2Cal(idx)))

#ifndef __ASW_NAMES__
# define PwmSetOutImmediateDutyAndPeriod(a,b,c)      Pwmout_Sig2Cal(a).Pwmout_tiPeriod=(c);                           \
                                                     PwmSetOutV4Immediate((a),(b),&Pwmout_Sig2Cal(a))

# define PwmSetOutDutyAndPeriod(a,b,c)              (Pwmout_Sig2Cal(a).Pwmout_tiPeriod=(c),                           \
                                                     PwmSetOutV4((a),(b),&Pwmout_Sig2Cal(a)))
#else
# define PwmSetOutImmediateDutyAndPeriod(a,b,c)      Pwmout_Sig2Cal(a).tiPer_C=(c);                                   \
                                                     PwmSetOutV4Immediate((a),(b),&Pwmout_Sig2Cal(a))

# define PwmSetOutDutyAndPeriod(a,b,c)              (Pwmout_Sig2Cal(a).tiPer_C=(c),                                   \
                                                     PwmSetOutV4((a),(b),&Pwmout_Sig2Cal(a)))
#endif

#define Pwmout_SwitchOffFunc(a)                    rba_IoSigPwm_SwitchOff((a))
#define PwmOut_SetPowerstageOff(a, Appar_cpcs)     rba_IoSigPwm_SwitchOff((a))

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern FUNC(void, RBA_IOSIGIFADAPT_CODE) PwmSetOutV4(uint16 ChannelNumber_u16,
                                           sint16 DutyCycle_s16, const Pwmout_appar_t* Appar_cpcs);
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) PwmSetOutV4Immediate(uint16 ChannelNumber_u16,
                                           sint16 DutyCycle_s16, const Pwmout_appar_t* Appar_cpcs);

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif

#endif
