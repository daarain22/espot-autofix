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
* $Name______:DcmCore_DslDsd_Roe$
* $Variant___:AR40.10.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


#if((DCM_ROE_ENABLED != DCM_CFG_OFF)||(DCM_CFG_RDPI_ENABLED != DCM_CFG_OFF))
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Pointer to hold the active ROE conf structure */
P2CONST(Dcm_RoeRdpiInfo_type,DCM_VAR,DCM_INTERN_CONST) Dcm_DsldRoeRdpi_pcst;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(StatusType,DCM_VAR) Dcm_RoeRdpiType1TimerStatus_uchr; /* global variable to get the return value of GetCounterValue for Timer related funtions*/
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(StatusType,DCM_VAR) Dcm_RoeType2TimerStatus_uchr ; /* global variable to get the return value of GetCounterValue for Timer related funtions*/
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#if(DCM_ROE_ENABLED != DCM_CFG_OFF)


#if(DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_DsldDsdStatesType_ten,DCM_VAR) Dcm_DsdRoe2State_en;      /* ROE2 DSD state */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_MsgContextType,DCM_VAR) Dcm_Roe2MesContext_st;        /* ROE2 message context table */
VAR(Dcm_DsldResponseType_ten,DCM_VAR) Dcm_Roe2ResponseType_en;    /* ROE2 response type */
VAR(PduInfoType,DCM_VAR) Dcm_DsldRoe2PduInfo_st;             /* ROE2 PDU info structure*/
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(uint8,DCM_VAR) Dcm_DsldSrvIndex_u8;                     /* ROE2 Index to service in table*/
VAR(NotifResultType,DCM_VAR) Dcm_Roe2TxResult_u8;              /* ROE2 Tx confirmation result */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
P2CONST(Dcm_RoeRdpiInfo_type,DCM_VAR,DCM_INTERN_CONST) Dcm_DsldRoe2_pcst; /* Ptr to Roe info structure */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#if(DCM_CFG_DSP_ROE_DEMDTCQUEUEING_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(DcmDspRoeQueuedDTC_tst,DCM_VAR) s_Dcm_RoeQueuedDtc_st[DCM_CFG_DSP_ROE_DEMDTCQUEUE_SIZE];        /* Structure array to queue the DTCs */
static VAR(boolean,DCM_VAR) s_DcmRoeQueueDtc_b;        /*Is queueing necessary */
static VAR(uint8,DCM_VAR) s_DcmFrontofQueue_u8;        /*Front portion of the queue index*/
static VAR(uint8,DCM_VAR) s_DcmRearofQueue_u8;        /*rear portion of the queue index*/
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#if(DCM_CFG_DSP_ROE_DEMDTCQUEUEING_ENABLED != DCM_CFG_OFF)
/**
 **************************************************************************************************
 * Dcm_InitializeRoeDtcCircularQueue : This function is used only to init the circular queue
 *                                      to default value 0xFF
 *
 * \param           Void
 *
 *
 *
 * \retval         void
 *
 * \seealso
 *
 **************************************************************************************************
**/

FUNC(void,DCM_CODE) Dcm_InitializeRoeDtcCircularQueue(void)
{
    /*MR12 RULE VIOLATION: The is required for implementation*/
    s_DcmRoeQueueDtc_b=FALSE;
    s_DcmFrontofQueue_u8=0xFF;
    s_DcmRearofQueue_u8=0xFF;
}
#endif

/**
 **************************************************************************************************
 * Dcm_ResponseOnOneEvent : Function called by the ROE service whenever the event occurred.
 *                          This function is not re-entrant function and it not called in other than
 *                          Dcm_MainFunction() task.
 *
 * \param          Dcm_MsgType MsgPtr :    Pointer to buffer which contains the request
 *                 Dcm_MsgLenType MsgLen : Length of the request
 *                 PduIdType DcmRxPduId  : Rx PDU id on which ROE request is received.
 *
 * \retval         DCM_E_OK: ResponseOnOneEvent request is accepted by DCM ,
 *                 DCM_E_ROE_NOT_ACCEPTED: ResponseOnOneEvent request is not accepted by DCM
 * \seealso
 *
 **************************************************************************************************
**/

FUNC(Dcm_StatusType,DCM_CODE) Dcm_ResponseOnOneEvent( CONST(Dcm_MsgType,AUTOMATIC) MsgPtr,
                                                      VAR(Dcm_MsgLenType, AUTOMATIC) MsgLen,
                                                      VAR(PduIdType,AUTOMATIC) DcmRxPduId
                                                    )
{

    VAR(Dcm_StatusType,AUTOMATIC) dataReturnValue_u8;
    VAR(uint8,AUTOMATIC) idxProtocol_u8;
    VAR(boolean,AUTOMATIC) dataStartProtocol_b;
    VAR(uint16_least,AUTOMATIC) idxIndex_qu16;
    VAR(Dcm_MsgType,AUTOMATIC) adrSrc_pu8;
    VAR(Dcm_MsgType,AUTOMATIC) adrDest_pu8;
    VAR(boolean,AUTOMATIC) roeReqAccepted_b;
#if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
    VAR(Dcm_DsldDslStatesType_ten, AUTOMATIC) stDslPreemptionState_en;
#endif

    #if((DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_ROE_QUEUE_ENABLED != DCM_CFG_OFF))
    VAR(uint8,AUTOMATIC) idxTxQueue_u8;     /* Local variable for Queue Index */
    VAR(uint8,AUTOMATIC) idxTxResponse_u8;  /* Local variable for Response Index */
    #endif

#if(DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)
    VAR(uint8,AUTOMATIC) nrService_u8;
    VAR(uint8,AUTOMATIC) idxIndex_u8;
    P2CONST(Dcm_Dsld_ServiceType,AUTOMATIC,DCM_INTERN_CONST)  adrSrvTable_pcst;
#endif
    /* Copy the buffer pointer */
    adrDest_pu8 = MsgPtr;
    /*MR12 RULE VIOLATION: The is required for implementation*/
    dataStartProtocol_b = FALSE;
    idxProtocol_u8 = 0x0;
    adrSrc_pu8 = NULL_PTR;
    /* Initialize the flag to reject ROE event during initialization */
    /*MR12 RULE VIOLATION: The is required for implementation*/
    roeReqAccepted_b = FALSE;

    /* Initialize the value to ROE not accepted */
    dataReturnValue_u8 = DCM_E_ROE_NOT_ACCEPTED;
    /*MR12 RULE VIOLATION: The is required for implementation*/
    if((Dcm_isInitialised_b!=FALSE) && (Dcm_acceptRequests_b !=FALSE))
    {
		/* Check for validity of RxPdu before accepting for processing */
		if((DcmRxPduId < DCM_CFG_NUM_RX_PDUID)&&(adrDest_pu8 != NULL_PTR))
		{   /* Update the local variables */
			idxProtocol_u8 = Dcm_DsldConnTable_pcst[Dcm_DsldRxTable_pcu8[DcmRxPduId]].protocol_num_u8;
			/* Check if the protocol corresponding to the RxPduId passed supports ROE */
			if(Dcm_DsldProtocol_pcst[idxProtocol_u8].roe_info_pcs != NULL_PTR)
			{
				adrSrc_pu8        = Dcm_DsldProtocol_pcst[idxProtocol_u8].roe_info_pcs->txbuffer_ptr;
				dataReturnValue_u8   = DCM_E_OK;
			}
			/* RxPduId passed by application is owned by protocol that does not support ROE */
			else
			{
				dataReturnValue_u8   = DCM_E_ROE_NOT_ACCEPTED;
			}
		}

		/* Protocols buffer should be greater than or equal to request length and check if the protocol is available
		in the current active config set*/
		if((DCM_CHKFULLCOMM_MODE(Dcm_DsldConnTable_pcst[Dcm_DsldRxTable_pcu8[DcmRxPduId]].channel_idx_u8)) &&
		   (dataReturnValue_u8 == DCM_E_OK) &&
		   (MsgLen <= Dcm_DsldProtocol_pcst[idxProtocol_u8].roe_info_pcs->txbuffer_length_u32)
	#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF )
			&&
		   (((Dcm_DsldProtocol_pcst[idxProtocol_u8].Config_Mask) & (Dcm_ActiveConfiguration_u8)) != 0)
	#endif
		  )
		{
            /* Lock required here to maintain consistency within Dcm_DsldGlobal_st structure */
            SchM_Enter_Dcm_Global_NoNest();
			/* check whether any protocol is active in DCM */
            /*MR12 RULE VIOLATION: The is required for implementation*/
            /*MR12 RULE VIOLATION: The is required for implementation*/
			if((Dcm_DsldGlobal_st.flgCommActive_b == FALSE)&&(Dcm_DsldGlobal_st.stDslState_en == DSL_READY_FOR_RECEPTION))
			{
				/* Activate the protocol */
				/* Update the global variables  */
				Dcm_DsldGlobal_st.idxCurrentProtocol_u8 = idxProtocol_u8;
				Dcm_DsldGlobal_st.nrActiveConn_u8      = Dcm_DsldRxTable_pcu8[DcmRxPduId];
				Dcm_DsldGlobal_st.datActiveSrvtable_u8  = Dcm_DsldProtocol_pcst[idxProtocol_u8].sid_tableid_u8;
				/*MR12 RULE VIOLATION: The is required for implementation*/
				Dcm_DsldGlobal_st.flgCommActive_b       = TRUE;
				/*MR12 RULE VIOLATION: The is required for implementation*/
				dataStartProtocol_b = TRUE;
			}/*Dcm is busy, queue the DTCs*/
            SchM_Exit_Dcm_Global_NoNest();
            /*MR12 RULE VIOLATION: The is required for implementation*/
			if(dataStartProtocol_b != FALSE)
			{
				/* Start the application function */
				if(Dcm_StartProtocol(Dcm_DsldProtocol_pcst[idxProtocol_u8].protocolid_u8)== E_OK )
				{
					/* If cooperative scheduler is enabled, shift the service initializations to cooperative scheduler based on
					   individual service configuration */
					DCM_DSLD_COOPSCHEDULER_SHIFTINI(Dcm_DsldGlobal_st.datActiveSrvtable_u8)
					/* Call the Initialisation function of service */
					Dcm_DsldCallServiceIni(Dcm_DsldGlobal_st.datActiveSrvtable_u8);

					/* Get the active service table of the protocol */
					Dcm_DsldSrvTable_pcst = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldGlobal_st.datActiveSrvtable_u8].ptr_service_table_pcs;
				}
				else
				{
					/* reject the request because unable to start protocol */
					/* Report development error "DCM_E_PROTOCOL_NOT_STARTED " to DET module if the DET module is enabled */
					DCM_DET_ERROR(DCM_ROE_ID , DCM_E_PROTOCOL_NOT_STARTED )
                   /*MR12 RULE VIOLATION: The is required for implementation*/
        /*MR12 RULE VIOLATION: The is required for implementation*/
					Dcm_DsldGlobal_st.flgCommActive_b       = FALSE;
					dataReturnValue_u8   = DCM_E_ROE_NOT_ACCEPTED;
				}
			}

			/* Check the type of ROE */
			if((DCM_PRV_DSLD_TYPE1 == (Dcm_DsldProtocol_pcst[idxProtocol_u8].roe_info_pcs)->roerdpi_type_u8)
				&&(dataReturnValue_u8 == DCM_E_OK))
			{
                /* Check whether the DCM is free */
                /* Below section of the code is to protect the state transition from IDLE or
                 * READY_FOR_RECEPTION to ROETYPE1_RECEIVED, it is possible that other state
                 * transitions from these states can also be triggered in parallel from other
                 * contexts, thus this lock is needed
                 */
                SchM_Enter_Dcm_Global_NoNest();
                /* Multicore: Lock needed here to avoid parallel DSL state update in Rx and Tx confirmation calls */
				if((Dcm_DsldGlobal_st.stDslState_en == DSL_READY_FOR_RECEPTION)&&
				   (Dcm_DsldGlobal_st.stDsdState_en == DSD_IDLE) &&
				   (adrDest_pu8 != NULL_PTR) && (adrSrc_pu8 != NULL_PTR))
				{
                    #if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
                    stDslPreemptionState_en = Dcm_DsldGlobal_st.stDslPreemptionState_en;
                    /* Multicore: When the protocol preemption has been initiated then this request should not be accepted */
                    if((stDslPreemptionState_en != DSL_STOP_PROTOCOL)&& (stDslPreemptionState_en != DSL_STOP_ROE))
                    #endif
                    {
					/* By moving the DSL state ignore request from tester */
					Dcm_DsldGlobal_st.stDslState_en = DSL_ROETYPE1_RECIEVED;
					Dcm_DsldGlobal_st.stDsdState_en = DSD_VERIFY_DIAGNOSTIC_DATA ;
                        Dcm_DsldTransmit_st.stDslNextState_en = DSL_READY_FOR_RECEPTION;
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        roeReqAccepted_b = TRUE;
                    }
                }
#if(DCM_CFG_DSP_ROE_DEMDTCQUEUEING_ENABLED != DCM_CFG_OFF)
                else
                {
                    /*Queue the DTCs if the call if from Dcm_DemTriggerOnDTCStatus context.*/
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    s_DcmRoeQueueDtc_b=TRUE;

                }
#endif

                SchM_Exit_Dcm_Global_NoNest();
                if(roeReqAccepted_b)
                {
                    /* Multicore: No lock necessary as the DSL state machine will ensure data consistency */
                    /* Only when Dcm is free there is a possibility that code reaches here */
					Dcm_DsldGlobal_st.dataActiveRxPduId_u8 = DcmRxPduId;
					Dcm_DsldGlobal_st.dataRequestLength_u16 = (PduLengthType)MsgLen;
					Dcm_DsldRoeRdpi_pcst = Dcm_DsldProtocol_pcst[idxProtocol_u8].roe_info_pcs;
                    /* MR12 RULE VIOLATION: Dereferencing pointer value that is apparently NULL - The pointer will never be null at this point */
					Dcm_DsldGlobal_st.dataSid_u8 = adrDest_pu8[0];

					/* Set the ROE service table by storing active service table Id */
					Dcm_DsldGlobal_st.dataOldSrvtable_u8 = Dcm_DsldGlobal_st.datActiveSrvtable_u8;
					Dcm_DsldGlobal_st.datActiveSrvtable_u8 = Dcm_DsldRoeRdpi_pcst->servicetable_Id_u8;
					Dcm_DsldSrvTable_pcst =
						   Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldGlobal_st.datActiveSrvtable_u8].ptr_service_table_pcs;
					/* Store the RXPduid */
                    /* Multicore: No locking necessary as Dcm_DsldGlobal_st.dataActiveRxPduId_u8 is an atomic variable and
                       there is no parallel writing due to DSL state machine handling */
					Dcm_DsldMsgContext_st.dcmRxPduId = Dcm_DsldGlobal_st.dataActiveRxPduId_u8;

					/* This is ROE requested service */
					Dcm_DsldMsgContext_st.msgAddInfo.sourceofRequest = DCM_ROE_SOURCE;

					/* Copy the request and free the buffer */
					for(idxIndex_qu16 = (uint16)MsgLen; idxIndex_qu16 != 0x00u; idxIndex_qu16--)
					{
                        /* MR12 RULE VIOLATION: Dereferencing pointer value that is apparently NULL - The pointer will never be null at this point */
						*adrSrc_pu8 = *adrDest_pu8;
						/* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
						adrSrc_pu8++;
						/* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
						adrDest_pu8++;

					}
				}
				else
				{
					/* reject the type1 request because DCM is not free */
					dataReturnValue_u8 = DCM_E_ROE_NOT_ACCEPTED;
				}
			}
			#if(DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)
			else if((dataReturnValue_u8 == DCM_E_OK) &&
					(DCM_PRV_DSLD_TYPE2 == (Dcm_DsldProtocol_pcst[idxProtocol_u8].roe_info_pcs)->roerdpi_type_u8))
			{
				#if(DCM_CFG_ROE_QUEUE_ENABLED != DCM_CFG_OFF)
				/* Check if the Transmission queue is active */
			    /*MR12 RULE VIOLATION: The is required for implementation*/
				if(Dcm_DsldRoeScheduler_st.flgTxQueueActive_b != FALSE)
				{
					idxTxQueue_u8    = Dcm_DsldRoeScheduler_st.idxTxQueue_u8;
					idxTxResponse_u8 = Dcm_DsldRoeScheduler_st.idxTxResponse_u8;

					/* Check if the Transmission queue is full */
					if(((idxTxQueue_u8 >= (DCM_CFG_DSP_ROE_MAX_QUEUELEN-1u))&& (idxTxResponse_u8 ==0)) ||
					   ((idxTxQueue_u8 < idxTxResponse_u8) && ((idxTxQueue_u8+1u) == idxTxResponse_u8)))
					{
						/* The transmission queue is full, reject the request */
						dataReturnValue_u8 = DCM_E_ROE_NOT_ACCEPTED;
					}
				}
				#endif
				/* Check if any event response under processing*/
				if((Dcm_DsdRoe2State_en == DSD_IDLE) &&
				   (dataReturnValue_u8 == DCM_E_OK) &&
				   (adrDest_pu8 != NULL_PTR) && (adrSrc_pu8 != NULL_PTR))
				{

					/* Copy the request and free the buffer */
					for(idxIndex_qu16 = (uint16)MsgLen; idxIndex_qu16 != 0x00u; idxIndex_qu16--)
					{
						*adrSrc_pu8 = *adrDest_pu8;
						/* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
						adrSrc_pu8++;
						/* MR12 RULE VIOLATION: Increment or decrement operation performed on pointer. - Increment required to point to the next location*/
						adrDest_pu8++;
					}
					/* Get the ROE structure */
					Dcm_DsldRoe2_pcst = Dcm_DsldProtocol_pcst[idxProtocol_u8].roe_info_pcs;
					/* Store the request length */
					Dcm_Roe2MesContext_st.reqDataLen = MsgLen - 1u;
					/* Store the RxPdu Id */
					Dcm_Roe2MesContext_st.dcmRxPduId = DcmRxPduId;
                    /* Get the number of services present in the ROE service table */
                    nrService_u8 = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldRoe2_pcst->servicetable_Id_u8].num_services_u8;
                    /* Get the pointer to service table*/
                    adrSrvTable_pcst = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldRoe2_pcst->servicetable_Id_u8].ptr_service_table_pcs;

                    Dcm_Roe2MesContext_st.idContext  = Dcm_DsldRoe2_pcst->txbuffer_ptr[0];

                    /* Search the requested service in ROE service table */
                    for(idxIndex_u8 = 0x00u; idxIndex_u8 != nrService_u8; idxIndex_u8++)
                    {
                        if(Dcm_Roe2MesContext_st.idContext == adrSrvTable_pcst[idxIndex_u8].sid_u8)
                        {
                            /* SID Found, break the loop */
                            break;
                        }
                    }
                    /* Is SID exists in table? */
                    if(idxIndex_u8 != nrService_u8)
                    {
                        /* Store the index of the service */
                        Dcm_DsldSrvIndex_u8 = idxIndex_u8;
                        /* Process the request in next call of Dcm_MainFunction() */
                        Dcm_DsdRoe2State_en = DSD_VERIFY_DIAGNOSTIC_DATA;
                    }
                    else
                    {
                        /* Service requested by ROE is not configured in ROE service table */
                        dataReturnValue_u8   = DCM_E_ROE_NOT_ACCEPTED;
                    }
                }
                else
                {
                    /* Reject the request because one request is under processing */
                    dataReturnValue_u8   = DCM_E_ROE_NOT_ACCEPTED;
                }
			}
			#endif
			else
			{
				/* Reject the request because unable to start protocol */
				dataReturnValue_u8   = DCM_E_ROE_NOT_ACCEPTED;
			}

		}
		else
		{
			/* reject the request because unable to buffer is not enough to hold request */
			dataReturnValue_u8  = DCM_E_ROE_NOT_ACCEPTED;
		}
    }
    else
    {
    	/* ROE request cannot be accepted as Dcm is not initialized.Return value dataReturnValue_u8 is already initialized */
    }
    return(dataReturnValue_u8);
}


/**
 *********************************************************************************************************************
 * Dcm_ChkIfDidServiceIsActive :  This API is called from ROE Type2 state machine/DSD to check if  DID service is active
 * for Roe Event and in DslDsd for tester request. Also this API checks if the tester request is processing DID
 * service and ROE events also wants to access the DID service. There is no possibility to run the DID services in
 * parallel due to re-enterancy/data consistency issues
 *
 * \param           TesterReqSid_u8: Service ID of the active tester request
 * 					RoeType2Sid_u8 : Service ID of the Roe Type2 event triggered
 *
 * \retval          TRUE : Parallel processing of tester request and ROE event is possible
 * 					FALSE: Parallel processing of tester request and ROE event is not possible
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
#if(DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)
FUNC(boolean,DCM_CODE) Dcm_ChkIfDidServiceIsActive(VAR(uint8, AUTOMATIC) TesterReqSid_u8, VAR(uint8, AUTOMATIC) RoeType2Sid_u8)
{
	VAR(boolean,AUTOMATIC)  retval_b;
	P2CONST(Dcm_Dsld_ServiceType,AUTOMATIC,DCM_INTERN_CONST)  adrSrvTable_pcst;
	adrSrvTable_pcst = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldRoe2_pcst->servicetable_Id_u8].ptr_service_table_pcs;
	/*MR12 RULE VIOLATION: The is required for implementation*/
	retval_b = TRUE;

	/* If the Service requested by tester and the service triggered by ROE are both located in DCM */
	if((Dcm_DsldSrvTable_pcst[Dcm_DsldGlobal_st.idxService_u8].servicelocator_b)&& \
	   (adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].servicelocator_b))
	{
		/* If the tester requested service is same as the ROE requested service */
		if(TesterReqSid_u8 == RoeType2Sid_u8)
		{
		    /*MR12 RULE VIOLATION: The is required for implementation*/
			retval_b = FALSE;
		}
		/* If the tester requested service and ROE requested service are both DID services */
		else if( \
				((TesterReqSid_u8 == DCM_DSP_SID_READDATABYIDENTIFIER) || \
				 (TesterReqSid_u8 == DCM_DSP_SID_WRITEDATABYIDENTIFIER)|| \
				 (TesterReqSid_u8 == DCM_DSP_SID_DYNAMICALLYDEFINEDATAIDENTIFIER)|| \
				 (TesterReqSid_u8 == DCM_DSP_SID_INPUTOUTPUTCONTROLBYIDENTIFIER)) \
				 && \
				((RoeType2Sid_u8 == DCM_DSP_SID_READDATABYIDENTIFIER) || \
				 (RoeType2Sid_u8 == DCM_DSP_SID_WRITEDATABYIDENTIFIER)|| \
				 (RoeType2Sid_u8 == DCM_DSP_SID_DYNAMICALLYDEFINEDATAIDENTIFIER)|| \
				 (RoeType2Sid_u8 == DCM_DSP_SID_INPUTOUTPUTCONTROLBYIDENTIFIER)) \
		  	  )
		{
		    /*MR12 RULE VIOLATION: The is required for implementation*/
			retval_b = FALSE;
		}
		else
		{
			/* nothing to set */
		}
	}
	return(retval_b);
}

