/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Com$
* $Class_____:C$
* $Name______:Com_MainFunctionTx$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"
#ifdef COM_CANCELTRANSMITSUPPORT
#include "PduR_Com.h"
#endif
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/

/***************************************************************************************************
 Function name    : Com_MainFunctionTx
 Syntax           : void Com_MainFunctionTx(void)
 Description      : Service to perform the processing of the AUTOSAR COM transmission activities
                    that are not directly initiated by the calls from the RTE and PDU-R.
 Parameter        : void
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_MainFunctionTx(void)
{

#ifdef COM_TxIPduTimeOutNotify
    VAR(boolean, AUTOMATIC) Timeout_Flag;       /*Values it can hold COM_SET/COM_RESET*/
#endif /* #ifdef COM_TxIPduTimeOutNotify */
#ifdef COM_TxIPduNotification
    VAR(boolean, AUTOMATIC) Notify_Flag;        /*Values it can hold COM_SET/COM_RESET*/
#endif /* #ifdef COM_TxIPduNotification */
    VAR(boolean, AUTOMATIC) SendIPdu;
#if defined(COM_TxIPduTimeOut) || defined(COM_TxIPduNotification)
    VAR(uint8, AUTOMATIC)    TxConfirFlag;
#endif /* #if defined(COM_TxIPduTimeOut) || defined(COM_TxIPduNotification) */
    VAR(uint8, AUTOMATIC) MDT_Flag_u8;
    VAR(uint8, AUTOMATIC) LatestTransMode_u8;
    VAR(uint16_least, AUTOMATIC) Index_ui;
    Com_TxIpduConstPtrType TxIPduConstPtr;    /* Local pointer to hold tha address of the Tx ipdu static configuration */
    Com_TxIpduRamPtrType TxIpduRamPtr;        /* Local pointer to hold the address of the Tx ipdu status structure */

#ifdef COM_TxIPduTimeOutNotify
    Timeout_Flag = COM_RESET;   /*Initializing to COM_RESET*/
#endif /* #ifdef COM_TxIPduTimeOutNotify */
#ifdef COM_TxIPduNotification
    Notify_Flag = COM_RESET;    /*Initializing to COM_RESET*/
#endif /* #ifdef COM_TxIPduNotification */
    SendIPdu = COM_RESET;

    /* Start: Det */
    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_MainFunctionTx, COM_E_UNINIT)
    /* End: Det */

    if(Com_Uninit_Flag == COM_INIT)
    {

        /* START: Check the count, if the count has become 0 and if the transmission mode is
           Periodic/Mixed/Direct-N times then reset the time to the one configured */
        TxIPduConstPtr = &Com_TxIpdu[0];
        TxIpduRamPtr = &Com_TxIpduRam_s[0];

        for(Index_ui = 0; Index_ui < COM_NUM_TX_IPDU; Index_ui++)
        {
            /* Check if IPdu group is started */
            if(COM_CheckTxIPduStatus(Index_ui))
            {
                SchM_Enter_Com_TxIpduProtArea(MAINFUNCTIONTX);
                /* Handling if Tx timeout is enabled */
#if defined(COM_TxIPduTimeOut) || defined(COM_TxIPduNotification)
                /*Start: Tx Timeout Check*/
                /* TxConfirFlag = TxIpduRamPtr->Com_TxFlags.TxConfirFlag */
                TxConfirFlag = (uint8) Com_GetRamValue(TXIPDU,_CONFIR,TxIpduRamPtr->Com_TxFlags);
                if (TxConfirFlag == COM_SET)
                {
                    /* TxIpduRamPtr->Com_TxFlags.TxConfirFlag = COM_RESET */
                    Com_SetRamValue(TXIPDU,_CONFIR,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
#ifdef COM_TxIPduNotification
                    /* if(TxIPduConstPtr->txIPduFields.Signal_Processing == COM_DEFERRED) */
                    if(Com_GetValue(TXIPDU,_SIGPROC,TxIPduConstPtr->txIPduFields) == (uint8)COM_DEFERRED)
                    {
                        Notify_Flag = COM_SET;  /*Deffered Notification need to be called for this Ipdu*/

                    }
#endif /* #ifdef COM_TxIPduNotification */
                }

                /*Start: Tx Timeout Check*/
#ifdef COM_TxIPduTimeOut
                if(TxConfirFlag != COM_SET)
                {
                    /* if(TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag == COM_START) */
                    if (Com_GetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags) == COM_START)
                    {
                        /*Reduce Tick Timeout*/
                        if(TxIpduRamPtr->Com_TickTxTimeout != 0) /*Not to go less than ZERO */
                        {
                            --(TxIpduRamPtr->Com_TickTxTimeout); /*Decrement the Tick*/
                        }
                        if(TxIpduRamPtr->Com_TickTxTimeout == 0 )
                        {
                            /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_STOP */
                            Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint8)COM_STOP);
                            /*This Flag has to be set to START only in SendIpdu()i.e just before Sending IPDU*/

                            /*When there is Timeout we dont care the value of TxIpduRamPtr->Com_n, So RESETING it*/
                            /*If a transmission deadline monitoring timeout occurs before the N-Times
                            transmission is complete, the N-Times transmission shall be abandoned.*/
                            TxIpduRamPtr->Com_n = 0;

                            TxIpduRamPtr->Com_MinDelayTick = 0;

#ifdef COM_TxIPduTimeOutNotify
                            Timeout_Flag = COM_SET; /*Timeout Notification need to be called for this Ipdu*/
#endif /* #ifdef COM_TxIPduTimeOutNotify */

#ifdef COM_CANCELTRANSMITSUPPORT
                            /* If the Pdu is of TP type and cancel transmit is supported for this pdu */
                            if(Com_GetValue(TXIPDU,_ISLARGEDATAPDU,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE &&
                               Com_GetValue(TXIPDU,_ISCANCELTRANSMITSUPPORTED,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE)
                            {
                                /* Check is there ongoing transmission, then only call the cancel transmit */
                                if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET)
                                {
                                /* Timeout occurred cancel the ongoing transmission */
                                PduR_ComCancelTransmit(TxIPduConstPtr->PdurId);
                                }
                            }
#endif /* #ifdef COM_CANCELTRANSMITSUPPORT */

                        }
                    }
                }
#endif/* #ifdef COM_TxIPduTimeOut */
#endif /* #if defined(COM_TxIPduTimeOut) || defined(COM_TxIPduNotification) */

                /*End: Tx Timeout Check*/
                /* Decrement the MDT timer, if timer is not already zero and also Transmission is not blocked because of
                 * non receipt of Com_TxConfirmation().
                 */
                /* MDT_Flag_u8 = TxIpduRamPtr->Com_TxFlags.MDT_Flag */
                MDT_Flag_u8 = Com_GetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags);
                /* LatestTransMode_u8 = TxIpduRamPtr->Com_TransMode.LatestTransMode */
                LatestTransMode_u8 = Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode);
                /* Decrement the MDT timer, if timer is not already zero */
                if(TxIpduRamPtr->Com_MinDelayTick != 0)
                {
                    --TxIpduRamPtr->Com_MinDelayTick;
                }

                switch(LatestTransMode_u8)
                {
                case COM_TXMODE_DIRECT:
                    if(TxIpduRamPtr->Com_n_Tick_Tx != 0)
                    {
                        --TxIpduRamPtr->Com_n_Tick_Tx;
                    }
                    if(TxIpduRamPtr->Com_MinDelayTick == 0 )
                        /*This condition is for the DIRECT && N=0 && Triggered and Com_TriggerIPDUSend()*/
                    {
                        if( MDT_Flag_u8 == (uint8)COM_SET)
                        {
                            /*Call SendIpdu*/
                            SendIPdu = COM_SET;
                            /* Com_SendIpdu((PduIdType)Index_ui); */

                            /*This has to be RESET as soon as it is entered into this condition*/
                            /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_RESET */
                            Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);

                        }
                        else
                        {
#ifdef COM_TXPDU_DEFERREDPROCESSING
                            /* the first check is for event transmissions triggered from Com_SendSignal/Com_SendSignalGroup/Com_SendDynSignal/Com_TriggerIpduSend*/
                            if((TxIpduRamPtr->Com_n_Tick_Tx == 0) && (Com_GetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags) == (uint8)COM_SET))
                            {
                                /*Call SendIpdu*/ /*This Send IPDU is for Direct frames of MIXED mode*/
                                SendIPdu = COM_SET;
                                Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
                            }
                                /* Regular N-times transmission */
                            else if((TxIpduRamPtr->Com_n_Tick_Tx == 0) && (TxIpduRamPtr->Com_n != 0))
                            {
                                SendIPdu = COM_SET;
                                /*Call SendIpdu*/
                            }
                            else
                            {
                                /* Do nothing */
                            }
#else
							if((TxIpduRamPtr->Com_n_Tick_Tx == 0) && (TxIpduRamPtr->Com_n != 0))
							 {
							    SendIPdu = COM_SET;
							    /*Call SendIpdu*/
							 }
#endif/* #ifdef COM_TXPDU_DEFERREDPROCESSING */

                        }
                        if (TxIpduRamPtr->Com_n != 0)
                        {
                            if (TxIpduRamPtr->Com_n_Tick_Tx == 0)
                            {
                                TxIpduRamPtr->Com_n_Tick_Tx = TxIpduRamPtr->CurrentTxModePtr->RepetitionPeriodFact;

                            }
                        }

                    }
                    break;

                case COM_TXMODE_MIXED:

                    if(TxIpduRamPtr->Com_Tick_Tx != 0)
                    {
                        --TxIpduRamPtr->Com_Tick_Tx;

                    }

                    if(TxIpduRamPtr->Com_n_Tick_Tx != 0)
                    {
                        /*For the first load of the timer, the ticks should be decremented*/
                        --TxIpduRamPtr ->Com_n_Tick_Tx;
                    }
                    if(TxIpduRamPtr->Com_MinDelayTick == 0)
                    {
                        if(MDT_Flag_u8 == (uint8)COM_SET)
                        {
                            /*Call SendIpdu*/
                            SendIPdu = COM_SET;
                            /* Com_SendIpdu((PduIdType)Index_ui); */

                            /*This has to be RESET as soon as it is entered into this condition*/
                            /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_RESET */
                            Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
                        }
                        else
                        {
#ifdef COM_TXPDU_DEFERREDPROCESSING
                            /* the first check if for event transmissions triggered from Com_SendSignal/Com_SendSignalGroup/Com_SendDynSignal/Com_TriggerIpduSend*/
                            if((TxIpduRamPtr->Com_n_Tick_Tx == 0) && (Com_GetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags) == (uint8)COM_SET))
                            {
                                /*Call SendIpdu*/ /*This Send IPDU is for Direct frames of MIXED mode*/
                                SendIPdu = COM_SET;
                                Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
                            }
                            /* Regular N-times transmission */
                            else if((TxIpduRamPtr->Com_n_Tick_Tx == 0) && (TxIpduRamPtr->Com_n != 0))
#else
							if((TxIpduRamPtr->Com_n_Tick_Tx == 0) && (TxIpduRamPtr->Com_n != 0))
#endif /* #ifdef COM_TXPDU_DEFERREDPROCESSING */
                            {
                                SendIPdu = COM_SET;
                                /*Call SendIpdu*/ /*This Send IPDU is for Direct frames of MIXED mode*/
                                /* Com_SendIpdu((PduIdType)Index_ui); */

                            }
                            else
                            {
                                if((TxIpduRamPtr->Com_Tick_Tx == 0)&&(TxIpduRamPtr->Com_n == 0))
                                {
                                    SendIPdu = COM_SET;
                                    /*Call SendIpdu*/ /*This Send IPDU is for Periodic Frames of MIXED mode */
                                    /* Com_SendIpdu((PduIdType)Index_ui); */
                                }
                            }

                        }
                        if (TxIpduRamPtr->Com_n != 0)
                        {
                            if (TxIpduRamPtr->Com_n_Tick_Tx == 0)
                            {
                                TxIpduRamPtr->Com_n_Tick_Tx = TxIpduRamPtr->CurrentTxModePtr->RepetitionPeriodFact;

                            }
                        }

                    }/*if(Com_MinDelayTick[Index_ui] == 0)*/

                    else
                    {
                        if((TxIpduRamPtr->Com_Tick_Tx == 0) && (TxIpduRamPtr->Com_n == 0))
                        {
                            /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_RESET */
                            Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,(uint8)COM_SET);  /*Usecase diagram 5b in */
                        }
                    }
                    if(TxIpduRamPtr->Com_Tick_Tx == 0)
                    {
                        /* FC_VariationPoint_START */
#ifdef COM_TXPDU_TIMEPERIOD_VIA_CALIBRATION
                        TxIpduRamPtr->Com_Tick_Tx = COM_getTxIPduCyclePeriod(Index_ui);
#else
                        /* FC_VariationPoint_END */
                        TxIpduRamPtr->Com_Tick_Tx = Com_UpdateComTickTx_TMS(TxIpduRamPtr->CurrentTxModePtr);
                        /* FC_VariationPoint_START */
#endif /* #ifdef COM_TXPDU_TIMEPERIOD_VIA_CALIBRATION */
                        /* FC_VariationPoint_END */
                    }
                    break;

                case COM_TXMODE_NONE:
#ifdef COM_TXPDU_DEFERREDPROCESSING
                    /* This part of code is executed when Com_TriggerIpduSend triggers transmission from NONE Ipdus */
                    if(Com_GetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags) == (uint8)COM_SET)
                    {
                        if(TxIpduRamPtr->Com_n_Tick_Tx != 0)
                        {
                            TxIpduRamPtr->Com_n_Tick_Tx--;
                        }
                        if(TxIpduRamPtr->Com_n_Tick_Tx == 0)
                        {
                            /* Trigger transmission for Ipdu */
                            SendIPdu = COM_SET;
                        }
                        /* Reset the flag */
                        Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
                    }
#endif /* #ifdef COM_TXPDU_DEFERREDPROCESSING */
                    break;

                case COM_TXMODE_PERIODIC:

                    if(TxIpduRamPtr->Com_Tick_Tx != 0)
                    {
                        --TxIpduRamPtr->Com_Tick_Tx;
                    }
                    if(TxIpduRamPtr->Com_MinDelayTick == 0 )
                    {
                        if (MDT_Flag_u8 == (uint8)COM_SET)
                        {
                            /*This condition is for the DIRECT && N=0 && Triggered and Com_TriggerIPDUSend()*/
                            /*Call SendIpdu*/
                            SendIPdu = COM_SET;

                            /*This has to be RESET as soon as it is entered into this condition*/
                            /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_RESET */
                            Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);

                        }
                        /* the first check if for event transmissions triggered from Com_SendSignal/Com_SendSignalGroup/Com_SendDynSignal/Com_TriggerIpduSend*/
                        else
                        {
                            if(TxIpduRamPtr->Com_Tick_Tx == 0 )
                            {
                                SendIPdu = COM_SET;
                                /*Call SendIpdu*/ /*This Send IPDU is for Periodic Frames */
                            }
#ifdef COM_TXPDU_DEFERREDPROCESSING
                            /* This part of code is executed when Com_TriggerIpduSend triggers transmission from Periodic Ipdus */
                            else if(Com_GetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags) == (uint8)COM_SET)
                            {
                                if(TxIpduRamPtr->Com_n_Tick_Tx != 0)
                                {
                                    TxIpduRamPtr->Com_n_Tick_Tx--;
                                }
                                if(TxIpduRamPtr->Com_n_Tick_Tx == 0)
                                {
                                    /* Trigger transmission for Ipdu */
                                    SendIPdu = COM_SET;
                                }
                                /* Reset the flag */
                                Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
                            }
                            else
                            {

                            }
#endif /* #ifdef COM_TXPDU_DEFERREDPROCESSING */
                        }
                    }
                    else
                    {
                        if( TxIpduRamPtr->Com_Tick_Tx == 0 )
                        {
                            /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_RESET */
                            Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,(uint8)COM_SET);  /*Usecase diagram 5b in */
                        }
                    }
                    /*the Timer is started only if the timer is already not running */
                    if( TxIpduRamPtr->Com_Tick_Tx == 0)
                    {
                        /*For the first load of the timer, the ticks should be decremented*/
                        /* FC_VariationPoint_START */
#ifdef COM_TXPDU_TIMEPERIOD_VIA_CALIBRATION
                        TxIpduRamPtr->Com_Tick_Tx = COM_getTxIPduCyclePeriod(Index_ui);
#else
                        /* FC_VariationPoint_END */
                        TxIpduRamPtr ->Com_Tick_Tx = Com_UpdateComTickTx_TMS(TxIpduRamPtr->CurrentTxModePtr);
                        /* FC_VariationPoint_START */
#endif /* #ifdef COM_TXPDU_TIMEPERIOD_VIA_CALIBRATION */
                        /* FC_VariationPoint_END */
                    }
                    break;
                default:
                    break;
                }
                SchM_Exit_Com_TxIpduProtArea(MAINFUNCTIONTX);

                /*Check if Timeout Notification function need to be called */
#ifdef COM_TxIPduTimeOutNotify
                if(Timeout_Flag == COM_SET)
                {
                    Timeout_Flag = COM_RESET; /*Reseting the Timeout_Flag*/
                    /* Call Ipdu Error Notification if configured
                     * This generated function will call the timeout notification callback functions of all signals and
                     * signal groups within this IPdu.
                     */
                    if(TxIPduConstPtr->TimeOutNotification_Cbk != NULL_PTR)
                    {
                        TxIPduConstPtr->TimeOutNotification_Cbk();
                    }
                }

#endif /* #ifdef COM_TxIPduTimeOutNotify */

#ifdef COM_TxIPduNotification
                /*Check if Deffered Notification function need to be called */
                if(Notify_Flag == COM_SET)
                {
                    Notify_Flag = COM_RESET;    /*Reseting the Notify_Flag*/

                    /* Notification callback function for IPDU.
                     * This function is generated through code generator.
                     * Individual signal and signal group notifications functions are called from within this function.
                     * If IPDU has configured TX notification callback funcion, this function
                     * is also called from the generated function
                     */
                    if(TxIPduConstPtr->Notification_Cbk != NULL_PTR)
                    {
                        TxIPduConstPtr->Notification_Cbk();
                    }
                }
#endif /* #ifdef COM_TxIPduNotification */

                /* Send the IPdu , if there has been a condition for the same */
                if ( SendIPdu == COM_SET)
                {
                    /* All unused flags are reset here */
                    Com_SendIpduInfo sendIpduFlag_u16 = {0,0,0,0,0,0};
                    /* RESET the flag, as this IPdu is triggered from the cyclic task */
                    /* TxIpduRamPtr->Com_TxFlags.EvenTriggeredTx = COM_RESET */
                    Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
                    SendIPdu = COM_RESET;
                    /* The bit field is loaded as below
                     * 1. Call is from proc function,so COM_RESET
                     * 2. No mode change happens from Com_mainfunctionTx ,so COM_FALSE
                     * 3. Signal transfer property information is not used, so COM_FALSE
                     * 4. Timeout monitoring is done for PERIODIC and MIXED frames.
                     * */
                    sendIpduFlag_u16.isEventTrig     =  COM_FALSE;
#ifdef COM_TxIPduTimeOut
                    /* MODE is PERIODIC or MIXED and timeout factor is configured */
                    if(((LatestTransMode_u8 & COM_TXMODE_MIXED)>0)&& (TxIPduConstPtr->Timeout_Fact != 0))
                    {
                        sendIpduFlag_u16.isTimeoutReq = COM_TRUE;
                    }
#endif
                    /* In case of Tp large pdu: If already a transmission request has been place, then do not trigger new request
                     * In case of Normal pdu: Then this flag will never be set, so always Com_SendIpdu() will be called */
                    if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags) != (uint8)COM_SET)
                    {
                        Com_SendIpdu((PduIdType)Index_ui,sendIpduFlag_u16);
                    }
                }
            } /* end of IPdu group started check */

            TxIPduConstPtr++ ;
            TxIpduRamPtr++;

        } /* end of for loop */

    }
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_START */

/***************************************************************************************************
 Function name    : Com_IsTxScheduled
 Syntax           : boolean Com_MainFunctionTx(ComTxPduId)
 Description      : this function checks whether the Tx frame is scheduled to be sent in the coming cycle
 To Be considered before using this function
 --------------------------------------------
 1. this function shall be used for only Periodic type Ipdu and not for other Pdu types

When Com_IsTxScheduled is called in different task cycle as compared to Com_mainfucntionTx:
In this scenario, the API signature is changed and an additional parameter is to be passed by the caller.
Tb : Time raster of Com_mainfunctionTx
Tc : Time raster of caller of Com_IsTxScheduled

Time raster passed by the caller is in ms, hence the ticks are converted into time in ms,
Multiplying ticks by Tb will serve the purpose.
After the conversion, the value hence obtained,is remaining time for Ipdu transmission in ms

There are three cases observed in this scenario, presented below
Case 1: (Tb = Tc)
If Com_IsTxScheduled is called in the same raster as Com_mainfunctionTx,
then if Remaining time is greater than Caller time, the caller can wait for another raster to update IPdu data.
else Ipdu data update can happen in current raster.

Case 2: (Tb < Tc)
If Com_IsTxScheduled is called slower than Com_mainfunctionTx,
then if Remaining time is greater than Caller time, the caller can wait for another raster to update IPdu data.
else Ipdu data update can happen in current raster.

Case 3: (Tb > Tc)
If Com_IsTxScheduled is called faster than Com_mainfunctionTx,
Here the Com internal ticks would not have enough resolution to acknowledge the last raster before transmission.
Hence when the Com ticks reach value 1, the caller can do Ipdu data update in the current raster.

Scenarios analysed:
1. For 10ms frame, the Com_Tick_Tx will be always 1 as the com_mainfunction_tx (function above) loads the
value at the end of the function. hence the If condition will fail and function will always return TRUE
2. For >10ms frame, the Com_Tick_Tx will never have 0 value as the value is loaded at the end of the
Com_Mainfunction_Tx. When the Tick value becomes 1, this function will return true and SCL processing
will happen.
3. for >10ms Frame, if minimum delay is configured, then whever the value of Mindelay is 1, this function
will return TRUE as the frame can have request for transmission and the next transmission criteria of minimum delay
will be over in the subsequent call of mainfunction_Tx (min delay becomes 0 and can have any transmission based on signal
or transmission mode)
4. For any Cycletime Frame, if they have transmission mode change enabled (COM_TMS_VARIABLE) then
this function will return TRUE always to be on the safer side.



 Parameter        : ComTxPduId
 ComCallerTaskCycle , this parameter is the value of caller's task cycle in ms.
 i.e : if the Caller is in 1ms, then the ComCallerTaskCycle = 1
 Return value     : boolean
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
#ifndef COM_TXSCHEDULED_DIFF_TIMEBASE
FUNC(boolean, COM_CODE) Com_IsTxScheduled(VAR(PduIdType, AUTOMATIC) ComTxPduId)
#else
        FUNC(boolean, COM_CODE) Com_IsTxScheduled(VAR(PduIdType, AUTOMATIC) ComTxPduId, VAR(uint16, AUTOMATIC)ComCallerTaskCycle)
#endif
        {
    VAR(boolean, AUTOMATIC) IsTxScheduled ;
    Com_TxIpduRamPtrType TxIpduRamPtr;
#ifdef COM_TXSCHEDULED_DIFF_TIMEBASE
    VAR(uint16, AUTOMATIC) ticksinMs_u16 ;
#endif

    IsTxScheduled = COM_TRUE;
    TxIpduRamPtr = &Com_TxIpduRam_s[ComTxPduId];

#ifdef COM_TXSCHEDULED_DIFF_TIMEBASE
    /* The ticks are multiplies by the time in ms to get the remaining time in ms
     * Time base is multiplied by 1000, to get the time value in ms.(i.e 1ms = 1)
     * */
    ticksinMs_u16 = ((TxIpduRamPtr->Com_Tick_Tx)*((uint16)(COM_TX_TIME_BASE * 1000)));
#endif

   /* if the Pdu has varied Transmission mode, then it is safe to return TRUE always */
   /* as Transmission mode selecion happens based on the signal filter algo and if the  */
   /* function returns true at wrong time there could be chances that the signal update */
   /* could be missed and transmission mode cannot happen (Autosar Com Use case 3)      */
   /* This check has to the first check as this has the highest priority */
    /* this part checks whether the configured Pdu is Periodic and it is scheduled to be Transmitted in the coming cycle */
#ifdef COM_TXSCHEDULED_DIFF_TIMEBASE
    /* In normal scenario, it is not intended that caller of Com_IsTxScheduled is called in lesser task cycle than Com_MainfunctionTx
     * But if this is the case, then Com_IsTxScheduled returns true when TxIpduRamPtr->Com_Tick_Tx = 2, 1 or 0,
     * Hence Caller has to update the data a few cycles earlier */
    if (ComCallerTaskCycle < (uint16)(COM_TX_TIME_BASE * 1000))
#endif
    {
        /* if(TxIpduRamPtr->Com_TransMode.LatestTransMode == COM_TXMODE_PERIODIC) */
        if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) == (uint8)COM_TXMODE_PERIODIC) && (TxIpduRamPtr->Com_Tick_Tx > 1 ) )
        {
            IsTxScheduled = COM_FALSE;
        }
        else
        {
            IsTxScheduled = COM_TRUE;
        }
    }
#ifdef COM_TXSCHEDULED_DIFF_TIMEBASE
    else
    {
        /* if(TxIpduRamPtr->Com_TransMode.LatestTransMode == COM_TXMODE_PERIODIC) */
        if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) == (uint8)COM_TXMODE_PERIODIC) && (ticksinMs_u16 > ComCallerTaskCycle ) )

        {
            IsTxScheduled = COM_FALSE;
        }
        else
        {
            IsTxScheduled = COM_TRUE;
        }
    }
#endif
return IsTxScheduled;
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_END */

#ifdef COM_PROVIDE_IPDU_STATUS
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/***************************************************************************************************
 Function name    : COM_ProvideTxIpduStatus
 Syntax           : boolean COM_ProvideTxIpduStatus(PduId)
 Description      : The service COM_ProvideRxIpduStatus returns the status of Tx I-PDU referenced by PduId.
 Parameter        : PduId
 Return value     : boolean
 ***************************************************************************************************/
FUNC(boolean,COM_CODE) Com_ProvideTxIpduStatus(VAR(PduIdType, AUTOMATIC) PduId)
{
    boolean pduStatus_b;

    /* If the Pdu Id passed is not an Tx Ipdu Id, then status false is returned */
    pduStatus_b = (boolean)((PduId < COM_NUM_TX_IPDU) ?    (COM_CheckTxIPduStatus(PduId)): COM_FALSE);

    return(pduStatus_b);
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #ifdef COM_PROVIDE_IPDU_STATUS */


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00514070;CSCRM00892826;CSCRM00882158;CSCRM00878614;CSCRM00874884;CSCRM0
*   0880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00782409	[ComStd][COM] Support Callout out of an I-PDU callout, 
*   AR.4.0.3 [COM381], [COM346],...
*   CSCRM00792708	Com4.0: Porting AR4016.2.0 tasks into CI repo
*   CSCRM00781519	[Com 4.0] Provide missing features needed for GM-IOT
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
* 
* AR40.10.0.0; 1     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594522	[ComStd]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00587994	[Com4.0] Multi-Core Support
*   CSCRM00612067	[Com 4.0] Fix Errata 3815
*   CSCRM00587988	[COM40]Optimize of Com_Cfg_SchM.h_tpl
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00585613	[COM40]Generate correct symbolic names for ComSignal, 
*   ComSignalGroup and ComGroupSignal
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582024	[Com] oAW TypeSystem BugFix
*   CSCRM00584437	BugFix: [Com4.0] Fix problem with timing of Rx Timeout 
*   notification call
*   CSCRM00582034 [Com AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.9.0.0; 1     27.09.2013 KHS4KOR
*   CSCRM00559905	BMW 35up Ethernet Com Float support
*   CSCRM00568069	[ComStd] Add missing input actions to ComStd BAMF file
*   CSCRM00575409	[COM AR40]Com_IsTxScheduled  shall work properly if caller 
*   works in a different task as com_mainfunctiontx
*   CSCRM00574762	[Com] BMW35up Ethernet Com validation errors
*   CSCRM00577381	Com 4.0: fix errata 3677
* 
* AR40.9.0.0; 0     02.08.2013 BIJ4KOR
*   CSCRM00554354:[ComStd]Status der IPDU zurueckliefern um 
*   Teilnetzinformationen in den DSQ zu bekommen
* 
* $
*********************************************************************************************************
</BASDKey>*/
