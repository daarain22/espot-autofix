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
* $Name______:DcmAppl_DcmCompareRoeEventResponse$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


#if((DCM_CFG_ROETYPE2_ENABLED != DCM_CFG_OFF)  && \
    (DCM_CFG_ROE_QUEUE_ENABLED != DCM_CFG_OFF) && \
    (DCM_CFG_ROE_EVENTCOMPARE_ENABLED != DCM_CFG_OFF))
/**
 * @ingroup DCM_TPL
 *  DcmAppl_DcmCompareRoeEventResponse :
 *  This function is used to compare the ROE events in the buffer. If the Roe responses sent in the buffers are for the same request then E_OK will be returned.\n
 *
 * @param[in]        CurrentEventResp  : Event Response of the current event\n
 * @param[in]        StoredEventResp   : Event Response of the stored event\n
 * @param[in]        ResponseLen       : Response length of the events\n
 *
 * @retval           Std_ReturnType    : E_OK: The event responses is for the same service.\n
 *                                       E_NOT_OK: Events responses are for different services.
 */
 #define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmCompareRoeEventResponse(CONST(Dcm_MsgType,AUTOMATIC) CurrentEventResp,
                                                                      CONST(Dcm_MsgType,AUTOMATIC) StoredEventResp,
                                                                      VAR(Dcm_MsgLenType,AUTOMATIC) ResponseLen)
{
    /* These local pointers are used to remove misra warnings */
    /* Only these local pointers should be used for comparision */
    VAR(Dcm_MsgType,AUTOMATIC) CurrResp_pu8;
    VAR(Dcm_MsgType,AUTOMATIC) StoredResp_pu8;

    CurrResp_pu8   = CurrentEventResp;
    StoredResp_pu8 = StoredEventResp;
    PARAM_UNUSED(ResponseLen);
    return (E_NOT_OK);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif


