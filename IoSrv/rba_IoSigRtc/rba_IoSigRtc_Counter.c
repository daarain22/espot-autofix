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

#if (RBA_IOSIGRTC_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------
// The following macro was created to get rid of annoying compiler warnings.
// In case no signal is configured the signal id will not be checked as it is always out of range
#if ( RBA_IOSIGRTC_NUM_SIGNALS == 0 )
# define RBA_IOSIGRTC_SIG_ID_OUT_OF_RANGE ( TRUE )
#else
# define RBA_IOSIGRTC_SIG_ID_OUT_OF_RANGE ( RBA_IOSIGRTC_NUM_SIGNALS <= idSignal_u8 )
#endif
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns all properties of a counter signal.
//
//! This function reads the properties of the specified counter signal. It encapsulates all HW dependencies.
//! If direct synchronous access to the HW device which provides the counter signal is not possible,
//! then the most recent property values are reported.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_GET_COUNTER
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8      Identifies the counter which shall be queried
//! \param [out] tiRemaining_pu32 Pointer to the variable which receives the counter's remaining time in [s]
//! \param [out] stMode_pen       Pointer to the variable which receives the counter's mode
//! \param [out] stCounter_pu32   Pointer to the variable which receives the counter's status bit field
//
//! \retVal_u8 E_OK      Querying the counter properties finished successful
//! \retVal_u8 E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigRtc_GetCounter(rba_IoSigRtc_idSignal_tu8     idSignal_u8,
                                       rba_IoSigRtc_tiCounter_tu32  *tiRemaining_pu32,
                                       rba_IoSigRtc_stCntrModes_ten *stMode_pen,
                                       rba_IoSigRtc_stCounter_tu32  *stCounter_pu32)
{
    const rba_IoSigRtc_SignalConfig_tst           *SignalConfig_pcst;
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterface_pcst;
          Efx_sint64                               tiRemaining_s64        = 0;
          rba_IoSigRtc_tiCounter_tu32              tiRemainingLoc_u32     = 0;
          rba_IoSigRtc_stCounter_tu32              stCounterLoc_u32       = 0;
          rba_IoSigRtc_stCntrModes_ten             stModeLoc_en           = rba_IoSigRtc_FreeRunngTimr_e;
          Std_ReturnType                           retVal_u8              = E_OK;
          boolean                                  isDiagSuccessfulLoc_b  = FALSE;
          boolean                                  isDiagDoneLoc_b        = FALSE;
          boolean                                  isDiagBitflipDoneLoc_b = FALSE;
          boolean                                  isCounterStartedLoc_b  = FALSE;

    if (rba_IoSigRtc_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_GET_COUNTER, RBA_IOSIGRTC_E_SEQ_NO_INIT )
        retVal_u8 = E_NOT_OK;
    }

    if (RBA_IOSIGRTC_SIG_ID_OUT_OF_RANGE)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_GET_COUNTER, RBA_IOSIGRTC_E_PARAM_SIGNAL )
        retVal_u8 = E_NOT_OK;
    }

    if ((tiRemaining_pu32 == NULL_PTR) || (stMode_pen == NULL_PTR) || (stCounter_pu32 == NULL_PTR))
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_GET_COUNTER, RBA_IOSIGRTC_E_PARAM_NULL )
        retVal_u8 = E_NOT_OK;
    }

    if(retVal_u8 == E_OK)
    {
        SignalConfig_pcst    = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);
        DeviceInterface_pcst = rba_IoSigRtc_DeviceConfig_acst[SignalConfig_pcst->idxDeviceType_u8].
                               DeviceInterfaceCounter_pcst;

        // Check if the device driver actually supports the counter API
        if (DeviceInterface_pcst->GetCounter_pfct == NULL_PTR)
        {
            RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_GET_COUNTER, RBA_IOSIGRTC_E_API_UNSUP )
            retVal_u8 = E_NOT_OK;
        }
        else
        {
            retVal_u8 = (*DeviceInterface_pcst->GetCounter_pfct)(SignalConfig_pcst->idSignal_u8,
                                                                 &tiRemainingLoc_u32,
                                                                 &stModeLoc_en,
                                                                 &stCounterLoc_u32);
            // Further processing of the returned signals does only make sense if previous function call was successful.
            // Thus check here for E_OK!
            if ( E_OK == retVal_u8 )
            {
                // If the resolution of the counter doesn't equal 1sec, tiRemaining needs to be converted into seconds!
                if ( RBA_IOSIGRTC_API_RES_IN_MS != SignalConfig_pcst->tiRes_u32 )
                {
                    // Use counter's resolution to compute remaining time in seconds:
                    // Downwards counter: Here we have the following problem:
                    // Example: 1) Startvalue = 530; tiRes_u32 = 100ms; tiRemaining_u32 [s] = 530 * 100 / 1000 = 53[s]
                    //          2) RemainingSteps = 529; tiRemaining_u32 [s] = 529* 100 / 1000 = 52,9 = 52[s] -> WRONG
                    // To suppress this behaviour we need to add 999ms to the value of (remaining steps * tiRes_u32):
                    // Example: 1) Startvalue = 530; tiRes_u32 = 100ms; tiRemaining_u32 [s] = 530 * 100 / 1000 = 53[s]
                    //          2) RemainingSteps = 529;
                    //             tiRemaining_u32 [s] = (529*100 + 999) / 1000 = 53,899 = 53[s] -> EXPECTED BEHAVIOUR
                    // Step1: Cast remaining time to 64Bit value
                    tiRemaining_s64 = Efx_Cast_u32_s64 ( tiRemainingLoc_u32 );
                    // Step2: Remaining steps * tiRes_u32
                    tiRemaining_s64 = Efx_Mul_s64u32_s64 ( tiRemaining_s64, SignalConfig_pcst->tiRes_u32 );
                    // Step3: (Remaining steps * tiRes_u32) + 999
                    tiRemaining_s64 = Efx_Add_s64u32_s64 ( tiRemaining_s64, RBA_IOSIGRTC_API_999MS );
                    // Step4: ( (Remaining steps * tiRes_u32) + 999 ) / 1000 = tiRemaining_u32 [s]
                    tiRemaining_s64 = Efx_Div_s64u32_s64 ( tiRemaining_s64, (uint32) RBA_IOSIGRTC_API_RES_IN_MS  );
                    // Step5: Computed value is now small enough to fit in 32Bit variable again:
                    (*tiRemaining_pu32) = Efx_Cast_s64_u32 ( tiRemaining_s64 );
                }
                else
                {
                    // Write remaining time into pointer given as function parameter
                    (*tiRemaining_pu32) = tiRemainingLoc_u32;
                }

                // Check if counter signal is using internal counter diagnosis
                if ( TRUE == SignalConfig_pcst->useDiag_b )
                {
                    // Get counter diagnosis states. Since these states are set by cyclic process the read access
                    // needs to be protected by a global lock!
                    SchM_Enter_rba_IoSigRtc_GlobalVariables();

                    isDiagSuccessfulLoc_b  = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagSuccessful_b;
                    isDiagBitflipDoneLoc_b = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagBitflipDone_b;
                    isDiagDoneLoc_b        = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagDone_b;
                    isCounterStartedLoc_b  = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b;

                    // As long as bitflip diagnosis is not yet completed, the counter's stored startvalues are returned
                    // instead of the counter value during bitflip diagnosis. To avoid toggling of the bit, isRunning
                    // is set to TRUE for the whole time until bitflip diagnosis has finished.
                    if (    (FALSE == isDiagBitflipDoneLoc_b)
                         && (TRUE  == isCounterStartedLoc_b) )
                    {
                        (*tiRemaining_pu32) = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].tiRemainingStart_u32;
                        stModeLoc_en        = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].stModeStart_en;
                        // Set isCounting/isRunning bit to TRUE
                        Bfx_SetBitMask_u32u32( &stCounterLoc_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING );
                    }

                    SchM_Exit_rba_IoSigRtc_GlobalVariables();

                    // Set isDiagSuccessful bit in status bitfield
                    if ( TRUE == isDiagSuccessfulLoc_b )
                    {
                        Bfx_SetBitMask_u32u32( &stCounterLoc_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_SUCCESS );
                    }
                    else
                    {
                        Bfx_ClrBitMask_u32u32( &stCounterLoc_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_SUCCESS );
                    }

                    // Set isDiagDone bit in status bitfield
                    if ( TRUE == isDiagDoneLoc_b )
                    {
                        Bfx_SetBitMask_u32u32( &stCounterLoc_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_DONE );
                    }
                    else
                    {
                        Bfx_ClrBitMask_u32u32( &stCounterLoc_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_DONE );
                    }

                } // End "if ( TRUE == ...)"

                // Write local variables back to pointers given as function parameters
                (*stMode_pen)     = stModeLoc_en;
                (*stCounter_pu32) = stCounterLoc_u32;

            } // End "if (retVal_u8 == E_OK)" (GetCounter)
        } // End "else"
    } // End "if(retVal_u8 == E_OK)"

    return (retVal_u8);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Sets all properties of a counter signal.
