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
 * $Name______:DcmCore_DslDsd_ComM$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#include "DcmCore_DslDsd_Inf.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **********************************************************************************************************************
 * Dcm_ComM_FullComModeEntered - All kind of transmissions shall be enabled immediately. This means that
 * the ResponseOnEvent and PeriodicId. It will be a dummy function in boot as ComM is not available in boot
 * \param           NetworkId
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **********************************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_ComM_FullComModeEntered(VAR(uint8, AUTOMATIC) NetworkId)
{
	VAR(uint8,AUTOMATIC)idxNetwork_u8;
	/*  Communication mode of the corresponding to  network is set to FULL Communication mode */
	for(idxNetwork_u8 = 0;idxNetwork_u8<DCM_NUM_COMM_CHANNEL;idxNetwork_u8++)
	{
		if(Dcm_active_commode_e[idxNetwork_u8].ComMChannelId == NetworkId)
		{
			break;
		}
	}
	if (idxNetwork_u8<DCM_NUM_COMM_CHANNEL)
	{
		Dcm_active_commode_e[idxNetwork_u8].ComMState= DCM_DSLD_FULL_COM_MODE;

	}
}




/**
 **************************************************************************************************
 * All kind of transmissions (receive and transmit) shall be stopped . This means that the ResponseOnEvent
 * and PeriodicId and also the transmission of the normal communication (PduR_DcmTransmit) shall be disabled.
 * It will be a dummy function in boot as ComM is not available in boot
 * \param           NetworkId
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_ComM_NoComModeEntered(VAR(uint8, AUTOMATIC) NetworkId)
{
	VAR(uint8,AUTOMATIC)idxNetwork_u8;
	/*  Communication mode of the corresponding to  network is set to NO Communication mode */
	for(idxNetwork_u8 = 0;idxNetwork_u8<DCM_NUM_COMM_CHANNEL;idxNetwork_u8++)
	{
		if(Dcm_active_commode_e[idxNetwork_u8].ComMChannelId == NetworkId)
		{
			break;
		}
	}
	if (idxNetwork_u8<DCM_NUM_COMM_CHANNEL)
	{
		Dcm_active_commode_e[idxNetwork_u8].ComMState = DCM_DSLD_NO_COM_MODE;
	}
}




/**
 **************************************************************************************************
 * Dcm_ComM_SilentComModeEntered: All outgoing transmissions shall be stopped immediately. This means that the
 * ResponseOnEvent and PeriodicId and also the transmission of the normal communication (PduR_DcmTransmit)
 * shall be disabled.
 * It will be a dummy function in boot as ComM is not available in boot
 * \param           NetworkId
 *
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_ComM_SilentComModeEntered(VAR(uint8, AUTOMATIC) NetworkId)
{
	/*  Communication mode of the corresponding to  network is set to silent  Communication mode */
	VAR(uint8,AUTOMATIC)idxNetwork_u8;
	for(idxNetwork_u8 = 0;idxNetwork_u8<DCM_NUM_COMM_CHANNEL;idxNetwork_u8++)
	{
		if(Dcm_active_commode_e[idxNetwork_u8].ComMChannelId == NetworkId)
		{
			break;
		}
	}
	if (idxNetwork_u8<DCM_NUM_COMM_CHANNEL)
	{
		Dcm_active_commode_e[idxNetwork_u8].ComMState = DCM_DSLD_SILENT_COM_MODE;
	}
}

/*
***********************************************************************************************************
*  Dcm_SetActiveDiagnostic: The call of this function allows to activate and deactivate the call of ComM_DCM_ActiveDiagnostic() function
*  \param    dataactive_b:  True Dcm will call ComM_DCM_ActiveDiagnostic() \n
*                           False Dcm shall not call ComM_DCM_ActiveDiagnostic()
*  \retval   E_OK : this value is always returned.
*  \seealso
*************************************************************************************************************
*/

FUNC(Std_ReturnType,DCM_CODE) Dcm_SetActiveDiagnostic(VAR(boolean, AUTOMATIC) dataactive_b)
{
    /* Multicore: No lock necessary as its an atomic operation .
     * Also, the application has to take care of calling Dcm_SetActiveDiagnostic() before Dcm calls CheckActiveDiagnostics from RxIndication. */
    /*MR12 RULE VIOLATION: The is required for implementation*/
   if(dataactive_b != FALSE)
   {
	   Dcm_ActiveDiagnosticState_en = DCM_COMM_ACTIVE;
   }
   else
   {
	   Dcm_ActiveDiagnosticState_en = DCM_COMM_NOT_ACTIVE;
   }
   return(E_OK);
}

/*
***********************************************************************************************************
*  Dcm_CheckActiveDiagnosticStatus: The function checks whether ComM_DCM_ActiveDiagnostic()function needs to be called or not
*  \param    dataNetworkId:  Communication channel network id
*  \retval
*  \seealso
*************************************************************************************************************
*/
FUNC(void,DCM_CODE) Dcm_CheckActiveDiagnosticStatus(VAR(uint8,AUTOMATIC) dataNetworkId)
{
	/* Check the diagnostic state is active, then call the ComM_DCM_ActiveDiagnostic*/
	if(Dcm_ActiveDiagnosticState_en == DCM_COMM_ACTIVE)
	{
		ComM_DCM_ActiveDiagnostic(dataNetworkId);
	}
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     14.07.2015 WUG3ABT
 *   Checkout by wug3abt
 * 
 * AR40.9.0.0; 0     20.11.2014 PJR4KOR
 *   CSCRM00725114
 * 
 * AR40.8.0.0; 2     25.07.2014 GET1COB
 *   CSCRM00697150
 * 
 * AR40.8.0.0; 1     17.05.2014 GIN9COB
 *   CSCRM00619568
 * 
 * AR40.8.0.0; 0     25.03.2014 PJR4KOR
 *   CSIS102288.0898.016
 * 
 * AR40.7.0.0; 4     21.11.2013 GIN9COB
 *   CSCRM00598921
 * 
 * AR40.7.0.0; 3     23.10.2013 GIN9COB
 *   CSCRM00581692
 * 
 * AR40.7.0.0; 2     20.10.2013 HNH2ABT
 *   CSCRM00583641
 * 
 * AR40.7.0.0; 1     23.08.2013 MER3KOR
 *   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
 *   introduction of memmap acc. to coding guidelines
 * 
 * AR40.7.0.0; 0     21.08.2013 GET1COB
 *   CSCRM00533935: [Dcm] Support Multicore Usage
 *   
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */

