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
* $Name______:CanTp_Transmit$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "CanTp_Priv.h"

/**
 **************************************************************************************************
 * CanTp_Transmit - API provided to PduR to register transmission of a Pdu
 *
 * \param           CanTpTxSduId - Tx N-Sdu Id of Tx Connection associated with that N-Sdu
 * \param           CanTpTxInfoPtr - Pointer to Pdu Info Structure which contains the total length for transmission
 *
 * \retval          Std_ReturnType - E_OK: if the request is accepted
 *                                   E_NOT_OK: if the request is not accepted
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"


FUNC( Std_ReturnType, CANTP_CODE ) CanTp_Transmit(
                                                   VAR( PduIdType, AUTOMATIC )                       CanTpTxSduId,
                                                   P2CONST( PduInfoType, AUTOMATIC, CANTP_APPL_DATA) CanTpTxInfoPtr
                                                 )
{
#if( CANTP_TXCONN_NUM > 0 )
    VAR( uint16_least, AUTOMATIC )                              MaxLen_u;
    VAR( Std_ReturnType, AUTOMATIC )                            RetVal;
#if ( CANTP_OSTIMER_USE != FALSE )
    VAR( Std_ReturnType, AUTOMATIC )                            Status;
    VAR( uint32, AUTOMATIC )                                	CurrTick_u32;
#endif
    VAR( uint32, AUTOMATIC )                                	FRT_u32;
    P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;
    P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA )    ChanRamData_ps;

    RetVal = E_NOT_OK;

    /* Check if all the below conditions are satisfied:
    1. CanTp Main State is CANTP_ON
    2. Tx N Sdu Id passed by PduR is within limits
    3. Info Ptr is not passed as a NULL pointer
    4. Sdu Length is not equal to zero */
    if (
            ( CanTp_MainState == CANTP_ON )     &&
            ( CanTpTxSduId < CANTP_TXCONN_NUM ) &&
            ( CanTpTxInfoPtr != NULL_PTR )      &&
            ( CanTpTxInfoPtr->SduLength != 0 )
       )
    {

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
        	CANTP_DET_ERROR( CANTP_TRANSMIT, CANTP_E_OSTIMER_FAILURE )

        }
#else
        /* Update timer value with the global variable which is updated in CanTp main function cycle */
        FRT_u32 = CanTp_FRT_u32;
#endif


        /* Initialise the Connection and Ram Data Structure for the Connection and Channel respectively */
        ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + CanTpTxSduId;
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
		/* Initialize the Ram Data Structure to point the Channel Data of that Channel's Tx Structure */
		ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ( ConnConf_pcs->ChanIdx_u8 * 2 ) + CANTP_TX_CHANNEL;
#else
		ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ConnConf_pcs->ChanIdx_u8;
