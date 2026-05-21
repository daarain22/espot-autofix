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


#ifndef RBA_IOSIGPWM_TYPES_H
#define RBA_IOSIGPWM_TYPES_H


#include "Pwm.h"
#if (!defined(PWM_AR_RELEASE_MAJOR_VERSION) || \
        (PWM_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PWM_AR_RELEASE_MINOR_VERSION) || \
        (PWM_AR_RELEASE_MINOR_VERSION != RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

typedef uint8  rba_IoSigPwm_NotificationType_tu8;  // Type for Notification of the signal
#ifndef RBA_IOSIGPWM_RB_INVALID_EDGE
#define RBA_IOSIGPWM_RB_INVALID_EDGE ( (uint8) 0 )
#endif
#ifndef RBA_IOSIGPWM_RISING_EDGE
#define RBA_IOSIGPWM_RISING_EDGE ( (uint8) 1 )
#endif
#ifndef RBA_IOSIGPWM_FALLING_EDGE
#define RBA_IOSIGPWM_FALLING_EDGE ( (uint8) 2 )
#endif
#ifndef RBA_IOSIGPWM_BOTH_EDGES
#define RBA_IOSIGPWM_BOTH_EDGES ( (uint8) 3 )
#endif

// Type for collecting all relevant interface functions of a device driver
typedef struct
{
    // Pointer to the device-specific function for getting the output state of a pwm output signal
    Std_ReturnType (*GetOutputState_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                          rba_IoSigPwm_stSignal_tu8 *stSignal_pu8);

    // Pointer to the device-specific function for setting the period and duty cycle of a owm output signal
    Std_ReturnType (*SetPeriodAndDuty_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                            rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                            rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

    // Pointer to the device-specific function for setting the Immediate duty cycle and period of a owm output signal
    Std_ReturnType (*SetPeriodAndDutyImmediate_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                     rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
                                                     rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

    // Pointer to the device-specific function for setting duty cycle of a owm output signal
    Std_ReturnType (*SetDutyCycle_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                        rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

    // Pointer to the device-specific function for setting the Immediate duty cycle of a owm output signal
    Std_ReturnType (*SetDutyCycleImmediate_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                 rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);

    // Pointer to the device-specific function for setting a pwm output signal to idle condition
    Std_ReturnType (*SwitchOff_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16);

    // Pointer to the device-specific function for enabling notification to a pwm output signal
    Std_ReturnType (*EnableNotification_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                              Pwm_EdgeNotificationType Notification_en);

    // Pointer to the device-specific function for disabling notification to a pwm output signal
    Std_ReturnType (*DisableNotification_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16);

} rba_IoSigPwm_DeviceInterface_tst;

// Type for describing a signal's configuration (only the parts which are relevant for I/O
//                                                        signal interface functionality)
typedef struct
{
    uint8                      idxDeviceType_u8;   // Index of the device type
    rba_IoSigPwm_idSignal_tu16 idSignal_u16;       // Index for the signal in IoMCuPwm and ExtDev layers
} rba_IoSigPwm_SignalConfig_tst;

// Type for defining one complete data set of post-build configuration
typedef struct
{
    const rba_IoSigPwm_SignalConfig_tst *SignalConfig_acst; // Array of signal descriptors
} rba_IoSigPwm_PbConfig_tst;

// Type for defining ID of post build data set
typedef uint8 rba_IoSigPwm_ConfigType;

#endif

