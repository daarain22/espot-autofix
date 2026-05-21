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

//---------------------------------------------------------------------------------------------------------------------
//! \file
//! \rba_comp rba_IoSigPwr
//! \brief rba_IoSigPwr public type definitions
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGPWR_TYPES_H
#define RBA_IOSIGPWR_TYPES_H

//---------------------------------------------------------------------------------------------------------------------
// Type definitions
//---------------------------------------------------------------------------------------------------------------------

// --- Power supply ---------------------------------------------------------------------------------------------------

//! Enumeration of power supply specific return values
typedef enum
{
    rba_IoSigPwr_stFailed_e = 0, //!< Requested action failed
    rba_IoSigPwr_stPending_e,    //!< Requested action not yet done
    rba_IoSigPwr_stComplete_e    //!< Requested action completed
}rba_IoSigPwr_ReturnType_ten;

typedef uint8 rba_IoSigPwr_stWakeUpSources_tu8; //!< Type for the status bitfield of wake-up sources

typedef uint8 rba_IoSigPwr_idPvmtSignal_tu8; //!< Type for the signal ID of a peripheral voltage monitoring signal

//! Enumeration of CAN wakeup conditions
typedef enum
{
    rba_IoSigPwr_stDisable_e = 0,   //!< Disable CAN wakeup
    rba_IoSigPwr_stConditionA_e,    //!< CAN wakeup Condition A
    rba_IoSigPwr_stConditionB_e,    //!< CAN wakeup Condition B
    rba_IoSigPwr_stConditionC_e     //!< CAN wakeup Condition C
} rba_IoSigPwr_CanWakeCond_ten;

//! \brief Type for collecting all interface functions of a power supply device driver
typedef struct
{
    // Pointer to the function for opening the main relay
    rba_IoSigPwr_ReturnType_ten (*OpenMrly_pfct)(void);
    // Pointer to the function for closing the main relay
    rba_IoSigPwr_ReturnType_ten (*CloseMrly_pfct)(void);
    // Pointer to the function for switching the power supply on
    rba_IoSigPwr_ReturnType_ten (*SwitchOnPwrSply_pfct)(void);
    // Pointer to the function for switching the power supply off
    rba_IoSigPwr_ReturnType_ten (*SwitchOffPwrSply_pfct)(void);
    //! Pointer to the function for getting the wakeup sources
    Std_ReturnType              (*ReadWakeUpSources_pfct)(rba_IoSigPwr_stWakeUpSources_tu8 *stSources_pu8);
    // Pointer to the function for enabling the wakeup handling
    rba_IoSigPwr_ReturnType_ten (*EnableWakeUp_pfct)(void);
    // Pointer to the function for finishing the wakeup handling
    rba_IoSigPwr_ReturnType_ten (*FinishWakeUp_pfct)(void);
    // Pointer to the function for reading the power fail status
    rba_IoSigPwr_ReturnType_ten (*ReadPwrFailStatus_pfct)(boolean *hasFailed_pb);
    // Pointer to the function for switching the device driver into polling mode
    void                        (*SwitchToPollingMode_pfct)(void);
    // Pointer to the function for changing the CAN wakeup conditions.
    Std_ReturnType              (*SetCanWakeCond_pfct)(rba_IoSigPwr_CanWakeCond_ten stSignal_en);
} rba_IoSigPwr_PwrDeviceInterface_tst;

// --- PVMT -----------------------------------------------------------------------------------------------------------
//! Enumeration of voltage monitoring signal states
typedef enum
{
    rba_IoSigPwr_stVltgOk_e,    //!< voltage within allowed range
    rba_IoSigPwr_stUnderVltg_e, //!< undervoltage detected
    rba_IoSigPwr_stOverVltg_e   //!< overvoltage detected
} rba_IoSigPwr_PvmtSigStatus_ten;

//! Enumeration of voltage monitoring operation scopes
typedef enum
{
    rba_IoSigPwr_stMinPvmtScope_e = -1,
    rba_IoSigPwr_stMainPvmtSignal_e,        //!< apply operation only on the main PVMT signal
    rba_IoSigPwr_stAllPvmtSignals_e,        //!< apply operation on all PVMT signals, ABE active   dominant
    rba_IoSigPwr_stStrictAllPvmtSignals_e,  //!< apply operation on all PVMT signals, ABE inactive dominant
                                            //!  Strict does not stop the evaluation at 1st occurance of ABE active
    rba_IoSigPwr_numPvmtScopes_e
} rba_IoSigPwr_PvmtScope_ten;

//! Enumeration of voltage monitoring operation modes
typedef enum
{
    rba_IoSigPwr_stPvmtMinOperMode_e = -1,  //!< put new modes after the min oper mode
    rba_IoSigPwr_stPvmtNoLatch_e,           //!< latching of the voltage monitoring result is switched off
    rba_IoSigPwr_stPvmtLatch_e,             //!< latching of the voltage monitoring result is enabled (normal operation)
    rba_IoSigPwr_stPvmtLoLimActv_e,         //!< lower thresholds for voltage monitoring active
    rba_IoSigPwr_stPvmtUpLimActv_e,         //!< upper thresholds for voltage monitoring active
    rba_IoSigPwr_numPvmtOperModes_e
} rba_IoSigPwr_PvmtOperMode_ten;

