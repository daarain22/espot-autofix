/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C_TPL$
* $Name______:DcmAppl_GetUpdatedDelayCount$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"

#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF) )


/**
 * @ingroup DCM_TPL
 * DcmAppl_GetUpdatedDelayCount :-\n
 *  This API returns the delay count value stored in NVM (Non volatile memory) for the security level sent.
 *  If there is no entry for the security level, then the delay count value zero should be returned.
 *
 * @param[in]           DelayCount_u8    Delay Count value
 * @param[in]           SecurityLevel    Security Level
 *
 * @retval              DelayCount_u8    Updated Delay Count value
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(uint8,DCM_APPL_CODE) DcmAppl_GetUpdatedDelayCount(VAR(Dcm_SecLevelType,AUTOMATIC) SecurityLevel,
                                                   VAR(uint8,AUTOMATIC) DelayCount_u8)
{
    /* dummy code to remove compiler warning */
    PARAM_UNUSED(SecurityLevel);
    return(DelayCount_u8);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /*(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)*/
