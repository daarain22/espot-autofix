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
 *************************************************************************
 </RBHead>*/

#ifndef RBA_IOSIGHBR_TYPES_H
#define RBA_IOSIGHBR_TYPES_H

typedef uint16 rba_IoSigHbr_idSignal_tu16; // Type for Hbr Signal Id ( Hbr signals on ASW Level)

typedef enum
{
    rba_IoSigHbr_stHbrSigDirForward_e,
    rba_IoSigHbr_stHbrSigDirReverse_e
} rba_IoSigHbr_stHbrSigDir_ten;

typedef enum
{
    rba_IoSigHbr_stHbrEnabled_e,
    rba_IoSigHbr_stHbrDisabled_e
} rba_IoSigHbr_stHbrDisable_ten;

// Type of device driver API list (functions which must be provided by each device)
typedef struct
{
    //control interfaces
    Std_ReturnType(*SwOn_pfct)  (rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8);
    Std_ReturnType(*SwOff_pfct) (rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 stMode_u8);
    Std_ReturnType(*SetDty_pfct)(rba_IoSigHbr_idSignal_tu16 idSignal_u16, sint16 ratDuty_s16, boolean isImmediate_b);
    Std_ReturnType(*SetPer_pfct)(rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint32 tiPeriod_u32, boolean isImmediate_b);
    Std_ReturnType(*GetSt_pfct) (rba_IoSigHbr_idSignal_tu16 idSignal_u16, uint8 *stSignal_pu8);
    // exclusively for IoExtLib no IoSigHbr interface needed, access via function pointer table
    Std_ReturnType(*GetDisDirSt)(rba_IoSigHbr_idSignal_tu16 idSignal_u16,
                                 rba_IoSigHbr_stHbrDisable_ten *stHbrDisable_pen,
                                 rba_IoSigHbr_stHbrSigDir_ten  *stHbrDirection_pen);
} rba_IoSigHbr_DeviceInterface_tst;

// Type of signal configuration (routing to form signal to device driver layer)
typedef struct
{
    uint8                       idxDeviceType_u8; // Index of the device type
    rba_IoSigHbr_idSignal_tu16  idHbrSignal_u16;
    boolean                     isDirectionInverted_b;
    boolean                     isDutyCycleInverted_b;
} rba_IoSigHbr_SignalConfig_tst;

// Type for defining one complete data set of post-build configuration
typedef struct
{
    const rba_IoSigHbr_SignalConfig_tst *SignalConfig_acst; // Array of signal descriptors
} rba_IoSigHbr_ConfigType;

# endif

