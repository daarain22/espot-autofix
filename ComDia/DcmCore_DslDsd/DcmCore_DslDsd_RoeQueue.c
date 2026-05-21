/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C$
* $Name______:DcmCore_DslDsd_RoeQueue$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"

#if((DCM_ROE_ENABLED != DCM_CFG_OFF) && \
    (DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF) && \
    (DCM_CFG_ROE_QUEUE_ENABLED != DCM_CFG_OFF))

/* Global variables for ROE queue handling */
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION:[L] Size of object '%s' exceeds 32767 bytes - program does not conform strictly to ISO:C90 */
VAR(uint8,DCM_VAR)  Dcm_RoeTransmitQueue_au8[DCM_CFG_DSP_ROE_MAX_QUEUELEN][DCM_CFG_DSP_ROE_MAX_EVENTLEN];
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_DsldRoeIntenalType_tst,DCM_VAR) Dcm_DsldRoeScheduler_st;
VAR(Dcm_DsldRoeQueueType_tst  ,DCM_VAR) Dcm_DsldRoeQueue_ast[DCM_CFG_DSP_ROE_MAX_QUEUELEN];
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_DslDsdRoeQueueResponse :  This API will be called to store the ROE event response in the
 *                                ROE transmission queue.
 * \param           None
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsdRoeQueueResponse(void)
{
    #if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
    VAR(Std_ReturnType,AUTOMATIC) dataRetCompare_u8; /* Variable to store the comparison results */
    VAR(uint16_least,AUTOMATIC) cntrCt1_qu16; /* loop counter */
    VAR(uint32_least,AUTOMATIC) cntrCt2_qu32;
    #endif
    VAR(uint16,AUTOMATIC) cntrCt_u16; /* loop counter */
    VAR(boolean,AUTOMATIC) dataStoreRespQueue_b; /* Status to indicate queueing is required or not */
    VAR(uint8,AUTOMATIC)   idxTxQueue_u8;  /* TX Queue index */

    #if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
    /* Initialise the comparison result to E_NOT_OK */
    dataRetCompare_u8 = E_NOT_OK;
    #endif

    /* Initialise the variable to store the response in Queue */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    dataStoreRespQueue_b = TRUE;
    idxTxQueue_u8  = 0x0;

    /* Check if the scheduler is active */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(Dcm_DsldRoeScheduler_st.flgTxQueueActive_b == FALSE)
    {
        idxTxQueue_u8 = 0x0;
        /* Enable the scheduler and initialise the queue variables */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_DsldRoeScheduler_st.flgTxQueueActive_b  = TRUE;
        Dcm_DsldRoeScheduler_st.idxTxQueue_u8    = 0;
        Dcm_DsldRoeScheduler_st.idxTxResponse_u8 = 0;
        #if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
        Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8    = 0;
        #endif
    }
    else
    {
        #if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
        /* Comparison of event response is required only for positive event response */
        if(Dcm_Roe2ResponseType_en == DCM_DSLD_POS_RESPONSE)
        {
            /* Copy the SID value to the response buffer */
            Dcm_DsldRoe2_pcst->txbuffer_ptr[2] = Dcm_Roe2MesContext_st.idContext|0x40;

            /* Check if the current event response is already available in the queue */
            for(cntrCt1_qu16=0; (cntrCt1_qu16 < DCM_CFG_DSP_ROE_MAX_QUEUELEN); cntrCt1_qu16++)
            {
                /* Check if the event entry is active */
                /*MR12 RULE VIOLATION: The is required for implementation*/
                if((Dcm_DsldRoeQueue_ast[cntrCt1_qu16].flgEventActive_b != FALSE) && (Dcm_DsldRoeQueue_ast[cntrCt1_qu16].dataEventRespLen_u32 == (Dcm_Roe2MesContext_st.resDataLen+1)))
                {
                    /* Call DcmAppl API to compare the event response */
                    dataRetCompare_u8 = DcmAppl_DcmCompareRoeEventResponse(&Dcm_DsldRoe2_pcst->txbuffer_ptr[2],
                                                                    &Dcm_RoeTransmitQueue_au8[cntrCt1_qu16][0],
                                                                    (Dcm_Roe2MesContext_st.resDataLen+1)
                                                                   );
                    /* If the event response is already available in queue */
                    if(dataRetCompare_u8 == E_OK)
                    {
                        break;
                    }
                }
            }
            /* If the event already exists in the queue, overwrite the entry with the latest */
            if(dataRetCompare_u8 == E_OK)
            {
                /* loop for all the bytes in the event response */
                for(cntrCt2_qu32=0; (cntrCt2_qu32<Dcm_DsldRoeQueue_ast[cntrCt1_qu16].dataEventRespLen_u32); cntrCt2_qu32++)
                {   /* Overwrite the buffer */
                    Dcm_RoeTransmitQueue_au8[cntrCt1_qu16][cntrCt2_qu32] = Dcm_DsldRoe2_pcst->txbuffer_ptr[cntrCt2_qu32+2];
                }

                /* Disable storing as a new event response */
                /*MR12 RULE VIOLATION: The is required for implementation*/
                dataStoreRespQueue_b = FALSE;
            }
        }
        /* If storing is required */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        if(dataStoreRespQueue_b != FALSE)
        #endif
        {
            /* Make a copy of the variable */
            idxTxQueue_u8 = Dcm_DsldRoeScheduler_st.idxTxQueue_u8;

            /* If there exists an empty space in Transmission queue */
            if(idxTxQueue_u8 >= (DCM_CFG_DSP_ROE_MAX_QUEUELEN-1u))
            {
                /* If the Response index is non zero */
                if(Dcm_DsldRoeScheduler_st.idxTxResponse_u8 !=0)
                {   /* Set the Queue index to 0 */
                    idxTxQueue_u8 = 0;
                }
                else
                {       /* No empty space */
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    dataStoreRespQueue_b = FALSE;
                }
            }
            else if((idxTxQueue_u8 < Dcm_DsldRoeScheduler_st.idxTxResponse_u8) &&
                    ((idxTxQueue_u8+1) == Dcm_DsldRoeScheduler_st.idxTxResponse_u8))
            {
                /* No empty space */
                /*MR12 RULE VIOLATION: The is required for implementation*/
                dataStoreRespQueue_b = FALSE;
            }
            else
            {
                /* Increment the Queue index */
                idxTxQueue_u8++;
            }
			/* Update the global variable */
            Dcm_DsldRoeScheduler_st.idxTxQueue_u8 = idxTxQueue_u8;
        }
    }
    /* Storing of event response is required */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if(dataStoreRespQueue_b != FALSE)
    {
		/* Is this positive response */
        if(Dcm_Roe2ResponseType_en == DCM_DSLD_POS_RESPONSE)
        {
            /* Fill the SID info in positive response */
            Dcm_RoeTransmitQueue_au8[idxTxQueue_u8][0] = Dcm_Roe2MesContext_st.idContext|0x40u;

            /* Copy the response into ROE transmission queue */
            for(cntrCt_u16=0; cntrCt_u16 < Dcm_Roe2MesContext_st.resDataLen; cntrCt_u16++)
            {
                /* Copy the response */
                Dcm_RoeTransmitQueue_au8[idxTxQueue_u8][cntrCt_u16+1] = Dcm_Roe2MesContext_st.resData[cntrCt_u16];
            }
            /* Update the response data length */
            Dcm_DsldRoeQueue_ast[idxTxQueue_u8].dataEventRespLen_u32 = Dcm_Roe2MesContext_st.resDataLen+1u;
            Dcm_DsldRoeQueue_ast[idxTxQueue_u8].stEventConfStatus_u8 =  DCM_RES_POS_OK;
        }
        else
        {   /* Fill in the negative response to the Roe transmission queue */
            Dcm_RoeTransmitQueue_au8[idxTxQueue_u8][0] = DCM_NEGRESPONSE_INDICATOR;
            Dcm_RoeTransmitQueue_au8[idxTxQueue_u8][1] = Dcm_Roe2MesContext_st.idContext;
            Dcm_RoeTransmitQueue_au8[idxTxQueue_u8][2] = Dcm_DsldRoe2_pcst->txbuffer_ptr[2];
            /* Update the response data length */
            Dcm_DsldRoeQueue_ast[idxTxQueue_u8].dataEventRespLen_u32 = 0x03;
            Dcm_DsldRoeQueue_ast[idxTxQueue_u8].stEventConfStatus_u8 =  DCM_RES_NEG_OK;
        }
        /* Copy the SID, RxPduId values and update the event status */
        Dcm_DsldRoeQueue_ast[idxTxQueue_u8].dataRoeRxPduId_u8    = Dcm_Roe2MesContext_st.dcmRxPduId;
        Dcm_DsldRoeQueue_ast[idxTxQueue_u8].dataEventSID_u8      = Dcm_Roe2MesContext_st.idContext;
        #if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
        /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_DsldRoeQueue_ast[idxTxQueue_u8].flgEventActive_b = TRUE;
        #endif
    }
}

