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
 * $Name______:DcmCore_DslDsd_StartOfReception$
 * $Variant___:AR40.10.0.0$
 * $Revision__:3$
 **********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_DslDsdRxPduArray_tst,DCM_VAR)Dcm_DslDsdRxPduArray_ast[DCM_CFG_NUM_RX_PDUID];
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* FC_VariationPoint_START */
#if(DCM_CFG_RXPDU_SHARING_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Variable if set to TRUE denotes active Rx on OBD_ON_CAN during Rx Pdu sharing use case*/
VAR (boolean,DCM_VAR) Dcm_DsldObdReqIndn_b;
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
/* FC_VariationPoint_END */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 *********************************************************************************************************************
 * Dcm_DslDsd_CheckForFuncTpr : This call-back function is invoked to check if request received is a Concurrent
 *                              Tester Present (Functional 3E 80) or not
 *
 * \param           DcmRxPduId (in): Pdu Id corresponding to the received Pdu
 *                  info       (in): PduInfo structure
 *                  TpSduLength (in): Total message length of the request to be received
 *
 * \retval         boolean:
 *                  TRUE : Request received is a Concurrent Tester Present (Functional 3E 80)
 *                  FALSE: Request received is not a Concurrent Tester Present (Functional 3E 80)
 *
 *
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
static FUNC(boolean,DCM_CODE) Dcm_DslDsd_CheckForFuncTpr( VAR(PduIdType, AUTOMATIC) DcmRxPduId,
        P2CONST(PduInfoType, AUTOMATIC, DCM_APPL_DATA) info,
        VAR(PduLengthType, AUTOMATIC) TpSduLength);
static FUNC(boolean,DCM_CODE) Dcm_DslDsd_CheckForFuncTpr( VAR(PduIdType, AUTOMATIC) DcmRxPduId,
        P2CONST(PduInfoType, AUTOMATIC, DCM_APPL_DATA) info,
        VAR(PduLengthType, AUTOMATIC) TpSduLength)
        {
    VAR(boolean, AUTOMATIC) retVal_b;
    /*MR12 RULE VIOLATION: The is required for implementation*/
    retVal_b = FALSE;

    if((DcmRxPduId          >= DCM_INDEX_FUNC_RX_PDUID)                     &&    \
            (TpSduLength         == DCM_DSLD_PARALLEL_DCM_TPR_REQ_LENGTH)   &&    \
            (info !=NULL_PTR)                                               &&    \
            (info->SduDataPtr[0] == DCM_DSLD_PARALLEL_TPR_BYTE1)            &&    \
            (info->SduDataPtr[1] == DCM_DSLD_PARALLEL_TPR_BYTE2))
    {
        /*MR12 RULE VIOLATION: The is required for implementation*/
        retVal_b = TRUE;
    }
    return(retVal_b);
        }
