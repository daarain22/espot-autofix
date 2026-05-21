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
 * $Name______:CanTp$
 * $Variant___:AR40.10.0.0$
 * $Revision__:3$
 **********************************************************************************************************************
</BASDKey>*/

/* PduR and CanIf Mandatory Interfaces/API are includes via the following header files */
#include "PduR_CanTp.h"
#include "CanIf.h"

/* Includes of CanTp Module */
#include "CanTp_Priv.h"

#define CANTP_START_SEC_RAM_CLEARED
#include "CanTp_Cfg_MemMap.h"

/* Main State variable of CanTp Module */
VAR( uint8, CANTP_VAR )             CanTp_MainState;

/* Use below two variables only when OS TIMER is enabled */
#if ( CANTP_OSTIMER_USE != FALSE )

VAR( uint32, CANTP_VAR )            CanTp_PrevTick_u32;

#endif

/* Free Running Timer of CanTp Module in MicroSeconds */
VAR( uint32, CANTP_VAR )            CanTp_FRT_u32;

#define CANTP_STOP_SEC_RAM_CLEARED
#include "CanTp_Cfg_MemMap.h"

#define CANTP_START_SEC_ROM_CONST
#include "CanTp_Cfg_MemMap.h"
/* Ptr to Global Conf Structure */
CONSTP2CONST( CanTp_ConfigType, CANTP_CONST, CANTP_CONST ) CanTp_ConfigParam_pcs = &CanTp_ConfigParam_cs;

#if CANTP_CFG_CANFD_SUPPORTED
CONST(uint8, CANTP_CONST) CanTp_CanDlTable[65] =
{
	0x00,
	0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,
	0x0c,0x0c,0x0c,0x0c,0x10,0x10,0x10,0x10,
	0x14,0x14,0x14,0x14,0x18,0x18,0x18,0x18,
	0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,
	0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
	0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
	0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,
	0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40
};
#endif

#define CANTP_STOP_SEC_ROM_CONST
#include "CanTp_Cfg_MemMap.h"

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/**
 **************************************************************************************************
 * CanTp_SendFC - Internal CanTp Function which is invoked when a Flow Control frame is to be transmitted
 *
 * \param           ChanRamData_ps - Pointer to the active channel in which the Flow Control frame is to be sent
 *                  STmin_u8       - STmin value which is to be used with the Flow Status is Continue to Send
 *
 * \retval          void
 * \seealso
 * \usedresources
 **************************************************************************************************
 */


#if ( CANTP_RXCONN_NUM > 0)
FUNC( void, CANTP_CODE ) CanTp_SendFC(
                                                P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA ) ChanRamData_ps,
                                                VAR( uint8, AUTOMATIC )                                  STmin_u8
                                              )

{
	VAR( Std_ReturnType, AUTOMATIC )                            StdRetVal;
	P2VAR( uint8, AUTOMATIC, CANTP_APPL_DATA )                  TgtBuf_pu8;
	P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;
	P2CONST( CanTp_RxConnConf_t, AUTOMATIC, CANTP_APPL_CONST )  RxConnConf_pcs;

	ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + (ChanRamData_ps->ActConn_u8);

	TgtBuf_pu8 = ChanRamData_ps->TxBuffer_a;
	ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->TxBuffer_a;
	ChanRamData_ps->PduInfo_s.SduLength = CANTP_FC_PCISIZE;

	if ( CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8) != CANTP_STANDARD )
	{
		*(TgtBuf_pu8) = ConnConf_pcs->RxNSaTxNTa_u8;
		TgtBuf_pu8++;
		ChanRamData_ps->PduInfo_s.SduLength++;
	}

	*(TgtBuf_pu8) =  (uint8) ( CANTP_FC_HIGHNIBBLE | (uint8)ChanRamData_ps->FlowStatus_e );
	TgtBuf_pu8++;

	if ( ChanRamData_ps->FlowStatus_e == CANTP_FC_CTS )
	{
		*(TgtBuf_pu8) = ChanRamData_ps->BlockSize_u8;
		TgtBuf_pu8++;
	}
	else
	{
		/* Find the active Rx Connection from the connection table */
		RxConnConf_pcs = CanTp_ConfigParam_pcs->RxConnConf_pcs + ConnConf_pcs->AddtPrmIdx_u8;
		/* Load the Configured Block Size */
		*(TgtBuf_pu8) = RxConnConf_pcs->BSmax_u8;
		TgtBuf_pu8++;
	}

	/* Load STmin which is configured for this Rx Connection */
	*(TgtBuf_pu8) = STmin_u8;
	TgtBuf_pu8++;

	if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF)
	{
		/* Padding is not set to CANTP_PADDINGOFF, call CANTP_MEMSET to set unused bytes with padding value  */
		(void)CANTP_MEMSET (                                                                              \
				            TgtBuf_pu8,                                                             \
				     (sint32)ConnConf_pcs->PadValue_u8,                                             \
				             (CANTP_MAXDLCLEN - ChanRamData_ps->PduInfo_s.SduLength)                \
		);
		/* Also modify the length to maximum length of the frame as the frame is already padded */
		ChanRamData_ps->PduInfo_s.SduLength = CANTP_MAXDLCLEN;
	}

	/* Update the information to be checked in Tx Confirmation callback */
	ChanRamData_ps->IntTpState_e = CANTP_RX_WAITFORTXCONFIRM;
	/* Register the call for CanIf Transmit */
	StdRetVal = CanIf_Transmit( ConnConf_pcs->TxNPduId, &ChanRamData_ps->PduInfo_s );

	/* Check Return Value */
	if ( StdRetVal == E_OK )
	{
		/* Transmission accepted, wait for Tx Confirmation */
		/* Load the timeout register with the appropriate value */
		ChanRamData_ps->TimerStrt_u32 = CanTp_FRT_u32;
	}
	else
	{
		ChanRamData_ps->IntTpState_e = CANTP_RX_CANIFRETRY;
	}
}
#endif
/**
 **************************************************************************************************
 * CanTp_MainFunction - CanTp Main Function which shall be invoked cyclically by OS
 *
 * \param           void
 *
 * \retval          void
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( void, CANTP_CODE ) CanTp_MainFunction( void )
						{
	VAR( uint16_least, AUTOMATIC )                              idxIndex_u16;
#if (CANTP_RXCONN_NUM > 0)
	VAR( uint32, AUTOMATIC )                                    BS_u;
	VAR( uint32, AUTOMATIC )								    CFsOfAppl_u;
	VAR( uint8_least, AUTOMATIC )                               BSMax_u;
#endif
	VAR( uint8_least, AUTOMATIC )                               CopyLen_u;
	VAR( uint8_least, AUTOMATIC )                               PayloadSF_u;
	VAR( uint8, AUTOMATIC )                            			ErrorId;
	VAR( BufReq_ReturnType, AUTOMATIC )                         RetValue;
	/* defines the variable only if the OS timer is ON */
#if ( CANTP_OSTIMER_USE != FALSE )
	VAR( Std_ReturnType, AUTOMATIC )                            Status;
	VAR( uint32, CANTP_VAR )   									CurrTick_u32;
#endif

    VAR( Std_ReturnType, AUTOMATIC )                            StdRetVal;
    VAR( PduLengthType, AUTOMATIC )                             ApplLen_u;
#if ( CANTP_TXCONN_NUM > 0)
    VAR( boolean, AUTOMATIC )                             		CFCompFilled_b;
    P2VAR( uint8, AUTOMATIC, CANTP_APPL_DATA )                  Buf_pu8;
    VAR( uint8, AUTOMATIC )                                     PciOffset;
    VAR( uint8, AUTOMATIC )                                     TransmitLen;
#endif
    P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA )    ChanRamData_ps;
    P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;
#if (CANTP_RXCONN_NUM > 0)
    P2CONST( CanTp_RxConnConf_t, AUTOMATIC, CANTP_APPL_CONST )  RxConnConf_pcs;
#endif
    P2CONST( CanTp_TimingsConf_t, AUTOMATIC, CANTP_APPL_CONST ) TimingsConf_pcs;


    if ( CanTp_MainState != CANTP_OFF )
    {

#if ( CANTP_OSTIMER_USE != FALSE )
        Status = CanTp_GetCounterValue(CANTP_COUNTERID, &CurrTick_u32);

        if ( Status == E_OK )
        {
            /* Locks are added here to avoid the premetion or parallel execution of RxIndication , main function or txconfirmaion which can
             * update the timer values*/
		    SchM_Enter_CanTp_LockforMultiCore();
		    SchM_Enter_CanTp_LockforSingleCore();
            CanTp_FRT_u32 = CanTp_FRT_u32 + CANTP_TICKS2US_COUNTER ( (CurrTick_u32 - CanTp_PrevTick_u32) );
            CanTp_PrevTick_u32 = CurrTick_u32;
	        SchM_Exit_CanTp_LockforSingleCore();
	    	SchM_Exit_CanTp_LockforMultiCore();
        }
        else
        {

            CanTp_FRT_u32 = CanTp_FRT_u32 + CANTP_MAINFUNC_CYCLE;
            CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_OSTIMER_FAILURE )
        }
#else
	  	CanTp_FRT_u32 = CanTp_FRT_u32 + CANTP_MAINFUNC_CYCLE;
#endif



		/* Initialise Channel Configuration Parameters and Channel Configuration Parameters */
		ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps;


		/* Execute the state machine for every configured Channel */
		for ( idxIndex_u16 = 0 ; idxIndex_u16 < CANTP_CONNCHAN_NUM ; idxIndex_u16++ )
		{
			/* Initialise the DET Error to default value */
			ErrorId = 0xFF;

			if ( ChanRamData_ps->TpState_e == CANTP_IDLE )
			{
				/* Nothing to be done here */
			}
#if (CANTP_RXCONN_NUM > 0)
			if ( ChanRamData_ps->TpState_e == CANTP_RECEPTION )
			{
				/* initializes the ConnConf_pcs pointer with the details of the active connection*/
				ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + (ChanRamData_ps->ActConn_u8);
				/* initializes the RxconnConf_pcs pointer with the details of the active connection*/
				RxConnConf_pcs = CanTp_ConfigParam_pcs->RxConnConf_pcs + ConnConf_pcs->AddtPrmIdx_u8;
				/* initializes the timing configuration parameter of the active connection*/
				TimingsConf_pcs = CanTp_ConfigParam_pcs->TimingsConf_pcs + ConnConf_pcs->TimeOutIdx_u8;


				/* During the handling of Unexpected PDU, no new RxIndication for FF/SF must be processed.
				 * Hence, interrupt locks are provided here */
				SchM_Enter_CanTp_LockforSingleCore();
				SchM_Enter_CanTp_LockforMultiCore();

				PayloadSF_u = CanTp_GetRxDl(ChanRamData_ps) - CanTp_GetPciOffset(ConnConf_pcs) - 1;

#if  ( CANTP_UNEXP_PDU_HANDLING == CANTP_TERMINATETRANSFER )
				/* Check if any Unexpected Pdu has been received */
				if( ( ChanRamData_ps->Error_u8 == CANTP_UNEXP_PDU )&&
						( ChanRamData_ps->TpState_e == CANTP_RECEPTION ))
				{
					/* Change the Tp state to handle the new request */
					ChanRamData_ps->TpState_e = CANTP_IDLE;
					ChanRamData_ps->IntTpState_e = CANTP_TXRX_IDLE;

					/* Provide a Rx Indication to the current reception indicating Unexp PDU */
					PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_UNEXP_PDU );
					CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_UNEXP_PDU )
					/* Error has occured in reception of CFs Rx Indication has been provided.
					   Therefore, clear the error flag */
					ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
				}
