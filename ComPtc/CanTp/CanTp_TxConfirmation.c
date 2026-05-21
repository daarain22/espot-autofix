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
 * $Name______:CanTp_TxConfirmation$
 * $Variant___:AR40.10.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#include "PduR_CanTp.h"
#include "CanTp_Priv.h"
#include "CanIf.h"

/**
 **************************************************************************************************
 * CanTp_TxConfirmation - Call-back function provided to CanIf for indicating successful transmission
 *
 * \param           CanTpTxPduId - Tx N-Sdu Id of Tx Connection associated with that N-Sdu.
 *
 * \retval          void
 *
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"


FUNC( void, CANTP_CODE ) CanTp_TxConfirmation ( VAR( PduIdType, AUTOMATIC ) CanTpTxPduId )
{
#if ( CANTP_TX_PDU_NUM > 0)
#if ( CANTP_OSTIMER_USE != FALSE )
	VAR( Std_ReturnType, AUTOMATIC )                            Status;
	VAR( uint32, AUTOMATIC )                                	CurrTick_u32;
#endif

#if ( CANTP_TX_BURST_MODE != CANTP_OFF )
	VAR( PduLengthType, AUTOMATIC )                             ApplLen_u;
	VAR( boolean, AUTOMATIC )                                   TxToCanIf_b;
	VAR( Std_ReturnType, AUTOMATIC )                            StdRetVal;
	VAR( BufReq_ReturnType, AUTOMATIC )                         RetValue;
	VAR( uint8_least, AUTOMATIC )                               PayloadSF_u;
	VAR( uint8_least, AUTOMATIC )                               CopyLen_u;
	P2VAR( uint8, AUTOMATIC, CANTP_APPL_DATA )                  Buf_pu8;
#endif

	VAR( uint32, AUTOMATIC )                                	FRT_u32;
	VAR( uint8, AUTOMATIC )                            			ErrorId;
	P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA )    ChanRamData_ps;
	P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;


	/* Initialise the DET Error to default value */
	ErrorId = 0xFF;

	/* The check for the confirmation id is done because the confirmation id(CanTpTxPduId)generates the total no of channels configured as only one connection can be active */
	if ( ( CanTpTxPduId < CANTP_CONNCHAN_NUM ) && ( CanTp_MainState == CANTP_ON ) )
	{
		/* These locks are required as the timers can be accessed in parallel in Multicore systems and
		 * The value updation of CanTp_PrevTick_u32 may be affected in the single core systems	 */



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
			CANTP_DET_ERROR( CANTP_TXCONFIRMATION, CANTP_E_OSTIMER_FAILURE )
		}
#else
		/* Update timer value with the global variable which is updated in CanTp main function cycle */
		FRT_u32 = CanTp_FRT_u32;
#endif


#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
		ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ( CanTpTxPduId * 2 );
#else
		ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + CanTpTxPduId;
#endif
		ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + (ChanRamData_ps->ActConn_u8);
		/*  The variables are initialized only if the Burst Mode is enabled */
#if ( CANTP_TX_BURST_MODE != CANTP_OFF )
		TxToCanIf_b = FALSE;
		PayloadSF_u = 0;
		CopyLen_u = 0;
#endif

		/* In multicore systems the main function context and the txconfirmation context can run in parallel this may lead to race conditions in
		 * variables access and to avoid we introduced the locks, the single core system is also affected because an interrupt may affect the working
		 * of the timing checks and state changes in main function and to avoid the interrupting by rxindication when polling is enabled for txconfirmation */

		SchM_Enter_CanTp_LockforMultiCore();
		SchM_Enter_CanTp_LockforSingleCore();
#if( CANTP_RXCONN_NUM > 0)
		if (
				( ChanRamData_ps->TpState_e == CANTP_RECEPTION ) &&
				( ChanRamData_ps->IntTpState_e == CANTP_RX_WAITFORTXCONFIRM ) &&
				( ChanRamData_ps->Error_u8 == CANTP_NO_ERROR )
		)
		{
#if ( CANTP_OSTIMER_USE != FALSE )
			CanTp_FRT_u32 = FRT_u32;
			CanTp_PrevTick_u32 = CurrTick_u32;
#endif
			ChanRamData_ps->TimerStrt_u32 = FRT_u32;

			if ( ChanRamData_ps->FlowStatus_e == CANTP_FC_CTS )
			{
				/* Receive further CFs */
				ChanRamData_ps->IntTpState_e = CANTP_RX_PCF;
			}
			else if ( ChanRamData_ps->FlowStatus_e ==  CANTP_FC_WT )
			{
				if ( ChanRamData_ps->ToTNoOfCF_u16 != 0 )

				{
					ChanRamData_ps->IntTpState_e = CANTP_RX_PCF;
				}
				else
				{
					ChanRamData_ps->FlowStatus_e =  CANTP_FC_UNDEFINED;
					ChanRamData_ps->IntTpState_e = CANTP_RX_REQUESTRECEIVED;
				}
			}
			else
			{
				ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + (ChanRamData_ps->ActConn_u8);

				ChanRamData_ps->TpState_e = CANTP_IDLE;
				/* Provide a Rx Indication to the current reception indicating no buffer provided */
				PduR_CanTpRxIndication( ConnConf_pcs->NSduId, NTFRSLT_E_NO_BUFFER );
				/* A variable is used to store the Error ID so that DET APi is
				 * not called from the interrupt lock */
				ErrorId = CANTP_E_FC_OVFLW;
			}
		}
		else

		{

#endif


#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
			/* Each Channel in FULLDUPLEX has two separate structs (Rx and Tx), to parse the Tx from Rx add 1 */
			ChanRamData_ps++;
#endif

			if (( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION ) &&
					( ChanRamData_ps->IntTpState_e == CANTP_TX_WAITFORTXCONFIRM ) &&
					(ChanRamData_ps->Error_u8 == CANTP_NO_ERROR))
			{

				ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + (ChanRamData_ps->ActConn_u8);

#if ( CANTP_OSTIMER_USE != FALSE )
				CanTp_FRT_u32 = FRT_u32;
				CanTp_PrevTick_u32 = CurrTick_u32;
#endif
				ChanRamData_ps->TimerStrt_u32 = FRT_u32;

				if ( ChanRamData_ps->ToTNoOfCF_u16 != 0 )
				{
					if ( ChanRamData_ps->WtForFc_u16 != 0 )
					{
						/* The length of data filled in CF to be transmitted is reset to 0x00 */
						ChanRamData_ps->CFFilledLength = 0x00;
						if ( ChanRamData_ps->STmin_u32 == 0u )
						{

							/* STmin configured is zero, send CF in the next proc */
							ChanRamData_ps->IntTpState_e = CANTP_TX_SENDCF;
						}
						else
						{
							/* STmin configured is not zero, so validate STmin expiration in next proc */
							ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORSTMIN;
						}
					}

					else
					{
#if ( CANTP_FC_ACTIVATION == CANTP_OFF	)
						/* Check if FC is expected for this connection */
						if (ConnConf_pcs->FCSupported_b == FALSE)
						{
							/* This line of code is only reached after transmission of FF, for a
							 * connection in which FC is not supported. */

							/* All CFs have to be transmitted */
							ChanRamData_ps->WtForFc_u16 = ChanRamData_ps->ToTNoOfCF_u16;
							/* Get the configured value of STMin */
							ChanRamData_ps->STmin_u32 = ConnConf_pcs->STminNoFC_u32;
							/* The length of data filled in CF to be transmitted is reset to 0x00 */
							ChanRamData_ps->CFFilledLength = 0x00;
							if ( ChanRamData_ps->STmin_u32 == 0u )
							{
								/* STmin configured is zero, send CF in the next proc */
								ChanRamData_ps->IntTpState_e = CANTP_TX_SENDCF;
							}
							else
							{
								/* STmin configured is not zero, so validate STmin expiration in next proc */
								ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORSTMIN;
							}
						}
						else
						{
							/* All CFs in this block have been sent, receiver shall send FC now */
							ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORFC;
						}
#else
						/* All CFs in this block have been sent, receiver shall send FC now */
						ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORFC;
#endif
					}
					/*  If the TxBurstMode is active then the CFs are send from the TxConfirmation itself */
#if ( CANTP_TX_BURST_MODE != CANTP_OFF )

					if( ChanRamData_ps->IntTpState_e == CANTP_TX_SENDCF )
					{
						PayloadSF_u = CANTP_SF_MAXLEN - CANTP_GETADDRFMT(ConnConf_pcs->AddrFmt_u8);
						/*  If the CF is not the last one then the length will be that of Single Frame else it will be depend on the total transmission length  */
						if ( ChanRamData_ps->ToTNoOfCF_u16 != 1u )
						{
							CopyLen_u =  PayloadSF_u;
						}

						else
						{
							CopyLen_u = (uint8_least)(
									(ChanRamData_ps->ReqTrnLen_u16 % PayloadSF_u ) + 1u
							);
						}
						/* If the Appl Buffer is available then the data is send from TxConfirmation else from the main function */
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

							/* Padding is not set to CANTP_PADDINGOFF, call rba_BswSrv_MemSet to set unused bytes with padding value  */
							if ( CANTP_GETPADACT(ConnConf_pcs->PadAct_e) != CANTP_PADDINGOFF )
							{
								(void)CANTP_MEMSET(                                                                               \
								                  (ChanRamData_ps->TxBuffer_a + ChanRamData_ps->PduInfo_s.SduLength),       \
										          (sint32)ConnConf_pcs->PadValue_u8,                                        \
										          (CANTP_MAXDLCLEN - ChanRamData_ps->PduInfo_s.SduLength)                   \
										         );
							}

							ChanRamData_ps->IntTpState_e = CANTP_TX_WAITFORTXCONFIRM;
							/* The transmit to canif flag is set, once the PCI information and PADDING information are added to the Buf_pu8,
							 * the transmission of the data to canif happens after the interrupt lock */
							TxToCanIf_b = TRUE;
						}
					}

#endif
				}
				else
				{

					ChanRamData_ps->TpState_e = CANTP_IDLE;
					/* If the transmit cancellation is enabled then the txCancel_b is checked before the PduR_CanTpTxConfirmation is called */
#if ( CANTP_TC != STD_OFF )
					if ( ChanRamData_ps->TxCancel_b == FALSE )
					{
						PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_OK );
					}
					else
					{
						/* The Transmit Cancellation request has occurred on this connection after the transmission is completed so a negative notification is send to the PduR */
						PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_E_CANCELATION_NOT_OK );
					}

#else
					PduR_CanTpTxConfirmation( ConnConf_pcs->NSduId, NTFRSLT_OK );
#endif
				}

			}
			else
			{
				/* Unexpected Confirmation reported to CanTp */
				/* A variable is used to store the Error ID so that DET APi is
				 * not called from the interrupt lock */
				ErrorId = CANTP_E_UNEXPECTED_FUNCTIONCALL;
			}

#if ( CANTP_RXCONN_NUM > 0 )
		}
#endif
		SchM_Exit_CanTp_LockforSingleCore();
		SchM_Exit_CanTp_LockforMultiCore();
		/* If any error has occurred a Det Error shall be reported */
		if( ErrorId != 0xFF )
		{
			CANTP_DET_ERROR( CANTP_TXCONFIRMATION, ErrorId )
		}
		else
		{

#if( CANTP_TX_BURST_MODE != CANTP_OFF )
			if( TxToCanIf_b != FALSE )
			{
#if ( CANTP_TC != STD_OFF )

				if( ChanRamData_ps->TxCancel_b == FALSE )
					/* The Cancel Transmit flag is checked */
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

	}
	else
	{

		if ( CanTpTxPduId >= CANTP_CONNCHAN_NUM )
		{
			/* Invalid Transmit Confirmation as the Tx N-PDU Id is greater than the maximum supported value */
			CANTP_DET_ERROR( CANTP_TXCONFIRMATION, CANTP_E_INVALID_TX_ID )
		}
		if ( CanTp_MainState != CANTP_ON )
		{
			/* CanTp is not initialized */
			CANTP_DET_ERROR( CANTP_TXCONFIRMATION, CANTP_E_UNINIT )
		}

	}
#else
	/* Unused variables */
	(void)CanTpTxPduId;
#endif
}

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 1     14.07.2015 WUG3ABT
 *   Checkout by wug3abt
 * 
 * AR40.10.0.0; 0     02.07.2015 PMJ3KOR
 *   CSCRM00784616
 * 
 * AR40.9.0.0; 2     24.12.2014 SMS8KOR
 *   CSCRM0759012
 * 
 * AR40.9.0.0; 1     17.11.2014 DDO5KOR
 *   CSCRM00733154
 * 
 * AR40.9.0.0; 0     17.09.2014 PJR4KOR
 *   CSCRM00716299
 * 
 * AR40.8.0.0; 2     28.07.2014 NAL2KOR
 *   CSCRM00666286
 * 
 * AR40.8.0.0; 1     17.06.2014 NAL2KOR
 *   CSCRM00657975
 * 
 * AR40.8.0.0; 0     20.02.2014 NAL2KOR
 *   Memxxxfns
 * 
 * AR40.7.0.0; 7     20.02.2014 NAL2KOR
 *   CSCRM00616392_CanTpMem_xxxFunctions
 * 
 * AR40.7.0.0; 6     21.11.2013 VEU2COB
 *   CSCRM00533938
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

