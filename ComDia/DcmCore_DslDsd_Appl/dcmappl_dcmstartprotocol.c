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
* $Name______:DcmAppl_DcmStartProtocol$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#include "DcmDspUDS_DID.h"


/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmStartProtocol :-\n
 * With this callback function, application can check whether the conditions for further processing
 * of the protocol identified by the passed ProtocolID.Apllication can reject further processing of
 * requested protocol due to failed conditions.
 *
 * @param[in]       ProtocolID                  Name of the protocol (IDs configured within DCM_PROTOCOL_ID)
 *
 * @retval          DCM_E_OK                  : conditions in application allows further processing of protocol\n
 *                  DCM_E_PROTOCOL_NOT_ALLOWED: conditions in application does not allow further processing of protocol
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmStartProtocol(VAR(Dcm_ProtocolType,AUTOMATIC) ProtocolID)
{

    static uint8 Dcm_ProtocolID_u8_mp = 0;

    /* mba2si: Check for Protocolchange and call the init function to reset mcop messages in DcmDspUds_DID */
    /* DCM_OBD_ON_CAN ProtocolID = 0, DCM_UDS_ON_CAN  ProtocolID = 3 */
    if (Dcm_ProtocolID_u8_mp != ProtocolID)
    {
        DcmDspUds_DID_Init();
    }
    Dcm_ProtocolID_u8_mp = ProtocolID;



#if (DCM_CFG_DIAGADAPT_SUPPORT_ENABLED != DCM_CFG_OFF)
    DiagAdapt_StartProtocol(ProtocolID);
#else
    /* dummy code to remove compiler warning. Actual code to be written bu User. */
    PARAM_UNUSED(ProtocolID);
#endif
return (E_OK);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

