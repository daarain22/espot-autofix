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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigRtc_Prv.h"
#include "rba_IoSigRtc_Cbk.h"

#if (RBA_IOSIGRTC_CFG_MODULE_ACTIVE == STD_ON)

#include "WdgIf.h"
#if (!defined(WDGIF_AR_RELEASE_MAJOR_VERSION) || (WDGIF_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(WDGIF_AR_RELEASE_MINOR_VERSION) || (WDGIF_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_SyC.h"
#if (!defined(RBA_SYC_AR_RELEASE_MAJOR_VERSION) || (RBA_SYC_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_SYC_AR_RELEASE_MINOR_VERSION) || (RBA_SYC_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

const rba_IoSigRtc_PBConfig_tst *rba_IoSigRtc_Prv_PbConfig_pcst;

#define  RBA_IOSIGRTC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

#define  RBA_IOSIGRTC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

// Variable is only needed if diagnosis is activated for at least one of the signals
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
// Variables located in cleared section of memory are initialized with 0,
// thus the value of this variable is initially set to FALSE!
static boolean rba_IoSigRtc_Prv_IsSysInShDwn_b;
#endif

#define  RBA_IOSIGRTC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOSIGRTC_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if
// no diagnosis is requested for any of the signals. These functions are only needed for diagnosis, thus they are
// removed completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
static void rba_IoSigRtc_Prv_ComputeMinMaxAccInterval(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
// Functions to report errors
static void rba_IoSigRtc_Prv_HandleDiagnosisErrors(rba_IoSigRtc_idSignal_tu8 idSignal_u8,
                                                   sint8 nrDiagErrCntr_s8,
                                                   rba_IoSigRtc_stCntrModes_ten stMode_en);
static void rba_IoSigRtc_Prv_CheckErrorCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8,
                                               sint8 nrDiagErrCntr_s8,
                                               rba_IoSigRtc_stCntrModes_ten stMode_en);
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Cyclic process of rba_IoSigRtc
//
//! \rba_service_id #RBA_IOSIGRTC_SERVICE_ID_PROC
//! \rba_notreentrant
//! \rba_sync
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigRtc_Proc(void)
{
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if
// no diagnosis is requested for any of the signals. This function is only needed for diagnosis, thus it's
// functionality is removed completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
    const rba_IoSigRtc_SignalConfig_tst           *SigConf_pcst;
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterface_pcst;
    const rba_IoSigRtc_SignalNvRamData_tst        *SigNvRam_pcst;
          Efx_sint64                               devCurrLoc_s64                 = 0;
          Efx_sint64                               devAllowedLoc_s64              = 0;
          uint32                                   tiTicksPerAcc_u32              = 0;
          uint32                                   rba_IoSigRtc_tiSysTimeDiff_u32 = 0;
          uint32                                   tiDevAllowedNew_u32            = 0;
          sint32                                   tiDevNew_s32                   = 0;
          rba_IoSigRtc_tiCounter_tu32              rba_IoSigRtc_tiCounter_u32     = 0;
          rba_IoSigRtc_tiCounter_tu32              rba_IoSigRtc_tiCounterDiff_u32 = 0;
          rba_IoSigRtc_stCounter_tu32              rba_IoSigRtc_stCounter_u32     = 0;
          rba_IoSigRtc_stCntrModes_ten             rba_IoSigRtc_stMode_en         = rba_IoSigRtc_FreeRunngTimr_e;
          uint8_least                              nrSignals_qu8                  = 0;
          uint8_least                              idSignal_qu8                   = 0;
          uint8                                    xModeAndStateLoc_u8            = 0x00;
          boolean                                  isFirstEntry_b                 = FALSE;
          boolean                                  isDiagDoneLoc_b                = FALSE;
          boolean                                  isDiagSuccessfulLoc_b          = FALSE;
          rba_IoSigRtc_stCounterDiagReq_ten        reqDiagState_en[RBA_IOSIGRTC_NUM_SIGNALS] = {rba_IoSigRtc_stNoReq_e};

    //-----------------------------------------------------------------------------------------------------------------
    // Important Note: During this cyclic task none of rba_IoSigRtc's Counter APIs is called.
    //                 Instead the communication with the counter is realized by directly calling the functions
    //                 provided by the device drivers. Thus the remaining counter time is in COUNTER STEPS and not
    //                 in seconds (like it would be if we used rba_IoSigRtc's API functions).
    //-----------------------------------------------------------------------------------------------------------------

    // Check the pointer to the post-build configuration
    if ( NULL_PTR == rba_IoSigRtc_Prv_PbConfig_pcst )
    {
        // A nulled post-build pointer makes any useful actions impossible
        nrSignals_qu8 = 0; // This shortcuts the central for loop -> suppresses any actions
    }
    else
    {
        nrSignals_qu8 = RBA_IOSIGRTC_NUM_SIGNALS;
    }

    //-----------------------------------------------------------------------------------------------------------------
    // First step: Check if new diagnosis requests exist for the counter signals
    // Note:       The requests trigger state changes in the internal state variable for each counter signal
    //             Via the requests we decouple the API from the internal RAM variables. This has the benefit that
    //             we only need one protected section here at the beginning of the cyclic process.
    //-----------------------------------------------------------------------------------------------------------------
    SchM_Enter_rba_IoSigRtc_GlobalVariables();

    // Loop over all signals
    for ( idSignal_qu8 = 0; idSignal_qu8 < nrSignals_qu8; idSignal_qu8++ )
    {
        // Store diagnosis requests in local array
        reqDiagState_en[idSignal_qu8] = rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stReq_en;
        // If counter is started with diagnosis request, get startvalue of counter
        // Note: - The startvalue of the counter is stored by rba_IoSigRtc_SetCounter()-function since the delay between
        //         call of SetCounter and reading out the previously set value is approximately 30ms.
        //         The saved value is needed to restore the counter's original startvalue after bitflip diagnosis.
        //       - Additional to the startvalue of the counter the counter's mode also needs to be stored
        if ( rba_IoSigRtc_stReqStart_e == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stReq_en )
        {
            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartCounter_u32 =
                                                    rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].tiRemainingStart_u32;
            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en =
                                                          rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].stModeStart_en;

            // Counter diagnosis and counter itself are going to be started now --> isCounterStopped_b is FALSE.
            rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isCounterStopped_b = FALSE;
        }
        // Reset the diagnosis request for this counter signal
        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stReq_en  = rba_IoSigRtc_stNoReq_e;
    }

    SchM_Exit_rba_IoSigRtc_GlobalVariables();

    // Evaluate stored diagnosis requests
    for ( idSignal_qu8 = 0; idSignal_qu8 < nrSignals_qu8; idSignal_qu8++ )
    {
        switch ( reqDiagState_en[idSignal_qu8] )
        {
            case rba_IoSigRtc_stReqStart_e:
            {
                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en = rba_IoSigRtc_stCounterDiagPrepare_e;

                // Set DemEvent to DEM_EVENT_STATUS_PASSED as initial value
                rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                         RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE,
                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
            }
            break;

            case rba_IoSigRtc_stReqStop_e:
            {
                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en = rba_IoSigRtc_stCounterDiagIdle_e;
            }
            break;

            case rba_IoSigRtc_stReqAccuracy_e:
            {
                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en = rba_IoSigRtc_stCounterSyncDiagAccuracy_e;
                isFirstEntry_b = TRUE;

                // Set DemEvent to DEM_EVENT_STATUS_PASSED as initial value
                rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                         RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE,
                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
            }
            break;

            case rba_IoSigRtc_stNoReq_e:
            default:
            {
                // Do exactly nothing
            }
            break;
        }
    }

    //-----------------------------------------------------------------------------------------------------------------
    // Second step: Check the current diagnostic status of every signal and perform actions
    // Note:        The diagnostic state of each counter signal is exclusively used and written by this cyclic process.
    //              Therefore we can access this state variable without a need for a global lock.
    //-----------------------------------------------------------------------------------------------------------------
    for ( idSignal_qu8 = 0; idSignal_qu8 < nrSignals_qu8; idSignal_qu8++ )
    {
        SigConf_pcst         = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_qu8]);
        SigNvRam_pcst        = &(rba_IoSigRtc_Prv_PbConfig_pcst->NvRam_pacst[SigConf_pcst->idNvRamData_u8]);
        DeviceInterface_pcst = rba_IoSigRtc_DeviceConfig_acst[SigConf_pcst->idxDeviceType_u8].
                               DeviceInterfaceCounter_pcst;

        switch ( rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en )
        {
            case rba_IoSigRtc_stCounterDiagPrepare_e:
            {
                // Check if DeviceInterface contains any NULL_PTR
                if (    (DeviceInterface_pcst->GetCounter_pfct   == NULL_PTR)
                     || (DeviceInterface_pcst->SetCounter_pfct   == NULL_PTR)
                     || (DeviceInterface_pcst->StartCounter_pfct == NULL_PTR)
                     || (DeviceInterface_pcst->StopCounter_pfct  == NULL_PTR))
                {
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC, RBA_IOSIGRTC_E_API_UNSUP )

                    // Diagnosis is not able to work if a counter interface contains any NULL_PTR and furthermore
                    // a counter interface containing NULL_PTRs is not allowed: DemEventStatus is set to failed.
                    // Attention: Here, the counter is neither stopped nor is the underflow flag cleared, since
                    //            calling a NULL_PTR would crash the program.
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                }
                else
                {
                    // Restore original mode
                    rba_IoSigRtc_stMode_en = rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en;
                    // 1. Stop the counter to have well-defined initial state for diagnosis
                    // 2. Set the counter to its bit-flip check value
                    // Note: Start of counter is executed in DiagBitflipPrepare state. This is done because it could
                    //       be that the first flip of the counter happens immediately and thus the bitflipvalue would
                    //       never be read out in next state and diagnosis would fail.
                    /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand are known and intended. */
                    if (    ( E_OK == (*DeviceInterface_pcst->StopCounter_pfct)(SigConf_pcst->idSignal_u8) )
                         && ( E_OK == (*DeviceInterface_pcst->SetCounter_pfct )(SigConf_pcst->idSignal_u8,
                                                                                SigConf_pcst->tiDiagBitFlip_u32,
                                                                                rba_IoSigRtc_stMode_en) ) )
                    {

                        // Setup timings for bitflip diagnosis
                        // Note: Use TIM3 system time format. See Mcu_Report.txt for its properties
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32 =
                                                                                    Mcu_Rb_GetSysTimePart(TIM3);
                        // Note: The wait time is actually a timeout. And to be very generous we give the
                        //       counter twice the time to count down one step than he actually needs.
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiWaitMax_u32   =
                                                          MCU_RB_MS_TO_TIM3TICKS( 2u*(SigConf_pcst->tiRes_u32) );

                        // Everything went fine so far. Internal error counter is decremented by one.
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                        // First try of bitflip diagnosis!
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b = FALSE;

                        // Go to the next state
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en =
                                                                     rba_IoSigRtc_stCounterDiagBitFlipPrepare_e;
                    }
                    else
                    {
                        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                      RBA_IOSIGRTC_E_DIAG_CTR_PREPARE )
                        // Increase internal error counter of DemEvent by one
                        // Note: if the upper threshold is reached, the counter is brought into safe state and
                        //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                    }
                }
            }
            break;

            case rba_IoSigRtc_stCounterDiagBitFlipPrepare_e:
            {
                // Calculate the system time difference
                rba_IoSigRtc_tiSysTimeDiff_u32 = Mcu_Rb_GetSysTimePart(TIM3) -
                                                       rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32;
                // Check if the bitflip wait time has expired
                if ( rba_IoSigRtc_tiSysTimeDiff_u32 > rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiWaitMax_u32 )
                {
                    // Previously set value could not be read out (although API functions returned E_OK)
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC, RBA_IOSIGRTC_E_DIAG_CTR_PREPBITFLIP )

                    // Report error to Dem. The value is directly set to upper threshold, no prefailed state
                    // is used here.
                    // Note: if the upper threshold is reached, the counter is brought into safe state and
                    //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                }
                else if ( E_OK == (*DeviceInterface_pcst->GetCounter_pfct)( SigConf_pcst->idSignal_u8,
                                                                           &rba_IoSigRtc_tiCounter_u32,
                                                                           &rba_IoSigRtc_stMode_en,
                                                                           &rba_IoSigRtc_stCounter_u32 ) )
                {
                    // Everything went fine so far. Internal error counter is decremented by one.
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                    // Check if expected value and mode can be read out
                    if (    ( SigConf_pcst->tiDiagBitFlip_u32 == rba_IoSigRtc_tiCounter_u32 )
                         && ( rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en == rba_IoSigRtc_stMode_en ) )
                    {
                        if ( E_OK == (*DeviceInterface_pcst->StartCounter_pfct)( SigConf_pcst->idSignal_u8 ) )
                        {
                            // Everything went fine so far. Internal error counter is decremented by one.
                            rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                     RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                                     rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                     stMode_en);

                            // Go to the next state
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en = rba_IoSigRtc_stCounterDiagBitFlip_e;
                        }
                        else
                        {
                            RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                          RBA_IOSIGRTC_E_DIAG_CTR_PREPBITFLIP_ENOTOK )
                            // Increase internal error counter of DemEvent by one
                            // Note: if the upper threshold is reached, the counter is brought into safe state and
                            //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                            rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                     RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                                     rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                     stMode_en);
                        }
                    }
                    else
                    {
                        // Do exactly nothing (wait until correct value is read out)
                    }
                }
                else
                {
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                  RBA_IOSIGRTC_E_DIAG_CTR_PREPBITFLIP_ENOTOK )
                    // Increase internal error counter of DemEvent by one
                    // Note: if the upper threshold is reached, the counter is brought into safe state and
                    //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                }
            }
            break;

            case rba_IoSigRtc_stCounterDiagBitFlip_e:
            {
                // Calculate the system time difference
                rba_IoSigRtc_tiSysTimeDiff_u32 = Mcu_Rb_GetSysTimePart(TIM3) -
                                                       rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32;
                // Check if the bitflip wait time has expired
                if ( rba_IoSigRtc_tiSysTimeDiff_u32 > rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiWaitMax_u32 )
                {
                    // Counter is (partially) frozen. We can not trust it any more.
                    // - The frozen bit(s) could result in a counter value of zero before the remaining time elapses
                    // - Alternatively the highest used bit could be frozen as 1 thus the counter would never elapse
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC, RBA_IOSIGRTC_E_DIAG_CTR_BITFLIP )

                    // Report error to Dem. The value is directly set to upper threshold, no prefailed state
                    // is used here.
                    // Note: if the upper threshold is reached, the counter is brought into safe state and
                    //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                }
                else
                {
                    // Get the current remaining time on the counter
                    /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand are known and intended. */
                    if (    ( TRUE == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b )
                         || ( E_OK == (*DeviceInterface_pcst->GetCounter_pfct)( SigConf_pcst->idSignal_u8,
                                                                               &rba_IoSigRtc_tiCounter_u32,
                                                                               &rba_IoSigRtc_stMode_en,
                                                                               &rba_IoSigRtc_stCounter_u32 ) ) )
                    {
                        // Only if GetCounter returned E_OK, PREPASSED is sent to Dem. If it is second try: API fct
                        // wasn't called in if-statement above, and it is not needed to update error state.
                        if ( FALSE == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b)
                        {
                            // Everything went fine so far. Internal error counter is decremented by one.
                            rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                     RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                                     rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                     stMode_en);
                        }

                        // Check if all bits flipped (expected value is dependant on counting direction)
                        /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand are known and intended. */
                        if (    ( TRUE == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b )
                             || ( rba_IoSigRtc_tiCounter_u32 == ( SigConf_pcst->tiDiagBitFlip_u32 - 1u ) ) )
                        {
                            rba_IoSigRtc_tiCounter_u32 = rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartCounter_u32;
                            rba_IoSigRtc_stMode_en     = rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en;
                            // 1. Stop the counter
                            // 2. Restore the previous counter value
                            // 3. Start the counter
                            /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand are known and intended. */
                            if (    ( E_OK == (*DeviceInterface_pcst->StopCounter_pfct )( SigConf_pcst->idSignal_u8 ) )
                                 && ( E_OK == (*DeviceInterface_pcst->SetCounter_pfct  )( SigConf_pcst->idSignal_u8,
                                                                                          rba_IoSigRtc_tiCounter_u32,
                                                                                          rba_IoSigRtc_stMode_en ) )
                                 && ( E_OK == (*DeviceInterface_pcst->StartCounter_pfct)( SigConf_pcst->idSignal_u8 ) ) )
                            {
                                // Setup timings for counter accuracy diagnosis
                                // Note: Use TIM3 system time format. See Mcu_Report.txt for its properties
                                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32 =
                                                                                           Mcu_Rb_GetSysTimePart(TIM3);

                                // Current Error is 0.
                                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevCurr_s64 = 0;
                                // For the first diagnosis step, the allowed deviation is increased
                                // by tiDevAllowedNew_u32 to suppress side effects due to jitters in 10ms task and
                                // SPI transmission. If system is in ShDwn only a small additional buffer is required.
                                // Each counter step this value will be increased by tiCounterDev_u32 TIM3TICKS.
                                tiDevAllowedNew_u32 = 0;
                                if (FALSE == rba_IoSigRtc_Prv_IsSysInShDwn())
                                {
                                    tiDevAllowedNew_u32 = Mfx_Mul_u32u16_u32 ( SigConf_pcst->tiCounterDev_u32,
                                                                     (uint16) SigConf_pcst->nrCounterStepsAcc_u8 );
                                }
                                else
                                {
                                    tiDevAllowedNew_u32 = MCU_RB_MS_TO_TIM3TICKS(10u);
                                }
                                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevAllowed_s64 =
                                                                                      (Efx_sint64) tiDevAllowedNew_u32;

                                // Compute maximum and minimum wait time between two accuracy intervals.
                                rba_IoSigRtc_Prv_ComputeMinMaxAccInterval( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8 );

                                // Everything went fine so far. Internal error counter is decremented by one.
                                rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                         RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                         stMode_en);

                                // Go to the next state
                                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en =
                                                                          rba_IoSigRtc_stCounterDiagAccuracyPrepare_e;
                            }
                            else
                            {
                                RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                              RBA_IOSIGRTC_E_DIAG_CTR_BITFLIP_ENOTOK )

                                // Increase internal error counter of DemEvent by one
                                // Note: - If the upper threshold is reached, the counter is brought into safe state and
                                //         diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                                rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                         RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                         stMode_en);

                                // Since rba_IoSigRtc_tiCounter_u32 might have been set back to it's orig. start value
                                // (we don't know which of the three API calls in the if-clause above returned E_NOT_OK)
                                // --> rba_IoSigRtc_tiCounter_u32 could be != (SigConf_pcst->tiDiagBitFlip_u32 - 1).
                                // To make another try of completing bitflip diagnosis a flag is introduced, to
                                // tell bitflip diagnosis that it can directly start with preparation of accuracy
                                // diagnosis again!
                                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b = TRUE;
                            }
                        }
                    }
                    else
                    {
                        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                      RBA_IOSIGRTC_E_DIAG_CTR_BITFLIP_ENOTOK )

                        // Increase debounce counter / internal error counter of DemEvent by one
                        // Note: if the upper threshold is reached, the counter is brought into safe state and
                        //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                    }
                }
            }
            break;

            case rba_IoSigRtc_stCounterDiagAccuracyPrepare_e:
            {
                // Calculate the system time difference
                rba_IoSigRtc_tiSysTimeDiff_u32 = Mcu_Rb_GetSysTimePart(TIM3) -
                                                     rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32;

                // Allowed time for one accuracy check is exceeded -> >Error
                if (rba_IoSigRtc_tiSysTimeDiff_u32 >= rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiWaitMax_u32)
                {
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                  RBA_IOSIGRTC_E_DIAG_CTR_PREPACC )

                    // - Note: if the upper error threshold is reached, the counter is brought into safe state and
                    //   diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                }
                else
                {
                    // Wait until the startvalue of the counter (set at the end of bitflip diagnosis) is read out
                    // correctly. This needs to be done, because otherwise accuracy diagnosis could accidentally fail.
                    // Example: Counter started with 0x800000. Right before accuracy diagnosis the counter is set to
                    //          it's startvalue (0x80000) but rba_IoSigRtc_GetCounter() still returns the old 0x7FFFFF
                    //          from end of bitflip diagnosis. This unwantedly indicates for the accuracy diagnosis
                    //          that the first counter step has happened, and accuracy diagnosis measures the time since
                    //          the counter was started. Since the end of bitflip diagnosis is only about 10ms in the
                    //          past, this is too fast for one counter step and accuracy diagnosis stops the counter and
                    //          creates a DemEvent, due to the outdated countervalue it has read before.
                    if ( E_OK == (*DeviceInterface_pcst->GetCounter_pfct)( SigConf_pcst->idSignal_u8,
                                                                          &rba_IoSigRtc_tiCounter_u32,
                                                                          &rba_IoSigRtc_stMode_en,
                                                                          &rba_IoSigRtc_stCounter_u32 ) )
                    {
                        // Everything went fine so far. Decrement internal error counter
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                        if (    ( rba_IoSigRtc_tiCounter_u32 == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                tiStartCounter_u32 )
                             && ( rba_IoSigRtc_stMode_en     == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en ) )
                        {
                            // Bitflip diagnosis has been completed successfully and counter is started with
                            // original startvalue.
                            rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagBitflipDone_b  = TRUE;
                            // Go to the next state
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en =
                                                                          rba_IoSigRtc_stCounterDiagAccuracy_e;
                        }
                        else
                        {
                            // Do exactly nothing (wait until correct counter value is returned)
                        }
                    }
                    else
                    {
                        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                      RBA_IOSIGRTC_E_DIAG_CTR_PREPACC_ENOTOK)

                        // Increase debounce counter of DemEvent by one / internal error counter by one
                        // Note: if the upper threshold is reached, the counter is brought into safe state and
                        //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                    }
                }
            }
            break;

            case rba_IoSigRtc_stCounterDiagAccuracy_e:
            {
                // Calculate the system time difference
                rba_IoSigRtc_tiSysTimeDiff_u32 = Mcu_Rb_GetSysTimePart(TIM3) -
                                                     rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32;

                if ( E_OK == (*DeviceInterface_pcst->GetCounter_pfct)( SigConf_pcst->idSignal_u8,
                                                                      &rba_IoSigRtc_tiCounter_u32,
                                                                      &rba_IoSigRtc_stMode_en,
                                                                      &rba_IoSigRtc_stCounter_u32 ) )
                {
                    // Everything went fine so far. Decrement internal error counter
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                    // Calculate the absolute counter's time difference (in counter steps)
                    // For further processing it doesn't matter if we have a
                    // counter counting downwards or a counter counting upwards.
                    rba_IoSigRtc_tiCounterDiff_u32 =
                            Mfx_AbsDiff_u32u32_u32 ( rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartCounter_u32,
                                                     rba_IoSigRtc_tiCounter_u32 );

                    // Expected counter steps (increment/decrement) until next accuracy check occurred
                    if ( SigConf_pcst->nrCounterStepsAcc_u8 == rba_IoSigRtc_tiCounterDiff_u32 )
                    {
                        // Check if counter flips happened within expected timespan
                        if (    ( rba_IoSigRtc_tiSysTimeDiff_u32 < rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                   tiWaitMax_u32 )
                             && ( rba_IoSigRtc_tiSysTimeDiff_u32 > rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                   tiWaitMin_u32 ) )
                        {
                            // Counter is within allowed deviation for one accuracy interval.

                            // Calculate new current (global) deviation of the counter
                            // 1) First store current deviation in local variable
                            devCurrLoc_s64 = rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevCurr_s64;
                            // 2) Calculate deviation of current counter steps from expected time ( == counter error)
                            //    tiDevNew_s32 = (rba_IoSigRtc_tiSysTimeDiff_u32 - expected ticks per accuracy interval)
                            tiTicksPerAcc_u32 = Mfx_Mul_u32u16_u32 ( MCU_RB_MS_TO_TIM3TICKS(SigConf_pcst->tiRes_u32),
                                                                    (uint16) SigConf_pcst->nrCounterStepsAcc_u8);
                            tiDevNew_s32 = Mfx_Sub_u32u32_s32 ( rba_IoSigRtc_tiSysTimeDiff_u32, tiTicksPerAcc_u32 );
                            // 3) devCurr = devCurr + ( rba_IoSigRtc_tiSysTimeDiff_u32 - tiTicksPerAcc_u32 )
                            devCurrLoc_s64 = Efx_Add_s64s32_s64 ( devCurrLoc_s64, tiDevNew_s32 );
                            // 4) Write current global deviation back to global variable.
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevCurr_s64 = devCurrLoc_s64;

                            // Increase allowed deviation
                            // 1) First store current allowed deviation in local variable
                            devAllowedLoc_s64 = rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevAllowed_s64;
                            // 2) Compute allowed deviation per accuracy interval:
                            tiDevAllowedNew_u32 = Mfx_Mul_u32u16_u32 ( SigConf_pcst->tiCounterDev_u32,
                                                                       (uint16) SigConf_pcst->nrCounterStepsAcc_u8 );
                            // 3) devAllowed = devAllowed  + ( counter steps * allowed dev per counter step )
                            devAllowedLoc_s64 = Efx_Add_s64u32_s64 ( devAllowedLoc_s64, tiDevAllowedNew_u32 );
                            // 4) Write allowed global deviation back to global variable.
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevAllowed_s64 = devAllowedLoc_s64;

                            // Now check if counter runs within global accuracy boundaries
                            // (if(    ( ( tiDevAllowed_s64 - tiDevCurr_s64 ) > 0 )   -> dev. smaller than allowed dev
                            //      && ( ( tiDevAllowed_s64 + tiDevCurr_s64 ) > 0 ) ) -> neg. dev smaller than allowed
                            /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand are known and intended. */
                            if (    ( Efx_Add_s64s64_s64( devAllowedLoc_s64,
                                                          (Efx_Mul_s64s32_s64( devCurrLoc_s64, (sint32) (-1)) ) ) > 0 )
                                 && ( Efx_Add_s64s64_s64( devAllowedLoc_s64, devCurrLoc_s64 ) > 0 ))
                            {
                                // Note: Read operation to global boolean variable is atomic -> no global lock needed
                                if ( TRUE == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isDiagStateUpdateRequired_b )
                                {
                                    // Reset isDiagStateUpdateRequired flag.
                                    rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isDiagStateUpdateRequired_b = FALSE;

                                    // If counter was already stopped due to parallel call of rba_IoSigRtc_StopCounter()
                                    // it doesn't make sense to write obviously old values to ProtRam -> only write to
                                    // update diagnosis states if counter isn't stopped.
                                    if ( FALSE == rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isCounterStopped_b )
                                    {
                                        // Prepare packed mode & state, to reduce no. of commands while in global lock
                                        isDiagSuccessfulLoc_b = TRUE;
                                        isDiagDoneLoc_b       = TRUE;
                                        xModeAndStateLoc_u8 = rba_IoSigRtc_Prv_PackModeAndDiagState(
                                                                                                rba_IoSigRtc_stMode_en,
                                                                                                isDiagDoneLoc_b,
                                                                                                isDiagSuccessfulLoc_b);

                                        SchM_Enter_rba_IoSigRtc_GlobalVariables();

                                        // Set counter diagnosis state flag to TRUE (last diagnosis completed
                                        // successfully)
                                        rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagSuccessful_b = TRUE;
                                        rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagDone_b       = TRUE;

                                        (*SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8) = xModeAndStateLoc_u8;

                                        SchM_Exit_rba_IoSigRtc_GlobalVariables();
                                    }
                                } // End if (TRUE == ...isDiagStateUpdateRequired_b )

                                // Counter is OK
                                rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                         RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE,
                                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                         stMode_en);

                                if (TRUE == rba_IoSigRtc_Prv_IsSysInShDwn())
                                {
                                    // Finish counter diagnosis after first successful completion of accuracy check
                                    // in shutdown.
                                    rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en =
                                                                                      rba_IoSigRtc_stCounterDiagIdle_e;
                                }

                                if ( rba_IoSigRtc_tiCounter_u32 < SigConf_pcst->nrCounterStepsAcc_u8 )
                                {
                                    // Stop diagnosis cause counter will elapse within next accuracy diagnosis interval
                                    rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en =
                                                                                      rba_IoSigRtc_stCounterDiagIdle_e;
                                }
                                else
                                {
                                    // Continue with the next accuracy check interval
                                    // Set starttime of next diagnosis interval to current system time.
                                    rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32
                                                                                     += rba_IoSigRtc_tiSysTimeDiff_u32;
                                    rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartCounter_u32
                                                                                          = rba_IoSigRtc_tiCounter_u32;
                                }
                            }
                            else
                            {
                                // - Counter is either too slow or too fast -> report FAILED to Dem / set internal error
                                //   counter to it's maximum value.
                                // - Note: Application software interested in this DemEvent doesn't care
                                //   if counter is too slow or too fast -> no differentiation needed here

                                RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                              RBA_IOSIGRTC_E_DIAG_CTR_ACC_ALL )

                                // - Note: if the upper threshold is reached, the counter is brought into safe state and
                                //   diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                                rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                         RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                         stMode_en);
                            }
                        }
                        else
                        {
                            // - Counter steps since last accuracy check have been either way too slow or way too fast
                            //   -> report FAILED to Dem / set internal error counter to it's maximum value.
                            // - Note: Application software interested in this DemEvent doesn't care
                            //   if counter is too slow or too fast -> no differentiation needed here

                            RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                          RBA_IOSIGRTC_E_DIAG_CTR_ACC_SINGLE )

                            // - Note: if the upper error threshold is reached, the counter is brought into safe state
                            //   and diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                            rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                     RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                                     rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                     stMode_en);
                        }
                    }
                    else if (rba_IoSigRtc_tiSysTimeDiff_u32 >= rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiWaitMax_u32)
                    {
                        // If more time than the maximum wait time is passed, the counter is either
                        // way too slow or has even stopped. -> Quit diagnosis and report FAILED to Dem.

                        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                      RBA_IOSIGRTC_E_DIAG_CTR_ACC_SINGLE )

                        // - Note: if the upper error threshold is reached, the counter is brought into safe state and
                        //   diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                    }
                    else
                    {
                        // Do exactly nothing (stay in this state)
                    }
                }
                else
                {
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC, RBA_IOSIGRTC_E_DIAG_CTR_ACC_ENOTOK)

                    // Increase debounce counter of DemEvent by one / internal error counter by one
                    // Note: if the upper threshold is reached, the counter is brought into safe state and
                    //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                             RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                             rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                }
            }
            break;

            case rba_IoSigRtc_stCounterSyncDiagAccuracy_e:
            {
                uint32 tiSystemTimeCurr_u32;

                // If first entry of diagnosis after ECU start -> get current stop counter value
                if (    ( TRUE == isFirstEntry_b )
                     || ( TRUE == rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b ) )
                {
                    if ( E_OK == (*DeviceInterface_pcst->GetCounter_pfct)( SigConf_pcst->idSignal_u8,
                                                                          &rba_IoSigRtc_tiCounter_u32,
                                                                          &rba_IoSigRtc_stMode_en,
                                                                          &rba_IoSigRtc_stCounter_u32 ) )
                    {
                        // Save current stop counter value and current system time
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en            = rba_IoSigRtc_stMode_en;
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartCounter_u32   = rba_IoSigRtc_tiCounter_u32;
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32 = Mcu_Rb_GetSysTimePart(TIM3);

                        // Reset flags!
                        isFirstEntry_b = FALSE;
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b = FALSE;

                        // Diagnosis is now "aware" of the running counter -> isCounterStopped_b = FALSE
                        rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isCounterStopped_b  = FALSE;

                        // Compute maximum and minimum wait time between two accuracy intervals.
                        rba_IoSigRtc_Prv_ComputeMinMaxAccInterval( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8 );

                        // Everything went fine so far. Internal error counter is decremented by one.
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                    }
                    else
                    {
                        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                      RBA_IOSIGRTC_E_DIAG_CTR_SYNCACC_ENOTOK )

                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                        // To be able to try this step of diagnosis a second time this flag is needed!
                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isSecondTry_b = TRUE;
                    }
                }
                else
                {
                    // Get current stopcounter value
                    if ( E_OK == (*DeviceInterface_pcst->GetCounter_pfct)( SigConf_pcst->idSignal_u8,
                                                                          &rba_IoSigRtc_tiCounter_u32,
                                                                          &rba_IoSigRtc_stMode_en,
                                                                          &rba_IoSigRtc_stCounter_u32 ) )
                    {
                        // Everything went fine so far. Internal error counter is decremented by one.
                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);

                        tiSystemTimeCurr_u32 = Mcu_Rb_GetSysTimePart(TIM3);

                        // Check if counter changed it's value.
                        rba_IoSigRtc_tiCounterDiff_u32 = Mfx_AbsDiff_u32u32_u32 (
                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartCounter_u32,
                                                         rba_IoSigRtc_tiCounter_u32 );
                        rba_IoSigRtc_tiSysTimeDiff_u32 = tiSystemTimeCurr_u32 -
                                                        rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32;

                        if ( SigConf_pcst->nrCounterStepsAcc_u8 == rba_IoSigRtc_tiCounterDiff_u32 )
                        {
                            // Counter changed it's value -> start accuracy diagnosis now!
                            // Note: Use TIM3 system time format. See Mcu_Report.txt for its properties
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartDiagnosis_u32 = tiSystemTimeCurr_u32;
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiStartCounter_u32 = rba_IoSigRtc_tiCounter_u32;

                            // Current Error is 0. For the first diagnosis step, the allowed deviation is increased
                            // by tiDevAllowedNew_u32 to suppress side effects due to a jitter of the 10ms task.
                            // Each counter step this value will be increased by tiCounterDev_u32 TIM3TICKS.
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevCurr_s64    = 0;
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiDevAllowed_s64 =
                                   (Efx_sint64) Mfx_Mul_u32u16_u32 ( SigConf_pcst->tiCounterDev_u32,
                                                                     (uint16) SigConf_pcst->nrCounterStepsAcc_u8 );

                            // Note: tiWaitMax_u32 and tiWaitMin_u32 are already set at first entry of this state!

                            // Go to the next state
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stDiag_en =
                                                                              rba_IoSigRtc_stCounterDiagAccuracy_e;

                            // Tell cyclic process to update diagnosis state in ProtRam Block after first successful
                            // completion of accuracy diagnosis.
                            // Note: Single byte operation does not require global lock.
                            rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].isDiagStateUpdateRequired_b = TRUE;
                        }
                        // If more time than the resolution + 10% + x% (reqAccuracy) is passed, the counter is either
                        // way too slow or has even stopped. -> Quit diagnosis and report FAILED to Dem.
                        else if ( rba_IoSigRtc_tiSysTimeDiff_u32
                                                           > rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].tiWaitMax_u32 )
                        {
                            RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                          RBA_IOSIGRTC_E_DIAG_CTR_SYNCACC )

                            // Note: if status of DemEvent is FAILED, the counter is brought into safe state and
                            //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                            rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                     RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                                     rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].
                                                                     stMode_en);
                        }
                        else
                        {
                            // Do exactly nothing (stay in this state)
                        }
                    }
                    else
                    {
                        // GetCounter returned E_NOT_OK ->
                        // Increase debounce counter of DemEvent by one / internal error counter by one
                        // Note: if the upper threshold is reached, the counter is brought into safe state and
                        //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC,
                                                      RBA_IOSIGRTC_E_DIAG_CTR_SYNCACC_ENOTOK )

                        rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                 RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED,
                                                                 rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
                    }
                }
            }
            break;

            case rba_IoSigRtc_stCounterDiagIdle_e:
            {
                // Do exactly nothing
            }
            break;

            default:
            {
                // This part of the code should never be reached.
                RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_PROC, RBA_IOSIGRTC_E_DIAG_CTR_STATEERR )

                // Abort counter diagnosis
                // Note: if the upper threshold is reached, the counter is brought into safe state and
                //       diagnosis is aborted (set to rba_IoSigRtc_stCounterDiagIdle_e state).
                rba_IoSigRtc_Prv_HandleDiagnosisErrors( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                         RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                         rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stMode_en);
            }
            break;
        }
    }
