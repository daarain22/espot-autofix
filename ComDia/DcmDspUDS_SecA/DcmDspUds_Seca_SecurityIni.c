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
* $Name______:DcmDspUds_Seca_SecurityIni$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Seca_Priv.h"


#if(DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Array for all the security levels in the SECA configuration */
VAR (Dcm_Dsp_SecaType,  DCM_VAR) Dcm_Dsp_Seca[DCM_CFG_DSP_NUMSECURITY];
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (Dcm_Dsp_SecaStates_ten,DCM_VAR) Dcm_DspSecaStatus_en; /* Status of SECA state machine */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (boolean, DCM_VAR) Dcm_DspChgSecLevel_b;
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (Dcm_OpStatusType, DCM_VAR) Dcm_DspSecaOpStatus_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_SecaIni : Initialization function for SECA Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
*/
FUNC (void,DCM_CODE) Dcm_Dsp_SecaIni (void)
{

#if((DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF) || (DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF))
    P2CONST(void,AUTOMATIC, DCM_INTERN_DATA) ptrSecaFnc;
    P2CONST(Dcm_Dsp_Security_t,AUTOMATIC,DCM_INTERN_DATA) ptrSecurityConfig;
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegRespCode_u8; /* Local variable to store the NRC */
#endif
#if(DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF)
    VAR(Dcm_SecLevelType,AUTOMATIC)   dataSecLevel_u8;     /* Local variable to store Security level    */
#endif

#if((DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF)|| (DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF))
    dataNegRespCode_u8 = 0x0; /* Initialise the local variable */
#endif

    /* If there is a PENDING operation */
    if(Dcm_DspSecaOpStatus_u8 == DCM_PENDING)
    {   /* Pending Get Seed operation ?*/
#if((DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF) || (DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF))
    	ptrSecurityConfig =&Dcm_Dsp_Security[Dcm_DspSecTabIdx_u8];
#endif
    	if(Dcm_DspSecaStatus_en == DCM_DSP_SECA_GENSEED)
    	{
#if((DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF) || (DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF))
    		ptrSecaFnc = ptrSecurityConfig->Dsp_GetSeed_fp;
#endif
#if(DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF)
    		if(ptrSecurityConfig->usePort == USE_ASYNCH_CLIENT_SERVER)
    		{
    			if(ptrSecurityConfig->AccDataRecsize_u8!=0)
    			{
    				/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
    				(void)(*(Dcm_GetSeed_ptr)(ptrSecaFnc))(NULL_PTR,DCM_CANCEL,NULL_PTR,&dataNegRespCode_u8);
    			}
    			else
    			{
#if (DCM_CFG_RTE_VERSION_USED == DCM_PRV_AR_4_0_2)
    				/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
    				(void)(*(Dcm_GetSeed_ptr)(ptrSecaFnc))(NULL_PTR,DCM_CANCEL,NULL_PTR,&dataNegRespCode_u8);
#endif
#if (DCM_CFG_RTE_VERSION_USED == DCM_PRV_AR_4_0_2_HYBRID)
    				(void)(*(Dcm_GetSeed_ptr3)(ptrSecaFnc))(DCM_CANCEL,NULL_PTR,&dataNegRespCode_u8);
#endif
    			}
				(void)dataNegRespCode_u8;
    		}
#endif

#if(DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF)
    		if(ptrSecurityConfig->usePort == USE_ASYNCH_FNC)
    		{
    			/* Calculate the security level */
    			dataSecLevel_u8  = ((Dcm_DspSecAccType_u8+1u)>>1u);
    			/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
    			(void)(*(Dcm_GetSeed_ptr4)(ptrSecaFnc))(
											dataSecLevel_u8,
											ptrSecurityConfig->Seed_size_u8,
											ptrSecurityConfig->AccDataRecsize_u8,
											NULL_PTR,NULL_PTR,DCM_CANCEL,&dataNegRespCode_u8);
				(void)dataNegRespCode_u8;
    		}
#endif
    	}
    	if(Dcm_DspSecaStatus_en == DCM_DSP_SECA_COMPAREKEY)
    	{
#if((DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF) || (DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF))
    		ptrSecaFnc = ptrSecurityConfig->Dsp_CompareKey_fp;
#endif
#if(DCM_CFG_DSP_USE_ASYNCH_CLIENT_SERVER != DCM_CFG_OFF)
    		if(ptrSecurityConfig->usePort == USE_ASYNCH_CLIENT_SERVER)
    		{
    			/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
    			(void)(*(Dcm_CompareKey_ptr1)(ptrSecaFnc))(NULL_PTR, DCM_CANCEL);
    		}
#endif
#if(DCM_CFG_DSP_USE_ASYNCH_FNC != DCM_CFG_OFF)
    		if(ptrSecurityConfig->usePort == USE_ASYNCH_FNC)
    		{
    			/* MR12 RULE 11.1 VIOLATION: Typecast to function pointer required for implementation - Required for efficient RAM usage by using single void function pointer */
    			(void)(*(Dcm_CompareKey_ptr3)(ptrSecaFnc))(ptrSecurityConfig->Key_size_u8,NULL_PTR, DCM_CANCEL);
    		}
#endif
    	}
    }
    /* Reset the Seca Opstatus */
    Dcm_DspSecaOpStatus_u8 = DCM_INITIAL;

    /* Re-Initialisation of Security Access State and Global parameters */
    Dcm_Dsp_SecaSessIni();
}

