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
* $Name______:Com_MainFunctionRouteSignals$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
#if defined (COM_SIGNALGATEWAY) || defined (COM_SIGNALGROUPGATEWAY)
static INLINE FUNC(Std_ReturnType, COM_CODE) Com_ReadSigGwReceiveQueue(    PduIdType* ComRxPduId, Com_RxGwQueueIndexType l_Com_RxGwQueueWrite_ux);

/***************************************************************************************************
 Function name    : Com_MainFunctionRouteSignals
 Syntax           : void Com_MainFunctionRouteSignals(void)
 Description      : Service that Calls the signal gateway part of the AUTOSAR COM module to forward received signals to be routed.
 Parameter        : void
 Return value     : None
 ***************************************************************************************************/
FUNC(void, COM_CODE)Com_MainFunctionRouteSignals( void )
{
    VAR(uint16_least, AUTOMATIC) Index_ui;
    Com_RxGwQueuePtrType RxGwQueuePtr_l;
    Com_RxGwQueueIndexType l_Com_RxGwQueueWrite_ux;

    RxGwQueuePtr_l = &Com_RxGwQueue_S;
    /* Start: Det */

    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_MainFunctionRouteSignals, COM_E_UNINIT)
    /* End: Det */

    if(Com_Uninit_Flag == COM_INIT)
    {
        /* Take a local copy of theWrite pointer
         * Only the receptions which till this step are processed in the current call of Com_MainfunctionRouteSignals()*/
        l_Com_RxGwQueueWrite_ux = RxGwQueuePtr_l->Com_RxGwQueueWrite_ux;
        {
            PduIdType l_Ipduid;
            uint8 l_IpduSyncCounter;

            /* Run through the loop for all the new elements in the queue, and process each element in the queue */
            /* Read the queue here; The queue read pointer is moved to the next location in the below operation
             * Read is to be performed carefully, if called two time the read pointer is moved */
            while (Com_ReadSigGwReceiveQueue(&l_Ipduid,l_Com_RxGwQueueWrite_ux) == (Std_ReturnType)E_OK)
            {
                /* Start the counter with this value, as this the maximum times the Ipdu will be processed for synchronisation of Signals within Ipdu */
                l_IpduSyncCounter = 0;
                /* Report an error if the value added into the queue is not a Gw Pdu id */
                COM_REPORT_ERROR((l_Ipduid >= COM_NUM_GWSRC_IPDUS), COMServiceId_MainFunctionRouteSignals, COM_E_PARAM)
                /* This below part of the code(do-while) is needed for Signal level data synchronisation within one Rx Ipdu
                 * Scenario:  If while processing this signal in the queue There was an update on the rx side,
                 * it is possible that one signal can have old value and other signals can have new value.
                 * Method : During the complete Gw routing operation if a new update on the Ipdu was recieved,
                 * then all the signals are updated to new values  */
                do
                {

                    Com_RxIpduConstPtrType RxIPduConstPtr;
                    /* Here the Ipdu entry is popped out of the queue, The flag is reset to capture the changes in Com_RxIndication */
                    /* Set the Ipdu processed flag to TRUE, this is to capture any further updates during the processing */
                    Com_SetRamValue(RXIPDU,_GWPDU_TOBEPROCESSED,Com_RxIpduRam_s[l_Ipduid].RxFlags,(uint8)COM_FALSE);
                    RxIPduConstPtr = &Com_RxIpdu[l_Ipduid];
#ifdef COM_SIGNALGATEWAY
                    if(RxIPduConstPtr->numOfGwSrcSignals >0)
                    {
                        Com_GwMapSigConfPtrType ComGwMapSigConfPtr;
                        Com_SignalIdType l_TxGwDestId;
                        VAR(Com_SignalIdType, AUTOMATIC) SigId_u32;
                        VAR(uint16_least, AUTOMATIC) limit_ui;
                        Com_RxSigRamPtrType RxSigRamPtr;
                        Com_RxSigConstPtrType RxSigConstPtr;

                        limit_ui       = (uint32)RxIPduConstPtr->RxSigId_Index + (uint32)RxIPduConstPtr->numOfGwSrcSignals;
                        RxSigRamPtr   = &Com_RxSignalFlag[RxIPduConstPtr->RxSigId_Index ];
                        RxSigConstPtr = &Com_RxSig[RxIPduConstPtr->RxSigId_Index ];
                        for(SigId_u32 = RxIPduConstPtr->RxSigId_Index; SigId_u32 < limit_ui; SigId_u32++)
                        {
                            /* The processing of the signals within one Rx Ipdu could be done with an earlier signal entry in the queue;
                             * This is to ensure that only new data updates are processed and not missed for other signals in the Ipdu
                             * This will also ensure Update bit handling for an Rx signal with set update bit
                             */
                            /* Process only the 1. Gw signals fill bit set  */
                            /* Report an error if the Signal to be routed is not a Gw signal id */
                            COM_REPORT_ERROR((SigId_u32 >= COM_NUM_GWSRC_SIGNALS), COMServiceId_MainFunctionRouteSignals, COM_E_PARAM)
                            if(Com_GetRamValue(RXSIG,_SIGNALFILLBIT,RxSigRamPtr ->rxSigRAMFields) != COM_FALSE)
                            {
                                ComGwMapSigConfPtr = &Com_GwSigConfig[SigId_u32];
                                l_TxGwDestId = ComGwMapSigConfPtr->GwMap_DestId;
                                /* Report an error if the Signal to be routed is not a Gw signal id */
                                COM_REPORT_ERROR((l_TxGwDestId == COM_NUM_TX_SIGNALS), COMServiceId_MainFunctionRouteSignals, COM_E_PARAM)
                                /* Refer to Com_Cfg_SchM file; this is a multi-core lock */
                                SchM_Enter_Com_RxSigGwMcLockProtArea();

                                Com_PackRxSignalGwBufferData(RxSigConstPtr,l_TxGwDestId);
                                /* Set the Signal data update flag to TRUE, this is to capture any further updates during the processing */
                                Com_SetRamValue(RXSIG,_SIGNALFILLBIT,RxSigRamPtr ->rxSigRAMFields,(uint8)COM_FALSE);
                                SchM_Exit_Com_RxSigGwMcLockProtArea();
                            }
                            RxSigRamPtr++;
                            RxSigConstPtr++;
                        }
                    }
#endif /* #ifdef COM_SIGNALGATEWAY */
#if defined COM_SIGNALGROUPGATEWAY && (defined (COM_RX_SIGNALGROUP) && defined (COM_TX_SIGNALGROUP))
                    if(RxIPduConstPtr->numOfGwSrcSignalGrps >0)
                    {
                        Com_RxSigGrpConstPtrType RxSigGrpConstPtr;
                        Com_RxSigGrpRamPtrType RxSigGrpRamPtr;
                        Com_RxGrpSigConstPtrType RxGrpSigConstPtr;
                        VAR(uint16_least, AUTOMATIC)    Idx_GrpSig_ui;
                        VAR(uint16_least, AUTOMATIC) limit_grpsig_ui;
                        Com_GwMapGrpSigConfPtrType GwMapGrpSigConfigPtr;
                        Com_TxIntGrpSignalIdType l_TxGwDestId;
                        VAR(Com_TxIntGrpSignalIdType, AUTOMATIC) SigId_u32;
                        VAR(uint16_least, AUTOMATIC) limit_ui;

                        RxSigGrpConstPtr = &Com_RxSigGrp[RxIPduConstPtr->FirstRxSigGrp_Index];
                        RxSigGrpRamPtr =  &Com_RxSignalGrpFlag[RxIPduConstPtr->FirstRxSigGrp_Index];
                        limit_ui      = (uint32)RxIPduConstPtr->FirstRxSigGrp_Index + (uint32)RxIPduConstPtr->numOfGwSrcSignalGrps;
                        for(SigId_u32 = RxIPduConstPtr->FirstRxSigGrp_Index; SigId_u32 < limit_ui; SigId_u32++)
                        {
                            /* The processing of the signal groups within one Rx Ipdu could be done with an earlier signal entry in the queue;
                             * This is to ensure that only new data updates are processed and not missed for other signal groups in the Ipdu
                             * This will also ensure Update bit handling for an Rx signal group with set update bit
                             */
                            /* Process only the 1. Gw signal group fill bit set  */
                            /* Report an error if the GrpSignal to be routed is not a Gw signal id */
                            if(Com_GetRamValue(RXSIGGRP,_SIGNALFILLBIT,RxSigGrpRamPtr ->rxSigGrpRAMFields) != COM_FALSE)
                            {

                                RxGrpSigConstPtr= &Com_RxGrpSig[RxSigGrpConstPtr->FirstGrpSig_Index];
                                limit_grpsig_ui = RxSigGrpConstPtr->FirstGrpSig_Index + RxSigGrpConstPtr->numOfGwSrcGrpSignals;
                                for(Idx_GrpSig_ui = (uint32)RxSigGrpConstPtr->FirstGrpSig_Index; Idx_GrpSig_ui < limit_grpsig_ui;Idx_GrpSig_ui++)
                                {
                                    /* Report the error, if the Group signal id is not a Gw signal id  */
                                    COM_REPORT_ERROR(((Idx_GrpSig_ui < COM_NUM_GRPSIG_NOGW)&& (Idx_GrpSig_ui >= (COM_NUM_GRPSIG_NOGW+COM_NUM_GWSRC_GRPSIGNALS)))
                                            , COMServiceId_MainFunctionRouteSignals, COM_E_PARAM)

                                    GwMapGrpSigConfigPtr = &Com_GwGrpSigConfig[(Idx_GrpSig_ui - COM_NUM_GRPSIG_NOGW)];
                                    l_TxGwDestId = GwMapGrpSigConfigPtr->GwMap_DestGrpSigId;
                                    /* Report an error if the Signal to be routed is not a Gw signal id */
                                    COM_REPORT_ERROR((l_TxGwDestId == COM_NUM_TX_GRPSIGNALS), COMServiceId_MainFunctionRouteSignals, COM_E_PARAM)
                                    /* Refer to Com_Cfg_SchM file; this is a multi-core lock */
                                    SchM_Enter_Com_RxSigGwMcLockProtArea();
                                    Com_PackRxSignalGrpGwBufferData(RxGrpSigConstPtr,l_TxGwDestId);
                                    SchM_Exit_Com_RxSigGwMcLockProtArea();
                                    RxGrpSigConstPtr++;
                                }
                                /* Set the Signal data update flag to TRUE, this is to capture any further updates during the processing */
                                Com_SetRamValue(RXSIGGRP,_SIGNALFILLBIT,RxSigGrpRamPtr ->rxSigGrpRAMFields,(uint8)COM_FALSE);
                            }
                            RxSigGrpConstPtr++;
                            RxSigGrpRamPtr++;
                        }
                    }
#endif /* #if defined COM_SIGNALGROUPGATEWAY && (defined (COM_RX_SIGNALGROUP) || defined (COM_TX_SIGNALGROUP)) */

                    /* This part will control the loop to run 2 times after the main processing in case there was a new Reception of Ipdu */
                    if(Com_GetRamValue(RXIPDU,_GWPDU_TOBEPROCESSED,Com_RxIpduRam_s[l_Ipduid].RxFlags) == COM_TRUE)
                    {
                        l_IpduSyncCounter = (l_IpduSyncCounter+1) % (COM_MAXIMUM_GWSYNC_REPITIONS+1);
                    }
                    else
                    {
                        l_IpduSyncCounter = 0;
                    }
                }while (l_IpduSyncCounter != 0);
            }
        }
        {
            Com_TxIpduConstPtrType TxIPduConstPtr;    /* Local pointer to hold tha address of the Tx ipdu static configuration */
            Com_TxIpduRamPtrType TxIpduRamPtr;
            TxIpduRamPtr = &Com_TxIpduRam_s[0];
            TxIPduConstPtr = &Com_TxIpdu[0];
            for(Index_ui = 0; Index_ui < COM_NUM_TX_IPDU; Index_ui++)
            {
                /* Check if IPdu group is started */
                if(COM_CheckTxIPduStatus(Index_ui))
                {
                    if(Com_GetValue(TXIPDU,_ISGWPDU,TxIPduConstPtr->txIPduFields) != (uint8)COM_FALSE)
                    {
#if defined (COM_SIGNALGROUPGATEWAY) && defined (COM_TX_SIGNALGROUP)
    VAR(uint16_least, AUTOMATIC) Idx_SigGrp_ui;
    Com_TxSigGrpConstPtrType    TxSigGrpConstPtr;
    VAR(uint16_least, AUTOMATIC) limit_siggrp_ui;
    Com_TxSigGrpRamPtrType TxSigGrpRamPtr;     /* Local pointer to hold the address of SignalGroup status structure */

                        /*Same SigId_Index_ui variable used for signals, is used for signal group part also to reduce local variable*/
                        limit_siggrp_ui     = (uint32)TxIPduConstPtr->FirstTxSigGrp_Index + (uint32)TxIPduConstPtr->No_Of_SigGrp_Ref;
                        TxSigGrpConstPtr = &Com_TxSigGrp[TxIPduConstPtr->FirstTxSigGrp_Index];
                        TxSigGrpRamPtr = &Com_TxSignalGrpFlag[TxIPduConstPtr->FirstTxSigGrp_Index];
                        for(Idx_SigGrp_ui=(uint32)TxIPduConstPtr->FirstTxSigGrp_Index; Idx_SigGrp_ui < limit_siggrp_ui;Idx_SigGrp_ui++)
                        {
                            /* TxSigGrpRamPtr ->txSigGrpRAMFields.IsGwUpdated = COM_TRUE */
                            if(Com_GetRamValue(TXSIGGRP,_ISGWUPDTD,TxSigGrpRamPtr ->txSigGrpRAMFields) ==  COM_TRUE)
                            {
                                /* TxSigGrpRamPtr ->txSigGrpRAMFields.IsGwUpdated = COM_FALSE */
                                Com_SetRamValue(TXSIGGRP,_ISGWUPDTD,TxSigGrpRamPtr ->txSigGrpRAMFields,(uint8)COM_FALSE);
                                /* Pack: Shadow buffer to Ipdu Buffer */
                                SchM_Enter_Com_TxIpduProtArea(MAINFUNCTIONROUTESIGNALS);
                                Com_ShadowBuffToIpduBuff(Idx_SigGrp_ui);
#ifdef COM_TxSigGrpUpdateBit
                                    /* Update bit if this bit is configured */
                                    /* if(TxSigGrpConstPtr->txSignalGrpFields.UpdBitConf != COM_FALSE) */
                                    if(Com_GetValue(TXSIGGRP,_UPDBITCONF,TxSigGrpConstPtr->txSignalGrpFields) != COM_FALSE)
                                    {
                                        VAR(PduLengthType, AUTOMATIC) ByteNo_u8;
                                        /*Find the Byte No, where the Update bit lies */                                                                \
                                        ByteNo_u8 = (PduLengthType)((TxSigGrpConstPtr->Update_Bit_Pos)>>3u);
                                        /* This macro sets the update bit value at the Update bit position */
                                        Com_SetUpdateBitValue(TxIPduConstPtr,TxSigGrpConstPtr->Update_Bit_Pos,ByteNo_u8)
                                    }
#endif
                                 SchM_Exit_Com_TxIpduProtArea(MAINFUNCTIONROUTESIGNALS);
                                    /*if (TxSigGrpConstPtr->txSignalGrpFields.TransProp == (uint8)COM_TRIGGERED)*/
                                    if (Com_GetValue(TXSIGGRP,_TP,TxSigGrpConstPtr->txSignalGrpFields) == (uint8)COM_TRIGGERED)
                                    {
                                        Com_SetRamValue(TXIPDU,_ISGWTRIGGRD,TxIpduRamPtr->Com_TxFlags, COM_TRUE);
                                    }
#ifdef COM_SigGrpTriggeredOnChange
                                    /* else if ((TxSigGrpConstPtr->txSignalGrpFields.TransProp == (uint8)COM_TRIGGERED_ON_CHANGE)&&(TxSigGrpRamPtr ->txSigGrpRAMFields.TrigOnChange != COM_FALSE)) */
                                    else if ((Com_GetValue(TXSIGGRP,_TP,TxSigGrpConstPtr->txSignalGrpFields) == (uint8)COM_TRIGGERED_ON_CHANGE)&&
                                             (Com_GetRamValue(TXSIGGRP,_TRIGONCHNG,TxSigGrpRamPtr ->txSigGrpRAMFields) != (uint8)COM_FALSE))
                                    {
                                        Com_SetRamValue(TXIPDU,_ISGWTRIGGRD,TxIpduRamPtr->Com_TxFlags, COM_TRUE);
                                        /* Reset the flag, so that next transmission is not triggered unless one of the group signal value
                                         * changes
                                         */
                                        /* TxSigGrpRamPtr ->txSigGrpRAMFields.TrigOnChange = COM_FALSE */
                                        Com_SetRamValue(TXSIGGRP,_TRIGONCHNG,TxSigGrpRamPtr ->txSigGrpRAMFields,(uint8)COM_FALSE);
                                    }
#endif /* #ifdef COM_SigGrpTriggeredOnChange */
                                    else
                                    {

                                    }
                            }
                            TxSigGrpConstPtr++;
                            TxSigGrpRamPtr++;
                        }
#endif /* #if defined (COM_SIGNALGROUPGATEWAY) && defined (COM_TX_SIGNALGROUP) */
                        if(Com_GetRamValue(TXIPDU,_ISGWTRIGGRD,TxIpduRamPtr->Com_TxFlags) != COM_FALSE)
                        {
                            if ((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED))
                            {
                                /* All unused flags are reset here */
                                Com_SendIpduInfo sendIpduFlag_u16 = {0,0,0,0,0,0};
                                Com_SetRamValue(TXIPDU,_ISGWTRIGGRD,TxIpduRamPtr->Com_TxFlags, COM_FALSE);
                                /* this flag will be set,as call happens from Com_SendSignal  */
                                sendIpduFlag_u16.isEventTrig     =  COM_TRUE;
                                /* Pass mode indication value to Com_SendIpdu */
                                /* Signal transfer property */
                                sendIpduFlag_u16.sigTransProp     =  COM_TRUE;
                                /* Set the flag if the signal contributes for Timeout and if the transmission mode is MIXED/DIRECT */
                                // This below step is needed to be done before accessing ConstByteValue_u8
                                /*     ConstByteValue_u8 = TxSigConstPtr->txSignalFields; */
    #ifdef COM_TxIPduTimeOut
                                /* if((TxIpduRamPtr->Com_TransMode.LatestTransMode <= COM_TXMODE_MIXED)&&(TxSigConstPtr->txSignalFields.TimeOutEnabled== (uint8)COM_TRUE))*/
                                if((Com_GetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode) <= COM_TXMODE_MIXED)
                                    && (Com_GetRamValue(TXIPDU,_ISTOENABLED,TxIpduRamPtr->Com_TxFlags)== (uint8)COM_TRUE))
                                {
                                    sendIpduFlag_u16.isTimeoutReq = COM_TRUE;
                                    /* This flag is reset after starting Timeout monitoring*/
                                    Com_SetRamValue(TXIPDU,_ISTOENABLED,TxIpduRamPtr->Com_TxFlags,(uint8)COM_FALSE);
                                }
    #endif
                                sendIpduFlag_u16.isGwIpduSend = COM_TRUE;
                                Com_SendIpdu((PduIdType)Index_ui, sendIpduFlag_u16);

                            }
                        }
                    }
                } /* end of IPdu group started check */

                TxIPduConstPtr++ ;
                TxIpduRamPtr++;
            } /* end of for loop */
        }
    }
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
        }

