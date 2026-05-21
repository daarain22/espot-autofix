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
* $Name______:Com_SendIpdu$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "PduR_Com.h"
#if (!defined(PDUR_AR_RELEASE_MAJOR_VERSION) || (PDUR_AR_RELEASE_MAJOR_VERSION != COM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PDUR_AR_RELEASE_MINOR_VERSION) || (PDUR_AR_RELEASE_MINOR_VERSION != COM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "Com_Priv.h"
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/* Below table details the transmission behavior in combination with Mode change
------------------------------------------------------------------------------
    TxMode        ModeChange  Other Cases            Flag value  N - Number of repetitions
------------------------------------------------------------------------------
    None        No            NA                    : 00 -- No transmission
    None        Yes            NA                    : 00 -- No transmission
    Periodic      No          NA                    : 00 -- No transmission in Com_SendIpdu
    Periodic      Yes          NA                    : 01 -- COM_TRANS_IN_PROC
    Direct         No            N>0                    : 01 -- N-times transmission+COM_TRANS_IN_PROC
    Direct        No            N=0                    : 00 -- COM_RESET
    Direct         Yes            N>0                    : 01 -- N-times transmission+COM_TRANS_IN_PROC
    Direct        yes            N=0                    : 00 -- COM_RESET
    Mixed         No            Pending signal        : 00 -- No transmission
    Mixed        No            Trig signal,N=0        : 00 -- COM_RESET
    Mixed         No            Trig signal,N>0        : 01 -- N-times transmission+COM_TRANS_IN_PROC
    Mixed        Yes            Pending signal        : 02 -- COM_MIXED_PENDING
    Mixed        Yes            Trig signal,N=0`    : 03 -- COM_MIXED_TRIG
    Mixed        Yes            Trig signal,N>0`    : 03 -- COM_MIXED_TRIG
    COM_RESET             : Transmission will happen in Com_SendIpdu immediately
    COM_TRANS_IN_PROC    : Transmission will be initiated in Com_MainFunctionTx
    COM_MIXED_PENDING    : N-times transmission should be cancelled + periodic Transmission should be started
    COM_MIXED_TRIG        : periodic Transmission should be cancelled + N-times transmission should be initiated.
*/
/***************************************************************************************************
 Function name    : Com_SendIpdu
 Syntax           : void Com_SendIpdu(PduIdType ComTxPduId)
 Description      : Internal function used for Transmitting Tx Ipdu's
 Parameter        : ComTxPduId-> Id of the Tx ipdu,Timeouts
 Return value     : Void
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_SendIpdu(VAR(PduIdType, AUTOMATIC) ComTxPduId, VAR(Com_SendIpduInfo, AUTOMATIC) sendIpduFlag_u16)
{
    Com_TxIpduConstPtrType TxIPduConstPtr;        /* Local pointer to the Tx ipdu static configuration */
    Com_TxIpduRamPtrType TxIpduRamPtr;          /* Local pointer to the Tx ipdu status structure */
    VAR(uint8,AUTOMATIC) SendIpdu_u8;


    TxIPduConstPtr = &Com_TxIpdu[ComTxPduId];
    TxIpduRamPtr = &Com_TxIpduRam_s[ComTxPduId];
    SendIpdu_u8 = COM_RESET;

    /* This flag is to check if the Call to Com_SendIpdu happened from
     * 1. Com_SendSignal()
     * 2. Com_SendSignalGroup()
     * 3. Com_SwitchIpduTxMode()
     * 4. Com_TriggerIPduSend()
     * 5. Com_SendDynSignal()
     *  */
    SchM_Enter_Com_TxIpduProtArea(SENDIPDU_TXFLAGS);
    if (sendIpduFlag_u16.isEventTrig != (uint8)COM_FALSE)
    {
        uint8 proceedFurthur_u8;
        proceedFurthur_u8 = COM_FALSE;

        TxIpduRamPtr ->Com_n_Tick_Tx = 0;
        /* As There was a mode change for the periodic IPdu,Load the timer */
        if (sendIpduFlag_u16.isModeChangd == COM_TRUE)
        {
            VAR(uint8, AUTOMATIC) LatestTransMode_u8;

            TxIpduRamPtr->Com_n = 0;
            /* LatestTransMode_u8 = TxIpduRamPtr->Com_TransMode.LatestTransMode ) */
            LatestTransMode_u8 = Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode);

            switch (LatestTransMode_u8)
            {
            case COM_TXMODE_PERIODIC:
                 /* The below counter will be decremented in the next call of Com_MainFunctionTx() and IPDU will be
                 * transmitted if IPDU tx mode is PERIODIC or MIXED */
                TxIpduRamPtr->Com_Tick_Tx = 1;
                break;

            case COM_TXMODE_DIRECT:
                /* The CurrentTxModePtr points to the structure information of the current TxModeState
                 * COM279: Update the counter for number of repetition,If TMS changes to DIRECT,
                 * then send the IPDU immediately respecting MDT */
                TxIpduRamPtr->Com_n = TxIpduRamPtr->CurrentTxModePtr->NumOfRepetitions;
                proceedFurthur_u8 = COM_TRUE;
                break;

            case COM_TXMODE_MIXED:
                /* The CurrentTxModePtr points to the structure information of the current TxModeState */
                /* COM279: Update the counter for number of repetition, even if number of repetition is not equal to ZERO
                 * If TMS changes to MIXED mode because of a PENDING signal, then IPDU will be sent in
                 * periodic mode immediately, respecting MDT.*/
                if(sendIpduFlag_u16.sigTransProp == COM_FALSE)
                {
                    /* This below step is done on the smo2cob */
                    /*TxIpduRamPtr->Com_n = 0;*/
                    TxIpduRamPtr ->Com_Tick_Tx = 1;
                }
                else
                {
                    TxIpduRamPtr->Com_n = TxIpduRamPtr->CurrentTxModePtr->NumOfRepetitions;
                    TxIpduRamPtr->Com_Tick_Tx = Com_UpdateComTickTx_TMS(TxIpduRamPtr->CurrentTxModePtr);
                    TxIpduRamPtr->Com_Tick_Tx++;
                    proceedFurthur_u8 = COM_TRUE;
                }
                break;

            case COM_TXMODE_NONE:
                break;

            default:
                break;
            }
        }
        /* If there is no mode change, then Com_SendIpdu is called for transmission of event message */
        else
        {
            TxIpduRamPtr->Com_n = TxIpduRamPtr->CurrentTxModePtr->NumOfRepetitions;
            proceedFurthur_u8 = COM_TRUE;
        }
        /* This part will be executed, Only for the event transmissions for Ipdus with
         * 1. Direct Mode
         * 2. Mixed mode with the signal transfer property Triggered
         * In case of mode change, Ipdus with tx mode :
         * 1. Direct mode
         * 2. Mixed mode with the signal triggered transfer property
         * */
        if (proceedFurthur_u8 == COM_TRUE)
        {
            /* If this flag is set, then the call to Com_SendIpdu is from COm_TriggerIpduSend() */
            if (sendIpduFlag_u16.isTriggerIpduSend == COM_TRUE)
            {
                /* The outstanding transmissions for the direct/Mixed mode with N>0 should be cancelled  */
                TxIpduRamPtr->Com_n = 0;
            }

#ifdef COM_TxIPduTimeOut
            /* The Transmission mode is Mixed /Direct */
            if (sendIpduFlag_u16.isTimeoutReq == (uint8)COM_TRUE)
            {
                /*The timer is started only in case the signal/signal group has configured timeout*/
                /*Start the TxConfirmation Timer now i.e Set the Timer value to the one configured*/
                /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_START */
                Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint8)COM_START);
                /*Note 1: If the transmission deadline monitoring timer runs out,there shall be an error notification,
                 * regardless of the reason.Even if it was postponed because of the MDT or it was filtered out via an I-PDU callout
                 *Note 2: Timeout_Fact + 1,because in the immediate call to Com_MainfunctionTx(), this Tick will be decremented */
                TxIpduRamPtr->Com_TickTxTimeout = (TxIPduConstPtr->Timeout_Fact + 1);
            }
