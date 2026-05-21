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

/*
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
*/

#include "rba_IoExtFscHlfBr.h"
#include "rba_IoExtFscHlfBr_Prv.h"

#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) || (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) || (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtLib.h"
#if (!defined(RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

uint8 rba_IoExtFscHlfBr_Prv_xTstHlfBrServed_u8;

uint8 rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[RBA_IOEXTFSCHLFBR_MAX_SIGHLFBR];

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_CLEARED_16
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

uint16 rba_IoExtFscHlfBr_Prv_xTstStartLoop_u16;

uint16 rba_IoExtFscHlfBr_Prv_xNumTstReq_u16;

uint16 rba_IoExtFscHlfBr_Prv_xTstSigServed_u16;

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_CLEARED_16
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#if(RBA_IOEXTFSCHLFBR_CFG_DIAG_API == STD_ON)

#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_ReqTstPls - function to request a test pulse for a half bridge bundle signal
 *
 *  \param [in]  idSignal_u16     index of signal
 *
 *  \return Std_ReturnType       - E_OK: No errors during execution of function
 *                               - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_ReqTstPls(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16)
{
    /* Counter for looping over all half bridges of current signal                                                    */
    uint8_least cntHlfBr_qu8;
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_REQTSTPLS,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_REQTSTPLS,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
        /* Setup index and pointer variables                                                                          */
        const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
        const uint16_least idxSigPb_qu16 = xPb_pcst->xPbIdxSignal_cpcau16[idSignal_u16];
        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
            &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
        const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

        /* Check if test pulse is already requested or running?                                                       */
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        if (0u == (rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16] & RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_REQ_MSK))
        {
            Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16],
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_REQ_MSK);
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
                Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                    RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_REQ_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
            }
            rba_IoExtFscHlfBr_Prv_xNumTstReq_u16++;

            xRetVal_uo = E_OK;
        }
        SchM_Exit_rba_IoExtFscHlfBr_Diag();
    }

    return  xRetVal_uo;
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_ReqSwtOffModeDiag - function to request switch off diagnosis procedure
 *
 *  \param [in]  idSignal_u16           index of signal
 *
 *  \return Std_ReturnType             - E_OK: No errors during execution of function
 *                                     - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_ReqSwtOffModeDiag(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_REQSWTOFFMODEDIAG,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_REQSWTOFFMODEDIAG,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
        /* Setup index and pointer variables                                                                          */
        uint16_least idxSigPb_qu16 = rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16];
        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
            &rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
        const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;
        /* Counter for looping over all half bridges of current signal                                                */
        uint8_least cntHlfBr_qu8;

        if(E_OK == rba_IoExtFscHlfBr_SwitchOff(idSignal_u16))
        {
            /* Mark signal as test pulse aborted                                                                      */
            SchM_Enter_rba_IoExtFscHlfBr_Diag();
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
                Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                    RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_ABORT_MSK);
                Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                    RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_REQ_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
            }
            SchM_Exit_rba_IoExtFscHlfBr_Diag();

            xRetVal_uo = E_OK;
        }
    }

    return  xRetVal_uo;
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_AbortSwtOffModeDiag - function to abort a running switch off mode diagnosis
 *
 *  \param [in]  idSignal_u16           index of signal
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_AbortSwtOffModeDiag(const uint16 idxSigPb_cu16)
{
    /* Check of driver state already done by calling function as this is private                                      */

    /* Check of first parameter not necessary private function is called with validated parameter                     */

        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
            &rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xSignalInfo_cpcast[idxSigPb_cu16];
        const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;
        /* Counter for looping over all half bridges of current signal                                                */
        uint8_least cntHlfBr_qu8;

        /* Mark signal as test pulse aborted if switch off diagnosis was running                                      */
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        if (RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_REQ_MSK ==
            (rba_IoExtFscHlfBr_xHlfBrInfo_ast[0].xStateFlags_u8 & RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_REQ_MSK))
        {
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

                Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                    RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_REQ_MSK);
                Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                    RBA_IOEXTFSCHLFBR_PRV_DIAG_SWOFF_ABORT_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
            }
        }
        SchM_Exit_rba_IoExtFscHlfBr_Diag();
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_Prv_TstPls - function to execute a test pulse for a half bridge bundle signal
 *
 *  \param  void
 *
 *  \return Std_ReturnType       - E_OK: No errors during execution of function
 *                               - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_TstPls(void)
{
    uint16_least idxSigPb_qu16;
    uint8_least cntSigChk_qu8;
    /* Counter for looping over all half bridges of current signal                                                    */
    uint8_least cntHlfBr_qu8;

    Std_ReturnType xRetVal_uo = E_NOT_OK;
    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLS,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    else
    {
        /* Setup index and pointer variables                                                                          */
        const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * xSig_pcst;
        uint16 xSigBaseIdx_u16;

        /* Check if currently a test pulse is already running                                                         */
        if (RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK !=
            (rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[rba_IoExtFscHlfBr_Prv_xTstSigServed_u16] &
              RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK))
        {
            /* Get last served signal to start search loop                                                            */
            idxSigPb_qu16 = rba_IoExtFscHlfBr_Prv_xTstStartLoop_u16;

            /* Get number of signals to check for test pulse request in this post build config set                    */
            cntSigChk_qu8 = rba_IoExtFscHlfBr_Prv_PbConfig_pcst->nrHlfBrSignal_cu16;

            /* Loop over all HlfBr bundle signals beginning with the successor signal                                 */
            while ((0 < cntSigChk_qu8) && (E_OK != xRetVal_uo))
            {
                /* Check for overflow of signal index                                                                 */
                if (rba_IoExtFscHlfBr_Prv_PbConfig_pcst->nrHlfBrSignal_cu16 <= idxSigPb_qu16)
                {
                    /* Overflow occurred reset signal index to zero                                                   */
                    idxSigPb_qu16 = 0;
                }

                /* Check whether test pulse request is pending for this signal                                        */
                if (RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_REQ_MSK == (rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16] &
                     (RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_REQ_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK)))
                {

                    /* Signal with pending request found - set E_OK to leave the loop (retry in next schedule if      */
                    /* timer was not free. If Loop is not exited with E_OK it signals may be (always) omitted due to  */
                    /* utilization of the timer resource                                                              */
                    xRetVal_uo = E_OK;

                    /* Check if timer resource necessary for test pulse is free - timer is shared for several devices */
                    if (E_OK == rba_IoExtLib_Timer_Fetch(rba_IoExtLibConf_rba_IoExtLibTimer_FSCHLFBR,
                                                         rba_IoExtFscHlfBr_Prv_xNumTstReq_u16,
                                                         RBA_IOEXTFSCHLFBR_EXTLIB_TIMEOUT)) /* use timeout of 10ms    */
                    {
                        /* Store signal index for which test pulse will be executed                                   */
                        rba_IoExtFscHlfBr_Prv_xTstSigServed_u16 = (uint16) idxSigPb_qu16;

                        xSig_pcst =  &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
                        xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

                        /* Mark signal as test pulse running                                                          */
                        SchM_Enter_rba_IoExtFscHlfBr_Diag();
                        Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16],
                                            RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_REQ_MSK);
                        Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16],
                                            RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK);
                        for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
                        {
                            uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
                            Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_REQ_MSK);
                            Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
                        }

                        /* Decrement number of requested tested flags                                                 */
                        rba_IoExtFscHlfBr_Prv_xNumTstReq_u16--;

                        SchM_Exit_rba_IoExtFscHlfBr_Diag();

                        /* Signal will be activated by test pulse - abort switch off diagnosis if running             */
                        rba_IoExtFscHlfBr_AbortSwtOffModeDiag((uint16) idxSigPb_qu16);

                        /* Start first test pulse phase                                                               */
                        /* Sequence is idle > active > idle ... active > idle                                         */
                        /* Start with first half bridge                                                               */
                        rba_IoExtFscHlfBr_Prv_xTstHlfBrServed_u8 = 0;
                        rba_IoExtFscHlfBr_TstPlsIdle();

                        /* Update signal index counter to update next loop start                                      */
                        idxSigPb_qu16++;
                    }
                }
                else
                {
                    /* Checked signal is not requested increment signal index to check next signal                    */
                    idxSigPb_qu16++;
                }
                cntSigChk_qu8--;
            }

            /* Store last found signal or next signal in case no signal was found                                     */
            rba_IoExtFscHlfBr_Prv_xTstStartLoop_u16 = (uint16) idxSigPb_qu16;
        }
    }

    return  xRetVal_uo;
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_TstPlsActive - function to execute test pulse 'active' phases for a half bridge bundle signal
 *
 *  \param  void
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_TstPlsActive(void)
{
    Std_ReturnType xRetVal_uo = E_OK;

    /* Check of driver state is already done by calling function - this function is only private helper               */

    /* Setup index and pointer variables                                                                              */
    const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
    const uint16_least idxSigPb_qu16 = rba_IoExtFscHlfBr_Prv_xTstSigServed_u16;
    const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
        &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
    const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

    /* Get number of half bridges in this signal */
    const uint8 nrHalfBridge_cu8 = xSig_pcst->nrHalfBridge_cu8;
    
    /* Counter for looping over all half bridges of current signal                                                    */
    uint8_least cntHlfBr_qu8;

    /* Buffer for pwm ids for synchronous switching of several pwms                                                   */
    rba_IoSigPwm_idSignal_tu16 idPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

    /* Buffer for correction of duty cycles necessary to avoid calculation under lock                                 */
    uint16 ratDutyCorPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

    for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
    {
        uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

        /* Store signal ids of HlfBr sub pwm signals                                                                  */
        idPwm_au16[cntHlfBr_qu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrIn_cu16;
        idPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrDH_cu16;

        /* Set disable state using DH line and duty cycle variation                                                   */
        if (rba_IoExtFscHlfBr_Prv_xTstHlfBrServed_u8 == cntHlfBr_qu8)
        {
            ratDutyCorPwm_au16[cntHlfBr_qu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100;
        }
        else
        {
            ratDutyCorPwm_au16[cntHlfBr_qu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
        }
        ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
    }

    SchM_Enter_rba_IoExtFscHlfBr_SyncLocal();
    xRetVal_uo |= rba_IoMcuPwm_SetGroupDutyCycleImmediate(&idPwm_au16[0],
                                                          &ratDutyCorPwm_au16[0]);

    if (E_OK == xRetVal_uo)
    {
        rba_IoExtFscHlfBr_Prv_xTstHlfBrServed_u8++;
        xRetVal_uo |= rba_IoExtLib_Timer_Start(rba_IoExtLibConf_rba_IoExtLibTimer_FSCHLFBR,
                                               &rba_IoExtFscHlfBr_TstPlsIdle,
                                               xSig_pcst->tiTstPlsActive_cu32);
    }
    SchM_Exit_rba_IoExtFscHlfBr_SyncLocal();

    if (E_OK != xRetVal_uo)
    {
        rba_IoExtFscHlfBr_TstPlsRestore();

        /* Mark signal as test pulse aborted                                                                          */
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16],
                            RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK);
        for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
        {
            uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
            Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK);
            Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_ABORT_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
        }
        SchM_Exit_rba_IoExtFscHlfBr_Diag();

        /* Report timer related error                                                                                 */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLSACTIVE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_TIMER_START);
    }
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_TstPlsIdle - function to execute test pulse 'idle' phases for a half bridge bundle signal
 *
 *  \param  void
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_TstPlsIdle(void)
{
    Std_ReturnType xRetVal_uo = E_OK;

    /* Check of driver state is already done by calling function - this function is only private helper               */

    /* Setup index and pointer variables                                                                              */
    const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
    const uint16_least idxSigPb_qu16 = rba_IoExtFscHlfBr_Prv_xTstSigServed_u16;
    const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
        &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
    const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;
    uint8 idxTstHlfBr_u8 = rba_IoExtFscHlfBr_Prv_xTstHlfBrServed_u8;

    /* Get number of half bridges in this signal */
    const uint8 nrHalfBridge_cu8 = xSig_pcst->nrHalfBridge_cu8;

    /* Counter for looping over all half bridges of current signal                                                    */
    uint8_least cntHlfBr_qu8;

    /* Buffer for pwm ids for synchronous switching of several pwms                                                   */
    rba_IoSigPwm_idSignal_tu16 idPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

    /* Buffer for correction of duty cycles necessary to avoid calculation under lock                                 */
    uint16 ratDutyCorPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

    void (* xTstPlsNextState_pfct)(void);

    if (idxTstHlfBr_u8 < nrHalfBridge_cu8)
    {
        xTstPlsNextState_pfct = &rba_IoExtFscHlfBr_TstPlsActive;
    }
    else
    {
        xTstPlsNextState_pfct = &rba_IoExtFscHlfBr_TstPlsEnd;
    }

    for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
    {
        uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

        /* Store signal ids of HlfBr sub pwm signals                                                                  */
        idPwm_au16[cntHlfBr_qu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrIn_cu16;
        idPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrDH_cu16;

        /* Set disable state using DH line and duty cycle variation                                                   */
        ratDutyCorPwm_au16[cntHlfBr_qu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
        ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
    }

    SchM_Enter_rba_IoExtFscHlfBr_SyncLocal();
    xRetVal_uo |= rba_IoMcuPwm_SetGroupDutyCycleImmediate(&idPwm_au16[0],
                                                          &ratDutyCorPwm_au16[0]);

    if (E_OK == xRetVal_uo)
    {
        xRetVal_uo |= rba_IoExtLib_Timer_Start(rba_IoExtLibConf_rba_IoExtLibTimer_FSCHLFBR,
                                               xTstPlsNextState_pfct,
                                               xSig_pcst->tiTstPlsIdle_cu32);
    }
    SchM_Exit_rba_IoExtFscHlfBr_SyncLocal();

    if (E_OK != xRetVal_uo)
    {
        rba_IoExtFscHlfBr_TstPlsRestore();

        /* Mark signal as test pulse aborted                                                                          */
        SchM_Enter_rba_IoExtFscHlfBr_Diag();
        Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16],
                            RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK);
        for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
        {
            uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
            Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK);
            Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_ABORT_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
        }
        SchM_Exit_rba_IoExtFscHlfBr_Diag();

        /* Report timer related error                                                                                 */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLSIDLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_TIMER_START);
    }
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_TstPlsEnd - function to start the diagnosis after execution of the test pulse
 *
 *  \param  void
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_TstPlsEnd(void)
{
    /* Check of driver state is already done by calling function - this function is only private helper               */

    /* Setup index and pointer variables                                                                              */
    const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
    const uint16_least idxSigPb_qu16 = rba_IoExtFscHlfBr_Prv_xTstSigServed_u16;
    const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
        &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
    const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;
    /* Counter for looping over all half bridges of current signal                                                    */
    uint8_least cntHlfBr_qu8;

    rba_IoExtFscHlfBr_TstPlsRestore();

    /* Request new diagnosis information                                                                              */
    SchM_Enter_rba_IoExtFscHlfBr_Diag();
    for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < xSig_pcst->nrHalfBridge_cu8; cntHlfBr_qu8++)
    {
        uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;
        /* Call method which reads the status register                                                                */
        if (!(E_OK == rba_IoExtFscSrv_ActvMethod(xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idDiagMethod_en,
                                                 xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].xAdrOffsDiag_cu16,
                                                 xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].xDiagCbk_pfct
                                                )
           ) )
        {
            RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_PROC, RBA_IOEXTFSCHLFBR_ERROR_ID_SPI_REQ);
            /* Add communication error information                                                                    */
            Bfx_SetBitMask_u32u32(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xDiagInfo_u32,
                                  RBA_IOEXTFSCHLFBR_DIAG_ERR_COM_MSK | RBA_IOEXTFSCHLFBR_DIAG_INFO_NEW_MSK);
            /* Clear running information, mark test pulse as aborted                                                  */
            Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_RUN_MSK);
            Bfx_SetBitMask_u8u8(&rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].xStateFlags_u8,
                                RBA_IOEXTFSCHLFBR_PRV_DIAG_TST_ABORT_MSK | RBA_IOEXTFSCHLFBR_PRV_DIAG_NEW_MSK);
        }
    }

    Bfx_ClrBitMask_u8u8(&rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16],
                        RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK);
    SchM_Exit_rba_IoExtFscHlfBr_Diag();
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_TstPlsRestore - function to restore signal after aborted or finished test pulse
 *
 *  \param  void
 *
 *  \return void
 *********************************************************************************************************************
 */
