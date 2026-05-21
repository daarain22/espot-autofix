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
* $Name______:DcmCore_DslDsd_RestoreSecaTimer$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_DslDsdRestoreSecaTimer : Restoring the SECA Timers values.
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DslDsdRestoreSecaTimer(void)
{
#if(DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)
#if(DCM_CFG_RESTORING_ENABLED != DCM_CFG_OFF)
    VAR(uint8,AUTOMATIC)  idxSec_qu8;          /* Loop index for Security table */
    VAR(uint32,AUTOMATIC)       dataSecaGlobaltimer_u32;/* Local variable to calculate the elapsed time */
    VAR(uint32,AUTOMATIC)       nrDelay_u32;/* Local variable to store the residual time */
#if((DCM_CFG_SECURITY_STOREDELAYCOUNTANDTIMERONJUMP == DCM_CFG_OFF))
    VAR(uint32,AUTOMATIC)       nrPowerOnDelay_u32;/* Local variable to store the power on delay time */
#endif
    VAR(uint8,AUTOMATIC)  dataNumBootSeclev_u8;

#if((DCM_CFG_SECURITY_STOREDELAYCOUNTANDTIMERONJUMP != DCM_CFG_OFF))
    VAR(uint8,AUTOMATIC)  idxDcmSeclevel_u8;
    dataNumBootSeclev_u8=Dcm_ProgConditions_st.NumOfSecurityLevels;
#else
    dataNumBootSeclev_u8=(uint8)DCM_CFG_DSP_NUMSECURITY;
#endif

    /* Check if the function is called because of WARM START */
    if(Dcm_ProgConditions_st.StoreType != DCM_NOTVALID_TYPE)
    {
        /* Restore Security Timers */
        dataSecaGlobaltimer_u32 = ((Dcm_ProgConditions_st.ElapsedTime * 1000uL)/DCM_CFG_TASK_TIME_US);

        if(Dcm_Dsp_SecaGlobaltimer_u32 != 0xFFFFFFFFuL)
        {
            /* Loop for all the security levels configured in Boot software */
            for(idxSec_qu8=0; idxSec_qu8 < dataNumBootSeclev_u8; idxSec_qu8++)
            {
#if((DCM_CFG_SECURITY_STOREDELAYCOUNTANDTIMERONJUMP != DCM_CFG_OFF))
                for(idxDcmSeclevel_u8=0;idxDcmSeclevel_u8<DCM_CFG_DSP_NUMSECURITY;idxDcmSeclevel_u8++)
                {
                    if(Dcm_Dsp_Security[idxDcmSeclevel_u8].Security_level_u8==Dcm_ProgConditions_st.SecurityInformation[idxSec_qu8].SecurityLevel)
                    {
                    break;
                    }
                }
                if(idxDcmSeclevel_u8<DCM_CFG_DSP_NUMSECURITY)
                {
                    nrDelay_u32 = (Dcm_ProgConditions_st.SecurityInformation[idxSec_qu8].ResidualDelay /DCM_CFG_TASK_TIME_MS);
                    Dcm_Dsp_Seca[idxDcmSeclevel_u8].FailedAtm_cnt_u8 = (uint8)Dcm_ProgConditions_st.SecurityInformation[idxSec_qu8].DelayCount;
                    if(nrDelay_u32>0uL)
                    {
                        /* start the residual delay */
                        Dcm_Dsp_Seca[idxDcmSeclevel_u8].Residual_delay_u32 = nrDelay_u32;
                    }
                    else
                    {
                        /* Delay ahs expired in Boot itself. No need to start the delay here. */
                        Dcm_Dsp_Seca[idxDcmSeclevel_u8].Residual_delay_u32 = 0;
                    }
                }
#else
                nrPowerOnDelay_u32 = (Dcm_Dsp_Security[idxSec_qu8].PowerOnDelay_u32);
                /* if the power on delay is expired */
                if(nrPowerOnDelay_u32 <= dataSecaGlobaltimer_u32)
                {
                    /* if power on delay is expired, then check if the failed attempt count has reached the configured attempt count */
                    if(Dcm_Dsp_Seca[idxSec_qu8].FailedAtm_cnt_u8 >= Dcm_Dsp_Security[idxSec_qu8].NumAttDelay_u8)
                    {
                        nrDelay_u32 = (Dcm_Dsp_Security[idxSec_qu8].DelayTime_u32 * DCM_CFG_TASK_TIME_MS);
                        /* DcmAppl_DcmGetUpdatedDelayTime should return Residual Delay time in milliseconds */
                        nrDelay_u32 = DcmAppl_DcmGetUpdatedDelayTime( Dcm_Dsp_Security[idxSec_qu8].Security_level_u8,
                                Dcm_Dsp_Seca[idxSec_qu8].FailedAtm_cnt_u8,
                                nrDelay_u32);
                        nrDelay_u32 = (nrDelay_u32 / DCM_CFG_TASK_TIME_MS);
                        if(nrDelay_u32 > dataSecaGlobaltimer_u32)
                        {
                            /* load the delay as the failed attempt count has reached the max value configured */
                            Dcm_Dsp_Seca[idxSec_qu8].Residual_delay_u32 = (nrDelay_u32 - dataSecaGlobaltimer_u32);
                        }
                        else
                        {
                          /* Updated Delay if less than the elapsed time in SecaGlobalTimer or failed attempt count has not reached the max configured value , reset the residual delay to zero */
                          Dcm_Dsp_Seca[idxSec_qu8].Residual_delay_u32 = 0;
                        }
                    }
                    else
                    {
                      /* Updated Delay if less than the elapsed time in SecaGlobalTimer or failed attempt count has not reached the max configured value , reset the residual delay to zero */
                      Dcm_Dsp_Seca[idxSec_qu8].Residual_delay_u32 = 0;
                    }
                }
                 /* power on delay has not expired. */
                else
                {
                    nrPowerOnDelay_u32 = (nrPowerOnDelay_u32 * DCM_CFG_TASK_TIME_MS);
                    /* DcmAppl_DcmGetUpdatedDelayTime should return power on Residual Delay time in milliseconds */
                    nrPowerOnDelay_u32 = DcmAppl_DcmGetUpdatedDelayTime( Dcm_Dsp_Security[idxSec_qu8].Security_level_u8,
                            Dcm_Dsp_Seca[idxSec_qu8].FailedAtm_cnt_u8,
                            nrPowerOnDelay_u32);
                    nrPowerOnDelay_u32 = (nrPowerOnDelay_u32 / DCM_CFG_TASK_TIME_MS);
                    if(nrPowerOnDelay_u32 > dataSecaGlobaltimer_u32)
                    {
                        /* loading the power on Delay */
                        Dcm_Dsp_Seca[idxSec_qu8].Residual_delay_u32 = nrPowerOnDelay_u32 - dataSecaGlobaltimer_u32;
                    }
                    else
                    {
                        /* load the residual delay as zero, as it has been already elapsed in BOOT */
                        Dcm_Dsp_Seca[idxSec_qu8].Residual_delay_u32 = 0;
                    }
                }
#endif
            }
        }
    }
    else
    {
        /* Normal initialization in boot */
        /* Power on delay in case of boot has to be started only if it is normal initialization */
        /* If the SECA service is configured and valid power on delay function is configured */
        Dcm_Dsp_SecaPowerOnDelayIni();
    }
#else
    /* If the SECA service is configured and valid power on delay function is configured */
    Dcm_Dsp_SecaPowerOnDelayIni();
#endif
#endif
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     17.06.2015 GET1COB
*   CSCRM00683208
* 
* AR40.8.0.0; 2     17.06.2014 GIN9COB
*   CSCRM00661176
* 
* AR40.8.0.0; 1     15.06.2014 GIN9COB
*   CSCRM00663788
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
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
