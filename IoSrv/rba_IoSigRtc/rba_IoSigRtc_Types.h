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

//---------------------------------------------------------------------------------------------------------------------
//! \file
//! \rba_comp rba_IoSigRtc
//! \brief rba_IoSigRtc public type definitions
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGRTC_TYPES_H
#define RBA_IOSIGRTC_TYPES_H

//---------------------------------------------------------------------------------------------------------------------
// Type definitions
//---------------------------------------------------------------------------------------------------------------------

typedef uint8  rba_IoSigRtc_idSignal_tu8;   //!< Type for the signal ID of an Rtc signal
typedef uint16 rba_IoSigRtc_ConfigType;     //!< Type for ID of post build data set

// Example: Startvalues: Remaining time:   0x00FFAA11
//                       Mode:             rba_IoSigRtc_EcuOffTimeMeas_e (=1)
//                       isDiagDone:       FALSE
//                       isDiagSuccessful  TRUE
//          Variables:   rba_IoSigRtc_StcProtRamStartValues_pu32 = 0x00FFAA11;
//                       rba_IoSigRtc_StcNvRamStartValues_pu8    = 0bXX100001 (X|X|isDiagSuccessful|isDiagDone|Mode|Mode|Mode|Mode)
typedef uint32 rba_IoSigRtc_StcProtRamStartValues_tu32; //!< Type to store the counter's startvalues in ProtRam
typedef uint8  rba_IoSigRtc_StcNvRamStartValues_tu8;    //!< Type store the counter's mode and diagnostic states in NvRam
typedef uint8  rba_IoSigRtc_StcNvMFirstInitValue_tu8;   //!< Type to store initial value for all counter NvM blocks

//- Calendar API ----------------------------------------------------------------------------------

//typedef uint16 rba_IoSigRtc_nrYears_tu16;
//
//typedef enum
//{
//    rba_IoSigRtc_January_e    = 1,
//    rba_IoSigRtc_February_e,
//    rba_IoSigRtc_March_e,
//    rba_IoSigRtc_April_e,
//    rba_IoSigRtc_May_e,
//    rba_IoSigRtc_June_e,
//    rba_IoSigRtc_July_e,
//    rba_IoSigRtc_August_e,
//    rba_IoSigRtc_September_e,
//    rba_IoSigRtc_October_e,
//    rba_IoSigRtc_November_e,
//    rba_IoSigRtc_December_e
//} rba_IoSigRtc_nrMonths_ten;
//
//typedef uint8 rba_IoSigRtc_nrDays_tu8;
//
//typedef enum
//{
//    rba_IoSigRtc_Monday_e    = 1,
//    rba_IoSigRtc_Tuesday_e,
//    rba_IoSigRtc_Wednesday_e,
//    rba_IoSigRtc_Thursday_e,
//    rba_IoSigRtc_Friday_e,
//    rba_IoSigRtc_Saturday_e,
//    rba_IoSigRtc_Sunday_e
//} rba_IoSigRtc_nrWeekday_ten;
//
//typedef struct
//{
//    rba_IoSigRtc_nrWeekday_ten nrWeekday_en;
//    rba_IoSigRtc_nrMonths_ten  nrMonth_en;
//    rba_IoSigRtc_nrYears_tu16  nrYear_u16;
//    rba_IoSigRtc_nrDays_tu8    nrDay_u8;
//} rba_IoSigRtc_Date_tst;
//
//typedef struct
//{
//    Std_ReturnType (*GetDate_pfct)(rba_IoSigRtc_idSignal_tu8   idSignal_u8,
//                                   rba_IoSigRtc_Date_tst      *Date_pst,
//                                   boolean                    *isActive_pb);
//
//    Std_ReturnType (*SetDate_pfct)(rba_IoSigRtc_idSignal_tu8  idSignal_u8,
//                                   rba_IoSigRtc_Date_tst      Date_st);
//
//    Std_ReturnType (*ActivateCalendar_pfct)(rba_IoSigRtc_idSignal_tu8  idSignal_u8);
//    Std_ReturnType (*StopCalendar_pfct)(rba_IoSigRtc_idSignal_tu8  idSignal_u8);
//} rba_IoSigRtc_DeviceInterfaceCalendar;