//
//! This function sets the properties of the specified counter signal. It encapsulates all HW dependencies.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8     Identifies the counter which shall be set
//! \param [in]  tiRemaining_u32 New desired remaining time of the counter in [s]
//! \param [in]  stMode_en       New desired mode of the counter
//
//! \retVal_u8 E_OK      Setting the counter properties finished successful
//! \retVal_u8 E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigRtc_SetCounter(rba_IoSigRtc_idSignal_tu8    idSignal_u8,
                                       rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32,
                                       rba_IoSigRtc_stCntrModes_ten stMode_en)
{
    const rba_IoSigRtc_SignalConfig_tst           *SignalConfig_pcst    = NULL_PTR;
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterface_pcst = NULL_PTR;
    Efx_sint64                                     tiRemaining_s64      = 0;
    rba_IoSigRtc_tiCounter_tu32                    tiRemainingLoc_u32   = 0;
    rba_IoSigRtc_stCntrModes_ten                   stModeLoc_en         = rba_IoSigRtc_FreeRunngTimr_e;
    rba_IoSigRtc_stCounter_tu32                    stCounterLoc_u32     = 0;
    Std_ReturnType                                 retVal_u8            = E_OK;
    boolean                                        isCounterStarted_b   = FALSE;

    if (rba_IoSigRtc_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER, RBA_IOSIGRTC_E_SEQ_NO_INIT )
        retVal_u8 = E_NOT_OK;
    }

    if (RBA_IOSIGRTC_SIG_ID_OUT_OF_RANGE)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER, RBA_IOSIGRTC_E_PARAM_SIGNAL )
        retVal_u8 = E_NOT_OK;
    }

    if (E_OK == retVal_u8)
    {
        // Check if counter has already been started.
        // Note: It can take a few ms after a call of rba_IoSigRtc_StopCounter() until the HW correctly returns
        //       (via the device drivers API functions) that the counter has been stopped. To be able to allow sequences
        //       like Stop-Set-Start in a direct order, it was necessary to introduce another bit, that does not depend
        //       on the HW.
        isCounterStarted_b = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b;

        SignalConfig_pcst    = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);
        DeviceInterface_pcst = rba_IoSigRtc_DeviceConfig_acst[SignalConfig_pcst->idxDeviceType_u8].
                               DeviceInterfaceCounter_pcst;

        if ( TRUE == isCounterStarted_b )
        {

            retVal_u8 = (*DeviceInterface_pcst->GetCounter_pfct) ( SignalConfig_pcst->idSignal_u8,
                                                                  &tiRemainingLoc_u32,
                                                                  &stModeLoc_en,
                                                                  &stCounterLoc_u32);
            if(E_OK == retVal_u8)
            {
                // If underflow flag isn't set, the counter is still running and has not yet counted down.
                // Don't allow the set command!
                if ( FALSE == Bfx_TstBitMask_u32u32_u8(stCounterLoc_u32, RBA_IOSIGRTC_ST_MASK_COUNTER_UNDERFLOW) )
                {
                    // It is not allowed to set a running counter. Use rba_IoSigRtc_StopCounter() first.
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER, RBA_IOSIGRTC_E_SET_ON_RUNNG_CTR )
                    retVal_u8 = E_NOT_OK;
                }
                else
                {
                    // The counter isn't running any more if underflow flag is set. Thus a set command is allowed.
                    // In addition the isCounterStartTriggered_b bit needs to be set to FALSE.
                    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b = FALSE;
                }
            }
            else
            {
                // Since we can't rely on the values returned by GetCounter_pfct, we assume the internal
                // isCounterStarted_b is still valid, and do not allow the set command.
                RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER, RBA_IOSIGRTC_E_SET_ON_RUNNG_CTR )
            }
        } // End if ( TRUE == isCounterStarted_b )
    } // End if(E_OK == retVal_u8)

    if (E_OK == retVal_u8)
    {
        // Check if the device driver actually supports the counter API
        if (DeviceInterface_pcst->SetCounter_pfct == NULL_PTR)
        {
            RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER, RBA_IOSIGRTC_E_API_UNSUP )
            retVal_u8 = E_NOT_OK;
        }
        else
        {
            // If counter resolution is != 1second -> convert tiRemaining into counter steps!
            if ( RBA_IOSIGRTC_API_RES_IN_MS != SignalConfig_pcst->tiRes_u32 )
            {
                // tiRemaining [countersteps] = ( tiRemaining_u32 [s] * 1000 ) [ms] / tiRes_u32 [ms]
                tiRemaining_s64 = Efx_Cast_u32_s64   ( tiRemaining_u32 );
                tiRemaining_s64 = Efx_Mul_s64u32_s64 ( tiRemaining_s64, (uint32) RBA_IOSIGRTC_API_RES_IN_MS );
                tiRemaining_s64 = Efx_Div_s64u32_s64 ( tiRemaining_s64, SignalConfig_pcst->tiRes_u32 );

                // Check if tiRemaining in counter steps is inside of 32Bit range.
                if ( tiRemaining_s64 > (Efx_sint64) MFX_MAXUINT32 )
                {
                    // Don't set counter and return E_NOT_OK
                    RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER,
                                                  RBA_IOSIGRTC_E_ILLEGALSTARTVALUE )
                    retVal_u8 = E_NOT_OK;
                }
                else
                {
                    tiRemaining_u32 = Efx_Cast_s64_u32 ( tiRemaining_s64 );
                }
            }
            // Downwards counter is not allowed to be set with value 0.
            // If e.g. Cj721 Stopcounter is set with value 0 in Ecu_SwitchOff mode it immediately switches off the ECU
            // when T15 is low, even if the counter was NOT STARTED before!
            if ( 0 == tiRemaining_u32 )
            {
                RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER, RBA_IOSIGRTC_E_ILLEGALSTARTVALUE )
                retVal_u8 = E_NOT_OK;
            }
            if (E_OK == retVal_u8)
            {
                retVal_u8 = (*DeviceInterface_pcst->SetCounter_pfct)(SignalConfig_pcst->idSignal_u8,
                                                                     tiRemaining_u32,
                                                                     stMode_en);
                if ( TRUE == SignalConfig_pcst->useDiag_b )
                {
                    // Storing the startvalue for usage in counter diagnosis only makes sense if the actual set command
                    // for the counter finished successful. Therefore check it here.
                    if ( E_OK == retVal_u8 )
                    {
                        SchM_Enter_rba_IoSigRtc_GlobalVariables();

                        // Store the startvalue for the cyclic process of counter diagnosis to restore it after
                        // counter diagnosis has been completed successfully
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].tiRemainingStart_u32 = tiRemaining_u32;
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].stModeStart_en       = stMode_en;

                        SchM_Exit_rba_IoSigRtc_GlobalVariables();
                     }
                 }
            }
        } // End "else"
    } // End "if(retVal_u8 == E_OK)"

    return (retVal_u8);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Starts a counter signal.
