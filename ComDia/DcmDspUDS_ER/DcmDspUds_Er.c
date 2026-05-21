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
* $Name______:DcmDspUds_Er$
* $Variant___:AR40.10.0.0$
* $Revision__:6$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Er_Inf.h"


#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF) )
#include "DcmDspUds_Er_Priv.h"
/* Definition of global variables */
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(uint8,                 DCM_VAR) Dcm_idxReset_u8;   /* Index variable for looping */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_EcuResetStateType_ten,       DCM_VAR  ) Dcm_stEcuResetState_en; /*State machine control variable for ECU Reset service*/
#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_INIT_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(uint8            ,           DCM_VAR  ) Dcm_dataEcuRType_u8;     /* Variable to store the received reset type */
#define DCM_STOP_SEC_VAR_INIT_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4))
#if(DCM_CFG_DSP_ECURESET_RTE_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint8,                 DCM_VAR  ) Dcm_idxDspEcuRPort_u8;  /* Port index to hold the number of ports executed */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif


#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_EcuReset_Ini :
 * This function initialises the ECU Reset service to DCM_ECURESET_IDLE.
 * This function is to be called every time when a new protocol starts.
 *
 * \param           :None
 * \return          :None
 * \retval          :Not Applicable
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_Dsp_EcuReset_Ini (void)
{
    /* Initialise EcuR Service state machine to IDLE state */
    Dcm_stEcuResetState_en = DCM_ECURESET_IDLE;
	/* Initialise the reset mode to DCM_NO_RESET */
	Dcm_dataEcuRType_u8 = DCM_NO_RESET;
#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
    /* Reset Boot loader */
    Dcm_ResetBootLoader();
#endif
}



