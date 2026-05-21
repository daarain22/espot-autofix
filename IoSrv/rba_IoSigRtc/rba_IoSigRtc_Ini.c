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

#include "rba_IoSigRtc.h"
#include "rba_IoSigRtc_Prv.h"

#if (RBA_IOSIGRTC_CFG_MODULE_ACTIVE == STD_ON)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
static void rba_IoSigRtc_Prv_IniReportErrorToDem( rba_IoSigRtc_idSignal_tu8 idSignal_u8,
                                                  rba_IoSigRtc_stCntrModes_ten stMode_en);
#endif
//---------------------------------------------------------------------------------------------------------------------
//! \brief Initializes rba_IoSigRtc internal variables
//
//! This function initially checks if any counter with requested diagnosis feature is running and sets requested
//! diagnosis state according to the counter's state
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_INI
//! \rba_notreentrant
//! \rba_sync
//---------------------------------------------------------------------------------------------------------------------

void rba_IoSigRtc_Ini(void)
{
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if
// no diagnosis is requested for any of the signals. This function is only needed for diagnosis, thus it's
// functionality is removed completely if no signals with diagnosis request are existing.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
    const rba_IoSigRtc_SignalConfig_tst           *SigConf_pcst          = NULL_PTR;
    const rba_IoSigRtc_SignalNvRamData_tst        *SigNvRam_pcst         = NULL_PTR;
          rba_IoSigRtc_tiCounter_tu32              tiRemainingLocRam_u32 = 0;
          rba_IoSigRtc_tiCounter_tu32              tiRemainingLocStc_u32 = 0;
          rba_IoSigRtc_stCounter_tu32              stCounterLoc_u32      = 0;
          rba_IoSigRtc_stCntrModes_ten             stModeLocStc_en       = rba_IoSigRtc_EcuOffTimeMeas_e;
          rba_IoSigRtc_stCntrModes_ten             stModeLocRam_en       = rba_IoSigRtc_EcuOffTimeMeas_e;
          uint8_least                              idSignal_qu8          = 0;
          uint8_least                              nrSignals_qu8         = 0;
          NvM_RequestResultType                    resultNvM             = NVM_REQ_OK;
          Std_ReturnType                           retVal_u8             = E_OK;
          boolean                                  isRunng_b             = FALSE;
          boolean                                  isNvMReadSuccessful_b = TRUE;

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

    // Loop over all signals
    for ( idSignal_qu8 = 0; idSignal_qu8 < nrSignals_qu8; idSignal_qu8++ )
    {
        SigConf_pcst = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_qu8]);

        if ( TRUE == SigConf_pcst->useDiag_b)
        {
            SigNvRam_pcst = &(rba_IoSigRtc_Prv_PbConfig_pcst->NvRam_pacst[SigConf_pcst->idNvRamData_u8]);

            // Initialize NvM Flag with TRUE.
            isNvMReadSuccessful_b = TRUE;

            // Convert requested Range from seconds to counter steps (only if counter resolution is != 1[s])
            if (RBA_IOSIGRTC_API_RES_IN_MS != SigConf_pcst->tiRes_u32)
            {
                // reqRangeSteps = (reqRange * 1000) [ms] / tiRes_u32 [ms]
                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].reqRangeSteps_u32 =
                                                    Mfx_MulDiv_u32u32u32_u32( SigConf_pcst->reqRange_u32,
                                                                              (uint32) RBA_IOSIGRTC_API_RES_IN_MS,
                                                                              SigConf_pcst->tiRes_u32 );
            }
            else
            {
                rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].reqRangeSteps_u32 = SigConf_pcst->reqRange_u32;
            }

            // 1) Read out values from ProtRam & NvRam
            //    Check if there is data in ProtRam (Soft- or Software-Reset has happened).
            //    If no data is stored in ProtRam the NvM block needs to be restored.
            if ( 0 == (*SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8) )
            {
                // NOTE: Needs to be called after Memstack init has successfully completed.
                // Read out diagnosis states from NvRam
                retVal_u8 = NvM_ReadBlock( SigNvRam_pcst->rba_IoSigRtc_NvRamId_u16,
                                           SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8 );

                if(retVal_u8 == E_OK)
                {
                    // Order was accepted, loop until the NvM order is finished
                    do
                    {
                        // Call the NvM main function and get its status
                        NvM_MainFunction();
                        // Call main functions of the underlying SW components
                        MemIf_Rb_MainFunction();
                        // Get status
                        (void) NvM_GetErrorStatus(SigNvRam_pcst->rba_IoSigRtc_NvRamId_u16, &resultNvM);
                    }
                    while(NVM_REQ_PENDING == resultNvM);

                    // Check if NvM Read operation could not be completed successfully
                    if (NVM_REQ_OK != resultNvM)
                    {
                        // Set internal NvM read error - flag
                        isNvMReadSuccessful_b = FALSE;
                    }
                }
                else
                {
                    // Set internal NvM read error - flag
                    isNvMReadSuccessful_b = FALSE;
                }
            }

            // 2) Check if counter is running and later evaluate NvM Block values
            //    The counter value is read before the NvM Block values are evaluated, because the counter mode is
            //    from GetCounter is used in case of an NVM Error.
            if( E_OK == rba_IoSigRtc_GetCounter( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                 &tiRemainingLocStc_u32,
                                                 &stModeLocStc_en,
                                                 &stCounterLoc_u32) )
            {
                // Extract information if counter is running from status bitfield
                isRunng_b = Bfx_TstBitMask_u32u32_u8(stCounterLoc_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING);

                // 2a) Check if the FirstInit value (stored in rba_IoSigRtc_NvM_ROM_Blk_cu8) is written to NvM block
                if ( rba_IoSigRtc_NvM_ROM_Blk_cu8 == (*SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8) )
                {
                    // Do not report Det error if block doesn't exist in NvRam because it's no error if counter
                    // wasn't in use, yet. But the counter is stopped (in case it is running)
                    // and all diagnosis states are set to FALSE.
                    if (E_OK == rba_IoSigRtc_StopCounter ((rba_IoSigRtc_idSignal_tu8) idSignal_qu8))
                    {
                        rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagDone_b              = FALSE;
                        rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagBitflipDone_b       = FALSE;
                        rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagSuccessful_b        = FALSE;
                        rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isCounterStartTriggered_b = FALSE;
                    }
                    else
                    {
                        RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INI,
                                                       RBA_IOSIGRTC_E_INI_NOTOK )

                        // Error while stopping the counter. DEM_EVENT_STATUS_FAILED is reported to Dem.
                        // Since there is no data written to NvM, the mode from GetCounter is used to bring
                        // counter into safe state.
                        rba_IoSigRtc_Prv_IniReportErrorToDem ( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                stModeLocStc_en);
                    }
                }
                // 2b) Evaluate countervalues stored in ProtRam or NvRam: restore previous diagnosis state of counter
                else if ( TRUE == isNvMReadSuccessful_b )
                {
                    // Set state of isDiagSuccessful-flag to the state it had before ECU was switched off
                    rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagSuccessful_b =
                           rba_IoSigRtc_Prv_UnpackDiagSuccessful((*SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8));

                    // Extract mode and diagDone bit since they are used in both branches of the if/else-statement
                    stModeLocRam_en = rba_IoSigRtc_Prv_UnpackCounterMode((*SigNvRam_pcst
                                                                           ->rba_IoSigRtc_StcNvRamStartValues_pu8));
                    rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagDone_b =
                                rba_IoSigRtc_Prv_UnpackDiagDone ((*SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8));

                    if (    (FALSE == rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagSuccessful_b)
                         && (TRUE  == rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagDone_b ) )
                    {
                        // Diagnosis error was stored in NvM, thus DEM_EVENT_STATUS_FAILED is reported to Dem to restore
                        // error state. Furthermore counter is stopped and set to a safe value.
                        rba_IoSigRtc_Prv_IniReportErrorToDem ( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                stModeLocRam_en);

                        RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INI, RBA_IOSIGRTC_E_INI_DIAG_CTR_ERR )
                    }
                    else
                    {
                        if ( TRUE == isRunng_b )
                        {
                            // Check if diagnosis was completed successfully before ECU was switched off.
                           if ( FALSE == rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagDone_b )
                           {
                               // Diagnosis could not be completed at least once.
                               // Read out stored startvalue of counter from ProtRam.
                               tiRemainingLocRam_u32 = (*SigNvRam_pcst->rba_IoSigRtc_StcProtRamStartValues_pu32);

                               if ( 0 != tiRemainingLocRam_u32 )
                               {
                                   // Bitflip diagnosis has not been completed before a soft reset has happened:
                                   // --> Stop counter, set Counter with it's original startvalue, trigger bitflip
                                   //     diagnosis (and start counter)
                                   /* MR12 RULE 13.5 VIOLATION: Side effects in right
                                    * hand operand of this statement are known and intended. */
                                   if (    (E_OK != rba_IoSigRtc_StopCounter ((rba_IoSigRtc_idSignal_tu8) idSignal_qu8))
                                        || (E_OK != rba_IoSigRtc_SetCounter  ((rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                               tiRemainingLocRam_u32,
                                                                               stModeLocRam_en))
                                        || (E_OK != rba_IoSigRtc_StartCounter((rba_IoSigRtc_idSignal_tu8)
                                                                               idSignal_qu8)))
                                   {
                                       RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INI,
                                                                      RBA_IOSIGRTC_E_INI_NOTOK )

                                       // Error while restarting counter and counter diagnosis.
                                       // DEM_EVENT_STATUS_FAILED is reported to Dem, and counter is stopped.
                                       rba_IoSigRtc_Prv_IniReportErrorToDem ( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                               stModeLocRam_en);
                                   }
                               }
                               else
                               {
                                   // Compute "safe" counter value: reqRange/2 = reqRange >> 1
                                   tiRemainingLocStc_u32 =
                                                  (rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].reqRangeSteps_u32 >> 1u);

                                   // If ProtRam is cleared and counter is running with diagnosis not completed, there
                                   // was probably an irregular switchoff -> Stop the counter, but set no error state.
                                   /* MR12 RULE 13.5 VIOLATION: Side effects in right hand operand
                                    *  of this statement are known and intended. */
                                   if (    (E_OK != rba_IoSigRtc_StopCounter ((rba_IoSigRtc_idSignal_tu8) idSignal_qu8))
                                        || (E_OK != rba_IoSigRtc_SetCounter  ((rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                               tiRemainingLocStc_u32,
                                                                               stModeLocRam_en)))
                                   {
                                       RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INI,
                                                                      RBA_IOSIGRTC_E_INI_NOTOK )

                                       // Error while restarting counter and counter diagnosis.
                                       // DEM_EVENT_STATUS_FAILED is reported to Dem, and counter is stopped.
                                       rba_IoSigRtc_Prv_IniReportErrorToDem ( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                                               stModeLocRam_en);
                                   }
                               }
                           }
                           else
                           {
                               // Bitflip diagnosis has been completed before ECU was switched off.
                               // --> No reset during bitflip diagnosis has happened.
                               rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagBitflipDone_b       = TRUE;
                               rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isCounterStartTriggered_b = TRUE;

                               // Set requested diagnosis state to require accuracy diagnosis.
                               // Note: Although this state is read later by cyclic diagnosis function, no global lock
                               // is needed here, because this function is called during initialization of the OS where
                               // no cyclic processes are activated yet.
                               rba_IoSigRtc_CounterDiag_ast[idSignal_qu8].stReq_en = rba_IoSigRtc_stReqAccuracy_e;

                               //Report PASSED state to DemEvent. (DiagDone and DiagSuccessful == TRUE)
                               Dem_ReportErrorStatus( SigConf_pcst->idDemEvent_u16, DEM_EVENT_STATUS_PASSED );
                           }
                        }
                        else
                        {
                            // As long as counter is not running isDiagBitflipDone and isCounterStartTriggered_b are
                            // always FALSE.
                            rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagBitflipDone_b = FALSE;
                            rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isCounterStartTriggered_b = FALSE;

                            if (    (TRUE == rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagSuccessful_b)
                                 && (TRUE == rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagDone_b ) )
                            {
                                //Report PASSED state to DemEvent.
                                Dem_ReportErrorStatus( SigConf_pcst->idDemEvent_u16, DEM_EVENT_STATUS_PASSED );
                            }
                        }
                    }
                }
                else
                {
                    RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INI,
                                                   RBA_IOSIGRTC_E_NVM_READ_NOTOK )

                    // Error while reading from NvM. DEM_EVENT_STATUS_FAILED is reported to Dem, since it was not
                    // possible to restore diagnosis state correctly.
                    // Since it was not possible to read out counter mode from NvM, we use the value that was returned
                    // by rba_IoSigRtc_GetCounter() as third parameter of rba_IoSigRtc_Prv_IniReportErrorToDem fct.
                    rba_IoSigRtc_Prv_IniReportErrorToDem ( (rba_IoSigRtc_idSignal_tu8) idSignal_qu8,
                                                            stModeLocStc_en);
                }
            }
            else
            {
                // Error while reading out the countervalue.
                RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_INI, RBA_IOSIGRTC_E_INI_NOTOK )

                // Report error state to Dem
                Dem_ReportErrorStatus( SigConf_pcst->idDemEvent_u16, DEM_EVENT_STATUS_FAILED );

                // Stop the counter (returnvalue doesn't matter, since we already are in error state)
                (void) rba_IoSigRtc_StopCounter((rba_IoSigRtc_idSignal_tu8) idSignal_qu8);

                // Update global diagnosis flags.
                rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagDone_b              = TRUE;
                rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagBitflipDone_b       = FALSE;
                rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isDiagSuccessful_b        = FALSE;
                rba_IoSigRtc_StcStartValues_ast[idSignal_qu8].isCounterStartTriggered_b = FALSE;
            }
        }
    }
