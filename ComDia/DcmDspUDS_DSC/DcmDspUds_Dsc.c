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
* $Name______:DcmDspUds_Dsc$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Dsc_Inf.h"

#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF) )
#include "DcmDspUds_Dsc_Priv.h"
/* FC_VariationPoint_START */
#if (DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_PlantModeActivation_Prot.h"
#endif
/* FC_VariationPoint_END */
 /*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_DscStateType_ten,DCM_VAR) Dcm_stDsc_en;           /* State of DSC state machine                     */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(uint8,           DCM_VAR) Dcm_ctDiaSess_u8;      /* Index for the current session in session table */
VAR(uint8,           DCM_VAR) Dcm_ReqSess_u8;        /* Requested session in the tester request        */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(Dcm_SesCtrlType,DCM_VAR) s_stDspDscActiveSession_u8; /* Static variable to store the active session    */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if( ((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4))&& (DCM_CFG_NUM_SESSCTRL_PORT >0))
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint8,           DCM_VAR) Dcm_DspSesPortIdx_u8; /* Index for looping the configured RTE ports     */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_DscIni : Initialization function for DSC Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_Dsp_DscIni(void)
{
    /* Set DSC state machine to DCM_DSP_DSC_INIT */
    Dcm_stDsc_en = DCM_DSP_DSC_INIT;
	#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
    /* Reset Boot loader */
    Dcm_ResetBootLoader();
	#endif
}

