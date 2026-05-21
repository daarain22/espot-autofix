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
* $Name______:DcmDspUds_Uds_DcmConfirmation$
* $Variant___:AR40.10.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Uds_Inf.h"
/* FC_VariationPoint_START */
#if (DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_PlantModeActivation_Prot.h"
#endif
/* FC_VariationPoint_END */

#if (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)

/**
 **************************************************************************************************
 * Dsp_DcmConfirmation : API used for confirmation of response sent
 *
 * \param           dataIdContext_u8
 *                  dataRxPduId_u8
 *                  status
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_CODE) Dcm_DspConfirmation(
                                        VAR(Dcm_IdContextType,AUTOMATIC) dataIdContext_u8,
                                        VAR(PduIdType,AUTOMATIC) dataRxPduId_u8,
                                        VAR(uint16,AUTOMATIC)dataSourceAddress_u16,
                                        VAR(Dcm_ConfirmationStatusType,AUTOMATIC) status
                                       )
{
    #if(DCM_CFG_APPLTXCONF_REQ == DCM_CFG_OFF)
    /* Unused argument */
    (void)dataRxPduId_u8;
    #else
    VAR(boolean, AUTOMATIC) stApplTxConfirmInd_b; /* boolean to hold the Tx confirmation indication to application */
    /* Set the default value as FALSE */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    stApplTxConfirmInd_b = FALSE;
    #endif


    switch(dataIdContext_u8)
    {
        case DCM_DSP_SID_DIAGNOSTICSESSIONCONTROL:
        {
            #if(DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF)

            if ( (status == DCM_RES_POS_OK) || (status == DCM_RES_POS_NOT_OK) )
            {
				#if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
            	(void)SchM_Switch_Dcm_DcmDiagnosticSessionControl(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].SessionMode);
				#endif
            	(void)DcmAppl_Switch_DcmDiagnosticSessionControl(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].session_level);
    			#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
				if(Dcm_BootLoaderState_en == DCM_BOOT_STORE_WARMINIT)
				{   /* Perform reset by calling the SchM/DcmAppl API */
					#if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
					(void)SchM_Switch_Dcm_DcmEcuReset(RTE_MODE_DcmEcuReset_EXECUTE);
					#endif
					(void)DcmAppl_Switch_DcmExecuteDscReset(Dcm_Dsp_Session[Dcm_ctDiaSess_u8].session_level);
					(void)DcmAppl_Switch_DcmExecuteReset();
				}
				#endif
            }
            /* Call DSC function to change session */
            Dcm_Dsp_DscChgSession(status);

            #endif
            break;
        }
        case DCM_DSP_SID_SECURITYACCESS:
        {
            #if(DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)
            /* Tx confirmation for SECA */
            Dcm_Dsp_SecaChgSecurity(status);
            #endif
            break;
        }
        case DCM_DSP_SID_ECURESET:
        {
            #if(DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF)
            /* Check if reset function needs to be executed */
        	if((status == DCM_RES_POS_OK)||(status == DCM_RES_POS_NOT_OK))
        	{
				#if(DCM_CFG_APPLTXCONF_REQ != DCM_CFG_OFF)
				/* Give application tx confirmation before the reset happens */
				DcmAppl_DcmConfirmation(dataIdContext_u8,dataRxPduId_u8,dataSourceAddress_u16,status);
				/* Set the variable to indicate the application TX confirmation is already provided */
				/*MR12 RULE VIOLATION: The is required for implementation*/
				stApplTxConfirmInd_b = TRUE;
				#else
				(void)dataSourceAddress_u16;
				#endif
				#if(DCM_CFG_RESPOND_REQ_AFTERECURESET == DCM_CFG_OFF)
				/*MR12 RULE VIOLATION: The is required for implementation*/
				Dcm_acceptRequests_b = FALSE;
				#endif
#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)
                if(Dcm_BootLoaderState_en == DCM_BOOT_STORE_WARMINIT)
                {
                    Dcm_ResetBootLoader();
                }
#endif
				#if ((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
				(void)SchM_Switch_Dcm_DcmEcuReset(RTE_MODE_DcmEcuReset_EXECUTE);
                #endif
				(void)DcmAppl_Switch_DcmExecuteEcuReset(Dcm_dataEcuRType_u8);
				(void)DcmAppl_Switch_DcmExecuteReset();
           }
            #endif
            break;
        }
        /* FC_VariationPoint_START */
        case DCM_DSP_SID_PLANTMODEACTIVATION:
        {
			#if(DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)
            if((status == DCM_RES_POS_OK) && (Dcm_PlantModeActivation_en == DCM_PLANTMODE_INIT2))
             {
            	/* switch to plant mode*/
                /*MR12 RULE VIOLATION: The is required for implementation*/
            	DCM_Dsp_PlantModeActivation (TRUE);

              }
			#endif
            break;
        }
        /* FC_VariationPoint_END */
         case DCM_DSP_SID_READDTCINFORMATION:
            {
                #if((DCM_CFG_DSP_READDTCINFORMATION_ENABLED != DCM_CFG_OFF) && (DCM_PAGEDBUFFER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RDTCPAGEDBUFFERSUPPORT != DCM_CFG_OFF))
                /* Set the state of main state machine to Initialized state */
                Dcm_Dsp_ReadDTCInfo_Ini();
                #endif
                break;
            }

		 case DCM_DSP_SID_READDATABYIDENTIFIER:
		{
			#if((DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RDBIPAGEDBUFFERSUPPORT != DCM_CFG_OFF))
			/* Set the state of main state machine to Initialized state */
			Dcm_Dsp_RdbiIni();
			#endif
			break;
		}

        case DCM_DSP_SID_COMMUNICATIONCONTROL:
        {
#if( DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF)
	        if((status == DCM_RES_POS_OK)||(status == DCM_RES_POS_NOT_OK))
			{
	        	Dcm_DspCommunicationControlSwitchMode();
			}
#endif
        	break;
        }
        case DCM_DSP_SID_REQUESTUPLOAD:
        {
#if( DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)
            if(status == DCM_RES_POS_OK)
            {
                Dcm_DspActivateRequestUploadPermission();
            }
#endif
            break;
        }
        case DCM_DSP_SID_REQUESTTRANSFEREXIT:
        {
#if( DCM_CFG_DSP_REQUESTTRANSFEREXIT_ENABLED != DCM_CFG_OFF)
            if(status == DCM_RES_POS_OK)
            {
                Dcm_DspDeactivateRequestUploadPermission();
            }
#endif
            break;
        }
        default:
        {
            #if(DCM_CFG_APPLTXCONF_REQ == DCM_CFG_OFF)
            (void)status;
            (void)dataIdContext_u8;
            #endif
            break;
        }
    }

    #if(DCM_CFG_APPLTXCONF_REQ != DCM_CFG_OFF)
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if (FALSE == stApplTxConfirmInd_b)
    {
#if(DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF)
        if(dataIdContext_u8 == DCM_DSP_SID_INPUTOUTPUTCONTROLBYIDENTIFIER)
        {
            /*MR12 RULE VIOLATION: The is required for implementation*/
            Dcm_SetFlagforIOCBI(TRUE);
        }
#endif
#if(DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)
        if(dataIdContext_u8 == DCM_DSP_SID_ROUTINECONTROL)
        {
            /*MR12 RULE VIOLATION: The is required for implementation*/
            Dcm_SetFlagforRC(TRUE);
        }
#endif
        DcmAppl_DcmConfirmation(dataIdContext_u8,dataRxPduId_u8,dataSourceAddress_u16,status);
#if(DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF)
        if(dataIdContext_u8 == DCM_DSP_SID_INPUTOUTPUTCONTROLBYIDENTIFIER)
        {
            Dcm_SetFlagforIOCBI(FALSE);
        }
#endif
#if(DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)
        if(dataIdContext_u8 == DCM_DSP_SID_ROUTINECONTROL)
        {
            Dcm_SetFlagforRC(FALSE);
        }
#endif
    }
	#else
    (void)dataSourceAddress_u16;
    #endif

}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 3     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 2     01.07.2015 GET1COB
*   CSCRM00688177
* 
* AR40.10.0.0; 1     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* AR40.10.0.0; 0     14.05.2015 CRA4KOR
*   CSCRM00737827
* 
* AR40.8.0.0; 5     03.04.2014 CRA4KOR
*   CSCRM00631437
* 
* AR40.8.0.0; 4     03.04.2014 GET1COB
*   CSCRM00642841
* 
* AR40.8.0.0; 3     02.04.2014 GET1COB
*   CSCRM00645621
* 
* AR40.8.0.0; 2     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.8.0.0; 1     17.03.2014 PMJ3KOR
*   CSCRM00620467
* 
* AR40.8.0.0; 0     13.02.2014 GET1COB
*   CSCRM00577974
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