#endif

				if ( ChanRamData_ps->NewRxPdu_b != FALSE )
				{
					ChanRamData_ps->NewRxPdu_b = FALSE;

					if ( ChanRamData_ps->TpState_e != CANTP_IDLE )
					{
						PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_UNEXP_PDU );
						/* A variable is used to store the Error ID so that DET APi is
						 * not called from the interrupt lock */
						ErrorId = CANTP_E_UNEXP_PDU;
					}

					ChanRamData_ps->TpState_e = CANTP_RECEPTION;
					ChanRamData_ps->IntTpState_e = CANTP_RX_REQUESTRECEIVED;
					ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;
					ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
					ChanRamData_ps->ctNoOfFcWT_u8 = 0;
				}

				SchM_Exit_CanTp_LockforMultiCore();
				SchM_Exit_CanTp_LockforSingleCore();


				/* Report DET Error if any */
				if ( ErrorId != 0xFF )
				{
					CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
								ErrorId = 0xFF;
				}
				else
				{
					/* No DET Error to be reported */
				}

				switch ( ChanRamData_ps->IntTpState_e )
				{
				case CANTP_RX_REQUESTRECEIVED:
				/* The handling of an unexpected Pdu in CanTp_RxIndication, modify the ReqTrnLength and the data
				 * in CanTp Internal Rx Buffer. If CanTp_RxIndication interrupts the handling of the state
				 * CANTP_RX_REQUESTRECEIVED, the data being used in the main function may be corrupted.
				 * Hence, an interrupt lock is necessary here */
					SchM_Enter_CanTp_LockforSingleCore();
					SchM_Enter_CanTp_LockforMultiCore();
					if (( ChanRamData_ps->NewRxPdu_b == FALSE ) && ( ChanRamData_ps->IntTpState_e == CANTP_RX_REQUESTRECEIVED ))
					{
						if ( ChanRamData_ps->FlowStatus_e == CANTP_FC_UNDEFINED)
						{
							/*Request Application to copy the data from the CF*/
							if (ChanRamData_ps->ApplBufAvail_b == FALSE)
							{
								if(ChanRamData_ps->ReqTrnLen_u16 > CanTp_GetPayloadSF(ConnConf_pcs, CanTp_GetRxDl(ChanRamData_ps)))
								{
									CopyLen_u = CanTp_GetPayloadFF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetRxDl(ChanRamData_ps));
								}
								else
								{
									CopyLen_u = ChanRamData_ps->ReqTrnLen_u16;
								}

								ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->RxBuffer_a;
								ChanRamData_ps->PduInfo_s.SduLength = (PduLengthType)CopyLen_u;
								/* The PduR is intimated with new reception and buffer is requested to copy the data  */
								RetValue = PduR_CanTpStartOfReception (  ConnConf_pcs->NSduId ,
										&ChanRamData_ps->PduInfo_s ,
										ChanRamData_ps->ReqTrnLen_u16 ,
										&ChanRamData_ps->ApplRemBufLen
								);
							}
							else
							{
								/* This part of the code is reached when Start of reception returned BUFREQ_OK,
								 * but the length of buffer provided was insufficient. CanTp therefore retries
								 * for the buffer*/
								ChanRamData_ps->PduInfo_s.SduDataPtr = NULL_PTR;
								ChanRamData_ps->PduInfo_s.SduLength = 0x00;

								/* Request for additional buffer as the current buffer provided is insufficient */
								RetValue = PduR_CanTpCopyRxData(
										ConnConf_pcs->NSduId,
										&ChanRamData_ps->PduInfo_s ,
										&ChanRamData_ps->ApplRemBufLen
								);
							}
							if ( ChanRamData_ps->ReqTrnLen_u16 > CanTp_GetPayloadSF(ConnConf_pcs, CanTp_GetRxDl(ChanRamData_ps)))
							{
								/* Segmented Reception */
								if ( RetValue == BUFREQ_OK )
								{
									ChanRamData_ps->ApplBufAvail_b = TRUE;
	#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
									/* Application has accepted to start the message reception*/
									/* Check if complete buffer has been provided by the application.
									 * Part buffer is only allowed if FC is enabled for this connection*/
									if ( ( ChanRamData_ps->ApplRemBufLen >= ChanRamData_ps->ReqTrnLen_u16 ) ||
											( ( ChanRamData_ps->ApplRemBufLen >= ( PayloadSF_u ) ) &&
													( ConnConf_pcs->FCSupported_b != FALSE )
											)
									)
	#else
										/* Atleast one SF payload length should be provided as buffer */
										if ( ChanRamData_ps->ApplRemBufLen >= PayloadSF_u )
	#endif
										{
											/*Reset the FC Wait counter*/
											ChanRamData_ps->ctNoOfFcWT_u8 = 0;

											CopyLen_u = CanTp_GetPayloadFF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetRxDl(ChanRamData_ps));

											ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->RxBuffer_a;
											ChanRamData_ps->PduInfo_s.SduLength = (PduLengthType)CopyLen_u;

											/*Request Application to copy the data from the SF*/
											RetValue = PduR_CanTpCopyRxData( ConnConf_pcs->NSduId ,
													&ChanRamData_ps->PduInfo_s ,
													&ApplLen_u
											);
											/* The OUT parameter is ignored as Appl has already provided buffer in the call to
											 * PduR_CanTpStartOfReception above */
											if (RetValue == BUFREQ_OK)
											{
												ChanRamData_ps->FlowStatus_e = CANTP_FC_CTS;
											}
											else
											{
												/* End the Segmented Reception */
												ChanRamData_ps->TpState_e = CANTP_IDLE;
												PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
												ErrorId = CANTP_E_RXBUFFER_COPYFAIL;
											}
										}
	#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
										else if ( ConnConf_pcs->FCSupported_b == FALSE )
										{
											/* FC not supported in this connection and complete buffer not provided */
											/* End the Segmented Reception */
											ChanRamData_ps->TpState_e = CANTP_IDLE;
											PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
											ErrorId = CANTP_E_INSUFFICIENT_RX_BUFFER;
										}
	#endif
										else
										{
											/* Since insufficient buffer is provided, CanTp must retry
											 * for buffer until Timeout N_Br occurs*/
											ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
										}
								}
	#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
								else if ( ConnConf_pcs->FCSupported_b == FALSE )
								{
									/* FC not supported in this connection and buffer not provided */
									/* End the Segmented Reception */
									ChanRamData_ps->TpState_e = CANTP_IDLE;
									PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
									ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
								}
	#endif
								else if ( RetValue == BUFREQ_E_BUSY )
								{
									ChanRamData_ps->FlowStatus_e = CANTP_FC_WT;
								}
								else if ( RetValue == BUFREQ_E_OVFL)
								{
									/* Segmented Reception, Send FC with OVFLW */
									ChanRamData_ps->FlowStatus_e = CANTP_FC_OVFLW;
								}
								else
								{
									/* Abort the reception. Send No FC*/
									ChanRamData_ps->TpState_e = CANTP_IDLE;
									PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
									ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
								}
							}
							else
							{
								/* Unsegmented Reception */
								if ( RetValue == BUFREQ_OK )
								{
									ChanRamData_ps->ctNoOfFcWT_u8 = 0;
									ChanRamData_ps->ApplBufAvail_b = TRUE;
									CopyLen_u = ChanRamData_ps->ReqTrnLen_u16;
									/* Unsegmented Transfer */
									if ( ChanRamData_ps->ApplRemBufLen >= CopyLen_u )
									{
										ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->RxBuffer_a;
										ChanRamData_ps->PduInfo_s.SduLength = (PduLengthType)CopyLen_u;

										/*Request Application to copy the data from the SF*/
										RetValue = PduR_CanTpCopyRxData( ConnConf_pcs->NSduId ,
												&ChanRamData_ps->PduInfo_s ,
												&ApplLen_u
										);
										/* The OUT parameter is ignored as Appl has already provided buffer in the call to
										 * PduR_CanTpStartOfReception above */
										if (RetValue == BUFREQ_OK)
										{
											ChanRamData_ps->TpState_e = CANTP_IDLE;
											/* Provide positive Rx Indication to Appl. */
											PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_OK );
										}
										else
										{
											ChanRamData_ps->TpState_e = CANTP_IDLE;
											/* Appl. did not provide enough buffer to receive SF, so #
											 * Send Neg. Rx Indication */
											PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
											ErrorId = CANTP_E_RXBUFFER_COPYFAIL;
										}
									}
									else
									{
										/* Retry for buffer will take place in the next main function cycle if
										 * Timer N_Br has not expired */
										if (( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
										{
											/* Unsegmented Transfer */
											ChanRamData_ps->TpState_e = CANTP_IDLE;
											/* Provide negative Rx Indication to Appl. */
											PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
											ErrorId = CANTP_E_INSUFFICIENT_RX_BUFFER;
										}
										else
										{
											/* Nothing to do here */
										}
									}
								}
								else if (RetValue == BUFREQ_E_BUSY )
								{
									if (( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
									{
										/* Unsegmented Transfer */
										ChanRamData_ps->TpState_e = CANTP_IDLE;
										/* Provide negative Rx Indication to Appl. */
										PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
										ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
									}
									else
									{
										/* Nothing to do here */
									}
								}
								else
								{
									/* Abort the reception.*/
									ChanRamData_ps->TpState_e = CANTP_IDLE;
									PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
									ErrorId = CANTP_E_PDUR_RX_NOBUFFER;
								}
							}
						}
						/* If any flow in this state requires FC to be transmitted, send FC */
						if ( ChanRamData_ps->FlowStatus_e != CANTP_FC_UNDEFINED )
						{
							/* Initialise the structure for segmented transfer */
							if (ChanRamData_ps->FlowStatus_e == CANTP_FC_CTS)
							{
								CopyLen_u = CanTp_GetPayloadFF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetRxDl(ChanRamData_ps));

								/* Update the remaining buffer length since FF is already copied into it */
								ChanRamData_ps->ApplRemBufLen = (ChanRamData_ps->ApplRemBufLen - (PduLengthType)CopyLen_u);

								/* Next Sequence number = 1*/
								ChanRamData_ps->CurSeqNum_u8 = 1;
								/* Calculate the total no. of CF which needs to be handled for this reception */
								/* This value would be rounded off to the lower decimal if there is any remainder */
								ChanRamData_ps->ToTNoOfCF_u16 = CanTp_GetNoOfCF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetRxDl(ChanRamData_ps));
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

									if ( ( BSMax_u != 0u ) &&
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
									if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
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
								if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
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
							if ( ChanRamData_ps->FlowStatus_e != CANTP_FC_UNDEFINED )
							{
								/* If Change parameter request is Enabled, the STmin value is taken from the CanTp_STmin_au8 array ,
								 * else the STmin value is taken from the constant configuration structure */
	#if ( CANTP_CHANGEPARAMETERREQUEST == STD_ON )
								CanTp_SendFC( ChanRamData_ps, CanTp_STmin_au8[(ChanRamData_ps->ActConn_u8 - CANTP_TXCONN_NUM)] );
	#else
								CanTp_SendFC( ChanRamData_ps, RxConnConf_pcs->STmin_u8 );
	#endif
							}
						}

						/* DET Error Reporting is done outside the Interrupt Locks */
						if(ErrorId != 0xFF)
						{
							CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
										ErrorId = 0xFF;
						}
						else
						{
							/* No DET Error to be reported */
						}
					}
					else
					{
						/* Do Nothing. The unexpected Pdu will be handled in the next main function*/
					}
					SchM_Exit_CanTp_LockforMultiCore();
					SchM_Exit_CanTp_LockforSingleCore();

					break;

			case CANTP_RX_WAITFORTXCONFIRM:
					/* The state may be changed in CanTp_TxConfirmation(). Interrupt locks are required to protect
					 * the data from corruption*/
					SchM_Enter_CanTp_LockforSingleCore();
					SchM_Enter_CanTp_LockforMultiCore();
					if (( ChanRamData_ps->TpState_e != CANTP_IDLE ) && ( ChanRamData_ps->NewRxPdu_b == FALSE ))
				{
					if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->AsArTo_u32 )
					{
						ChanRamData_ps->TpState_e = CANTP_IDLE;
						/* Provide negative Rx Indication to Appl. */
						PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_TIMEOUT_A );
						/* A variable is used to store the Error ID so that DET APi is
						 * not called from the interrupt lock */
						ErrorId = CANTP_E_TIMEOUT_A;
					}
				}
					SchM_Exit_CanTp_LockforMultiCore();
					SchM_Exit_CanTp_LockforSingleCore();
					/* Report DET Error if any */
					if ( ErrorId != 0xFF )
					{
						CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
													ErrorId = 0xFF;
					}
					else
					{
						/* No DET Error to be reported */
					}

					break;

				case CANTP_RX_PCF:

                /* Locks are added here to avoid the premetion or parallel execution of RxIndication which can
                 * update the unexpected pdu flag */
				SchM_Enter_CanTp_LockforSingleCore();
				SchM_Enter_CanTp_LockforMultiCore();
				if (ChanRamData_ps->NewRxPdu_b == FALSE)
				{
						/* Check if any sequence error has occured */
						if ( ChanRamData_ps->Error_u8 == CANTP_SN_ERROR )
						{
							/* Change the Tp state to handle the new request */
							ChanRamData_ps->TpState_e = CANTP_IDLE;

							/* Provide a Rx Indication to the current reception indicating Unexpected PDU */
							PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_WRONG_SN );
							ErrorId = CANTP_E_WRONG_SN;
							/* Reset the error flag */
							ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
						}
						/* Wait until the last CF which was supposed to be received in this Block is received */
						else if ( ChanRamData_ps->WtForFc_u16 == 0 )
						{
							ChanRamData_ps->FlowStatus_e = CANTP_FC_UNDEFINED;

							if ( ChanRamData_ps->ToTNoOfCF_u16 != 0 )
							{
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
#else
								BSMax_u = RxConnConf_pcs->BSmax_u8;
#endif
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
									 * because buffer was not provided in StartOfReception, then atleast one CF size
									 * of buffer must be provided by the application*/
									if ((ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16) >= (uint16)PayloadSF_u)
									{
										BS_u = PayloadSF_u;
									}
									else
									{
										BS_u = (ChanRamData_ps->ReqTrnLen_u16 - ChanRamData_ps->CurTrnLen_u16);
									}

								}
								/* Initialising the local variable to avoid MISRA warning */
								CFsOfAppl_u = 0x00;
								/* Get the status of available buffer in the application. The BS will be recalculated if
								 * already available buffer is updated by the application */
								ChanRamData_ps->PduInfo_s.SduDataPtr = NULL_PTR;
								ChanRamData_ps->PduInfo_s.SduLength = 0x00;

								/* Request for additional buffer as the current buffer doesn't have enough space
								 * for next CF */
								RetValue = PduR_CanTpCopyRxData(
										ConnConf_pcs->NSduId,
										&ChanRamData_ps->PduInfo_s ,
										&ChanRamData_ps->ApplRemBufLen
								);

								if ( RetValue == BUFREQ_OK )
								{

									/* Check if Appl has provided enough length to copy data of at least one CF */
									if ( ChanRamData_ps->ApplRemBufLen >=  BS_u)
									{
										/* If Constant BS is enabled (RxConnConf_pcs->BSmax_u8 == 0x00), the buffer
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
										if (
												( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) >
										TimingsConf_pcs->BsBrTo_u32
										)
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
										else
										{
											/* Nothing to do here */
										}
									}
								}
								else if ( RetValue == BUFREQ_E_BUSY )
								{
									if (
											( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) >
									TimingsConf_pcs->BsBrTo_u32
									)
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
									else
									{
										/* Nothing to do here */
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
												if ( ChanRamData_ps->BlockSize_u8 == 0x00u )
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

#if ( CANTP_CHANGEPARAMETERREQUEST == STD_ON )
									CanTp_SendFC( ChanRamData_ps, CanTp_STmin_au8[(ChanRamData_ps->ActConn_u8 - CANTP_TXCONN_NUM)] );
#else
									CanTp_SendFC( ChanRamData_ps, RxConnConf_pcs->STmin_u8 );
#endif
								}
							}
							else
							{
								/* Nothing to do here, as the Rx Indication is provided from the CanTp_RxIndication */
							}
						}
						else
						{
							if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->CsCrTo_u32 )
							{
								ChanRamData_ps->TpState_e = CANTP_IDLE;
								PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_TIMEOUT_CR );
								/* A variable is used to store the Error ID so that DET APi is
								 * not called from the interrupt lock */
								ErrorId = CANTP_E_TIMEOUT_CR;
							}
						}
					}
				SchM_Exit_CanTp_LockforMultiCore();
				SchM_Exit_CanTp_LockforSingleCore();

					/* Report DET Error if any */
				if ( ErrorId != 0xFF )
				{
					CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
										ErrorId = 0xFF;
				}
				else
				{
					/* No DET Error to be reported */
				}
				break;

			case CANTP_RX_CANIFRETRY:

				/* Update the information to be checked in Tx Confirmation callback */
				ChanRamData_ps->IntTpState_e = CANTP_RX_WAITFORTXCONFIRM;
				/* Register the call for CanIf Transmit */
				StdRetVal = CanIf_Transmit( ConnConf_pcs->TxNPduId, &ChanRamData_ps->PduInfo_s );

				/* Check Return Value */
				if ( StdRetVal == E_OK )
				{
						/* Transmission accepted, wait for Tx Confirmation */
						/* Load the timeout register with the appropriate value */
					ChanRamData_ps->TimerStrt_u32 = CanTp_FRT_u32;
				}
				else
				{
                        /* Locks are added here to avoid the premetion or parallel execution of RxIndication which can
                         * update the unexpected pdu flag */
						SchM_Enter_CanTp_LockforSingleCore();
						SchM_Enter_CanTp_LockforMultiCore();
						if( ChanRamData_ps->NewRxPdu_b == FALSE )
						{
                            /* Checks if the Bs/Br timeout  has occured, if so then the retrying to transmit the frame has failed */
                            if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
                            {
                                ChanRamData_ps->TpState_e = CANTP_IDLE;
                                PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
                                        ErrorId = CANTP_E_CANIF_RX_RETRYFAIL;
                            }
                            else
                            {
                                ChanRamData_ps->IntTpState_e = CANTP_RX_CANIFRETRY;
                            }
                        }

						SchM_Exit_CanTp_LockforMultiCore();
						SchM_Exit_CanTp_LockforSingleCore();

						if ( ErrorId != 0xFF )
						{
							CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
							ErrorId = 0xFF;
						}
						else
						{
							/* No DET Error to be reported */
						}
					}
				break;
				case CANTP_RX_PROCESSINRXIND:
				/* This case is executed when the rxindication is processing the data and no other state shall access the data at that time,
				 *  It is used as an intermediate state for processing the rx data, it is also used to check if a new pdu has occured and thereby
				 *  does not execute the remaining part of code in the state as it is changed to a new state and the new pdu flag is checked after the
				 *  after all the state checks and a pdur_rxindication is provided to the upper layer.  */
				default:
					break;
				}

				/* Locks are added here to avoid the premetion or parallel execution of RxIndication which can
                 * update the unexpected pdu flag */
				SchM_Enter_CanTp_LockforSingleCore();
				SchM_Enter_CanTp_LockforMultiCore();
				if ( ChanRamData_ps->NewRxPdu_b != FALSE )
				{
					ChanRamData_ps->NewRxPdu_b = FALSE;

					if ( ChanRamData_ps->TpState_e != CANTP_IDLE )
					{
						PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_UNEXP_PDU );
						/* A variable is used to store the Error ID so that DET APi is
						 * not called from the interrupt lock */
						ErrorId = CANTP_E_UNEXP_PDU;
					}
					ChanRamData_ps->TpState_e = CANTP_RECEPTION;
					ChanRamData_ps->IntTpState_e = CANTP_RX_REQUESTRECEIVED;
					ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
					ChanRamData_ps->ctNoOfFcWT_u8 = 0;
				}
				SchM_Exit_CanTp_LockforMultiCore();
				SchM_Exit_CanTp_LockforSingleCore();

				/* Report DET Error if any */
				if ( ErrorId != 0xFF )
				{
					CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
							ErrorId = 0xFF;
				}
				else
				{
					/* No DET Error to be reported */
				}
			}
