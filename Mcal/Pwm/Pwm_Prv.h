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

#ifndef PWM_PRV_H
#define PWM_PRV_H

#include "Pwm_Prv_Gtm.h"
//#include "Pwm_Prv_Tauj.h"
//#include "Pwm_Prv_Taub.h"

//! \brief Value representing 100% duty cycle \n
//! ARREF: PWM059
//!
//! The Pwm module shall comply to the following scaling scheme for the
//! duty cycle:
//! \li 0x0000 means 0% \n
//! \li 0x8000 means 100% \n
//! 0x8000 gives the highest resolution while allowing 100% duty cycle to be
//! represented with a 16 bit value.
#define PWM_PRV_DUTY_CYCLE_100             ((uint16) 0x8000)

//! @name API IDs for reporting to DET
//@{
//! \brief Service/API ID for Pwm_Init
#define PWM_PRV_APIID_INIT                  ((uint8) 0x00)  //!< ARREF: PWM095
//! \brief Service/API ID for Pwm_DeInit
#define PWM_PRV_APIID_DEINIT                ((uint8) 0x01)  //!< ARREF: PWM096
//! \brief Service/API ID for Pwm_SetDutyCycle
#define PWM_PRV_APIID_SETDUTYCYCLE          ((uint8) 0x02)  //!< ARREF: PWM097
//! \brief Service/API ID for  Pwm_SetPeriodAndDuty
#define PWM_PRV_APIID_SETPERIODANDDUTY      ((uint8) 0x03)  //!< ARREF: PWM098
//! \brief Service/API ID for Pwm_SetOutputToIdle
#define PWM_PRV_APIID_SETOUTPUTTOIDLE       ((uint8) 0x04)  //!< ARREF: PWM099
//! \brief Service/API ID for Pwm_GetOutputState
#define PWM_PRV_APIID_GETOUTPUTSTATE        ((uint8) 0x05)  //!< ARREF: PWM100
//! \brief Service/API ID for Pwm_DisableNotification
#define PWM_PRV_APIID_DISABLENOTIFICATION   ((uint8) 0x06)  //!< ARREF: PWM101
//! \brief Service/API ID for Pwm_EnableNotification
#define PWM_PRV_APIID_ENABLENOTIFICATION    ((uint8) 0x07)  //!< ARREF: PWM102
//! \brief Service/API ID for Pwm_GetVersionInfo
#define PWM_PRV_APIID_GETVERSIONINFO        ((uint8) 0x08)  //!< ARREF: PWM103
//! \brief Service/API ID for Pwm_RbSetDutyCycleImmediate
#define PWM_PRV_APIID_SETDUTYCYCLEIMMEDIATE        ((uint8) 0x10)
//! \brief Service/API ID for Pwm_RbSetPeriodAndDutyImmediate
#define PWM_PRV_APIID_SETPERIODANDDUTYIMMEDIATE    ((uint8) 0x11)
//! \brief Service/API ID for Pwm_RbGetPeriodAndDuty
#define PWM_PRV_APIID_GETPERIODANDDUTY             ((uint8) 0x12)
//! \brief Service/API ID for Pwm_RbGetSnapshot
#define PWM_PRV_APIID_GETSNAPSHOT                  ((uint8) 0x13)
//@}


#define  PWM_START_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H
extern const Pwm_ConfigType* Pwm_UsedConfig_pcst;
extern const Pwm_ConfigType* Pwm_GtmUsedConfig_pcst; // used in Pwm_Irq.c also
#define  PWM_STOP_SEC_VAR_CLEARED_32
#include PWM_MEMMAP_H

#endif /* PWM_PRV_H */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