/***************************************************************************************************
 Function name    : Com_WriteSigGwReceiveQueue
 Syntax           : Std_ReturnType Com_WriteSigGwReceiveQueue(ComRxPduId)
 Description      : this function writes into the Rx Gw queue and updated the pointers accordingly
 To Be considered before using this function
 --------------------------------------------

 Parameter        : ComRxPduId
 Return value     : Std_ReturnType
 ***************************************************************************************************/
FUNC(Std_ReturnType, COM_CODE) Com_WriteSigGwReceiveQueue( PduIdType ComRxPduId)
{
    Com_RxGwQueuePtrType l_RxGwQueuePtr_struc;

    l_RxGwQueuePtr_struc = &Com_RxGwQueue_S;
    /* The write operation need not be conditional,
     * 1. As the length of the queue is fixed and queue need not be updated for any new updates on the signal */
    l_RxGwQueuePtr_struc->RxGwQueuePtr[l_RxGwQueuePtr_struc->Com_RxGwQueueWrite_ux] = ComRxPduId;
    /* Perform a modulo to get to the next available location */
    l_RxGwQueuePtr_struc->Com_RxGwQueueWrite_ux = (l_RxGwQueuePtr_struc->Com_RxGwQueueWrite_ux + 1) % (COM_NUM_GWSRC_IPDUS+1);

    /* If the buffer is full and there is a request to write into the queue, It is taken care that no new request are recieved after that*/
    COM_REPORT_ERROR1((((l_RxGwQueuePtr_struc->Com_RxGwQueueWrite_ux) % (COM_NUM_GWSRC_IPDUS+1)) == l_RxGwQueuePtr_struc->Com_RxGwQueueRead_ux)
                , COMServiceId_MainFunctionRouteSignals, COM_E_PARAM)
    return(E_OK);
}

