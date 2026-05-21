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
* $Name______:DcmCore_DslDsd_InternalApi$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/*
***********************************************************************************************************
*  Dcm_DsldSetsessionTiming
*  Function to set the new timings of sessions (this function is called by the DSC service).
*  Inputs:   None
*  Output:   None
*  Return:   None
***********************************************************************************************************/
FUNC(void,DCM_CODE) Dcm_DsldSetsessionTiming(
                                               VAR(uint32, AUTOMATIC) nrP2StarMax_u32,
                                               VAR(uint32, AUTOMATIC) nrP2Max_u32
                                             )
{
    /* Lock required here to maintain consistency between P2Max, P2StarMax */
    SchM_Enter_Dcm_DsldTimer_NoNest();
#if(DCM_CFG_KWP_ENABLED == DCM_CFG_OFF)
    /* set the P2 max and P2 star max timings of new session */
    Dcm_DsldTimer_st.dataTimeoutP2max_u32 = nrP2Max_u32;
    Dcm_DsldTimer_st.dataTimeoutP2StrMax_u32 = nrP2StarMax_u32;
#else
    /*MR12 RULE VIOLATION: The is required for implementation*/
   if(DCM_IS_KWPPROT_ACTIVE() == FALSE)
    {
      /* set the P2 max and P2 star max timings of new session */
      Dcm_DsldTimer_st.dataTimeoutP2max_u32 = nrP2Max_u32;
      Dcm_DsldTimer_st.dataTimeoutP2StrMax_u32 = nrP2StarMax_u32;
    }
#endif
   SchM_Exit_Dcm_DsldTimer_NoNest();
}



/**
 **************************************************************************************************
 * Dcm_DsldGetActiveSecurityMask_u32 : API to get the active security mask
 * \param           None
 *
 *
 * \retval          active security mask
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(uint32, DCM_CODE) Dcm_DsldGetActiveSecurityMask_u32 (void)
{
    return (uint32)(0x01uL<<Dcm_DsldGlobal_st.idxActiveSecurity_u8);
}



/**
 **************************************************************************************************
 * Dcm_DsldGetActiveSessionMask_u32 : API to get the active session mask
 * \param           None
 *
 *
 * \retval          active session mask
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(uint32, DCM_CODE) Dcm_DsldGetActiveSessionMask_u32 (void)
{
    return (uint32)(0x01uL<<Dcm_DsldGlobal_st.idxActiveSession_u8);
}



/**
 **************************************************************************************************
 * Dcm_ForceRespPend : API used to trigger wait pend response by the Service
 *
 * \param           None
 *
 *
 * \retval          Std_ReturnType
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(Std_ReturnType,DCM_CODE) Dcm_ForceRespPend(void)
{
    VAR(Std_ReturnType,AUTOMATIC) dataRetValue_u8;

    dataRetValue_u8 = E_NOT_OK;
    /*Do not Proceed further if the call is triggered by ROE/RDPI ,or if the call is from application and none of the Dcm service is active */
    if((Dcm_DsldMsgContext_st.msgAddInfo.sourceofRequest != DCM_ROE_SOURCE) && (Dcm_DsldMsgContext_st.msgAddInfo.sourceofRequest != DCM_RDPI_SOURCE) && (DSD_CALL_SERVICE  == Dcm_DsldGlobal_st.stDsdState_en))
    {
        /* If DCM is already sending response pend then this API returns E_NOT_OK */
        /*MR12 RULE VIOLATION: The is required for implementation*/
        if(Dcm_DsldTransmit_st.flgApplWaitPend_b == FALSE)
        {
            /* This application triggered wait pend */
            /*MR12 RULE VIOLATION: The is required for implementation*/
            Dcm_DsldTransmit_st.flgApplWaitPend_b = TRUE;

            /* no need to frame the response. It is done in separate function */
            Dcm_DsldTransmit_st.adrTxBuffer_tpu8 = NULL_PTR;

            /* while framing the response proper length info is filled */
            Dcm_DsldTransmit_st.dataTxDataLength_u32 = 0x00;

            /* trigger the Tx in DSL */
            Dcm_Dsld_triggerTransmit();

            /* Update return value */
            dataRetValue_u8 = E_OK;

        }
    }
    return(dataRetValue_u8);
}

/**
 **************************************************************************************************
 * Dcm_IsInfrastructureErrorPresent_b : API to check for infrastructure error
 * \param           dataInfrastrutureCode_u8 : Parameter to be checked for infrastructure Error
 *
 *
 * \retval          TRUE : if infrastructure error is present
 * 					FALSE : if infrastructure error is not present
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(boolean,DCM_CODE) Dcm_IsInfrastructureErrorPresent_b(VAR(uint8,AUTOMATIC) dataInfrastrutureCode_u8)
{
	VAR(boolean,AUTOMATIC) stInfrastructStatus_b;
	/*MR12 RULE VIOLATION: The is required for implementation*/
	if((dataInfrastrutureCode_u8 & 0x80u) !=((uint8)FALSE))
	{
	    /*MR12 RULE VIOLATION: The is required for implementation*/
		stInfrastructStatus_b= TRUE;
	}
	else
	{
	    /*MR12 RULE VIOLATION: The is required for implementation*/
		stInfrastructStatus_b= FALSE;
	}
	return(stInfrastructStatus_b);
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
* AR40.9.0.0; 1     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.9.0.0; 0     15.11.2014 MER3KOR
*   CSCRM00726946
* 
* AR40.8.0.0; 1     25.07.2014 GET1COB
*   CSCRM00697150
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 4     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 3     15.11.2013 GIN9COB
*   CSCRM00587423
* 
* AR40.7.0.0; 2     23.10.2013 GIN9COB
*   CSCRM00581692
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