#endif
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Computes the maximum and the minimum wait time between two accuracy checks.
//
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8    Identifies the counter whose boundaries shall be computed.
//---------------------------------------------------------------------------------------------------------------------
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if
// no diagnosis is requested for any of the signals. This function is only needed for diagnosis, thus it is removed
// completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
static void rba_IoSigRtc_Prv_ComputeMinMaxAccInterval(rba_IoSigRtc_idSignal_tu8 idSignal_u8)
{
    const rba_IoSigRtc_SignalConfig_tst           *SigConf_pcst;
    uint32                                         tiWaitMaxLoc_u32;
    uint32                                         tiWaitMinLoc_u32;
    uint32                                         tiWaitAddIncOff_u32;

    SigConf_pcst = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);

    // Calculate the maximum wait time until the next accuracy check.
    // For counters with resolutions of 1 second or bigger this time equals the current resolution plus an additional
    // percentage of offset. For faster counters the time between 2 accuracy checks may contain several counter steps.
    // This maximum wait time is needed as an error condition additional to the global accuracy check to be able to
    // detect extreme deviations of the counter fast enough, and to be able to detect if the counter has stopped.
    // Example: - tiRes_u32                    = 1000 ms
    //          - reqAccuracy                  = 5%
    //          - tiCounterDev_u32             = 5% of tiRes_u32
    //          - Additional single inc offset = 10 % of tiRes_u32
    //          - Allowed maximum wait time    = ( tiRes_u32 + 15% ) * counterStepsPerAccInterval
    // Step1: Time between two accuracy checks must be at least the time the counter needs for one step
    //        tiWaitMax = tiRes_u32
    tiWaitMaxLoc_u32 = MCU_RB_MS_TO_TIM3TICKS(SigConf_pcst->tiRes_u32);
    // Step2: Add Allowed counter deviation (accuracy dependant) per counter step to tiRes_u32
    //        tiWaitMax = tiRes_u32 + tiCounterDev_u32 = tiRes_u32 + 5%
    tiWaitMaxLoc_u32 = tiWaitMaxLoc_u32 + SigConf_pcst->tiCounterDev_u32;
    // Step2: Additional 10% deviation per counter step are allowed for each single accuracy check
    //        1) tiWaitAddIncOff_u32 = tiRes_u32 * 10
    tiWaitAddIncOff_u32 = Mfx_Mul_u32u16_u32 ( MCU_RB_MS_TO_TIM3TICKS(SigConf_pcst->tiRes_u32),
                                               (uint16) RBA_IOSIGRTC_SINGLE_INC_OFF );
    //        2) tiWaitAddIncOff_u32 = ((tiRes_u32 * 10 )/100) = 10% of tiRes_u32
    tiWaitAddIncOff_u32 = Mfx_Div_u32u16_u32( tiWaitAddIncOff_u32, (uint16) 100 );
    // Step3: Add the additional 10% offset to allowed counter deviation.
    //        tiWaitMax is now the allowed deviation for a single counter step.
    //        tiWaitMax = tiRes_u32 + 5% + 10%
    tiWaitMaxLoc_u32 = tiWaitMaxLoc_u32 + tiWaitAddIncOff_u32;
    // Step4: The time between two accuracy intervals can contain several counter steps.
    //        tiWaitMax = ( tiRes_u32 + 5% + 10% ) * nrStepsPerAcc
    tiWaitMaxLoc_u32 = Mfx_Mul_u32u16_u32 ( tiWaitMaxLoc_u32, (uint16) SigConf_pcst->nrCounterStepsAcc_u8 );
    // Store tiWaitMax in global variable
    rba_IoSigRtc_CounterDiag_ast[idSignal_u8].tiWaitMax_u32 = tiWaitMaxLoc_u32;

    // Calculate minimum wait time until next accuracy check. If counter has reached expected value faster than
    // this time, it is no longer feasible.
    // tiWaitMin_u32 = ( tiRes_u32 -5% -10% ) * counterStepsPerAccInterval
    // Step1: tiWaitMin = tiRes_u32
    tiWaitMinLoc_u32 = MCU_RB_MS_TO_TIM3TICKS(SigConf_pcst->tiRes_u32);
    // Step2: Subtract allowed counter deviation (accuracy dependant) per counterstep from tiRes_u32
    //        tiWaitMin = tiRes_u32 - tiCounterDev_u32 = tiRes_u32 - 5%
    tiWaitMinLoc_u32 = tiWaitMinLoc_u32 - SigConf_pcst->tiCounterDev_u32;
    // Step2: Additional 10% deviation per counter step are allowed for each single accuracy check.
    //        tiWaitAddIncOff_u32 is already computed for tiWaitMax!
    // Step3: Subtract the additional 10% offset from minimum wait time.
    //        tiWaitMin is now the allowed negative deviation for a single counter step.
    //        tiWaitMin = tiRes_u32 - 5% - 10%
    tiWaitMinLoc_u32 = tiWaitMinLoc_u32 - tiWaitAddIncOff_u32;
    // Step4: The time between two accuracy intervals can contain several counter steps.
    //        tiWaitMin = ( tiRes_u32- 5% - 10% ) * nrStepsPerAcc
    tiWaitMinLoc_u32 = Mfx_Mul_u32u16_u32 ( tiWaitMinLoc_u32, (uint16) SigConf_pcst->nrCounterStepsAcc_u8 );
    // Store tiWaitMin in global variable
    rba_IoSigRtc_CounterDiag_ast[idSignal_u8].tiWaitMin_u32 = tiWaitMinLoc_u32;
}
#endif


