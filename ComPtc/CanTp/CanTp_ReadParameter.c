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
* $Name______:CanTp_ReadParameter$
* $Variant___:AR40.7.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#include "CanTp_Priv.h"

/**
 **************************************************************************************************
 * CanTp_GetParameterValue - API provided to PduR to read parameter of Rx N-Sdu (STmin)
 *
 * \param           CanTpRxNSduId     - Rx N-Sdu Id of Rx Connection on which the parameter is to be read
 * \param           CanTp_ParameterValueType - pointer to which the CanTp shall copy the value of parameter
 *
 * \retval          Std_ReturnType - E_OK: request is accepted
 *                                   E_NOT_OK: request is not accepted
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"


FUNC( Std_ReturnType, CANTP_CODE ) CanTp_ReadParameter (
														VAR( PduIdType, AUTOMATIC ) CanTpRxNSduId,
														VAR( TPParameterType, AUTOMATIC ) CanTpParameter,
														P2VAR( uint16, AUTOMATIC, CANTP_APPL_DATA ) CanTpParameterValue
													   )
{
#if (( CANTP_CHANGEPARAMETERREQUEST != STD_OFF ) && (CANTP_RXCONN_NUM > 0))
    VAR( uint16_least, AUTOMATIC )                              ConnIdx_u;
    VAR( Std_ReturnType, AUTOMATIC )                            RetVal;
    P2CONST( CanTp_ConnConf_t, AUTOMATIC, CANTP_APPL_CONST )    ConnConf_pcs;

    RetVal = E_NOT_OK;

    /* Initialise the Connection to the first Rx Connection */
    ConnConf_pcs = CanTp_ConfigParam_pcs->ConnConf_pcs + CANTP_TXCONN_NUM;
	if ( CanTp_MainState == CANTP_ON )
	{
		if( CanTpParameterValue != NULL_PTR )
		{
			/* Search through all the Rx Connections to find a match */
			for ( ConnIdx_u = 0 ; ConnIdx_u < ( CANTP_CONN_NUM - CANTP_TXCONN_NUM ) ; ConnIdx_u++ )
			{
				/* Check if the RxNSduId with which this API is invoked is the NSduId of this Rx Connection */
				if ( ConnConf_pcs->NSduId == CanTpRxNSduId )
				{
						if ( CanTpParameter == STMIN )
						{
							*CanTpParameterValue = CanTp_STmin_au8[ConnIdx_u];
							RetVal = E_OK;
						}
						else if ( CanTpParameter == BS )
						{
							*CanTpParameterValue = CanTp_BS_au8[ConnIdx_u];
							RetVal = E_OK;
						}
						else
						{
							/*The parameter passed is not STMIN or BS. The request is rejected.
							  The variable RetVal is already set to E_NOT_OK*/
							CANTP_DET_ERROR(CANTP_READPARAMETER, CANTP_E_INVALID_PARAM)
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
				  CANTP_DET_ERROR(  CANTP_READPARAMETER, CANTP_E_INVALID_RX_ID)
			}
		}
		else
		{
			/*The OUT parameter references to NULL_PTR. Request is rejected.
			  The variable RetVal is already set to E_NOT_OK*/
			  CANTP_DET_ERROR(  CANTP_READPARAMETER, CANTP_E_PARAM_CONFIG )
		}
	}
	else
	{
		/*CanTp is not initialised. Request is rejected.
		The variable RetVal is already set to E_NOT_OK*/
		CANTP_DET_ERROR( CANTP_READPARAMETER, CANTP_E_UNINIT )
	}
    return (RetVal);
#else
    /* Unused variables */
    (void)CanTpRxNSduId;
    (void)CanTpParameter;
    *(CanTpParameterValue) = 0x00;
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
* AR40.4.0.0; 0     04.07.2012 VEU2COB
*   Release AR40.4.0.0
* 
* AR40.4_2012-06; 3     03.07.2012 VEU2COB
*   BASD History Update
* 
* AR40.4_2012-06; 2     02.07.2012 VEU2COB
*   CSCRM00410783
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
