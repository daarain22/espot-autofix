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
* $Name______:DcmDspUds_Seca$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"

#if ( ( DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF ) && ( DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF ) )
#include "DcmDspUds_Seca_Priv.h"
#define DCM_START_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(uint8, DCM_VAR)  Dcm_DspSecTabIdx_u8;       /* Security table index */
VAR(uint8, DCM_VAR)  Dcm_DspSecAccType_u8;      /* Security Access type requested */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(uint8, DCM_VAR)		  s_stCmpKey_u8;   /* Status of comparison of Key              */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(Dcm_SecLevelType, DCM_VAR)    s_dataSecLevel_u8;     /* Local variable to store Security level    */
#define DCM_STOP_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(uint8_least, DCM_VAR)  s_idxSecTab_qu8;    /* Local variable to store table index       */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR(boolean, DCM_VAR)      s_flgApplFuncCall_b;  /* This is set if  DcmAppl_StoreDelayCount is called in the pending state*/
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_DcmSecurityAccess :
 * This function is called by DSD, when SID is set to 0x27, this service is provided in DSP module
 * and configured in DCM identifier table.
 * Security Access service is used to unlock a particular security level when needed to process a
 * specific service active only in certain security level. Tester will request for a seed with the
 * security level to be unlocked, ECU will send the Seed and when it gets the request key request
 * compares the key with the internally stored key and unlocks the security level if keys are same.
 *
 *
 * \param           pMsgContext    Pointer to message structure
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_CODE) Dcm_DcmSecurityAccess (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    P2VAR(void,AUTOMATIC, DCM_INTERN_DATA) ptrSecaFnc;
    P2CONST(Dcm_Dsp_Security_t,AUTOMATIC,DCM_INTERN_DATA) ptrSecurityConfig;
    VAR(uint8_least,AUTOMATIC)        idxLoopSeed_qu8;    /* Local variable to traverse the loop        */

#if(DCM_CFG_DSP_SECA_STORESEED != DCM_CFG_OFF)
    VAR(uint8_least,AUTOMATIC)        idxSeed_qu8;      /* Loop variable for Seed index              */
#endif
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8;    /* Local variable for Negative Response Code */
	VAR(uint8,AUTOMATIC)              dataSecAccType_u8;   /* Local variable to store Access type       */
    VAR(uint8,AUTOMATIC)              dataSubFunc_u8;     /* Local variable to store sub-function       */
    VAR(uint8,AUTOMATIC)              nrSeedLen_u8;      /* Local variable to store Seed Length       */
	VAR(Dcm_Dsp_SecaStates_ten,AUTOMATIC) stSeca_en;   /* Seca status                               */
    VAR(Std_ReturnType,AUTOMATIC)     dataRetGetSecLevel_u8; /* return for Dcm_GetSecurityLevel           */
    VAR(Dcm_SecLevelType,AUTOMATIC)   dataGetSecurityLevel_u8;/* Variable for current active security level */
    VAR(Std_ReturnType,AUTOMATIC)     dataRetGetSeed_u8;      /* Return type of XXX_GetSeed API            */
	VAR(Std_ReturnType,AUTOMATIC)     dataRetValue_u8;
    VAR(uint32,AUTOMATIC)             nrDelay_u32;       /* DelayTimer variable for Updated DelayTime */

#if(DCM_CFG_DSP_SECA_STORESEED != DCM_CFG_OFF)
    VAR(boolean,AUTOMATIC)            stBuffer_b;       /* Status Of the Seed Buffer                 */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    stBuffer_b = FALSE;                                 /* Setting Seed Buffer State to False */
#endif

    dataNegRespCode_u8  = 0x0;                               /* Initialise NRC to 0  */
    stSeca_en = Dcm_DspSecaStatus_en;                /* Get the SECA status  */

    /* Seed / key Request state */
    if(stSeca_en == DCM_DSP_SECA_REQUEST)
    {
		/* Copy the subfunction */
            dataSubFunc_u8    = pMsgContext->reqData[0];

            /* If this is a seed request */
            if((dataSubFunc_u8 & 0x01u) > 0u)
            {
                /* Request is Valid Seed Request.Get requested Access Type */
                dataSecAccType_u8 = dataSubFunc_u8;

                /* Evaluate the Security Level requested */
                s_dataSecLevel_u8 = ((dataSecAccType_u8 + 1u)>>1u);

                /* Check whether the requested security level is configured in ECU */
                /* MR12 RULE VIOLATION:This is required for implementation*/
                for(s_idxSecTab_qu8=0; (s_idxSecTab_qu8 < DCM_CFG_DSP_NUMSECURITY) &&
                    (Dcm_Dsp_Security[s_idxSecTab_qu8].Security_level_u8 != s_dataSecLevel_u8); s_idxSecTab_qu8++)
                {
                    /* Do Nothing */
                }
                /* Security level is configured */
                if(s_idxSecTab_qu8 < DCM_CFG_DSP_NUMSECURITY)
                {
                    ptrSecurityConfig = &Dcm_Dsp_Security[s_idxSecTab_qu8];
                    /* Check if the requested security level is allowed in the active session */
                    if((Dcm_DsldGetActiveSessionMask_u32() & ptrSecurityConfig->numSessBitMask_u32) != 0u)
                    {
                    /* Check for the request length */
                        if(pMsgContext->reqDataLen != (0x01u + ptrSecurityConfig->AccDataRecsize_u8))
                        {
                               /* Set the negative response as request length is incorrect ($13) */
                               dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                        }
                        else if((ptrSecurityConfig->NumAttLock_u8 > 0) &&
                           (Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8 >= ptrSecurityConfig->NumAttLock_u8))
                        {
                            dataNegRespCode_u8 = DCM_E_EXCEEDNUMBEROFATTEMPTS;
                        }

#if (DCM_CFG_DSP_DELAYTIMERMONITORING == DCM_PRV_REQUEST_SEED)
                        /* Check if time monitoring is required for Seed Request and Delay time is active */
                        else if(Dcm_Dsp_Seca[s_idxSecTab_qu8].Residual_delay_u32 > Dcm_Dsp_SecaGlobaltimer_u32)
                        {
                            dataNegRespCode_u8 = DCM_E_REQUIREDTIMEDELAYNOTEXPIRED;
                        }
#endif
                        else
                        {
                            /* Get the current active security level */
                            dataRetGetSecLevel_u8 = Dcm_GetSecurityLevel(&dataGetSecurityLevel_u8);

                            /* if the current security was read without any errors */
                            if(dataRetGetSecLevel_u8 == E_OK)
                            {
                                Dcm_DspSecTabIdx_u8  = (uint8)(s_idxSecTab_qu8);/* Update Security table index */
                                Dcm_DspSecAccType_u8 = dataSecAccType_u8;        /* Store the Access Type       */

                                /* Check if the request security is the current active security */
                                /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                if(dataGetSecurityLevel_u8 == s_dataSecLevel_u8)
                                {
                                    /* Fill the response buffer */
                                    pMsgContext->resData[0] = dataSecAccType_u8;

                                    /* Fill 0x00 for all bytes of Seed size */
			/* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                    for(idxLoopSeed_qu8=1;(idxLoopSeed_qu8 <=ptrSecurityConfig->Seed_size_u8);
                                        idxLoopSeed_qu8++)
                                    {
                                        pMsgContext->resData[idxLoopSeed_qu8] = 0x00;
                                    }
                                    /* Update Response Data Length */
                                    pMsgContext->resDataLen = (uint8)idxLoopSeed_qu8;

                                    /* Move back to Request seed state */
                                    stSeca_en =  DCM_DSP_SECA_REQUEST;
                                    /* Resetting Stored AccessType */
                                    Dcm_DspSecAccType_u8 = 0x0;
                                    /* Resetting Security Index */
                                    Dcm_DspSecTabIdx_u8  = 0x0;
                                }
                                /* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                /* New security level is requested to unlock */
                                else
                                {
#if(DCM_CFG_DSP_SECA_STORESEED != DCM_CFG_OFF)
                                    /* Copy seed length to local variable */
                                    nrSeedLen_u8 = ptrSecurityConfig->Seed_size_u8;

                                    /* Fill the seed stored in Request Seed state */
                                    for(idxSeed_qu8 =0; (idxSeed_qu8 < nrSeedLen_u8); idxSeed_qu8++)
                                    {
                                        /* Check if SeedBuffer is valid */
                                        if(Dcm_Dsp_Seca[s_idxSecTab_qu8].SeedBuff[idxSeed_qu8] != 0x0)
                                        {
                                            /* SeedBuffer has Valid Data Proceed Restoration */
                                            /*MR12 RULE VIOLATION: The is required for implementation*/
                                            stBuffer_b = TRUE;
                                            break;
                                        }
                                    }
                                    /* Check for Valid BuffState for Seed Restoration */
                                    /*MR12 RULE VIOLATION: The is required for implementation*/
                                    if(stBuffer_b != FALSE)
                                    {
                                        /* Fill the seed stored in Request Seed state */
                                        for(idxSeed_qu8 =0; (idxSeed_qu8 < nrSeedLen_u8); idxSeed_qu8++)
                                        {
                                            /* Store the seed in the response buffer */
                                            pMsgContext->resData[idxSeed_qu8 + 0x1u] = Dcm_Dsp_Seca[s_idxSecTab_qu8].SeedBuff[idxSeed_qu8];
                                        }
                                            /* Fill the Access Type in the response buffer */
                                            pMsgContext->resData[0] = dataSubFunc_u8;

                                            /* Update response data length */
                                            pMsgContext->resDataLen = (Dcm_MsgLenType)(idxSeed_qu8 + 1u);
                                    }
			/* MR12 RULE VIOLATION: Nesting of control structures (statements) exceeds 15 - program is non-conforming - The code should be  reached after multiple checks done prior to this */
                                    else
#endif
                                    {
                                        /* Set state to GENSEED state */
                                        stSeca_en = DCM_DSP_SECA_GENSEED;
                                    }

                                }
                            }
                            else
                            {
                                /* Set the negative response */
                                dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
                            }
                        }
                    }
                    else
                    {
                        /* Requested security level is not allowed in the current session */
                        /* It is assumed, this subfunction has been allowed in any one other sessions at least */
                        /* Configuration tool should have taken care of this point */
                        dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTEDINACTIVESESSION;
                    }
                }
                else
                {
                    /* Security level is not configured */
                    dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
                }

            }
            else
            {



	                if(dataSubFunc_u8 != 0x0)
	                {
	                    /* Calculate Security level from Sub function sent */
	                    s_dataSecLevel_u8 = (dataSubFunc_u8 >> 1u);

	                    /* Check whether the sent Access Type (security level) is configured in ECU */
	                    /* MR12 RULE VIOLATION: Loop control variable, s_idxSecTab_qu8, has file scope. MISRA C:2012 Rule-14.2 */
	                    for(s_idxSecTab_qu8=0; (s_idxSecTab_qu8 < DCM_CFG_DSP_NUMSECURITY) &&
	                        (Dcm_Dsp_Security[s_idxSecTab_qu8].Security_level_u8 != s_dataSecLevel_u8); s_idxSecTab_qu8++)
	                    {
	                        /* Do Nothing */
	                    }

	                    /* Security level is configured */
	                    if(s_idxSecTab_qu8 >= DCM_CFG_DSP_NUMSECURITY)
	                    {
	                        /* Set the Negative response as security level is not configured */
	                        dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
	                    }
	                    else
	                    {
	                        ptrSecurityConfig =&Dcm_Dsp_Security[s_idxSecTab_qu8];
	                        /* Calculate the security level from the stored AccessType received in Request Seed*/
	                        s_dataSecLevel_u8   = ((Dcm_DspSecAccType_u8+1)>>1u);

	                        /* Check if the requested security level is allowed in the active session */
	                        if((Dcm_DsldGetActiveSessionMask_u32() & ptrSecurityConfig->numSessBitMask_u32) != 0u)
	                        {
	                            /* Check if the seed was sent for the same Security Level */
	                            if(dataSubFunc_u8 != (Dcm_DspSecAccType_u8+1u))
	                            {
	                                 /* Set the negative response as request length is incorrect ($24) */
	                                 dataNegRespCode_u8 = DCM_E_REQUESTSEQUENCEERROR;
	                            }
	                            /* Check whether the length of the key sent by tester is correct */
	                            else if(pMsgContext->reqDataLen != (ptrSecurityConfig->Key_size_u8 + 1u))
	                            {
	                                 /* Set the negative response as request length is incorrect ($13) */
	                                 dataNegRespCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
	                            }
	    #if (DCM_CFG_DSP_DELAYTIMERMONITORING == DCM_PRV_SEND_KEY)
	                            /* Check if the Delay timer monitoring is required and Delay timer is running */
	                            else if(Dcm_Dsp_Seca[s_idxSecTab_qu8].Residual_delay_u32 > Dcm_Dsp_SecaGlobaltimer_u32)
	                            {
	                                dataNegRespCode_u8 = DCM_E_REQUIREDTIMEDELAYNOTEXPIRED;
	                            }
	    #endif
	                            else
	                            {
	                                /* Move the state to DCM_DSP_SECA_COMPAREKEY */
	                                stSeca_en =  DCM_DSP_SECA_COMPAREKEY;
	                            }
	                        }
	                        else
	                        {
	                            /* Requested security level is not allowed in the current session */
	                            /* It is assumed, this subfunction has been allowed in any one other sessions at least */
	                            /* Configuration tool should have taken care of this point */
	                            dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTEDINACTIVESESSION;
	                        }
	                    }
	                }
	                else
	                {
	                    /* Security level is not configured */
	                    dataNegRespCode_u8 = DCM_E_SUBFUNCTIONNOTSUPPORTED;
	                }
				}





    }
    /* Compare Key State */
    if(stSeca_en == DCM_DSP_SECA_COMPAREKEY)
    {

        /* Calculate the security level */
        s_dataSecLevel_u8  = ((Dcm_DspSecAccType_u8+1)>>1u);

        /* Copy the security table index */
        s_idxSecTab_qu8 = Dcm_DspSecTabIdx_u8;

        ptrSecurityConfig = &Dcm_Dsp_Security[s_idxSecTab_qu8];

        ptrSecaFnc= ptrSecurityConfig->Dsp_CompareKey_fp;

		/*Set the s_flgApplFuncCall_b to  FALSE*/
		/*MR12 RULE VIOLATION: The is required for implementation*/
		s_flgApplFuncCall_b = FALSE;
        /* Call the function to check whether the received key is Valid Key */
#if(DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF)
        if(ptrSecurityConfig->usePort == USE_ASYNCH_CLIENT_SERVER)
        {
        	/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        	s_stCmpKey_u8 = (*(Dcm_CompareKey_ptr1)(ptrSecaFnc))(&(pMsgContext->reqData[1]),Dcm_DspSecaOpStatus_u8);
        }
#endif
#if(DCM_CFG_DSP_USE_SYNCH_CLIENT_SERVER != DCM_CFG_OFF)
        if(ptrSecurityConfig->usePort == USE_SYNCH_CLIENT_SERVER)
        {
        	/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        	s_stCmpKey_u8 = (*(Dcm_CompareKey_ptr2)(ptrSecaFnc))(&(pMsgContext->reqData[1]));
        }
#endif
#if(DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF)
        if(ptrSecurityConfig->usePort == USE_ASYNCH_FNC)
        {
        	/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        	s_stCmpKey_u8 = (*(Dcm_CompareKey_ptr3)(ptrSecaFnc))(ptrSecurityConfig->Key_size_u8,&(pMsgContext->reqData[1]),Dcm_DspSecaOpStatus_u8);
        }
#endif
#if(DCM_CFG_DSP_USE_SYNCH_FNC != DCM_CFG_OFF)
        if(ptrSecurityConfig->usePort == USE_SYNCH_FNC)
        {
        	/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        	s_stCmpKey_u8 = (*(Dcm_CompareKey_ptr4)(ptrSecaFnc))(ptrSecurityConfig->Key_size_u8,&(pMsgContext->reqData[1]));
        }
#endif
        /* Check for infrastructure errors in case of rte*/
		/*MR12 RULE VIOLATION: The is required for implementation*/
        if((Dcm_IsInfrastructureErrorPresent_b(s_stCmpKey_u8) != FALSE) && ((ptrSecurityConfig->usePort == USE_ASYNCH_CLIENT_SERVER) || (ptrSecurityConfig->usePort == USE_SYNCH_CLIENT_SERVER)))
        {
        	/* Set the negative response */
        	dataNegRespCode_u8 = DCM_E_GENERALREJECT;
        	Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;
        }
        /* If the Key is valid then Unlock security level */
        else if(s_stCmpKey_u8 == E_OK)
        {
        	Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;
        	/* Reset Failed Attempt Counter */
            Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8 = 0;
            /* Give Notification to DcmAppl that KEY is VALID */

            /* Fill response bytes */
            pMsgContext->resData[0] = (Dcm_DspSecAccType_u8+1);
            pMsgContext->resDataLen = 0x1;
			/* Give Notification to DcmAppl that KEY is VALID */
			if(DCM_E_PENDING == DcmAppl_DcmSecaValidKey((uint8)s_idxSecTab_qu8) )
			{
				stSeca_en = DCM_DSP_SECA_PENDING;
			}
			else
			{
			/* Call the DcmAppl API to store Delay count for this security level in NVM */

				if(DCM_E_PENDING == DcmAppl_StoreDelayCount(s_dataSecLevel_u8, Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8))
				{
				    /*MR12 RULE VIOLATION: The is required for implementation*/
					s_flgApplFuncCall_b = TRUE;
					stSeca_en = DCM_DSP_SECA_PENDING;

				}
				else
				{
					stSeca_en = DCM_DSP_SECA_PROCESSING;
				}
			}

        }
        else if(s_stCmpKey_u8 == DCM_E_PENDING)
        {
        	Dcm_DspSecaOpStatus_u8 = DCM_PENDING;
        }
        else if((s_stCmpKey_u8 == DCM_E_COMPARE_KEY_FAILED) ||(s_stCmpKey_u8 == E_NOT_OK))
        {
        	Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;


            if(Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8 < 0xFF)
            {
                /* Increment failed attempts counters */
                Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8++;
            }

            /* Give Notification to DcmAppl that KEY is INVALID */
			if( DCM_E_PENDING == DcmAppl_DcmSecaInvalidKey((uint8)s_idxSecTab_qu8))
			{
				stSeca_en =DCM_DSP_SECA_PENDING;
			}
			else
			{
				/* Call the DcmAppl API to store Delay count for this security level in NVM */

				if(DCM_E_PENDING==DcmAppl_StoreDelayCount(s_dataSecLevel_u8, Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8))
				{
				    /*MR12 RULE VIOLATION: The is required for implementation*/
					s_flgApplFuncCall_b = TRUE;
					stSeca_en = DCM_DSP_SECA_PENDING;

				}
				else
				{
					stSeca_en = DCM_DSP_SECA_PROCESSING;
				}
			}
        }
        else
        {
            /* Set the negative response */
            dataNegRespCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
            Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;
        }
    }
    /* Generate Seed State */
    if(stSeca_en == DCM_DSP_SECA_GENSEED)
    {
        ptrSecurityConfig= &Dcm_Dsp_Security[Dcm_DspSecTabIdx_u8];
        ptrSecaFnc = ptrSecurityConfig->Dsp_GetSeed_fp;
        /* State to calculate and send the seed value */
        dataRetGetSeed_u8 = E_NOT_OK;
        /* Copy the seed length to local variable */
        nrSeedLen_u8  = ptrSecurityConfig->Seed_size_u8;
#if(DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF)
        if(ptrSecurityConfig->usePort == USE_ASYNCH_CLIENT_SERVER)
        {
        	if(ptrSecurityConfig->AccDataRecsize_u8!=0)
        	{
        		/* Call the RTE port configured for this security level */
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr)(ptrSecaFnc))( &(pMsgContext->reqData[1]),
        				Dcm_DspSecaOpStatus_u8,
        				&(pMsgContext->resData[1]),
        				&dataNegRespCode_u8
        		);
        	}
        	else
        	{
#if (DCM_CFG_RTE_VERSION_USED == DCM_PRV_AR_4_0_2)
        		/* Call the RTE port configured for this security level */
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr)(ptrSecaFnc))(NULL_PTR,Dcm_DspSecaOpStatus_u8,
        				&(pMsgContext->resData[1]),
        				&dataNegRespCode_u8);