//
//! This function starts the specified counter signal. The counter properties must be set beforehand.
//! It encapsulates all HW dependencies.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_START_COUNTER
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the counter which shall be started
//
//! \retVal_u8 E_OK      Starting the counter finished successful
//! \retVal_u8 E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigRtc_StartCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8)
{
    const rba_IoSigRtc_SignalConfig_tst           *SignalConfig_pcst;
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterface_pcst;
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if no
// diagnosis is requested for any of the signals.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
    const rba_IoSigRtc_SignalNvRamData_tst        *NvRamConfig_pcst;
          uint8                                    xModeAndStateLoc_u8     = 0x00;
#endif
          Std_ReturnType                           retVal_u8               = E_OK;
          boolean                                  isCounterStarted_b      = FALSE;

    if (rba_IoSigRtc_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_START_COUNTER, RBA_IOSIGRTC_E_SEQ_NO_INIT )
        retVal_u8 = E_NOT_OK;
    }

    if (RBA_IOSIGRTC_SIG_ID_OUT_OF_RANGE)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_START_COUNTER, RBA_IOSIGRTC_E_PARAM_SIGNAL )
        retVal_u8 = E_NOT_OK;
    }

    if(retVal_u8 == E_OK)
    {
        // Check if counter is already running. If counter already running, no new start command is allowed
        isCounterStarted_b = rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b;

        // Only start counter if it isn't started already.
        if (isCounterStarted_b == FALSE)
        {
            SignalConfig_pcst    = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);
            DeviceInterface_pcst = rba_IoSigRtc_DeviceConfig_acst[SignalConfig_pcst->idxDeviceType_u8].
                                   DeviceInterfaceCounter_pcst;

            // Check if the device driver actually supports the counter API
            if (DeviceInterface_pcst->StartCounter_pfct == NULL_PTR)
            {
                RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_START_COUNTER, RBA_IOSIGRTC_E_API_UNSUP )
                retVal_u8 = E_NOT_OK;
            }
            else
            {
                if ( TRUE == SignalConfig_pcst->useDiag_b )
                {
// Since some compilers have problems with NULL Arrays, it is necessary to suppress references to NvRam array, if no
// diagnosis is requested for any of the signals.
#if (RBA_IOSIGRTC_NUM_SIGNALS_DIAG > 0)
                    NvRamConfig_pcst =  &(rba_IoSigRtc_Prv_PbConfig_pcst->NvRam_pacst[SignalConfig_pcst->idNvRamData_u8]);

                    SchM_Enter_rba_IoSigRtc_GlobalVariables();

                    // Update diagnosis states:
                    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagBitflipDone_b = FALSE;
                    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagDone_b        = FALSE;

                    // Pack counter's current mode and diagnosis states into one uint8 value, to reduce
                    // used space in NvRam. NvM write action is placed at the end of shutdown.
                    xModeAndStateLoc_u8 = rba_IoSigRtc_Prv_PackModeAndDiagState
                                                   ( rba_IoSigRtc_StcStartValues_ast[idSignal_u8].stModeStart_en,
                                                     rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagDone_b,
                                                     rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagSuccessful_b);
                    (*NvRamConfig_pcst->rba_IoSigRtc_StcNvRamStartValues_pu8) = xModeAndStateLoc_u8;

                    // Write startvalue of counter to variable located in ProtRam.
                    (*NvRamConfig_pcst->rba_IoSigRtc_StcProtRamStartValues_pu32) =
                                                    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].tiRemainingStart_u32;

                    SchM_Exit_rba_IoSigRtc_GlobalVariables();

                    retVal_u8 = (*DeviceInterface_pcst->StartCounter_pfct)(SignalConfig_pcst->idSignal_u8);

                    if ( E_OK == retVal_u8 )
                    {
                        SchM_Enter_rba_IoSigRtc_GlobalVariables();

                        // Set isCounterRunng_b to TRUE
                        // Note: It can take a few ms after a call of rba_IoSigRtc_StopCounter() until the HW
                        //       correctly returns (via the device drivers API functions) that the counter has been
                        //       stopped. To be able to allow sequences like Stop-Set-Start in a direct order, it
                        //       was necessary to introduce another bit, that does not depend on the HW.
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b = TRUE;

                        // Tell the cyclic process to start the counter diagnosis for this signal
                        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].stReq_en = rba_IoSigRtc_stReqStart_e;
                        // Tell the cyclic process to update diagnosis state in NvM Block after first successful
                        // completion of accuracy diagnosis.
                        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].isDiagStateUpdateRequired_b = TRUE;

                        SchM_Exit_rba_IoSigRtc_GlobalVariables();

                        // If system is in shutdown mode, OS is deactivated and no cyclic processes can be used.
                        // To be able to do the diagnosis of a newly started counter in shutdown,
                        // rba_IoSigRtc_ShutdownLoop is called. It contains a loop, that calls the
                        // rba_IoSigRtc_Proc() function as long as counter diagnosis lasts.
                        if (TRUE == rba_IoSigRtc_Prv_IsSysInShDwn())
                        {
                            rba_IoSigRtc_Prv_ShutdownLoop(idSignal_u8);
                        }
                    }