/**
 **************************************************************************************************
 * Dcm_DcmDiagnosticSessionControl :
 *  The DiagnosticSessionControl service is used to enable different diagnostic sessions in the server.
 *  A diagnostic session enables a specific set of diagnostic services and/or functionality in the server.
 *  Function is called by DSD, when DiagnosticSessionControl service is recognised (SID set to 0x10),
 *  this service provided in DSP module and configured in DCM identifier table.
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmDiagnosticSessionControl (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    #if(DCM_CFG_DSP_DSC_SESRECINRESP != DCM_CFG_OFF)
    VAR(uint16,AUTOMATIC) dataTimingValue_u16;                   /* Variable to store the P2 Timer values */
    #endif

    VAR(uint8_least,                 AUTOMATIC) idxLoop_qu8;         /* Index variable for looping */
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8;	  /* Variable to get Negative response code  */
    VAR(Std_ReturnType,              AUTOMATIC) dataRetVal_u8;           /* Variable to store the return value of API */


    /* Initialization of local variables */
    dataNegRespCode_u8 = 0x00;
	dataRetVal_u8 = E_OK;

    /* Default state of DSC */
    if (Dcm_stDsc_en == DCM_DSP_DSC_INIT)
    {
		/* Copy the requested session level in variable */
		Dcm_ReqSess_u8 = pMsgContext->reqData[DCM_DSP_DSC_POSITION_SUBFUNC];

            /* Check whether the requested session is supported */
            for(idxLoop_qu8 = 0; idxLoop_qu8 < DCM_CFG_DSP_NUMSESSIONS; idxLoop_qu8++)
            {
                if(Dcm_ReqSess_u8 == Dcm_Dsp_Session[idxLoop_qu8].session_level)
                {
                    break;  /* Session found */
                }
            }
            /* If session requested is configured */
            if(idxLoop_qu8 < DCM_CFG_DSP_NUMSESSIONS)
            {
            	/* Check for the exact request length */
                if(pMsgContext->reqDataLen == DCM_DSP_DSC_REQ_LEN)
                {
					/* Get the currently active session in the server */
                	dataRetVal_u8 = Dcm_GetSesCtrlType(&s_stDspDscActiveSession_u8);

					/* If the active session is read without errors */
					if(dataRetVal_u8 == E_OK)
					{
						/* Store the index in global variable */
						Dcm_ctDiaSess_u8 = (uint8)idxLoop_qu8;

						/* Set the DSC state machine to check for permissions for session transition */
						Dcm_stDsc_en     = DCM_DSP_DSC_CHECK_PERMISSION;

						#if( ((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4))&& (DCM_CFG_NUM_SESSCTRL_PORT >0))
						/* Reset the session port mask with 0 to indicate that none of the RTE ports
						   configured are called to get the session change permission */
						Dcm_DspSesPortIdx_u8 = 0x0;
						#endif
					}
					else
					{
						/* If current active session was not read correctly  */
						dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
					}
                }
                /* Request length is incorrect */
                else
                {
                	dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                }
            }
            else
            {
                /* Invalid session */
                dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
            	/* Report development error "DCM_E_SESSION_NOT_CONFIGURED " to DET module if the DET module is enabled */
            	DCM_DET_ERROR(DCM_DSC_ID , DCM_E_SESSION_NOT_CONFIGURED )
            }

        /* if negative response code is set , move the state to send the NRC to the tester */
        if(dataNegRespCode_u8 != 0x0)
        {
        	Dcm_stDsc_en     = DCM_DSP_DSC_ERROR;
        }
    }

    /* If the state is set to check for the permissions for session transition */
    if(Dcm_stDsc_en == DCM_DSP_DSC_CHECK_PERMISSION)
    {
        #if( ((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4))&& (DCM_CFG_NUM_SESSCTRL_PORT >0))
        /* Loop till all the RTE ports are called for session transition permission */
        /*MR12 RULE 14.2 VIOLATION: Loop control variable, Dcm_DspSesPortIdx_u8, has file scope. MISRA C:2012 Rule-14.2 */
        for ( ; Dcm_DspSesPortIdx_u8 < (uint8)Rte_NPorts_SessionControl_R(); Dcm_DspSesPortIdx_u8++)
        {
            /* Call the RTE port through the function pointer configured to check if session can be activated */
        	dataRetVal_u8 = ((Rte_Ports_SessionControl_R()[Dcm_DspSesPortIdx_u8]).Call_GetSesChgPermission)
                                   (s_stDspDscActiveSession_u8, Dcm_Dsp_Session[Dcm_ctDiaSess_u8].session_level);

			/* Check for infrastructure error by checking the MSB of the return value*/
			/*MR12 RULE VIOLATION: The is required for implementation*/
			if(Dcm_IsInfrastructureErrorPresent_b(dataRetVal_u8) != FALSE )
			{
				/* Set the return value as infrastructure error*/
				dataRetVal_u8 = DCM_INFRASTRUCTURE_ERROR;
				dataNegRespCode_u8 = DCM_E_GENERALREJECT;
			}
			if(dataRetVal_u8 != E_OK)
			{
				break;
			}
        }
        /* If all the RTE ports have given permission for session transition */
        if((Dcm_DspSesPortIdx_u8 == (uint8)Rte_NPorts_SessionControl_R()) && (dataNegRespCode_u8 == 0x00))
		#endif
		{
            /* Call the Application function to check if session can be activated */
        	dataRetVal_u8 = DcmAppl_DcmGetSesChgPermission(s_stDspDscActiveSession_u8,
                                                    Dcm_Dsp_Session[Dcm_ctDiaSess_u8].session_level,
                                                    &dataNegRespCode_u8);
		}
        /* If NRC is not set */
        if(dataNegRespCode_u8==0x00)
        {
            /* Processing is finished */
            if(dataRetVal_u8 == E_OK)
            {
                #if( ((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4))&& (DCM_CFG_NUM_SESSCTRL_PORT >0))
                /* Check if all the ports are called for permissions */
                if(Dcm_DspSesPortIdx_u8 >= (uint8)Rte_NPorts_SessionControl_R())
                #endif
                {
            		#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
            		/* If Session is mapped to perform Jump to Boot Loader, move the state to prepare for the Jump to Boot */
            		if((Dcm_Dsp_Session[Dcm_ctDiaSess_u8].sessionForBoot == DCM_OEM_BOOT)||
            		   (Dcm_Dsp_Session[Dcm_ctDiaSess_u8].sessionForBoot == DCM_SYS_BOOT))
            		{
            			Dcm_stDsc_en = DCM_DSP_DSC_WAIT;
            		}
            		/* Move the state to send the positive response */
            		else
					#endif
            		{
            			Dcm_stDsc_en = DCM_DSP_DSC_SEND_RESP;
            		}
                }
            }
            /* If the port needs more time to get the permission */
            else if(dataRetVal_u8 == DCM_E_PENDING)
            {
            	/* The application will be called again in the next cycle */
            }
            /* For any other return types */
            else
            {   /* Set negative response code */
            	dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
            }
        }
        /* If NRC is set */
        if(dataNegRespCode_u8 != 0x0)
        {
        	Dcm_stDsc_en     = DCM_DSP_DSC_ERROR;
        }
    }

    if(Dcm_stDsc_en == DCM_DSP_DSC_WAIT)
    {
#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
		if(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].sessionForBoot == DCM_OEM_BOOT )
		{   /* Call the API to perform Jump to Boot Loader */
			Dcm_JumpToBootLoader(DCM_JUMPTOBOOTLOADER,&dataNegRespCode_u8);
		}
		if(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].sessionForBoot == DCM_SYS_BOOT)
		{   /* Call the API to perform Jump to Boot Loader */
			Dcm_JumpToBootLoader(DCM_JUMPTOSYSSUPPLIERBOOTLOADER,&dataNegRespCode_u8);
		}