#endif
#if (DCM_CFG_RTE_VERSION_USED == DCM_PRV_AR_4_0_2_HYBRID)
        		/* Call the RTE port configured for this security level */
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr3)(ptrSecaFnc))(Dcm_DspSecaOpStatus_u8,
        				&(pMsgContext->resData[1]),
        				&dataNegRespCode_u8);
#endif
        	}
        }
#endif
#if(DCM_CFG_DSP_USE_SYNCH_CLIENT_SERVER != DCM_CFG_OFF)
        if((ptrSecurityConfig->usePort == USE_SYNCH_CLIENT_SERVER))
        {
        	if(ptrSecurityConfig->AccDataRecsize_u8!=0)
        	{
        		/* Call the RTE port configured for this security level */
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr1)(ptrSecaFnc))( &(pMsgContext->reqData[1]),
        				&(pMsgContext->resData[1]),
        				&dataNegRespCode_u8
        		);
        	}
        	else
        	{
#if ((DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4)||(DCM_CFG_RTE_VERSION_USED == DCM_PRV_AR_4_0_2))
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr1)(ptrSecaFnc)) ((NULL_PTR),
        		        			&(pMsgContext->resData[1]),
        		        			&dataNegRespCode_u8
        		        			);
#else
        		/* Call the RTE port configured for this security level */
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr2)(ptrSecaFnc))( &(pMsgContext->resData[1]),
        							&dataNegRespCode_u8
        							);
