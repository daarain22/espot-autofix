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
//! \rba_comp rba_IoSigRtc
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGRTC_PRV_H
#define RBA_IOSIGRTC_PRV_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigRtc.h"

#if (RBA_IOSIGRTC_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoSigRtc_Cfg_SchM.h"

#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Efx.h"
#if (!defined(EFX_AR_RELEASE_MAJOR_VERSION) ||                                                                        \
             (EFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(EFX_AR_RELEASE_MINOR_VERSION) ||                                                                        \
             (EFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) || (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) || (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) || (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) || (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "NvM.h"
#if (!defined(NVM_AR_RELEASE_MAJOR_VERSION) || (NVM_AR_RELEASE_MAJOR_VERSION !=RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NVM_AR_RELEASE_MINOR_VERSION) || (NVM_AR_RELEASE_MINOR_VERSION !=RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOSIGRTC_CFG_DEV_ERROR_DETECT == STD_ON)
// Service IDs
# define RBA_IOSIGRTC_SERVICE_ID_GET_VERSION_INFO    0x01 // Service ID of rba_IoSigRtc_GetVersionInfo
# define RBA_IOSIGRTC_SERVICE_ID_INIT                0x02 // Service ID of rba_IoSigRtc_Init
# define RBA_IOSIGRTC_SERVICE_ID_GET_COUNTER         0x03 // Service ID of rba_IoSigRtc_GetCounter
# define RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER         0x04 // Service ID of rba_IoSigRtc_SetCounter
# define RBA_IOSIGRTC_SERVICE_ID_START_COUNTER       0x05 // Service ID of rba_IoSigRtc_StartCounter
# define RBA_IOSIGRTC_SERVICE_ID_STOP_COUNTER        0x06 // Service ID of rba_IoSigRtc_StopCounter
# define RBA_IOSIGRTC_SERVICE_ID_IS_COUNTER_RUNNG    0x07 // Service ID of rba_IoSigRtc_IsCounterRunng
# define RBA_IOSIGRTC_SERVICE_ID_PROC                0x08 // Service ID of rba_IoSigRtc_Proc
# define RBA_IOSIGRTC_SERVICE_ID_INI                 0x09 // Service ID of rba_IoSigRtc_Ini
# define RBA_IOSIGRTC_SERVICE_ID_SHDWN_FINISH_DIAG   0x0A // Service ID of rba_IoSigRtc_ShDwn_FinishCntrDiag
# define RBA_IOSIGRTC_SERVICE_ID_SHDWN_QUEUE_NVM     0x0B // Service ID of rba_IoSigRtc_ShDwn_QueueBlocksInNvM

// Error codes
# define RBA_IOSIGRTC_E_PARAM_CONFIG                0x01 // (01) Parameter error: invalid pointer to configuration data
# define RBA_IOSIGRTC_E_PARAM_NULL                  0x02 // (02) Parameter error: null pointer
# define RBA_IOSIGRTC_E_PARAM_RANGE                 0x03 // (03) Parameter error: out of range
# define RBA_IOSIGRTC_E_PARAM_SIGNAL                0x04 // (04) Parameter error: invalid signal index
# define RBA_IOSIGRTC_E_ILLEGALSTARTVALUE           0x05 // (05) Parameter error: invalid start value (probably 0)
# define RBA_IOSIGRTC_E_SET_ON_RUNNG_CTR            0x06 // (06) API error: trying to set counter while it is running
# define RBA_IOSIGRTC_E_START_ON_RUNNG_CTR          0x07 // (07) API error: trying to start counter while it is running
# define RBA_IOSIGRTC_E_API_UNSUP                   0x08 // (08) API error: use of unsupported API
# define RBA_IOSIGRTC_E_INI_NOTOK                   0x09 // (09) Initialization error: E_NOT_OK returned during Ini fct
# define RBA_IOSIGRTC_E_INI_DIAG_CTR_ERR            0x0A // (10) Initialization error: diagnosis error detected in Ini
# define RBA_IOSIGRTC_E_NVM_READ_NOTOK              0x10 // (16) NvRam error: NvM Read operation returned E_NOT_OK
# define RBA_IOSIGRTC_E_NVM_WRITE_NOTOK             0x11 // (17) NvRam error: NvM Write operation returned E_NOT_OK
# define RBA_IOSIGRTC_E_SEQ_NO_INIT                 0x20 // (32) Sequence error: module not initialized yet
# define RBA_IOSIGRTC_E_SEQ_REINIT                  0x21 // (33) Sequence error: init API invoked more than once
# define RBA_IOSIGRTC_E_DIAG_CTR_PREPARE            0x30 // (48) Diag error: diagnosis preparation cannot be performed
# define RBA_IOSIGRTC_E_DIAG_CTR_ACC_SINGLE         0x31 // (49) Diag error: single deviation bigger than allowed
# define RBA_IOSIGRTC_E_DIAG_CTR_ACC_ALL            0x32 // (50) Diag error: overall deviation bigger than allowed
# define RBA_IOSIGRTC_E_DIAG_CTR_ACC_ENOTOK         0x33 // (51) Diag error: E_NOT_OK during accuracy diagnosis
# define RBA_IOSIGRTC_E_DIAG_CTR_BITFLIP            0x34 // (52) Diag error: bitflip diagnosis cannot be performed
# define RBA_IOSIGRTC_E_DIAG_CTR_BITFLIP_ENOTOK     0x35 // (53) Diag error: E_NOT_OK during bitflip diagnosis
# define RBA_IOSIGRTC_E_DIAG_CTR_STATEERR           0x36 // (54) Diag error: diagnosis has reached unallowable state
# define RBA_IOSIGRTC_E_DIAG_CTR_SYNCACC            0x37 // (55) Diag error: sync of diagnosis can't be performed
# define RBA_IOSIGRTC_E_DIAG_CTR_SYNCACC_ENOTOK     0x38 // (56) Diag error: E_NOT_OK during sync of diagnosis
# define RBA_IOSIGRTC_E_DIAG_CTR_PREPBITFLIP_ENOTOK 0x39 // (57) Diag error: E_NOT_OK during preparation of bitflip diag
# define RBA_IOSIGRTC_E_DIAG_CTR_PREPBITFLIP        0x3A // (58) Diag error: time until previously set value can be read
                                                         //                  out is bigger than allowed.
# define RBA_IOSIGRTC_E_DIAG_CTR_PREPACC            0x3B // (59) Diag error: time until previously set value can be read
                                                         //                  out is bigger than allowed.
# define RBA_IOSIGRTC_E_DIAG_CTR_PREPACC_ENOTOK     0x3C // (60) Diag error: E_NOT_OK during preparation of accuracy
                                                         //                  diagnosis

# define RBA_IOSIGRTC_DET_REPORTERROR( rba_IoSigRtc_AppId, rba_IoSigRtc_ErrorId )  \
                     (void) Det_ReportError( (uint16) (RBA_IOSIGRTC_MODULE_ID),   \
                                             (uint8)  (RBA_IOSIGRTC_INSTANCE_ID), \
                                             (uint8)  (rba_IoSigRtc_AppId),       \
                                             (uint8)  (rba_IoSigRtc_ErrorId));
#else
# define RBA_IOSIGRTC_DET_REPORTERROR( rba_IoSigRtc_AppId, rba_IoSigRtc_ErrorId)
#endif

#if defined DEM_EVENTID_INVALID
# define RBA_IOSIGRTC_CONF_NO_DEM_EVENT DEM_EVENTID_INVALID
#else
# define RBA_IOSIGRTC_CONF_NO_DEM_EVENT 0
#endif

# define RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE   2        // Defines the maximum amount of communication errors in a row
                                                         // until counter diagnosis exists with an error
# define RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE   0        // Defines the minimum value of the diagnosis error counter.
                                                         // This state indicates DEM_EVENT_STATUS_PASSED.
# define RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED   1        // This state indicates an communication error in diagnosis.
                                                         // Is used to increment error by 1.
# define RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED   -1       // Indicates successful communication with device driver during
                                                         // rba_IoSigRtc's internal diagnosis. Is used to decrement
                                                         // internal error counter by 1.
# define RBA_IOSIGRTC_SINGLE_INC_OFF            10u      // Single increment offset: Offset in % that a counter can
                                                         // deviate in addition to the allowed accuracy deviation
                                                         // for one single step.
# define RBA_IOSIGRTC_API_RES_IN_MS             1000u    // All of rba_IoSigRtc's API functions are normalized to
                                                         // 1 second resolution.
# define RBA_IOSIGRTC_API_999MS                 999u     // 999ms #define

# define RBA_IOSIGRTC_ST_MASK_DIAGDONE          0x10u    // Bitmask to unpack DiagDone state from packed mode & state
                                                         // 00010000
# define RBA_IOSIGRTC_ST_MASK_DIAGSUCCESSFUL    0x20u    // Bitmask to unpack isDiagSuccessful state from packed mode
                                                         // and state -> 00100000

//---------------------------------------------------------------------------------------------------------------------
// Type definitions
//---------------------------------------------------------------------------------------------------------------------
//! \brief Enumeration of the states for counter signal diagnosis
typedef enum
{
    rba_IoSigRtc_stCounterDiagIdle_e = 0,       //!< idle status
    rba_IoSigRtc_stCounterDiagPrepare_e,        //!< preparation status
    rba_IoSigRtc_stCounterDiagBitFlipPrepare_e, //!< status to wait until values read out from hardware are up to date
    rba_IoSigRtc_stCounterDiagBitFlip_e,        //!< status for bit-flip check
    rba_IoSigRtc_stCounterDiagAccuracyPrepare_e,//!< status to wait until values read out from hardware are up to date
    rba_IoSigRtc_stCounterDiagAccuracy_e,       //!< status for continued monitoring of counter accuracy
    rba_IoSigRtc_stCounterSyncDiagAccuracy_e    //!< status for synchronizing counter diagnosis with running stop counter
} rba_IoSigRtc_stCounterDiag_ten;

//! \brief Enumeration of the states for counter signal diagnosis requests
typedef enum
{
    rba_IoSigRtc_stNoReq_e = 0,  //!< no request (keep current state of counter diagnosis)
    rba_IoSigRtc_stReqStart_e,   //!< request for start of counter diagnosis
    rba_IoSigRtc_stReqStop_e,    //!< request for stop of counter diagnosis
    rba_IoSigRtc_stReqAccuracy_e //!< request for accuracy diagnosis for already running counter
} rba_IoSigRtc_stCounterDiagReq_ten;

//! \brief Type for describing a counter signal's diagnostic properties
typedef struct
{
    Efx_sint64                        tiDevCurr_s64;        //!< current deviation of the counter (since counter start)
    Efx_sint64                        tiDevAllowed_s64;     //!< allowed deviation of the counter (updated each counter
                                                            //!< increment).
    rba_IoSigRtc_tiCounter_tu32       tiStartCounter_u32;   //!< counter value before start of diagnosis
    uint32                            tiStartDiagnosis_u32; //!< start time of the current step of the diag sequence
    uint32                            tiWaitMax_u32;        //!< max wait time until next nrCounterStepsAcc_u8
                                                            //!< counter steps happen
    uint32                            tiWaitMin_u32;        //!< min wait time until next nrCounterStepsAcc_u8 counter
                                                            //!< steps. If nrCounterStepsAcc_u8 steps happen before this
                                                            //!< timespan is over, counter is running way too fast.
    uint32                            reqRangeSteps_u32;    //!< requested range in counter steps
    rba_IoSigRtc_stCntrModes_ten      stMode_en;            //!< counter mode before start of diagnosis
    rba_IoSigRtc_stCounterDiag_ten    stDiag_en;            //!< current diagnostic mode of the counter signal
    rba_IoSigRtc_stCounterDiagReq_ten stReq_en;             //!< requested diagnostic mode -> changes state of stDiag_en
                                                            //!< on next call of rba_IoSigRtc_Proc()
    sint8                             nrDiagErrCntr_s8;     //!< diagnosis error counter (only used in shutdown)
    boolean                           isSecondTry_b;        //!< Indicates that first try of Bitflip diagnosis was
                                                            //!< not successful!
    boolean                           isDiagStateUpdateRequired_b; //!< Indicates that writing the diagnosis state to
                                                                   //!< NvM is required.
                                                            //!< Set:   At the end of rba_IoSigRtc_StartCounter()
                                                            //!< Reset: diagnosis status flags have been written to NvM
} rba_IoSigRtc_CounterDiag_tst;

//! \brief Type for the device interfaces of one device
typedef struct
{
//    const rba_IoSigRtc_DeviceInterfaceCalendar    *DeviceInterfaceCalendar_pcst;
//    const rba_IoSigRtc_DeviceInterfaceClock_tst   *DeviceInterfaceClock_pcst;
    //! Pointer to the function pointer structure representing the counter API of this device
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterfaceCounter_pcst;
} rba_IoSigRtc_DeviceConfig_tst;

//! \brief Type for describing a signal's configuration
typedef struct
{
    rba_IoSigRtc_tiCounter_tu32 tiRes_u32;              //!< Counter resolution (step width in milli-seconds)
    uint32                      reqRange_u32;           //!< Requested range of counter (in seconds)
    rba_IoSigRtc_tiCounter_tu32 tiDiagBitFlip_u32;      //!< Counter value for bitflip diagnosis (in counter steps)
    uint32                      tiCounterDev_u32;       //!< Allowed deviation of counter per counter step
    Dem_EventIdType             idDemEvent_u16;         //!< Dem event ID for this counter signal
    rba_IoSigRtc_idSignal_tu8   idSignal_u8;            //!< ID of the signal (calculated by target device driver)
    uint8                       nrCounterStepsAcc_u8;   //!< Number of counter steps until next accuracy check.
                                                        //!< Depends on requested accuracy and counter resolution
    uint8                       idxDeviceType_u8;       //!< Index of the device type
    boolean                     useDiag_b;              //!< Counter diagnosis switch
    uint8                       idNvRamData_u8;         //!< ID of the NvRamData of this signal (0xFF if no NvRamData)
} rba_IoSigRtc_SignalConfig_tst;

// --- Post-build configuration -------------------------------------------------------------------

//! \brief Type for storing counter signal start and diagnosis information to NvRam and ProtRam
typedef struct
{
    rba_IoSigRtc_StcProtRamStartValues_tu32 * const rba_IoSigRtc_StcProtRamStartValues_pu32;
    rba_IoSigRtc_StcNvRamStartValues_tu8 *    const rba_IoSigRtc_StcNvRamStartValues_pu8;
    const uint16                              rba_IoSigRtc_NvRamId_u16;
} rba_IoSigRtc_SignalNvRamData_tst;

//! \brief Type for collecting configuration data of one post-build dataset
typedef struct
{
    const rba_IoSigRtc_SignalConfig_tst    *Signals_pacst; //!< Array of signal descriptors
    const rba_IoSigRtc_SignalNvRamData_tst *NvRam_pacst;   //!< Array of NvRAM data descriptors
} rba_IoSigRtc_PBConfig_tst;

//! \brief Type for storing signal's relevant startvalues
typedef struct
{
    rba_IoSigRtc_tiCounter_tu32   tiRemainingStart_u32;
    rba_IoSigRtc_stCntrModes_ten  stModeStart_en;
    boolean                       isDiagBitflipDone_b;      //!< Indicates if bitflip diagnosis is done
                                                            //!< Set:   Bitflip diagnosis completed
                                                            //!< Reset: rba_IoSigRtc_StartCounter() and StopCounter()
    boolean                       isDiagDone_b;             //!< Indicates if diagnosis is done at least once
                                                            //!< Set:   Bitflip diagnosis + one step accuracy diagnosis
                                                            //!< Set:   Bit is also set if diagnosis detects an error
                                                            //!< Reset: Call of rba_IoSigRtc_StartCounter()
    boolean                       isDiagSuccessful_b;       //!< Indicates if last counter diagnosis was successful
                                                            //!< Set:   Accuracy diagnosis successfully completed
                                                            //!< Reset: Diagnosis detected an error
    boolean                       isCounterStartTriggered_b;//!< Indicates that an counter start is triggered
                                                            //!< Set:   Call of rba_IoSigRtc_StartCounter()
                                                            //!< Reset: Call of rba_IoSigRtc_StopCounter()
                                                            //!< Reset: Diagnosis detected an error
    boolean                       isCounterStopped_b;       //!< Indicates that the counter is stopped
                                                            //!< Set:   Call of rba_IoSigRtc_StopCounter()
                                                            //!< Reset: Diagnosis "knows" about a newly started counter
} rba_IoSigRtc_StcStartValues_tst;

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Pointer to the selected post-build configuration data set
extern const rba_IoSigRtc_PBConfig_tst *rba_IoSigRtc_Prv_PbConfig_pcst;

#define  RBA_IOSIGRTC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H


#define  RBA_IOSIGRTC_START_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

// These functions are only needed for diagnosis, thus they are removed completely if no signals with diagnosis request
// are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)

// Functions used in shutdown
extern void rba_IoSigRtc_Prv_ShutdownLoop(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
extern boolean rba_IoSigRtc_Prv_IsSysInShDwn(void);

// Functions to pack and unpack ModeandDiagState-Byte
extern uint8 rba_IoSigRtc_Prv_PackModeAndDiagState (rba_IoSigRtc_stCntrModes_ten stModeStart_en,
                                                    boolean isDiagDone_b,
                                                    boolean isDiagSuccessful_b);
extern boolean rba_IoSigRtc_Prv_UnpackDiagDone(uint8 packedModeAndState_u8);
extern boolean rba_IoSigRtc_Prv_UnpackDiagSuccessful(uint8 packedModeAndState_u8);
extern rba_IoSigRtc_stCntrModes_ten rba_IoSigRtc_Prv_UnpackCounterMode(uint8 packedModeAndState_u8);

#endif

#define  RBA_IOSIGRTC_STOP_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

// This generated header provides the private declarations which are based on configuration
#include "rba_IoSigRtc_Cfg_Prv.h"

#endif

#endif

//! @}

