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
* $Name______:DcmDspUds_Cdi$
* $Variant___:AR40.10.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Cdi_Inf.h"
#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_CLEARDIAGNOSTICINFORMATION_ENABLED != DCM_CFG_OFF) )
#include "DcmDspUds_Cdi_Priv.h"

#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(uint32,DCM_VAR) Dcm_dataDspReqDTCId_u32;       /* Requested DTC or group of DTC              */
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_DspCDIType_ten,DCM_VAR) Dcm_DspCDIState_en;     /* Variable to store the state of CDI service */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
 /**
 **************************************************************************************************
 * Dcm_Dsp_CDIIni : Initialisation function for CDI Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_Dsp_CDIIni(void)
{

	/* Call the API Dem_DcmCancelOperation if the state is not in INIT */
    if(Dcm_DspCDIState_en != DCM_DSP_CDI_INIT)
    {
    	Dem_DcmCancelOperation();
    }

    /* Set CDI state to DCM_CDI_INIT */
    Dcm_DspCDIState_en = DCM_DSP_CDI_INIT;

}

/**
 **************************************************************************************************
 * Dcm_DcmClearDiagnosticInformation :
 * This service is used to clear diagnostic information.
 * This function is called by DSD, when SID is 0x14,
 * this service is provided in DSP module and configured in DCM identifier table.
 * When the DSP receives such a request it executes DEM function Dem_ClearDTC with
 * parameter DTCGroup equal to the value received in the request to remove either
 * one DTC or a group of DTCs and all related information from the fault memory.
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmClearDiagnosticInformation (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
	VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8; /* Local variable to get Negative response code */
    VAR(Dcm_ReturnClearDTCType_tu8,AUTOMATIC) dataDemClrRetVal_u8;     /* For temporary storage of the DEM return values (enum) */
#if (DCM_CFG_DSP_CDI_CONDITIONCHECK_ENABLED!=DCM_CFG_OFF)
    VAR(Std_ReturnType,AUTOMATIC)  retVal_u8;
#endif
    VAR(boolean , AUTOMATIC) isModeChkRetval_b;


    /* Initialization of local variables */
    dataNegRespCode_u8   = 0x0u;
    /*MR12 RULE VIOLATION: The is required for implementation*/
    isModeChkRetval_b = FALSE;
#if (DCM_CFG_DSP_CDI_CONDITIONCHECK_ENABLED!=DCM_CFG_OFF)
    retVal_u8 = E_OK;
#endif
    if (Dcm_DspCDIState_en == DCM_DSP_CDI_INIT)
    {
        /* Check if the request Data Length is equal to 3 */
        if(pMsgContext->reqDataLen == DCM_CDI_REQ_LEN)
        {
		/* Get parameter 'groupOfDTC' HighByte + Middlebyte + LowByte */
		Dcm_dataDspReqDTCId_u32 = ( ((uint32)(pMsgContext->reqData[DCM_POS_DTC_HIGHBYTE]  ) << 16u)|
				 ((uint32)(pMsgContext->reqData[DCM_POS_DTC_MIDDLEBYTE]) << 8u) |
				  (uint32)(pMsgContext->reqData[DCM_POS_DTC_LOWBYTE]   )
			       );
		/* Reset the 3rd nibble in group of DTC */
		Dcm_dataDspReqDTCId_u32 = (Dcm_dataDspReqDTCId_u32 & 0x00FFFFFFu);
		/* Check if the DTC sent from the Tester is 0xFFFFFF */

		if(Dcm_dataDspReqDTCId_u32 == 0xFFFFFFu)
		{
			/* Set the Request DTC Id to DEM_DTC_GROUP_ALL_DTCS */
			Dcm_dataDspReqDTCId_u32 = DEM_DTC_GROUP_ALL_DTCS;
		}
		/* Update the CDI state to call API to check if DTC is available */
		Dcm_DspCDIState_en = DCM_DSP_CDI_DTCCHECK;
       }
        /* Request Length Invalid */
        else
        {
            /*Set Negative response code */
            dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
        }
    }
    if(Dcm_DspCDIState_en == DCM_DSP_CDI_DTCCHECK)
    {
        dataDemClrRetVal_u8= Dem_DcmCheckClearParameter (Dcm_dataDspReqDTCId_u32, DEM_DTC_FORMAT_UDS,DEM_DTC_ORIGIN_PRIMARY_MEMORY);
        if(dataDemClrRetVal_u8 == DEM_CLEAR_OK)
        {

#if (DCM_CFG_DSP_CDI_CONDITIONCHECK_ENABLED!=DCM_CFG_OFF)
            /* Change the state  DCM_DSP_CDI_CONDITIONCHECK to do manufacturer/supplier specific checks before the clearing the requested DTC*/
            Dcm_DspCDIState_en = DCM_DSP_CDI_CONDITIONCHECK;
#else
            /* Change the state  DCM_DSP_CDI_CLEAR to clear DTC */
            Dcm_DspCDIState_en = DCM_DSP_CDI_CLEAR;
#endif
        }
        /* If DEM needs more time to clear the information */
        else if(dataDemClrRetVal_u8 == DEM_CLEAR_PENDING)
        {
            /* Do nothing and remain in the same state */
        }
        /* If the wrong DTC was sent from the tester or origin is incorrect */
        else if((dataDemClrRetVal_u8 == DEM_CLEAR_WRONG_DTC)||(dataDemClrRetVal_u8 ==DEM_CLEAR_WRONG_DTCORIGIN))
        {
            dataNegRespCode_u8 = DCM_E_REQUESTOUTOFRANGE;
        }
        /* Any other return type */
        else
        {
            dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
        }
    }