#endif
                } // End "if ( TRUE == SignalConfig_pcst->useDiag_b )"
                else
                {
                    retVal_u8 = (*DeviceInterface_pcst->StartCounter_pfct)(SignalConfig_pcst->idSignal_u8);

                    if ( E_OK == retVal_u8 )
                    {
                        // Set isCounterRunng_b to TRUE
                        // Note: It can take a few ms after a call of rba_IoSigRtc_StopCounter() until the HW correctly
                        //       returns (via the device drivers API functions) that the counter has been stopped. To
                        //       be able to allow sequences like Stop-Set-Start in a direct order, it was necessary to
                        //       introduce another bit, that does not depend on the HW.
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b = TRUE;
                    }
                }
            }
        } // if (isCounterStarted_b == FALSE)
        else
        {
            RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_START_COUNTER,
                                          RBA_IOSIGRTC_E_START_ON_RUNNG_CTR )
            retVal_u8 = E_NOT_OK;
        }
    } // End "if(retVal_u8 == E_OK)"

    return (retVal_u8);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Stops (freezes) a counter signal.
//
//! This function stops the specified counter signal. This freezes the counter value.
//! It encapsulates all HW dependencies.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_STOP_COUNTER
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the counter which shall be stopped
//
//! \retVal_u8 E_OK      Stopping the counter finished successful
//! \retVal_u8 E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigRtc_StopCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8)
{
    const rba_IoSigRtc_SignalConfig_tst           *SignalConfig_pcst;
    const rba_IoSigRtc_DeviceInterfaceCounter_tst *DeviceInterface_pcst;
    rba_IoSigRtc_tiCounter_tu32                    tiRemainingLoc_u32     = 0;
    rba_IoSigRtc_stCounter_tu32                    stCounterLoc_u32       = 0;
    rba_IoSigRtc_stCntrModes_ten                   stModeLoc_en           = rba_IoSigRtc_FreeRunngTimr_e;
    Std_ReturnType                                 retVal_u8              = E_OK;

    if (rba_IoSigRtc_Prv_PbConfig_pcst == NULL_PTR)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_STOP_COUNTER, RBA_IOSIGRTC_E_SEQ_NO_INIT )
        retVal_u8 = E_NOT_OK;
    }

    if (RBA_IOSIGRTC_SIG_ID_OUT_OF_RANGE)
    {
        RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_STOP_COUNTER, RBA_IOSIGRTC_E_PARAM_SIGNAL )
        retVal_u8 = E_NOT_OK;
    }

    if(retVal_u8 == E_OK)
    {
        SignalConfig_pcst    = &(rba_IoSigRtc_Prv_PbConfig_pcst->Signals_pacst[idSignal_u8]);
        DeviceInterface_pcst = rba_IoSigRtc_DeviceConfig_acst[SignalConfig_pcst->idxDeviceType_u8].
                               DeviceInterfaceCounter_pcst;

        // Check if the device driver actually supports the counter API
        if (DeviceInterface_pcst->StopCounter_pfct == NULL_PTR)
        {
            RBA_IOSIGRTC_DET_REPORTERROR( RBA_IOSIGRTC_SERVICE_ID_STOP_COUNTER, RBA_IOSIGRTC_E_API_UNSUP )
            retVal_u8 = E_NOT_OK;
        }
        else
        {
            retVal_u8 = (*DeviceInterface_pcst->StopCounter_pfct)(SignalConfig_pcst->idSignal_u8);

            // Stopping the counter diagnosis only makes sense if the actual stop command for the counter
            // finished successful. Therefore check it here.
            if ( E_OK == retVal_u8 )
            {
                // Check if diagnosis is enabled.
                if ( TRUE == SignalConfig_pcst->useDiag_b )
                {
                    retVal_u8 = (*DeviceInterface_pcst->GetCounter_pfct)(SignalConfig_pcst->idSignal_u8,
                                                                         &tiRemainingLoc_u32,
                                                                         &stModeLoc_en,
                                                                         &stCounterLoc_u32);
                    // Further processing only makes sense if previous GetCounter function call was successful.
                    if ( E_OK == retVal_u8 )
                    {
                        SchM_Enter_rba_IoSigRtc_GlobalVariables();

                        // If bitflip diagnosis has not been completed yet, the counter is running with it's bitflip
                        // value, which shall not be stored in global startvariables. Thus there is no need to store
                        // the counter's current values as new startvalues.
                        if (    (FALSE == rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagBitflipDone_b)
                             && (TRUE  == rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b) )
                        {
                            // Do nothing
                        }
                        else
                        {
                            // Store the current counter values as new startvalues.
                            // This is needed in case of a Stop-Start sequence.
                            rba_IoSigRtc_StcStartValues_ast[idSignal_u8].tiRemainingStart_u32 = tiRemainingLoc_u32;
                            rba_IoSigRtc_StcStartValues_ast[idSignal_u8].stModeStart_en       = stModeLoc_en;
                        }

                        // Tell the cyclic process to stop the counter diagnosis for this signal
                        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].stReq_en = rba_IoSigRtc_stReqStop_e;

                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isDiagBitflipDone_b        = FALSE;

                        // Note: It can take a few ms after a call of rba_IoSigRtc_StopCounter() until the HW correctly
                        //       returns (via the device drivers API functions) that the counter has been stopped. To
                        //       be able to allow sequences like Stop-Set-Start in a direct order, it was necessary to
                        //       introduce another bit, that does not depend on the HW.
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b  = FALSE;
                        // To enhance multicore-safety isCounterStopped was introduced. This bit also indicates, that a
                        // counter is stopped. It is used by diagnosis to detect if a call of StopCounter or of
                        // StopCounter - StartCounter has been done in parallel to diagnosis. In these cases critical
                        // write operations to global variables need to  be prevented. Thus it is set to FALSE again,
                        // as soon as a StartCounter command is also detected by internal diagnosis.
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStopped_b         = TRUE;

                        SchM_Exit_rba_IoSigRtc_GlobalVariables();
                    }
                    else
                    {
                        // Tell the cyclic process to stop the counter diagnosis for this signal.
                        // This needs to be done here, since the stop command was successful, it only was not possible
                        // to get the counter's current values via GetCounter.
                        // Counter startvalues are not updated, since GetCounter returned E_NOT_OK and we can't rely on
                        // the returned values.
                        // rba_IoSigRtc_StopCounter still returns E_NOT_OK to indicate that something went wrong!

                        SchM_Enter_rba_IoSigRtc_GlobalVariables();

                        rba_IoSigRtc_CounterDiag_ast[idSignal_u8].stReq_en = rba_IoSigRtc_stReqStop_e;

                        // Description of variables -> see if-branch above.
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b  = FALSE;
                        rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStopped_b         = TRUE;

                        SchM_Exit_rba_IoSigRtc_GlobalVariables();
                    }
                }
                else
                {
                    // Note: It can take a few ms after a call of rba_IoSigRtc_StopCounter() until the HW correctly
                    //       returns (via the device drivers API functions) that the counter has been stopped. To
                    //       be able to allow sequences like Stop-Set-Start in a direct order, it was necessary to
                    //       introduce another bit, that does not depend on the HW.
                    rba_IoSigRtc_StcStartValues_ast[idSignal_u8].isCounterStartTriggered_b = FALSE;
                }
            } // End "if(retVal_u8 == E_OK)" (StopCounter)
        } // End "else"
    } // End "if(retVal_u8 == E_OK)"

    return (retVal_u8);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief Returns whether a counter is currently running.