/**
 **************************************************************************************************
 * Dcm_DslDsdRoeEventProcess :  This API will be called by Dcm_MainFunction to perform the processing
 *                               of the ROE event responses stored in the transmission queue and
 *                               monitoring the inter-message time between two event responses.
 * \param           None
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsdRoeEventProcess(void)
{
    VAR(PduIdType,AUTOMATIC) idxTxQueue_u8; /* Local variable to store the TxPdu of the event response */
    VAR(PduIdType,AUTOMATIC) dataRoeRxPduId_u8; /* Local variable to store the RxPdu of the event response */

    /* Monitoring of ROE time between two event responses */
    DCM_RoeTimerProcess(Dcm_DsldRoeScheduler_st.dataInterMsgTimer_u32)

    /* Check if the queue is active - minimum one of the event response exists in transmission queue */
    /* AND check if Dcm is waiting for the confirmation of the previous transmitted ROE event -- Multicore changes*/
	/* The ROE transmission queue shall not be processed if the ROE oueue state is DCM_ROE_QUEUE_WAITFORCONFIRMATION*/
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if((Dcm_DsldRoeScheduler_st.flgTxQueueActive_b != FALSE)&&(Dcm_DsldRoeScheduler_st.stRoeQueueState_st != DCM_ROE_QUEUE_WAITFORCONFIRMATION))
    {
        /* If the ROE timer between two events has been elapsed */
        if(DCM_TimerElapsed(Dcm_DsldRoeScheduler_st.dataInterMsgTimer_u32))
        {
            /* Fill the PDU info structure */
            Dcm_DsldRoe2PduInfo_st.SduLength = (PduLengthType)
                    Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].dataEventRespLen_u32;
            Dcm_DsldRoe2PduInfo_st.SduDataPtr =
                    &Dcm_RoeTransmitQueue_au8[Dcm_DsldRoeScheduler_st.idxTxResponse_u8][0];

            /* Check if the ComM is in full communication mode */
            if(DCM_CHKFULLCOMM_MODE(Dcm_DsldConnTable_pcst[Dcm_DsldRxTable_pcu8[Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].dataRoeRxPduId_u8]].channel_idx_u8))
            {   /* Copy the RX and TX PduId values to local variables */
                dataRoeRxPduId_u8 = Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].dataRoeRxPduId_u8;
                idxTxQueue_u8 = Dcm_DsldConnTable_pcst[Dcm_DsldRxTable_pcu8[dataRoeRxPduId_u8]].roetype2_txpdu_u8;

                /* Trigger the TX in PduR */
                if(PduR_DcmTransmit(idxTxQueue_u8,&Dcm_DsldRoe2PduInfo_st) != E_OK)
                {
                    #if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
                    /* Increment the counter for retry attempts */
                    Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8++;

                    /* Check if the retry attempts has reached maximum */
                    if(Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8 > DCM_CFG_ROE_NUMRETRY_ATTEMPTS)
                    #endif
                    {
                        #if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
                        /* Reset the Retry attempts counter */
                        Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8 = 0;
                        #endif
                        /* Provide the confirmation to application with negative result */
                        if(Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].stEventConfStatus_u8 \
                                                                                                == DCM_RES_POS_OK)
                        {   /* Call the API to reset the current event and point to the next event */
                        	Dcm_DslDsdRoeEventConfirmation(DCM_RES_POS_NOT_OK);
                        }
                        else
                        {   /* Call the API to reset the current event and point to the next event */
                        	Dcm_DslDsdRoeEventConfirmation(DCM_RES_NEG_NOT_OK);
                        }
                        /* Reset the ROE Queue state machine */
                        /* Multicore: The RoeType2 Statemachine ensures that there is no parallel write when this code is reached
                        * The ROE Type2 handling will ensure that when the ROE state machine is busy, no other ROE event will be accepted
                        * and hence the Roe state will not be modified in parallel. So no locks needed */
                        Dcm_DsldRoeScheduler_st.stRoeQueueState_st = DCM_ROE_QUEUE_INIT;
                    }
                }
                else
                {   /* Move the ROE Queue state to confirmation state */
                    /* Multicore: The RoeType2 Statemachine ensures that there is no parallel write when this code is reached
                     * The ROE Type2 handling will ensure that when the ROE state machine is busy, no other ROE event will be accepted
                     * and hence the Roe state will not be modified in parallel. So no locks needed */
                    /* Move the ROE Queue state to confirmation state */
                    Dcm_DsldRoeScheduler_st.stRoeQueueState_st = DCM_ROE_QUEUE_WAITFORCONFIRMATION;
                }
            }
            else
            {

            	/* Channel is not in FULL_COMM;Can't send response .Reset the ROE Queue state machine*/
						#if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
                        /* Reset the Retry attempts counter */
                        Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8 = 0;
                        #endif
                        /* Provide the confirmation to application with negative result */
                        if(Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].stEventConfStatus_u8 \
                                                                                                == DCM_RES_POS_OK)
                        {   /* Call the API to reset the current event and point to the next event */
                        	Dcm_DslDsdRoeEventConfirmation(DCM_RES_POS_NOT_OK);
                        }
                        else
                        {   /* Call the API to reset the current event and point to the next event */
                        	Dcm_DslDsdRoeEventConfirmation(DCM_RES_NEG_NOT_OK);
                        }
                /* Multicore: The RoeType2 Statemachine ensures that there is no parallel write when this code is reached
                 * The ROE Type2 handling will ensure that when the ROE state machine is busy, no other ROE event will be accepted
                 * and hence the Roe state will not be modified in parallel. So no locks needed */

                 Dcm_DsldRoeScheduler_st.stRoeQueueState_st = DCM_ROE_QUEUE_INIT;
            	/* Report development error "DCM_E_FULLCOMM_DISABLED " to DET module if the DET module is enabled */
            	DCM_DET_ERROR(DCM_ROEPROCESS_ID , DCM_E_FULLCOMM_DISABLED )
            }
        }
    }
}