//- Clock API -------------------------------------------------------------------------------------

//typedef uint8 rba_IoSigRtc_tiHours_tu8;
//typedef uint8 rba_IoSigRtc_tiMinutes_tu8;
//typedef uint8 rba_IoSigRtc_tiSeconds_tu8;
//
//typedef struct
//{
//    rba_IoSigRtc_tiHours_tu8   tiHours_u8;
//    rba_IoSigRtc_tiMinutes_tu8 tiMinutes_u8;
//    rba_IoSigRtc_tiSeconds_tu8 tiSeconds_u8;
//} rba_IoSigRtc_Time_tst;
//
//typedef struct
//{
//    Std_ReturnType (*GetTime_pfct)(rba_IoSigRtc_idSignal_tu8   idSignal_u8,
//                                   rba_IoSigRtc_Time_tst      *Time_pst,
//                                   boolean                    *isTicking_pb);
//
//    Std_ReturnType (*SetTime_pfct)(rba_IoSigRtc_idSignal_tu8  idSignal_u8,
//                                   rba_IoSigRtc_Time_tst      Time_st);
//
//    Std_ReturnType (*StartTimer_pfct)(rba_IoSigRtc_idSignal_tu8  idSignal_u8);
//    Std_ReturnType (*StopTimer_pfct)(rba_IoSigRtc_idSignal_tu8  idSignal_u8);
//} rba_IoSigRtc_DeviceInterfaceClock_tst;

//- Counter API -----------------------------------------------------------------------------------

// Content of status bitfield rba_IoSigRtc_stCounter_tu32:
//                                                                    last diagnosis successful
//                                                                    | all diagnosis steps done once
//                                                                    | | power failed
//                                                                    | | | counter overflow
//                                                                    | | | | counter underflow
//                                                                    | | | | | is counting
//                                                                    | | | | | |
//                                                                    V V V V V V
//               #-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#
//               | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | |
//               #-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#
typedef uint32 rba_IoSigRtc_stCounter_tu32; //!< Type for the status bitfield of a counter signal
typedef uint32 rba_IoSigRtc_tiCounter_tu32; //!< Type for the remaining time value of a counter signal

//! \brief Enumeration of counter signal modes
typedef enum
{
    rba_IoSigRtc_EcuOffTimeMeas_e = 1, //!< mode for ECU off-time measurement
    rba_IoSigRtc_EcuSwitchOff_e,       //!< mode for time-triggered ECU switch-off
    rba_IoSigRtc_EcuWakeUp_e,          //!< mode for time-triggered ECU wake-up mode
    rba_IoSigRtc_FreeRunngTimr_e       //!< mode for free running counter
} rba_IoSigRtc_stCntrModes_ten;

//! \brief Structure contains the set of function pointers which counter API.
//! Counter-capable device driver modules must provide an instance of this structure.
typedef struct
{
    //! Pointer to the device-specific function for getting the properties of a counter signal
    Std_ReturnType (*GetCounter_pfct)(rba_IoSigRtc_idSignal_tu8     idSignal_u8,
                                      rba_IoSigRtc_tiCounter_tu32  *tiRemaining_pu32,
                                      rba_IoSigRtc_stCntrModes_ten *stMode_pen,
                                      rba_IoSigRtc_stCounter_tu32  *stCounter_pu32);
    //! Pointer to the device-specific function for setting the properties of a counter signal
    Std_ReturnType (*SetCounter_pfct)(rba_IoSigRtc_idSignal_tu8    idSignal_u8,
                                      rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32,
                                      rba_IoSigRtc_stCntrModes_ten stMode_en);
    //! Pointer to the device-specific function for starting a counter signal
    Std_ReturnType (*StartCounter_pfct)(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
    //! Pointer to the device-specific function for stopping a counter signal
    Std_ReturnType (*StopCounter_pfct)(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
} rba_IoSigRtc_DeviceInterfaceCounter_tst;


#endif

//! @}

