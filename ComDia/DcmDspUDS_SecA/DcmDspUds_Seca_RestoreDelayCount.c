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
* $Name______:DcmDspUds_Seca_RestoreDelayCount$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"

#if ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF))
#include "DcmDspUds_Seca_Priv.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_RestoreDelayCount : Function for restoring the Delay count values for each security
 *                             level configured in Security Access service.
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
*/
FUNC(void,DCM_CODE) Dcm_Dsp_RestoreDelayCount(void)
{
    VAR(uint8_least,AUTOMATIC) idxSeca_qu8;  /* Index to loop the security table */
#if((DCM_CFG_SECURITY_STOREDELAYCOUNTANDTIMERONJUMP != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF) &&(DCM_CFG_RESTORING_ENABLED != DCM_CFG_OFF))
    if(Dcm_ProgConditions_st.StoreType == DCM_NOTVALID_TYPE)
    {
        /* Loop for all the security levels configured in SECA service */
        for(idxSeca_qu8 = 0x0; idxSeca_qu8 < DCM_CFG_DSP_NUMSECURITY; idxSeca_qu8++)
        {
            /* Call the DcmAppl API to restore the Delay count values from NVM */
            Dcm_Dsp_Seca[idxSeca_qu8].FailedAtm_cnt_u8 =
                    DcmAppl_GetUpdatedDelayCount(Dcm_Dsp_Security[idxSeca_qu8].Security_level_u8,
                            Dcm_Dsp_Seca[idxSeca_qu8].FailedAtm_cnt_u8);
        }
    }
#else
    /* Loop for all the security levels configured in SECA service */
    for(idxSeca_qu8 = 0x0; idxSeca_qu8 < DCM_CFG_DSP_NUMSECURITY; idxSeca_qu8++)
    {
        /* Call the DcmAppl API to restore the Delay count values from NVM */
        Dcm_Dsp_Seca[idxSeca_qu8].FailedAtm_cnt_u8 =
                DcmAppl_GetUpdatedDelayCount(Dcm_Dsp_Security[idxSeca_qu8].Security_level_u8,
                        Dcm_Dsp_Seca[idxSeca_qu8].FailedAtm_cnt_u8);
    }
#endif
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /*(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF) */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     17.06.2015 GET1COB
*   CSCRM00683208
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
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
* AR40.6.0.0; 1     17.04.2013 CRA4KOR
*   CSCRM00510364
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.1.0.0; 2     29.09.2011 GET1COB
*   Camel case for file names
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