//! Enumeration of wakeup sources
typedef enum
{
    rba_IoSigPwr_WakeupSource_None_e  = 0x00,  //!< no wakeup source has occured.
    rba_IoSigPwr_WakeupSource_Can_e   = 0x10,  //!< Wakeup source is CAN.
    rba_IoSigPwr_WakeupSource_Pin1_e  = 0x11,  //!< Wakeup source is WAK Pin1.
    rba_IoSigPwr_WakeupSource_Pin2_e  = 0x12,  //!< Wakeup source is WAK Pin2.
    rba_IoSigPwr_WakeupSource_Pin3_e  = 0x13,  //!< Wakeup source is WAK Pin3.
    rba_IoSigPwr_WakeupSource_Timer_e = 0x14,  //!< Wakeup source is STC.
    rba_IoSigPwr_WakeupSource_Combi_e = 0x15   //!< Wakeup source is a combination of either CAN, WAK or STC.
} rba_IoSigPwr_WakeupSource_ten;

//! \brief Type for collecting all interface functions of a voltage monitoring device driver
typedef struct
{
    //! Pointer to the function for getting a voltage monitoring signal's status
    Std_ReturnType (*GetPvmtStatus_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                         rba_IoSigPwr_PvmtSigStatus_ten *stSignal_pen);
    //! Pointer to the function for getting one voltage monitoring signal's thresholds
    Std_ReturnType (*GetPvmtOperMode_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                           rba_IoSigPwr_PvmtOperMode_ten *stOperMode_pen);
    //! Pointer to the function for setting one voltage monitoring signal's limits
    Std_ReturnType (*SetPvmtOperMode_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                           rba_IoSigPwr_PvmtOperMode_ten stOperMode_en);
    //! Pointer to the function for setting the device driver into monitoring mode
    Std_ReturnType (*StartMonMode_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
    //! Pointer to the function for resetting the device driver from monitoring mode
    Std_ReturnType (*StopMonMode_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
    //! Pointer to the function to trigger the aquisition of the current status flags
    Std_ReturnType (*ReqUpdate_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8);
    //! Pointer to the function to retrieve the current ABE status from the PVMT device
    Std_ReturnType (*GetAbeStatus_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                        boolean *isActive_pb);
    //! Pointer to the function to set the delayed switch off after ABE = LOW from the PVMT device
    Std_ReturnType (*SetAbeImpact_pfct)(rba_IoSigPwr_idPvmtSignal_tu8 idSignal_u8,
                                        boolean isAbeDelayed_b);
} rba_IoSigPwr_PvmtInterface_tst;

//! \brief Type for describing a voltage monitoring signal's configuration
typedef struct
{
    rba_IoSigPwr_idPvmtSignal_tu8  idPvmtSignal_u8;         //!< ID of the signal (calculated by target device driver)
    uint8                          idxDeviceType_u8;        //!< Index of the device
} rba_IoSigPwr_PvmtSignalConfig_tst;

// --- SensSply -------------------------------------------------------------------------------------------------------
typedef uint16 rba_IoSigPwr_idSignal_tu16;

//! \brief Type for describing a voltage monitoring signal's configuration
typedef struct
{
    rba_IoSigPwr_idSignal_tu16  idSensSplySignal_u16;         //!< ID of the signal
    uint8                       idxDeviceType_u8;             //!< Index of the device
} rba_IoSigPwr_SensSplySignalConfig_tst;

// Type for the states of sensor supply signals at driver level
typedef enum
{
    rba_IoSigPwr_stSensSplyOff_e = 0,
    rba_IoSigPwr_stSensSplyOn_e  = 1
} rba_IoSigPwr_SensSplyState_ten;

//! \brief Type for collecting all interface functions of a sensor supply device driver
typedef struct
{
    //! Pointer to the function for setting the sensor supply on or off
    Std_ReturnType (*SetSensSply_pfct)(rba_IoSigPwr_idSignal_tu16     idSignal_u16,
                                       rba_IoSigPwr_SensSplyState_ten stSensSplyState_en);
    //! Pointer to the function for getting the sensor supply state, either on or off
    Std_ReturnType (*GetSensSplyStatus_pfct)(rba_IoSigPwr_idSignal_tu16      idSignal_u16,
                                             rba_IoSigPwr_SensSplyState_ten *stSignal_pen);
} rba_IoSigPwr_SensSplyInterface_tst;

// --- Post-build configuration ---------------------------------------------------------------------------------------
//# if ( (RBA_IOSIGPWR_CFG_SENS_SPLY_API == STD_ON ) || ( RBA_IOSIGPWR_CFG_PVMT_API == STD_ON ))
//! \brief Type for collecting configuration data of one post-build dataset
typedef struct
{
    const rba_IoSigPwr_SensSplySignalConfig_tst   *SensSply_acst;           //!< Array of sensor supply signals
    const rba_IoSigPwr_PvmtSignalConfig_tst       *PvmtSignals_acst;        //!< Array of PVMT signals
    const rba_IoSigPwr_idPvmtSignal_tu8            nrPvmtSignals_u8;        //!< Number of PVMT signals
} rba_IoSigPwr_ConfigType;

//# endif//#if ( (RBA_IOSIGPWR_CFG_SENS_SPLY_API == STD_ON ) || ( RBA_IOSIGPWR_CFG_PVMT_API == STD_ON ))

#endif // RBA_IOSIGPWR_TYPES_H
