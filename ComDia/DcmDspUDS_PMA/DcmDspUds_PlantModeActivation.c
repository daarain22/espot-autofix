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
* $Name______:DcmDspUds_PlantModeActivation$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/


#include "DcmDspUds_PlantModeActivation_Inf.h"
#if (DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)
/* Definition of global variables */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_PlantModeActivationType_ten, DCM_VAR) Dcm_PlantModeActivation_en; /*State machine control variable for Plant Mode activation service*/
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR( boolean, DCM_VAR ) Dcm_Dsp_PlantModeStatus_b; /*Plant Mode activation status*/
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_PlantModeActivation_Ini :
 * This function initializes the plant mode activation service to DCM_PLANTMODE_INACTIVE .
 * This function is to be called every time when a new protocol starts.
 *
 * \param           :None
 * \return          :None
 * \retval          :Not Applicable
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_Dsp_PlantModeActivation_Ini (void)
{
	Dcm_PlantModeActivation_en = DCM_PLANTMODE_INACTIVE;
	/*MR12 RULE VIOLATION: The is required for implementation*/
	Dcm_Dsp_PlantModeStatus_b = FALSE;
}

/**
 *****************************************************************************************************
 * Dcm_DcmPlantModeActivationService :
 *  Plant mode activation interpreter function.
 *  This service is used by client (tester) to jump to plant mode activation.
 *
 * \param           pMsgContext    Pointer to message structure
 *                                 (parameter in : RequestLength, Response buffer size, request bytes)
 *                                 (parameter out: Response bytes and Response length )
 *
 * \retval          None
 * \seealso
 *
 *****************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmPlantModeActivationService (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
	VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8;    /* Negative response code indicator */
	dataNegResCode_u8 =0x0;
	if((pMsgContext->reqDataLen == 5u)
		&& (pMsgContext->reqData[0] == C_DCMPlantActReq1Byte1_UB)
		&& (pMsgContext->reqData[1] == C_DCMPlantActReq1Byte2_UB)
		&& (pMsgContext->reqData[2] == C_DCMPlantActReq1Byte3_UB)
		&& (pMsgContext->reqData[3] == C_DCMPlantActReq1Byte4_UB)
		&& (pMsgContext->reqData[4] == C_DCMPlantActReq1Byte5_UB))
	{
		/* prepare response */
		pMsgContext->resDataLen = 1;
		pMsgContext->resData[0] = pMsgContext->reqData[0];
		/* update status flags */
		Dcm_PlantModeActivation_en = DCM_PLANTMODE_INIT1;
    }
	else if ((Dcm_PlantModeActivation_en == DCM_PLANTMODE_INIT1)
    && (pMsgContext->reqDataLen == 3u)
    && (pMsgContext->reqData[0] == C_DCMPlantActReq2Byte1_UB)
    && (pMsgContext->reqData[1] == C_DCMPlantActReq2Byte2_UB)
    && (pMsgContext->reqData[2] == C_DCMPlantActReq2Byte3_UB))
	{
		/* prepare response */
		pMsgContext->resDataLen = 2;
		pMsgContext->resData[0] = pMsgContext->reqData[0];
		pMsgContext->resData[1] = DcmAppl_FillPlantModeResponse();
		Dcm_PlantModeActivation_en = DCM_PLANTMODE_INIT2;
	}
	else
	{
		dataNegResCode_u8 = DCM_E_SERVICENOTSUPPORTED;
		Dcm_PlantModeActivation_en = DCM_PLANTMODE_INACTIVE;
		/* send service not supported to hide this activation service */
		Dcm_SetNegResponse(pMsgContext, dataNegResCode_u8);
	}
	/* Call function Processing_done to finish processing */
	Dcm_ProcessingDone (pMsgContext);
}


FUNC(void,DCM_CODE) DCM_Dsp_PlantModeActivation(VAR(boolean,AUTOMATIC) Active_b)
{
	VAR(Std_ReturnType,AUTOMATIC) return_value;
	/* activate P3 max monitoring during Bosch diagnosis */
	Dcm_SetP3MaxMonitoring (Active_b);
	/* inform Dcm to change to different service set */
	if (Active_b)
	{
		return_value= Dcm_SetActiveServiceTable (DCM_CFG_SIDTABLE_RBACTIVE);
		if(return_value == E_OK)
		{
			Dcm_PlantModeActivation_en = DCM_PLANTMODE_ACTIVE;
			/*MR12 RULE VIOLATION: The is required for implementation*/
			Dcm_Dsp_PlantModeStatus_b = TRUE;
			/*MR12 RULE VIOLATION: The is required for implementation*/
			(void)DcmAppl_PlantModeActivation(TRUE);
		}
		else
		{
			/*Since a valid service table Id is passed, the function never returns E_NOT_OK*/
		}
	}
	else
	{
		return_value = Dcm_SetActiveServiceTable (DCM_CFG_SIDTABLE_RBINACTIVE);
		if(return_value == E_OK)
		{
			Dcm_PlantModeActivation_en = DCM_PLANTMODE_INACTIVE;
			/*MR12 RULE VIOLATION: The is required for implementation*/
			Dcm_Dsp_PlantModeStatus_b = FALSE;
			/*MR12 RULE VIOLATION: The is required for implementation*/
			(void)DcmAppl_PlantModeActivation(FALSE);
		}
		else
		{
			/*Since a valid service table Id is passed, the function never returns E_NOT_OK*/
		}
	}
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif


/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 2     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 1     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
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
* AR40.6.0.0; 3     16.05.2013 CRA4KOR
*   CSCRM00525978
*   Revert back the Comasso changes in Dcm
* 
* AR40.6.0.0; 2     17.04.2013 CRA4KOR
*   CSCRM00510364
* 
* AR40.6.0.0; 1     14.03.2013 GET1COB
*   CSCRM00495083
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