#endif

#if ( CANTP_TXCONN_NUM > 0)
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
			/* Increment the ChanRamData structure to check the status of Tx */
			ChanRamData_ps++;
			if ( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION )
#else
#if ( CANTP_RXCONN_NUM == 0 )
				if ( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION )
#else
					else if ( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION )
#endif
#endif
					{
						ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + (ChanRamData_ps->ActConn_u8);
						TimingsConf_pcs = CanTp_ConfigParam_pcs->TimingsConf_pcs + ConnConf_pcs->TimeOutIdx_u8;


#if ( CANTP_TC != STD_OFF )
						/* Locks are added here to avoid the premetion or parallel execution of Cancel Transmit or txconfirmation which can
                         * update the cancel transmit flag */
						SchM_Enter_CanTp_LockforSingleCore();
						SchM_Enter_CanTp_LockforMultiCore();
						/*  Checks if the Cancel Transmit Flag is set for the current channel */
						if (
								( ChanRamData_ps->TxCancel_b != FALSE ) &&
								( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION )
						)
						{
							/*  If Cancel Transmit Request has been accepted, and not even one PduR_CanTpCopyTxData call
					            has been placed to PduR, it is required to at least call PduR_CanTpCopyTxData before providing
					            the PduR_CanTpTxConfirmation as per Autosar */
							if ( ChanRamData_ps->TxRxIndctn_b != FALSE )
							{
								ChanRamData_ps->TxRxIndctn_b = FALSE;
								ChanRamData_ps->PduInfo_s.SduDataPtr = NULL_PTR;
								ChanRamData_ps->PduInfo_s.SduLength = 0x00;

								RetValue = PduR_CanTpCopyTxData( ConnConf_pcs->NSduId,
										&(ChanRamData_ps->PduInfo_s),
										NULL_PTR,
										&ChanRamData_ps->ApplRemBufLen);
							}
							/* Reset the Channel state back to IDLE and provide the confirmation for cancellation request */
							ChanRamData_ps->TpState_e = CANTP_IDLE;
							ChanRamData_ps->IntTpState_e = CANTP_TXRX_IDLE;
							ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
							PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_CANCELATION_OK );
						}
						SchM_Exit_CanTp_LockforMultiCore();
						SchM_Exit_CanTp_LockforSingleCore();