void rba_IoExtFscHlfBr_TstPlsRestore(void)
{
    Std_ReturnType xRetVal_uo = E_OK;

    /* Check of driver state is already done by calling function - this function is only private helper               */

    /* Setup index and pointer variables                                                                              */
    const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
    const uint16_least idxSigPb_qu16 = rba_IoExtFscHlfBr_Prv_xTstSigServed_u16;
    const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
        &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
    const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

    /* Get number of half bridges in this signal */
    const uint8 nrHalfBridge_cu8 = xSig_pcst->nrHalfBridge_cu8;

    /* Counter for looping over all half bridges of current signal                                                    */
    uint8_least cntHlfBr_qu8;

    /* Buffer for pwm ids for synchronous switching of several pwms                                                   */
    rba_IoSigPwm_idSignal_tu16 idPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

    /* Buffer for correction of duty cycles necessary to avoid calculation under lock                                 */
    uint16 ratDutyCorPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

    /* Free the timer resource so it can be used by others                                                            */
    xRetVal_uo |= rba_IoExtLib_Timer_Free(rba_IoExtLibConf_rba_IoExtLibTimer_FSCHLFBR);

    for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
    {
        uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

        /* Store signal ids of HlfBr sub pwm signals                                                                  */
        idPwm_au16[cntHlfBr_qu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrIn_cu16;
        idPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrDH_cu16;

        /* Set disable state using DH line and duty cycle variation                                                   */
        ratDutyCorPwm_au16[cntHlfBr_qu8] = rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyIn_u16;
        ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyDH_u16;
    }

    /* Set disable state using DH line and duty cycle variation                                                       */
    xRetVal_uo |= rba_IoMcuPwm_SetGroupPeriodAndDutyImmediate(&idPwm_au16[0],
                                                              rba_IoExtFscHlfBr_xHlfBrInfo_ast[xSigBaseIdx_u16].tiPeriod_u32,
                                                              &ratDutyCorPwm_au16[0]);

    if (E_OK != xRetVal_uo)
    {
        /* Report timer related error                                                                                 */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLSRESTORE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_TIMER_START);
    }
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_DIAG_API */

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
