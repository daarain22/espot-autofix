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
* $Name______:DcmAppl_DcmConfirmationROE$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#include "dcmappl.h"


/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmConfirmationROE :
 *  This function confirms the successful/unsuccessful transmission of event response.Based on the "status" integrator can perform required actions.\n
 *
 * @param[in]      idContext     Current context identifier which can be used to retrieve the relation
 *                               between request and confirmation.Within the confirmation, the Dcm_MsgContext
 *                               is no more available, so the idContext can be used to represent this relation.\n
 * @param[in]      dcmRxPduId    DcmRxPduId on which the request was received. The source of the request can have
 *                               consequences for message processing.The idContext is also part of the Dcm_MsgContext.\n
 * @param[in]     dTxResult      Transmission result  indication about Tx confirmation (differentiate failure
 *                               indication and normal confirmation) / The parameter "Result" of "Dcm_TpTxConfirmation"
 *                               shall be forwarded .\n
 *@retval         None
 */
#if(DCM_ROE_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
uint8 DcmROE_sidPrev;
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmConfirmationROE(
                                                VAR(Dcm_IdContextType,AUTOMATIC) idContext,
                                                VAR(PduIdType,AUTOMATIC) dcmRxPduId,
                                                VAR(Dcm_ConfirmationStatusType,AUTOMATIC) dTxResult
                                                   )
{
    /* dummy code to remove compiler warning */
    PARAM_UNUSED(dTxResult);
    PARAM_UNUSED(dcmRxPduId);
    if((DcmAppl_Roe_stEvent[ROE_EVENTTYPE_CHANGEOFDID]) && (DcmAppl_Roe_stEvent[ROE_EVENTTYPE_DTCSTCHANGE]))
    {
        /* dummy variable to store the service id request for which ROE response is send */
        DcmROE_sidPrev = idContext;
        DcmAppl_stRoeEvntConfirm =0;

    }
    else
    {
       DcmROE_sidPrev = 0xFF;
       DcmAppl_stRoeEvntConfirm =0;
    }

}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