#endif
        /* Minimum length request check has passed */
        /* Only Single Frame allowed in Functional Addressing Format */
        if ( ConnConf_pcs->CommTyp_e != CANTP_PHYSICAL )
        {
            /* Functional */
            MaxLen_u = CanTp_GetPayloadSF(ConnConf_pcs, CanTp_GetTxDl(ConnConf_pcs));
        }
        else
        {
			if (CanTp_IsCanFdSupported())
			{
				MaxLen_u = CANTP_CANFD_MAXPAYLOAD;
			}
			else
			{
				/* Physical - upto 4095 bytes of transmit payload supported */
				MaxLen_u = CANTP_MAXPAYLOAD;
			}
        }

        /* If received transmit request satisfies the maximum length criteria */
        if ( CanTpTxInfoPtr->SduLength <= MaxLen_u )
        {
            /* Suppress interrupts as state change of the main Tx Channel State is performed here and
             * also to avoid interrupting by the main function when CanTp is configured in a lesser ProC than the PduR ProC */
            SchM_Enter_CanTp_LockforSingleCore();
            SchM_Enter_CanTp_LockforMultiCore();
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
            if ( ChanRamData_ps->TpState_e == CANTP_IDLE )
#else
		/* Accept the new request for transmission in IDLE state */
		if (( ChanRamData_ps->TpState_e == CANTP_IDLE ) && ( ChanRamData_ps->NewRxPdu_b == FALSE ))
#endif
            {
                /* Set Active Connection to this Conncetion */
                ChanRamData_ps->ActConn_u8 = CanTpTxSduId;
                /* Update the Requested Transfer Length */
                ChanRamData_ps->ReqTrnLen_u16 = CanTpTxInfoPtr->SduLength;
                /* Start monitoring CS Timer */
#if( CANTP_OSTIMER_USE != FALSE )
                CanTp_FRT_u32 = FRT_u32;
    			CanTp_PrevTick_u32 = CurrTick_u32;
#endif
                ChanRamData_ps->TimerStrt_u32 = FRT_u32;
#if ( CANTP_TC != STD_OFF )
                /* Set the Tx Request flag which shall be reset with Provide Tx Buffer call */
                ChanRamData_ps->TxRxIndctn_b = TRUE;
#endif
                /* Invalid STmin to denote that 1st FC-CTS is not received, shall be set after rx of 1st FC-CTS */
                ChanRamData_ps->STmin_u32 = CANTP_INVALID_STMIN;
				/* Clear Error Flag for Unexpected Pdu Indication*/
				ChanRamData_ps->Error_u8 = CANTP_NO_ERROR;
#if ( CANTP_TC != STD_OFF )

                /* Reset cancel transmit flag */
                ChanRamData_ps->TxCancel_b = FALSE;

#endif
                ChanRamData_ps->retrySF_FF_b = FALSE;
                /* Set Internal State of Tp to TRANSMIT REQUEST */
                ChanRamData_ps->IntTpState_e = CANTP_TX_TRANSMITREQUEST;
                /* Set Main State of Tp to Transmission */
                ChanRamData_ps->TpState_e = CANTP_TRANSMISSION;
                /* Set Return Value to E_OK */
                RetVal = E_OK;
            }
            else
            {
                /* Channel is not in IDLE state and thus cannot entertain this request */
            }

            /* Enable Interrupts */
            SchM_Exit_CanTp_LockforMultiCore();
            SchM_Exit_CanTp_LockforSingleCore();
        }
        else
        {
            /* Maximum acceptable length for transmission failed */
            if ( ConnConf_pcs->CommTyp_e != CANTP_PHYSICAL )
            {
                /* TA Type is Functional and the length is more that a segmented transmission may be required */
                CANTP_DET_ERROR( CANTP_TRANSMIT, CANTP_E_INVALID_TATYPE )
            }
            else
            {
                /* More than the possible transmit length mentioned by ISO for a physical connection */
                CANTP_DET_ERROR( CANTP_TRANSMIT, CANTP_E_INVALID_TX_LENGTH )
            }
        }
    }
    else
    {
        if ( CanTp_MainState != CANTP_ON )
        {
            /* CanTp State is not in CANTP_ON */
            CANTP_DET_ERROR( CANTP_TRANSMIT, CANTP_E_UNINIT )
        }
        if ( CanTpTxInfoPtr == NULL_PTR )
        {
            /* CanTpTxInfoPtr is NULL_PTR, thus Length cannot be determined */
            CANTP_DET_ERROR( CANTP_TRANSMIT, CANTP_E_PARAM_CONFIG )
        }
        else
        {
            /* CanTpTxInfoPtr is not NULL_PTR */
            if ( CanTpTxInfoPtr->SduLength == 0 )
            {
                CANTP_DET_ERROR( CANTP_TRANSMIT, CANTP_E_INVALID_TX_LENGTH )
            }
        }

        if ( CanTpTxSduId >= CANTP_TXCONN_NUM )
        {
            /* Tx N-Sdu Id received is not supported by CanTp or Length is equal to Zero */
            CANTP_DET_ERROR( CANTP_TRANSMIT, CANTP_E_INVALID_TX_ID )
        }
    }

    return(RetVal);

#else
    (void)CanTpTxSduId;
    (void)CanTpTxInfoPtr;
     return (E_NOT_OK);
#endif
}

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     29.05.2015 DDO5KOR
*   CSCRM00671514_CanFD_Feature_Verified_by_Koegel Udo
* 
* AR40.9.0.0; 2     20.01.2015 WUG3ABT
*   CSCRM00771608
* 
* AR40.9.0.0; 1     24.12.2014 SMS8KOR
*   CSCRM0759012
* 
* AR40.9.0.0; 0     17.11.2014 DDO5KOR
*   CSCRM00733154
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
* AR40.8.0.0; 1     17.03.2014 PMJ3KOR
*   CSCRM00620467
* 
* AR40.8.0.0; 0     17.01.2014 NAL2KOR
*   CSCRM00530599_CanTpCanIfRetry
* 
* AR40.7.0.0; 6     21.11.2013 VEU2COB
*   CSCRM00533938
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

