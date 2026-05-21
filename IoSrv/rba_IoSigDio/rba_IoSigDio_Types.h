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

#ifndef RBA_IOSIGDIO_TYPES_H
#define RBA_IOSIGDIO_TYPES_H

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
// Type for the states of digital I/O signals on ECU level
typedef enum
{
    rba_IoSigDio_stIdle_e   = STD_IDLE,
    rba_IoSigDio_stActive_e = STD_ACTIVE
} rba_IoSigDio_stSignal_ten;

// Type for the direction of digital I/O signals on ECU level
typedef enum
{
    rba_IoSigDio_stDirectionIn_e  = 0,
    rba_IoSigDio_stDirectionOut_e = 1
} rba_IoSigDio_stDirection_ten;

// Type for collecting all relevant interface functions of a device driver
typedef struct
{
    // Pointer to the device-specific function for getting the state of a digital input signal
    Std_ReturnType (*Get_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten *stSignal_pen);

    // Pointer to the device-specific function for setting the state of a digital output signal
    Std_ReturnType (*Set_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten stSignal_en);

    // Pointer to the device-specific function for switching a digital output signal off
    Std_ReturnType (*SwitchOff_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16);

    // Pointer to the device-specific function for setting the direction of a digital signal
    Std_ReturnType (*SetDir_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stDirection_ten stDirection_en);

} rba_IoSigDio_DeviceInterface_tst;

// Type for describing a signal's configuration (only the parts which are relevant for I/O signal interface functionality)
typedef struct
{
    rba_IoSigDio_idSignal_tu16 idSignal_u16;      // ID of the signal
    uint8                      idxDeviceType_u8;  // Index of the device type
    boolean                    isInverted_b;      // Determines whether this signal shall be inverted
} rba_IoSigDio_SignalConfig_tst;

// Type for defining one complete data set of post-build configuration
typedef struct
{
    const rba_IoSigDio_SignalConfig_tst *SignalConfig_acst; // Array of signal descriptors
} rba_IoSigDio_PbConfig_tst;

// Type for defining ID of post build data set
typedef uint8 rba_IoSigDio_ConfigType;

#endif