/**
 **************************************************************************************************
 * Dcm_DsldRoe2StateMachine :  This function called from Dcm_MainFunction() to process ROE requested
 *                              service in parallel to normal tester request
 * \param           None
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DsldRoe2StateMachine(void)
{
    VAR(uint8,AUTOMATIC) nrService_u8;
    VAR(uint8,AUTOMATIC) idxIndex_u8;
    VAR(Dcm_ConfirmationStatusType,AUTOMATIC)  stConfirm_u8;
    VAR(uint8,AUTOMATIC) dataNrc_u8;  /* Variable to store negative response code */
	P2CONST(Dcm_Dsld_ServiceType,AUTOMATIC,DCM_INTERN_CONST)  adrSrvTable_pcst;

	switch(Dcm_DsdRoe2State_en)
    {
    case DSD_IDLE:
        break;

    case DSD_VERIFY_DIAGNOSTIC_DATA:
		/* Initializing the negative response code */
		dataNrc_u8=0x00;

            /* Fill the default response type */
            Dcm_Roe2ResponseType_en = DCM_DSLD_POS_RESPONSE;

            /* Response length (filled by the service) */
            Dcm_Roe2MesContext_st.resDataLen = 0x0u;

            /* Get the number of services present in the ROE service table */
            nrService_u8 = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldRoe2_pcst->servicetable_Id_u8].num_services_u8;

            /* Get the pointer to service table*/
            adrSrvTable_pcst = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldRoe2_pcst->servicetable_Id_u8].ptr_service_table_pcs;

            /* Fill the Sid */
            Dcm_Roe2MesContext_st.idContext  = Dcm_DsldRoe2_pcst->txbuffer_ptr[0];

            /* This is ROE requested service */
            Dcm_Roe2MesContext_st.msgAddInfo.sourceofRequest = DCM_ROE_SOURCE;
            /* Search the requested service in ROE service table */
            for(idxIndex_u8 = 0x00; idxIndex_u8 != nrService_u8; idxIndex_u8++)
            {
                if(Dcm_Roe2MesContext_st.idContext == adrSrvTable_pcst[idxIndex_u8].sid_u8)
                {
                    /* SID Found, break the loop */
                    break;
                }
            }

            /* Is SID exists in table? */
            if(idxIndex_u8 != nrService_u8)
            {
                /* Store the index of the service */
                Dcm_DsldSrvIndex_u8 = idxIndex_u8;

                /* Multicore: No lock needed here as Dsl state is an atomic operation */
                /* DSL state machine handling ensures that there is no data consistency issues
                 * If there is a parallel update to DSL state there is no functionality problems observed
                 */
                /*MR12 RULE VIOLATION: The is required for implementation*/
                if(((Dcm_DsldGlobal_st.stDslState_en == DSL_READY_FOR_RECEPTION)&&(Dcm_DsldGlobal_st.stDsdState_en == DSD_IDLE)) || (Dcm_ChkIfDidServiceIsActive(Dcm_DsldGlobal_st.dataSid_u8,Dcm_Roe2MesContext_st.idContext)!=FALSE))
                {
                    /* Fill the addressing mode info (physical or functional) */
                    if(Dcm_Roe2MesContext_st.dcmRxPduId >= DCM_INDEX_FUNC_RX_PDUID)
                    {
                        Dcm_Roe2MesContext_st.msgAddInfo.reqType = DCM_PRV_FUNCTIONAL_REQUEST;
                    }
                    else
                    {
                        Dcm_Roe2MesContext_st.msgAddInfo.reqType = DCM_PRV_PHYSICAL_REQUEST;
                    }

                    /* Fill the Rx buffer pointer excluding Sid */
                    Dcm_Roe2MesContext_st.reqData = &(Dcm_DsldRoe2_pcst->txbuffer_ptr[1]);

                    /* Fill the Tx buffer pointer */
                    Dcm_Roe2MesContext_st.resData = &(Dcm_DsldRoe2_pcst->txbuffer_ptr[3]);

                    /* Fill the maximum possible response length */
                    Dcm_Roe2MesContext_st.resMaxDataLen = Dcm_DsldRoe2_pcst->txbuffer_length_u32 - 1u;


                    /* Check whether the suppressed positive bit is enabled for this request*/
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    if((adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].subfunction_exist_b != FALSE)&&((Dcm_DsldRoe2_pcst->txbuffer_ptr[1]&0x80u) == 0x80u))
                    {
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        Dcm_Roe2MesContext_st.msgAddInfo.suppressPosResponse = TRUE;

                        /* Remove the suppress positive bit from the sub-function byte*/
                        (*Dcm_Roe2MesContext_st.reqData) = ((*Dcm_Roe2MesContext_st.reqData) & 0x7Fu);
                    }
                    /* If sub-function is supported and sub-services are configured in DSD */
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    if((adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].subfunction_exist_b!= FALSE) &&  (adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].num_sf_u8!=0))
                    {
                        /* Call the API to do sub-function related checks */
                        Dcm_Dsld_CheckSubFunction (&Dcm_Roe2MesContext_st,adrSrvTable_pcst,&dataNrc_u8);
                    }
                    if(dataNrc_u8 == 0x00)
                    {
                        /* Change state to call the service */
                        Dcm_DsdRoe2State_en = DSD_CALL_SERVICE;

                        /* Start ROE2 timer */
                        /* MR12 RULE VIOLATION: Casting to different object pointer type. */
                        DCM_TimerStart(Dcm_DsldGlobal_st.datRoeType2Timeout_u32,DCM_CFG_ROERDPI_TIMEOUT,Dcm_Roe2StartTick_u32,Dcm_RoeType2TimerStatus_uchr)

                        /* Call the service first time */
                        (*adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].service_handler_fp)(&Dcm_Roe2MesContext_st);
                    }
                    else
                    {
                        Dcm_SetNegResponse(&Dcm_Roe2MesContext_st,dataNrc_u8);
                        Dcm_ProcessingDone(&Dcm_Roe2MesContext_st );
                    }
                }
                else
                {
                    /* SID not found, send the negative response */
                    Dcm_SetNegResponse(&Dcm_Roe2MesContext_st,DCM_E_SERVICENOTSUPPORTED);
                    Dcm_ProcessingDone(&Dcm_Roe2MesContext_st );

                }
            }
        break;

    case DSD_CALL_SERVICE:

        /* Get the pointer to service table*/
        adrSrvTable_pcst = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldRoe2_pcst->servicetable_Id_u8].ptr_service_table_pcs;

        /* Check whether the RDPI timeout has occurred  */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        if(DCM_TimerElapsed(Dcm_DsldGlobal_st.datRoeType2Timeout_u32)== FALSE)
        {
        	/* MR12 RULE VIOLATION: Casting to different object pointer type. */
            DCM_TimerProcess(Dcm_DsldGlobal_st.datRoeType2Timeout_u32,Dcm_Roe2StartTick_u32,Dcm_RoeType2TimerStatus_uchr)

            /* Call the service if it located inside the DCM */
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if(adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].servicelocator_b != FALSE)
            {
                (*adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].service_handler_fp)(&Dcm_Roe2MesContext_st);
            }
        }
        else
        {
            /* Give the confirmation to ROE application */
            DcmAppl_DcmConfirmationROE(Dcm_Roe2MesContext_st.idContext,
                                       Dcm_Roe2MesContext_st.dcmRxPduId,
                                       DCM_RES_POS_NOT_OK);


            if(adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].Service_init_fp != NULL_PTR)
            {
                 /* Call initialization of the active service */
                (*adrSrvTable_pcst[Dcm_DsldSrvIndex_u8].Service_init_fp)();
            }
            /* reset the DCM states */
            Dcm_DsdRoe2State_en = DSD_IDLE;
        }
        break;

    case DSD_SEND:
        /* DCM is sending the response */
        break;


    case DSD_TX_CONFIRMATION:

        /* Is previous response sent successfully by PduR? */
        if(Dcm_Roe2TxResult_u8 == NTFRSLT_OK)
        {
            if(Dcm_Roe2ResponseType_en == DCM_DSLD_POS_RESPONSE)
            {
                /* POS response sent successfully */
                stConfirm_u8 = DCM_RES_POS_OK;
            }
            else
            {
                /* NEG response sent successfully */
                stConfirm_u8 = DCM_RES_NEG_OK;
            }
        }
        else
        {
            if(Dcm_Roe2ResponseType_en == DCM_DSLD_POS_RESPONSE )
            {
                /* Unable to send positive response */
                stConfirm_u8 = DCM_RES_POS_NOT_OK;
            }
            else
            {
                /* Unable to send negative response response */
                stConfirm_u8 = DCM_RES_NEG_NOT_OK;
            }
        }

        /* Give the confirmation to application */
        DcmAppl_DcmConfirmationROE(Dcm_Roe2MesContext_st.idContext,
                                   Dcm_Roe2MesContext_st.dcmRxPduId,
                                   stConfirm_u8);

        /* DSD state made to Idle */
        Dcm_DsdRoe2State_en = DSD_IDLE;

        break;

    default:
        break;
    }
}

