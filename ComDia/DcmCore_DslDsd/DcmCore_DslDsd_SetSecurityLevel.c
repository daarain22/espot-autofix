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
* $Name______:DcmCore_DslDsd_SetSecurityLevel$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
 /*
***********************************************************************************************************
*  Dcm_SetSecurityLevel: To set the new security level value in DCM
*  \param    dataSecurityLevel_u8:  New security level value
*  \retval
*  \seealso
***********************************************************************************************************/

FUNC(void,DCM_CODE) Dcm_SetSecurityLevel (VAR(Dcm_SecLevelType, AUTOMATIC) dataSecurityLevel_u8)
{
    VAR(uint8_least,AUTOMATIC) idxIndex_qu8;

#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF))
    VAR(uint32,AUTOMATIC) dataSecurityMask_u32;							/*Active security Mask*/
#endif
	
    /* pointer to security look up table array */
    P2CONST(uint8,AUTOMATIC,DCM_INTERN_CONST) adrSecurityLookupTable_pcu8;

    /* get the look up table from configuration */
    adrSecurityLookupTable_pcu8 = Dcm_Dsld_Conf_cs.security_lookup_table_pcau8;

    /* get the index of the requested security level in security look up table */
    for(idxIndex_qu8 = 0x0; idxIndex_qu8 < DCM_CFG_NUM_SECURITY_LEVEL ; idxIndex_qu8++)
    {
        if(adrSecurityLookupTable_pcu8[idxIndex_qu8]== dataSecurityLevel_u8)
        {
            /* requested security level found */
            break;
        }
    }

    if(idxIndex_qu8< DCM_CFG_NUM_SECURITY_LEVEL)
    {
        /* set security level index */
        Dcm_DsldGlobal_st.idxActiveSecurity_u8 = (uint8)idxIndex_qu8;
	
    #if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF))
        /**The code which would loop through all the IOCBI DIDs and call all the returncontrol to ECU functions to reset all the IOctrls which are not active in the current security level
        ***supported in the current security level or not*/
        dataSecurityMask_u32 = Dcm_DsldGetActiveSecurityMask_u32();
        /*Session MASK is sent as 0xFFFFFFFF because during security transition, session mask is not affected
         * there is no need to do session check, Hence 0xFFFFFFFF is sent which will always result in true,on security
         * transition there is no need to check for session mask, Hence FALSE is passed which will result in session check being disabled*/
    Dcm_ResetActiveIoCtrl(0xFFFFFFFFu,dataSecurityMask_u32,FALSE);
    #endif
    }
    else
    {
        /* Report development error "DCM_E_SECURITYLEVEL_NOT_CONFIGURED " to DET module if the DET module is enabled */
        DCM_DET_ERROR(DCM_SETSECURITYLEVEL , DCM_E_SECURITYLEVEL_OUTOFBOUNDS )
    }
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
* AR40.10.0.0; 0     06.07.2015 PJR4KOR
*   CSCRM00836801
* 
* AR40.8.0.0; 1     25.07.2014 GET1COB
*   CSCRM00697150
* 
* AR40.8.0.0; 0     25.03.2014 PJR4KOR
*   CSIS102288.0898.016
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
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
* AR40.6.0.0; 6     17.05.2013 PJR4KOR
*   CSCRM00515022
*   After review and merger from cscrm to main branch
* 
* AR40.6.0.0; 5     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