//
//! This function reads the properties of the specified counter signal. It then extracts only the information
//! whether the counter is running. It encapsulates all HW dependencies.
//
//! The intention behind this function is to provide users a default implementation for the standard task of
//! testing a counter. This avoids multiple implementation for this task.
//
//! \rba_service_id RBA_IOSIGRTC_SERVICE_ID_SET_COUNTER
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idSignal_u8 Identifies the counter which shall be queried
//! \param [out] isRunng_pb  Pointer to the variable which receives the counter's running status
//
//! \retVal_u8 E_OK      Querying the counter running status finished successful
//! \retVal_u8 E_NOT_OK  Invalid parameters or call of device driver function failed
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoSigRtc_IsCounterRunng(rba_IoSigRtc_idSignal_tu8  idSignal_u8,
                                           boolean                   *isRunng_pb)
{
    Std_ReturnType               retVal_u8 = E_OK;
    rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32;
    rba_IoSigRtc_stCounter_tu32  stCounter_u32;
    rba_IoSigRtc_stCntrModes_ten stMode_en;

    if (isRunng_pb == NULL_PTR)
    {
        RBA_IOSIGRTC_DET_REPORTERROR ( RBA_IOSIGRTC_SERVICE_ID_IS_COUNTER_RUNNG, RBA_IOSIGRTC_E_PARAM_NULL )
        retVal_u8 = E_NOT_OK;
    }
    else
    {
        // Note: Skip the usual checks of the given parameters. This can be skipped because this function will then call
        //       a full fledged API function of rba_IoSigRtc. This API function will perform all the checks anyways.

        if (E_OK == rba_IoSigRtc_GetCounter(idSignal_u8, &tiRemaining_u32, &stMode_en, &stCounter_u32))
        {
            // Extract the status bit from the counter status bit field
            *isRunng_pb = Bfx_TstBitMask_u32u32_u8(stCounter_u32, RBA_IOSIGRTC_ST_MASK_IS_COUNTING);
        }
        else
        {
            retVal_u8 = E_NOT_OK;
        }
    }

    return retVal_u8;
}

#define  RBA_IOSIGRTC_STOP_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

#endif

//! @}