#endif
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
/**
 **************************************************************************************************
 * Dcm_DsldRoeRdpiTimeOut :  Monitoring of ROE timer
 *
 * \param           None
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#if((DCM_ROE_ENABLED != DCM_CFG_OFF)||(DCM_CFG_RDPI_ENABLED != DCM_CFG_OFF))
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_CODE) Dcm_DsldRoeRdpiTimeOut(void)
{
    /* Is this ROE call */
    /* Multicore: No lock needed here as Dsl state is an atomic operation */
    /* DSL state machine handling ensures that there is no data consistency issues */
    /* And this API is called only when DSL is processing RDPI/ROE event and hence no parallel write is possible */
    if(Dcm_DsldGlobal_st.stDslState_en == DSL_ROETYPE1_RECIEVED)
    {
        /* Is ROE timeout occurred? */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        if(DCM_TimerElapsed(Dcm_DsldGlobal_st.dataRoeRdpiTimeout_u32)== FALSE)
        {
        	/* MR12 RULE VIOLATION: Casting to different object pointer type. */
            DCM_TimerProcess(Dcm_DsldGlobal_st.dataRoeRdpiTimeout_u32,Dcm_RoerdpiStartTick_u32,Dcm_RoeRdpiType1TimerStatus_uchr)
        }
        else
        {
            if(Dcm_DsldMsgContext_st.msgAddInfo.sourceofRequest == DCM_ROE_SOURCE)
            {
                #if(DCM_ROE_ENABLED != DCM_CFG_OFF)
                /* Give the confirmation to ROE application */
                DcmAppl_DcmConfirmationROE(Dcm_DsldMsgContext_st.idContext,
                                               Dcm_DsldMsgContext_st.dcmRxPduId,
                                               DCM_RES_POS_NOT_OK);
                #endif
            }
            else
            {
                #if(DCM_CFG_RDPI_ENABLED != DCM_CFG_OFF)
                /* Give the confirmation to RDPI application */
                DcmAppl_DcmConfirmationRDPI(0x2A,
                                            Dcm_DsldMsgContext_st.dcmRxPduId,
                                            DCM_RES_POS_NOT_OK);
                Dcm_PeriodicInfo_st[Dcm_PeriodicIndex_u16].dataOverflowValue_en=DCM_RDPI_NO_TRANMISSION;
                if(Dcm_PeriodicIndex_u16==DCM_CFG_MAX_DID_SCHEDULER)
                {
                    Dcm_PeriodicIndex_u16=0x00;
                }
                else
                {
                    Dcm_PeriodicIndex_u16++;
                }
                #endif
            }
            /* reset the DCM states */
            Dcm_DsldGlobal_st.stDsdState_en = DSD_IDLE;


            #if((DCM_ROE_ENABLED != DCM_CFG_OFF)||((DCM_CFG_RDPI_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RDPITYPE2_ENABLED == DCM_CFG_OFF)))
            if(Dcm_DsldMsgContext_st.msgAddInfo.sourceofRequest == DCM_ROE_SOURCE)
            {
                /* Change the service table to originally active table */
                Dcm_DsldGlobal_st.datActiveSrvtable_u8  = Dcm_DsldGlobal_st.dataOldSrvtable_u8;
            }
            Dcm_DsldSrvTable_pcst = Dcm_Dsld_Conf_cs.sid_table_pcs[Dcm_DsldGlobal_st.datActiveSrvtable_u8].
                                        ptr_service_table_pcs;
            #endif
            /* Multicore: No lock needed here as Dsl state is an atomic operation */
            /* DSL state machine handling ensures that there is no data consistency issues */
            /* Also this API is called from DSD state machine after DSL state machine, hence no parallel write */
            Dcm_DsldGlobal_st.stDslState_en = DSL_READY_FOR_RECEPTION;
        }
    }
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_TriggerOnEvent:
 * The call to this function allows to trigger an event linked to a ResponseOnEvent request.
 * On the function call, the DCM will execute the associated service. This function
 * shall be called only if the associated event has been activated through a
 * xxx_ActivateEvent() call.
 *
 * \parameters           RoeEventId
 * \return value         Std_ReturnType
 *
 **************************************************************************************************
 */

FUNC(Std_ReturnType,DCM_CODE) Dcm_TriggerOnEvent( uint8 RoeEventId )
{
#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_ROE_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_ROEDID_ENABLED != DCM_CFG_OFF))
   VAR(uint16,AUTOMATIC) idxRoeDid_u8;
   VAR(Std_ReturnType,AUTOMATIC) dataRetStartFunc_u8;
   VAR(Dcm_StatusType,AUTOMATIC) dataRoeStatus_u8;
   VAR(uint8,AUTOMATIC) dataSrc_u8[3];
   VAR(uint32,AUTOMATIC) datatMsgLen_u32;

   idxRoeDid_u8=0x0;
   dataRetStartFunc_u8=E_NOT_OK;
   datatMsgLen_u32=0;

    /*Loop through all the ROE dids and chk if the event id is valid*/
   for(idxRoeDid_u8=0;idxRoeDid_u8<DCM_MAX_DIDROEEVENTS;idxRoeDid_u8++)
   {
       if(RoeEventId==DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventId_u8)
       {
           /*Valid ROEEVENT ID*/
           break;
       }
   }
   /*Check if the event is valid and is in the started state & if not return value is already
    * set to E_NOT_OK if the event is not found or cleared.*/
   if(idxRoeDid_u8<DCM_MAX_DIDROEEVENTS)
   {
       /*Chk if the event is started*/
       if(DCM_ROE_STARTED==DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeEventStatus)
       {
           /*Enters here only if the event is started and the event id is valid*/
           dataRetStartFunc_u8=E_OK;
       }
   }

   if(E_OK==dataRetStartFunc_u8)
   {
       /**Simulate the request in the buffer and invoke Dcm_ResponseOnOneEvent*/
       dataSrc_u8[0]=0x22u;  /*RDBI service ID*/
       dataSrc_u8[1]=(uint8)((DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventDid_u16)>>8u);  /*DID high byte*/
       dataSrc_u8[2]=(uint8)(DcmDspRoeDidEvents[idxRoeDid_u8].RoeEventDid_u16);  /*DID low byte*/
       datatMsgLen_u32=3;
       dataRoeStatus_u8=Dcm_ResponseOnOneEvent(dataSrc_u8,datatMsgLen_u32,DcmDspRoeDidStateVariables[idxRoeDid_u8].RoeRxPduId);
       /*  Check if DCM Is free or busy processing another request, if DCM is busy return E_NOT_OK*/
       if(dataRoeStatus_u8!=DCM_E_OK)
       {
           dataRetStartFunc_u8=E_NOT_OK;
       }
   }
   return dataRetStartFunc_u8;
#else
   (void)RoeEventId;
   return E_NOT_OK;
#endif

}