/**
 **************************************************************************************************
 * Dcm_DslDsdRoeEventConfirmation :This API will be called to perform post processing operation after
 *                                transmission of the event response stored in the response queue.
 *                                In this function the confirmation results will be evaluated, the
 *                                retry counter will be incremented and Application confirmation will
 *                                be provided with the results.
 * \param           dataConfirmResult_u8: Confirmation result
 *
 * \retval          None
 * \seealso
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsdRoeEventConfirmation(VAR(Dcm_ConfirmationStatusType,AUTOMATIC) dataConfirmResult_u8)
{
    /* Give ROE confirmation to application */
    DcmAppl_DcmConfirmationROE(Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].dataEventSID_u8,
                               Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].dataRoeRxPduId_u8,
                               dataConfirmResult_u8);

    #if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
    /* Update the event status to not active state */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].flgEventActive_b = FALSE;
    #endif

    #if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
    /* Reset the Retry attempts counter */
    Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8 = 0x0;
    #endif

    /* Check if the response index and queue index are different */
    if(Dcm_DsldRoeScheduler_st.idxTxQueue_u8 != Dcm_DsldRoeScheduler_st.idxTxResponse_u8)
    {   /* Check if the response index has reached the max value*/
        if(Dcm_DsldRoeScheduler_st.idxTxResponse_u8 != (DCM_CFG_DSP_ROE_MAX_QUEUELEN-1u))
        {
            /* Increment the event response index */
            Dcm_DsldRoeScheduler_st.idxTxResponse_u8++;
        }
        else
        {   /* Assign the response index to the first entry */
            Dcm_DsldRoeScheduler_st.idxTxResponse_u8 = 0;
        }
    }
    else
    {   /* Reset the ROE event scheduler */
        Dcm_DslDsd_ResetROEScheduler();
    }

    /* Restart the Inter-message time only if the transmission of event response is successful */
    if((dataConfirmResult_u8 == DCM_RES_POS_OK) || (dataConfirmResult_u8 == DCM_RES_NEG_OK))
    {
        /* Start the Roe Inter-message timer */
        DCM_RoeTimerStart(Dcm_DsldRoeScheduler_st.dataInterMsgTimer_u32, DCM_CFG_ROE_INTERMESSAGE_TIME)
    }
}

