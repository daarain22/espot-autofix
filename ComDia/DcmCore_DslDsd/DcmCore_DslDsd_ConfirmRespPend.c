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
* $Name______:DcmCore_DslDsd_ConfirmRespPend$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_DslDsd_ConfirmRespPend : This function is called from DSD after getting confirmation for the
 *                           triggered force response pending from the service.
 *
 * \param           dataSid_u8: Service Identifier for which the confirmation is received
 *                  status: status of the transmitted response pending
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsdConfirmRespPend(VAR(uint8,AUTOMATIC) dataSid_u8,
                                               VAR(Dcm_ConfirmationStatusType,AUTOMATIC) status)
{
	#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
	if(status == DCM_RES_NEG_OK)
	{
		/* Waiting for confirm results for the triggered response pending? */
		if(Dcm_BootLoaderState_en == DCM_BOOT_WAIT)
		{
			if(Dcm_ProgConditions_st.StoreType == DCM_WARMREQUEST_TYPE)
			{
				/* Move the state to Store Protocol Information */
				Dcm_BootLoaderState_en = DCM_BOOT_STORE_WARMREQ;
			}
			else if(Dcm_ProgConditions_st.StoreType == DCM_WARMRESPONSE_TYPE)
			{
				/* Move the state to Store Protocol Information */
				Dcm_BootLoaderState_en = DCM_BOOT_STORE_WARMRESP;
			}
			else
			{
				/* Move the state to Store Protocol Information */
				Dcm_BootLoaderState_en = DCM_BOOT_STORE_WARMINIT;
			}
		}
		else if(Dcm_BootLoaderState_en ==DCM_BOOT_WAIT_FOR_RESET)
		{
		    if((Dcm_ProgConditions_st.StoreType == DCM_WARMREQUEST_TYPE)||(Dcm_ProgConditions_st.StoreType == DCM_WARMRESPONSE_TYPE))
		    {
                /* Move the state to Store Protocol Information */
                Dcm_BootLoaderState_en = DCM_BOOT_PERFORM_RESET;
		    }
		}
		else
		{
		    /* Do nothing */
		}
	}
	else
	{   /* Boot Loader is activated */
		if((Dcm_BootLoaderState_en == DCM_BOOT_WAIT) || (Dcm_BootLoaderState_en ==DCM_BOOT_WAIT_FOR_RESET))
		{
			/* Reset Boot loader state */
			Dcm_BootLoaderState_en = DCM_BOOT_ERROR;
		}
	}
	(void)dataSid_u8;
	#else
	(void)dataSid_u8;
	(void)status;
	#endif
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00688177
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 0     27.09.2012 GET1COB
*   CSCRM00384047,CSCRM00436831
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.3.0.0; 2     12.12.2011 OPI2KOR
*   AR40.3.0.0 Code Freeze
* 
* AR40.3.0.0; 1     25.11.2011 AMN2KOR
*   DGS Pre Release AR40.1.1.0
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