#if((DCM_ROE_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_ROE_DEMDTCQUEUEING_ENABLED != DCM_CFG_OFF))
/**
 **************************************************************************************************
 * Dcm_DslDsdTransmitQueuedDTc :  This function is invoked to transmit any DTC status stored
 *                                in s_Dcm_RoeQueuedDtc_st queue
 *
 * \param           void
 *
 *
 * \retval          void
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
static FUNC(Std_ReturnType,DCM_CODE) Dcm_DslDsdTriggerRoeQueuedDtc(void);
static FUNC(Std_ReturnType,DCM_CODE) Dcm_DslDsdTriggerRoeQueuedDtc(void)
{
    VAR(uint8,AUTOMATIC) dataSrc_u8[7];
    VAR(PduInfoType,AUTOMATIC) Sdupduvar_st;
    VAR(Std_ReturnType,AUTOMATIC) dataResult_u8;
    VAR(Dcm_DsldDslStatesType_ten,AUTOMATIC) stDslState_en;
    VAR(Dcm_DsldDsdStatesType_ten,AUTOMATIC)stDsdState_en;
    dataResult_u8=E_NOT_OK;

    /*Check if Dcm is free, invoke the transmisssion only if free*/
    /* Multicore: The read needs to be locked as there could be parallel Rx and ROE requests */
    SchM_Enter_Dcm_Global_NoNest();
    stDslState_en=Dcm_DsldGlobal_st.stDslState_en;
    stDsdState_en=Dcm_DsldGlobal_st.stDsdState_en;
    SchM_Exit_Dcm_Global_NoNest();
    /*Invoke the transmit function to send the DTCs*/
    /* Re write Tx pdu Id for ROE  */
    Dcm_DsldGlobal_st.dataActiveTxPduId_u8 =
            Dcm_DsldConnTable_pcst[Dcm_DsldRxTable_pcu8[s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataRoeRxPduId_u8]].txpduid_num_u8;

    /*The boelow portion of code will frame the response to be triggered by Dcm**/
    dataSrc_u8[0]=0x59; /*SID for response*/
    dataSrc_u8[1]=0x0E; /*subfunction*/
    /*Obtain the DEM status availability mask*/
    (void)Dem_GetDTCStatusAvailabilityMask(&dataSrc_u8[2]);
    dataSrc_u8[3]=(uint8)((s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataDtc_u32)>>16u); /*DTC high byte*/
    dataSrc_u8[4]=(uint8)((s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataDtc_u32)>>8u); /*DTC mid byte*/
    dataSrc_u8[5]=(uint8)((s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataDtc_u32)); /*DTC low byte*/
    dataSrc_u8[6]=s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataDtcStatusNew_u8; /*DTC status byte*/
    Sdupduvar_st.SduDataPtr=dataSrc_u8; /*Initialize the pduinfopointer*/
    Sdupduvar_st.SduLength=0x7;         /*Initialize the pdu length*/

    if((stDslState_en == DSL_READY_FOR_RECEPTION)&&(stDsdState_en == DSD_IDLE))
    {
        /* ComM should be in FULL COM mode to sending the response */
        if((DCM_CHKFULLCOMM_MODE(Dcm_DsldConnTable_pcst[Dcm_DsldGlobal_st.nrActiveConn_u8].channel_idx_u8)))
        {
            dataResult_u8=PduR_DcmTransmit(Dcm_DsldGlobal_st.dataActiveTxPduId_u8, &Sdupduvar_st);
            /* Tronsmit response in queue to PduR */
            if(dataResult_u8 != E_OK)
            {
                /* Unable to transmit response, retry later */
                dataResult_u8 = E_NOT_OK;
            }
        }
    }
    return dataResult_u8;
}

