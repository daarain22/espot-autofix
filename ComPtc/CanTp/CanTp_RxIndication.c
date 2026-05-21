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
 * $Namespace_:\Comp\CanTp$
 * $Class_____:C$
 * $Name______:CanTp_RxIndication$
 * $Variant___:AR40.10.0.0$
 * $Revision__:4$
 **********************************************************************************************************************
</BASDKey>*/

#include "PduR_CanTp.h"
#include "CanTp_Priv.h"
#include "CanIf.h"


/**
 **************************************************************************************************
 * CanTp_RxIndication - Call-back function provided to CanIf for indicating reception of a frame
 *
 * \param           CanTpRxPduId - Rx N-Sdu Id of the received frame
 * \param           CanTpRxPduPtr - Pdu Info Structure which contains the DLC and pointer to data
 *
 * \retval          void
 *
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

FUNC( void, CANTP_CODE ) CanTp_RxIndication(
        VAR( PduIdType, AUTOMATIC )                        CanTpRxPduId,
        P2CONST( PduInfoType, AUTOMATIC, CANTP_APPL_DATA ) CanTpRxPduPtr
)
{

#if ( CANTP_RX_PDU_NUM > 0 )
    VAR( uint8_least, AUTOMATIC )                                   Index_u;
    VAR( uint8_least, AUTOMATIC )                                   DLC_u;
    VAR( uint8_least, AUTOMATIC )                                   CopyLen_u;
    VAR( uint8_least, AUTOMATIC )                                   PciHN_u;
    VAR( uint8_least, AUTOMATIC )                                   PciLN_u;
    VAR( uint8_least, AUTOMATIC )                                   PayloadSF_u;
    VAR( uint32, AUTOMATIC )                                        TotLen_u;
    VAR( BufReq_ReturnType, AUTOMATIC )                             RetValue;
    VAR( boolean, AUTOMATIC )                                       ValidPdu_u;
    VAR( uint8, AUTOMATIC )                                         RxNTaTxNSa_u;
    VAR( uint8, AUTOMATIC )                                         ErrorId;
    VAR( PduLengthType, AUTOMATIC )                                 ApplLen_u;
#if ( CANTP_OSTIMER_USE != FALSE )
    VAR( Std_ReturnType, AUTOMATIC )                               	Status;
    VAR( uint32, AUTOMATIC )                            			CurrTick_u32;
#endif
    VAR( uint32, AUTOMATIC )                                		FRT_u32;
    P2VAR( uint8, AUTOMATIC, CANTP_APPL_DATA )                      RxBuf_pu8;
    P2CONST( CanTp_RxPduConf_t, AUTOMATIC, CANTP_APPL_CONST )       RxPduConf_pcs;
    P2CONST( CanTp_RxPdu2ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )  RxPdu2Conn_pcs;
    P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA )        ChanRamData_ps;
    P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )        ConnConf_pcs;
    P2CONST( CanTp_TimingsConf_t, AUTOMATIC, CANTP_APPL_CONST ) 	TimingsConf_pcs;
#if ( CANTP_TRANSMIT_FROMRXIND != CANTP_OFF)
    VAR( boolean, AUTOMATIC )                                   	TxToCanIf_b;
    VAR( Std_ReturnType, AUTOMATIC )                            	StdRetVal;
    P2VAR( uint8, AUTOMATIC, CANTP_APPL_DATA )                 	 	Buf_pu8;
    VAR( uint8_least, AUTOMATIC )                               	BSMax_u;
    VAR( uint8_least, AUTOMATIC )                               	STMin_u;
    VAR( uint16_least, AUTOMATIC )									CFsOfAppl_u;
    P2CONST( CanTp_RxConnConf_t, AUTOMATIC, CANTP_APPL_CONST )  	RxConnConf_pcs;
    VAR( uint16_least, AUTOMATIC )                              	BS_u;
#endif
	VAR( uint8_least, AUTOMATIC )                                   PciOffset;
    VAR( uint8_least, AUTOMATIC )                                   DataOffset;
    VAR( uint8, AUTOMATIC )                                         RxDl;
	VAR( uint32, AUTOMATIC )                                        Len;


#if ( CANTP_OSTIMER_USE != FALSE )
    CurrTick_u32=0;
#endif
    ValidPdu_u = FALSE;
    RxBuf_pu8 = NULL_PTR;
    ErrorId = 0xFF;
    FRT_u32 = CanTp_FRT_u32;   				 /* This variable is initialized so as to remove the QAC warning. */

    RxPdu2Conn_pcs = CanTp_ConfigParam_pcs->RxPdu2Conn_pcs;



    /*  The variables are initialized only if the Burst Mode is enabled --> initialized here to avoid misra warning*/
#if ( CANTP_TRANSMIT_FROMRXIND != CANTP_OFF )
    TxToCanIf_b = FALSE;
    PayloadSF_u = 0;
    CopyLen_u = 0;
#endif

    /* Check if the CanTp Main State is CANTP_ON */
    if ( CanTp_MainState != CANTP_OFF )
    {

        /* The COMMON lock is used here because, in event of CanIf main function interrupting CanTp main function, the CanTp.c has
	the possiblity to execute in parallel(in multi-core), or to interrupt the rxindication (in single-core) and continue in cantp.c,
	then the CanTp_FRT_u32 will be in race, so this lock avoid such a race condition */


#if ( CANTP_OSTIMER_USE != FALSE )
        Status = CanTp_GetCounterValue(CANTP_COUNTERID, &CurrTick_u32);
        if ( Status == E_OK )
        {
            /* Convert the ticks to us, depending on the resolution of OS Timer */
            FRT_u32 = CanTp_FRT_u32 + CANTP_TICKS2US_COUNTER ( (CurrTick_u32 - CanTp_PrevTick_u32) );
        }
        else
        {
            /* Update timer value with the global variable which is updated in CanTp main function cycle */
			CurrTick_u32=CanTp_PrevTick_u32;
            FRT_u32 = CanTp_FRT_u32;
            CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_OSTIMER_FAILURE )
        }
#else
        /* Update timer value with the global variable which is updated in CanTp main function cycle */
        FRT_u32 = CanTp_FRT_u32;