/**
 **************************************************************************************************
 * Dcm_Dsp_SecaPowerOnDelayIni : Initialization of PowerOn delay timer for all security levels configured
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
*/
FUNC (void,DCM_CODE) Dcm_Dsp_SecaPowerOnDelayIni (void)
{
    VAR (uint8_least,AUTOMATIC) idxSecTab_qu8;  /* Local variable to iterate through the security table */
    VAR (uint32,AUTOMATIC) dataDelayOnPowerOn_u32;

    for (idxSecTab_qu8=0;idxSecTab_qu8 < DCM_CFG_DSP_NUMSECURITY;idxSecTab_qu8++)
    {
        dataDelayOnPowerOn_u32 =  DcmAppl_DcmGetUpdatedDelayForPowerOn(Dcm_Dsp_Security[idxSecTab_qu8].Security_level_u8,Dcm_Dsp_Seca[idxSecTab_qu8].FailedAtm_cnt_u8,(Dcm_Dsp_Security[idxSecTab_qu8].PowerOnDelay_u32 * DCM_CFG_TASK_TIME_MS));
        Dcm_Dsp_Seca[idxSecTab_qu8].Residual_delay_u32 = (dataDelayOnPowerOn_u32/DCM_CFG_TASK_TIME_MS);
    }

    return;
}



/**
 **************************************************************************************************
 * Dcm_Dsp_SecaSesIni : Re-Initialization of all security parameters due to session timeout or change in session.
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
*/
FUNC (void,DCM_CODE) Dcm_Dsp_SecaSessIni (void)
{
    /* Initialise SECA state machine */
    Dcm_DspSecaStatus_en = DCM_DSP_SECA_REQUEST;
    /* Initialise change security level */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_DspChgSecLevel_b = FALSE;
    /* Resetting Stored AccessType */
    Dcm_DspSecAccType_u8 = 0x0;
    /* Resetting Security Index */
    Dcm_DspSecTabIdx_u8  = 0x0;

}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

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
* AR40.9.0.0; 3     23.12.2014 GET1COB
*   CSCRM00735533
* 
* AR40.9.0.0; 2     19.12.2014 CRA4KOR
*   CSCRM00759748
* 
* AR40.9.0.0; 1     18.11.2014 GET1COB
*   CSCRM00686024
* 
* AR40.9.0.0; 0     17.09.2014 MER3KOR
*   CSCRM00706630
* 
* AR40.8.0.0; 5     14.08.2014 GET1COB
*   CSCRM00708277
* 
* AR40.8.0.0; 4     14.07.2014 GET1COB
*   CSCRM00677323
* 
* AR40.8.0.0; 3     14.07.2014 GET1COB
*   CSCRM00673389
* 
* AR40.8.0.0; 2     14.07.2014 GET1COB
*   CSCRM00673389
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