#endif
            /* 1. Check for Min Delay Timer of this IPDU,If MDT is not ZERO, SET a Flag, so that as soon as MDT becomes Zero
                  in Com_MainfunctionTx(), this IPDU Can be transmitted.
               2. The Mentioned Sentence can be supported if MDT required for DIRECT Frames */
            if((TxIpduRamPtr ->Com_MinDelayTick == 0)
                            /* (TxIpduRamPtr->Com_TxFlags.MDT_Flag == COM_RESET) */
                    && (Com_GetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags) == COM_RESET))
            {
                if(TxIpduRamPtr->Com_n == 0)
                {
                    /* FC_VariationPoint_START */
#ifdef COM_MIXEDPHASESHIFT
                    {
                        /* Check if MixedPhaseShift is enabled.
                         * NOTE : PhaseShift is applicable for COM_MIXED mode only.If mode is COM_PERIODIC then this
                         * bitfield is initialised to COM_FALSE.
                         * If enabled, then periodic timer has to be reloaded here.
                         * If Common Tx Period feature is enabled and active, then periodic timer will be loaded with
                         * Com_ReducedPeriod_u16
                         */
                        /* if(TxIpduRamPtr->Com_TransMode.MixedPhaseShift != COM_FALSE) */
                        if (Com_GetRamValue(TXIPDU,_MIXEDPHASESHIFT,TxIpduRamPtr->Com_TransMode) != COM_FALSE)
                        {
                            TxIpduRamPtr ->Com_Tick_Tx = Com_UpdateComTickTx_TMS(TxIpduRamPtr->CurrentTxModePtr);
                            TxIpduRamPtr ->Com_Tick_Tx++;
                        }
                    }
#endif /* #ifdef COM_MIXEDPHASESHIFT */
                    /* FC_VariationPoint_END */

                    /* Trigger immediate transmission only for Gw Ipdus */
                    if (sendIpduFlag_u16.isGwIpduSend != COM_FALSE)
                    {
                        SendIpdu_u8 = COM_SET;
                        /* When an event Ipdu is triggered from Com_MainfunctionRouteSignals(), Ipdu has to be sent immedietaly,
                         *       But the Ipdu transmission will be asynchronous with Com_MainfunctionTx, so flag handles that use case
                         */
                        Com_SetRamValue(TXIPDU,_GWPDUTRANS,TxIpduRamPtr->Com_TxFlags,(uint8)COM_SET);
                    }
					/* Com Design and optimisation requirement: The transmissions are never done event based;
					* Whenever there is an event transmission, Com flags it and initiates the transmission in the Next Mainfunction
					* Please note this holds good for Ipdus transmitted from API Com_TriggerIpduSend()
					* Effectively there are two transmission paths in Com
					* 1. Com_MainfucntionTx
					* 2. Event transmission for Com Gw Pdus */
                    else
                    {
#ifdef COM_TXPDU_DEFERREDPROCESSING
					/* Com Design and optimisation requirement: The transmissions are never done event based;
					* Whenever there is an event transmission, Com flags it and initiates the transmission in the Next Mainfunction
					* Please note this holds good for Ipdus transmitted from API Com_TriggerIpduSend()
					* Effectively there are two transmission paths in Com
					* 1. Com_MainfucntionTx
					* 2. Event transmission for Com Gw Pdus */
                        TxIpduRamPtr ->Com_n_Tick_Tx = 1;
                        /* This flag does multiple operations:
                         * When an event Ipdu is triggered from Com_SendSignal/Com_SendSignalGroup/Com_SendDynSignal/Com_TriggerIpduSend
                         * then the flag will initiate a transmission in the next call of Com_MainfunctionTx
                         * Because these two are mutually exclusive, the flag is common.
                         */
                        Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_SET);
#else
					/* Set the flag, as this is an event triggered message */
					Com_SetRamValue(TXIPDU,_EVENTTRIG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_SET);
					SendIpdu_u8 = COM_SET;

#endif /*COM_TXPDU_DEFERREDPROCESSING*/
                    }

                }
                else
                {
                /* Com Design and optimisation requirement: The transmissions are never done event based;
                 * Whenever there is an event transmission, Com flags it and initiates the transmission in the Next Mainfunction
                 * Please note this holds good for Ipdus transmitted from API Com_TriggerIpduSend()
                 * Effectively there are two transmission paths in Com
                 * 1. Com_MainfucntionTx
                 * 2. Event transmission for Com Gw Pdus */
                    TxIpduRamPtr ->Com_n_Tick_Tx = 1;
                }
                /*END of if(MDT[IpduId_ui] == 0)*/
            }
            else
            {
                /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_SET */
                Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,(uint8)COM_SET);
                /*This Flag has to be RESET in MainFunctionTx() just before calling Com_SendIpdu( )*/

            }
        }

    }
    // If the call is from Com_MainfunctionTx
     /* if (sendIpduFlag_u16.isEventTrig != (uint8)COM_RESET) */
    else
    {
        /* MDT checks happen in Com_mainfucntionTx,hence no MDT related checks here */
        SendIpdu_u8 = COM_SET;
#ifdef COM_TxIPduTimeOut
        /* MODE is PERIODIC or MIXED */
        if(sendIpduFlag_u16.isTimeoutReq == (uint8)COM_TRUE)
        {
            /* if (TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag != COM_START) */
            if((Com_GetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags) != COM_START))
            {
                /*Start the TxConfirmation Timer now i.e Set the Timer value to the one configured*/
                /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_START */
                Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint8)COM_START);
                TxIpduRamPtr->Com_TickTxTimeout = TxIPduConstPtr->Timeout_Fact  ;
            }
        }