//---------------------------------------------------------------------------------------------------------------------
//! \brief Updates internal error counter according to the current state of the diagnosis.
//!        Afterwards rba_IoSigRtc_Prv_CheckErrorCounter is called, where the state of the DemEvent is updated.
//
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8       Identifies the counter whose DemEventStatus shall be updated
//! \param [in]  nrDiagErrCntr_s8  Errorstate of the counter
//! \param [in]  stMode_en         Current mode of the counter
//---------------------------------------------------------------------------------------------------------------------
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if
// no diagnosis is requested for any of the signals.This function is only needed for diagnosis, thus it is removed
// completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
static void rba_IoSigRtc_Prv_HandleDiagnosisErrors(rba_IoSigRtc_idSignal_tu8 idSignal_u8,
                                                   sint8 nrDiagErrCntr_s8,
                                                   rba_IoSigRtc_stCntrModes_ten stMode_en)
{
    // Set internal diagnosis error counter.
    // No Global lock needed here, since this function is only called in diagnosis task and during shutdown.
    switch (nrDiagErrCntr_s8)
    {
        case RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE:
        {
            rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 = RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE;
        }
        break;
        case RBA_IOSIGRTC_DIAG_ERR_CNTR_PREPASSED:
        {
            if ( rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 > RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE)
            {
                rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 -= 1;
            }
        }
        break;
        case RBA_IOSIGRTC_DIAG_ERR_CNTR_PREFAILED:
        {
            if (rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 < RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE )
            {
                rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 += 1;
            }
        }
        break;
        case RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE:
        default:
        {
            rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 = RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE;
        }
        break;
    }

    // Report current DemEventStatus to Dem and if necessary stop counter, as well.
    rba_IoSigRtc_Prv_CheckErrorCounter( idSignal_u8,
                                        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8,
                                        stMode_en );

}
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Reports current error status of diagnosis to Dem and, if necessary, brings counter into safe state.
//
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8       Identifies the counter whose error counter shall be updated
//! \param [in]  nrDiagErrCntr_s8  Errorstate of the counter
//! \param [in]  stMode_en         Current mode of the counter
//---------------------------------------------------------------------------------------------------------------------
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if
// no diagnosis is requested for any of the signals. This function is only needed for diagnosis, thus it is removed
// completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
static void rba_IoSigRtc_Prv_CheckErrorCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8,
                                               sint8 nrDiagErrCntr_s8,
                                               rba_IoSigRtc_stCntrModes_ten stMode_en)
{
    const rba_IoSigRtc_SignalConfig_tst           *SigConf_pcst;
    const rba_IoSigRtc_SignalNvRamData_tst        *SigNvRam_pcst;
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterface_pcst;
    uint32                                         tiRemaining_u32     = 0;
    uint8                                          xModeAndStateLoc_u8 = 0;
    boolean                                        isDiagSuccessfulLoc_b;
    boolean                                        isDiagDoneLoc_b;

    SigConf_pcst = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);

    if ( nrDiagErrCntr_s8 <= RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE )
    {
        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 = RBA_IOSIGRTC_DIAG_ERR_CNTR_MIN_VALUE;

        // Only report PASSED to Dem if Diagnosis is completed at least once (bitflip + accuracy check)
        if (TRUE == rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagDone_b)
        {
            // Report PASSED state to Dem
            Dem_ReportErrorStatus( SigConf_pcst->idDemEvent_u16, DEM_EVENT_STATUS_PASSED );
        }
    }
    // Check if Diagnosis error counter has reached it's max value!
    else if ( nrDiagErrCntr_s8 >= RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE )
    {
        DeviceInterface_pcst = rba_IoSigRtc_DeviceConfig_acst[SigConf_pcst->idxDeviceType_u8].
                               DeviceInterfaceCounter_pcst;
        SigNvRam_pcst        = &(rba_IoSigRtc_Prv_PbConfig_pcst->NvRam_pacst[SigConf_pcst->idNvRamData_u8]);

        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].nrDiagErrCntr_s8 = RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE;

        // Report FAILED state to Dem
        // Note: This part of the code can only be reached if diagnosis is activated for the signal.
        //       So there is no need to check the DemEvent ID for a valid value.
        Dem_ReportErrorStatus( SigConf_pcst->idDemEvent_u16, DEM_EVENT_STATUS_FAILED );

        // Check if mode is in a defined state, if not set it to rba_IoSigRtc_FreeRunngTimr_e as default value.
        // This is done to ensure, that no invalid mode is written to NvM.
        if (    ( stMode_en < rba_IoSigRtc_EcuOffTimeMeas_e )
             || ( stMode_en > rba_IoSigRtc_FreeRunngTimr_e ) )
        {
            stMode_en = rba_IoSigRtc_FreeRunngTimr_e;
        }

        if (    ( NULL_PTR != DeviceInterface_pcst->StopCounter_pfct )
             && ( NULL_PTR != DeviceInterface_pcst->SetCounter_pfct ) )
        {
            // Stop the counter (returnvalue doesn't matter, since we already are in error state)
            (void) DeviceInterface_pcst->StopCounter_pfct( SigConf_pcst->idSignal_u8 );
            // Compute "safe" counter value: reqRange/2 = reqRange >> 1
            tiRemaining_u32 = (rba_IoSigRtc_CounterDiag_ast[idSignal_u8].reqRangeSteps_u32 >> 1u);
            // Clear underflow flag (set counter to value > 0)
            // Returnvalue doesn't matter, since we already are in error state.
            (void) DeviceInterface_pcst->SetCounter_pfct( SigConf_pcst->idSignal_u8,
                                                          tiRemaining_u32,
                                                          stMode_en);
        }

        // Set counter diagnosis state flag to FALSE (last diagnosis not successful) and isDiagDone to TRUE
        // 1) Set the local flags, to pack mode and state into one 8bit value.
        isDiagSuccessfulLoc_b = FALSE;
        isDiagDoneLoc_b       = TRUE;
        xModeAndStateLoc_u8 = rba_IoSigRtc_Prv_PackModeAndDiagState(stMode_en,
                                                                    isDiagDoneLoc_b,
                                                                    isDiagSuccessfulLoc_b);
        // 2) Set global flags -> use global lock
        SchM_Enter_rba_IoSigRtc_GlobalVariables();

        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagSuccessful_b        = isDiagSuccessfulLoc_b;
        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagDone_b              = isDiagDoneLoc_b;
        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b = FALSE;

        (*SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8) = xModeAndStateLoc_u8;

        SchM_Exit_rba_IoSigRtc_GlobalVariables();

        // Abort counter diagnosis
        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].stDiag_en = rba_IoSigRtc_stCounterDiagIdle_e;

    }
    else
    {
        // Do exactly nothing!
    }
}
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Loop that calls cyclic diagnosis function while system is in shutdown
//
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8    Identifies the counter which shall be tested
//---------------------------------------------------------------------------------------------------------------------
// This function is only needed for diagnosis, thus it is removed completely if no signals with diagnosis request
// are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
void rba_IoSigRtc_Prv_ShutdownLoop(rba_IoSigRtc_idSignal_tu8 idSignal_u8)
{
    do
    {
        rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
        WdgIf_Rb_WatchDogHandle();              // Serve external watchdog
        rba_IoSigRtc_Proc();
    }
    // Stay in loop until diagnosis has finished
    while (rba_IoSigRtc_CounterDiag_ast[idSignal_u8].stDiag_en != rba_IoSigRtc_stCounterDiagIdle_e);
}
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns current state of system (differentiates only between shutdown or not shutdown mode)
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync

//! \rba_IoSigRtc_Prv_IsSysInShDwn_b TRUE    System is in shutdown mode
//! \rba_IoSigRtc_Prv_IsSysInShDwn_b FALSE   System is in any other mode than shutdown
//---------------------------------------------------------------------------------------------------------------------
// This function is only needed for diagnosis, thus it is removed completely if no signals with diagnosis request
// are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
boolean rba_IoSigRtc_Prv_IsSysInShDwn(void)
{
    return rba_IoSigRtc_Prv_IsSysInShDwn_b;
}
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Called when system is about to get in shutdown state.
//!        Informs rba_IoSigRtc code about the beginning of the ECU shutdown.
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigRtc_ShDwn(void)
{
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if no
// diagnosis is requested for any of the signals. This function is only needed for diagnosis, thus it's
// functionality is removed completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
    // Tell rba_IoSigRtc that the system is in shutdown mode and no cyclic task can be processed any more
    // No global lock needed here, cause this function is called only from master core.
    rba_IoSigRtc_Prv_IsSysInShDwn_b = TRUE;
#endif
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Shall be scheduled at the beginning of the systems shutdown state.
//!        This function checks if any counter is running with initial diagnosis not yet completed.
//!        If necessary, it ensures that this initial diagnosis is completed before the ECU is switched off.
//!        Initial diagnosis includes bitflip diagnosis + one increment of accuracy diagnosis.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_SHDWN_FINISH_DIAG
//! \rba_notreentrant
//! \rba_sync
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigRtc_ShDwn_FinishCntrDiag(void)
{
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if no
// diagnosis is requested for any of the signals. This function is only needed for diagnosis, thus it's
// functionality is removed completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
    const rba_IoSigRtc_SignalConfig_tst           *SigConf_pcst          = NULL_PTR;
          rba_IoSigRtc_tiCounter_tu32              tiRemaining_u32       = 0;
          rba_IoSigRtc_stCounter_tu32              stCounter_u32         = 0;
          rba_IoSigRtc_stCntrModes_ten             stMode_en             = rba_IoSigRtc_FreeRunngTimr_e;
          uint8_least                              nrSignals_qu8         = 0;
          rba_IoSigRtc_idSignal_tu8                idSignal_u8           = 0;

    // Check pointer to the post-build configuration
    if ( NULL_PTR != rba_IoSigRtc_Prv_PbConfig_pcst )
    {
        nrSignals_qu8 = RBA_IOSIGRTC_NUM_SIGNALS;
        // Loop over all signals
        for ( idSignal_u8 = 0; idSignal_u8 < nrSignals_qu8; idSignal_u8++ )
        {
            rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
            WdgIf_Rb_WatchDogHandle();              // Serve external watchdog

            SigConf_pcst = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);

            // Check if diagnosis is enabled
            if ( TRUE == SigConf_pcst->useDiag_b )
            {
                // Check if a counter is running with diagnosis enabled and initial diagnosis not finished yet
                if ( E_OK == rba_IoSigRtc_GetCounter( idSignal_u8, &tiRemaining_u32, &stMode_en, &stCounter_u32 ) )
                {
                    /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand are known and intended. */
                    if (    (TRUE  == Bfx_TstBitMask_u32u32_u8(stCounter_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING))
                         && (FALSE == Bfx_TstBitMask_u32u32_u8(stCounter_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_DONE)) )
                    {

                        // Restart counter and counter diagnosis with the startvalues returned by GetCounter.
                        /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand are known and intended. */
                        if (    ( E_OK != rba_IoSigRtc_StopCounter (idSignal_u8) )
                             || ( E_OK != rba_IoSigRtc_SetCounter  (idSignal_u8,
                                                                    tiRemaining_u32,
                                                                    stMode_en) )
                             || ( E_OK != rba_IoSigRtc_StartCounter(idSignal_u8) ) )
                        {
                            // Error while calling API functions:
                            // If not done already -> Counter and counter diagnosis are stopped
                            rba_IoSigRtc_Prv_HandleDiagnosisErrors( idSignal_u8,
                                                                    RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                                    stMode_en );
                        }
                    }
                }
                else
                {
                    // Error while calling API functions:
                    // If not done already -> Counter and counter diagnosis are stopped
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( idSignal_u8,
                                                            RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                            stMode_en );
                }
            }
        }
    }
#endif
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Shall be scheduled at the end of the systems shutdown state, directly before the last call of
//!        ProcessAllNvMBlocks function and after all other API calls of rba_IoSigRtc's counter APIs.
//!        This function checks which of the counters was used since the last PowerOn of the ECU.
//!        It marks the NvM-Blocks of each used counter via call of NvM_WriteBlock, to be later written into NvRam.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_SHDWN_QUEUE_NVM
//! \rba_notreentrant
//! \rba_sync
//---------------------------------------------------------------------------------------------------------------------
void rba_IoSigRtc_ShDwn_QueueBlocksInNvM(void)
{
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if no
// diagnosis is requested for any of the signals. This function is only needed for diagnosis, thus it's
// functionality is removed completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
    const rba_IoSigRtc_SignalConfig_tst           *SigConf_pcst          = NULL_PTR;
    const rba_IoSigRtc_SignalNvRamData_tst        *SigNvRam_pcst         = NULL_PTR;
          uint8_least                              nrSignals_qu8         = 0;
          rba_IoSigRtc_idSignal_tu8                idSignal_u8           = 0;

    // Check pointer to the post-build configuration
    if ( NULL_PTR != rba_IoSigRtc_Prv_PbConfig_pcst )
    {
        nrSignals_qu8 = RBA_IOSIGRTC_NUM_SIGNALS;
        // Loop over all signals
        for ( idSignal_u8 = 0; idSignal_u8 < nrSignals_qu8; idSignal_u8++ )
        {
            rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
            WdgIf_Rb_WatchDogHandle();              // Serve external watchdog

            SigConf_pcst  = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);
            SigNvRam_pcst = &(rba_IoSigRtc_Prv_PbConfig_pcst->NvRam_pacst[SigConf_pcst->idNvRamData_u8]);

            // Check if diagnosis is enabled
            if ( TRUE == SigConf_pcst->useDiag_b )
            {
                // Write the current Block status to NvM.
                // Note: If current state doesn't differ from the one stored in NvM -> NvM handler doesn't write the
                //       same value again.
                if ( E_OK != NvM_WriteBlock(SigNvRam_pcst->rba_IoSigRtc_NvRamId_u16,
                                           (void*) SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8) )
                {
                    RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_SHDWN_QUEUE_NVM,
                                                   RBA_IOSIGRTC_E_NVM_WRITE_NOTOK )

                     // Error while calling NvM_WriteBlock function, no diagnosis information can be stored.
                     // -> Counter is stopped!
                    rba_IoSigRtc_Prv_HandleDiagnosisErrors( idSignal_u8, RBA_IOSIGRTC_DIAG_ERR_CNTR_MAX_VALUE,
                                                            rba_IoSigRtc_CounterDiag_ast[idSignal_u8].stMode_en);
                }
            }
        }
    }