/**
 *****************************************************************************************************
 * Dcm_DcmEcuReset :
 *  EcuReset service interpreter function.
 *  This service is used by client (tester) to do a server reset.
 *  This service has supports the following sub functions - 0x01-0x05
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

FUNC(void,DCM_CODE) Dcm_DcmEcuReset (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{

    VAR(Std_ReturnType,AUTOMATIC) dataRetVal_u8;
    VAR(uint8_least,AUTOMATIC) idxIndex_qu8;
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataErNegRes_u8;    /* Negative response code indicator */

	/* Initialize the local variables */
    dataErNegRes_u8 = 0x00;
    dataRetVal_u8=E_OK;

    /* Process the request received, Check for the state machine */
    if(Dcm_stEcuResetState_en == DCM_ECURESET_IDLE)
    {
		/* Store the sub function byte */
			Dcm_dataEcuRType_u8 = pMsgContext->reqData[0];

			/* Check whether the requested reset type is supported */
			for(idxIndex_qu8 = 0; idxIndex_qu8 < DCM_CFG_DSP_NUMRESETTYPE; idxIndex_qu8++)
			{
				if(Dcm_dataEcuRType_u8 == Dcm_DspEcuResetType_cast[idxIndex_qu8].dataResetLevel_u8)
				{
					break;  /* Reset type  found */
				}
			}
			/* Reset type requested is configured */
			if(idxIndex_qu8 < DCM_CFG_DSP_NUMRESETTYPE)
			{
				if(pMsgContext->reqDataLen == DCM_ECUR_REQ_LEN)
				{
					/* Store the index of the reset type */
					Dcm_idxReset_u8 = (uint8)idxIndex_qu8 ;

					/* Move the state to to check for permission */
					Dcm_stEcuResetState_en = DCM_ECURESET_REQPERMISSION;
					#if(DCM_CFG_DSP_ECURESET_RTE_ENABLED != DCM_CFG_OFF)
					/* Set the port index to zero */
					Dcm_idxDspEcuRPort_u8 = 0;
					#endif
				}
				else
				{
					dataErNegRes_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

			}
		}
		else
		{
			/* Set negative response code */
			dataErNegRes_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
		}

		if(dataErNegRes_u8 != 0x0)
		{
			Dcm_stEcuResetState_en = DCM_ECURESET_ERROR;
		}
	}

    if(Dcm_stEcuResetState_en == DCM_ECURESET_REQPERMISSION)
    {
		#if((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4))
		#if (DCM_CFG_DSP_ECURESET_RTE_ENABLED!=DCM_CFG_OFF)
		/* Call each port operation to get the permission to execute reset */
        /*MR12 RULE 14.2 VIOLATION: Loop control variable, Dcm_idxDspEcuRPort_u8, has file scope. MISRA C:2012 Rule-14.2 */
		for(; Dcm_idxDspEcuRPort_u8 < DCM_CFG_DSP_ECUR_NUM_PORTS; Dcm_idxDspEcuRPort_u8++)
		{
			dataRetVal_u8 =  (*Dcm_Dsp_EcuRPorts_a[Dcm_idxDspEcuRPort_u8])(Dcm_dataEcuRType_u8, &dataErNegRes_u8);
			/*MR12 RULE VIOLATION: The is required for implementation*/
			if(Dcm_IsInfrastructureErrorPresent_b(dataRetVal_u8) != FALSE)
			{
				dataErNegRes_u8 = DCM_E_GENERALREJECT;
			}
			if ((E_OK != dataRetVal_u8) || ( dataErNegRes_u8!=0))
			{
				break;
			}
		}
		#endif
		#endif
		if((dataRetVal_u8==E_OK) && (dataErNegRes_u8 == 0x00))
		{
			/* Call DcmAppl function to prepare the reset */
			dataRetVal_u8 = DcmAppl_DcmEcuResetPreparation(Dcm_dataEcuRType_u8,&dataErNegRes_u8);
		}
		if(dataErNegRes_u8 == 0x00)
		{
			if (E_OK == dataRetVal_u8)
			{
				/* Do nothing */
				#if(DCM_CFG_DSP_ECURESET_RTE_ENABLED != DCM_CFG_OFF)
				Dcm_idxDspEcuRPort_u8 = 0x00;
				#endif
                #if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
                /* If Session is mapped to perform Jump to Boot Loader, move the state to prepare for the Jump to Boot */
                if((Dcm_DspEcuResetType_cast[Dcm_idxReset_u8].resetForBoot == DCM_RESET_OEM_BOOT)||
                   (Dcm_DspEcuResetType_cast[Dcm_idxReset_u8].resetForBoot == DCM_RESET_SYS_BOOT)||
                   (Dcm_DspEcuResetType_cast[Dcm_idxReset_u8].resetForBoot == DCM_RESET_DRIVE_TO_DRIVE))
                {
                    Dcm_stEcuResetState_en = DCM_ECURESET_WAIT;
                }
                /* Move the state to send the positive response */
                else
                #endif
                {
                   Dcm_stEcuResetState_en = DCM_ECURESET_SENDRESPONSE;
                }
			}
			else if(dataRetVal_u8 == DCM_E_PENDING)
			{
				/* Do nothing */
			}
			else
			{
				/* Set negative response code */
				dataErNegRes_u8 = DCM_E_GENERALREJECT;
				Dcm_stEcuResetState_en = DCM_ECURESET_ERROR;
				/* Report development error DCM_E_RET_E_NOT_OK" to DET module if the DET module is enabled */
				DCM_DET_ERROR(DCM_ER_ID , DCM_E_RET_E_NOT_OK)
			}
		}
		/* If negative response code is set by the application */
		else
		{
			Dcm_stEcuResetState_en = DCM_ECURESET_ERROR;
		}
    }
#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
    if(Dcm_stEcuResetState_en == DCM_ECURESET_WAIT)
    {

        if(Dcm_DspEcuResetType_cast[Dcm_idxReset_u8].resetForBoot == DCM_RESET_OEM_BOOT )
        {   /* Call the API to perform Jump to Boot Loader */
            Dcm_JumpToBootLoader(DCM_JUMPTOBOOTLOADER,&dataErNegRes_u8);
        }
        else if(Dcm_DspEcuResetType_cast[Dcm_idxReset_u8].resetForBoot == DCM_RESET_SYS_BOOT)
        {   /* Call the API to perform Jump to Boot Loader */
            Dcm_JumpToBootLoader(DCM_JUMPTOSYSSUPPLIERBOOTLOADER,&dataErNegRes_u8);
        }
        else
        {   /* Call the API to perform Jump to Boot Loader */
            Dcm_JumpToBootLoader(DCM_JUMPDRIVETODRIVE,&dataErNegRes_u8);
        }
    }
#endif
    /* State for transmitting postive response ( normal reset case and warm init case )*/
    if(Dcm_stEcuResetState_en == DCM_ECURESET_SENDRESPONSE)
    {
#if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_1_4))
            /* Call SchM_Switch function */
            if((Dcm_dataEcuRType_u8 != DCM_ENABLE_RAPID_POWER_SHUTDOWN_RESET) &&
               (Dcm_dataEcuRType_u8 != DCM_DISABLE_RAPID_POWER_SHUTDOWN_RESET))
            {
                (void)SchM_Switch_Dcm_DcmEcuReset(Dcm_DspEcuResetType_cast[Dcm_idxReset_u8].dataResetMode_u8);
            }
#if (DCM_CFG_RAPIDPOWERSHUTDOWNRESET!=DCM_CFG_OFF)
            else
            {
                (void)SchM_Switch_Dcm_DcmModeRapidPowerShutDown(Dcm_DspEcuResetType_cast[Dcm_idxReset_u8].dataResetMode_u8);
            }
#endif
#endif
            /* Call the DcmAppl API to inform regarding the reset */
                DcmAppl_Switch_DcmEcuReset(Dcm_dataEcuRType_u8);
            /* Fill the response buffer with the subfunction */
            pMsgContext->resData[0] = Dcm_dataEcuRType_u8;
            /* Fill the response length as 0x01 if reset type is not enableRapidPowerShutDown */
            if(Dcm_dataEcuRType_u8 != DCM_ENABLE_RAPID_POWER_SHUTDOWN_RESET)
            {
                pMsgContext->resDataLen = 1;
            }
            else
            {
                /* Fill the power down time if reset type is enableRapidPowerShutDown  */
                pMsgContext->resData[1] = DCM_CFG_DSP_POWER_DOWN_TIME;
                /* Fill the response length 0x02 if reset type is enableRapidPowerShutDown(0x04)  */
                pMsgContext->resDataLen = 2;
            }

#if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_1_4))
            /* To remove Misra warning */
            (void)Dcm_idxReset_u8;
#endif
            /* Bring the state to IDLE */
            Dcm_stEcuResetState_en = DCM_ECURESET_IDLE;
            /* Call function Processing_done to finish processing */
            Dcm_ProcessingDone (pMsgContext);

    }



    /* Request length error or reset cannot be realized */
    if(Dcm_stEcuResetState_en == DCM_ECURESET_ERROR)
    {
    	if(dataErNegRes_u8==0x00)
    	{
    		dataErNegRes_u8=DCM_E_CONDITIONSNOTCORRECT;
    	}
		/* Inform DSD about negative response */
		Dcm_SetNegResponse(pMsgContext, dataErNegRes_u8);

#if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_1_4))
        /* To remove Misra warning */
        (void)Dcm_idxReset_u8;
#endif
    	/* Bring the state to IDLE */
		Dcm_stEcuResetState_en = DCM_ECURESET_IDLE;
		/* Call function Processing_done to finish processing */
		Dcm_ProcessingDone (pMsgContext);
    }
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /*(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && ((DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF)*/


/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 6     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 5     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 4     01.07.2015 GET1COB
*   CSCRM00688177
* 
* AR40.10.0.0; 3     17.06.2015 GET1COB
*   CSCRM00683208
* 
* AR40.10.0.0; 2     14.05.2015 BSY5KOR
*   CSCRM00642163
* 
* AR40.10.0.0; 1     19.04.2015 GET1COB
*   CSCRM00783074
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.8.0.0; 2     17.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 1     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 0     16.01.2014 GET1COB
*   CSCRM00587603
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