/**
 *********************************************************************************************************************
 * Dcm_StartOfReception : This call-back function is invoked by medium specific TP (CanTp/FrTp) via PduR to inform the
 * start of reception (i.e. receiving a Single Frame or First Frame indication)
 *
 * \param           DcmRxPduId (in): Pdu Id corresponding to the received Pdu
 *                  TpSduLength (in): Total message length of the request to be received
 *                  RxBufferSizePtr (out): Dcm shall need to fill in the buffer capability while providing BUFREQ_OK
 *
 * \retval          BufReq_ReturnType:
 *                  BUFREQ_E_NOT_OK - Dcm does not intend to receive this request
 *                  BUFREQ_OK - Dcm can process this request, requesting CanTp/FrTp via PduR to trigger Dcm_CopyRxData
 *                  BUFREQ_E_OVFL - Available buffer with Dcm is less than requested buffer to receive this request
 *
 *
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
/*MR12 RULE 8.13 VIOLATION:The object addressed by the pointer parameter 'PduInfoPtr' is not modified and so the pointer could be of type 'pointer to const'. MISRA C:2012 Rule-8.13*/
FUNC(BufReq_ReturnType,DCM_CODE) Dcm_StartOfReception
        (
                VAR(PduIdType, AUTOMATIC) DcmRxPduId,
                /* MR12 RULE 8.13 VIOLATION:The object addressed by the pointer parameter '%s' is not modified and so the pointer could be of type 'pointer to const' */
                P2VAR(PduInfoType, AUTOMATIC, DCM_APPL_DATA) info,
                VAR(PduLengthType, AUTOMATIC) TpSduLength,
                P2VAR(PduLengthType, AUTOMATIC, DCM_APPL_DATA) RxBufferSizePtr
        )
        {
    VAR(BufReq_ReturnType,AUTOMATIC) dataReturnValue_en;
    VAR(uint8,AUTOMATIC) idxProtocol_u8;
    VAR(uint8,AUTOMATIC) dataConnectionId_u8;
    VAR(uint8,AUTOMATIC) stIgnoreNRC21ResetS3Timer_u8;
    P2CONST(Dcm_Dsld_protocol_tableType,AUTOMATIC,DCM_INTERN_CONST) adrProtocolTable_pcst;
    /* FC_VariationPoint_START */
#if(DCM_CFG_RXPDU_SHARING_ENABLED != DCM_CFG_OFF)
    /* Local variable to handle the OBD request during Rx Pdu sharing use case */
    VAR(boolean,AUTOMATIC) dataObdReqInd_b;
    /*MR12 RULE VIOLATION: The is required for implementation*/
    dataObdReqInd_b = FALSE;
#endif
    /* FC_VariationPoint_END */

    /* Initialise the return value */
    dataReturnValue_en = BUFREQ_E_NOT_OK;

    if(DcmRxPduId<DCM_CFG_NUM_RX_PDUID)
    {
        if (info != NULL_PTR)
        {
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if((Dcm_isInitialised_b!=FALSE) && (Dcm_acceptRequests_b !=FALSE))
            {
                /* FC_VariationPoint_START */
        #if(DCM_CFG_RXPDU_SHARING_ENABLED != DCM_CFG_OFF)
                if ( info->SduDataPtr != NULL_PTR )
                {
                    /* Check if the Rx Pdu is in the valid range AND Received Rx Pdu is shared AND
                   Data length of request is 8 for OBD AND SID is in the OBD SID range 0x1 - 0xA */
                    if((DcmRxPduId < (DCM_CFG_NUM_RX_PDUID-1u)) && (DcmRxPduId == DCM_CFG_SHARED_RX_PDUID) &&
                            (info->SduLength == 8) && ((info->SduDataPtr[0] > 0x0) && (info->SduDataPtr[0] < 0xB)))
                    {
                        /* Assign the last RxPdu for further processing as the
                       generated code use the last Rx Pdu for OBD_ON_CAN */
                        DcmRxPduId = (DCM_CFG_NUM_RX_PDUID-1u);
                        /* Set the temporary local variable to indicate the OBD request */
                        /*MR12 RULE VIOLATION: The is required for implementation*/
                        dataObdReqInd_b = TRUE;
                    }
                }
        #endif
                /* FC_VariationPoint_END */

                /* Find the Connection on which request was received */
                dataConnectionId_u8 = Dcm_DsldRxTable_pcu8[DcmRxPduId];

                /* Find the Protocol of the received Rx pdu id */
                idxProtocol_u8 = Dcm_DsldConnTable_pcst[dataConnectionId_u8].protocol_num_u8;

                /* Get the pointer of protocol table */
                adrProtocolTable_pcst = &Dcm_DsldProtocol_pcst[idxProtocol_u8];

                /* Check the ComM state is No communication mode, range of Rx pdu id and check if protocol is available in current configuration */
                if((DCM_CHKNOCOMM_MODE(Dcm_DsldConnTable_pcst[dataConnectionId_u8].channel_idx_u8)) && (DcmRxPduId < DCM_CFG_NUM_RX_PDUID)
        #if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
                        &&
                        (((adrProtocolTable_pcst->Config_Mask) & (Dcm_ActiveConfiguration_u8)) != 0)
        #endif
                )
                {
                    /* Initialise both CopyRxData and SId for this Rx Pdu Id which is received */
                    /*MR12 RULE VIOLATION: The is required for implementation*/
                    Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldCopyRxData_b = FALSE;
                    /* Multicore: Locks are not needed here as the SID value is per RxPduId and there cannot be parallel Rx/Tx for this RxPduId */
                    /* No lock is necessary for Dcm_DsldSId_u16 as this is a write operation and is atomic
                     * Also as the new request cannot be received on the same RxPduId till the transmission is complete,
                     * there are no chances of parallel write and hence no locks.
                     */
                    Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldSId_u16 = 0xFFFF;
                    /* Check if the TpSduLength is zero or not*/
                    if(TpSduLength!=0)
                    {
                        /* Check for Permission from Application to process/reject this request */
                        if (DcmAppl_DcmGetRxPermission(adrProtocolTable_pcst->protocolid_u8,DcmRxPduId,info,TpSduLength) == E_OK)
                        {
                            /* If Dcm is currently waiting for request and if either active session is DEFAULT_SESSION or if the
                    received request is from the active connection, Buffer can be provided without any further checks */
                            if(((Dcm_DsldGlobal_st.idxActiveSession_u8 == DCM_DEFAULT_SESSION_IDX)
                                    ||(Dcm_DsldGlobal_st.nrActiveConn_u8 == dataConnectionId_u8)))
                            {
                                /* Check the size of rx buffer against request length*/
                                if((uint32)TpSduLength <= Dcm_DsldProtocol_pcst[idxProtocol_u8].rx_buffer_size_u32 )
                                {
                                    VAR (boolean, AUTOMATIC) processReq_b;
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                    processReq_b = FALSE;
                                    /* Interrupt locks added to protect updation of the state variables in case of new request is being processed */
                                    SchM_Enter_Dcm_Global_NoNest();

                                    if(Dcm_DsldGlobal_st.stDslState_en == DSL_READY_FOR_RECEPTION)
                                    {
                                        /* DSL is ready for accept the request */
                                        Dcm_DsldGlobal_st.stDslState_en = DSL_RECEIVING;

                                        /* if request comes on other protocol in default session start the new protocol again */
                                        /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                        if(Dcm_DsldGlobal_st.idxCurrentProtocol_u8 != idxProtocol_u8)
                                        {
                                            /*MR12 RULE VIOLATION: The is required for implementation*/
                                            Dcm_DsldGlobal_st.flgCommActive_b = FALSE;
                                        }
                                        /* store the rx pdu id and request length and channel id*/
                                        Dcm_DsldGlobal_st.idxCurrentProtocol_u8 = idxProtocol_u8;
                                        Dcm_DsldGlobal_st.nrActiveConn_u8      = dataConnectionId_u8;
                                        /* Multicore: No locking necessary as Dcm_DsldGlobal_st.dataActiveRxPduId_u8 is an atomic variable and
                                           there is no parallel writing due to DSL state machine handling */
                                        Dcm_DsldGlobal_st.dataActiveRxPduId_u8   = DcmRxPduId;
                                        Dcm_DsldGlobal_st.dataActiveTxPduId_u8   = Dcm_DsldConnTable_pcst[Dcm_DsldGlobal_st.nrActiveConn_u8].txpduid_num_u8;
                                        Dcm_DsldGlobal_st.dataRequestLength_u16  = TpSduLength;
                                        /*MR12 RULE VIOLATION: The is required for implementation*/
                                        Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldCopyRxData_b = TRUE;

                                        dataReturnValue_en = BUFREQ_OK;
                                    }
                                    else
                                    {
                                        /*MR12 RULE VIOLATION: The is required for implementation*/
                                        processReq_b = TRUE;
                                    }
                                    SchM_Exit_Dcm_Global_NoNest();
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                    if(processReq_b==FALSE)
                                    {
                                    Dcm_DsldResetCopyRxDataStatus(DcmRxPduId);
                                    }
                                    else
                                    {
                                        /* Check if the new request is a Functional Tester Present request */
                                        /*MR12 RULE VIOLATION: The is required for implementation*/
                                        if(FALSE!=Dcm_DslDsd_CheckForFuncTpr(DcmRxPduId,info,TpSduLength))
                                        {
                                            /* If the Functional TP request is on the active connection */
                                            /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                            if(Dcm_DsldGlobal_st.nrActiveConn_u8 == dataConnectionId_u8)
                                            {
                                                /*MR12 RULE VIOLATION: The is required for implementation*/
                                                Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldFuncTp_b = TRUE;
                                                dataReturnValue_en = BUFREQ_OK;
                                            }
                                            /* If the Functional TP request is not on the active connection */
                                            /* If NRC 21 feature is enabled for the protocol */
                                            /*MR12 RULE VIOLATION: The is required for implementation*/
                                            else if(Dcm_DsldProtocol_pcst[idxProtocol_u8].nrc21_b != FALSE)
                                            {
                                                /* Call the DcmAppl API to get information if NRC 21 needs to be send or S3 server timer needs to be reset for the Func TP request */
                                                if(DcmAppl_DcmIgnoreNRC21AndResetS3Timer(Dcm_DsldProtocol_pcst[Dcm_DsldConnTable_pcst[ Dcm_DsldRxTable_pcu8[DcmRxPduId]].protocol_num_u8].protocolid_u8)==E_OK)
                                                {
                                                    /* Set the variable to TRUE to indicate a Func TP request received in parallel to another request */
                                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                                    Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldFuncTp_b = TRUE;
                                                    dataReturnValue_en = BUFREQ_OK;
                                                }
                                                else
                                                {
                                                    /* Set the variable to FALSE and return value to BUFREQ_OK to indicate NRC 21 transmission  */
                                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                                    Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldFuncTp_b = FALSE;
                                                    dataReturnValue_en = BUFREQ_OK;
                                                }
                                            }
                                            else
                                            {
                                                /* Do nothing */
                                            }
                                        }

        #if((DCM_ROE_ENABLED != DCM_CFG_OFF)||(DCM_CFG_RDPI_ENABLED != DCM_CFG_OFF))
                                    /* If ROE or RDPI is enabled and protocol preemption is enabled,
                            If ROE/RDPI event is active call the function for ROE handling */
        #if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
                                            /* Multicore: No lock needed here as Dsl state is an atomic operation */
                                            /* DSL state machine handling ensures that there is no data consistency issues */
                                        /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program does not conform strictly to ISO:C90.- Control structure required for functionality implementation */
                                        else if((Dcm_DsldGlobal_st.stDslState_en == DSL_ROETYPE1_RECIEVED)&&
                                                (Dcm_DsldProtocol_pcst[idxProtocol_u8].premption_level_u8 ==
                                                        Dcm_DsldProtocol_pcst[Dcm_DsldGlobal_st.idxCurrentProtocol_u8].premption_level_u8))
                                        {
                                            /* Check for high priority request on persistent ROE*/
                                            dataReturnValue_en = Dcm_DsldPersistentRoeHandling_en(adrProtocolTable_pcst,TpSduLength,DcmRxPduId);
                                            /*MR12 RULE VIOLATION: The is required for implementation*/
                                            if ( ( dataReturnValue_en == BUFREQ_E_NOT_OK ) && ( Dcm_DsldProtocol_pcst[idxProtocol_u8].nrc21_b != FALSE ) )
                                            {
                                                /* Set the dataReturnValue_en as BUFREQ_OK in order to know the SID which is required to send NRC21,
                                                 * Dcm has decided to ignore this lower priority request as high priority ROE is under processing */
                                                dataReturnValue_en = BUFREQ_OK;
                                            }
                                        }
                                        /* If ROE or RDPI is enabled and protocol preemption is disabled,
                                If ROE/RDPI event is active when new request is received, restart S3 Timer and reject new request */
        #else
                                        /* Multicore: No lock needed here as Dsl state is an atomic operation */
                                        /* DSL state machine handling ensures that there is no data consistency issues
                                         * Once the DSL state is set to DSL_ROETYPE1_RECIEVED state, no parallel update possible */
                                        /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                        else if((Dcm_DsldGlobal_st.stDslState_en == DSL_ROETYPE1_RECIEVED)&&
                                                (Dcm_DsldGlobal_st.nrActiveConn_u8 == dataConnectionId_u8))
                                        {
                                            /* ROE type1 request under processing and tester request comes. Reset S3 timer */
                                            Dcm_StartS3MaxMonitoring();
                                            /* But the request is still ignored as the dataReturnValue_en is not altered yet */
                                            /*MR12 RULE VIOLATION: The is required for implementation*/
                                            if(Dcm_DsldProtocol_pcst[idxProtocol_u8].nrc21_b != FALSE )
                                            {
                                                dataReturnValue_en = BUFREQ_OK;
                                            }
                                            else
                                            {
                                                /* Ignore the request */
                                                dataReturnValue_en = BUFREQ_E_NOT_OK;
                                            }
                                        }
        #endif
        #endif
                                        /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                        else
                                        {
                                            if(Dcm_DsldGlobal_st.nrActiveConn_u8 != dataConnectionId_u8)
                                            {
            #if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
                                                /* If the request is received on the same connection then the request can be ignored
                                           and even NRC 0x21 should not be triggered. This case occurs when a request is received
                                           on active connection on different Rx Pdu */

                                                /* Check for high priority request */
                                                dataReturnValue_en = Dcm_DsldPremptionHandling_u8(adrProtocolTable_pcst,TpSduLength,DcmRxPduId);

            #else
                                                /* dataReturnValue_en for this use-case is already updated at the top of this function */
                                                /* If the active protocol is different from current protocol and NRC 21 is supported */
                                                /*MR12 RULE VIOLATION: The is required for implementation*/
                                                if(Dcm_DsldProtocol_pcst[idxProtocol_u8].nrc21_b != FALSE )
                                                {
                                                    dataReturnValue_en = BUFREQ_OK;
                                                }
                                                else
                                                {
                                                    /* Ignore the request */
                                                    dataReturnValue_en = BUFREQ_E_NOT_OK;
                                                }
            #endif
                                            }
                                        }
                                    }

                                }
                                else
                                {
                                    /* Dcm buffer is not sufficient to receive the received request */
                                    dataReturnValue_en = BUFREQ_E_OVFL;
                                }
                            }
                            else
                            {
                                /* Received connection isn't the active connection and also active session isn't the default, hence
                        this is the classic case of applying the "complex" protocol preemption logic */
        #if(DCM_CFG_PROTOCOL_PREMPTION_ENABLED != DCM_CFG_OFF)
                                /* Handle protocol preemption in non default session */
                                dataReturnValue_en = Dcm_DsldPremptionHandling_u8(adrProtocolTable_pcst,TpSduLength,DcmRxPduId);
        #else
                                /*MR12 RULE VIOLATION: The is required for implementation*/
                                if(Dcm_DsldProtocol_pcst[idxProtocol_u8].nrc21_b != FALSE )
                                {
                                    /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                    dataReturnValue_en = BUFREQ_OK;
                                }
                                else
                                {
                                    /* Ignore the request */
                                    /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                    dataReturnValue_en = BUFREQ_E_NOT_OK;
                                }

        #endif
                                /* The below code snippet is reached if Functional TP request comes in non default session and not on the active connection */
                                /* If the request is a Functional TP request and Busy Repeat request feature is enabled for the protocol */
                                /*MR12 RULE VIOLATION: The is required for implementation*/
                                if(FALSE!=Dcm_DslDsd_CheckForFuncTpr(DcmRxPduId,info,TpSduLength))
                                {
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                    if((Dcm_DsldProtocol_pcst[idxProtocol_u8].nrc21_b != FALSE))
                                    {
                                        /* Call the DcmAppl API to get information if NRC 21 needs to be send or S3 server timer needs to be reset for the Func TP request */
                                        stIgnoreNRC21ResetS3Timer_u8 = DcmAppl_DcmIgnoreNRC21AndResetS3Timer(Dcm_DsldProtocol_pcst[Dcm_DsldConnTable_pcst[ Dcm_DsldRxTable_pcu8[DcmRxPduId]].protocol_num_u8].protocolid_u8);
                                        /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                        if(stIgnoreNRC21ResetS3Timer_u8==E_OK)
                                        {
                                            /* Set the variable to TRUE to indicate a Func TP request received in parallel to another request */
                                            /*MR12 RULE VIOLATION: The is required for implementation*/
                                            Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldFuncTp_b = TRUE;
                                            dataReturnValue_en = BUFREQ_OK;
                                        }
                                        /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program does not conform strictly to ISO:C90.- Control structure required for functionality implementation */
                                        else
                                        {
                                            /* Set the variable to FALSE and return value to BUFREQ_OK to indicate NRC 21 transmission  */
                                            /*MR12 RULE VIOLATION: The is required for implementation*/
                                            Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldFuncTp_b = FALSE;
                                            dataReturnValue_en = BUFREQ_OK;
                                        }
                                    }
                                    else
                                    {
                                        /* Do nothing */
                                    }
                                }
                            }
                            if(NULL_PTR!=RxBufferSizePtr)
                            {
                                if(dataReturnValue_en == BUFREQ_OK)
                                {
                                    /* At this stage of the execution if dataReturnValue_en is BUFREQ_OK, then Dcm has decided to process this
                            request. As Dcm needs to always receive the request in full, update Buffer capability as requested */
                                    *(RxBufferSizePtr) = TpSduLength;
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                    if (Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldCopyRxData_b != FALSE )
                                    {
                                        /* Store the length of the total to be received request into Rx Pdu Info struct,
                                and the same shall be decremented with every call of Dcm_CopyRxData */
                                        Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldRxPduBuffer_st.SduLength = TpSduLength;
                                            /* Store the corresponding protocol buffer pointer in case of normal protocol */
                                            Dcm_DslDsdRxPduArray_ast[DcmRxPduId].Dcm_DsldRxPduBuffer_st.SduDataPtr = adrProtocolTable_pcst->rx_buffer_pa;
                                    }
                                    /* FC_VariationPoint_START */
            #if(DCM_CFG_RXPDU_SHARING_ENABLED != DCM_CFG_OFF)
                                    /* If the request processed is a request on OBD_ON_CAN */
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                    if(dataObdReqInd_b != FALSE)
                                    {   /* Set the variable to denote that Rx on protocol OBD_ON_CAN is active */
                                        /*MR12 RULE VIOLATION: The is required for implementation*/
                                        Dcm_DsldObdReqIndn_b = TRUE;
                                    }
            #endif
                                    /* FC_VariationPoint_END */
                                }
                            }
                            else
                            {
                                dataReturnValue_en = BUFREQ_E_NOT_OK;
                                //Set DET Error NULL_PTR
                                DCM_DET_ERROR(DCM_STARTOFRECEPTION_ID , DCM_E_NULL_PTR )
                            }
                        }
                        else
                        {
                            /* Request is not accepted by Application, dataReturnValue_en is already set to the required value */
                        }
                    }
                    else
                    {
                        if(NULL_PTR!=RxBufferSizePtr)
                        {
                            /* If the SduLength is zero in the request, then the entire available Rx buffer size shall be returned. */
                            *(RxBufferSizePtr) = (uint16)(Dcm_DsldProtocol_pcst[idxProtocol_u8].rx_buffer_size_u32);
                            dataReturnValue_en = BUFREQ_OK;
                        }
                        else
                        {
                            dataReturnValue_en = BUFREQ_E_NOT_OK;
                            //Set DET Error NULL_PTR
                            DCM_DET_ERROR(DCM_STARTOFRECEPTION_ID , DCM_E_NULL_PTR )
                        }
                    }
                }
                else
                {
                    /* Either RxPdu is out of range, or Dcm is not in the state to accept this request, dataReturnValue_en is already initialised to the required value */
                }
            }
            else
            {
                /* Dcm is not initialised.DataReturnValue_en is already initialised to the required value */
            }
        }
        else
        {
              //Set DET Error NULL_PTR
              DCM_DET_ERROR(DCM_STARTOFRECEPTION_ID , DCM_E_NULL_PTR )
        }
    }
    else
    {           //Set DET Error Range Exceed
            DCM_DET_ERROR(DCM_STARTOFRECEPTION_ID ,  DCM_E_DCMRXPDUID_RANGE_EXCEED )
    }
    return (dataReturnValue_en);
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
 * AR40.10.0.0; 1     16.06.2015 SUL8KOR
 *   CSCRM00881372
 * 
 * AR40.10.0.0; 0     19.04.2015 GET1COB
 *   CSCRM00812745
 * 
 * AR40.9.0.0; 1     30.12.2014 GET1COB
 *   CSCRM00747877
 * 
 * AR40.9.0.0; 0     20.11.2014 PJR4KOR
 *   CSCRM00725114
 * 
 * AR40.8.0.0; 7     14.08.2014 GET1COB
 *   CSCRM00707984
 * 
 * AR40.8.0.0; 6     25.07.2014 GET1COB
 *   CSCRM00697150
 * 
 * AR40.8.0.0; 5     14.07.2014 CRA4KOR
 *   CSCRM00669932
 * 
 * AR40.8.0.0; 4     03.04.2014 GET1COB
 *   CSCRM00642841
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