#endif



        /* Check if the received N-PDU Id is valid */
        if ( CanTpRxPduId < CANTP_RX_PDU_NUM )
        {
            /* Check for NULL_PTR and MAX DLC check for the received frame */
			/* Check MIN DLC to ensure that PCI Byte is available */
            if ( ( CanTpRxPduPtr->SduDataPtr != NULL_PTR ) && ( CanTpRxPduPtr->SduLength <= CANTP_CFG_CANFD_MAX_RX_DL ) && (CanTpRxPduPtr->SduLength >= 2))
            {
                /* Store the buffer pointer in a local copy */
                RxBuf_pu8 = CanTpRxPduPtr->SduDataPtr;

                /* Initialize the Rx Pdu and Rx Pdu to Connection Mapping Structure */
                RxPduConf_pcs = CanTp_ConfigParam_pcs->RxPduConf_pcs + CanTpRxPduId;
                RxPdu2Conn_pcs = CanTp_ConfigParam_pcs->RxPdu2Conn_pcs + RxPduConf_pcs->FirstIdx_u8;

                /* Check if Address Format is EXTENDED, if so then it is also required to validate the first byte */
                if ( RxPduConf_pcs->AddrFmt_u8 != CANTP_STANDARD )
                {
                    /* Extended */
                    RxNTaTxNSa_u = *(RxBuf_pu8);
                    RxBuf_pu8++;

                    /* Many Extended Address may be mapped to the same N-PDU Id, thus search for a proper mapping */
                    for ( Index_u = 0 ; Index_u < RxPduConf_pcs->NumofIdx_u8 ; Index_u++ )
                    {
                        /* Check if the received first byte is as configured */
                        if ( RxNTaTxNSa_u == RxPdu2Conn_pcs->RxNTaTxNSa_u8 )
                        {
                            /* Mapping found */
                            ValidPdu_u = TRUE;
                            break;
                        }

                        /* Increment to the next Extended Address supported for this N-Pdu Id */
                        RxPdu2Conn_pcs++;
                    }
                }
                else
                {
                    /* Standard */
                    /* No further validation required for PDU validation */
                    ValidPdu_u = TRUE;
                }
            }
            else
            {
                /* Data Pointer passed is NULL */
                if ( CanTpRxPduPtr->SduDataPtr == NULL_PTR )
                {
                    /* Data pointer is NULL */
                    CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_PARAM_CONFIG )
                }
                /* DLC value is not within required limits */
                else
                {
                    /* Invalid DLC is passed to CanTp */
                    CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_DLC )
                }
            }
        }
        else
        {

            /* Invalid Pdu Id received */
            CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_RX_ID )

        }

    }
    else
    {
        /* CanTp Module is not yet initialized by Com Manager */
        CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_UNINIT )
    }


    /* Check if the PDU information has been validated */
    if ( ( ValidPdu_u != FALSE ) && ( RxBuf_pu8 != NULL_PTR ) )
    {
        /* Retrieve PCI Information both high nibble and low nibble */
        PciHN_u = *(RxBuf_pu8) & 0xF0u;
        PciLN_u = *(RxBuf_pu8) & 0x0Fu;
        RxBuf_pu8++;
        DLC_u = CANTP_MAXDLCLEN;

        /* Only Supported frame formats are - SF/FF/CF/FC */
        if ( PciHN_u <= CANTP_CF_HIGHNIBBLE )
        {
            /* Received frame is either SF/FF or CF */
            CopyLen_u = 0;

            /* Does this N-PDU Id and N-Ta combination support receive of SF/FF/CF */
            if ( RxPdu2Conn_pcs->RxConnIdx_u8 < CANTP_CONN_NUM )
            {
                /* Initialize that Connection and Channel */
                ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + RxPdu2Conn_pcs->RxConnIdx_u8;
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
                ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ( ConnConf_pcs->ChanIdx_u8 * 2 )
                                                                    				           + CANTP_RX_CHANNEL;
#else
                ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ConnConf_pcs->ChanIdx_u8;
#endif
                /* initializes the timing parameter for the current connection */
                TimingsConf_pcs = CanTp_ConfigParam_pcs->TimingsConf_pcs + ConnConf_pcs->TimeOutIdx_u8;
#if (CANTP_TRANSMIT_FROMRXIND != CANTP_OFF)
                /* initializes the RxconnConf_pcs pointer with the details of the active connection*/
                RxConnConf_pcs = CanTp_ConfigParam_pcs->RxConnConf_pcs + ConnConf_pcs->AddtPrmIdx_u8;
#endif

                PayloadSF_u = CANTP_SF_MAXLEN - CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8);
                /* Is the received frame a Consecutive Frame */
                if ( PciHN_u == CANTP_CF_HIGHNIBBLE )
                {
                    /* During the execution of the lines in this state, the CanTp_MainFunction may interrupt CanTp_RxIndication.
                     * If the flag ChanRamData_ps->Error_u8 was already set for a previous error, it would be processed in the main
                     * function and reset there. Also, the state would be changed to CANTP_IDLE in the main function.
                     * If no interrupt protection is provided here, PduR_CanTpCopyRxData may be called from here even though the
                     * connection is actually aborted in the main function. Also, if no interrupt protection is provided here,
                     * there are chances that a timeout occurs in the CanTp_MainFunction and the code execution continues here
                     * in spite of the timeout*/

                    SchM_Enter_CanTp_LockforMultiCore();
                    SchM_Enter_CanTp_LockforSingleCore();


                    /* Only receive CF under the following conditions: */
                    /* 1) Check if the channel is in Reception and expecting CF (i.e. Internal State = CANTP_RX_PCF) */
                    /* 2) Is Active connection same as received connection */
                    /* 3) Is the channel ready to accept a CF and waiting for one */
                    /* 4) No New SF/FF reception has been started on the same channel, connection */
                    if (
                            ( ChanRamData_ps->TpState_e == CANTP_RECEPTION ) &&
                            ( ChanRamData_ps->IntTpState_e == CANTP_RX_PCF ) &&
                            ( RxPdu2Conn_pcs->RxConnIdx_u8 == ChanRamData_ps->ActConn_u8 ) &&
                            ( ChanRamData_ps->WtForFc_u16 > 0 ) &&
                            ( ChanRamData_ps->NewRxPdu_b == FALSE )
                    )
                    {
#if (( CANTP_OSTIMER_USE != FALSE ) && ( CANTP_STRICT_BSCRTIMEOUT_CHECK != FALSE ))
                        if (( FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->CsCrTo_u32 )
                        {
                            ChanRamData_ps->TpState_e = CANTP_IDLE;
                            ChanRamData_ps->IntTpState_e = CANTP_TXRX_IDLE;
							PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_TIMEOUT_CR );
                            ErrorId = CANTP_E_TIMEOUT_CR;
                        }
                        else
#endif
                        {

								if (CanTp_IsCanFdSupported())
								{
									PayloadSF_u = CanTp_GetRxDl(ChanRamData_ps) - CanTp_GetPciOffset(ConnConf_pcs) - 1;
									DLC_u = CanTp_GetRxDl(ChanRamData_ps);
								}

                                /* Is this the last CF */
                                if ( ChanRamData_ps->ToTNoOfCF_u16 != 1 )
                                {
                                    /* Not the last CF */
                                    CopyLen_u = PayloadSF_u;
                                }
                                else
                                {
                                    /* Last CF may have lesser length than the maximum DLC */
                                    CopyLen_u = (uint8_least)((ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16 - 1) % PayloadSF_u) + 1u ;
  									DLC_u = CopyLen_u + CanTp_GetPciOffset(ConnConf_pcs) + 1u;
                                    DLC_u = CanTp_GetCanDl(DLC_u);
                                    if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) == CANTP_PADDINGON )
                                    {
  									    DLC_u = CANTP_MAX(DLC_u, 8u);
									}
                                }

                                /* The Strict DLC check is checked as there is a possibility where CF length can be less than 8 bytes */
#if ( CANTP_STRICTDLCCHECK != FALSE )
                                /* Accept DLC exactly equal to expected length  */
                                if ( ( CanTpRxPduPtr->SduLength == DLC_u ) && ( ChanRamData_ps->Error_u8 == CANTP_NO_ERROR ) )
#else
                                    /* Accept DLC greater than or equal to minimum required length  */
                                    if ( ( CanTpRxPduPtr->SduLength >= DLC_u ) && ( ChanRamData_ps->Error_u8 == CANTP_NO_ERROR ) )
#endif
                                    {
                                        /* Received Sequence number should be the expected Sequence Number
                            and no error should have occurred during earlier segmented reception, else Error */
                                        if ( PciLN_u == ChanRamData_ps->CurSeqNum_u8 )
                                        {
                                            /* Restart CR Timer */
#if ( CANTP_OSTIMER_USE != FALSE )
											CanTp_FRT_u32 = FRT_u32;
											CanTp_PrevTick_u32 = CurrTick_u32;
#endif
											ChanRamData_ps->TimerStrt_u32 = FRT_u32;

                                            /*Copy the data ptr and actual length into Ram Data PduInfo structure*/
                                            ChanRamData_ps->PduInfo_s.SduDataPtr = (
                                                    CanTpRxPduPtr->SduDataPtr + CANTP_CF_PCISIZE +
                                                    CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8)
                                            );
                                            ChanRamData_ps->PduInfo_s.SduLength = (PduLengthType)CopyLen_u;

                                            RetValue = PduR_CanTpCopyRxData( ConnConf_pcs->NSduId ,
                                                    &ChanRamData_ps->PduInfo_s ,
                                                    &ApplLen_u
                                            );
                                            /* The OUT parameter is ignored as Appl has already provided buffer in the state
                                             * CANTP_RX_REQUESTRECEIVED or CANTP_RX_PCF*/
                                            if (RetValue == BUFREQ_OK )
                                            {

                                                /* Earlier, the following lines of code were placed before calling PduR_CanTpCopyRxData above.
                                                 * In such a situation, if the CanTpMainFunction interrupted CanTp_RxIndication, or, executed
                                                 * in parallel to CanTp_RxIndication (In Multi-Core Systems), the next FC frame may be
                                                 * transmitted from the CanTp mainfunction before copying the last CF in PduR_CanTpCopyRxData.
                                                 * Hence, the lines of code are moved to the present location below */

                                                /* Increment the Sequence Number */
                                                ChanRamData_ps->CurSeqNum_u8++;
                                                ChanRamData_ps->CurSeqNum_u8 = ChanRamData_ps->CurSeqNum_u8 & 0x0Fu ;
                                                /* Decrement Total of CF to receive by one */
                                                ChanRamData_ps->ToTNoOfCF_u16--;
                                                /* Decrement count which is for monitoring the last CF before next FC */
                                                ChanRamData_ps->WtForFc_u16--;

                                                if ( ChanRamData_ps->ToTNoOfCF_u16 == 0x00 )
                                                {
                                                    /* End of Segmented Reception */

                                                    ChanRamData_ps->TpState_e = CANTP_IDLE;
                                                    PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_OK );
                                                }

                                                else
                                                {
                                                    /* More CFs are to be received. Ignore the OUT parameter ApplRemBufLen */

#if (CANTP_TRANSMIT_FROMRXIND != CANTP_OFF)
                                                    if ( ChanRamData_ps->WtForFc_u16 == 0 )
                                                    {
                                                        ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;

                                                        if ( ChanRamData_ps->ApplBufAvail_b != FALSE )
                                                        {
                                                            /* This check is to ensure that the CurTrnLen is not updated when this state is re entered,
                                                             * after the application returns BUFREQ_E_BUSY*/
                                                            ChanRamData_ps->ApplBufAvail_b = FALSE;
                                                            ChanRamData_ps->CurTrnLen_u16 += (uint16)(
                                                                    ChanRamData_ps->BlockSize_u8 *
                                                                    PayloadSF_u
                                                            );
                                                        }
                                                        /* Calculate the minimum buffer that is required to proceed with the Reception
                                                         * The second check in the If statement ensures that at least one FC is already
                                                         * transmitted */
#if (CANTP_CHANGEPARAMETERREQUEST != STD_OFF)
                                                        BSMax_u = CanTp_BS_au8[(ChanRamData_ps->ActConn_u8 - CANTP_TXCONN_NUM)];
                                                        STMin_u = CanTp_STmin_au8[(ChanRamData_ps->ActConn_u8 - CANTP_TXCONN_NUM)];
#else
                                                        BSMax_u = RxConnConf_pcs->BSmax_u8;
                                                        STMin_u = RxConnConf_pcs->STmin_u8;
#endif
                                                        if(STMin_u == 0u)
                                                        {
                                                            if ( ( BSMax_u != 0x00u ) &&
                                                                    ( ChanRamData_ps->BlockSize_u8 != 0x00u )
                                                            )
                                                            {
                                                                /* If this is not the last block to be received, buffer provided must be enough to
                                                                 * transmit the constant CF , else Buffer provided must be be able to fit the last
                                                                 * block to be received */
                                                                if ( ( ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16 ) >=
                                                                        (uint16)( ChanRamData_ps->BlockSize_u8 * PayloadSF_u )
                                                                )
                                                                {
                                                                    BS_u = ( ChanRamData_ps->BlockSize_u8 * PayloadSF_u );
                                                                }
                                                                else
                                                                {
                                                                    BS_u = ( ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16 ) ;
                                                                }
                                                            }
                                                            else
                                                            {
                                                                /* If BS need not be maintained constant, or if the Constant BS is not fixed yet
                                                                 * it is required to get the sufficient buffer to send the correct Block size
                                                                 * value in the flow control*/
                                                                if ((ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16) >= (uint16)PayloadSF_u)
                                                                {
                                                                    BS_u = PayloadSF_u;
                                                                }
                                                                else
                                                                {
                                                                    BS_u = (ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16);
                                                                }

                                                            }
                                                            /* Initializing the local variable to avoid MISRA warning */
                                                            CFsOfAppl_u = 0x00;
                                                            /* Get the status of available buffer in the application. The BS will be recalculated if
                                                             * already available buffer is updated by the application */
                                                            ChanRamData_ps->PduInfo_s.SduDataPtr = NULL_PTR;
                                                            ChanRamData_ps->PduInfo_s.SduLength = 0x00;

                                                            /*PduR_CanTpCopyRxData will be called from RxIndication to request the buffer before
                                                             * sending the flow control directly from RxIndication*/
                                                            RetValue = PduR_CanTpCopyRxData(
                                                                    ConnConf_pcs->NSduId,
                                                                    &ChanRamData_ps->PduInfo_s ,
                                                                    &ChanRamData_ps->ApplRemBufLen
                                                            );

                                                            if ( RetValue == BUFREQ_OK )
                                                            {

                                                                /* Application has to provide sufficient buffer to send the correct size,
                                                                 * if sufficient buffer not provided then wait frame will sent from the
                                                                 * rxindication if the retry time for buffer is zero */
                                                                if ( ChanRamData_ps->ApplRemBufLen >=  BS_u)
                                                                {
                                                                    /* If Constant BS is enabled (RxConnConf_pcs->BSmax_u8 != 0x00), the buffer
                                                                     * provided must be enough to at least send the previously sent BS in  the
                                                                     * FC frame */

                                                                    /*Reset the FC Wait counter*/
                                                                    ChanRamData_ps->ctNoOfFcWT_u8 = 0;

                                                                    ChanRamData_ps->ApplBufAvail_b = TRUE;
                                                                    ChanRamData_ps->FlowStatus_e = CANTP_FC_CTS;

                                                                    /* Calculate Block Size based on Appl Buffer Len and Pdu length in the group */
                                                                    if (
                                                                            ChanRamData_ps->ApplRemBufLen >=
                                                                            ( ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16 )
                                                                    )
                                                                    {
                                                                        CFsOfAppl_u = ChanRamData_ps->ToTNoOfCF_u16;
                                                                    }
                                                                    else
                                                                    {
                                                                        /* Total CF which can received in Appl buffer would be BS */
                                                                        CFsOfAppl_u = (
                                                                                ChanRamData_ps->ApplRemBufLen /
                                                                                (uint16) PayloadSF_u
                                                                        );
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    /* Insufficient buffer provided. Retry for buffer if timer has not expired */
                                                                    if (TimingsConf_pcs->BsBrTo_u32 == 0u)
                                                                    {
                                                                        if ( ChanRamData_ps->ctNoOfFcWT_u8 != RxConnConf_pcs->MaxFCWT_u8 )
                                                                        {
                                                                            ChanRamData_ps->ctNoOfFcWT_u8++;
                                                                            ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
                                                                        }
                                                                        else
                                                                        {
                                                                            /* Terminate without sending FC as maximum wait frames are already sent */
                                                                            ChanRamData_ps->TpState_e = CANTP_IDLE;

                                                                            /* Provide negative Rx Indication to Appl. */
                                                                            PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_WFT_OVRN );
                                                                            ErrorId = CANTP_E_WFT_OVRN;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                            else if ( RetValue == BUFREQ_E_BUSY )
                                                            {
                                                                if (TimingsConf_pcs->BsBrTo_u32 == 0u)
                                                                {
                                                                    /* checks if max FC(wait) frames are sent */
                                                                    if ( ChanRamData_ps->ctNoOfFcWT_u8 != RxConnConf_pcs->MaxFCWT_u8 )
                                                                    {
                                                                        ChanRamData_ps->ctNoOfFcWT_u8++;
                                                                        ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
                                                                    }
                                                                    else
                                                                    {
                                                                        /* Terminate without sending FC */
                                                                        ChanRamData_ps->TpState_e = CANTP_IDLE;

                                                                        /* Provide negative Rx Indication to Appl. */
                                                                        PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_WFT_OVRN );
                                                                        ErrorId = CANTP_E_WFT_OVRN;
                                                                    }
                                                                }
                                                            }
                                                            else
                                                            {
                                                                /* Terminate without sending FC */
                                                                ChanRamData_ps->TpState_e = CANTP_IDLE;

                                                                /* Provide negative Rx Indication to Appl. */
                                                                PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                                ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
                                                            }
                                                            if ( ChanRamData_ps->FlowStatus_e != CANTP_FC_UNDEFINED )
                                                            {
                                                                if ( ChanRamData_ps->FlowStatus_e == CANTP_FC_CTS )
                                                                {
                                                                    if ( CFsOfAppl_u >= ChanRamData_ps->ToTNoOfCF_u16 )
                                                                    {
                                                                        /* Complete buffer has been provided to receive the remaining data */
                                                                        BS_u = 0;
                                                                        /* If BS is to be maintained constant,(BSMax_u > 0x00) the previously sent
                                                                         * BS is again transmitted in this FC */
                                                                        if ( BSMax_u != 0u )
                                                                        {
                                                                            if ( ChanRamData_ps->BlockSize_u8 == 0x00 )
                                                                            {
                                                                                /* No FC has been transmitted until now. Hence we may fix the BS now */
                                                                                ChanRamData_ps->BlockSize_u8 = (uint8)BSMax_u;
                                                                            }
                                                                            /* Check if this is the last block to be received. The last block may have lesser
                                                                             * CFs than the transmitted BS*/
                                                                            if ( ChanRamData_ps->ToTNoOfCF_u16 > ChanRamData_ps->BlockSize_u8 )
                                                                            {
                                                                                ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->BlockSize_u8;
                                                                            }
                                                                            else
                                                                            {
                                                                                ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->ToTNoOfCF_u16;
                                                                            }
                                                                        }
                                                                        else
                                                                        {
                                                                            /* BS need not be maintained constant. Send BS = 0x00 */
                                                                            ChanRamData_ps->BlockSize_u8 = 0x00;
                                                                            ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->ToTNoOfCF_u16;
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        /* Only part of the buffer reqd. to receive the remaining data has been
                                                                         * provided*/
                                                                        BS_u = CFsOfAppl_u;
                                                                        if ( ( BSMax_u != 0u ) && ( ChanRamData_ps->BlockSize_u8 != 0x00u ) )
                                                                        {
                                                                            /* BS must be maintained constant (BSMax_u > 0x00),it has already
                                                                             * been ensured that the buffer received from appl is sufficient to
                                                                             * maintain the constant BS. The previous value of BlockSize_u8 is
                                                                             * unchanged and hence nothing is required to be done here*/
                                                                        }
                                                                        else
                                                                        {
                                                                            /* BS need not be kept constant, or, the Constant value of BS is yet to
                                                                             * be fixed. Calculate BS based on available buffer */
                                                                            if ( BS_u > CANTP_MAXBLOCKSIZE )
                                                                            {
                                                                                BS_u = CANTP_MAXBLOCKSIZE;
                                                                            }
                                                                            ChanRamData_ps->BlockSize_u8 = (uint8) BS_u;
                                                                        }

                                                                        ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->BlockSize_u8;
                                                                    }
                                                                }

                                                                CanTp_SendFC(ChanRamData_ps, 0);

                                                            }

                                                            if(ErrorId != 0xFF)
                                                            {
                                                                CANTP_DET_ERROR( CANTP_RXINDICATION, ErrorId )
                                                            }

                                                        }
                                                    }

#endif /* CANTP_TRANSMIT_FROMRXIND != CANTP_OFF */
                                                }
                                            }
                                            else
                                            {
                                                /*For all other return values, terminate the reception. No FC needs to be sent*/
                                                ChanRamData_ps->TpState_e = CANTP_IDLE;
                                                PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );

                                                CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_RXBUFFER_COPYFAIL )
                                            }

                                        }
                                        else
                                        {
                                            /* Set the error flag of that channel */
                                            ChanRamData_ps->Error_u8 = CANTP_SN_ERROR;
                                        }
                                    }
                                    else
                                    {
                                        /* DLC is incorrect */
#if ( ( CANTP_STRICTDLCCHECK != FALSE ) && ( CANTP_UNEXP_PDU_HANDLING == CANTP_TERMINATETRANSFER ))
                                        /* Set the ERROR flag so that it may be handled in the CanTp Main Function*/
                                        ChanRamData_ps->Error_u8 = CANTP_UNEXP_PDU;
#endif
                                        CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_DLC )
                                    }
                            }

                        }
                        else
                        {

#if ( CANTP_UNEXP_PDU_HANDLING == CANTP_TERMINATETRANSFER )
                            if( ( ChanRamData_ps->TpState_e == CANTP_RECEPTION ) &&
                                    ( RxPdu2Conn_pcs->RxConnIdx_u8 == ChanRamData_ps->ActConn_u8 ) &&
                                    ( ChanRamData_ps->NewRxPdu_b == FALSE )
                            )
                            {
                                /* Either the channel is in reception but not expecting a CF,OR the received CF is not for
   							   the active connection in the channel,OR a new FF/SF frame has already arrived and the
							   current reception will be aborted in next main function cycle*/
                                /* Set the ERROR flag so that it may be handled in the CanTp Main Function*/
                                ChanRamData_ps->Error_u8 = CANTP_UNEXP_PDU;
                            }

#endif
                            /* Condition Not Correct to receive this CF */
                            CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_UNEXP_PDU )
                        }
                        SchM_Exit_CanTp_LockforSingleCore();
                        SchM_Exit_CanTp_LockforMultiCore();

                    }
                    else if ( PciHN_u == CANTP_FF_HIGHNIBBLE )
                    {
                        /* Received Frame is a FF frame */

                        /* Calculate length present in FF and Total Length of this transfer requested */
                        TotLen_u = ((PciLN_u<<8u) + *(RxBuf_pu8));
                        /* Set the FC status to undefined*/
                        ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;

                        PciOffset = CanTp_GetPciOffset(ConnConf_pcs);
						DataOffset = PciOffset + 2u;
     					RxDl = (uint8)CanTpRxPduPtr->SduLength;

						if (ConnConf_pcs->CommTyp_e == CANTP_FUNCTIONAL)
						{
                            DLC_u = CANTP_DLCERROR;
						}
					    else if (!CanTp_IsCanFdSupported())
						{
							if (RxDl != 8)
							{
	    						DLC_u = CANTP_DLCERROR;
     						}
                            else if ( TotLen_u < (8u - PciOffset))
                            {
                                DLC_u = CANTP_DLCERROR;
                            }
							else
							{
							}
						}
						else
						{
							if (RxDl < 8)
							{
	    						DLC_u = CANTP_DLCERROR;
     						}
							else if (TotLen_u == 0u)
							{
							    Len = (*(CanTpRxPduPtr->SduDataPtr + PciOffset + 2u) * 0x1000000u) +
			                          (*(CanTpRxPduPtr->SduDataPtr + PciOffset + 3u) *   0x10000u) +
			                          (*(CanTpRxPduPtr->SduDataPtr + PciOffset + 4u) *     0x100u) +
			                          (*(CanTpRxPduPtr->SduDataPtr + PciOffset + 5u));
								if (Len > CANTP_CANFD_MAXPAYLOAD)
								{
                                     DLC_u = CANTP_DLCERROR;
								}
								else if (Len <= 0x0FFFu)
								{
	                                 DLC_u = CANTP_DLCERROR;
								}
								else
								{
									 TotLen_u = Len;
									 DataOffset = DataOffset + 4u;
								}
							}
							else
							{
							}
							Len = RxDl - PciOffset;
							if (RxDl > 8)
							{
								Len = Len - 1u;
							}
							if (TotLen_u < Len)
							{
	    						DLC_u = CANTP_DLCERROR;
							}
						}


                        /* Accept DLC greater than or equal to minimum required length  */
                        if ( RxDl >= DLC_u )
                        {
     						CopyLen_u = RxDl - DataOffset;
	    					RxBuf_pu8 = CanTpRxPduPtr->SduDataPtr + DataOffset;
                            /* If a Transmit Request and the Reception of an FF come at the same time, it could lead to corruption
                             * of the CanTp ChanRam Data Variables.
                             * In order to avoid this, interrupt locks are necessary here
                             * To avoid including the interrupt lock for the complete code, CanTp is changed to an intermediate state
                             * initially and finally changed to the correct state for processing in the main function*/

                            SchM_Enter_CanTp_LockforSingleCore();
                            SchM_Enter_CanTp_LockforMultiCore();
                            /* To process a SF, the channel state should be CANTP_IDLE */
                            if ( ChanRamData_ps->TpState_e == CANTP_IDLE )
                            {
                                ChanRamData_ps->IntTpState_e = CANTP_RX_PROCESSINRXIND;
                                ChanRamData_ps->TpState_e = CANTP_RECEPTION;
                            }
                            SchM_Exit_CanTp_LockforMultiCore();
                            SchM_Exit_CanTp_LockforSingleCore();


                            /* To process a FF, the channel state should be in:
                            1. CANTP_IDLE state with no new Rx Indication
                            2. CANTP_IDLE state with new Rx Indication on the same connection as that of the already
                            received request
                            3. CANTP_RECEPTION with the new Rx Indication on the same connection which is already under
                            processing */

                            if (( ChanRamData_ps->TpState_e == CANTP_RECEPTION ) && ( ChanRamData_ps->IntTpState_e == CANTP_RX_PROCESSINRXIND ))
                            {
                                ChanRamData_ps->NewRxPdu_b = FALSE;
                                ChanRamData_ps->BlockSize_u8 = 0x00;
                                ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
                                ChanRamData_ps->ctNoOfFcWT_u8 = 0;
                                ChanRamData_ps->ActConn_u8 = RxPdu2Conn_pcs->RxConnIdx_u8;
								CanTp_SetRxDl(ChanRamData_ps, RxDl);
                                ChanRamData_ps->ReqTrnLen_u16 = (uint16)TotLen_u;
                                /* Locks are added here to avoid the premetion or parallel execution of RxIndication , main function or txconfirmaion which can
                                 * update the timer values*/
								SchM_Enter_CanTp_LockforMultiCore();
								SchM_Enter_CanTp_LockforSingleCore();
#if ( CANTP_OSTIMER_USE != FALSE )
								CanTp_FRT_u32 = FRT_u32;
								CanTp_PrevTick_u32 = CurrTick_u32;
#endif
								ChanRamData_ps->TimerStrt_u32 = FRT_u32;
								SchM_Exit_CanTp_LockforMultiCore();
								SchM_Exit_CanTp_LockforSingleCore();
                                ChanRamData_ps->ApplBufAvail_b = FALSE;

                                /*Copy the data ptr and actual length into Ram Data PduInfo structure*/
                                ChanRamData_ps->PduInfo_s.SduDataPtr = RxBuf_pu8;
                                ChanRamData_ps->PduInfo_s.SduLength = (PduLengthType)CopyLen_u;

                                /*Request Application to copy the data from the CF*/
                                RetValue = PduR_CanTpStartOfReception ( ConnConf_pcs->NSduId ,
                                        &ChanRamData_ps->PduInfo_s,
                                        (PduLengthType)TotLen_u ,
                                        &ChanRamData_ps->ApplRemBufLen
                                );

                                if ( RetValue == BUFREQ_OK )
                                {
                                    ChanRamData_ps->ApplBufAvail_b = TRUE;
#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
                                    /* Application has accepted to start the message reception*/
                                    /* Check if complete buffer has been provided by the application.
                                     * Part buffer is only allowed if FC is enabled for this connection*/
                                    if ( ( ChanRamData_ps->ApplRemBufLen >= TotLen_u ) ||
                                            ( ( ChanRamData_ps->ApplRemBufLen >= CopyLen_u ) &&
                                                    ( ConnConf_pcs->FCSupported_b != FALSE )
                                            )
                                    )
#else
                                        /*Application has accepted to start the message reception*/
                                        if ( ChanRamData_ps->ApplRemBufLen >= CopyLen_u )
#endif
                                        {

                                            /*Request Application to copy the data from the SF*/
                                            RetValue = PduR_CanTpCopyRxData( ConnConf_pcs->NSduId ,
                                                    &ChanRamData_ps->PduInfo_s ,
                                                    &ApplLen_u
                                            );
                                            /* The OUT parameter is ignored as Appl has already provided buffer in the call to
                                             * PduR_CanTpStartOfReception above */
                                            if ( RetValue == BUFREQ_OK )
                                            {
#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
                                                /* Check if FC is supported on this connection */
                                                if ( ConnConf_pcs->FCSupported_b != FALSE )
                                                {
                                                    /* Copying of data is complete. Calculate BS STMin
                                                     * and send FC_CTS from main function */
                                                    ChanRamData_ps->FlowStatus_e = CANTP_FC_CTS;
                                                }
                                                else
                                                {
                                                    /* No FC supported on this connection. Prepare to receive next CF */
                                                    /* Update the remaining buffer length since FF is already copied into it */
                                                    ChanRamData_ps->ApplRemBufLen = (ChanRamData_ps->ApplRemBufLen - (PduLengthType)CopyLen_u);
                                                    /* Next Sequence number = 1*/
                                                    ChanRamData_ps->CurSeqNum_u8 = 1;
                                                    /* Calculate the total no. of CF which needs to be handled for this reception */
                                                    /* This value would be rounded off to the lower decimal if there is any remainder */
                                                    ChanRamData_ps->ToTNoOfCF_u16 = CanTp_GetNoOfCF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetRxDl(ChanRamData_ps));
                                                    /* Complete buffer provided. All remaining CFs can be received */
                                                    ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->ToTNoOfCF_u16;
                                                    /* Receive further CFs */
                                                    ChanRamData_ps->IntTpState_e = CANTP_RX_PCF;
                                                }
#else
                                                /* Copying of data is complete. Calculate BS STMin
                                                 * and send FC_CTS from main function */
                                                ChanRamData_ps->FlowStatus_e = CANTP_FC_CTS;
#endif
                                            }
                                            else
                                            {
                                                /* End the Segmented Reception */
                                                PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                ChanRamData_ps->TpState_e = CANTP_IDLE;
                                                ErrorId = CANTP_E_RXBUFFER_COPYFAIL;

                                            }
                                        }
#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
                                        else if ( ConnConf_pcs->FCSupported_b == FALSE )
                                        {
                                            /* FC not supported in this connection and complete buffer not provided */
                                            /* End the Segmented Reception */
                                            PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                            ChanRamData_ps->TpState_e = CANTP_IDLE;
                                            ErrorId = CANTP_E_INSUFFICIENT_RX_BUFFER;
                                        }
#endif
                                        else
                                        {
                                            /* Application cannot process the request presently. Retry in the main function*/
                                            /* Accept the new reception for processing in Main Function process */


                                            /* Copy payload data of SF, FF or CF into Target Buffer which is provided by CanTp */
                                            (void)CANTP_MEMCOPY(ChanRamData_ps->RxBuffer_a, RxBuf_pu8,CopyLen_u);



                                            /* Retry is attempted in the next main function cycle.*/
                                            if ( TimingsConf_pcs->BsBrTo_u32 != 0x00u )
                                            {
                                                /* CanTp can retry for the buffer until N_Br Timer expires*/
                                                /* FlowStatus_e remains as CANTP_FC_U*/
                                            }
                                            else
                                            {
                                                /* The FC_WT frame has to be sent without retrying for the buffer again*/
                                                ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
                                            }
                                        }
                                }
#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
                                else if ( ConnConf_pcs->FCSupported_b == FALSE )
                                {
                                    /* FC not supported in this connection and buffer not provided */
                                    /* End the Segmented Reception */
                                    PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                    ChanRamData_ps->TpState_e = CANTP_IDLE;
                                    ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
                                }
#endif
                                else if (RetValue == BUFREQ_E_BUSY)
                                {
                                    /* Application cannot process the request presently. Retry in the main function*/
                                    /* Accept the new reception for processing in Main Function process */


                                    /* Copy payload data of SF, FF or CF into Target Buffer which is provided by CanTp */
                                    (void)CANTP_MEMCOPY(ChanRamData_ps->RxBuffer_a, RxBuf_pu8,CopyLen_u);


                                    /* Retry is attempted in the next main function cycle.*/
                                    if ( TimingsConf_pcs->BsBrTo_u32 != 0x00u )
                                    {
                                        /* CanTp can retry for the buffer until N_Br Timer expires*/
                                        /* FlowStatus_e remains as CANTP_FC_U*/
                                    }
                                    else
                                    {
                                        /* The FC_WT frame has to be sent without retrying for the buffer again*/
                                        ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
                                    }
                                }
                                else if (RetValue == BUFREQ_E_OVFL)
                                {
                                    /* Set the FC status to OVFLW. The FC will be sent from the main function*/
                                    ChanRamData_ps->FlowStatus_e = CANTP_FC_OVFLW;
                                }
                                else
                                {
                                    /* Appl has returned BUFREQ_E_NOT_OK. Abort the reception.*/
                                    PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                    ChanRamData_ps->TpState_e = CANTP_IDLE;
                                    ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
                                }

#if (CANTP_TRANSMIT_FROMRXIND != CANTP_OFF)

#if (CANTP_CHANGEPARAMETERREQUEST != STD_OFF)
                                STMin_u = CanTp_STmin_au8[(ChanRamData_ps->ActConn_u8 - CANTP_TXCONN_NUM)];
#else
                                STMin_u = RxConnConf_pcs->STmin_u8;
#endif
                                if(STMin_u == 0u)
                                {
                                    if ( ChanRamData_ps->FlowStatus_e != CANTP_FC_UNDEFINED )
                                    {
                                        /* Initialize the structure for segmented transfer */
                                        if (ChanRamData_ps->FlowStatus_e == CANTP_FC_CTS)
                                        {
                                            CopyLen_u = PayloadSF_u - 1u;

                                            /* Update the remaining buffer length since FF is already copied into it */
                                            ChanRamData_ps->ApplRemBufLen = (ChanRamData_ps->ApplRemBufLen - (PduLengthType)CopyLen_u);

                                            /* Next Sequence number = 1*/
                                            ChanRamData_ps->CurSeqNum_u8 = 1;
                                            /* Calculate the total no. of CF which needs to be handled for this reception */
                                            /* This value would be rounded off to the lower decimal if there is any remainder */
                                            ChanRamData_ps->ToTNoOfCF_u16 = (uint16)( ChanRamData_ps->ReqTrnLen_u16 / PayloadSF_u );
                                            /* If Change parameter request is Enabled, the BSMax_u value is taken from the CanTp_BS array ,
                                             * else the BS value is taken from the constant configuration structure */
#if (CANTP_CHANGEPARAMETERREQUEST != STD_OFF)
                                            BSMax_u = CanTp_BS_au8[(ChanRamData_ps->ActConn_u8 - CANTP_TXCONN_NUM)];
#else
                                            BSMax_u = RxConnConf_pcs->BSmax_u8;
#endif
                                            /* Calculate Block Size based on Appl Buffer Length and Pdu length in the group */
                                            if ( ChanRamData_ps->ApplRemBufLen >= ( ChanRamData_ps->ReqTrnLen_u16 - CopyLen_u) )
                                            {
                                                /* Complete Buffer provided to receive, send Block Size is maximum */
                                                BS_u = 0;
                                                CFsOfAppl_u = ChanRamData_ps->ToTNoOfCF_u16;

                                                ChanRamData_ps->BlockSize_u8 = (uint8)BSMax_u;
                                                if ( ( BSMax_u != 0u ) &&
                                                        ( ChanRamData_ps->ToTNoOfCF_u16 > BSMax_u ) )
                                                {
                                                    ChanRamData_ps->WtForFc_u16 = (uint8)BSMax_u;
                                                }
                                                else
                                                {
                                                    ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->ToTNoOfCF_u16;
                                                }
                                            }
                                            else
                                            {
                                                /* Total CF which can received in Appl buffer would be BS */
                                                BS_u = (uint16_least)( ( ChanRamData_ps->ApplRemBufLen ) /
                                                        PayloadSF_u );
                                                CFsOfAppl_u = (uint16) BS_u;

                                                if ( ( BSMax_u != 0u) &&
                                                        ( BS_u > BSMax_u) )
                                                {
                                                    BS_u = BSMax_u;
                                                }
                                                else
                                                {
                                                    if ( BS_u > CANTP_MAXBLOCKSIZE )
                                                    {
                                                        BS_u = CANTP_MAXBLOCKSIZE;
                                                    }
                                                }

                                                ChanRamData_ps->WtForFc_u16 = (uint16) BS_u;
                                                ChanRamData_ps->BlockSize_u8 = (uint8) BS_u;
                                            }

                                            ChanRamData_ps->CurTrnLen_u16 = (uint16) CopyLen_u;

                                            if ( CFsOfAppl_u != 0u )
                                            {

                                                /* Nothing to do here. The FC will be transmitted */
                                            }
                                            else
                                            {
                                                ChanRamData_ps->ApplBufAvail_b = FALSE;
                                                ChanRamData_ps->WtForFc_u16 = 0;
                                                if ( TimingsConf_pcs->BsBrTo_u32 == 0u )
                                                {
                                                    /* Send FC_WT only if the Br Timer has timed out*/
                                                    if ( ChanRamData_ps->ctNoOfFcWT_u8 != RxConnConf_pcs->MaxFCWT_u8 )
                                                    {
                                                        ChanRamData_ps->ctNoOfFcWT_u8++;
                                                        ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
                                                        ChanRamData_ps->ToTNoOfCF_u16 = 0;
                                                    }
                                                    else
                                                    {
                                                        /* Max. no of FC WT which can be sent has already been sent */
                                                        ChanRamData_ps->TpState_e = CANTP_IDLE;
                                                        /*reset the Flow Status so that no FC is sent at the end of this state.*/
                                                        ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;
                                                        /* Provide negative Rx Indication to Appl. */
                                                        PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_WFT_OVRN );
                                                        ErrorId = CANTP_E_WFT_OVRN;
                                                    }
                                                }
                                                else
                                                {
                                                    /*flow control can't be sent from rxindication as there is no sufficient buffer left to
                                                     * receive the next consecutive frames*/
                                                    /* reset the flag indicating Flow Status. FC need not be sent now*/
                                                    ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;
                                                    /* Change the state since buffer FF is already copied.
                                                     * Buffer is requested from CANTP_RX_PCF state */
                                                    ChanRamData_ps->IntTpState_e = CANTP_RX_PCF;
                                                }
                                            }

                                        }
                                        else if (ChanRamData_ps->FlowStatus_e == CANTP_FC_WT)
                                        {
                                            if ( TimingsConf_pcs->BsBrTo_u32 == 0u )
                                            {
                                                /* Send FC_WT only if the Br Timer has timed out*/
                                                if ( ChanRamData_ps->ctNoOfFcWT_u8 != RxConnConf_pcs->MaxFCWT_u8 )
                                                {
                                                    ChanRamData_ps->ctNoOfFcWT_u8++;
                                                    ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
                                                    ChanRamData_ps->ToTNoOfCF_u16 = 0;
                                                }
                                                else
                                                {
                                                    /* Max. no of FC WT which can be sent has already been sent */
                                                    ChanRamData_ps->TpState_e = CANTP_IDLE;
                                                    /* reset the FlowStatus so that no FC is sent at the end of this state*/
                                                    ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;
                                                    /* Provide negative Rx Indication to Appl. */
                                                    PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_WFT_OVRN );
                                                    ErrorId = CANTP_E_WFT_OVRN;
                                                }
                                            }
                                            else
                                            {
                                                /*As the retry time for buffer is not zero, cantp retries for buffer and sends the flow control from the
                                                 * next main function cycle*/
                                                /* reset the flag indicating Flow Status. FC need not be sent now*/
                                                ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;
                                            }
                                        }
                                        else if (ChanRamData_ps->FlowStatus_e == CANTP_FC_OVFLW)
                                        {
                                            /* Nothing to do here. Send FC_OVFLW to the transmitter*/
                                        }
                                        else
                                        {
                                            /* Nothing to do here. No FC needs to be sent*/
                                        }

                                        if(ChanRamData_ps->FlowStatus_e != CANTP_FC_UNDEFINED)
                                        {
                                            CanTp_SendFC(ChanRamData_ps, 0);
                                        }

                                    }
                                }
#endif /* CANTP_TRANSMIT_FROMRXIND != CANTP_OFF */

                                /* Locks are added here to avoid the premetion or parallel execution of RxIndication , main function which can
                                 * update the states*/
                                SchM_Enter_CanTp_LockforSingleCore();
                                SchM_Enter_CanTp_LockforMultiCore();
                                /* Change the state to a state that can be handled in the main function */
                                if ( ( ChanRamData_ps->IntTpState_e == CANTP_RX_PROCESSINRXIND ) && ( ChanRamData_ps->TpState_e == CANTP_RECEPTION ))
                                {
                                    ChanRamData_ps->IntTpState_e = CANTP_RX_REQUESTRECEIVED;
                                }
                                else
                                {
                                    /* nothing to do */
                                }
                                SchM_Exit_CanTp_LockforMultiCore();
                                SchM_Exit_CanTp_LockforSingleCore();
                            }

                            else
                            {
                                /* The lines of code below modify the RequestTrnLength, and the data in CanTp Internal Rx Buffer.
                                 * If these lines of code interrupt the handling of the state CANTP_RX_REQUESTRECEIVED, the data
                                 * being used in the main function may be corrupted. Hence, an interrupt lock is necessary here */
                                SchM_Enter_CanTp_LockforSingleCore();
                                SchM_Enter_CanTp_LockforMultiCore();

                                if (
                                        ( ChanRamData_ps->TpState_e == CANTP_RECEPTION ) &&
                                        ( ChanRamData_ps->ActConn_u8 == RxPdu2Conn_pcs->RxConnIdx_u8 )
                                )
                                {

                                    /* Moving to this state enables the function to ignore any txconfirmation on the current connection, which might reset the state to IDLE.
                                     * The state is reset to REQUESTRECEIVED in the main function */

                                    ChanRamData_ps->IntTpState_e = CANTP_RX_PROCESSINRXIND;

                                    /* Set this flag to handle this request from the CanTp_MainFunction process
								   in the state CANTP_RECEPTION */
                                    ChanRamData_ps->NewRxPdu_b = TRUE;
                                    /*Reset the error flag for unexpected frame indication*/
                                    ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;

                                    ChanRamData_ps->ApplBufAvail_b = FALSE;

                                    ChanRamData_ps->ReqTrnLen_u16 = (uint16)TotLen_u;
                                    /* Update the time value to indicate the start of reception */

#if ( CANTP_OSTIMER_USE != FALSE )
									CanTp_FRT_u32 = FRT_u32;
									CanTp_PrevTick_u32 = CurrTick_u32;
#endif
									ChanRamData_ps->TimerStrt_u32 = FRT_u32;

                                    /* Copy payload data of FF into Target Buffer which is provided by CanTp */
									(void)CANTP_MEMCOPY(ChanRamData_ps->RxBuffer_a, RxBuf_pu8,CopyLen_u);


                                }
                                else
                                {
                                    /* Nothing to do here. */
                                }
                                SchM_Exit_CanTp_LockforMultiCore();
                                SchM_Exit_CanTp_LockforSingleCore();
                            }


                            if( ErrorId != 0xFF )
                            {
                                CANTP_DET_ERROR( CANTP_RXINDICATION, ErrorId )
                            }

                        }
                        else
                        {
                            /*This part of the code is reached if a FF arrives with DLC != 0x08. The FF is accepted only if DLC == 0x08.
					      Hence Segmented message reception is not started.*/
                            CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_DLC )
                        }
                    }
                    else
                    {
                        /* Received Frame is a SF frame */

                        /* Retrieve Total Length which has been received in this Single Frame */
                        PciOffset = CanTp_GetPciOffset(ConnConf_pcs);
						DataOffset = PciOffset + 1u;
						RxDl = (uint8)CanTpRxPduPtr->SduLength;
                        TotLen_u = PciLN_u;

                        /* Check for valid length in length field */
						if (RxDl <= 8)
						{
						    if ( ( TotLen_u == 0u ) || ( TotLen_u > (8u - DataOffset) ) )
							{
								DLC_u = CANTP_DLCERROR;
							}
							else if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGON )
	                        {
	                            DLC_u = DataOffset + (uint8_least)TotLen_u;
	                        }
							else
							{
							}
						}
						else if (CanTp_IsCanFdSupported())
						{
					        DataOffset = PciOffset + 2u;
					        TotLen_u = *(CanTpRxPduPtr->SduDataPtr + PciOffset + 1);
					        if (PciLN_u != 0u )
					        {
					            DLC_u = CANTP_DLCERROR;
					        }
					        else if ( (TotLen_u <= (7u - PciOffset)) ||
					                  (TotLen_u >  (RxDl - PciOffset - 2u)))
					        {
					            DLC_u = CANTP_DLCERROR;
					        }
							else
							{
								DLC_u = CanTp_GetCanDl(PciOffset + 2u + TotLen_u);
							}
					    }
					    else
                        {
                            DLC_u = CANTP_DLCERROR;
                        }
						RxBuf_pu8 = CanTpRxPduPtr->SduDataPtr + DataOffset;


#if ( CANTP_STRICTDLCCHECK != FALSE )
                        /* Accept DLC exactly equal to data length in received frame  */
                        if ( CanTpRxPduPtr->SduLength == DLC_u )
#else
                            /* Accept DLC greater than or equal to minimum required length  */
                            if ( CanTpRxPduPtr->SduLength >= DLC_u )
#endif

                            {

                                /* Locks are added here to avoid the premetion or parallel execution of RxIndication and transmit function which can
                                 * overwrite the internal state values*/
                                SchM_Enter_CanTp_LockforSingleCore();
                                SchM_Enter_CanTp_LockforMultiCore();
                                /* To process a SF, the channel state should be CANTP_IDLE */
                                if ( ChanRamData_ps->TpState_e == CANTP_IDLE )
                                {
                                    ChanRamData_ps->IntTpState_e = CANTP_RX_PROCESSINRXIND;
                                    ChanRamData_ps->TpState_e = CANTP_RECEPTION;
                                }
                                SchM_Exit_CanTp_LockforMultiCore();
                                SchM_Exit_CanTp_LockforSingleCore();


                                if (( ChanRamData_ps->TpState_e == CANTP_RECEPTION ) && ( ChanRamData_ps->IntTpState_e == CANTP_RX_PROCESSINRXIND ))
                                {
                                    /*Copy the data ptr and actual length into Ram Data PduInfo structure*/
                                    ChanRamData_ps->PduInfo_s.SduDataPtr = RxBuf_pu8;
                                    ChanRamData_ps->PduInfo_s.SduLength = (PduLengthType)TotLen_u;
                                    ChanRamData_ps->ApplBufAvail_b = FALSE;
                                    ChanRamData_ps->NewRxPdu_b = FALSE;
                                    /*Request Application to copy the data from the CF*/
                                    RetValue = PduR_CanTpStartOfReception (  ConnConf_pcs->NSduId ,
                                            &ChanRamData_ps->PduInfo_s,
                                            ChanRamData_ps->PduInfo_s.SduLength ,
                                            &ChanRamData_ps->ApplRemBufLen
                                    );

                                    if ( RetValue == BUFREQ_OK )
                                    {
                                        ChanRamData_ps->ApplBufAvail_b = TRUE;
                                        /* Check if Appl has provided buffer which required to copy all payload of Rx SF */
                                        if ( ChanRamData_ps->ApplRemBufLen >= TotLen_u )
                                        {
                                            /*Request Application to copy the data from the SF*/
                                            RetValue = PduR_CanTpCopyRxData( ConnConf_pcs->NSduId ,
                                                    &ChanRamData_ps->PduInfo_s ,
                                                    &ApplLen_u
                                            );
                                            if (RetValue == BUFREQ_OK)
                                            {

                                                /* Provide positive Rx Indication to Appl. */
                                                PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_OK );
                                            }
                                            else
                                            {
                                                /* Provide negative Rx Indication to Appl. as Appl has not copied the data to its buffer */
                                                PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                ErrorId = CANTP_E_RXBUFFER_COPYFAIL;
                                            }
                                            /* The OUT parameter is ignored as Appl has already provided buffer in the call to
                                             * PduR_CanTpStartOfReception above */
                                            ChanRamData_ps->TpState_e = CANTP_IDLE;
                                        }

                                        else
                                        {
                                            if ( TimingsConf_pcs->BsBrTo_u32 != 0x00u )
                                            {
                                                /* Application has not provided enough buffer to receive the SF. More buffer is requested in the main function*/
                                                ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;
                                                ChanRamData_ps->ActConn_u8 = RxPdu2Conn_pcs->RxConnIdx_u8;
                                                ChanRamData_ps->ReqTrnLen_u16 = (uint16)TotLen_u;
                                                /* Locks are added here to avoid the premetion or parallel execution of RxIndication , main function or txconfirmaion which can
                                                 * update the timer values*/
												SchM_Enter_CanTp_LockforMultiCore();
												SchM_Enter_CanTp_LockforSingleCore();
#if ( CANTP_OSTIMER_USE != FALSE )
												CanTp_FRT_u32 = FRT_u32;
												CanTp_PrevTick_u32 = CurrTick_u32;
#endif
												ChanRamData_ps->TimerStrt_u32 = FRT_u32;
												SchM_Exit_CanTp_LockforMultiCore();
												SchM_Exit_CanTp_LockforSingleCore();
                                                ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
                                                ChanRamData_ps->ctNoOfFcWT_u8 = 0;

                                                /* Copy payload data of SF, FF or CF into Target Buffer which is provided by CanTp */
                                                (void)CANTP_MEMCOPY(ChanRamData_ps->RxBuffer_a, RxBuf_pu8,TotLen_u);

                                            }
                                            else
                                            {
                                                /* Provide negative Rx Indication to Appl. */
                                                PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                /* No retry is attempted for a buffer*/
                                                ChanRamData_ps->TpState_e = CANTP_IDLE;
                                                ErrorId = CANTP_E_INSUFFICIENT_RX_BUFFER;
                                            }
                                        }
                                    }
                                    else if ( RetValue == BUFREQ_E_BUSY )
                                    {

                                        if ( TimingsConf_pcs->BsBrTo_u32 != 0x00u )
                                        {
                                            /* Application has accepted to receive this SF, but as it is currently BUSY it has
										not provided any buffer, move the state to RECEPTION and request again for buffer
										from the main process */

                                            ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;
                                            ChanRamData_ps->ActConn_u8 = RxPdu2Conn_pcs->RxConnIdx_u8;
                                            ChanRamData_ps->ReqTrnLen_u16 = (uint16)TotLen_u;
                                            /* Locks are added here to avoid the premetion or parallel execution of RxIndication , main function or txconfirmaion which can
                                             * update the timer values*/
											SchM_Enter_CanTp_LockforMultiCore();
											SchM_Enter_CanTp_LockforSingleCore();
#if ( CANTP_OSTIMER_USE != FALSE )
											CanTp_FRT_u32 = FRT_u32;
											CanTp_PrevTick_u32 = CurrTick_u32;
#endif
											ChanRamData_ps->TimerStrt_u32 = FRT_u32;
											SchM_Exit_CanTp_LockforMultiCore();
											SchM_Exit_CanTp_LockforSingleCore();
                                            ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
                                            ChanRamData_ps->ctNoOfFcWT_u8 = 0;

                                            /* Copy payload data of SF, FF or CF into Target Buffer which is provided by CanTp */
                                            (void)CANTP_MEMCOPY(ChanRamData_ps->RxBuffer_a, RxBuf_pu8,TotLen_u);

                                        }
                                        else
                                        {
                                            /* Provide negative Rx Indication to Appl. */
                                            PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                            /* No retry is attempted for a buffer*/
                                            ChanRamData_ps->TpState_e = CANTP_IDLE;
                                            ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
                                        }
                                    }
                                    else
                                    {
                                        /* Appl has returned BUFREQ_E_NOT_OK or BUFREQ_E_OVFL. Abort the reception.*/
                                        PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                        ChanRamData_ps->TpState_e = CANTP_IDLE;
                                        ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
                                    }

                                    /* If no error has occured then the State remains in CANTP_RECEPTION , in that case the Timer values and State changes are performed to avoid parallel execution in the main function in
                                     * multi core architecture */
                                    SchM_Enter_CanTp_LockforSingleCore();
                                    SchM_Enter_CanTp_LockforMultiCore();
                                    if ( ( ChanRamData_ps->IntTpState_e == CANTP_RX_PROCESSINRXIND ) && ( ChanRamData_ps->TpState_e == CANTP_RECEPTION ))
                                    {
                                        /* Change the state to be handled in the main function */
                                        ChanRamData_ps->IntTpState_e = CANTP_RX_REQUESTRECEIVED;
                                        ChanRamData_ps->TpState_e = CANTP_RECEPTION;

                                    }
                                    SchM_Exit_CanTp_LockforMultiCore();
                                    SchM_Exit_CanTp_LockforSingleCore();


                                }

                                else
                                {

                                    /* The lines of code below modify the RequestTrnLength, and the data in CanTp Internal Rx Buffer.
                                     * If these lines of code interrupt the handling of the state CANTP_RX_REQUESTRECEIVED, the data
                                     * being used in the main function may be corrupted. Hence, an interrupt lock is necessary here */

                                    SchM_Enter_CanTp_LockforSingleCore();
                                    SchM_Enter_CanTp_LockforMultiCore();

                                    if ( ( ChanRamData_ps->TpState_e == CANTP_RECEPTION ) &&
                                            ( ChanRamData_ps->ActConn_u8 == RxPdu2Conn_pcs->RxConnIdx_u8 ) )
                                    {
                                        /* Moving to this state enables the function to ignore any txconfirmation on the current connection, which might reset the state to IDLE.
                                         * The state is reset to REQUESTRECEIVED in the main function */

                                        ChanRamData_ps->IntTpState_e = CANTP_RX_PROCESSINRXIND;

                                        /*Reset the error flag for unexpected frame indication*/
                                        ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;

                                        ChanRamData_ps->ApplBufAvail_b = FALSE;

                                        ChanRamData_ps->ReqTrnLen_u16 = (uint16)TotLen_u;

                                        /* Update the time value to indicate the start of reception */
#if ( CANTP_OSTIMER_USE != FALSE )
										CanTp_FRT_u32 = FRT_u32;
										CanTp_PrevTick_u32 = CurrTick_u32;
#endif
										ChanRamData_ps->TimerStrt_u32 = FRT_u32;

                                        /* Update the flag which shall be checked in Main Function process */
                                        ChanRamData_ps->NewRxPdu_b = TRUE;
                                        /* Copy payload data of SF, FF or CF into Target Buffer which is provided by CanTp */
                                        (void)CANTP_MEMCOPY(ChanRamData_ps->RxBuffer_a, RxBuf_pu8,TotLen_u);

                                    }
                                    else
                                    {
                                        /* The conditions for a SF frame is not right */
                                        ErrorId =  CANTP_E_CONDITIONSNOTCORRECT;
                                    }
                                    SchM_Exit_CanTp_LockforMultiCore();
                                    SchM_Exit_CanTp_LockforSingleCore();


                                }



                                if( ErrorId != 0xFF)
                                {
                                    CANTP_DET_ERROR( CANTP_RXINDICATION, ErrorId )
                                }

                            }
                            else
                            {
                                /*This part of the code is arrived at, if an SF is received but the DLC check for the received
   						  frame fails. Hence the new message reception is not started*/
                                CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_DLC )
                            }

                    }

                }
                else
                {
                    /* No Rx Connection mapped to this N-Pdu, PCI combination */
                    CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_NPDU_PCI )
                }

            }
            else
            {

#if ( CANTP_TXCONN_NUM > 0 )
                if ( PciHN_u == CANTP_FC_HIGHNIBBLE)
                {
                    /* Received Frame is a FC frame */
                    /* Check if there is a Tx Connection supported for this PDU + PCI combination received */
                    if ( RxPdu2Conn_pcs->TxConnIdx_u8 < CANTP_CONN_NUM )
                    {


                        /* Initialize that Connection and Channel */
                        ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + RxPdu2Conn_pcs->TxConnIdx_u8;
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
                        ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ( ConnConf_pcs->ChanIdx_u8 * 2 )
                                                                        				           + CANTP_TX_CHANNEL ;
#else
                        ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ConnConf_pcs->ChanIdx_u8;
#endif
                        /* Calculate DLC is padding is disabled */
                        if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGON )
                        {
                            DLC_u = CANTP_FC_PCISIZE  + CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8);
                        }

                        /* During the execution of the lines in this state, the CanTp_MainFunction may interrupt CanTp_RxIndication.
                         * If the flag ChanRamData_ps->Error_u8 was already set for a previous error, it would be processed in the main
                         * function and reset there. Also, the state would be changed to CANTP_IDLE in the main function.
                         * If no interrupt protection is provided here, PduR_CanTpTxConfirmation may be called from here even though the
                         * connection is actually aborted in the main function. Also, if no interrupt protection is provided here,
                         * there are chances that a timeout occurs in the CanTp_MainFunction and the code execution continues here
                         * in spite of the timeout*/

                        SchM_Enter_CanTp_LockforSingleCore();
                        SchM_Enter_CanTp_LockforMultiCore();
                        /* Expect FC Frame only in case of Transmission, in internal state CANTP_TX_WAITFORFC */
                        /* Also received conn. should be active conn.  */
                        if ( ( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION ) &&
                                ( ChanRamData_ps->IntTpState_e == CANTP_TX_WAITFORFC ) &&
                                ( RxPdu2Conn_pcs->TxConnIdx_u8 == ChanRamData_ps->ActConn_u8 )
                        )
                        {
#if ( CANTP_STRICTDLCCHECK != FALSE)
                            /*Accept DLC exactly equal to required length of FC Frame*/
                            if ( CanTpRxPduPtr->SduLength == DLC_u )
#else
                                /*Accept DLC greater than or equal to minimum length of FC Frame*/
                                if ( CanTpRxPduPtr->SduLength >= DLC_u )
#endif
                                {
#if (( CANTP_OSTIMER_USE != FALSE) && ( CANTP_STRICT_BSCRTIMEOUT_CHECK != FALSE ))
                                    /* initializes the timing parameter for the current connection */
                                    TimingsConf_pcs = CanTp_ConfigParam_pcs->TimingsConf_pcs + ConnConf_pcs->TimeOutIdx_u8;
                                    if ( ( FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
                                    {
                                        ChanRamData_ps->TpState_e = CANTP_IDLE;
                                        PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_TIMEOUT_BS );
                                        ErrorId = CANTP_E_TIMEOUT_BS;
                                    }
                                    else
                                    {
#else
                                        {
#endif
                                            /* Received FC while expecting for the same, reset Timer */

#if ( CANTP_OSTIMER_USE != FALSE )
											CanTp_FRT_u32 = FRT_u32;
											CanTp_PrevTick_u32 = CurrTick_u32;
#endif
											ChanRamData_ps->TimerStrt_u32 = FRT_u32;

                                            /* Check the Flow Status */
                                            if ( PciLN_u == (uint8_least)CANTP_FC_CTS )
                                            {
/* MR12 RULE 10.5 VIOLATION: Performing flowstatus type.- This is required to update the flow status in PCI information of flow control frame,so we have to cast unsigned type to enum type */
                                            ChanRamData_ps->FlowStatus_e = (CanTp_FlowStatusType)PciLN_u;
#if ( CANTP_FC_HANDLING == CANTP_FC_FIXED )
                                                if ( ChanRamData_ps->STmin_u32 == CANTP_INVALID_STMIN )
                                                {
                                                    /* First FC-CTS received set Block Size and STmin */
                                                    ChanRamData_ps->BlockSize_u8 = *(RxBuf_pu8);
                                                    RxBuf_pu8++;
                                                    /* Adapt the STmin received in the FC frame to local */
                                                    if ( *(RxBuf_pu8) <= 0x7F )
                                                    {
                                                        ChanRamData_ps->STmin_u32 = (uint32)(*(RxBuf_pu8) * 1000u);
                                                    }
                                                    else if ( ( *(RxBuf_pu8) < 0xF1 ) || ( *(RxBuf_pu8) > 0xF9 ) )
                                                    {
                                                        ChanRamData_ps->STmin_u32 = 127000;
                                                    }
                                                    else
                                                    {
                                                        ChanRamData_ps->STmin_u32 = ( ( *(RxBuf_pu8) & 0x0Fu ) * 100u );
                                                    }

#if ( CANTP_OSTIMER_USE == FALSE )
                                                    if ( ChanRamData_ps->STmin_u32 != 0u )
                                                    {
                                                        ChanRamData_ps->STmin_u32 += (uint32)( ConnConf_pcs->STminOffset_u8 * 1000u );
                                                    }
#endif
                                                }
                                                else
                                                {
                                                    /* BS and STmin is already retrieved from the first FC-CTS */
                                                    /* It is not required to use the received BS and STmin */
                                                }
#else
                                                /* First FC-CTS received set Block Size and STmin */
                                                ChanRamData_ps->BlockSize_u8 = *(RxBuf_pu8);
                                                RxBuf_pu8++;
                                                /* Adapt the STmin received in the FC frame to local */
                                                if ( *(RxBuf_pu8) <= 0x7Fu )
                                                {
                                                    ChanRamData_ps->STmin_u32 = (uint32)(*(RxBuf_pu8) * 1000u);
                                                }
                                                else if ( ( *(RxBuf_pu8) < 0xF1 ) || ( *(RxBuf_pu8) > 0xF9 ) )
                                                {
                                                    ChanRamData_ps->STmin_u32 = 127000;
                                                }
                                                else
                                                {
                                                    ChanRamData_ps->STmin_u32 = ( ( *(RxBuf_pu8) & 0x0Fu ) * 100u );
                                                }

#if ( CANTP_OSTIMER_USE == FALSE )
                                                if ( ChanRamData_ps->STmin_u32 != 0u )
                                                {
                                                    ChanRamData_ps->STmin_u32 += (uint32)( ConnConf_pcs->STminOffset_u8 * 1000u );
                                                }
#endif

#endif
                                                /* Check the block size */
                                                if (
                                                        ( ChanRamData_ps->BlockSize_u8 == 0u ) ||
                                                        ( ChanRamData_ps->BlockSize_u8 > ChanRamData_ps->ToTNoOfCF_u16 )
                                                )
                                                {
                                                    /* If Block size is zero or equal to remaining CFs, then no more FCs */
                                                    ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->ToTNoOfCF_u16;
                                                }
                                                else
                                                {
                                                    /* Wait for FC until block size */
                                                    ChanRamData_ps->WtForFc_u16 = (uint16)ChanRamData_ps->BlockSize_u8;
                                                }

                                                /* The length of data filled in CF to be transmitted is reset to 0x00 */

                                                ChanRamData_ps->CFFilledLength = 0x00;
                                                /* Proceed to Send CF state fall through */
                                                ChanRamData_ps->IntTpState_e = CANTP_TX_SENDCF;
#if ( CANTP_TRANSMIT_FROMRXIND != CANTP_OFF)

                                                if(ChanRamData_ps->STmin_u32 == 0u)
                                                {
                                                    PayloadSF_u = CANTP_SF_MAXLEN - CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8);
                                                    /*  If the CF is not the last one then the length will be that of Single Frame else it will be depend on the total transmission length  */
                                                    if ( ChanRamData_ps->ToTNoOfCF_u16 != 1 )
                                                    {
                                                        CopyLen_u =  PayloadSF_u;
                                                    }

                                                    else
                                                    {
                                                        CopyLen_u = (uint8_least)(
                                                                (ChanRamData_ps->ReqTrnLen_u16 % PayloadSF_u ) + 1u
                                                        );
                                                    }
                                                    /* If the Appl Buffer is available then the data is send from RxIndication else from the main function */
                                                    if( ChanRamData_ps->ApplRemBufLen >= CopyLen_u )
                                                    {

                                                        ChanRamData_ps->PduInfo_s.SduLength =  (PduLengthType)CopyLen_u;
                                                        Buf_pu8 = ChanRamData_ps->TxBuffer_a;

                                                        if ( CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8) != CANTP_STANDARD )
                                                        {
                                                            *(Buf_pu8) = ConnConf_pcs->RxNSaTxNTa_u8;
                                                            Buf_pu8++;
                                                            (ChanRamData_ps->PduInfo_s.SduLength)++;
                                                        }

                                                        *(Buf_pu8) = ( CANTP_CF_HIGHNIBBLE | ChanRamData_ps->CurSeqNum_u8 );
                                                        Buf_pu8++;
                                                        (ChanRamData_ps->PduInfo_s.SduLength)++;

                                                        /* Padding is not set to CANTP_PADDINGOFF, call CANTP_MEMSET to set unused bytes with padding value  */
                                                        if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF )
                                                        {

                                                            (void)CANTP_MEMSET(                                                               \
                                                                    (ChanRamData_ps->TxBuffer_a + ChanRamData_ps->PduInfo_s.SduLength), \
                                                                    (sint32)ConnConf_pcs->PadValue_u8,                                  \
                                                                    (CANTP_MAXDLCLEN - ChanRamData_ps->PduInfo_s.SduLength)             \
                                                            );

                                                        }

                                                        ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORTXCONFIRM;
                                                        /* The transmit to canif flag is set, once the PCI information and PADDING information are added to the Buf_pu8,
                                                         * the transmission of the data to canif happens after the interrupt lock */
                                                        TxToCanIf_b = TRUE;
                                                    }
                                                }
                                                else
                                                {
                                                    /* The First CF will be sent from the CanTp_Mainfunction */
                                                }
#endif
                                            }
                                            else if ( PciLN_u == (uint8_least)CANTP_FC_WT )
                                            {
                                                /* Nothing to do here, timer has already reloaded */
                                            }
                                            else if ( PciLN_u == (uint8_least)CANTP_FC_OVFLW )
                                            {
                                                ChanRamData_ps->TpState_e = CANTP_IDLE;
#if ( CANTP_TC == STD_ON )

                                                if ( ChanRamData_ps->TxCancel_b == FALSE )
                                                {
                                                    PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                    ErrorId = CANTP_E_FC_OVFLW;
                                                }
                                                else
                                                {
                                                    PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_CANCELATION_OK );
                                                }

#else
                                                PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                ErrorId = CANTP_E_FC_OVFLW;
#endif

                                            }
                                            else
                                            {
                                                ChanRamData_ps->TpState_e = CANTP_IDLE;
#if ( CANTP_TC == STD_ON )

                                                if ( ChanRamData_ps->TxCancel_b == FALSE )
                                                {
                                                    PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_INVALID_FS );
                                                    ErrorId = CANTP_E_INVALID_FS;
                                                }
                                                else
                                                {
                                                    PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_CANCELATION_OK );
                                                }


#else
                                                PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_INVALID_FS );
                                                ErrorId = CANTP_E_INVALID_FS;
#endif
                                            }
                                        }
                                    }
                                    else
                                    {

                                        /*DLC Check failed.*/
#if ( (CANTP_STRICTDLCCHECK != FALSE) && (CANTP_UNEXP_PDU_HANDLING == CANTP_TERMINATETRANSFER) )
                                        /*Set the error Flag so that it may be handled in the CanTp Main Function*/
                                        ChanRamData_ps->Error_u8 = CANTP_UNEXP_PDU;
#endif
                                        ErrorId = CANTP_E_INVALID_DLC;
                                    }

                                }
                                else
                                {
#if (CANTP_SHARED_FC != STD_OFF)
                                    for ( Index_u = 0 ; Index_u < CANTP_NUM_SHARED_FC ; Index_u++ )
                                    {
                                        if ( ( CanTp_ExtRxFcPdu2TxConnParam_cs[Index_u].RxFcNPduId == CanTpRxPduId ) && ( CanTp_ExtRxFcPdu2TxConnParam_cs[Index_u].TxConnIdx != RxPdu2Conn_pcs->TxConnIdx_u8 ) )
                                        {
                                            ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + CanTp_ExtRxFcPdu2TxConnParam_cs[Index_u].TxConnIdx;
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
                                            ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ( ConnConf_pcs->ChanIdx_u8 * 2 )
                                                                                                                				           + CANTP_TX_CHANNEL ;
#else
                                            ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ConnConf_pcs->ChanIdx_u8;
#endif

                                            if ( ( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION ) &&
                                                    ( ChanRamData_ps->IntTpState_e == CANTP_TX_WAITFORFC ) &&
                                                    ( CanTp_ExtRxFcPdu2TxConnParam_cs[Index_u].TxConnIdx == ChanRamData_ps->ActConn_u8 )
                                            )
                                            {

#if (( CANTP_OSTIMER_USE != FALSE) && ( CANTP_STRICT_BSCRTIMEOUT_CHECK != FALSE ))
                                    /* initializes the timing parameter for the current connection */
                                                TimingsConf_pcs = CanTp_ConfigParam_pcs->TimingsConf_pcs + ConnConf_pcs->TimeOutIdx_u8;
                                                if ( ( FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
                                                {
                                                    ChanRamData_ps->TpState_e = CANTP_IDLE;
                                                    PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_TIMEOUT_BS );
                                                    ErrorId = CANTP_E_TIMEOUT_BS;
                                                    break;
                                                }
#endif
                                                if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGON )
                                                {
                                                    DLC_u = CANTP_FC_PCISIZE  + CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8);
                                                }
                                                else
                                                {
                                                    DLC_u = CANTP_MAXDLCLEN;
                                                }
#if ( CANTP_STRICTDLCCHECK != FALSE)
                                                /*Accept DLC exactly equal to required length of FC Frame*/
                                                if ( CanTpRxPduPtr->SduLength == DLC_u )
#else
                                                    /*Accept DLC greater than or equal to minimum length of FC Frame*/
                                                    if ( CanTpRxPduPtr->SduLength >= DLC_u )
#endif
                                                    {
                                                        /* Received FC while expecting for the same, reset Timer */

#if ( CANTP_OSTIMER_USE != FALSE )
														CanTp_FRT_u32 = FRT_u32;
														CanTp_PrevTick_u32 = CurrTick_u32;
#endif
														ChanRamData_ps->TimerStrt_u32 = FRT_u32;

                                                        /* Check the Flow Status */
                                                        if ( PciLN_u == (uint8_least)CANTP_FC_CTS )
                                                        {
                                                            ChanRamData_ps->FlowStatus_e = (CanTp_FlowStatusType)PciLN_u;
#if ( CANTP_FC_HANDLING == CANTP_FC_FIXED )
                                                            if ( ChanRamData_ps->STmin_u32 == CANTP_INVALID_STMIN )
                                                            {
                                                                /* First FC-CTS received set Block Size and STmin */
                                                            	ChanRamData_ps->BlockSize_u8 = *(RxBuf_pu8);
                                                                RxBuf_pu8++;
                                                                /* Adapt the STmin received in the FC frame to local */
                                                                if ( *(RxBuf_pu8) <= 0x7F )
                                                                {
                                                                    ChanRamData_ps->STmin_u32 = (uint32)(*(RxBuf_pu8) * 1000);
                                                                }
                                                                else if ( ( *(RxBuf_pu8) < 0xF1u ) || ( *(RxBuf_pu8) > 0xF9u ) )
                                                                {
                                                                    ChanRamData_ps->STmin_u32 = 127000;
                                                                }
                                                                else
                                                                {
                                                                    ChanRamData_ps->STmin_u32 = ( ( *(RxBuf_pu8) & 0x0F ) * 100 );
                                                                }

#if ( CANTP_OSTIMER_USE == FALSE )
                                                                if ( ChanRamData_ps->STmin_u32 != 0 )
                                                                {
                                                                    ChanRamData_ps->STmin_u32 += (uint32)( ConnConf_pcs->STminOffset_u8 * 1000 );
                                                                }
#endif
                                                            }
                                                            else
                                                            {
                                                                /* BS and STmin is already retrieved from the first FC-CTS */
                                                                /* It is not required to use the received BS and STmin */
                                                            }
#else
                                                            /* First FC-CTS received set Block Size and STmin */
                                                            ChanRamData_ps->BlockSize_u8 = *(RxBuf_pu8);
                                                            RxBuf_pu8++;
                                                            /* Adapt the STmin received in the FC frame to local */
                                                            if ( *(RxBuf_pu8) <= 0x7F )
                                                            {
                                                                ChanRamData_ps->STmin_u32 = (uint32)(*(RxBuf_pu8) * 1000);
                                                            }
                                                            else if ( ( *(RxBuf_pu8) < 0xF1u ) || ( *(RxBuf_pu8) > 0xF9u ) )
                                                            {
                                                                ChanRamData_ps->STmin_u32 = 127000;
                                                            }
                                                            else
                                                            {
                                                                ChanRamData_ps->STmin_u32 = ( ( *(RxBuf_pu8) & 0x0F ) * 100 );
                                                            }

#if ( CANTP_OSTIMER_USE == FALSE )
                                                            if ( ChanRamData_ps->STmin_u32 != 0u )
                                                            {
                                                                ChanRamData_ps->STmin_u32 += (uint32)( ConnConf_pcs->STminOffset_u8 * 1000 );
                                                            }
#endif

#endif
                                                            /* Check the block size */
                                                            if (
                                                                    ( ChanRamData_ps->BlockSize_u8 == 0u ) ||
                                                                    ( ChanRamData_ps->BlockSize_u8 > ChanRamData_ps->ToTNoOfCF_u16 )
                                                            )
                                                            {
                                                                /* If Block size is zero or equal to remaining CFs, then no more FCs */
                                                                ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->ToTNoOfCF_u16;
                                                            }
                                                            else
                                                            {
                                                                /* Wait for FC until block size */
                                                                ChanRamData_ps->WtForFc_u16 = (uint16)ChanRamData_ps->BlockSize_u8;
                                                            }

                                                            /* The length of data filled in CF to be transmitted is reset to 0x00 */
                                                            ChanRamData_ps->CFFilledLength = 0x00;
                                                            /* Proceed to Send CF state fall through */
                                                            ChanRamData_ps->IntTpState_e = CANTP_TX_SENDCF;
                                                        }
                                                        else if ( PciLN_u == (uint8_least)CANTP_FC_WT )
                                                        {
                                                            /* Nothing to do here, timer has already reloaded */
                                                        }
                                                        else if ( PciLN_u == (uint8_least)CANTP_FC_OVFLW )
                                                        {
                                                            ChanRamData_ps->TpState_e = CANTP_IDLE;
#if ( CANTP_TC == STD_ON )
                                                            if ( ChanRamData_ps->TxCancel_b == FALSE )
                                                            {
                                                                PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                                ErrorId = CANTP_E_FC_OVFLW;
                                                            }
                                                            else
                                                            {
                                                                PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_CANCELATION_OK );
                                                            }
#else
                                                            PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
                                                            ErrorId = CANTP_E_FC_OVFLW;
#endif
                                                        }
                                                        else
                                                        {
                                                            ChanRamData_ps->TpState_e = CANTP_IDLE;
#if ( CANTP_TC == STD_ON )
                                                            if ( ChanRamData_ps->TxCancel_b == FALSE )
                                                            {
                                                                PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_INVALID_FS );
                                                                ErrorId = CANTP_E_INVALID_FS;
                                                            }
                                                            else
                                                            {
                                                                PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_CANCELATION_OK );
                                                            }
#else
                                                            PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_INVALID_FS );
                                                            ErrorId = CANTP_E_INVALID_FS;

#endif
                                                        }
                                                    }
                                                    else
                                                    {
                                                        /*DLC Check failed.*/
#if ( (CANTP_STRICTDLCCHECK != FALSE) && (CANTP_UNEXP_PDU_HANDLING == CANTP_TERMINATETRANSFER) )
                                                        /*Set the error Flag so that it may be handled in the CanTp Main Function*/
                                                        ChanRamData_ps->Error_u8 = CANTP_UNEXP_PDU;
#endif
                                                        ErrorId = CANTP_E_INVALID_DLC;
                                                    }

                                                break;
                                            }
                                        }
                                    }
#endif
#if (CANTP_UNEXP_PDU_HANDLING == CANTP_TERMINATETRANSFER)
                                    if( ( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION ) &&
                                            ( RxPdu2Conn_pcs->TxConnIdx_u8 == ChanRamData_ps->ActConn_u8 )
                                    )
                                    {
                                        /* Either CanTp is in transmission but not expecting an FC, OR an FC has already arrived
							   which will be processed in the next CanTpMain Function */
                                        /*Set the error Flag so that it may be handled in the CanTp Main Function*/
                                        ChanRamData_ps->Error_u8 = CANTP_UNEXP_PDU;
                                        ErrorId = CANTP_E_UNEXP_PDU;
                                    }

#endif
#if (CANTP_SHARED_FC != STD_OFF)
                                    if ( Index_u == CANTP_NUM_SHARED_FC )
#endif
                                    {
                                        /* Conditions to receive the FC frame is not met */
                                        ErrorId = CANTP_E_CONDITIONSNOTCORRECT;
                                    }
                                }
                            SchM_Exit_CanTp_LockforMultiCore();
                            SchM_Exit_CanTp_LockforSingleCore();



                            if( ErrorId != 0xFF)
                            {
                                CANTP_DET_ERROR( CANTP_RXINDICATION, ErrorId )
                            }