#endif

#if  ( CANTP_UNEXP_PDU_HANDLING == CANTP_TERMINATETRANSFER )
						/* Locks are added here to avoid the premetion or parallel execution of RxIndication which can
                         * update the unexpected pdu flag */
						SchM_Enter_CanTp_LockforSingleCore();
						SchM_Enter_CanTp_LockforMultiCore();
						/* Check if any Unexpected Pdu has been received */
						if( ( ChanRamData_ps->Error_u8 == CANTP_UNEXP_PDU )&&
							( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION ))
						{
							/* Change the Tp state to handle the new request */
							ChanRamData_ps->TpState_e = CANTP_IDLE;
							ChanRamData_ps->IntTpState_e = CANTP_TXRX_IDLE;

							/* Provide a Tx Confirmation to the current reception indicating Unexp PDU */
							PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_UNEXP_PDU );

							/* Error has occurred in reception of CFs Rx Indication has been provided.
					   Therefore, clear the error flag */
							ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
						}
						SchM_Exit_CanTp_LockforMultiCore();
						SchM_Exit_CanTp_LockforSingleCore();
#endif

						PayloadSF_u = CANTP_SF_MAXLEN - CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8);
						switch ( ChanRamData_ps->IntTpState_e )
						{
						   case CANTP_TX_TRANSMITREQUEST:

							/* Provide the address of buffer where upper layer will copy the data that needs to
							 * be transmitted. Also provide the length to be copied*/

							ChanRamData_ps->WtForFc_u16 = 0;
							ChanRamData_ps->ToTNoOfCF_u16 = 0;
							ChanRamData_ps->CurSeqNum_u8 = 1;
                            Buf_pu8 = ChanRamData_ps->TxBuffer_a;
							PciOffset = CanTp_GetPciOffset(ConnConf_pcs);

							Buf_pu8[0] = ConnConf_pcs->RxNSaTxNTa_u8;
							if ((ChanRamData_ps->ReqTrnLen_u16 + PciOffset + 1) <= 8)
							{
								ChanRamData_ps->PduInfo_s.SduDataPtr = &ChanRamData_ps->TxBuffer_a[PciOffset + 1];
								ChanRamData_ps->PduInfo_s.SduLength  = ChanRamData_ps->ReqTrnLen_u16;
                                Buf_pu8[PciOffset + 0] = 0x00 + (uint8)ChanRamData_ps->ReqTrnLen_u16;
								TransmitLen = PciOffset + 1 + (uint8)ChanRamData_ps->ReqTrnLen_u16;
							}
                            /* MR12 RULE 13.5 VIOLATION: The right hand expression contain inline function,which only read the value from a parameter,so due to this there is no side effects.if you are modifying this inline function,then take care of this MISRA warning violation */
							else if (CanTp_IsCanFdSupported() && ((ChanRamData_ps->ReqTrnLen_u16 + PciOffset + 2u) <= CanTp_GetTxDl(ConnConf_pcs)))
							{
								ChanRamData_ps->PduInfo_s.SduDataPtr = &ChanRamData_ps->TxBuffer_a[PciOffset + 2];
								ChanRamData_ps->PduInfo_s.SduLength  = ChanRamData_ps->ReqTrnLen_u16;
                                Buf_pu8[PciOffset + 0] = 0x00;
								Buf_pu8[PciOffset + 1] = (uint8)ChanRamData_ps->ReqTrnLen_u16;
								TransmitLen = PciOffset + 2 + (uint8)ChanRamData_ps->ReqTrnLen_u16;
							}
							else if (CanTp_IsCanFdSupported() && (ChanRamData_ps->ReqTrnLen_u16 > 0xFFF))
							{
								ChanRamData_ps->PduInfo_s.SduDataPtr = &ChanRamData_ps->TxBuffer_a[PciOffset + 6];
								ChanRamData_ps->PduInfo_s.SduLength  = CanTp_GetTxDl(ConnConf_pcs) - (PciOffset + 6);
                                Buf_pu8[PciOffset + 0] = 0x10;
                                Buf_pu8[PciOffset + 1] = 0x00;
								Buf_pu8[PciOffset + 2] = (uint8)((uint32)ChanRamData_ps->ReqTrnLen_u16 >> 0x18u);
								Buf_pu8[PciOffset + 3] = (uint8)((uint32)ChanRamData_ps->ReqTrnLen_u16 >> 0x10u);
								Buf_pu8[PciOffset + 4] = (uint8)((uint32)ChanRamData_ps->ReqTrnLen_u16 >> 0x08u);
								Buf_pu8[PciOffset + 5] = (uint8)((uint32)ChanRamData_ps->ReqTrnLen_u16 >> 0x00u);
								TransmitLen = CanTp_GetTxDl(ConnConf_pcs);
								ChanRamData_ps->ToTNoOfCF_u16 = CanTp_GetNoOfCF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetTxDl(ConnConf_pcs));
							}
							else
							{
								ChanRamData_ps->PduInfo_s.SduDataPtr = &ChanRamData_ps->TxBuffer_a[PciOffset + 2];
								ChanRamData_ps->PduInfo_s.SduLength  = CanTp_GetTxDl(ConnConf_pcs) - (PciOffset + 2);
								Buf_pu8[PciOffset + 0] = 0x10 + (uint8)(ChanRamData_ps->ReqTrnLen_u16 >> 0x08u);
								Buf_pu8[PciOffset + 1] = (uint8)(ChanRamData_ps->ReqTrnLen_u16 >> 0x00u);
								TransmitLen = CanTp_GetTxDl(ConnConf_pcs);
								ChanRamData_ps->ToTNoOfCF_u16 = CanTp_GetNoOfCF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetTxDl(ConnConf_pcs));
							}

							/* Request Tx Buffer from PduR */
							RetValue = PduR_CanTpCopyTxData( ConnConf_pcs->NSduId,
									&(ChanRamData_ps->PduInfo_s),
									NULL_PTR,
									&(ChanRamData_ps->ApplRemBufLen)
							);

