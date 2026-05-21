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
* $Name______:DcmAppl_DcmConfirmation$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmConfirmation :
 *  This function confirms the successful transmission or a transmission error of a diagnostic service.This is the right time to perform any application state transitions.
 *  The idContext and the dcmRxPduId are required to identify the message which was processed.This information can be used to figure out the relation to any data provided by the application.
 *  This function is only called if processing of the service itself was done within the application.Based on the "status" integrator can perform required actions.\n
 *
 *
 * @param[in]     idContext      Current context identifier which can be used to retrieve the relation between request and confirmation.Within the confirmation, the Dcm_MsgContext
 *                               is no more available, so the idContext can be used to represent this relation.
 *
 * @param[in]     dcmRxPduId     DcmRxPduId on which the request was received. The source of the request can have  consequences for message processing.The idContext is also part of the Dcm_MsgContext.
 *
 * @param[in]     SourceAddress  Tester source address\n
 * @param[in]     status         Status indication about confirmation (differentiate failure indication and normal confirmation) / The parameter "Result" of "Dcm_TpTxConfirmation" shall be forwarded
 *                               to status depending if a positive or negative responses was sent before.
 *
 *
 * @retval        None
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmConfirmation (
                                                VAR(Dcm_IdContextType,AUTOMATIC) idContext,
                                                VAR(PduIdType,AUTOMATIC) dcmRxPduId,
                                                VAR(uint16,AUTOMATIC) SourceAddress,
                                                VAR(Dcm_ConfirmationStatusType,AUTOMATIC) status
                                                 )
{
#if (DCM_CFG_DIAGADAPT_SUPPORT_ENABLED != DCM_CFG_OFF)
    DiagAdapt_Confirmation(idContext, dcmRxPduId, status);
    PARAM_UNUSED(SourceAddress);
#else
    /* dummy code to remove compiler warning. Actual code to be written by User */
    PARAM_UNUSED(dcmRxPduId);
    PARAM_UNUSED(idContext);
    PARAM_UNUSED(status);
    PARAM_UNUSED(SourceAddress);
	/*TESTCODE-START
	DcmTest_DcmAppl_DcmConfirmation(idContext,dcmRxPduId,dcmRxPduId,status);
	TESTCODE-END*/
#endif
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