#endif
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Combines counter mode and state of bitflip diagnosis into one 8bit variable to use NvRam more effectively.
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]   stModeStart_en       Mode of the counter
//! \param [in]   isDiagDone_b         Indicates if diagnosis is completed at least one time
//! \param [in]   isDiagSuccessful_b   Indicates if last diagnosis was successful
//! \param [out]  retVal_u8            uint8 value with combined counter mode and diagnosis status
//---------------------------------------------------------------------------------------------------------------------
// This function is only needed for diagnosis, thus it is removed completely if no signals with diagnosis request
// are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
uint8 rba_IoSigRtc_Prv_PackModeAndDiagState (rba_IoSigRtc_stCntrModes_ten stModeStart_en,
                                             boolean isDiagDone_b,
                                             boolean isDiagSuccessful_b)
{
    uint8 retVal_u8 = 0x00;

    // Map counter mode to lower 4 Bits
    retVal_u8  = (uint8) ( (uint8) stModeStart_en & 0x0Fu);

    // Add state of diagnosis to 4th and 5th bit.
    if ( FALSE != isDiagDone_b )
    {
        retVal_u8 |= RBA_IOSIGRTC_ST_MASK_DIAGDONE;       // Set DiagDone bit in packed mode and state
    }
    if ( FALSE != isDiagSuccessful_b )
    {
        retVal_u8 |= RBA_IOSIGRTC_ST_MASK_DIAGSUCCESSFUL; // Set DiagSuccessful bit in packed mode and state
    }

    return retVal_u8;
}
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Extracts state of the diagnosis done bit from combined uint8, which stores the counter mode
//!        and the diagnosis status.
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]   packedModeAndState_u8  uint8 value with combined counter mode and diagnosis status
//! \param [out]  retVal_b               State of isDiagDone flag
//---------------------------------------------------------------------------------------------------------------------
// This function is only needed for diagnosis, thus it is removed completely if no signals with diagnosis request
// are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
boolean rba_IoSigRtc_Prv_UnpackDiagDone(uint8 packedModeAndState_u8)
{
    return Bfx_TstBitMask_u8u8_u8(packedModeAndState_u8, RBA_IOSIGRTC_ST_MASK_DIAGDONE);
}
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Extracts state of the isDiagSuccessful bit from combined uint8, which stores the counter mode
//!        and the diagnosis status.
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]   packedModeAndState_u8  uint8 value with combined counter mode and diagnosis status
//! \param [out]  retVal_b               State of isDiagSuccessful flag
//---------------------------------------------------------------------------------------------------------------------
// This function is only needed for diagnosis, thus it is removed completely if no signals with diagnosis request
// are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
boolean rba_IoSigRtc_Prv_UnpackDiagSuccessful(uint8 packedModeAndState_u8)
{
    return Bfx_TstBitMask_u8u8_u8(packedModeAndState_u8, RBA_IOSIGRTC_ST_MASK_DIAGSUCCESSFUL);
}
#endif

//---------------------------------------------------------------------------------------------------------------------
//! \brief Extracts counter mode from combined uint8, which stores the counter mode and the diagnosis status.
//
//! \rba_service_id NONE
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]   packedModeAndState_u8  uint8 value with combined counter mode and diagnosis status
//! \param [out]  retVal_en              Extracted counter mode
//---------------------------------------------------------------------------------------------------------------------
// This function is only needed for diagnosis, thus it is removed completely if no signals with diagnosis request
// are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
rba_IoSigRtc_stCntrModes_ten rba_IoSigRtc_Prv_UnpackCounterMode(uint8 packedModeAndState_u8)
{
    /* MR12 RULE 10.5,10.8 VIOLATION: It is ensured that uint value does not exceed the enum's range */
    return (rba_IoSigRtc_stCntrModes_ten) ( packedModeAndState_u8 & 0x0Fu );
}
#endif

#define  RBA_IOSIGRTC_STOP_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

#endif

//! @}