#endif
        	}
        }
#endif
#if(DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF)
        if(ptrSecurityConfig->usePort == USE_ASYNCH_FNC)
        {
        	if(ptrSecurityConfig->AccDataRecsize_u8!=0)
        	{
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr4)(ptrSecurityConfig->Dsp_GetSeed_fp))(
        				s_dataSecLevel_u8,               /* Security Level */
        				nrSeedLen_u8, /* Seed size */
        				ptrSecurityConfig->AccDataRecsize_u8,/*ADR size*/
        				&(pMsgContext->reqData[1]),/* Security Access Data Record */
        				&(pMsgContext->resData[1]), /* Buffer for Seed */
        				Dcm_DspSecaOpStatus_u8,
        				&dataNegRespCode_u8);
        	}
        	else
        	{
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr4)(ptrSecaFnc))(
        				s_dataSecLevel_u8,               /* Security Level */
        				nrSeedLen_u8, /* Seed size */
        				ptrSecurityConfig->AccDataRecsize_u8,/*ADR size*/
        				NULL_PTR,/* Security Access Data Record */
        				&(pMsgContext->resData[1]), /* Buffer for Seed */
        				Dcm_DspSecaOpStatus_u8,
        				&dataNegRespCode_u8);
        	}
        }
#endif
#if(DCM_CFG_DSP_USE_SYNCH_FNC != DCM_CFG_OFF)
        if(ptrSecurityConfig->usePort == USE_SYNCH_FNC)
        {
        	if(ptrSecurityConfig->AccDataRecsize_u8!=0)
        	{
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr5)(ptrSecaFnc))(
        				s_dataSecLevel_u8,               /* Security Level */
        				nrSeedLen_u8, /* Seed size */
        				ptrSecurityConfig->AccDataRecsize_u8,/*ADR size*/
        				&(pMsgContext->reqData[1]),/* Security Access Data Record */
        				&(pMsgContext->resData[1]), /* Buffer for Seed */
        				&dataNegRespCode_u8
        		);
        	}
        	else
        	{
        		/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
        		dataRetGetSeed_u8 = (*(Dcm_GetSeed_ptr5)(ptrSecaFnc))(
        				s_dataSecLevel_u8,               /* Security Level */
        				nrSeedLen_u8, /* Seed size */
        				ptrSecurityConfig->AccDataRecsize_u8,/*ADR size*/
        				NULL_PTR,/* Security Access Data Record */
        				&(pMsgContext->resData[1]), /* Buffer for Seed */
        				&dataNegRespCode_u8
        		);
        	}
        }