#endif
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Called in case of an diagnosis error during initialization phase. Reports DEM_EVENT_STATUS_FAILED to Dem
//!        and brings the counter into a safe state. This means the counter is stopped and tiRemaining_u32 > 0.
//
//! \rba_reentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8    Identifies the erroneous counter
//! \param [in]  stMode_en      Current mode of the counter
//---------------------------------------------------------------------------------------------------------------------
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
static void rba_IoSigRtc_Prv_IniReportErrorToDem( rba_IoSigRtc_idSignal_tu8 idSignal_u8,
                                                  rba_IoSigRtc_stCntrModes_ten stMode_en)
{
    const rba_IoSigRtc_SignalConfig_tst           *SigConf_pcst;
    const rba_IoSigRtc_SignalNvRamData_tst        *SigNvRam_pcst;
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterface_pcst;
    uint32                                         tiRemaining_u32;
    uint8                                          xModeAndStateLoc_u8;

    SigConf_pcst = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);

    // Report current error state of diagnosis to Dem
    Dem_ReportErrorStatus( SigConf_pcst->idDemEvent_u16, DEM_EVENT_STATUS_FAILED );

    DeviceInterface_pcst = rba_IoSigRtc_DeviceConfig_acst[SigConf_pcst->idxDeviceType_u8].
                           DeviceInterfaceCounter_pcst;
    SigNvRam_pcst        = &(rba_IoSigRtc_Prv_PbConfig_pcst->NvRam_pacst[SigConf_pcst->idNvRamData_u8]);

    if (    ( NULL_PTR != DeviceInterface_pcst->StopCounter_pfct )
         && ( NULL_PTR != DeviceInterface_pcst->SetCounter_pfct ) )
    {
        // Stop the counter (returnvalue doesn't matter, we already are in an error state)
        (void) DeviceInterface_pcst->StopCounter_pfct( SigConf_pcst->idSignal_u8 );
        // Compute "safe" counter value: reqRange/2 = reqRange >> 1
        tiRemaining_u32 = (rba_IoSigRtc_CounterDiag_ast[idSignal_u8].reqRangeSteps_u32 >> 1u);
        // Clear underflow flag (set counter to value > 0)
        // Returnvalue doesn't matter here, we already are in an error state.
        (void) DeviceInterface_pcst->SetCounter_pfct( SigConf_pcst->idSignal_u8,
                                                      tiRemaining_u32,
                                                      stMode_en);
    }

    // Set counter diagnosis state flag to FALSE (last diagnosis not successful)
    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagSuccessful_b        = FALSE;
    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagDone_b              = TRUE;
    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b = FALSE;

    xModeAndStateLoc_u8 = rba_IoSigRtc_Prv_PackModeAndDiagState(
                                                  stMode_en,
                                                  rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagDone_b,
                                                  rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagSuccessful_b);

    (*SigNvRam_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8) = xModeAndStateLoc_u8;

}
#endif

#define  RBA_IOSIGRTC_STOP_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

#endif

//! @}