#endif
    }

    /* State to send positive response */
	if(Dcm_stDsc_en == DCM_DSP_DSC_SEND_RESP)
	{
		/* Update response data length */
		pMsgContext->resDataLen = DCM_DSP_DSC_RESP_LEN;
		/* Fill the requested diagnostic session in response buffer */
		pMsgContext->resData[0] = Dcm_ReqSess_u8;

		#if(DCM_CFG_DSP_DSC_SESRECINRESP != DCM_CFG_OFF)
		/* Convert P2Max in microseconds seconds to milliseconds by dividing the value by 1000 */
		dataTimingValue_u16         = (uint16)(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].P2_max_u32 / 1000u);
		pMsgContext->resData[1] = (uint8)(dataTimingValue_u16 >> 8u);
		pMsgContext->resData[2] = (uint8)(dataTimingValue_u16 & 0x00ffu);
		/* Convert P2StrMax in microseconds to 10 milliseconds resolution by dividing the value by 10000 */
		dataTimingValue_u16         = (uint16)(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].P2str_max_u32/10000u);
		pMsgContext->resData[3] = (uint8)(dataTimingValue_u16 >> 8u);
		pMsgContext->resData[4] = (uint8)(dataTimingValue_u16 & 0x00ffu);
		#endif
		/* Call the API to send response to tester */
		Dcm_ProcessingDone (pMsgContext);
	}

	/* State to send negative response */
    if(Dcm_stDsc_en == DCM_DSP_DSC_ERROR)
    {
    	/* If negative response code is not set, send NRC 0x22 */
    	if(dataNegRespCode_u8==0x00)
    	{
    		dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
    	}
    	/* Reset the DSC state machine */
		Dcm_stDsc_en = DCM_DSP_DSC_INIT;
		/* Call the API to prepare negative response */
		Dcm_SetNegResponse(pMsgContext, dataNegRespCode_u8);
		/* Call the API to send the response */
		Dcm_ProcessingDone (pMsgContext);
    }
	return;
}