#if (DCM_CFG_DSP_CDI_CONDITIONCHECK_ENABLED!=DCM_CFG_OFF)
    /* State to do user specific condition check for the DTC*/
    if(Dcm_DspCDIState_en == DCM_DSP_CDI_CONDITIONCHECK)
    {
        /* Check if the user function for condition check is available */
       if(Dcm_CDIUserConditionCheck_pf !=NULL_PTR)
       {
           /* Call the API to let application do a condition check for the DTC in the tester requeest */
           retVal_u8 = (*Dcm_CDIUserConditionCheck_pf) (Dcm_dataDspReqDTCId_u32,&dataNegRespCode_u8);
           /* If the NRC is not set by application */
           if(dataNegRespCode_u8==0x00)
           {
               /* If the user configured condition check passes */
               if(retVal_u8==E_OK)
               {
                   /* Change the state to clear DTCs */
                   Dcm_DspCDIState_en = DCM_DSP_CDI_CLEAR;
               }
               /* If the condition check fails, i.e., application returns values other than E_OK */
               else
               {
                   dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
               }
           }
       }
       /* Check if the user has configured mode rule check for CDI service */
       if((retVal_u8==E_OK) && (dataNegRespCode_u8==0x00u) && (Dcm_CdiModeRuleRef_pf !=NULL_PTR))
       {
           /* Call the mode rule API for mode rule check */
           isModeChkRetval_b = (*Dcm_CdiModeRuleRef_pf) (&dataNegRespCode_u8);
           /* If the mode rule returns TRUE with NRC set to 0x00 */
           /*MR12 RULE VIOLATION: The is required for implementation*/
           if  (( isModeChkRetval_b == TRUE ) && (dataNegRespCode_u8 == 0u ))
           {
               /* Change the state to clear DTCs */
               Dcm_DspCDIState_en = DCM_DSP_CDI_CLEAR;
           }
           else
           {
               /* If the application has not updated the NRC when mode rule is returns FALSE */
               if(dataNegRespCode_u8==0x00)
               {
                   dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
               }
           }
       }
    }
#endif
    /* State to clear the DTCs */
    if (Dcm_DspCDIState_en == DCM_DSP_CDI_CLEAR)
    {
        dataDemClrRetVal_u8 = Dem_ClearDTC( Dcm_dataDspReqDTCId_u32, DEM_DTC_FORMAT_UDS,DEM_DTC_ORIGIN_PRIMARY_MEMORY);

        /* If the clearing of DTC information is successful */
        if(dataDemClrRetVal_u8 == DEM_CLEAR_OK)
        {
            /* Change the state from  DCM_DSP_CDI_CLEAR to DCM_DSP_CDI_SEND_RESPONSE*/
            Dcm_DspCDIState_en = DCM_DSP_CDI_SEND_RESPONSE;
            #if(DCM_ROE_ENABLED != DCM_CFG_OFF)
            DcmAppl_DcmClearRoeEventInformation();
            #endif
        }
        /* If DEM needs more time to clear the information */
        else if(dataDemClrRetVal_u8 == DEM_CLEAR_PENDING)
        {
            /* Do nothing and remain in the same state */
        }
        /* If the wrong DTC was sent from the tester */
        else if(dataDemClrRetVal_u8 == DEM_CLEAR_WRONG_DTC)
        {
            dataNegRespCode_u8 = DCM_E_REQUESTOUTOFRANGE; /* Set NRC */
        }
        /* If there is an error when writing to a memory location. */
        else if(dataDemClrRetVal_u8 == DEM_CLEAR_MEMORY_ERROR)
        {
            dataNegRespCode_u8 = DCM_E_GENERALPROGRAMMINGFAILURE; /* Set NRC */
        }
        /* If the DTC origin or DTC kind is incorrect or some problems in DEM */
        else
        {
            dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT; /* Set NRC */
        }
    }

    /* If negative response code is set */
    if(dataNegRespCode_u8 != 0x0u)
    {
        /* Call function to set Negative response code */
        Dcm_SetNegResponse(pMsgContext, dataNegRespCode_u8);

        /* Change state to send response */
        Dcm_DspCDIState_en = DCM_DSP_CDI_SEND_RESPONSE;
    }

    if(Dcm_DspCDIState_en == DCM_DSP_CDI_SEND_RESPONSE)
    {
        pMsgContext->resDataLen = 0x0u; /* Set response length to 0 */
        /* Call function Processing_done to finish processing */
        Dcm_ProcessingDone (pMsgContext);
        /* Reset the state machine */
        Dcm_DspCDIState_en = DCM_DSP_CDI_INIT;
    }
    return;
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /*(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_CLEARDIAGNOSTICINFORMATION_ENABLED != DCM_CFG_OFF)*/

/* FC_VariationPoint_START *//*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 4     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 3     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 2     17.06.2015 GET1COB
*   CSCRM00818781
* 
* AR40.10.0.0; 1     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.10.0.0; 0     14.04.2015 BSY5KOR
*   CSCRM00722042
* 
* AR40.8.0.0; 1     17.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 0     14.07.2014 CRA4KOR
*   CSCRM00669932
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
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
