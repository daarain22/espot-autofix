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
* $Name______:CanTp_ChangeParameter$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "CanTp_Priv.h"

/**
 **************************************************************************************************
 * CanTp_ChangeParameterRequest - API provided to PduR to change parameters of Rx N-Sdu (STmin)
 *
 * \param           CanTpRxNSduId       - Rx N-Sdu Id of Rx Connection on which STmin is to be changed
 * \param           CanTpParameterValue - Value of the new STmin value
 *
 * \retval          void
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

FUNC( Std_ReturnType, CANTP_CODE ) CanTp_ChangeParameter (
															VAR( PduIdType, AUTOMATIC ) CanTpRxNSduId,
															VAR( TPParameterType, AUTOMATIC )CanTpParameter,
															VAR( uint16, AUTOMATIC ) CanTpParameterValue
														 )
{
#if (( CANTP_CHANGEPARAMETERREQUEST != STD_OFF ) && (CANTP_RXCONN_NUM > 0))
    VAR( uint16_least, AUTOMATIC )                              ConnIdx_u;
    P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;
	P2VAR( CanTp_ChanRamData_t, AUTOMATIC, CANTP_APPL_DATA )    ChanRamData_ps;
	VAR( Std_ReturnType, AUTOMATIC )                            RetVal;
    VAR( uint8, AUTOMATIC )                           			ErrorId;

    ErrorId = 0xFF;
	RetVal = E_NOT_OK;

    /* Initialise the Connection to the first Rx Connection */
    ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + CANTP_TXCONN_NUM;

	if ( CanTp_MainState != CANTP_OFF )
	{
    /* Search through all the Rx Connections to find a match */
	    for ( ConnIdx_u = 0 ; ConnIdx_u < ( CANTP_CONN_NUM - CANTP_TXCONN_NUM ) ; ConnIdx_u++ )
	    {
	        /* Check if the RxNSduId with which this API is invoked is the NSduId of this Rx Connection */
	        if ( ConnConf_pcs->NSduId == CanTpRxNSduId )
	        {


	#if ( CANTP_CHANNELMODE == CANTP_FULLDUPLEX )
					ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ( ConnConf_pcs->ChanIdx_u8 * 2 )
	                                                                           + CANTP_RX_CHANNEL;
	#else
					ChanRamData_ps = CanTp_ConfigParam_pcs->ChanRamData_ps + ConnConf_pcs->ChanIdx_u8;
	#endif
					/* The interrupt locks are required here to ensure that the state is not changed to REQUESTRECEIVED
					 * within CanTp_RxIndication, during the execution of this API*/
		        	SchM_Enter_CanTp_LockforSingleCore();
		        	SchM_Enter_CanTp_LockforMultiCore();
					if ( ( ChanRamData_ps->ActConn_u8 == ( ConnIdx_u + CANTP_TXCONN_NUM ) ) &&
						 ( ChanRamData_ps->TpState_e == CANTP_RECEPTION )
					   )
					{
						/*The connection is already in reception. Therefore the parameter value cannot be changed.
						 The variable RetVal is already set to E_NOT_OK*/
						/* A variable is used to store the Error ID so that DET APi is
						 * not called from the interrupt lock */
						ErrorId = CANTP_E_CONDITIONSNOTCORRECT;
					}
					else
					{
						if (
							 ( CanTpParameter == STMIN ) &&
							 (
							   ( CanTpParameterValue <= 0x7F ) ||
							   ( ( CanTpParameterValue >= 0xF1 ) && ( CanTpParameterValue <= 0xF9 ) )
							 )
						   )
						{
							CanTp_STmin_au8[ConnIdx_u] = (uint8) CanTpParameterValue;
							RetVal = E_OK;
						}
						else if (
								  ( CanTpParameter == BS ) &&
								  ( CanTpParameterValue <= 0xFF )
								)
						{
							CanTp_BS_au8[ConnIdx_u] = (uint8) CanTpParameterValue;
							RetVal = E_OK;
						}
						else if ( (CanTpParameter != BS) && (CanTpParameter != STMIN) )
						{
							/*The parameter passed is not STMIN or BS. Request is rejected.
							The variable RetVal is already set to E_NOT_OK*/
							/* A variable is used to store the Error ID so that DET APi is
							 * not called from the interrupt lock */
							ErrorId = CANTP_E_INVALID_PARAM;
						}
						else
						{
							/*The parameter value passed is out of bounds. Request is rejected.
							The variable RetVal is already set to E_NOT_OK*/
							/* A variable is used to store the Error ID so that DET APi is
							 * not called from the interrupt lock */
							ErrorId = CANTP_E_INVALID_VALUE;
						}
					}
					SchM_Exit_CanTp_LockforMultiCore();
					SchM_Exit_CanTp_LockforSingleCore();



					/* Report DET Error if any */
					if ( ErrorId != 0xFF )
					{
						CANTP_DET_ERROR( CANTP_CHANGEPARAMETER, ErrorId )
					}
					else
					{
						/* No DET Error to be reported */
					}
				break;
	        }
	        else
	        {
				/*Connection is not found yet. Check next connection*/
	        }
	        ConnConf_pcs++;
	    }
		if ( ConnIdx_u == ( CANTP_CONN_NUM - CANTP_TXCONN_NUM ) )
		{
			/*The connection corresponding to the requested RxSduId is not found.
			  Request is rejected. The variable RetVal is already set to E_NOT_OK*/
			  CANTP_DET_ERROR( CANTP_CHANGEPARAMETER, CANTP_E_INVALID_RX_ID)
		}
	}
	else
	{
		/*CanTp is not initialised. Request is rejected.
		The variable RetVal is already set to E_NOT_OK*/
		CANTP_DET_ERROR( CANTP_CHANGEPARAMETER, CANTP_E_UNINIT )
	}


	return(RetVal);
#else
    /* Unused variables */
	(void)CanTpRxNSduId;
	(void)CanTpParameter;
	(void)CanTpParameterValue;
	return(E_NOT_OK);
#endif
}

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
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
* AR40.6.0.0; 1     22.05.2013 NAL2KOR
*   Merge CanTp Changes from GIT to eASEE BASD
* 
* AR40.6.0.0; 0     15.04.2013 NAL2KOR
*   CSCRM00400697_CanTpDetErrorEnhancement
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

