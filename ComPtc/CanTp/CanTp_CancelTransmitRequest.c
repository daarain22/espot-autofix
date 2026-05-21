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
* $Name______:CanTp_CancelTransmitRequest$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "CanTp_Priv.h"

/**
 **************************************************************************************************
 * CanTp_CancelTransmitRequest - API provided to PduR to cancel on-going transmission of a Sdu
 *
 * \param           CanTpTxSduId      - Tx N-Sdu Id of Tx Connection on which the transmission is to be cancelled
 * \param           CanTpCancelReason -
 *
 * \retval          Std_ReturnType - E_OK: cancel transmit request is accepted
 *                                   E_NOT_OK: cancel transmit request is not accepted
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

FUNC( Std_ReturnType, CANTP_CODE ) CanTp_CancelTransmitRequest (
                                                              VAR( PduIdType, AUTOMATIC ) CanTpTxSduId
                                                               )
{
#if (( CANTP_TC != STD_OFF ) && ( CANTP_TXCONN_NUM > 0 ))
    VAR( Std_ReturnType, AUTOMATIC )                            RetVal;
    P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;
    P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA )    ChanRamData_ps;
    VAR( uint8, AUTOMATIC )                            			ErrorId;

    ErrorId = 0xFF;
    RetVal = E_NOT_OK;

    /* Check if below conditions are satisfied:
    1. CanTp Main State is CANTP_ON
    2. Check for valid N-SDU Id */
    if ( ( CanTp_MainState != CANTP_OFF ) && ( CanTpTxSduId < CANTP_TXCONN_NUM ) )
    {
    	/* Initialise the Connection and Ram Data Structure for the Connection and Channel respectively */
    	ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + CanTpTxSduId;
    	if(ConnConf_pcs->TCEnable_b != FALSE )
    	{
#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
    		ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ( ConnConf_pcs->ChanIdx_u8 * 2 ) + CANTP_TX_CHANNEL;
#else
    		ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ConnConf_pcs->ChanIdx_u8;
#endif

    		/* this is common lock is to avoid parallel execution of this api with RxIndication,txconfirmation and main function.
             * this lock applies for both single and multicore usecases*/
    		SchM_Enter_CanTp_LockforSingleCore();
			SchM_Enter_CanTp_LockforMultiCore();
    		if  ( ( ChanRamData_ps->TpState_e == CANTP_TRANSMISSION ) && ( ChanRamData_ps->Error_u8 == CANTP_NO_ERROR ) )
    		{
    			/* Channel state is Transmission, accept the cancel transmit request */
    			ChanRamData_ps->TxCancel_b = TRUE;
    			RetVal = E_OK;
    		}
    		else
    		{
    			/* CanTp Cancel Transmit Request should be only accepted if CanTp Channel State is TRANSMISSION */
    			/* A variable is used to store the Error ID so that DET APi is
    			 * not called from the interrupt lock */
    			ErrorId = CANTP_E_CONDITIONSNOTCORRECT;
    		}
    		SchM_Exit_CanTp_LockforMultiCore();
    		SchM_Exit_CanTp_LockforSingleCore();
    		/* Report DET Error if any */
    		if ( ErrorId != 0xFF )
    		{
    			CANTP_DET_ERROR( CANTP_CANCELTRANSMITREQUEST, ErrorId )
    		}
    		else
    		{
    			/* No DET Error to be reported */
    		}
    	}
    	else
    	{
    		CANTP_DET_ERROR( CANTP_CANCELTRANSMITREQUEST, CANTP_E_CANCEL_NOTSUPPORTED )
    	}
    }
    else
    {
        if ( CanTp_MainState == CANTP_OFF )

        {
            /* CanTp is not initialised */
            CANTP_DET_ERROR( CANTP_CANCELTRANSMITREQUEST, CANTP_E_UNINIT )
        }

        if ( CanTpTxSduId >= CANTP_TXCONN_NUM )
        {
            /* Tx N-Sdu Id received is not supported by CanTp */
            CANTP_DET_ERROR( CANTP_CANCELTRANSMITREQUEST, CANTP_E_INVALID_TX_ID )
        }
    }

    return (RetVal);
#else
    /* Unused variables */
    (void)CanTpTxSduId;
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
* AR40.10.0.0; 0     02.07.2015 PMJ3KOR
*   CSCRM00784616
* 
* AR40.7.0.0; 4     21.11.2013 VEU2COB
*   CSCRM00533938
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     12.11.2013 PMJ3KOR
*   CSCRM00560860
* 
* AR40.7.0.0; 1     19.09.2013 NAL2KOR
*   CSCRM00530613_CanTpIndividualRxTx
* 
* AR40.7.0.0; 0     31.07.2013 NAL2KOR
*   CSCRM00545006_COMASSO_Changes
* 
* AR40.6.0.0; 0     11.07.2013 VEU2COB
*   The file CanTp_CancelTransmitRequest was affected by errata 3581. The fix 
*   for the bug was done with CSCRM00547408 in CanTp_Priv.h
*   This re check in of the file is only to clear the buggy attribute of this 
*   file
* 
* AR40.5.0.0; 2     21.05.2013 NAL2KOR
*   CSCRM00358534_CanTpTxPerConn
* 
* AR40.5.0.0; 1     01.01.2013 AMN2KOR
*   Updated for removal of MISRA (QAC) - Use-case DET Enabled
* 
* AR40.5.0.0; 0     05.11.2012 AMN2KOR
*   Updated for CSCRM00450841
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