#endif
#if((DCM_CFG_DSP_USE_SYNCH_CLIENT_SERVER != DCM_CFG_OFF) || (DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF))
	    /* Check for infrastructural errors, in case of RTE */
		/*MR12 RULE VIOLATION: The is required for implementation*/
        if((Dcm_IsInfrastructureErrorPresent_b(dataRetGetSeed_u8)  != FALSE) &&((ptrSecurityConfig->usePort == USE_ASYNCH_CLIENT_SERVER) || (ptrSecurityConfig->usePort == USE_SYNCH_CLIENT_SERVER)))
        {
        	Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;
        	/* Set the negative response */
        	dataNegRespCode_u8 = DCM_E_GENERALREJECT;
        }
#endif
        /* Check if the Negative response is not set by the application */
        if(dataNegRespCode_u8 == 0x0u)
        {
            /* Check if the seed was returned with out any errors */
            if(dataRetGetSeed_u8 == E_OK)
            {
            	Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;

            	/* Update the response data */
                pMsgContext->resData[0] = Dcm_DspSecAccType_u8;
                pMsgContext->resDataLen = (uint32)((uint32)nrSeedLen_u8 + 1u);

                /* Check if the Seed has to be stored for use in Request key state */
                /* If enabled and seed is requested for same Access Type in Key state,stored seed will be sent */
#if(DCM_CFG_DSP_SECA_STORESEED != DCM_CFG_OFF)
                /* Loop for the seed size for this Access Type */
                for(idxSeed_qu8=0x0; (idxSeed_qu8 < nrSeedLen_u8); idxSeed_qu8++)
                {
                    /* Store the seed for use in Request KEY state */
                    Dcm_Dsp_Seca[Dcm_DspSecTabIdx_u8].SeedBuff[idxSeed_qu8] = pMsgContext->resData[idxSeed_qu8 + 0x1u];
                }
#endif
                /* Move to Request Key state */
                stSeca_en = DCM_DSP_SECA_REQUEST;
            }
            else if(dataRetGetSeed_u8 == DCM_E_PENDING)
            {
            	Dcm_DspSecaOpStatus_u8 = DCM_PENDING;
            }
            else
            {
            	Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;
            	/* Set the negative response */
            	dataNegRespCode_u8 = DCM_E_GENERALREJECT;
            }
        }
	}
	/* Pending  State */
	if(stSeca_en == DCM_DSP_SECA_PENDING)
	{
		/*MR12 RULE VIOLATION: The is required for implementation*/
		if(FALSE != s_flgApplFuncCall_b)
		{
			/* Dcm_Dsp_Seca_GetStatus_NvmUpdate will check the NVM status for the api  DcmAppl_StoreDelayCount*/
			dataRetValue_u8 = DcmAppl_StoreDelayCount(s_dataSecLevel_u8, Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8);
			if((dataRetValue_u8 == E_OK)||(dataRetValue_u8 == E_NOT_OK))
			{
				s_flgApplFuncCall_b = FALSE;
				stSeca_en = DCM_DSP_SECA_PROCESSING;
			}
			else
			{
			/*do nothing-remain in the same state*/
			}
		}

		else
		{
			if(s_stCmpKey_u8 == E_OK)
			{
				dataRetValue_u8 = DcmAppl_DcmSecaValidKey((uint8)s_idxSecTab_qu8);
				if((dataRetValue_u8 == E_OK)||(dataRetValue_u8 == E_NOT_OK))
				{
					/* Call the DcmAppl API to store Delay count for this security level in NVM */
					if(DCM_E_PENDING == DcmAppl_StoreDelayCount(s_dataSecLevel_u8, Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8))
					{
					    /*MR12 RULE VIOLATION: The is required for implementation*/
						s_flgApplFuncCall_b = TRUE;
						/*Do nothing -remain in the same state*/
					}
					else
					{
						/*MR12 RULE VIOLATION: The is required for implementation*/
						s_flgApplFuncCall_b = FALSE;
						stSeca_en = DCM_DSP_SECA_PROCESSING;
					}
				}
				else
				{
					/*Do nothing -remain in the same state*/
				}
			}
			if((s_stCmpKey_u8 == DCM_E_COMPARE_KEY_FAILED) ||(s_stCmpKey_u8 == E_NOT_OK))
			{
				dataRetValue_u8 = DcmAppl_DcmSecaInvalidKey((uint8)s_idxSecTab_qu8);
				if((dataRetValue_u8 == E_OK)||(dataRetValue_u8 == E_NOT_OK))
				{
					/* Call the DcmAppl API to store Delay count for this security level in NVM */
					if(DCM_E_PENDING == DcmAppl_StoreDelayCount(s_dataSecLevel_u8, Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8))
					{
					    /*MR12 RULE VIOLATION: The is required for implementation*/
						s_flgApplFuncCall_b = TRUE;
						/*Do nothing -remain in the same state*/
					}
					else
					{
					    /*MR12 RULE VIOLATION: The is required for implementation*/
						s_flgApplFuncCall_b = FALSE;
						stSeca_en = DCM_DSP_SECA_PROCESSING;
					}
				}
				else
				{
					/*Do nothing -remain in the same state*/
				}
			}
		}
	}

	if(stSeca_en == DCM_DSP_SECA_PROCESSING)
	{
		if(s_stCmpKey_u8 == E_OK)
		{
			/* Change state back to Request Seed state */
			stSeca_en =  DCM_DSP_SECA_REQUEST;
			/* Set the Change Security Level */
			/*MR12 RULE VIOLATION: The is required for implementation*/
			Dcm_DspChgSecLevel_b = TRUE;


#if (DCM_CFG_DSP_SECA_STORESEED != DCM_CFG_OFF)
			/* Clearing Stored Seed For the Security level */
			for(idxSeed_qu8=0x0; (idxSeed_qu8 < Dcm_Dsp_Security[s_idxSecTab_qu8].Seed_size_u8); idxSeed_qu8++)
			{
				/* Store the seed for use in Request KEY state */
				Dcm_Dsp_Seca[s_idxSecTab_qu8].SeedBuff[idxSeed_qu8] = 0x0;
			}
#endif
		}
		else if((s_stCmpKey_u8 == DCM_E_COMPARE_KEY_FAILED) ||(s_stCmpKey_u8 == E_NOT_OK))
		{
		    ptrSecurityConfig = &Dcm_Dsp_Security[s_idxSecTab_qu8];
			dataNegRespCode_u8 = DCM_E_INVALIDKEY; /* Invalid key is received */
			/* Check if the Delay Counter value has reached the max limit */
			if((Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8) < ptrSecurityConfig->NumAttDelay_u8)
			{

				dataNegRespCode_u8 = DCM_E_INVALIDKEY; /* Invalid key is received */
			}
			if((Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8) >= ptrSecurityConfig->NumAttDelay_u8)
			{

				nrDelay_u32 = ((ptrSecurityConfig->DelayTime_u32) * DCM_CFG_TASK_TIME_MS);

				/* DcmAppl_DcmGetUpdatedDelayTime should return Residual Delay time in Counts of DcmTaskTime */
				nrDelay_u32 = DcmAppl_DcmGetUpdatedDelayTime( ptrSecurityConfig->Security_level_u8,
						Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8,
						nrDelay_u32);
				Dcm_Dsp_Seca[s_idxSecTab_qu8].Residual_delay_u32 = (Dcm_Dsp_SecaGlobaltimer_u32 + (nrDelay_u32 / DCM_CFG_TASK_TIME_MS));
#if (DCM_CFG_DSP_NRC0x36MAXDELAYCOUNT != DCM_CFG_OFF)
				dataNegRespCode_u8 = DCM_E_EXCEEDNUMBEROFATTEMPTS;
#else
				dataNegRespCode_u8 = DCM_E_INVALIDKEY;
#endif
			}
			/* If Configured value for Lock count is nonzero */
			if(ptrSecurityConfig->NumAttLock_u8 > 0)
			{
				/* If FailedAtm_cnt_u8 exceeds maximum count */
				if(Dcm_Dsp_Seca[s_idxSecTab_qu8].FailedAtm_cnt_u8 == ptrSecurityConfig->NumAttLock_u8)
				{
					/* Provide Notification to DcmAppl that Lock counter is exceeded */
					DcmAppl_DcmSecurityLevelLocked((uint8)s_idxSecTab_qu8);

					dataNegRespCode_u8 = DCM_E_EXCEEDNUMBEROFATTEMPTS;
				}
			}

		}
		else
		{ /* Dummy else */
		}

	}
    /* Check if the Negative Response Code is set */
    if(dataNegRespCode_u8 != 0x0u)
    {
        /* Move back to Request seed state */
        stSeca_en =  DCM_DSP_SECA_REQUEST;

        /* Reset the globals to avoid Invalid Unlock Sequence */
        Dcm_DspSecAccType_u8 = 0x0;   /* Reset Access Type Stored */
        Dcm_DspSecTabIdx_u8  = 0x0;    /* Reset the Security table index Stored */

        /* Call function to set Negative response code */
        Dcm_SetNegResponse(pMsgContext, dataNegRespCode_u8);
    }

    /* Update the SECA Status to RAM variable */
    Dcm_DspSecaStatus_en = stSeca_en;

    /* Call Processing Done only if the state is not DCM_DSP_SECA_GENSEED */
    if(stSeca_en == DCM_DSP_SECA_REQUEST)
    {
        /* Call function Processing_done to finish processing */
        Dcm_ProcessingDone (pMsgContext);
    }
}
	/* To Reset the stored AccessType when the NRC is returned for Seca Service(0x27) from DsdStateMachine*/
	void Dcm_ResetAccessType (void)
{
	Dcm_DspSecAccType_u8=0;
}