#if ( CANTP_TC != STD_OFF )
							ChanRamData_ps->TxRxIndctn_b = FALSE;
#endif

							/* Check if the return value was BUFFER_OK */
							if ( RetValue == BUFREQ_OK )
							{
								if ( ChanRamData_ps->TpState_e != CANTP_IDLE )
								{
									/* Next state if OK would be CANTP_TX_WAITFORTXCONFIRM */
									ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORTXCONFIRM;
									ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->TxBuffer_a;
								    ChanRamData_ps->PduInfo_s.SduLength = CanTp_GetCanDl(TransmitLen);

									if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF )
									{
										/* Padding is not set to CANTP_PADDINGOFF, call CANTP_MEMSET to set unused
									    	bytes with padding value  */
										if (ChanRamData_ps->PduInfo_s.SduLength < 8)
										{
											ChanRamData_ps->PduInfo_s.SduLength = 8;
										}
									}
									/* MR12 RULE 13.5 VIOLATION: The right hand expression contain inline function,which only read the value from a parameter,so due to this there is no side effects.if you are modifying this inline function,then take care of this MISRA warning violation */
									if (( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF ) || (CanTp_IsCanFdSupported()))
									{

										(void)CANTP_MEMSET (
												( ChanRamData_ps->TxBuffer_a + TransmitLen ),
												(sint32)ConnConf_pcs->PadValue_u8,
												       (ChanRamData_ps->PduInfo_s.SduLength - TransmitLen)
										);
							        }

									/* Register message for transmission with CanIf */

									StdRetVal = CanIf_Transmit( ConnConf_pcs->TxNPduId, &ChanRamData_ps->PduInfo_s );


									/* Check if CanIf accepted the request for transmission */
									if ( StdRetVal == E_OK )
									{
										ChanRamData_ps->TimerStrt_u32 = CanTp_FRT_u32;
									}
									else
									{
										if (( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->SF_FF_RetryTmr_u32 )
										{
											ChanRamData_ps->TpState_e = CANTP_IDLE;
											PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
											CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_CANIF_TX_RETRYFAIL )
										}
										else
										{
											ChanRamData_ps->retrySF_FF_b = TRUE;
											ChanRamData_ps->IntTpState_e = CANTP_TX_CANIFRETRY;
										}
									}
								}
							}
							/*  Checks if the upper layer has returned with BUFREQ_E_NOT_OK or Cs/Cr timeout occurs */
							else if ( ( RetValue != BUFREQ_E_BUSY ) ||
									( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->CsCrTo_u32 ) )

							{
								ChanRamData_ps->TpState_e = CANTP_IDLE;
								PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
								CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_PDUR_TX_NOBUFFER )

							}
							else
							{

								/* The retry for upper layer buffer will happen during the next main function cycle */
							}

							break;

						case CANTP_TX_WAITFORFC:
							/* Check if the timer has timed out */
						    /* Locks are added here to avoid the premetion or parallel execution of txconfirmation which can
                             * update the timer values */
							SchM_Enter_CanTp_LockforSingleCore();
							SchM_Enter_CanTp_LockforMultiCore();
							if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->BsBrTo_u32 )
							{
								ChanRamData_ps->TpState_e = CANTP_IDLE;
								PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_TIMEOUT_BS );
								/* A variable is used to store the Error ID so that DET APi is
								 * not called from the interrupt lock */
								ErrorId = CANTP_E_TIMEOUT_BS;
							}
							else
							{
								/* Nothing to do here */
							}
							SchM_Exit_CanTp_LockforMultiCore();
							SchM_Exit_CanTp_LockforSingleCore();
							/* Report DET Error if any */
							if ( ErrorId != 0xFF )
							{
								CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
													ErrorId = 0xFF;
							}
							else
							{
								/* No DET Error to be reported */
							}
							break;

						case CANTP_TX_WAITFORTXCONFIRM:

						    /* Locks are added here to avoid the premetion or parallel execution of txconfirmation which can
                             * update the timer values */
							SchM_Enter_CanTp_LockforSingleCore();
							SchM_Enter_CanTp_LockforMultiCore();
							if ( ChanRamData_ps->TpState_e != CANTP_IDLE)
							{
								if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->AsArTo_u32 )
								{
									ChanRamData_ps->TpState_e = CANTP_IDLE;
									/* Provide negative Tx Confirmation to Appl. */
									PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_TIMEOUT_A );
									/* A variable is used to store the Error ID so that DET APi is
									 * not called from the interrupt lock */
									ErrorId = CANTP_E_TIMEOUT_A;
								}
							}
							SchM_Exit_CanTp_LockforMultiCore();
							SchM_Exit_CanTp_LockforSingleCore();
							/* Report DET Error if any */
							if ( ErrorId != 0xFF )
							{
								CANTP_DET_ERROR( CANTP_MAINFUNCTION, ErrorId )
													ErrorId = 0xFF;
							}
							else
							{
								/* No DET Error to be reported */
							}
							break;

						case CANTP_TX_WAITFORSTMIN:

							if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > ChanRamData_ps->STmin_u32 )
							{
								/* STmin expired, switch to SEND_CF state */
								ChanRamData_ps->IntTpState_e = CANTP_TX_SENDCF;
							}
							else
							{
								/* Nothing to do here */
							}
							break;

						case CANTP_TX_CANIFRETRY:

							/* Update the information to be checked in Tx Confirmation callback */
							ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORTXCONFIRM;
							/* Register the call for CanIf Transmit */
							StdRetVal = CanIf_Transmit( ConnConf_pcs->TxNPduId, &ChanRamData_ps->PduInfo_s );

							/* Check Return Value */
							if ( StdRetVal == E_OK )
							{
								ChanRamData_ps->retrySF_FF_b = FALSE;
								/* Transmission accepted, wait for Tx Confirmation */
								/* Load the timeout register with the appropriate value */
								ChanRamData_ps->TimerStrt_u32 = CanTp_FRT_u32;
							}
							else
							{
								if( ChanRamData_ps->retrySF_FF_b != FALSE )
								{
									if( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->SF_FF_RetryTmr_u32 )
									{
										ChanRamData_ps->retrySF_FF_b = FALSE;
										ChanRamData_ps->TpState_e = CANTP_IDLE;
										PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
										CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_CANIF_TX_RETRYFAIL )
									}
									else
									{
										ChanRamData_ps->IntTpState_e = CANTP_TX_CANIFRETRY;
									}
								}
								else
								{
									/* checks if Cs/Cr timeout has occured else Retry for retransmission is done */
									if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->CsCrTo_u32 )
									{
										ChanRamData_ps->TpState_e = CANTP_IDLE;
										PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
										CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_CANIF_TX_RETRYFAIL )
									}
									else
									{
										ChanRamData_ps->IntTpState_e = CANTP_TX_CANIFRETRY;
									}
								}
							}
							break;

						case CANTP_TX_SENDCF:
						default:

							break;
						}

						/* The Internal State is checked for SENDCF */
						if ( ChanRamData_ps->IntTpState_e == CANTP_TX_SENDCF )
						{
						    RetValue = BUFREQ_OK;
							if ( ChanRamData_ps->ApplRemBufLen == 0x00 )
							{
								/* No buffer available in application. Request for more buffer */
								ChanRamData_ps->PduInfo_s.SduLength = 0x00;
								ChanRamData_ps->PduInfo_s.SduDataPtr = NULL_PTR;
								RetValue = PduR_CanTpCopyTxData (  ConnConf_pcs->NSduId,
										&(ChanRamData_ps->PduInfo_s),
										NULL_PTR,
										&ApplLen_u
								);
								if ( RetValue == BUFREQ_OK )
								{
									ChanRamData_ps->ApplRemBufLen = ApplLen_u;
									/* Either one CF length of data, or the remaining transmit buffer must
									 * be provided by PduR */
									/* MR12 RULE 13.5 VIOLATION: The right hand expression contain inline function,which only read the value from a parameter,so due to this there is no side effects.if you are modifying this inline function,then take care of this MISRA warning violation */
								    if ( ( ChanRamData_ps->ApplRemBufLen >= ( CanTp_GetTxDl(ConnConf_pcs)- CanTp_GetPciOffset(ConnConf_pcs) - 1 - ChanRamData_ps->CFFilledLength ) ) ||
										 ( ChanRamData_ps->ApplRemBufLen >= ( CanTp_GetPayloadLastCF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetTxDl(ConnConf_pcs)) - ChanRamData_ps->CFFilledLength ))
									)
									{
										/* Buffer has been provided. Continue with transmission */
									}
									else
									{
										/* No buffer available. Abort the transmission as atleast one CF length of Buffer
										 * is required to be provided by the upper layer */
										RetValue = BUFREQ_E_NOT_OK;
									}
								}
							}

							if (RetValue == BUFREQ_OK)
							{
								/* Check if this is the Last CF of the segmented transmission */
								if ( ChanRamData_ps->ToTNoOfCF_u16 != 1 )
								{
								    /* All Consecutive frames except the last one will be always fully loaded */
									CopyLen_u = CanTp_GetTxDl(ConnConf_pcs)- CanTp_GetPciOffset(ConnConf_pcs) - 1;
									TransmitLen = CanTp_GetTxDl(ConnConf_pcs);
								}
								else
								{
								    /* Payload of last Consecutive frame will be decided based on remaining bytes */
									CopyLen_u = CanTp_GetPayloadLastCF(ConnConf_pcs, ChanRamData_ps->ReqTrnLen_u16, CanTp_GetTxDl(ConnConf_pcs));
									TransmitLen = (uint8)CopyLen_u + 1u + CanTp_GetPciOffset(ConnConf_pcs);
								}

								/* Fill in values into the PduInfo Structure that will be provided to the application.
								 * PduInfo_s.SduLength already contains the number of bytes of data that are filled
								 * in the Tx Buffer from previous calls to CopyTxData */
								ChanRamData_ps->PduInfo_s.SduDataPtr = ( &(ChanRamData_ps->TxBuffer_a[CanTp_GetPciOffset(ConnConf_pcs) + 1]) + ChanRamData_ps->CFFilledLength);

								/* Check if there is sufficient buffer to copy the complete Payload of this CF*/
								if ( (uint32)( ChanRamData_ps->ApplRemBufLen + ChanRamData_ps->CFFilledLength ) < CopyLen_u)
								{
									/* This case is only reached for a PAGED BUFFER implementation, if the buffer provided
									 * does not fit exactly in the SF and following CFs
									 * The remaining buffer is first copied here and extra buffer is requested in the next main
									 * function cycle
									 * It is ensured that atleast PayloadSF_u amount of data is provided the next time. Hence,
									 * this case is not entered when the buffer is provided in the next cycle*/
									ChanRamData_ps->PduInfo_s.SduLength = ChanRamData_ps->ApplRemBufLen ;
									ChanRamData_ps->CFFilledLength = ChanRamData_ps->ApplRemBufLen ;
									CFCompFilled_b = FALSE;
								}
								else
								{
									/* The value of CFFilledLength will be NON ZERO only if the above
									 * if-condition was entered for this CF in a prior main function cycle */
									ChanRamData_ps->PduInfo_s.SduLength = ( (uint8)CopyLen_u -
											ChanRamData_ps->CFFilledLength
									);
									CFCompFilled_b = TRUE;
								}

								/* Request the application to copy specified number of bytes into the Pdu structure
								 * Use a local variable for the fourth parameter, as the remaining buffer returned
								 * from this API call is not considered*/
								RetValue = PduR_CanTpCopyTxData (  ConnConf_pcs->NSduId,
										&(ChanRamData_ps->PduInfo_s),
										NULL_PTR,
										&ApplLen_u
								);
								if (RetValue == BUFREQ_OK)
								{
									/* Update the remaining length of buffer available in the application */
									ChanRamData_ps->ApplRemBufLen = ( ChanRamData_ps->ApplRemBufLen -
											ChanRamData_ps->PduInfo_s.SduLength);
									if ( CFCompFilled_b != FALSE )
									{
										Buf_pu8 = ChanRamData_ps->TxBuffer_a;
										ChanRamData_ps->PduInfo_s.SduLength = (PduLengthType) CopyLen_u;
										if ( CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8) != CANTP_STANDARD )
										{
											*(Buf_pu8) = ConnConf_pcs->RxNSaTxNTa_u8;
											Buf_pu8++;
											(ChanRamData_ps->PduInfo_s.SduLength)++;
										}

										*(Buf_pu8) = ( CANTP_CF_HIGHNIBBLE | ChanRamData_ps->CurSeqNum_u8 );
										Buf_pu8++;
										(ChanRamData_ps->PduInfo_s.SduLength)++;

										/*Update the sequence number*/
										ChanRamData_ps->CurSeqNum_u8++;
										ChanRamData_ps->CurSeqNum_u8 = ChanRamData_ps->CurSeqNum_u8 & 0x0Fu ;

                                        ChanRamData_ps->PduInfo_s.SduLength = CanTp_GetCanDl(TransmitLen);

										if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF )
										{
											/* Padding is not set to CANTP_PADDINGOFF, call rba_BswSrv_MemSet to set unused
											bytes with padding value  */
											if (ChanRamData_ps->PduInfo_s.SduLength < 8)
											{
												ChanRamData_ps->PduInfo_s.SduLength = 8;
											}
										}
										/* MR12 RULE 13.5 VIOLATION: The right hand expression contain inline function,which only read the value from a parameter,so due to this there is no side effects.if you are modifying this inline function,then take care of this MISRA warning violation */
										if (( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF ) || CanTp_IsCanFdSupported())
										{
											(void)CANTP_MEMSET (
													( ChanRamData_ps->TxBuffer_a + TransmitLen ),
													(sint32)ConnConf_pcs->PadValue_u8,
													       (ChanRamData_ps->PduInfo_s.SduLength - TransmitLen)
											);
										}

										ChanRamData_ps->ToTNoOfCF_u16--;
										ChanRamData_ps->WtForFc_u16--;
										/* Next state if OK would be CANTP_TX_WAITFORTXCONFIRM */
										ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORTXCONFIRM;
										ChanRamData_ps->PduInfo_s.SduDataPtr = ChanRamData_ps->TxBuffer_a;
										/* Register message for transmission with CanIf */
										StdRetVal = CanIf_Transmit( ConnConf_pcs->TxNPduId, &ChanRamData_ps->PduInfo_s);

										/* Check if CanIf accepted the request for transmission */
										if ( StdRetVal == E_OK )
										{
											ChanRamData_ps->TimerStrt_u32 = CanTp_FRT_u32;
										}
										else
										{
											ChanRamData_ps->IntTpState_e = CANTP_TX_CANIFRETRY;
										}
									}
									else
									{
										/* The CF is not completely filled. Come back to this state in next main function
										 * cycle if N_Cs has not expired */
										if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->CsCrTo_u32 )
										{
											ChanRamData_ps->TpState_e = CANTP_IDLE;
											PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
											CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_TIMEOUT_CS )
										}
										else
										{
											/* Nothing to do here */
										}
									}
								}
								else
								{
									/* PduR has committed buffer, but not been able to copy the data . hence, abort the transmission */
									ChanRamData_ps->TpState_e = CANTP_IDLE;
									PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
									CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_TXBUFFER_COPYFAIL )
								}
							}

							else if (RetValue == BUFREQ_E_BUSY)
							{
								/* The Buffer is temporarily not available. Come back to this state in next main function
								 * cycle if N_Cs has not expired */
								if ( ( CanTp_FRT_u32 - ChanRamData_ps->TimerStrt_u32 ) > TimingsConf_pcs->CsCrTo_u32 )
								{
									ChanRamData_ps->TpState_e = CANTP_IDLE;
									PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
									CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_TIMEOUT_CS )
								}
								else
								{
									/* Nothing to do here */
								}
							}
							else
							{
								/* The Buffer is not available, so abort the transmission */
								ChanRamData_ps->TpState_e = CANTP_IDLE;
								PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_NOT_OK );
								CANTP_DET_ERROR( CANTP_MAINFUNCTION, CANTP_E_PDUR_TX_NOBUFFER )
							}
						}
					}
