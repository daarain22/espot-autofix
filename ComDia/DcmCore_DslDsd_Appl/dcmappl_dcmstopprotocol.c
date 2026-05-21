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
* $Name______:DcmAppl_DcmStopProtocol$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmStopProtocol :-\n
 * With this callback function, application can shutdown during protocol preemption.
 * @param[in]         ProtocolID      Name of the protocol (IDs configured within DCM_PROTOCOL_ID)\n
 * @retval            always E_OK.
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmStopProtocol(VAR(Dcm_ProtocolType,AUTOMATIC) ProtocolID)
{
#if (DCM_CFG_DIAGADAPT_SUPPORT_ENABLED != DCM_CFG_OFF)
    DiagAdapt_StopProtocol(ProtocolID);
#else
    /* dummy code to remove compiler warning. Actual code to be written by user */
    PARAM_UNUSED(ProtocolID);
#endif
    return(E_OK);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