/**
 **************************************************************************************************
 * Dcm_DslDsdRoeProcessConfirm :This API will be called evaluate the TX confirmation results
 *                                     and handling of retry counters. From this API the confirmation
 *                                     will be provided to application on the results of transmission
 * \param           dataResult_u8: TX confirmation results
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsdRoeProcessConfirm(VAR(NotifResultType,AUTOMATIC) dataResult_u8)
{
    VAR(Dcm_ConfirmationStatusType,AUTOMATIC) stConfirm_u8; /* Local variable */
    /* Reset the ROE Queue state machine */
    /* Multicore: The RoeType2 Statemachine ensures that there is no parallel write when this code is reached */
    /* No ROE event will be processed till the confirmation is received for the active event under processing */
    Dcm_DsldRoeScheduler_st.stRoeQueueState_st = DCM_ROE_QUEUE_INIT;
    stConfirm_u8 = Dcm_DsldRoeQueue_ast[Dcm_DsldRoeScheduler_st.idxTxResponse_u8].stEventConfStatus_u8;

    #if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
    /* Check if the result is negative */
    if(dataResult_u8 != NTFRSLT_OK)
    {   /* Increment the counter for retry attempts */
        Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8++;

        /* Check if the retry attempts has reached the maximum */
        if(Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8 > DCM_CFG_ROE_NUMRETRY_ATTEMPTS)
        {
            /* Reset the Retry attempts counter */
            Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8 = 0;

            /* Check if the positive response is stored */
            if(stConfirm_u8 == DCM_RES_POS_OK)
            {   /* Change the confirmation result */
                stConfirm_u8 = DCM_RES_POS_NOT_OK;
            }
            else
            {   /* Change the confirmation result */
                stConfirm_u8 = DCM_RES_NEG_NOT_OK;
            }
            /* Call the API to reset the current event and point to next event */
            Dcm_DslDsdRoeEventConfirmation(stConfirm_u8);
        }
    }
    else
    {   /* Call the API to reset the current event and point to the next event */
    	Dcm_DslDsdRoeEventConfirmation(stConfirm_u8);
    }
    #else
    /* Check if the result is negative */
    if(dataResult_u8 != NTFRSLT_OK)
    {
        /* Check if the positive response is stored */
        if(stConfirm_u8 == DCM_RES_POS_OK)
        {   /* Change the confirmation result */
            stConfirm_u8 = DCM_RES_POS_NOT_OK;
        }
        else
        {   /* Change the confirmation result */
            stConfirm_u8 = DCM_RES_NEG_NOT_OK;
        }
    }
    /* Call the API to reset the current event and point to the next event */
    Dcm_DslDsdRoeEventConfirmation(stConfirm_u8);
    #endif
}

