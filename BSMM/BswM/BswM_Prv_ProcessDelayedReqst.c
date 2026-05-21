/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2013 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:C$
 * $Name______:BswM_Prv_ProcessDelayedReqst$
 * $Variant___:AR40.7.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM.h"
#include "BswM_Prv.h"

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/***********************************************************
* Function name: void BswM_Prv_ProcessDelayedReqst ( )
* Description: This function fetches the delayed requests from
* the queue using the BswM_Prv_IntrptQueueOut function. The fetched
* requests are considered for mode arbitration and mode control.
* Return value: None
* Remarks:
***********************************************************/
#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)
FUNC(void, BSWM_CODE) BswM_Prv_ProcessDelayedReqst( void )
{
    VAR(uint8, AUTOMATIC) queueSize_u8 = 0;
    VAR(uint8, AUTOMATIC) requestType_u8 = 0xff;
    VAR(uint16, AUTOMATIC) sourceIndex_u16 = 0xff;
    VAR(uint16, AUTOMATIC) mode_u16 = 0xff;
    VAR(Std_ReturnType, AUTOMATIC) queueOutReturnVal_u8 = E_NOT_OK;

    /* Set the delayed request in progress flag */
    BswM_Prv_flgDelayedReqstProgress_b = TRUE;

    /* Store the current instance of the delayed request queue size */
    queueSize_u8 = BswM_Prv_IntrptQueueSize();
    /* Pop out from the queue till queueSize_u8 times */
    while( 0 != queueSize_u8  )
    {
        /* Enter critical section */
        SchM_Enter_BswM( BSWM_SCHM_EXCLSV_AREA );

        /* Queue out operation */
        queueOutReturnVal_u8 = BswM_Prv_IntrptQueueOut( &requestType_u8, &sourceIndex_u16, &mode_u16 );

        /* Exit critical section */
        SchM_Exit_BswM( BSWM_SCHM_EXCLSV_AREA );

        if( E_NOT_OK != queueOutReturnVal_u8 ) /* Check if the queue out operation is successful */
        {
            switch( requestType_u8 ) /* Which request type */
            {

#ifdef BSWM_CANSM_ENABLED
#if ( BSWM_CANSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_CANSM_CHANNELS > 0 )

                case BSWM_PRV_ID_CANSM:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_CanSMChnState_aen[sourceIndex_u16] = (CanSM_BswMCurrentStateType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_CanSMStateInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_CanSMStateInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_CanSMStateInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_CANSM_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_CanSMState_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_CanSMIndication( BswM_Prv_idCanSMChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_CANSM_CHANNELS > 0 ) */

#endif /* ( BSWM_CANSM_ENABLED == TRUE ) */
#endif /* BSWM_CANSM_ENABLED */

#ifdef BSWM_COMM_ENABLED
#if ( BSWM_COMM_ENABLED == TRUE )

#if ( BSWM_NO_OF_COMM_CHANNELS > 0 )

                case BSWM_PRV_ID_COMM:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_ComMChnMode_aen[sourceIndex_u16] = (ComM_ModeType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_ComMModeInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_ComMModeInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_ComMModeInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_COMM_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_ComMMode_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_ComMIndication( BswM_Prv_idComMChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_COMM_CHANNELS > 0 ) */

#endif /* ( BSWM_COMM_ENABLED == TRUE ) */
#endif /* BSWM_COMM_ENABLED */

#ifdef BSWM_DCM_ENABLED
#if ( BSWM_DCM_ENABLED == TRUE )

#if ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 )

                case BSWM_PRV_ID_DCMCOM:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_DcmComMode_aen[sourceIndex_u16] = (Dcm_CommunicationModeType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_DcmComModeInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_DcmComModeInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_DcmComModeInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_DCMCOM_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_DcmReqComMode_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_DcmComModeRequest( BswM_Prv_idDcmComMChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 ) */

                case BSWM_PRV_ID_DCMAPP:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_DcmAppUpdInd_b = (boolean)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_DcmAppUpdIndModeInfo_st.ModeReqVld_bl )
                    {
                        BswM_Prv_DcmAppUpdIndModeInfo_st.ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_DcmAppUpdIndModeInfo_st.ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_DCMAPP_DEFERRED_BIT_PST, TRUE );
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_DcmApplicationUpdatedIndication( BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_DCM_ENABLED == TRUE ) */
#endif /* BSWM_DCM_ENABLED */

#ifdef BSWM_ECUM_ENABLED
#if ( BSWM_ECUM_ENABLED == TRUE )

                case BSWM_PRV_ID_ECUMST:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_EcuMMode_u8 = (EcuM_StateType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_EcuMModeInfo_st.ModeReqVld_bl )
                    {
                        BswM_Prv_EcuMModeInfo_st.ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_EcuMModeInfo_st.ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_ECUMST_DEFERRED_BIT_PST, TRUE );
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_EcuMIndication( BSWM_IMMEDIATE );
                    }
                }
                break;

#if ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 )

                case BSWM_PRV_ID_ECUMWKP:
                {
                    /* Store passed wakeup source state indication into table */
                    BswM_Prv_EcuMWakeup_au8[sourceIndex_u16] = (EcuM_WakeupStatusType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_EcuMWakeupInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        /* Set the request state to TRUE */
                        BswM_Prv_EcuMWakeupInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Request is Is Deferred/ Immediate */
                    if ( BSWM_IMMEDIATE != BswM_Prv_EcuMWakeupInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* If Deferred request */
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_ECUMWKP_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_EcuMWakeup_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* If Immediate request */
                        BswM_CalcRule_EcuMWakeupSource( BswM_Prv_idEcuMWakSrcTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 ) */

#endif /* ( BSWM_ECUM_ENABLED == TRUE ) */
#endif /* BSWM_ECUM_ENABLED */

#ifdef BSWM_ETHSM_ENABLED
#if ( BSWM_ETHSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_ETHSM_CHANNELS > 0 )

                case BSWM_PRV_ID_ETHSM:
                {
                    /* copy to the global variable for mode arbitrations */
                    BswM_Prv_EthSMChnState_aen[sourceIndex_u16] = (EthSM_NetworkModeStateType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_EthSMStateInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_EthSMStateInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_EthSMStateInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_ETHSM_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_EthSMState_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_EthSMIndication( BswM_Prv_idEthSMChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_ETHSM_CHANNELS > 0 ) */

#endif /* ( BSWM_ETHSM_ENABLED == TRUE ) */
#endif /* BSWM_ETHSM_ENABLED */

#ifdef BSWM_FRSM_ENABLED
#if ( BSWM_FRSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_FRSM_CHANNELS > 0 )

                case BSWM_PRV_ID_FRSM:
                {
                    /* copy to the global variable for mode arbitrations */
                    BswM_Prv_FrSMChnState_aen[sourceIndex_u16] = (FrSM_BswM_StateType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_FrSMStateInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_FrSMStateInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_FrSMStateInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_FRSM_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_FrSMState_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_FrSMIndication( BswM_Prv_idFrSMChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_FRSM_CHANNELS > 0 ) */

#endif /* ( BSWM_FRSM_ENABLED == TRUE ) */
#endif /* BSWM_FRSM_ENABLED */

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if ( BSWM_GENERIC_REQUEST_ENABLED == TRUE )

#if ( BSWM_NO_OF_USERS > 0 )

                case BSWM_PRV_ID_GRCREQ:
                {
                    /* Store passed mode request into global variable */
                    BswM_Prv_ModeReq_auo[sourceIndex_u16] = (BswM_ModeType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_ModeReqInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_ModeReqInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_ModeReqInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_GRCREQ_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_ModeReq_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_GenericRequest( BswM_Prv_idUsrTab_cauo[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_USERS > 0 ) */

#endif /* ( BSWM_GENERIC_REQUEST_ENABLED == TRUE ) */
#endif /* BSWM_GENERIC_REQUEST_ENABLED */

#ifdef BSWM_LINSM_ENABLED
#if ( BSWM_LINSM_ENABLED == TRUE )

#if ( BSWM_NO_OF_LINSM_CHANNELS > 0 )

                case BSWM_PRV_ID_LINSM:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_LinSmChnMode_aen[sourceIndex_u16] = (LinSM_ModeType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_LinSmModeInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_LinSmModeInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_LinSmModeInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_LINSM_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_LinSmMode_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_LinSMIndication( BswM_Prv_idLinSMChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_LINSM_CHANNELS > 0 ) */

#if ( BSWM_NO_OF_LINSMSCH_CHANNELS > 0 )

                case BSWM_PRV_ID_LINSCH:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_LinSmSchMode_au8[sourceIndex_u16] = (LinIf_SchHandleType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if( FALSE == BswM_Prv_LinSmSchInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_LinSmSchInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_LinSmSchInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_LINSCH_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_LinSmSch_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_LinScheduleIndication( BswM_Prv_idLinSMSchChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_LINSMSCH_CHANNELS > 0 ) */

#endif /* ( BSWM_LINSM_ENABLED == TRUE ) */
#endif /* BSWM_LINSM_ENABLED */

#ifdef BSWM_LINTP_ENABLED
#if ( BSWM_LINTP_ENABLED == TRUE )

#if ( BSWM_NO_OF_LINTP_CHANNELS > 0 )

                case BSWM_PRV_ID_LINTP:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_LinTpChnMode_aen[sourceIndex_u16] = (LinTp_Mode)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_LinTpModeInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_LinTpModeInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_LinTpModeInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags. */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_LINTP_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_LinTpMode_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_LinTpModeRequest( BswM_Prv_idLinTPChnTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_LINTP_CHANNELS > 0 ) */

#endif /* ( BSWM_LINTP_ENABLED == TRUE ) */
#endif /* BSWM_LINTP_ENABLED */

#ifdef BSWM_NVM_ENABLED
#if ( BSWM_NVM_ENABLED == TRUE )

#if ( BSWM_NVM_LIST_DELIMITER > 0 )

                case BSWM_PRV_ID_NVMBKMD:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_NvMCrntBlkMode_aen[sourceIndex_u16] = (NvM_RequestResultType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_NvMCrntBlkModeInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_NvMCrntBlkModeInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_NvMCrntBlkModeInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_NVMBKMD_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_NvMReqCrntBlkMode_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_NvMRequest( BswM_Prv_idNvMCrntBlkModeTab_cau16[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NVM_LIST_DELIMITER > 0 ) */

#if ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 )

                case BSWM_PRV_ID_NVMJBMD:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_NvMCrntJbMode_aen[sourceIndex_u16] = (NvM_RequestResultType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_NvMCrntJbModeInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_NvMCrntJbModeInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_NvMCrntJbModeInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_NVMJBMD_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_NvMReqCrntJbMode_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_NvMJobModeIndication( BswM_Prv_idNvMServTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 ) */

#endif /* ( BSWM_NVM_ENABLED == TRUE ) */
#endif /* BSWM_NVM_ENABLED */

#ifdef BSWM_SD_ENABLED
#if ( BSWM_SD_ENABLED == TRUE )

#if ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 )

                case BSWM_PRV_ID_SDCLNSRV:
                {
                    /* copy to the global variable for mode arbitrations */
                    BswM_Prv_StateSdClientService_aen[sourceIndex_u16] = (Sd_ClientServiceCurrentStateType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_SdClientServiceInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_SdClientServiceInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_SdClientServiceInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_SDCLNSRV_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_SdClientService_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_SdClientServiceCurrentState( BswM_Prv_idSdClientServiceTab_cau16[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 ) */

#if ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 )

                case BSWM_PRV_ID_SDCNSEVGRP:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_StateSdConsumedEventGroup_aen[sourceIndex_u16] = (Sd_ConsumedEventGroupCurrentStateType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_SdConsumedEventGroupInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_SdConsumedEventGroupInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_SdConsumedEventGroupInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_SDCNSEVGRP_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_SdConsumedEventGroup_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_SdConsumedEventGroupCurrentState( BswM_Prv_idSdConsumedEventGroupTab_cau16[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 ) */

#if ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 )

                case BSWM_PRV_ID_SDEVHAN:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_StateSdEventHandler_aen[sourceIndex_u16] = (Sd_EventHandlerCurrentStateType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_SdEventHandlerInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_SdEventHandlerInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_SdEventHandlerInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_SDEVHAN_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_SdEventHandler_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_SdEventHandlerCurrentState( BswM_Prv_idSdEventHandleTab_cau16[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 ) */

#endif /* ( BSWM_SD_ENABLED == TRUE ) */
#endif /* ( BSWM_SD_ENABLED ) */

#ifdef BSWM_RB_COMMPNC_ENABLED
#if ( BSWM_RB_COMMPNC_ENABLED == TRUE )

#if ( BSWM_NO_OF_COMMPNC > 0 )

                case BSWM_PRV_ID_PNC:
                {
                    /* copy to the global variable for mode arbitration */
                    BswM_Prv_ComMPncMode_aen[sourceIndex_u16] = (ComM_PncModeType)mode_u16;

                    /* update the flag for receiving the mode request or mode indication */
                    if ( FALSE == BswM_Prv_ComMPncModeInfo_ast[sourceIndex_u16].ModeReqVld_bl )
                    {
                        BswM_Prv_ComMPncModeInfo_ast[sourceIndex_u16].ModeReqVld_bl = TRUE;
                    }

                    /* Check for deferred to be processed in the main function of BswM */
                    if ( BSWM_IMMEDIATE != BswM_Prv_ComMPncModeInfo_ast[sourceIndex_u16].ReqProcessing_en )
                    {
                        /* Update deferred request flags */
                        Bfx_PutBit_u32u8u8( &BswM_Prv_DfrdReqst_u32, BSWM_PNC_DEFERRED_BIT_PST, TRUE );
                        BswM_Prv_Dfrd_ComMPncMode_ab[sourceIndex_u16] = TRUE;
                    }
                    else
                    {
                        /* Process Immediate request */
                        BswM_CalcRule_ComMPncRequest( BswM_Prv_idComMPncTab_cau8[sourceIndex_u16], BSWM_IMMEDIATE );
                    }
                }
                break;

#endif /* ( BSWM_NO_OF_COMMPNC > 0 ) */

#endif /* ( BSWM_RB_COMMPNC_ENABLED == TRUE ) */
#endif /* BSWM_RB_COMMPNC_ENABLED */

                default:
                {
                    /* do nothing */
                }
                break;
            }
        }

#if ( BSWM_PDUGRPSWT_USED == TRUE )
        BswM_Prv_CalcPduGrpSwt();
#endif /* ( BSWM_PDUGRPSWT_USED == TRUE ) */

        /* decrement the count for the queue out operation */
        queueSize_u8 --;
    }

    /* clear the delayed request in progress flag */
    BswM_Prv_flgDelayedReqstProgress_b = FALSE;

}
#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /* BSWM_RB_INTRPTQUEUE_MAXSIZE */

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.7.0.0; 1     30.10.2014 PMR1KOR
 *   CSCRM00709566- Generic Request user-id table
 * 
 * AR40.7.0.0; 0     22.10.2014 PMR1KOR
 *   CSCRM00709553:Compilation for empty configuration
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   CSCRM00627438: Support for SplitBSW
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
