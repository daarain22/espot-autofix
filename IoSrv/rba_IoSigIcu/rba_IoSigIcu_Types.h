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


#ifndef RBA_IOSIGICU_TYPES_H
#define RBA_IOSIGICU_TYPES_H

#include "Icu.h"
#if (!defined(ICU_AR_RELEASE_MAJOR_VERSION) || \
        (ICU_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(ICU_AR_RELEASE_MINOR_VERSION) || \
        (ICU_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

typedef struct
{
    uint32       rba_IoSigIcu_rDutycycle_u32;               /* current dutycycle      [100%=0x8000]     */
    uint32       rba_IoSigIcu_tiPulse_u32;                  /* last high_time duration      [ticks]     */
    uint32       rba_IoSigIcu_tiPeriod_u32;                 /* period duration              [ticks]     */
    uint32       rba_IoSigIcu_tiTrandur_u32;                /* time since last level change [ticks]     */
    uint32       rba_IoSigIcu_ctPeriod_u32;                 /* signal period counter                    */
    uint8        rba_IoSigIcu_stSignal_u8;                 /* current state of the signal              */
} rba_IoSigIcu_FullResult_tst;

// Type for collecting all relevant interface functions of a device driver
typedef struct
{
    // Pointer to the device-specific function for getting the input state of a pwm input signal
    Std_ReturnType (*GetInPutState_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                        rba_IoSigIcu_stSignal_tu8 *stSignal_pu8);

    // Pointer to the device-specific function for setting the period and duty cycle of a owm input signal
    Std_ReturnType (*GetTimeElapsed_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                        rba_IoSigIcu_tiValue_tu32 *tiElapsed_u32);

    // Pointer to the device-specific function for setting a pwm input signal to idle condition
    Std_ReturnType (*GetDutyCycleValues_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                              Icu_DutyCycleType *DutyCycle_uo);

    // Pointer to the device-specific function for setting the period and duty cycle of a owm input signal
    Std_ReturnType (*SetActivationCondition_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                  Icu_ActivationType stActivationType_en);

    Std_ReturnType (*EnableNotification_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16);

    Std_ReturnType (*DisableNotification_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16);

    Std_ReturnType (*StartTimestamp_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32* Buffer_pu32,
                                                    uint16 BufferSize_u16, uint16 NotifyInterval_u16);

    Std_ReturnType (*StopTimestamp_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16);

    Std_ReturnType (*GetTimestampIndex_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint16* idTimestamp_pu16);

    Std_ReturnType (*GetChannelLevel_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint8* stLevel_pu8);

    Std_ReturnType (*TicksToUs_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32 tiTicks_u32,
                                                                    uint32* tiMicroseconds_pu32);

    Std_ReturnType (*UsToTicks_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16, uint32 tiMicroseconds_u32,
                                                                                    uint32* tiTicks_pu32);
    Std_ReturnType (*GetFullSignalTimings_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                Icu_FullResult_t *xResult_ps);
    Std_ReturnType (*GetFullSignalTimingsNew_pfct)(rba_IoSigIcu_idSignal_tu16 idSignal_u16,
                                                    Icu_FullResult_t *xResult_pst);
} rba_IoSigIcu_DeviceInterface_tst;

/* Type for describing a signal's configuration (only the parts which are relevant for I/O signal
interface functionality) */
typedef struct
{
    uint8                      idxDeviceType_u8;   // Index of the device type
    rba_IoSigIcu_idSignal_tu16 idSignal_u16;       // Index for the signal in IoMCuIcu and ExtDev layers
} rba_IoSigIcu_SignalConfig_tst;

// Type for defining one complete data set of post-build configuration
typedef struct
{
    const rba_IoSigIcu_SignalConfig_tst *SignalConfig_acst; // Array of signal descriptors
} rba_IoSigIcu_PbConfig_tst;

// Type for defining ID of post build data set
typedef uint8 rba_IoSigIcu_ConfigType;

#endif