#endif
				else
				{
					/* Nothing to do here */
				}
			/* Increment the Channel Ram Data pointer to point the same to the next Channel */
			ChanRamData_ps++;

		}
	}
	else
	{
		/* CanTp Modules is not yet initialised */
	}
						}

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 3     14.07.2015 WUG3ABT
 *   Checkout by wug3abt
 * 
 * AR40.10.0.0; 2     10.07.2015 CLH2SI
 *   CSCRM00938605
 * 
 * AR40.10.0.0; 1     02.07.2015 PMJ3KOR
 *   CSCRM00784616
 * 
 * AR40.10.0.0; 0     29.05.2015 DDO5KOR
 *   CSCRM00671514_CanFD_Feature_Verified_by_Koegel Udo
 * 
 * AR40.9.0.0; 1     18.11.2014 DDO5KOR
 *   CSCRM00723077
 * 
 * AR40.9.0.0; 0     17.09.2014 PJR4KOR
 *   CSCRM00716299
 * 
 * AR40.8.0.0; 4     28.07.2014 NAL2KOR
 *   CSCRM00666286
 * 
 * AR40.8.0.0; 3     17.06.2014 NAL2KOR
 *   CSCRM00657975
 * 
 * AR40.8.0.0; 2     17.06.2014 NAL2KOR
 *   CSCRM00677812
 * 
 * AR40.8.0.0; 1     20.02.2014 NAL2KOR
 *   CSCRM00616392_CanTpMem_xxxFunctions
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