/**
 **************************************************************************************************
 * Dcm_DslDsdTransmitQueuedDTc :  This function is invoked to transmit any DTC status stored
 *                                in s_Dcm_RoeQueuedDtc_st queue
 *
 * \param           void
 *
 *
 * \retval          void
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsdTransmitQueuedDtc(void)
{
    VAR(Std_ReturnType,AUTOMATIC) dataResult_u8;
    dataResult_u8=E_NOT_OK;

    /* Below code is to remove the element from the queue once DTC is transmitted*/
    if(s_DcmFrontofQueue_u8==0xFF)
    {
        /*queue is empty nothing to transmit*/
    }
    else
    {
        dataResult_u8=Dcm_DslDsdTriggerRoeQueuedDtc();
        /*Data transmitted successfully, move the front portion of the queue one level ahead in the circular queue*/
        if(dataResult_u8==E_OK)
        {
            /*CIRCULAR QUEUE CONCEPT, TO REMOVE THE FRONT or FIRST ELEMENT OF QUEUE*/
            if(s_DcmFrontofQueue_u8==s_DcmRearofQueue_u8)
            {
                s_DcmFrontofQueue_u8=0xFF;
                s_DcmRearofQueue_u8=0xFF;
            }
            else
            {
                if(s_DcmFrontofQueue_u8==(DCM_CFG_DSP_ROE_DEMDTCQUEUE_SIZE-1))
                {
                    s_DcmFrontofQueue_u8=0;
                }
                else
                {
                    s_DcmFrontofQueue_u8++;
                }
            }
        }
    }
}
#endif

/**
 **************************************************************************************************
 * Dcm_DemTriggerOnDTCStatus :  This function is invoked by Dem on an interrupt context to inform DCM about the
 * status mask change for a particular DTC, this information can be used by DTC
 * to check if RDTC service has to be invoked or not based on the DTC if it was
 * setup by tester for ROE onchangeofDTC.
 *
 * \param           Dtc                 :   This is the DTC the change trigger is assigned
 *                  DTCStatusOld        :   Old Status
 *                  DTCStatusNew        :   New Status
 * \retval          E_OK          :   This value is always returned
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(Std_ReturnType,DCM_CODE) Dcm_DemTriggerOnDTCStatus( uint32 Dtc, uint8 DTCStatusOld, uint8 DTCStatusNew )
{
#if((DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)&&(DCM_ROE_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_ROEONDTCSTATUSCHANGE_ENABLED != DCM_CFG_OFF))
    VAR(uint8,AUTOMATIC) dataSrc_u8[3];
    VAR(uint32,AUTOMATIC) datatMsgLen_u32;
    (void)Dtc;
    /*Make sure the current active service is not CDI service*/
    if(Dcm_DsldGlobal_st.dataSid_u8 != 0x14)
    {
        if(DCM_ROE_STARTED==Dcm_stDspOnDTCStatusChange_st.RoeEventStatus)
        {
            if(((DTCStatusOld ^ DTCStatusNew)!=0) && ((DTCStatusNew & Dcm_stDspOnDTCStatusChange_st.testerReqDTCStatusMask_u8)==0))
            {
                /*Frame the RDTC request*/
                dataSrc_u8[0]=0x19;
                dataSrc_u8[1]=0x0E; /*subfunction reportMostRecentConfirmedDTC*/
                datatMsgLen_u32=2;
#if(DCM_CFG_DSP_ROE_DEMDTCQUEUEING_ENABLED != DCM_CFG_OFF)
                /*MR12 RULE VIOLATION: The is required for implementation*/
                s_DcmRoeQueueDtc_b=FALSE;
#endif
                (void)Dcm_ResponseOnOneEvent(dataSrc_u8,datatMsgLen_u32,Dcm_stDspOnDTCStatusChange_st.RoeRxPduId);

#if(DCM_CFG_DSP_ROE_DEMDTCQUEUEING_ENABLED != DCM_CFG_OFF)
                /*MR12 RULE VIOLATION: The is required for implementation*/
                if(FALSE!=s_DcmRoeQueueDtc_b)
                {
                    /*CIRCULAR QUEUE CONCEPT, TO ADD AN ELEMENT OF QUEUE*/
                    /*Check if the DTC queue is not full and add the DTC and its status to queue is not full*/
                    if(((s_DcmRearofQueue_u8==(DCM_CFG_DSP_ROE_DEMDTCQUEUE_SIZE-1))&&(s_DcmFrontofQueue_u8==0))||(s_DcmFrontofQueue_u8==(s_DcmRearofQueue_u8+1)))
                    {
                        /*Do nothing queue is full*/
                    }
                    else
                    {
                        if((s_DcmRearofQueue_u8==(DCM_CFG_DSP_ROE_DEMDTCQUEUE_SIZE-1)))
                        {
                            s_DcmRearofQueue_u8=0;
                        }
                        else
                        {
                            /*Queue is available, queue the DTC*/
                            s_DcmRearofQueue_u8++;
                            s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataDtc_u32=Dtc;
                            s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataDtcStatusNew_u8=DTCStatusNew;
                            s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataDtcStatusOld_u8=DTCStatusOld;
                            s_Dcm_RoeQueuedDtc_st[s_DcmRearofQueue_u8].dataRoeRxPduId_u8=Dcm_stDspOnDTCStatusChange_st.RoeRxPduId;
                        }

                        if(s_DcmFrontofQueue_u8==0xFF)
                        {   /*One element added to the queue, initilize the front portion of the queue*/
                            s_DcmFrontofQueue_u8=0;
                        }
                    }
                }
                /*MR12 RULE VIOLATION: The is required for implementation*/
                s_DcmRoeQueueDtc_b=FALSE;
#endif
            }
        }
    }
    return E_OK;
#else
    (void)Dtc;
    (void)DTCStatusOld;
    (void)DTCStatusNew;
    return E_OK;
#endif
}


#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 3     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 2     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 1     18.06.2015 PJR4KOR
*   CSCRM00857361
* 
* AR40.10.0.0; 0     24.04.2015 PJR4KOR
*   CSCRM00364395
* 
* AR40.9.0.0; 4     30.12.2014 GET1COB
*   CSCRM00718917
* 
* AR40.9.0.0; 3     24.12.2014 CRA4KOR
*   CSCRM00752756
* 
* AR40.9.0.0; 2     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.9.0.0; 1     15.11.2014 GET1COB
*   CSCRM00727885
* 
* AR40.9.0.0; 0     15.10.2014 GET1COB
*   CSCRM00709692
* 
* AR40.8.0.0; 7     14.08.2014 GET1COB
*   CSCRM00707984
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