#if ( CANTP_TRANSMIT_FROMRXIND != CANTP_OFF)
                            if( TxToCanIf_b != FALSE )
                            {
#if ( CANTP_TC != STD_OFF )
                                /* The Cancel Transmit flag is checked */
                                if( ChanRamData_ps->TxCancel_b == FALSE )
                                {
#endif
                                    /* Fill in values into the PduInfo Structure that will be provided to the application.
                                     * PduInfo_s.SduLength already contains the number of bytes of data that are filled
                                     * in the Tx Buffer from previous calls to CopyTxData */
                                    ChanRamData_ps->PduInfo_s.SduDataPtr = ( &(ChanRamData_ps->TxBuffer_a[(0x08u - PayloadSF_u)])
                                    );
                                    ChanRamData_ps->PduInfo_s.SduLength =  (uint8)CopyLen_u;

                                    RetValue = PduR_CanTpCopyTxData (  ConnConf_pcs->NSduId,
                                            &(ChanRamData_ps->PduInfo_s),
                                            NULL_PTR,
                                            &ApplLen_u
                                    );

                                    if( RetValue == BUFREQ_OK )
                                    {
                                        ChanRamData_ps->ApplRemBufLen = ( ChanRamData_ps->ApplRemBufLen -
                                                ChanRamData_ps->PduInfo_s.SduLength);

                                        ChanRamData_ps->CurSeqNum_u8++;
                                        ChanRamData_ps->CurSeqNum_u8 = ChanRamData_ps->CurSeqNum_u8 & 0x0Fu ;

                                        ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->TxBuffer_a;

                                        if( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF )
                                        {
                                            ChanRamData_ps->PduInfo_s.SduLength = CANTP_MAXDLCLEN;
                                        }
                                        else
                                        {
                                            ChanRamData_ps->PduInfo_s.SduLength = ( PduLengthType)(CANTP_CF_PCISIZE +
                                                    CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8) +
                                                    CopyLen_u );
                                        }

                                        ChanRamData_ps->ToTNoOfCF_u16--;
                                        ChanRamData_ps->WtForFc_u16--;


                                        /* Register message for transmission with CanIf */
                                        StdRetVal = CanIf_Transmit( ConnConf_pcs->TxNPduId, &ChanRamData_ps->PduInfo_s );

                                        /* Check if CanIf accepted the request for transmission */
                                        if ( StdRetVal == E_OK )
                                        {
                                            /* Locks are added here to avoid the premetion or parallel execution of RxIndication , main function or txconfirmaion which can
                                             * update the timer values*/
                                            SchM_Enter_CanTp_LockforMultiCore();
                                            SchM_Enter_CanTp_LockforSingleCore();
#if ( CANTP_OSTIMER_USE != FALSE )
                                            CanTp_FRT_u32 = FRT_u32;
                                            CanTp_PrevTick_u32 = CurrTick_u32;
#endif
                                            ChanRamData_ps->TimerStrt_u32 = FRT_u32;
                                            SchM_Exit_CanTp_LockforMultiCore();
                                            SchM_Exit_CanTp_LockforSingleCore();
                                        }
                                        else
                                        {
                                            ChanRamData_ps->IntTpState_e = CANTP_TX_CANIFRETRY;
                                        }
                                    }

                                    else
                                    {
                                        /* PduR has committed buffer, but not been able to copy the data . hence, abort the transmission */
                                        ChanRamData_ps->TpState_e = CANTP_IDLE;
                                        PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
                                        CANTP_DET_ERROR( CANTP_TXCONFIRMATION, CANTP_E_TXBUFFER_COPYFAIL)
                                    }

#if ( CANTP_TC != STD_OFF )
                                }
                                else
                                {
                                    /* The Transmit Cancellation flag is set and the NTFRSLT_E_CANCELATION_OK is send to the PduR */
                                    ChanRamData_ps->TpState_e = CANTP_IDLE;

                                    PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_CANCELATION_OK );

                                }
#endif
                            }
#endif

                        }
                        else
                        {
                            /* No Tx Connection mapped to this N-Pdu, PCI combination */
                            CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_NPDU_PCI )
                        }

                    }
                    else
                    {
#endif
                        /* Invalid PCI Byte */
                        CANTP_DET_ERROR( CANTP_RXINDICATION, CANTP_E_INVALID_PCI )
#if ( CANTP_TXCONN_NUM > 0 )
                    }
#endif

                }
            }
#else
            /* Unused variables */
            (void)CanTpRxPduId;
            (void)CanTpRxPduPtr;
#endif
        }

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

        /* FC_VariationPoint_START */
        /*<BASDKey>
         **********************************************************************************************************************
         * $History___:
         * 
         * AR40.10.0.0; 4     14.07.2015 WUG3ABT
         *   Checkout by wug3abt
         * 
         * AR40.10.0.0; 3     02.07.2015 PMJ3KOR
         *   CSCRM00784616
         * 
         * AR40.10.0.0; 2     17.06.2015 SMS8KOR
         *   CSCRM00856570
         * 
         * AR40.10.0.0; 1     16.06.2015 DDO5KOR
         *   CSCRM00883589
         * 
         * AR40.10.0.0; 0     29.05.2015 DDO5KOR
         *   CSCRM00671514_CanFD_Feature_Verified_by_Koegel Udo
         * 
         * AR40.9.0.0; 4     24.12.2014 SMS8KOR
         *   CSCRM0759012
         * 
         * AR40.9.0.0; 3     18.11.2014 DDO5KOR
         *   CSCRM00723077
         * 
         * AR40.9.0.0; 2     17.11.2014 DDO5KOR
         *   CSCRM00733154
         * 
         * AR40.9.0.0; 1     14.11.2014 DDO5KOR
         *   CSCRM00731087
         * 
         * AR40.9.0.0; 0     17.09.2014 PJR4KOR
         *   CSCRM00716299
         * 
         * $
         **********************************************************************************************************************
</BASDKey>*/
        /* FC_VariationPoint_END */