#if(DCM_CFG_DSP_SECA_STORESEED != DCM_CFG_OFF)

	/**
	 **************************************************************************************************
	 * Dcm_Dsp_SecaClearSeed : This function clears the stored seed for all security levels.
	 * \param           None
	 *
	 * \retval          None
	 * \seealso
	 *
	 **************************************************************************************************
	 */

FUNC (void,DCM_CODE) Dcm_Dsp_SecaClearSeed (void)
  {

	    VAR (uint8_least,AUTOMATIC) idxSecTab_qu8;  /* Local variable to iterate through the security table */
	    VAR (uint8_least,AUTOMATIC) SeedIdx_u8;  /* Local variable to iterate through the seed buffer */
	    VAR (uint8_least,AUTOMATIC) Seedlen_u8;  /* Local variable to iterate through the seed buffer */
	    for (idxSecTab_qu8=0;idxSecTab_qu8 < DCM_CFG_DSP_NUMSECURITY; idxSecTab_qu8++)
	    {
	        /* Obtain the seed length from the security level configuration */
	        Seedlen_u8 = Dcm_Dsp_Security[idxSecTab_qu8].Seed_size_u8;
	        /* Loop for the seed size for this Access Type */
	        for (SeedIdx_u8=0x0; (SeedIdx_u8 < Seedlen_u8); SeedIdx_u8++)
	        {
	            /* Store the seed for use in Request KEY state */
	            Dcm_Dsp_Seca[idxSecTab_qu8].SeedBuff[SeedIdx_u8] = 0x0;
	        }
	    }
  }

#endif
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif /*( DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF ) && ( DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF )*/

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
* AR40.9.0.0; 3     23.12.2014 GET1COB
*   CSCRM00735533
* 
* AR40.9.0.0; 2     18.11.2014 GET1COB
*   CSCRM00686024
* 
* AR40.9.0.0; 1     16.10.2014 MER3KOR
*   CSCRM00706870
* 
* AR40.9.0.0; 0     17.09.2014 MER3KOR
*   CSCRM00706630
* 
* AR40.8.0.0; 6     14.08.2014 GET1COB
*   CSCRM00708277
* 
* AR40.8.0.0; 5     17.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.8.0.0; 4     14.07.2014 GET1COB
*   CSCRM00677323
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