/**
 **************************************************************************************************
 * Dcm_DslDsd_ResetROEScheduler :This API will be called to reset the ROE event scheduler.
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsd_ResetROEScheduler(void)
{
    #if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
    VAR(uint8,AUTOMATIC) cntrCt_u16; /* loop counter */
    #endif

    /* Stop ROE scheduler and initialise the queue variables */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_DsldRoeScheduler_st.flgTxQueueActive_b  = FALSE;
    Dcm_DsldRoeScheduler_st.idxTxQueue_u8    = 0;
    Dcm_DsldRoeScheduler_st.idxTxResponse_u8 = 0;
    #if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
    Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8    = 0;
    #endif
    /* Reset the ROE Queue state machine */
    /* Multicore: The API Dcm_DslDsd_ResetROEScheduler() is called only from Dcm_Init or during Session change or when ROE stop is triggered */
    /* There is no chance that ROE scheduler and the services can be active at the same time, So no parallel access and no lock needed*/
    Dcm_DsldRoeScheduler_st.stRoeQueueState_st = DCM_ROE_QUEUE_INIT;

    #if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
    for(cntrCt_u16=0; cntrCt_u16 < DCM_CFG_DSP_ROE_MAX_QUEUELEN; cntrCt_u16++)
    {   /* Reset the event status */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        Dcm_DsldRoeQueue_ast[cntrCt_u16].flgEventActive_b = FALSE;
    }
    #endif
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#if(DCM_ROE_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_RoeSendFinalResponse :This API will be called by the application to transmit the Final response
 *                           when the window timer expires in application.
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(Std_ReturnType,DCM_CODE) Dcm_RoeSendFinalResponse (CONST(Dcm_MsgType,AUTOMATIC)    MsgPtr,
                                                        VAR(Dcm_MsgLenType,AUTOMATIC) MsgLen,
                                                        VAR(PduIdType,AUTOMATIC)      DcmRxPduId)
{
    VAR(Dcm_MsgType,AUTOMATIC) adrSrc_pu8;
    VAR(Dcm_MsgType,AUTOMATIC) adrDest_pu8;
    VAR(uint16,AUTOMATIC) idxIndex_u16;
    VAR(Std_ReturnType,AUTOMATIC) dataReturnValue_u8;
    VAR(uint8,AUTOMATIC) dataProtocolId_u8;
    VAR(boolean,AUTOMATIC) roeTxStatus_b;

#if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
    VAR(Dcm_DsldDslStatesType_ten, AUTOMATIC) stDslPreemptionState_en;
#endif

    #if((DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_ROE_QUEUE_ENABLED != DCM_CFG_OFF))
    VAR(uint8,AUTOMATIC)  idxTxQueue_u8;        /* Local variable for Queue Index */
    VAR(uint8,AUTOMATIC)  idxTxResponse_u8;     /* Local variable for Response Index */
    #endif

    /* Copy the buffer pointer */
    adrDest_pu8 = MsgPtr;
    /*MR12 RULE VIOLATION: The is required for implementation*/
    roeTxStatus_b = FALSE;

    /* Initialise the return value */
    dataReturnValue_u8   = E_NOT_OK;
    /* Copy the protocol id and the buffer pointer */
    if((DcmRxPduId < DCM_CFG_NUM_RX_PDUID) && (adrDest_pu8!=NULL_PTR))
    {
    	/* Get the index of the protocol corresponding to the RxPduId received */
        dataProtocolId_u8 = Dcm_DsldConnTable_pcst[Dcm_DsldRxTable_pcu8[DcmRxPduId]].protocol_num_u8;

        /* If the protocol supports ROE */
        if(Dcm_DsldProtocol_pcst[dataProtocolId_u8].roe_info_pcs != NULL_PTR)
        {
        	/* Check if full communication mode is available, RxPdu is valid and Communication is active */
            /*MR12 RULE VIOLATION: The is required for implementation*/
			if((DCM_CHKFULLCOMM_MODE(Dcm_DsldConnTable_pcst[Dcm_DsldRxTable_pcu8[DcmRxPduId]].channel_idx_u8)) &&  (Dcm_DsldGlobal_st.flgCommActive_b != FALSE))
			{
				/* Check if enough buffer is available */
				if(MsgLen < Dcm_DsldProtocol_pcst[dataProtocolId_u8].roe_info_pcs->txbuffer_length_u32)
				{
					if((DCM_PRV_DSLD_TYPE1 == (Dcm_DsldProtocol_pcst[dataProtocolId_u8].roe_info_pcs)->roerdpi_type_u8))
					{
						/* Check if DCM is free */
                        /* Below section of the code is to protect the state transition from IDLE or
                         * READY_FOR_RECEPTION to ROETYPE1_RECEIVED, it is possible that other state
                         * transitions from these states can also be triggered in parallel from other
                         * contexts, thus this lock is needed
                         */

                        /* Multicore: Lock needed here to avoid parallel DSL state update in Rx and Tx confirmation calls */
                        SchM_Enter_Dcm_Global_NoNest();

						if((Dcm_DsldGlobal_st.stDslState_en == DSL_READY_FOR_RECEPTION)&&(Dcm_DsldGlobal_st.stDsdState_en == DSD_IDLE))
						{

                            #if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
                            stDslPreemptionState_en = Dcm_DsldGlobal_st.stDslPreemptionState_en;
                            /* Multicore: When the protocol preemption has been initiated then this request should not be accepted */
                            if((stDslPreemptionState_en != DSL_STOP_PROTOCOL)&& (stDslPreemptionState_en != DSL_STOP_ROE))
                            #endif
                            {
                                   /*MR12 RULE VIOLATION: The is required for implementation*/
                                    roeTxStatus_b = TRUE;
                                    /* Accept the final response for transmission */
                                    Dcm_DsldGlobal_st.stDslState_en       = DSL_ROETYPE1_RECIEVED;
                                    Dcm_DsldTransmit_st.stDslNextState_en = DSL_READY_FOR_RECEPTION;
                                    Dcm_DsldGlobal_st.stDsdState_en      = DSD_SEND;

                            }
						}
                        SchM_Exit_Dcm_Global_NoNest();

                        if(roeTxStatus_b)
                        {

                            /* Copy the source buffer pointer */
                            adrSrc_pu8 = Dcm_DsldProtocol_pcst[dataProtocolId_u8].roe_info_pcs->txbuffer_ptr;

                             /* Copy the RxPdu value to global variables */
                            /* Multicore: No locking necessary as Dcm_DsldGlobal_st.dataActiveRxPduId_u8 is an atomic variable and
                               there is no parallel writing due to DSL state machine handling */
                             Dcm_DsldGlobal_st.dataActiveRxPduId_u8 = DcmRxPduId;

                             Dcm_DsldMsgContext_st.dcmRxPduId    = DcmRxPduId;

                             /* Update ROE information */
                             Dcm_DsldGlobal_st.dataSid_u8 = 0x86;
                             Dcm_DsldMsgContext_st.msgAddInfo.sourceofRequest = DCM_ROE_SOURCE;
                             /* Suppress positive bit is reset as this feature is not used */
                             /*MR12 RULE 10.3 VIOLATION: The is required for implementation*/
                             Dcm_DsldMsgContext_st.msgAddInfo.suppressPosResponse = FALSE;
                             Dcm_DsldGlobal_st.stResponseType_en = DCM_DSLD_POS_RESPONSE;
                             Dcm_DsldMsgContext_st.resDataLen = MsgLen;
                             /*MR12 RULE VIOLATION: The is required for implementation*/
                             Dcm_DsldGlobal_st.dataResponseByDsd_b = FALSE;

                             /* Copy the ROE structure information */
                             Dcm_DsldRoeRdpi_pcst = Dcm_DsldProtocol_pcst[dataProtocolId_u8].roe_info_pcs;
                             Dcm_DsldGlobal_st.adrActiveTxBuffer_tpu8 = Dcm_DsldRoeRdpi_pcst->txbuffer_ptr;

                             /* Set the service table by storing active service table Id */
                             Dcm_DsldGlobal_st.dataOldSrvtable_u8 = Dcm_DsldGlobal_st.datActiveSrvtable_u8;

                             adrSrc_pu8 = &(Dcm_DsldGlobal_st.adrActiveTxBuffer_tpu8[3]);

                             /* Evaluate the addressing information */
                             /* Multicore: No locking necessary as Dcm_DsldGlobal_st.dataActiveRxPduId_u8 is an atomic variable and
                                there is no parallel writing due to DSL state machine handling */
                             if(Dcm_DsldGlobal_st.dataActiveRxPduId_u8 >= DCM_INDEX_FUNC_RX_PDUID)
                             {
                                 Dcm_DsldMsgContext_st.msgAddInfo.reqType = DCM_PRV_FUNCTIONAL_REQUEST;
                             }
                             else
                             {
                                 Dcm_DsldMsgContext_st.msgAddInfo.reqType = DCM_PRV_PHYSICAL_REQUEST;
                             }
                             /* Copy the request and free the buffer */
                             for(idxIndex_u16 = (uint16)MsgLen; idxIndex_u16 != 0x00; idxIndex_u16--)
                             {
                                 *adrSrc_pu8 = *adrDest_pu8;
                                 /* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
                                 adrSrc_pu8++;
                                 /* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
                                 adrDest_pu8++;
                             }
                             /* Send the response */
                             Dcm_ProcessingDone (&Dcm_DsldMsgContext_st);
                             /* Return the positive response */
                             dataReturnValue_u8   = E_OK;
						}
					}
					else
					{
						#if(DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)
						if((DCM_PRV_DSLD_TYPE2 == (Dcm_DsldProtocol_pcst[dataProtocolId_u8].roe_info_pcs)->roerdpi_type_u8))
						{
							#if(DCM_CFG_ROE_QUEUE_ENABLED != DCM_CFG_OFF)
							/* Initialise the return value */
							dataReturnValue_u8 = E_OK;

							/* Check if the Transmission queue is active */
							/*MR12 RULE VIOLATION: The is required for implementation*/
							if(Dcm_DsldRoeScheduler_st.flgTxQueueActive_b != FALSE)
							{   /* Take a local copy of variables */
								idxTxQueue_u8    = Dcm_DsldRoeScheduler_st.idxTxQueue_u8;
								idxTxResponse_u8 = Dcm_DsldRoeScheduler_st.idxTxResponse_u8;

								/* Check if the Transmission queue is full */
								/* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
								if(idxTxQueue_u8 >= (DCM_CFG_DSP_ROE_MAX_QUEUELEN-1))
								{   /* Check if the queue is free */
									if (idxTxResponse_u8 !=0)
									{   /* Allocate the queue */
										idxTxQueue_u8 = 0x0;
									}
									else
									{   /* The transmission queue is full, reject the request */
										dataReturnValue_u8 = E_NOT_OK;
									}
								}
								/* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
								else if((idxTxQueue_u8 < idxTxResponse_u8) &&
										((idxTxQueue_u8+1) == idxTxResponse_u8))
								{   /* The transmission queue is full, reject the request */
									dataReturnValue_u8 = E_NOT_OK;
								}
								else
								{   /* Allocate the queue */
									idxTxQueue_u8++;
								}

								/* Copy the queue index */
								Dcm_DsldRoeScheduler_st.idxTxQueue_u8 = idxTxQueue_u8;

							}
							else
							{
								/* Reset the local variable */
								idxTxQueue_u8    = 0x0u;

								/* Enable the queue handling */
								/*MR12 RULE VIOLATION: The is required for implementation*/
								Dcm_DsldRoeScheduler_st.flgTxQueueActive_b  = TRUE;
								Dcm_DsldRoeScheduler_st.idxTxQueue_u8    = 0u;
								Dcm_DsldRoeScheduler_st.idxTxResponse_u8 = 0u;
								#if(DCM_CFG_ROE_NUMRETRY_ATTEMPTS != 0)
								Dcm_DsldRoeScheduler_st.cntrTxRetryAtt_u8    = 0u;
								#endif

							}
							/* Final response can be queued */
							if(dataReturnValue_u8 == E_OK)
							{
								/* Fill the SID info in positive response */
								Dcm_RoeTransmitQueue_au8[idxTxQueue_u8][0] = 0xC6u;

								/* Copy the response into ROE transmission queue */
								/* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
								for(idxIndex_u16=0; idxIndex_u16 < (uint16)MsgLen; idxIndex_u16++)
								{
									/* Copy the response */
									Dcm_RoeTransmitQueue_au8[idxTxQueue_u8][idxIndex_u16+1] = *adrDest_pu8;
									/* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
									adrDest_pu8++;
								}
								/* Update the response information */
								Dcm_DsldRoeQueue_ast[idxTxQueue_u8].dataEventRespLen_u32 = MsgLen+1u;
								Dcm_DsldRoeQueue_ast[idxTxQueue_u8].stEventConfStatus_u8 =  DCM_RES_POS_OK;
								Dcm_DsldRoeQueue_ast[idxTxQueue_u8].dataRoeRxPduId_u8 = DcmRxPduId;
								Dcm_DsldRoeQueue_ast[idxTxQueue_u8].dataEventSID_u8 = 0x86u;

								#if(DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF)
								/*MR12 RULE VIOLATION: The is required for implementation*/
								Dcm_DsldRoeQueue_ast[idxTxQueue_u8].flgEventActive_b = TRUE;
								#endif
							}
							#else
							/* Check if any event response is under processing */
							if(Dcm_DsdRoe2State_en == DSD_IDLE)
							{   /* Change the ROE state */
								Dcm_DsdRoe2State_en = DSD_SEND;
								/* Get the ROE structure */
								Dcm_DsldRoe2_pcst = Dcm_DsldProtocol_pcst[dataProtocolId_u8].roe_info_pcs;

								/* Update the response type to positive response */
								Dcm_Roe2ResponseType_en = DCM_DSLD_POS_RESPONSE;
								/* Update the ROE message context table */
								Dcm_Roe2MesContext_st.dcmRxPduId = DcmRxPduId;
								Dcm_Roe2MesContext_st.idContext  = 0x86;
								Dcm_Roe2MesContext_st.resDataLen = MsgLen;
								Dcm_Roe2MesContext_st.msgAddInfo.sourceofRequest = DCM_ROE_SOURCE;
								/*MR12 RULE VIOLATION: The is required for implementation*/
								Dcm_Roe2MesContext_st.msgAddInfo.suppressPosResponse = FALSE;

								/* Fill the addressing mode info (physical or functional) */
								if(Dcm_Roe2MesContext_st.dcmRxPduId >= DCM_INDEX_FUNC_RX_PDUID)
								{
									Dcm_Roe2MesContext_st.msgAddInfo.reqType = DCM_PRV_FUNCTIONAL_REQUEST;
								}
								else
								{
									Dcm_Roe2MesContext_st.msgAddInfo.reqType = DCM_PRV_PHYSICAL_REQUEST;
								}

								/* Copy the source buffer pointer */
								adrSrc_pu8 = &Dcm_DsldRoe2_pcst->txbuffer_ptr[3];
								/* Copy the request and free the buffer */
								for(idxIndex_u16 = (uint16)MsgLen; idxIndex_u16 != 0x00; idxIndex_u16--)
								{
									*adrSrc_pu8 = *adrDest_pu8;
									adrSrc_pu8++;
									adrDest_pu8++;
								}
								/* Finish processing */
								Dcm_ProcessingDone(&Dcm_Roe2MesContext_st);
							}
							else
							{
								/* Reject the request since one request is under processing */
								dataReturnValue_u8   = E_NOT_OK;
							}
							#endif
						}
						#endif
					}
				}
			}
		}
    }
    return(dataReturnValue_u8);
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.9.0.0; 1     30.12.2014 GET1COB
*   CSCRM00718917
* 
* AR40.9.0.0; 0     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.8.0.0; 3     14.08.2014 GET1COB
*   CSCRM00707984
* 
* AR40.8.0.0; 2     25.07.2014 GET1COB
*   CSCRM00697150
* 
* AR40.8.0.0; 1     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 7     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 6     15.11.2013 GIN9COB
*   CSCRM00587423
* 
* AR40.7.0.0; 5     13.11.2013 GIN9COB
*   CSCRM00588368
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
