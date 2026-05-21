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
// Includes
//---------------------------------------------------------------------------------------------------------------------

# include "rba_IoExtCj950_Prv.h"
#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)

#define  RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ950_MEMMAP_H

uint8 rba_IoExtCj950_Out1516TstPlsSt_u8;

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ950_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/*****************************************************************************************************
 * rba_IoExtCj950_TstPlsActiveState
 *
 * Start the testimpulse for the requested Dio/Pwm power stage by switching the stage ON
 *
 * rba_IoExtCJ950_Global.xSigServed_u16 : hold signalId whre the Testpulse executed
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
void rba_IoExtCj950_TstPlsActiveState(void)
{
    rba_IoSigPwm_idSignal_tu16 idxMcuPwmSignal_u16;
    uint16 dutyCycle_u16;
    rba_Msc_idxSig_tuo idxMscSignal_u8 ;
    uint8 xPwrStgNumber_u8 ;
    uint8 xIdSignal_u8 ;
    /* Signal ID for which testpulses are generated*/
    xIdSignal_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8;
    /* Get the Powerstage number of the DIO signal */
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].pwrStgNum_u8;
    /* check the requested power stage  is one among out1-14,17,18 */
    if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15) && (xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG16))
    {
        /* check whether power stage is a PWM power stage */
        if(rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].xPolarity_u8 != RBA_IOEXTCJ950_NO_PWM)
        {
            // Get the MCU Pwm signal
             idxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].idSignal_u16;
            /* Check if Pwm polarity is Active   */
            if(rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].xPolarity_u8
                                                                                            == RBA_IOEXTCJ950_PWM_HIGH)
            {
                /* 100 % */
                dutyCycle_u16 = RBA_IOEXTCJ950_PWM_HUNDREDPERC_DUTY;
            }
            else
            {
                /* 0 % */
                dutyCycle_u16 = RBA_IOEXTCJ950_PWM_ZEROPERC_DUTY;
            }
            /* Clear Duty/Period changed flag */
            rba_IoExtCj950_Prv_PbConfig_pcst->
                      Pwm_past[xIdSignal_u8 - RBA_IOEXTCJ950_MAXDIO_SIGNALS].isDutyPeriodChanged_b = FALSE;

            SchM_Enter_rba_IoExtCj950_CoreLocalInt(); // Lock
            /* Call IoMcuPwm interface to change the Duty Cycle*/
            if(E_OK == rba_IoMcuPwm_SetDutyCycleImmediate(idxMcuPwmSignal_u16,dutyCycle_u16))
            {
                //start timer
                if(E_OK != rba_IoExtLib_Timer_Start(rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId,
                                                                       &rba_IoExtCj950_TstPlsIdleState,
                                                                       (rba_IoExtCj950_Prv_PbConfig_pcst->
                                                                  SignalConfig_pcast[xIdSignal_u8].tiActvTstTime_u32)))
                {
                    /* Set the test pulse abort flag since timer is failed to start the test pulse generation*/
                    rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                    /* Testpulse active phase is failed,so Restore the State of the Signal */
                    rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_TSTIMPACT,
                                     RBA_IOEXTCJ950_E_IOEXTLIB_TMRSTRT);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */

                }

            }
            else
            {
                    rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                    /* Testpulse active phase is failed,so Restore the State of the Signal */
                    rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_TSTIMPACT,
                                     RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY_IMD);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */

            }
            SchM_Exit_rba_IoExtCj950_CoreLocalInt(); // Unlock
        }
        /* If it is a DIO signal */
        else
        {
            /* Get the MSC signal ID of the DIO signal */
            idxMscSignal_u8 = (rba_Msc_idxSig_tuo) rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].
                                                                                                           idSignal_u16;
            SchM_Enter_rba_IoExtCj950_CoreLocalInt(); // Lock
           /*FALSE will turn on power stage since Cj950 is a Low Side Powrstage*/
            /* -------------------------------------------------------------------------------------- */
            /*    update SIGNAL to Active state                                                        */
            /*    rba_Msc_SetSigVal() used in case of stage 1..14,17..18                              */
            /* -------------------------------------------------------------------------------------- */
           if( E_OK == rba_Msc_SetSigVal(idxMscSignal_u8,FALSE))
           {
               //start timer
               if(E_OK != rba_IoExtLib_Timer_Start(rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId,
                                                   &rba_IoExtCj950_TstPlsIdleState,
                                                   (rba_IoExtCj950_Prv_PbConfig_pcst->
                                                           SignalConfig_pcast[xIdSignal_u8].tiActvTstTime_u32)))
               {
                   /* Set the test pulse abort flag since timer is failed to start the test pulse generation*/
                   rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                   /* Testpulse active phase is failed,so Restore the State of the Signal */
                   rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                   (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                          RBA_IOEXTCJ950_INSTANCE_ID,
                                          RBA_IOEXTCJ950_SERVICE_ID_TSTIMPACT,
                                          RBA_IOEXTCJ950_E_IOEXTLIB_TMRSTRT);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
            } /* end of if(E_OK == rba_Msc_SetSigVal((rba_Msc_idxSig_tuo)idxMscSignal_u8,FALSE)) */
            else
            {
                /* Set the test pulse abort flag since */
                rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                /* Testpulse active phase is failed, so Restore the State of the Signal */
                rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                       RBA_IOEXTCJ950_INSTANCE_ID,
                                       RBA_IOEXTCJ950_SERVICE_ID_TSTIMPACT,
                                       RBA_IOEXTCJ950_E_MSC_SET_SIG);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
            SchM_Exit_rba_IoExtCj950_CoreLocalInt(); // Unlock
        }
    } /* end of if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15) && (xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG16)) */
    else
    {
        /*    requested power stage is for out15 or out16---------------                         */
        /*    update SIGNAL to Active state                                                       */
        /*    rba_IoExtCj950_Prv_DioSetViaTpMscCmd() used in case of stage 15,16                  */
        /* -------------------------------------------------------------------------------------- */
        /* Set the State machine */
        rba_IoExtCj950_Out1516TstPlsSt_u8 = RBA_IOEXTCJ950_OUT1516TP_ACTIVE;
        if(E_OK != rba_IoExtCj950_Prv_DioSetViaTpMscCmd(xIdSignal_u8,rba_IoSigDio_stActive_e))
        {
            /* Set the test pulse abort flag since */
            rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
            /* Testpulse active phase is failed, so Restore the State of the Signal */
            rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                   RBA_IOEXTCJ950_INSTANCE_ID,
                                   RBA_IOEXTCJ950_SERVICE_ID_TSTIMPACT,
                                   RBA_IOEXTCJ950_E_MSC_SETCMDVAL);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
    }
}
/**
 ***************************************************************************************************
 * rba_IoExtCj950_TstPlsIdleState
 *
 * testimpulse for the requested Dio/Pwm power stage by switching the stage OFF
 *
 * rba_IoExtCJ950_Global.xSigServed_u16 : hold signalId whre the Testpulse executed
 *
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
void rba_IoExtCj950_TstPlsIdleState(void)
{
    rba_IoSigPwm_idSignal_tu16 idxMcuPwmSignal_u16;
    uint16 dutyCycle_u16;
    rba_Msc_idxSig_tuo idxMscSignal_u8;
    uint8 xPwrStgNumber_u8;
    uint8 xIdSignal_u8;
    boolean stStage_b;
    boolean isDutyPeriodChanged_b;
    /* Signal ID for which testpulses are generated*/
    xIdSignal_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8;
    /* Get the Powerstage number of the DIO signal */
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].pwrStgNum_u8;

    /* check the requested powerstage is one among out1-14,17,18 */
    if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15) && (xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG16))
    {
        /* Check if it is DIO signal */
        if(rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].xPolarity_u8 == RBA_IOEXTCJ950_NO_PWM)
        {
            /* Get the MSC signal ID of the DIO signal */
            idxMscSignal_u8 = (rba_Msc_idxSig_tuo) rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].
                                                                                                           idSignal_u16;
            /* Get the current state of power stage signal */
            if(E_OK == rba_Msc_GetSigVal(idxMscSignal_u8,&stStage_b))
            {
                /* Check if power stage state is still Active (No state change during test pulse)*/
                if(FALSE == stStage_b)
                {
                    SchM_Enter_rba_IoExtCj950_CoreLocalInt(); /* Lock */
                    /* -------------------------------------------------------------------------------------- */
                    /* update SIGNAL to Idle state (use the control specific subfunction)                     */
                    /*    rba_Msc_SetSigVal() used in case of stage 1..14,17..18                              */
                    /* -------------------------------------------------------------------------------------- */
                    if(E_OK == rba_Msc_SetSigVal(idxMscSignal_u8,TRUE))
                    {
                        /*start timer*/
                        if(E_OK != rba_IoExtLib_Timer_Start(rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId,
                                                            &rba_IoExtCj950_TstPlsRestore,
                                                            (rba_IoExtCj950_Prv_PbConfig_pcst->
                                                             SignalConfig_pcast[xIdSignal_u8].tiIdleTstTime_u32)))
                        {
                            /* Set the test pulse abort flag since */
                            rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                            /* Testpulse Idle phase is failed, so Restore the State of the Signal */
                            rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_TSTIMPIDLE,
                                             RBA_IOEXTCJ950_E_IOEXTLIB_TMRSTRT);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                    }
                } /* end of if(E_OK == rba_Msc_SetSigVal((rba_Msc_idxSig_tuo)idxMscSignal_u8,TRUE)) */
                else
                {
                    /* Set the test pulse abort flag since */
                    rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                    /* Testpulse Idle phase is failed, so Restore the State of the Signal */
                    rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_TSTIMPIDLE,
                                         RBA_IOEXTCJ950_E_MSC_SET_SIG);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
                SchM_Exit_rba_IoExtCj950_CoreLocalInt(); // Unlock
            } /*end of if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15) && (xPwrStgNumber_u8 !=RBA_IOEXTCJ950_PWSTG16))*/
            else
            {
                /* There was a change in signal state during test pulse so do the TstImp once again */
                rba_IoExtCj950_TstPlsActiveState();
            }
        }
        else
        {
            /* Set the test pulse abort flag since */
            rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
            /* Testpulse Idle phase is failed, so Restore the State of the Signal */
            rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_TSTIMPIDLE,
                                RBA_IOEXTCJ950_E_MSC_GET_SIG);
#endif
            }
        } /* End of check for Dio signal */
        /* If it is a Pwm signal */
        else
        {
            // Get the MCU Pwm signal
             idxMcuPwmSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].idSignal_u16;
             /* Check if Pwm Duty/Period is change during test impulse */
             isDutyPeriodChanged_b = rba_IoExtCj950_Prv_PbConfig_pcst->
                                 Pwm_past[xIdSignal_u8 - RBA_IOEXTCJ950_MAXDIO_SIGNALS].isDutyPeriodChanged_b;
             if(!isDutyPeriodChanged_b)
             {
                 /* Check if Pwm polarity is Active   */
                if(rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].xPolarity_u8
                                                                                           == RBA_IOEXTCJ950_PWM_HIGH)
                {
                    /* 0 % */
                    dutyCycle_u16 = RBA_IOEXTCJ950_PWM_ZEROPERC_DUTY;
                }
                else
                {
                    /* 100 % */
                    dutyCycle_u16 = RBA_IOEXTCJ950_PWM_HUNDREDPERC_DUTY;
                }
                SchM_Enter_rba_IoExtCj950_CoreLocalInt(); // Lock
                /* Call IoMcuPwm interface to change the Duty Cycle*/
                if(E_OK == rba_IoMcuPwm_SetDutyCycleImmediate(idxMcuPwmSignal_u16,dutyCycle_u16))
                {
                    //start timer
                    if(E_OK != rba_IoExtLib_Timer_Start(rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId,
                                                                           &rba_IoExtCj950_TstPlsRestore,
                                                                           (rba_IoExtCj950_Prv_PbConfig_pcst->
                                                                 SignalConfig_pcast[xIdSignal_u8].tiIdleTstTime_u32)))
                    {
                        /* Set the test pulse abort flag since timer is failed to start the test pulse generation*/
                        rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                        /* Testpulse idle phase is failed,so Restore the State of the Signal */
                        rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_TSTIMPIDLE,
                                         RBA_IOEXTCJ950_E_IOEXTLIB_TMRSTRT);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */

                    }

                }
                else
                {
                        rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                         /* Testpulse Idle phase is failed,so Restore the State of the Signal */
                        rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_TSTIMPIDLE,
                                         RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY_IMD);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */

                }
                SchM_Exit_rba_IoExtCj950_CoreLocalInt(); // Unlock
             } /* End of  if(isDutyPeriodChanged_b) */
             else
             {
                 /* There was a change in signal state during test pulse so do the TstImp once again */
                 rba_IoExtCj950_TstPlsActiveState();
             }
        } /* end of Pwm signal check */

    } /* end of if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15) && (xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG16)) */
    else
    {
        /*    requested power stage is for out15 or 16-----------------------------------         */
        /*    update SIGNAL to change the state to Idle                                           */
        /*    rba_IoExtCj950_Prv_DioSetViaTpMscCmd() used in case of stage 15,16                  */
        /* -------------------------------------------------------------------------------------- */
        /* Set the State machine */
        rba_IoExtCj950_Out1516TstPlsSt_u8 = RBA_IOEXTCJ950_OUT1516TP_IDLE;
        if(E_OK != rba_IoExtCj950_Prv_DioSetViaTpMscCmd(xIdSignal_u8,rba_IoSigDio_stIdle_e))
        {
            /* Set the test pulse abort flag since */
            rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
            /* Test pulse Idle phase is failed, so Restore the State of the Signal */
            rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_TSTIMPIDLE,
                                 RBA_IOEXTCJ950_E_MSC_SETCMDVAL);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
    }
}
/**
 ***************************************************************************************************
 * rba_IoExtCj950_TstPlsRestore
 *
 * Restore the original signal for the requested Dio/Pwm power stage. The actual vulaue will be there in
 * rba_IoExtCj950_DioPpty_tst.stSignal_en/rba_IoExtCj950_PwmPpty_tst.tiPeriod_tu32,
 * rba_IoExtCj950_PwmPpty_tst.ratDuty_tu16
 * rba_IoExtCJ950_Global.xSigServed_u16 : hold signalId whre the Testpulse executed
 *
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
void rba_IoExtCj950_TstPlsRestore(void)
{
    const rba_IoExtCj950_MscCmdCnt_tst * xMscCmdCnt_pcast;
    uint32 tiPeriod_u32;
    uint16 xStateDutyCycle_u16;
    rba_IoExtCj950_idxSignal_tu16 xIdxMcuSignal_u16;
    uint8 xChipNumber_u8;
    uint8 xPwrStgNumber_u8;
    uint8 idxPwrStage_u8;
    uint8 xIdSignal_u8 ;
    boolean stRestoreSignal_b;
    /* Signal ID for which testpulses are generated*/
    xIdSignal_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8;
    xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].chipNum_u8;
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].pwrStgNum_u8;
    /* Get the MCU Dio/Pwm  signal ID */
    xIdxMcuSignal_u16= rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].idSignal_u16;
    /* Chip number starts with zero */
    xChipNumber_u8 --;
    /*check the requested powerstage is one among out1-14,17,18*/
    if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15) && (xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG16))
    {
        /*check the requested power stage is a PWM power stage*/
        if(rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[xIdSignal_u8].xPolarity_u8 != RBA_IOEXTCJ950_NO_PWM)
        {
            /* Restore Period and duty of Pwm signal */
            xStateDutyCycle_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->
                                             Pwm_past[xIdSignal_u8 - RBA_IOEXTCJ950_MAXDIO_SIGNALS].ratDuty_tu16;
            tiPeriod_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->
                                             Pwm_past[xIdSignal_u8 - RBA_IOEXTCJ950_MAXDIO_SIGNALS].tiPeriod_tu32;
            if(E_OK != rba_IoMcuPwm_SetPeriodAndDutyImmediate( xIdxMcuSignal_u16,tiPeriod_u32,xStateDutyCycle_u16))
            {
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_TSTIMPRSTR,
                                         RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY_IMD);
#endif
            }
        }
        else
        {
            /* fetch the value of DIO signal to Restore */
            /*Reverse signal state since Cj950 has low side power stage 1 will turn off,0 will turn on power stage */
            if(rba_IoSigDio_stActive_e == rba_IoExtCj950_Prv_PbConfig_pcst->Dio_past[xIdSignal_u8].stSignal_en)
            {
                stRestoreSignal_b = FALSE;
            }
            else
            {
                stRestoreSignal_b = TRUE;
            }
            /* Restore the signal state is stored when testpulse running */
            if(E_OK != rba_Msc_SetSigVal((uint8) xIdxMcuSignal_u16, stRestoreSignal_b))
            {
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_TSTIMPRSTR,
                                     RBA_IOEXTCJ950_E_MSC_SET_SIG);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
        }
    } /* end of if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15) && (xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG16)) */
    else
    {   /* requested powerstage is for out15 or 16 */
      xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNumber_u8];
        if(E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo, NULL_PTR))
        {
            /*Get the WR_OUT1516 register content from xWrOut1516State_uo and transmit*/
            if(E_NOT_OK != rba_Msc_SetCmdVal((xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo) ,
                                             (rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo )))
            {
                if(E_OK != rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo))
                {
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_TSTIMPRSTR,
                                         RBA_IOEXTCJ950_E_MSC_TX_FAILED);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
            }
            else
            {
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_TSTIMPRSTR,
                                     RBA_IOEXTCJ950_E_MSC_SETCMDVAL);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }

        } /* end of if(E_OK == rba_IoExtCj950_Prv_CmdErr_Analysis(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo)) */
        /* Restore the signal state is stored when testpulse running */
    }
    /* Free the extlib timer */
    (void)rba_IoExtLib_Timer_Free (rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId);
    /* Power stage number starts with zero */
    xPwrStgNumber_u8 --;
    /* Get the power stage array index */
    idxPwrStage_u8 = ((xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
    if(rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b != TRUE)
    {
        /* Update the stage flags -> clear Tstpls Run bit, set Diagrequest bit */
        SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
        rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8 &= (uint8)~RBA_IOEXTCJ950_STAGEFLAG_RUN;
        rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8 |= RBA_IOEXTCJ950_STAGEFLAG_DIAREQ;
        SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock
    }
    else
    {
        /* Update the stage flags -> clear Tstpls Run bit */
        SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
        rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8 &= (uint8)~RBA_IOEXTCJ950_STAGEFLAG_RUN;
        rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8 = RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID;
        /* Set Abort flag */
        rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8 |= RBA_IOEXTCJ950_STAGEFLAG_ABORT;
        SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock
        rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = FALSE;
    }
    /* Send the diag sequence for new data, since Testpulse phases are Completed or Failed */
    rba_IoExtCj950_Prv_SendDiagSequence();
}
/**
 ***************************************************************************************************
 * rba_IoExtCj950_Prv_Out1516_TpCallback
 *
 * Call Back function from Msc - sequence Wr_Out1516Tp to change the state of powerstage during the
 * execution of the testpulses
 *
 * rba_IoExtCJ950_Global.xSigServed_u16 : hold signalId whre the Testpulse executed
 *
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
void rba_IoExtCj950_Prv_Out1516_TpCallback(void)
{
    /* Signal ID for which testpulses are generated*/
    uint8 xIdSignal_u8 = rba_IoExtCj950_Prv_GlobalTstPulse_st.xServedSignalId_u8;
    SchM_Enter_rba_IoExtCj950_CoreLocalInt(); // Lock
    switch(rba_IoExtCj950_Out1516TstPlsSt_u8)
    {
        /* Testpulse Active state is set sucessfully for Out15 or Out16 */
        case RBA_IOEXTCJ950_OUT1516TP_ACTIVE:
        {
            //start timer
            if(E_OK != rba_IoExtLib_Timer_Start(rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId,
                                                &rba_IoExtCj950_TstPlsIdleState,
                                                (rba_IoExtCj950_Prv_PbConfig_pcst->
                                                        SignalConfig_pcast[xIdSignal_u8].tiActvTstTime_u32)))
            {
                rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                /* Testpulse Active phase is failed, so Restore the State of the Signal */
                rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_DIO_OUT1516_TP_CALLBACK,
                                     RBA_IOEXTCJ950_E_IOEXTLIB_TMRSTRT);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
        }
        break;
        /* Testpulse Idle state is set sucessfully for Out15 or Out16 */
        case RBA_IOEXTCJ950_OUT1516TP_IDLE:
        {
            //start timer
            if(E_OK != rba_IoExtLib_Timer_Start(rba_IoExtCj950_Prv_PbConfig_pcst->extLibTimerId,
                                                &rba_IoExtCj950_TstPlsRestore,
                                                (rba_IoExtCj950_Prv_PbConfig_pcst->
                                                        SignalConfig_pcast[xIdSignal_u8].tiIdleTstTime_u32)))
            {
                rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseAbort_b = TRUE;
                /* Testpulse Idle phase is failed, so Restore the State of the Signal */
                rba_IoExtCj950_TstPlsRestore();
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_DIO_OUT1516_TP_CALLBACK,
                                     RBA_IOEXTCJ950_E_IOEXTLIB_TMRSTRT);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
            rba_IoExtCj950_Out1516TstPlsSt_u8 = 0u;
        }
        break;
        default:
        break;
    } /* end of  switch(rba_IoExtCj950_Out1516TstPlsSt_u8) */
    SchM_Exit_rba_IoExtCj950_CoreLocalInt(); // Unlock
}
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif /* End of #if #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
#endif /* End of #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON) */