#endif /* #ifdef COM_TxIPduTimeOut */

    }
    SchM_Exit_Com_TxIpduProtArea(SENDIPDU_TXFLAGS);
    if(SendIpdu_u8 == COM_SET)
    {
        VAR(Std_ReturnType, AUTOMATIC) ipduTransStatus_ui;
#ifdef COM_TxIPduCallOuts
        VAR(uint8, AUTOMATIC) CalloutCheck_u8;
        CalloutCheck_u8 = COM_TRUE;
#endif
        ipduTransStatus_ui = E_NOT_OK;

#ifdef COM_TxIPduCallOuts
        SchM_Enter_Com_TxIpduProtArea(SENDIPDU_DATA);
        /*Check for Ipdu Callout configured for this IPDU*/
        /*If not configured Continue and if Configured and callout returns TRUE Continue.*/
        /*If Callout Returns FALSE, Dont call the PDUR_TRANSMIT()*/
        /* If the callout is configured to be called from Com_TriggerTransmit, dont call here */
        if((TxIPduConstPtr->CallOut != NULL_PTR) &&
                    (Com_GetValue(TXIPDU,_ISCALLOUTFRMTRIGTRANS,TxIPduConstPtr->txIPduFields) != (uint8)COM_TRUE))
        {
            CalloutCheck_u8 = TxIPduConstPtr->CallOut(ComTxPduId,TxIPduConstPtr->BuffPtr);
        }
        SchM_Exit_Com_TxIpduProtArea(SENDIPDU_DATA);
        if(CalloutCheck_u8 == (uint8)COM_TRUE)
#endif /* #ifdef COM_TxIPduCallOuts */
        {

            /* Assign the Address and the length to the Global variable */
            Com_PduInfo_s[ComTxPduId].SduDataPtr = TxIPduConstPtr->BuffPtr;
            Com_PduInfo_s[ComTxPduId].SduLength = TxIPduConstPtr->Size;

#ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT
            /* The total Ipdu size will be sum of Ipdu static length and dynamic length for a dynamic IPdu.
             * The Dynamic length of the Ipdu is updated in the call to Com_SendDynSignal.*/
            /* if(COM_SET == TxIPduConstPtr->txIPduFields.IsDynPdu) */
            if(COM_SET == Com_GetRamValue(TXIPDU,_ISDYNIPDU,TxIPduConstPtr->txIPduFields))
            {
                Com_PduInfo_s[ComTxPduId].SduLength = TxIPduConstPtr->Size + TxIpduRamPtr->Com_DynLength;
            }
#endif /* #ifdef COM_TX_DYNAMIC_SIGNAL_SUPPORT */


#ifdef COM_TXDOUBLEBUFFER
            /* a dynamic Pdu cannot have double buffer mechanism */
            /* if((TxIpduRamPtr->Com_TransMode.LatestTransMode != COM_TXMODE_NONE) && (COM_RESET == TxIPduConstPtr->txIPduFields.IsDynPdu)) */
            if ((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) != COM_TXMODE_NONE)&&
                    (COM_RESET == Com_GetRamValue(TXIPDU,_ISDYNIPDU,TxIPduConstPtr->txIPduFields)))
            {
                SchM_Enter_Com_TxPduDoubleBuffer();
                /*Call Com_ByteCopy() for Copying the Data of IPDU buffer into Tx Local Buffer */
                Com_ByteCopy(TxIPduConstPtr->LocalBuffPtr,TxIPduConstPtr->BuffPtr,
                        (uint32)Com_PduInfo_s[ComTxPduId].SduLength);
                SchM_Exit_Com_TxPduDoubleBuffer();
            }
#ifdef COM_MULTICORE_SUPPORT
            SchM_Enter_Com_TxIpduProtArea(SENDIPDU_DATA);
#endif  /* #ifdef COM_MULTICORE_SUPPORT */

            /*Call PDUR_Transmit()*/
            ipduTransStatus_ui = PduR_ComTransmit(TxIPduConstPtr->PdurId,&Com_PduInfo_s[ComTxPduId]);

#ifdef COM_MULTICORE_SUPPORT
            SchM_Exit_Com_TxIpduProtArea(SENDIPDU_DATA);
#endif  /* #ifdef COM_MULTICORE_SUPPORT */
#else
#ifdef COM_MULTICORE_SUPPORT
            SchM_Enter_Com_TxIpduProtArea(SENDIPDU_DATA);
#endif  /* #ifdef COM_MULTICORE_SUPPORT */
            /*Call PDUR_Transmit()*/
            ipduTransStatus_ui = PduR_ComTransmit(TxIPduConstPtr->PdurId,&Com_PduInfo_s[ComTxPduId]);
#ifdef COM_MULTICORE_SUPPORT
            SchM_Exit_Com_TxIpduProtArea(SENDIPDU_DATA);
#endif  /* #ifdef COM_MULTICORE_SUPPORT */
#endif  /* #ifdef COM_TXDOUBLEBUFFER */
        }
        if(ipduTransStatus_ui == E_OK)
        {
            SchM_Enter_Com_TxIpduProtArea(SENDIPDU_TXFLAGS);
            /* If ComMinimumDelayTime of an I-PDU is configured greater than 0, the AUTOSAR COM module shall load and start
             * the MDT counter upon transmission of that I PDU to the PDU Router via PduR_ComTransmit.
             * NOTE : Check (TxIpduRamPtr ->Com_MinDelayTick == 0) is done because of the below reasons.
             * If interrupts are enabled, then interrupt could be called between the call of  PduR_ComTransmit() above and
             * Com_TxConfirmation(). In this case Com_MinDelayTick will be overwritten here, leading to deadlock.
             */

            if ((TxIPduConstPtr->Min_Delay_Time_Fact != 0) && (TxIpduRamPtr ->Com_MinDelayTick == 0))
            {
                TxIpduRamPtr ->Com_MinDelayTick = TxIPduConstPtr->Min_Delay_Time_Fact;
            }

            /*If the parameter ComTxIPduClearUpdateBit of an I-PDU is configured to Transmit, the AUTOSAR COM module
             * shall clear all update-bits of all contained signals and signal groups
             *  after this I-PDU was sent out via PduR_ComTransmit and PduR_ComTransmit returned E_OK.*/
#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
            /*    if(TxIPduConstPtr->txIPduFields.ClearUpdBit == (uint8)COM_CLRUPDATEBIT_TRANSMIT)*/
            if (Com_GetValue(TXIPDU,_CLRUPDBIT,TxIPduConstPtr->txIPduFields) == (uint16)COM_CLRUPDATEBIT_TRANSMIT)
            {
                Com_ClearUpdateBits(TxIPduConstPtr);
            }
#endif /* #if defined ((COM_TxSigUpdateBit)||defined(COM_TxSigGrpUpdateBit)) */

#ifdef COM_TP_IPDUTYPE
            if((Com_GetValue(TXIPDU,_ISLARGEDATAPDU,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE))
            {
                Com_SetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_SET);
                TxIpduRamPtr->TxTPIPduLength = 0;
            }

#endif /* #ifdef COM_TP_IPDUTYPE */

            SchM_Exit_Com_TxIpduProtArea(SENDIPDU_TXFLAGS);
        } /*End of ipduTransStatus_ui check*/
    }
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/***************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_ClearUpdateBits
 Syntax           : void Com_ClearUpdateBits(Com_TxIpduConstPtrType TxIPduConstPtr)
 Description      : Internal function used for clearing the update bits of signals and signal groups in the IPdu
 Parameter        : TxIPduConstPtr -> Pointer to Tx ipdu static configuration
                  : BuffPtr -> Pointer to the buffer
 Return value     : None
***************************************************************************************************/
#if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit))
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
    FUNC (void,COM_CODE) Com_ClearUpdateBits(Com_TxIpduConstPtrType TxIPduConstPtr)
{
        VAR(uint16_least, AUTOMATIC) index_ui;
        VAR(PduLengthType, AUTOMATIC) ByteNo_u8;
#ifdef COM_TxSigUpdateBit
        Com_TxSigConstPtrType  TxSigConstPtr;    /* Local pointer to Tx signal static configuration */
#endif
#ifdef COM_TxSigGrpUpdateBit
        Com_TxSigGrpConstPtrType TxSigGrpConstPtr;  /* Local pointer to Tx signalGroup static configuration */
#endif /* #ifdef COM_TxSigGrpUpdateBit */

#ifdef COM_TxSigUpdateBit
        /* After an I-PDU is sent to lower layers and no synchronous error is returned
    by the lower layer the update-bits of all signals and signal groups belonging
    to the I-PDU sent shall be cleared.*/
        /*Clear  all Update Bits if configured in IPDU buffer*/
        TxSigConstPtr = &Com_TxSig[TxIPduConstPtr->TxSigId_Index];
        for(index_ui = (uint32)TxIPduConstPtr->No_Of_Sig_Ref; index_ui != 0; index_ui--)
        {
            /* if(TxSigConstPtr->General.UpdBitConf != COM_FALSE) */
            if(Com_GetValue(GEN,_UPDBITCONF,TxSigConstPtr->General) != COM_FALSE)
            {
                /*Find the Byte No, where the Update bit lies */
                ByteNo_u8 = (PduLengthType)((TxSigConstPtr->Update_Bit_Pos)>>3u);
                /* This macro clears the update bit value at the Update bit position */
                Com_ClearUpdateBitValue(TxIPduConstPtr,TxSigConstPtr->Update_Bit_Pos,ByteNo_u8)

            }
            TxSigConstPtr++;
        }
#endif /* #ifdef COM_TxSigUpdateBit*/
#ifdef COM_TxSigGrpUpdateBit
        TxSigGrpConstPtr = &Com_TxSigGrp[TxIPduConstPtr->FirstTxSigGrp_Index];
        for(index_ui = (uint32)TxIPduConstPtr->No_Of_SigGrp_Ref; index_ui != 0; index_ui--)
        {
            /* if(TxSigGrpConstPtr->txSignalGrpFields.UpdBitConf != COM_FALSE) */
            if(Com_GetValue(TXSIGGRP,_UPDBITCONF,TxSigGrpConstPtr->txSignalGrpFields) != COM_FALSE)
            {
                /*Find the Byte No, where the Update bit lies */
                ByteNo_u8 = (PduLengthType)((TxSigGrpConstPtr->Update_Bit_Pos)>>3u);
                /* This macro clears the update bit value at the Update bit position */
                Com_ClearUpdateBitValue(TxIPduConstPtr,TxSigGrpConstPtr->Update_Bit_Pos,ByteNo_u8)
            }
            TxSigGrpConstPtr++;
        }
#endif /* #ifdef COM_TxSigGrpUpdateBit*/
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif/* #if (defined(COM_TxSigUpdateBit) || defined(COM_TxSigGrpUpdateBit)) */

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
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00621295	[Com Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00675923	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00672785	[Com-AR40] Com_Constraints.ext: ComSignals - Validation Error
*   CSCRM00683412	[Com40]BSWDM shall contain the configured value fo the main 
*   cycle.
*   CSCRM00678330	[COM Ar40]BSW03/14 ComStack BMW Anpassung fuer _PduControl  
*   _PduCtrl_C - Platform
*   CSCRM00683522	[ComStd]BSW03/14 ComStack BMW Anpassung fuer 
*   Com_TriggerTransmit - Platform
*   CSCRM00682381	[ComStd]BSW03/14 ComStack BMW Anpassung fuer kein Warning bei 
*   konfiguierter aber nicht vorhandener PDU Gruppe - Platform
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 2     17.01.2014 KHS4KOR
*   CSCRM00617604 Com4.0 : Fix Compiler error and warning in Com
* 
* $
*********************************************************************************************************
</BASDKey>*/