/**
 **************************************************************************************************
 * Dcm_Dsp_DscChgSession : This function performs the following
 *                     1. Check for Session transitions default - Non default etc
 *                     2. Updating the Session Timers
 *                     3. Activate New Session using Dcm_SetSessCtrlType.
 *                     4. Change the state of DSC state machine to DCM_DSP_DSC_INIT.
 *
 * \param           status    Status of Tx confirmation function
 *
 *
 * \dataRetVal_u8          None
 * \seealso
 *
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_Dsp_DscChgSession(VAR(Dcm_ConfirmationStatusType,AUTOMATIC) status)
{
    VAR(uint8,AUTOMATIC) dataReqSess_u8;  /* Variable to store the requested session */

    if ( (status == DCM_RES_POS_OK) || (status == DCM_RES_POS_NOT_OK) )
    {
       /* The requested session is activated for positive as well as negative confirmations of a positive response.
       This is to avoid a situation of instability if the Application has already prepared for a change in security,
       but the Tx confirmation of positive response to tester is negative*/
        if(Dcm_stDsc_en == DCM_DSP_DSC_SEND_RESP)
        {
            /* Store the requested session from array index Dcm_ctDiaSess_u8 */
            dataReqSess_u8  = Dcm_Dsp_Session[Dcm_ctDiaSess_u8].session_level;

            /* Update the P2 Timer values */
            Dcm_DsldSetsessionTiming(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].P2str_max_u32,
                                      Dcm_Dsp_Session[Dcm_ctDiaSess_u8].P2_max_u32);

            /* FC_VariationPoint_START */
			#if (DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)
			/*MR12 RULE VIOLATION: The is required for implementation*/
            if((dataReqSess_u8 == DCM_DEFAULT_SESSION) && (Dcm_Dsp_PlantModeStatus_b != FALSE))
            {
            	/*Exit Plant mode*/
				/*MR12 RULE VIOLATION: The is required for implementation*/
				DCM_Dsp_PlantModeActivation (FALSE);
            }
			#endif
            /* FC_VariationPoint_END */
            /* Activate New Session requested */
            Dcm_SetSesCtrlType(dataReqSess_u8);
        }
    }
    /* Call the initialization function of DSC service to reset the DSC state */
    Dcm_Dsp_DscIni();
    return;
}

/**
 **************************************************************************************************
 * Dcm_GetP2Timings :
 *  This API is used to get the timings of a particular session. This API is used in jump to boot
 *  feature implementation to retrieve the same session timings.
 *
 * \param           dP2Timing_pu32: Pointer to P2max timings of the session requested
 * \param           dP2StarTiming_pu32: Pointer to P2Starmax timings of the session requested
 * \param           dSessionId_u8: Session Id for which timings have to be retrieved
 *
 * \dataRetVal_u8          None
 * \seealso
 *
 **************************************************************************************************
 */
#if(DCM_CFG_RESTORING_ENABLED != DCM_CFG_OFF)
FUNC(void, DCM_CODE) Dcm_GetP2Timings(
                                        P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) dP2Timing_pu32,
                                        P2VAR(uint32,AUTOMATIC,DCM_INTERN_DATA) dP2StarTiming_pu32,
                                        VAR(Dcm_SesCtrlType, AUTOMATIC) dSessionId
                                     )
{
    VAR(uint8_least,AUTOMATIC)  idxSessionId_qu8;
    /* Find the matching session ID */
    for(idxSessionId_qu8 = 0; idxSessionId_qu8 < DCM_CFG_DSP_NUMSESSIONS; idxSessionId_qu8++)
    {
        if (dSessionId == Dcm_Dsp_Session[idxSessionId_qu8].session_level)
        {
            /* Matching session ID found, get the timing values */
            SchM_Enter_Dcm_DsldTimer_NoNest();
            *dP2Timing_pu32 = Dcm_Dsp_Session[idxSessionId_qu8].P2_max_u32;
            *dP2StarTiming_pu32 = Dcm_Dsp_Session[idxSessionId_qu8].P2str_max_u32;
            SchM_Exit_Dcm_DsldTimer_NoNest();
            /* Break the search for session ID as it is already found */
            break;
        }
        else
        {
            /* This session is not matching */
        	/* Report development error "DCM_E_SESSION_NOT_CONFIGURED " to DET module if the DET module is enabled */
        	DCM_DET_ERROR(DCM_GETP2TIMINGS_ID , DCM_E_SESSION_NOT_CONFIGURED )
        }
    }
    return;
}
#endif

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.9.0.0; 0     20.11.2014 PJR4KOR
*   CSCRM00725114
* 
* AR40.8.0.0; 3     17.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 2     16.07.2014 GET1COB
*   CSCRM00686860
* 
* AR40.8.0.0; 1     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 0     12.07.2014 GIN9COB
*   CSCRM00692689
* 
* AR40.7.0.0; 4     12.12.2013 GET1COB
*   CSCRM00602696
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     14.11.2013 GIN9COB
*   CSCRM00586062
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
