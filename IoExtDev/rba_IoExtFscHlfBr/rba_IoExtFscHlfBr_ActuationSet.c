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

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) || (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) || (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Variable which mirrors the information written to the devices                                                      */
rba_IoExtFscHlfBr_xHlfBrBuf_tst rba_IoExtFscHlfBr_xHlfBrInfo_ast[RBA_IOEXTFSCHLFBR_MAX_HLFBR];

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_SetDutyCycle - function to set duty cycles and disable states of a half bridge bundle
 *                                            signal
 *
 *  \param [in] idSignal_u16        index of signal
 *  \param [in] ratDuty_cpcau16     pointer to array containing the duty cycle for each half bridge of the bundle
 *  \param [in] ratDHDuty_cpcau16   pointer to array containing the disable states for each half bridge of the bundle
 *  \param [in] isImmediate_b       indicates whether signal change gets directly active or at beginning with next period
 *
 *  \return Std_ReturnType         - E_OK: No errors during execution of function
 *                                 - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_SetDutyCycle(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, const uint16 * const ratDuty_cpcau16,
                                              const uint16 * const ratDHDuty_cpcau16, boolean isImmediate_b)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* Check of second parameter                                                                                      */
    else if (NULL_PTR == ratDuty_cpcau16)
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR2);
    }
    /* Check of third parameter                                                                                       */
    else if (NULL_PTR == ratDHDuty_cpcau16)
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR3);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
        /* Setup index and pointer variables                                                                          */
        const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
        uint16_least idxSigPb_qu16 = xPb_pcst->xPbIdxSignal_cpcau16[idSignal_u16];
        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
            &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
        const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

        /* Get number of half bridges in this signal */
        const uint8 nrHalfBridge_cu8 = xSig_pcst->nrHalfBridge_cu8;

        /* Counter for looping over all half bridges of current signal                                                */
        uint8_least cntHlfBr_qu8;

        /* Signal disabled indicator                                                                                  */
        uint8_least xStEna_u8 = STD_OFF;

        /* Buffer for pwm ids for synchronous switching of several pwms                                               */
        rba_IoSigPwm_idSignal_tu16 idPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

        /* Buffer for correction of duty cycles necessary to avoid calculation under lock                             */
        uint16 ratDutyCorPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

        /* Prepare return value with E_OK will be OR combined with result of function calls (E_NOT_OK dominant)       */
        xRetVal_uo = E_OK;

        /* Compensate driver dead time effect by adjusting the pwm duty cycle                                         */
        for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
        {
            uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

            /* Zero check of tiPeriod_u32 is done during configuration time and in function SetPeriodAndDuty          */
            uint16 ratDutyCorFac_u16 = Mfx_Div_u32u32_u16(xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].ratDutyCorr_cu32,
                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].tiPeriod_u32);
            uint16 ratDutyCorPwm_u16 = ratDuty_cpcau16[cntHlfBr_qu8] + ratDutyCorFac_u16;
            uint16 ratDHDutyCorPwm_u16 = ratDHDuty_cpcau16[cntHlfBr_qu8] + ratDutyCorFac_u16;

            /* Store signal ids of HlfBr sub pwm signals                                                              */
            idPwm_au16[cntHlfBr_qu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrIn_cu16;
            idPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrDH_cu16;

            /* Correction of pwm input signal due to driver dead time - boundaries need special handling              */
            if (ratDutyCorPwm_u16 > RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100;
            }
            else if (ratDuty_cpcau16[cntHlfBr_qu8] < ratDutyCorFac_u16)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
            }
            else
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8] = ratDutyCorPwm_u16;
            }

            /* Correction of disable signal due to driver dead time - boundaries need special handling                */
            if (ratDHDutyCorPwm_u16 > RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100;
            }
            else if (ratDHDuty_cpcau16[cntHlfBr_qu8] < ratDutyCorFac_u16)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
            }
            else
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = ratDHDutyCorPwm_u16;
            }

            /* Check if signal will be switched on                                                                    */
            if (RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100 != ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8])
            {
                xStEna_u8 = STD_ON;
            }
        }

        if (STD_ON == xStEna_u8)
        {
            /* Signal will be activated by test pulse - abort switchoff diagnosis if running                          */
            rba_IoExtFscHlfBr_AbortSwtOffModeDiag((uint16) idxSigPb_qu16);
        }

        /* Set disable state for every associated half bridge, for synchronous update of pwm signals interrupt lock   */
        /* is used as long as synchronous change has to be done by loop.                                              */
        /* Check if test pulse is running                                                                             */
        if (0u == (rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16] & RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK))
        {
            if (TRUE == isImmediate_b)
            {
                xRetVal_uo |= rba_IoMcuPwm_SetGroupDutyCycleImmediate(&idPwm_au16[0],
                                                                      &ratDutyCorPwm_au16[0]);
            }
            else
            {
                xRetVal_uo |= rba_IoMcuPwm_SetGroupDutyCycle(&idPwm_au16[0],
                                                             &ratDutyCorPwm_au16[0]);
            }
        }

        /* Update internal signal info buffer in case signal was updated or test pulse is running                     */
        if (E_OK == xRetVal_uo)
        {
            SchM_Enter_rba_IoExtFscHlfBr_Diag();
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyIn_u16 = ratDutyCorPwm_au16[cntHlfBr_qu8];
                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyDH_u16 = ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8];
            }
            SchM_Exit_rba_IoExtFscHlfBr_Diag();
        }
    }

    return  xRetVal_uo;
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_SetPeriodAndDuty - function to set period, duty cycles and disable states of a
 *                                                half bridge bundle signal
 *
 *  \param [in] idSignal_u16        index of signal
 *  \param [in] tiPeriod_u32       period of all half bridges of this bundle
 *  \param [in] ratDuty_cpcau16     pointer to array containing the duty cycle for each half bridge of the bundle
 *  \param [in] ratDHDuty_cpcau16   pointer to array containing the disable states for each half bridge of the bundle
 *  \param [in] isImmediate_b       indicates whether signal change gets directly active or at beginning with next period
 *
 *  \return Std_ReturnType         - E_OK: No errors during execution of function
 *                                 - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_SetPeriodAndDuty(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, uint32 tiPeriod_u32,
                                                  const uint16 * const ratDuty_cpcau16, const uint16 * const ratDHDuty_cpcau16,
                                                  boolean isImmediate_b)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETPERIODANDDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETPERIODANDDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* Check of second parameter                                                                                      */
    else if (0 == tiPeriod_u32)
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETPERIODANDDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR2);
    }
    /* Check of third parameter                                                                                       */
    else if (NULL_PTR == ratDuty_cpcau16)
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETPERIODANDDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR3);
    }
    /* Check of fourth parameter                                                                                      */
    else if (NULL_PTR == ratDHDuty_cpcau16)
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETPERIODANDDUTYCYCLE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR4);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
        /* Setup index and pointer variables                                                                          */
        const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
        uint16_least idxSigPb_qu16 = xPb_pcst->xPbIdxSignal_cpcau16[idSignal_u16];
        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
            &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
        const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

        /* Get number of half bridges in this signal */
        const uint8 nrHalfBridge_cu8 = xSig_pcst->nrHalfBridge_cu8;

        /* Counter for looping over all half bridges of current signal                                                */
        uint8_least cntHlfBr_qu8;

        /* Signal disabled indicator                                                                                  */
        uint8_least xStEna_u8 = STD_OFF;

        /* Buffer for pwm ids for synchronous switching of several pwms                                               */
        rba_IoSigPwm_idSignal_tu16 idPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

        /* Buffer for correction of duty cycles necessary to avoid calculation under lock                             */
        uint16 ratDutyCorPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

        /* Prepare return value with E_OK will be OR combined with result of function calls (E_NOT_OK dominant)       */
        xRetVal_uo = E_OK;

        /* Compensate driver dead time effect by adjusting the pwm duty cycle                                         */
        for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
        {
            uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

            /* Zero check of tiPeriod_u32 is done during configuration time and in function SetPeriodAndDuty          */
            uint16 ratDutyCorFac_u16 = Mfx_Div_u32u32_u16(xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].ratDutyCorr_cu32,
                tiPeriod_u32);
            uint16 ratDutyCorPwm_u16 = ratDuty_cpcau16[cntHlfBr_qu8] + ratDutyCorFac_u16;
            uint16 ratDHDutyCorPwm_u16 = ratDHDuty_cpcau16[cntHlfBr_qu8] + ratDutyCorFac_u16;

            /* Store signal ids of HlfBr sub pwm signals                                                              */
            idPwm_au16[cntHlfBr_qu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrIn_cu16;
            idPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrDH_cu16;

            /* Correction of pwm input signal due to driver dead time - boundaries need special handling              */
            if (ratDutyCorPwm_u16 > RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100;
            }
            else if (ratDuty_cpcau16[cntHlfBr_qu8] < ratDutyCorFac_u16)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
            }
            else
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8] = ratDutyCorPwm_u16;
            }

            /* Correction of disable signal due to driver dead time - boundaries need special handling                */
            if (ratDHDutyCorPwm_u16 > RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100;
            }
            else if (ratDHDuty_cpcau16[cntHlfBr_qu8] < ratDutyCorFac_u16)
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_0;
            }
            else
            {
                ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = ratDHDutyCorPwm_u16;
            }

            /* Check if signal will be switched on                                                                    */
            if (RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100 != ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8])
            {
                xStEna_u8 = STD_ON;
            }
        }

        if (STD_ON == xStEna_u8)
        {
            /* Signal will be activated by test pulse - abort switch off diagnosis if running                         */
            rba_IoExtFscHlfBr_AbortSwtOffModeDiag((uint16) idxSigPb_qu16);
        }

        /* Set disable state for every associated half bridge, for synchronous update of pwm signals interrupt lock   */
        /* is used as long as synchronous change has to be done by loop.                                              */
        /* Check if test pulse is running                                                                             */
        if (0u == (rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16] & RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK))
        {
            if (TRUE == isImmediate_b)
            {
                xRetVal_uo |= rba_IoMcuPwm_SetGroupPeriodAndDutyImmediate(&idPwm_au16[0],
                                                                          tiPeriod_u32,
                                                                          &ratDutyCorPwm_au16[0]);
            }
            else
            {
                xRetVal_uo |= rba_IoMcuPwm_SetGroupPeriodAndDuty(&idPwm_au16[0],
                                                                 tiPeriod_u32,
                                                                 &ratDutyCorPwm_au16[0]);
            }
        }

        /* Update internal signal info buffer in case signal was updated or test pulse is running                     */
        if (E_OK == xRetVal_uo)
        {
            SchM_Enter_rba_IoExtFscHlfBr_Diag();
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].tiPeriod_u32 = tiPeriod_u32;
                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyIn_u16 = ratDutyCorPwm_au16[cntHlfBr_qu8];
                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyDH_u16 = ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8];
            }
            SchM_Exit_rba_IoExtFscHlfBr_Diag();
        }
    }

    return  xRetVal_uo;
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_SwitchOff - function to disable a half bridge bundle signal
 *
 *  \param [in] idSignal_u16    index of signal
 *
 *  \return Std_ReturnType     - E_OK: No errors during execution of function
 *                             - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_SwitchOff(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SWITCHOFF,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SWITCHOFF,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
        /* Setup index and pointer variables                                                                          */
        const rba_IoExtFscHlfBr_PbConfig_tst * const xPb_pcst = rba_IoExtFscHlfBr_Prv_PbConfig_pcst;
        uint16_least idxSigPb_qu16 = xPb_pcst->xPbIdxSignal_cpcau16[idSignal_u16];
        const rba_IoExtFscHlfBr_xHlfBrSignal_tst * const xSig_pcst =
            &xPb_pcst->xSignalInfo_cpcast[idxSigPb_qu16];
        const uint16 xSigBaseIdx_u16 = xSig_pcst->idxHalfBridge_cu16;

        /* Get number of half bridges in this signal */
        const uint8 nrHalfBridge_cu8 = xSig_pcst->nrHalfBridge_cu8;

        /* Counter for looping over all half bridges of current signal                                                */
        uint8_least cntHlfBr_qu8;

        /* Buffer for pwm ids for synchronous switching of several pwms                                               */
        rba_IoSigPwm_idSignal_tu16 idPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

        /* Buffer for correction of duty cycles necessary to avoid calculation under lock                             */
        uint16 ratDutyCorPwm_au16[RBA_IOEXTFSCHLFBR_MAX_PWMPERSIG] = RBA_IOEXTFSCHLFBR_PWMARRAY_INIT;

        /* Prepare return value with E_OK will be OR combined with result of function calls (E_NOT_OK dominant)       */
        xRetVal_uo = E_OK;

        /* Set disable state for every associated half bridge, for synchronous update of pwm signals interrupt lock   */
        /* is used as long as synchronous change has to be done by loop.                                              */
        /* Check if test pulse is running                                                                             */
        if (0u == (rba_IoExtFscHlfBr_xSigHlfBrTstPls_au8[idxSigPb_qu16] & RBA_IOEXTFSCHLFBR_PRV_DIAG_SIGTST_RUN_MSK))
        {
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

                /* Store signal ids of HlfBr sub pwm signals                                                              */
                idPwm_au16[cntHlfBr_qu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrIn_cu16;
                idPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = xPb_pcst->xHalfBridge_cpcast[idxHlfBr_u32].idHlfBrDH_cu16;

                /* Get old signal information                                                                         */
                ratDutyCorPwm_au16[cntHlfBr_qu8] = rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyIn_u16;

                /* Set disable state using DH line and duty cycle variation                                           */
                ratDutyCorPwm_au16[cntHlfBr_qu8 + nrHalfBridge_cu8] = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100;
            }

            xRetVal_uo |= rba_IoMcuPwm_SetGroupDutyCycleImmediate(&idPwm_au16[0],
                                                                  &ratDutyCorPwm_au16[0]);
        }

        /* Update internal signal info buffer in case signal was updated or test pulse is running                     */
        if (E_OK == xRetVal_uo)
        {
            SchM_Enter_rba_IoExtFscHlfBr_Diag();
            for (cntHlfBr_qu8 = 0; cntHlfBr_qu8 < nrHalfBridge_cu8; cntHlfBr_qu8++)
            {
                uint32 idxHlfBr_u32 = xSigBaseIdx_u16 + cntHlfBr_qu8;

                rba_IoExtFscHlfBr_xHlfBrInfo_ast[idxHlfBr_u32].ratDutyDH_u16 = RBA_IOEXTFSCHLFBR_DUTY_PERCENT_100;
            }
            SchM_Exit_rba_IoExtFscHlfBr_Diag();
        }
    }

    return  xRetVal_uo;
}

/**
 *********************************************************************************************************************
 *  \brief   rba_IoExtFscHlfBr_SetSlewRate - function to set slew rate of a half bridge bundle signal
 *
 *  \param [in] idSignal_u16    index of signal
 *  \param [in] stSlewRate_en  slew rate (possible values e.g.: rba_IoSigHlfBr_SlowestSlew_e, rba_IoSigHlfBr_FastestSlew_e)
 *
 *  \return Std_ReturnType     - E_OK: No errors during execution of function
 *                             - E_NOT_OK: Errors during execution of function
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscHlfBr_SetSlewRate(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, rba_IoSigHlfBr_SlewRate_ten stSlewRate_en)
{
    Std_ReturnType xRetVal_uo = E_NOT_OK;

    /* Check of driver state                                                                                          */
    if (RBA_IOEXTFSCHLFBR_PRV_STDRIVER_RUN != rba_IoExtFscHlfBr_Prv_stDriver_en)
    {
        /* Report wrong driver state error                                                                            */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETSLEWRATE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE);
    }
    /* Check of first parameter                                                                                       */
    else if ((RBA_IOEXTFSCHLFBR_NUM_SIGHLFBR <= idSignal_u16) ||
             (rba_IoExtFscHlfBr_SignalHlfBrInvalid == rba_IoExtFscHlfBr_Prv_PbConfig_pcst->xPbIdxSignal_cpcau16[idSignal_u16]))
    {
        /* Report invalid signal id error                                                                             */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETSLEWRATE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1);
    }
    /* Check of second parameter                                                                                      */
    else if ((rba_IoSigHlfBr_SlowestSlew_e != stSlewRate_en) && (rba_IoSigHlfBr_FastestSlew_e != stSlewRate_en))
    {
        /* Report invalid parameter range error                                                                       */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETSLEWRATE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR2);
    }
    /* All parameters valid, request can be processed                                                                 */
    else
    {
      /* Currently not supported                                                                                      */
      /* Therefore nothing to be done here - just return E_NOT_OK to indicate that command was not successful         */
        RBA_IOEXTFSCHLFBR_REPORTERROR(RBA_IOEXTFSCHLFBR_SERVICE_ID_SETSLEWRATE,
                                      RBA_IOEXTFSCHLFBR_ERROR_ID_NOT_SUPPORTED);
    }

    return  xRetVal_uo;
}

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */
