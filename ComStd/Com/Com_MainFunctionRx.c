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
* $Name______:Com_MainFunctionRx$
* $Variant___:AR40.18.0.2$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"

/**************************************************************************************************/
/* defines                                                                                        */
/**************************************************************************************************/

#if (defined(COM_RxIPduTimeout) || defined(COM_RxSigUpdateTimeout) || defined(COM_RxSigGrpUpdateTimeout))
#define COM_LocalVarRequired
#endif

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_MainFunctionRx
 Syntax           : void Com_MainFunctionRx(void)
 Description      : Service to perform the processing of the AUTOSAR COM receive processing that
                    are not directly initiated by the calls from the RTE and PDU-R.
 Parameter        : void
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_MainFunctionRx(void)
{

    Com_RxIpduConstPtrType RxIPduConstPtr; /* Local pointer holds the address of Rx ipdu static configuration */
    Com_RxIpduRamPtrType RxIpduRamPtr;     /* Local pointer holds the address of Rx ipdu status structure */
#if defined (COM_RxIPduTimeout) || defined(COM_RxSigUpdateTimeout)
    Com_RxSigConstPtrType         RxSigConstPtr;
#endif /* #if defined (COM_RxIPduTimeout) || defined(COM_RxSigUpdateTimeout) */

#if (defined(COM_RxSigUpdateTimeout) || defined(COM_RxSigGrpUpdateTimeout))
    P2CONST(Com_SignalTimeoutInfo, AUTOMATIC, COM_APPL_CONST) SigTimeOutConfigPtr;
    P2VAR(uint16, AUTOMATIC, COM_APPL_DATA) SigTimeOutTicksPtr;
    VAR(uint16_least, AUTOMATIC) NoOfSigOrSigGrp_ui;
#endif/* #if (defined(COM_RxSigUpdateTimeout) || defined(COM_RxSigGrpUpdateTimeout)) */

#if defined(COM_RX_SIGNALGROUP) && defined(COM_RxIPduTimeout)
    Com_RxSigGrpConstPtrType RxSigGrpConstPtr;
#endif /* #if defined(COM_RX_SIGNALGROUP) && defined(COM_RxIPduTimeout) */

    VAR(uint16_least, AUTOMATIC) Idx_ui;
    VAR(uint16, AUTOMATIC)       rxTimeOutFact_u16;
#ifdef COM_LocalVarRequired
    VAR(uint16_least, AUTOMATIC) Idx_Sig_ui;
#endif
#if defined (COM_RxIPduDeferredProcessing) || defined (COM_RxIPduTimeout)
    VAR(uint8,AUTOMATIC) RxIndication_b;
#endif
#if defined COM_SIGNALGATEWAY || defined COM_SIGNALGROUPGATEWAY
    VAR(uint16_least, AUTOMATIC) l_NumOfGwSignalUpdtd_ui;
#endif /* #if defined COM_SIGNALGATEWAY || defined COM_SIGNALGROUPGATEWAY */
#ifdef COM_SIGNALGATEWAY
    Com_RxSigRamPtrType RxSigRamPtr;
#endif /* #ifdef COM_SIGNALGATEWAY */
#if defined COM_SIGNALGROUPGATEWAY && defined (COM_RX_SIGNALGROUP)
    Com_RxSigGrpRamPtrType RxSigGrpRamPtr;
#endif /* #ifdef COM_SIGNALGROUPGATEWAY */



    /* Start: Det */

    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_MainFunctionRx, COM_E_UNINIT)

    /* End: Det */

    if(Com_Uninit_Flag == COM_INIT)
    {
        RxIPduConstPtr = Com_RxIpdu;
        RxIpduRamPtr = Com_RxIpduRam_s;

        /* Note: Here dont take care of MDT as it is mentioned in Page number 54, of V2.1.5 */
        for(Idx_ui = 0; Idx_ui < COM_NUM_RX_IPDU; Idx_ui++)
        {
#if defined COM_SIGNALGATEWAY || defined COM_SIGNALGROUPGATEWAY
    l_NumOfGwSignalUpdtd_ui = 0;
#endif /* #if defined COM_SIGNALGATEWAY || defined COM_SIGNALGROUPGATEWAY */
            if(COM_CheckRxIPduStatus(Idx_ui))
                /*Check for Ipdu Group is Started/Stopped*/
            {
#if defined (COM_RxIPduDeferredProcessing) || defined (COM_RxIPduTimeout)
                /* RxIndication_b = RxIPduRamPtr ->RxFlags.RxIndicationFlag */
                RxIndication_b = Com_GetRamValue(RXIPDU,_INDICATION,RxIpduRamPtr ->RxFlags);
#endif
                /* if(RxIPduConstPtr->rxIPduFields.Signal_Processing == COM_IMMEDIATE) */
                if (Com_GetValue(RXIPDU,_SIGPROC,RxIPduConstPtr->rxIPduFields) == (uint8)COM_IMMEDIATE)
                {
                     /* For an Ipdu with Immediate Signal processing, the flag will be reset here */
                    /* RxIPduRamPtr ->RxFlags.RxIndicationFlag = COM_RESET */
                    Com_SetRamValue(RXIPDU,_INDICATION,RxIpduRamPtr ->RxFlags,(uint8)COM_RESET);
                }
#ifdef COM_RxIPduDeferredProcessing
                /* Check if the IPdu has configured signal processing as DEFERRED and
                 * check for the reception of the IPdu
                 */
                /* if((RxIndication_b!= COM_RESET)&&(RxIPduConstPtr->rxIPduFields.Signal_Processing == COM_IMMEDIATE)) */
                if ((RxIndication_b!= COM_RESET) && (Com_GetValue(RXIPDU,_SIGPROC,RxIPduConstPtr->rxIPduFields) != (uint8)COM_IMMEDIATE))
                {
                    PduInfoType pduInfoPtr_l;
                    /* Copy the data from IPdu buffer to another buffer
                     * This is required for data consistency as it is possible that IPdu buffer is updated
                     * by Com_RxIndication(), when it is being processed
                     * Since all the IPdus are processed sequentially, only one common buffer is sufficient
                     */
                    SchM_Enter_Com_RxPduBuffer();
                    Com_ByteCopy(Com_DeferredBuffer, RxIPduConstPtr->BuffPtr,RxIpduRamPtr->RxIPduLength);
                    /*Reset the flag after checking the flag
                     * In case of defered processing, the flag should be reset under protection */
                    /* RxIPduRamPtr ->RxFlags.RxIndicationFlag = COM_RESET */
                    Com_SetRamValue(RXIPDU,_INDICATION,RxIpduRamPtr ->RxFlags,(uint8)COM_RESET);
                    pduInfoPtr_l.SduDataPtr = Com_DeferredBuffer;
                    pduInfoPtr_l.SduLength = RxIpduRamPtr->RxIPduLength;
                    SchM_Exit_Com_RxPduBuffer();
                    Com_ProcessRxIPdu((PduIdType)Idx_ui, &pduInfoPtr_l);
                }
#endif /* #ifdef COM_RxIPduDeferredProcessing */
                /* Check if deadline monitoring is enabled for IpduGroup & configured for IPdu.
                 */
                if(COM_CheckRxIPduDMStatus(Idx_ui))
                {
#ifdef COM_RxIPduTimeout
                    /* FC_VariationPoint_START */
#ifdef COM_RXPDU_TIMEOUT_VIA_CALIBRATION
                    rxTimeOutFact_u16 = Com_GetRxIPduTimeoutCalibration((uint16)Idx_ui);
#else
                    /* FC_VariationPoint_END */
                    rxTimeOutFact_u16 = RxIPduConstPtr->Timeout_Fact;
                    /* FC_VariationPoint_START */
#endif /* #ifdef COM_RXPDU_TIMEOUT_VIA_CALIBRATION */
                    /* FC_VariationPoint_END */
                    if(RxIndication_b != COM_RESET)
                    {
                        /* Ipdu timeout factor is reloaded on reception of IPdu */
#if (COM_ENABLE_JITTERFLITER == STD_ON)
                        /* CC requirements:
                         * An extra cycle is added to the timeout value after a PDU has been received incase filter is ON
                         * Provides a chance incase of jitter( extra cycle is added in normal case and hence
                         if JITTERFILTER is enabled extra two cycles are added)
                         */
                        RxIpduRamPtr->RxTicks_u16 = (rxTimeOutFact_u16 == 0)? COM_RXTIMER_MAX :
                        (rxTimeOutFact_u16 + 2u);
#else
                        /* Extra cycle is added to prevent early timeouts */
                        RxIpduRamPtr->RxTicks_u16 = (rxTimeOutFact_u16 == 0)? COM_RXTIMER_MAX :
                        (rxTimeOutFact_u16 + 1u);
#endif /* #ifdef COM_ENABLE_JITTERFLITER */
                    }
                    /* If timeout is disabled for an IPdu (either ComTimeOutFactor or ComFirstTimeOutFactor) then
                     * RxTicks will be loaded with COM_RXTIMER_MAX(0xFFFF)
                     * Reduce Tick Timeout
                     */
                    SchM_Enter_Com_RxSigBuff(MAINFUNCTIONRX);
                    if((RxIpduRamPtr->RxTicks_u16 != 0) && (RxIpduRamPtr->RxTicks_u16 != COM_RXTIMER_MAX))
                        /*Not to go less than ZERO */
                    {
                        --RxIpduRamPtr->RxTicks_u16;
                    }
                    /* IPDU has timed out */
                    if (RxIpduRamPtr->RxTicks_u16 == 0x00)
                    {
                        /* Reload the timer upon upon time out */
                        RxIpduRamPtr->RxTicks_u16 = rxTimeOutFact_u16;
                        /* Set the signal flags to indicate timeout
                         * When the signal is read using function Com_ReceiveSignal() , if signal is timed out then
                         * either previous value or init value is returned based on the action configured
                         */
                        RxSigConstPtr = &Com_RxSig[RxIPduConstPtr->RxSigId_Index];
#ifdef COM_SIGNALGATEWAY
                        RxSigRamPtr      = &Com_RxSignalFlag[RxIPduConstPtr->RxSigId_Index];
#endif /* #ifdef COM_SIGNALGATEWAY */
                        for (Idx_Sig_ui = RxIPduConstPtr->No_Of_Sig_Ref; Idx_Sig_ui !=0; Idx_Sig_ui--)
                        {
                            /* Signal with update-bit have seperate timeout handling
                             * Signals without update-bit are marked as timed out, when IPdu times out.
                             */
#ifdef COM_RxSigUpdateBit
                            /* if(RxSigConstPtr->General.UpdBitConf != COM_FALSE) */
                            if(Com_GetValue(GEN,_UPDBITCONF,RxSigConstPtr->General) == COM_FALSE)
#endif
                            {
                                /* Now check if the RxTimeout Substitution is = REPLACE */
                                /*if(RxSigConstPtr->rxSignalFields.DataTimeoutType)*/
                                if(Com_GetValue(RXSIG,_TOACTION,RxSigConstPtr->rxSignalFields))
                                {
                                /* FC_VariationPoint_START */
#ifdef COM_RXSIG_FLOAT64SUPP
                                    /* if(RxSigConstPtr->General.Type == COM_FLOAT64) */
                                    if(Com_GetValue(GEN,_TYPE,RxSigConstPtr->General) == COM_FLOAT64)
                                    {
                                        /* For float64 signals, RxSigConstPtr->Init_Val holds index to float array holding init values.*/
                                        Com_SigType_f64[RxSigConstPtr->SigBuff_Index] = Com_getfloat64InitValue(RxSigConstPtr->Init_Val);
                                    }
                                    else
#endif /* #ifdef COM_RXSIG_FLOAT64SUPP */
                                    {
                                    /* FC_VariationPoint_END */
                                        Com_UpdateRxSignalBuffer(RxSigConstPtr,RxSigConstPtr->Init_Val);
                                    /* FC_VariationPoint_START */
                                    }
                                    /* FC_VariationPoint_END */
                                }
#ifdef COM_SIGNALGATEWAY
/* This part of code updates the Rx Gateway queue If the signal/Ipdu is timed out */
    if(Com_GetValue(RXSIG,_ISGWSIG,RxSigConstPtr->rxSignalFields) != COM_FALSE)
    {
/* If the signal is updated after the last call of Com_MainfunctionRouteSignals because of the Ipdu Timeout
        * 1. The fill bit per signal has to be set
        * 2. Queue entry has to be done for the signal
* For the further receptions of the signal, Queue and signal fill bit are not set */
        Com_SetRamValue(RXSIG,_SIGNALFILLBIT,RxSigRamPtr ->rxSigRAMFields,(uint8)COM_TRUE);
        /* This counter will tell if any signals in the Ipdu are updated */
        l_NumOfGwSignalUpdtd_ui++;
    }
#endif /* #ifdef COM_SIGNALGATEWAY */
                            }
                            RxSigConstPtr++;
#ifdef COM_SIGNALGATEWAY
                            RxSigRamPtr++;
#endif /* #ifdef COM_SIGNALGATEWAY */
                        }
#ifdef COM_RX_SIGNALGROUP
                        /* Set the signal group flags to indicate timeout
                         * When the signal group is read using function Com_ReceiveSignalGroup(), if signal group is timed
                         * out then either previous value or init value is returned based on the action configured
                         */
                        SchM_Enter_Com_RxGrpSigSecBuff();
                        RxSigGrpConstPtr = &Com_RxSigGrp[RxIPduConstPtr->FirstRxSigGrp_Index];
#ifdef COM_SIGNALGROUPGATEWAY
                        RxSigGrpRamPtr   = &Com_RxSignalGrpFlag[RxIPduConstPtr->FirstRxSigGrp_Index];
#endif /* #ifdef COM_SIGNALGROUPGATEWAY */
                        for (Idx_Sig_ui = (uint32)RxIPduConstPtr->No_Of_SigGrp_Ref; Idx_Sig_ui != 0; Idx_Sig_ui--)
                        {
                            /* Signal Groups with update-bit have seperate timeout handling
                             * Signal Groups without update-bit are marked as timed out, when IPdu times out.
                             */
#ifdef COM_RxSigGrpUpdateBit
                            /* if(RxSigGrpConstPtr->rxSignalGrpFields.UpdBitConf != COM_FALSE) */
                            if(Com_GetValue(RXSIGGRP,_UPDBITCONF,RxSigGrpConstPtr->rxSignalGrpFields) == COM_FALSE)
#endif
                            {
                                /* Mark the signal group without update-bit as times out */
                                /* if (RxSigGrpConstPtr ->rxSignalGrpFields.DataTimeoutType != (uint8)COM_NONE) */
                                if (Com_GetValue(RXSIGGRP,_TOACTION,RxSigGrpConstPtr ->rxSignalGrpFields)!= (uint8)COM_NONE)
                                {
                                    Com_RxGrpSigConstPtrType RxGrpSigConstPtr; /* Local pointer to Rx GroupSignal configuration */
                                    uint16_least Idx_GrpSig_ui ;


                                    /* At timeout,Replace group signals in the signal group with Initial values */
                                    RxGrpSigConstPtr= &Com_RxGrpSig[RxSigGrpConstPtr->FirstGrpSig_Index];
                                    for(Idx_GrpSig_ui = (uint32)RxSigGrpConstPtr->No_Of_GrpSig; Idx_GrpSig_ui !=0;Idx_GrpSig_ui--)
                                    {
                                    /* FC_VariationPoint_START */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
                                        /* if(RxGrpSigConstPtr->rxGrpSigFields.Type == COM_FLOAT64) */
                                        if(Com_GetValue(RXGRPSIG,_TYPE,RxGrpSigConstPtr->rxGrpSigFields) == COM_FLOAT64)
                                        {
                                            /* For float64 signals, RxNewVal_Sig holds index to float array holding init values.*/
                                            Com_SecondRxGrpSigType_f64[RxGrpSigConstPtr->RxGrpSigBuff_Index] = Com_getfloat64InitValue(RxGrpSigConstPtr->Init_Val);
                                        }
                                        else
#endif/* #ifdef COM_RXGRPSIG_FLOAT64SUPP*/
                                        {
                                        /* FC_VariationPoint_END */
                                            /* Set the signal with Init value as signal timed out */
                                            Com_UpdateRxGroupSignalSecondBuffer(RxGrpSigConstPtr,RxGrpSigConstPtr->Init_Val);
                                        /* FC_VariationPoint_START */
                                        }
                                        /* FC_VariationPoint_END */
                                        RxGrpSigConstPtr++;
                                    }
                                }
#ifdef COM_SIGNALGROUPGATEWAY
/* This part of code updates the Rx Gateway queue If the signal group is to be updated into signalgroup buffer by one of the below means
     * 1. Reception of Ipdu and thereby signal update after update bit processing
     */
    if(Com_GetValue(RXSIGGRP,_ISGWSIGGRP,RxSigGrpConstPtr->rxSignalGrpFields) != COM_FALSE)
    {
/* If the signal is recieved first time after the last call of Com_MainfunctionRouteSignals then
        * 1. The fill bit per signal has to be set
        * 2. Queue entry has to be done for the signal
* For the further receptions of the signal, Queue and signal fill bit are not set */
        Com_SetRamValue(RXSIGGRP,_SIGNALFILLBIT,RxSigGrpRamPtr->rxSigGrpRAMFields,(uint8)COM_TRUE);
        /* This counter will tell if any signals in the Ipdu are updated */
        l_NumOfGwSignalUpdtd_ui++;
    }
#endif /* #ifdef COM_SIGNALGROUPGATEWAY */
                            }
                            RxSigGrpConstPtr++;
#ifdef COM_SIGNALGROUPGATEWAY
                            RxSigGrpRamPtr++;
#endif /* #ifdef COM_SIGNALGROUPGATEWAY */
                        }
                        SchM_Exit_Com_RxGrpSigSecBuff();

#endif /* #ifdef COM_RX_SIGNALGROUP */
#ifdef COM_RxIPduTimeoutNotify
                        /* Call the notification function for IPDU, signals & signal groups (without update-bit) */
                        if (RxIPduConstPtr->TimeOutNotification_Cbk != NULL_PTR)
                        {
                            /* The following function is generated function in com_cfg.c file
                             * This function calls the error notification functions of IPDU, signals & signal groups
                             * (without update-bit)
                             */
                            RxIPduConstPtr->TimeOutNotification_Cbk();
                        }
#endif /* #ifdef COM_RxIPduTimeoutNotify */

                    } /* if (RxIpduRamPtr->RxTicks_u16 == 0x00) */
                    SchM_Exit_Com_RxSigBuff(MAINFUNCTIONRX);
#endif /* #ifdef COM_RxIPduTimeout */

                    /* Start timeout monitoring for signals with update-bit */
#ifdef COM_RxSigUpdateTimeout
                    /* Handle time out for signals with update-bit */
                    /* Do further processing only if this number is non zero */
                    if (RxIPduConstPtr->SignalTimeout_Ref != NULL_PTR)
                    {
                        /* Get the number of signals with update-bit & configured timeout , within this IPDU */
                        NoOfSigOrSigGrp_ui = RxIPduConstPtr->SignalTimeout_Ref->numWithUpdateBit;
                        /* Initialise pointer to Com_SignalTimeoutInfo */
                        SigTimeOutConfigPtr = RxIPduConstPtr->SignalTimeout_Ref->TimeoutInfo_Ref;
                        /* Initialise pointer to timer */
                        SigTimeOutTicksPtr = RxIPduConstPtr->SignalTimeout_Ref->TimeoutTicks_p;
                        SchM_Enter_Com_RxSigToTicks();
                        for (Idx_Sig_ui = NoOfSigOrSigGrp_ui; Idx_Sig_ui != 0;
                                Idx_Sig_ui--)
                        {
                            RxSigConstPtr = &Com_RxSig[SigTimeOutConfigPtr->SigId];
#ifdef COM_SIGNALGATEWAY
                            RxSigRamPtr      = &Com_RxSignalFlag[SigTimeOutConfigPtr->SigId];
#endif /* #ifdef COM_SIGNALGATEWAY */

                            /* Decrement the timer , if time out is enabled
                             * If FirstTimeOut for signal is disabled then timer will be loaded with COM_RXTIMER_MAX
                             * (0xFFFF).
                             * Hence do not decrement the timer if timer is 0xFFFF.
                             */
                            if (((*SigTimeOutTicksPtr) != 0) && ((*SigTimeOutTicksPtr) != COM_RXTIMER_MAX))
                            {
                                --(*SigTimeOutTicksPtr);
                            }
                            /* Signal has timed out */
                            if ((*SigTimeOutTicksPtr) == 0x00)
                            {
                                /* Reload the timer */
                                (*SigTimeOutTicksPtr) = SigTimeOutConfigPtr->Timeout;
                                /* Now check if the RxTimeout Substitution is = REPLACE */
                                /*if(RxSigConstPtr->rxSignalFields.DataTimeoutType)*/
                                if(Com_GetValue(RXSIG,_TOACTION,RxSigConstPtr->rxSignalFields))
                                {
                                /* FC_VariationPoint_START */
#ifdef COM_RXSIG_FLOAT64SUPP
                                    /* if(RxSigConstPtr->General.Type == COM_FLOAT64) */
                                    if(Com_GetValue(GEN,_TYPE,RxSigConstPtr->General) == COM_FLOAT64)
                                    {
                                        /* For float64 signals, RxSigConstPtr->Init_Val holds index to float array holding init values.*/
                                        Com_SigType_f64[RxSigConstPtr->SigBuff_Index] = Com_getfloat64InitValue(RxSigConstPtr->Init_Val);
                                    }
                                    else
#endif /* #ifdef COM_RXSIG_FLOAT64SUPP*/
                                    {
                                    /* FC_VariationPoint_END */
                                        /* Set the signal with Init value as signal timed out */
                                        Com_UpdateRxSignalBuffer(RxSigConstPtr,RxSigConstPtr->Init_Val);
                                    /* FC_VariationPoint_START */
                                    }
                                    /* FC_VariationPoint_END */
                                }
#ifdef COM_RxUpdateTimeoutNotify
                                /*if signal has timed out,Call the timeout notification for the signal */
                                if (SigTimeOutConfigPtr->TimeOutNotification_Cbk != NULL_PTR)
                                {
                                    SigTimeOutConfigPtr->TimeOutNotification_Cbk();
                                }
#endif /* #ifdef COM_RxUpdateTimeoutNotify */
#ifdef COM_SIGNALGATEWAY
/* This part of code updates the Rx Gateway queue If the signal/Ipdu is timed out */
    if(Com_GetValue(RXSIG,_ISGWSIG,RxSigConstPtr->rxSignalFields) != COM_FALSE)
    {
/* If the signal is updated after the last call of Com_MainfunctionRouteSignals because of the signal timeout
        * 1. The fill bit per signal has to be set
        * 2. Queue entry has to be done for the signal
* For the further receptions of the signal, Queue and signal fill bit are not set */
        Com_SetRamValue(RXSIG,_SIGNALFILLBIT,RxSigRamPtr ->rxSigRAMFields,(uint8)COM_TRUE);
        /* This counter will tell if any signals in the Ipdu are updated */
        l_NumOfGwSignalUpdtd_ui++;
    }
#endif /* #ifdef COM_SIGNALGATEWAY */
                            }

                            SigTimeOutConfigPtr++;
                            SigTimeOutTicksPtr++;
                        }/* End for loop */
                        SchM_Exit_Com_RxSigToTicks();
                    }/* if (NoOfSigOrSigGrp_ui != 0) */
#endif /* #ifdef COM_RxSigUpdateTimeout */

                    /* Start timeout monitoring for signal groups with update-bit */
#ifdef COM_RxSigGrpUpdateTimeout
                    /* Handle time out for signal groups with update-bit */
                    /* Do further processing only if this number is non zero */
                    if (RxIPduConstPtr->SignalGrpTimeout_Ref != NULL_PTR)
                    {
                        /* Get the number of signal groups with update-bit & configured timeout, within this IPDU */
                        NoOfSigOrSigGrp_ui = RxIPduConstPtr->SignalGrpTimeout_Ref->numWithUpdateBit;
                        /* Initialise pointer to Com_SignalTimeoutInfo */
                        SigTimeOutConfigPtr = RxIPduConstPtr->SignalGrpTimeout_Ref->TimeoutInfo_Ref;
                        /* Initialise pointer to timer */
                        SigTimeOutTicksPtr = RxIPduConstPtr->SignalGrpTimeout_Ref->TimeoutTicks_p;
                        SchM_Enter_Com_RxSigGrpToTicks();
                        for (Idx_Sig_ui = NoOfSigOrSigGrp_ui; Idx_Sig_ui != 0;
                                Idx_Sig_ui--)
                        {
                            /* Decrement the timer , if time out is enabled
                             * If FirstTimeOut for signal group is disabled then timer will be loaded with COM_RXTIMER_MAX
                             * (0xFFFF).
                             * Hence do not decrement the timer if timer is 0xFFFF.
                             */
                            if (((*SigTimeOutTicksPtr) != 0) && ((*SigTimeOutTicksPtr) != COM_RXTIMER_MAX))
                            {
                                --(*SigTimeOutTicksPtr);
                            }
                            /* Signal group has timed out */
                            if ((*SigTimeOutTicksPtr) == 0x00)
                            {
                                /* Reload the timer */
                                (*SigTimeOutTicksPtr) = SigTimeOutConfigPtr->Timeout;
                                /* if (Com_RxSigGrp[SigTimeOutConfigPtr->SigId].rxSignalGrpFields.DataTimeoutType != (uint8)COM_NONE) */
                                if (Com_GetValue(RXSIGGRP,_TOACTION,Com_RxSigGrp[SigTimeOutConfigPtr->SigId].rxSignalGrpFields) != (uint8)COM_NONE)
                                {
                                    Com_RxGrpSigConstPtrType RxGrpSigConstPtr; /* Local pointer to Rx GroupSignal configuration */
                                    uint16_least Idx_GrpSig_ui ;

                                    SchM_Enter_Com_RxGrpSigSecBuff();
                                    /* At timeout,Replace group signals in the signal group with Initial values */
                                    RxGrpSigConstPtr= &Com_RxGrpSig[Com_RxSigGrp[SigTimeOutConfigPtr->SigId].FirstGrpSig_Index];
                                    for(Idx_GrpSig_ui = (uint32)Com_RxSigGrp[SigTimeOutConfigPtr->SigId].No_Of_GrpSig; Idx_GrpSig_ui !=0;Idx_GrpSig_ui--)
                                    {
                                    /* FC_VariationPoint_START */
#ifdef COM_RXGRPSIG_FLOAT64SUPP
                                        /* if(RxGrpSigConstPtr->rxGrpSigFields.Type == COM_FLOAT64) */
                                        if(Com_GetValue(RXGRPSIG,_TYPE,RxGrpSigConstPtr->rxGrpSigFields) == COM_FLOAT64)
                                        {
                                            /* For float64 signals, RxNewVal_Sig holds index to float array holding init values.*/
                                            Com_SecondRxGrpSigType_f64[RxGrpSigConstPtr->RxGrpSigBuff_Index] = Com_getfloat64InitValue(RxGrpSigConstPtr->Init_Val);
                                        }
                                        else
#endif /*#ifdef COM_RXGRPSIG_FLOAT64SUPP */
                                        {
                                        /* FC_VariationPoint_END */
                                            Com_UpdateRxGroupSignalSecondBuffer(RxGrpSigConstPtr,RxGrpSigConstPtr->Init_Val);
                                        /* FC_VariationPoint_START */
                                        }
                                        /* FC_VariationPoint_END */
                                        RxGrpSigConstPtr++;
                                    }
                                    SchM_Exit_Com_RxGrpSigSecBuff();
                                }
#ifdef COM_RxUpdateTimeoutNotify
                                /*if signal group has timed out,Call the timeout notification for the signal */
                                if (SigTimeOutConfigPtr->TimeOutNotification_Cbk != NULL_PTR)
                                {
                                    SigTimeOutConfigPtr->TimeOutNotification_Cbk();
                                }
#endif
#ifdef COM_SIGNALGROUPGATEWAY
/* This part of code updates the Rx Gateway queue If the signal group is to be updated into signalgroup buffer by one of the below means
     * 1. Reception of Ipdu and thereby signal update after update bit processing
     */
    if(Com_GetValue(RXSIGGRP,_ISGWSIGGRP,Com_RxSigGrp[SigTimeOutConfigPtr->SigId].rxSignalGrpFields) != COM_FALSE)
    {
/* If the signal is recieved first time after the last call of Com_MainfunctionRouteSignals then
        * 1. The fill bit per signal has to be set
        * 2. Queue entry has to be done for the signal
* For the further receptions of the signal, Queue and signal fill bit are not set */
        Com_SetRamValue(RXSIGGRP,_SIGNALFILLBIT,Com_RxSignalGrpFlag[SigTimeOutConfigPtr->SigId].rxSigGrpRAMFields,(uint8)COM_TRUE);
        /* This counter will tell if any signals in the Ipdu are updated */
        l_NumOfGwSignalUpdtd_ui++;
    }
#endif /* #ifdef COM_SIGNALGROUPGATEWAY */
                            }
                            SigTimeOutConfigPtr++;
                            SigTimeOutTicksPtr++;
                        }/* End for loop */
                        SchM_Exit_Com_RxSigGrpToTicks();
                    }/* if (NoOfSigOrSigGrp_ui != 0) */
#endif /* #ifdef COM_RxSigGrpUpdateTimeout */
                }/* if(COM_CheckRxIPduDMStatus(Idx_ui)) */


            }/* END of: Check for Ipdu Group is Started/Stopped and Check if EnableRxDM is enabled/disabled*/

#if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY)
/* This part of code updates the Rx Gateway queue If any signal in the Ipdu were updated by one of the below means
     * 1. Rx Ipdu timeout leading to a signal update
     * 2. Signal timeout leading to a signal update
     */
    if((l_NumOfGwSignalUpdtd_ui > 0)&&(Com_GetRamValue(RXIPDU,_GWPDU_TOBEPROCESSED,RxIpduRamPtr->RxFlags) != COM_TRUE))
    {
        SchM_Enter_Com_RxSigGwQueueProtArea();
        /* There is a new reception of Ipdu caused a new update on the Signal, Hence set the flag to process in next Com_MainfunctionRouteSignals
         * Once the Ipdu is processed, this flag will hold COM_TRUE in Com_MainfunctionRouteSignals
         * If any new receptions are invoked on the same Ipdu before the next processing is done,
         * 1. Signal buffers are updated
         * 2. Queue is not updated */
        (void)Com_WriteSigGwReceiveQueue((PduIdType)Idx_ui);
        /* There is a new reception of Ipdu/ Ipdu timeout caused a new update on the Signal, Hence set the flag to process in next Com_MainfunctionRouteSignals
         * Once the Ipdu is processed, this flag will hold COM_TRUE in Com_MainfunctionRouteSignals
         * If any new receptions are invoked on the same Ipdu before the next processing is done,
         * 1. Signal buffers are updated
         * 2. Queue is not updated */
        Com_SetRamValue(RXIPDU,_GWPDU_TOBEPROCESSED,RxIpduRamPtr->RxFlags,(uint8)COM_TRUE);
        SchM_Exit_Com_RxSigGwQueueProtArea();
    }
#endif /* #if defined COM_SIGNALGATEWAY || defined COM_SIGNALGROUPGATEWAY */

            RxIPduConstPtr++;
            RxIpduRamPtr++;

        }
    }

    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#ifdef COM_PROVIDE_IPDU_STATUS
/***************************************************************************************************
 Function name    : COM_ProvideRxIpduStatus
 Syntax           : boolean COM_ProvideRxIpduStatus(PduId)
 Description      : The service COM_ProvideRxIpduStatus returns the status of Rx I-PDU referenced by PduId.
 Parameter        : PduId
 Return value     : boolean
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(boolean,COM_CODE) Com_ProvideRxIpduStatus(VAR(PduIdType, AUTOMATIC) PduId)
{
    boolean pduStatus_b;

    /* If the Pdu Id passed is not an Rx Ipdu Id, then status false is returned */
    pduStatus_b  = (boolean)((PduId < COM_NUM_RX_IPDU) ?    (COM_CheckRxIPduStatus(PduId)): COM_FALSE);

    return(pduStatus_b);

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #ifdef COM_PROVIDE_IPDU_STATUS */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.2; 0     24.09.2015 BSH4KOR
*   CSCRM00977787	[Com] Cycle time shall be calibratable for Rx frames too
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00823946;CSCRM00827954;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM0
*   0835835
* 
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00782409	[ComStd][COM] Support Callout out of an I-PDU callout, 
*   AR.4.0.3 [COM381], [COM346],...
*   CSCRM00792708	Com4.0: Porting AR4016.2.0 tasks into CI repo
*   CSCRM00781519	[Com 4.0] Provide missing features needed for GM-IOT
* 
* AR40.16.0.0; 1     13.01.2015 BSH4KOR
*   CSCRM00759293	[CUBAS_Com]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00765398	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00719929	[COM 4.0]No immediate Com_IpduSend for EventSignals
*   CSCRM00765014	Com4.0: Fix Errata 4455 --> CSCRM00764822
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00719929	[COM 4.0]No immediate Com_IpduSend for EventSignals
*   CSCRM00765014	Com4.0: Fix Errata 4455 --> CSCRM00764822
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
*   CSCRM00761163	[ComStd][Integrate most current available SysDescrImporter 
*   from EMT]Integration activities for ComStd AR40.16.0.0
* 
* AR40.15.2.0; 1     08.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.15.2.0; 0     04.12.2014 BSH4KOR
*   CSCRM00690795	[FrIf] Fr_GeneralTypes limits FlexRay to 256 PDUs so extend to
*    uint16
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* $
*********************************************************************************************************
</BASDKey>*/