/***************************************************************************************************
 Function name    : Com_ReadSigGwReceiveQueue
 Syntax           : Std_ReturnType Com_WriteSigGwReceiveQueue(ComRxPduId)
 Description      : this function writes into the Rx Gw queue and updated the pointers accordingly
 --------------------------------------------

 Parameter        : ComRxPduId
 Return value     : Std_ReturnType
 ***************************************************************************************************/
static INLINE FUNC(Std_ReturnType, COM_CODE) Com_ReadSigGwReceiveQueue(    PduIdType* ComRxPduId, Com_RxGwQueueIndexType l_Com_RxGwQueueWrite_ux)
{
    Com_RxGwQueuePtrType l_RxGwQueuePtr_struc;
    uint8 retVal_u8;

    l_RxGwQueuePtr_struc = &Com_RxGwQueue_S;
    retVal_u8 = E_NOT_OK;

    /* This operation is performed before every read to confirm if the data is present in the queue */
    if(l_Com_RxGwQueueWrite_ux != l_RxGwQueuePtr_struc->Com_RxGwQueueRead_ux)
    {
        /* The Read operation need not be conditional,
         * 1. As the length of the queue is fixed and queue need not be updated for any new updates on the signal */
        *ComRxPduId = l_RxGwQueuePtr_struc->RxGwQueuePtr[l_RxGwQueuePtr_struc->Com_RxGwQueueRead_ux];
        /* Perform a modulo to get to the next available location */
        l_RxGwQueuePtr_struc->Com_RxGwQueueRead_ux = (l_RxGwQueuePtr_struc->Com_RxGwQueueRead_ux + 1) %(COM_NUM_GWSRC_IPDUS+1);
        retVal_u8 = E_OK;
    }

    return(retVal_u8);
}

#endif /* #ifdef COM_SIGNALGATEWAY */


/*<BASDKey>
*********************************************************************************************************
* $History___:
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
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
