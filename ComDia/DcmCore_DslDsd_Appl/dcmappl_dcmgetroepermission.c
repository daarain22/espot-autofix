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
* $Name______:DcmAppl_DcmGetRoePermission$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Roe_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)

#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmGetRoePermission:\n
 *  This API acts as an interface between DCM and Application to get the permissions to execute the
 *  actions for the event type requested by tester. This API will be called for the event types
 *  requested by the tester to obtain permissions from application.
 *  Application should check for the correct Tester Address (derived from DcmRxPduId), eventWindowTime,
 *  storageState values and respond with appropriate return type.
 *  Application can also provide the relevant Error Code as a reason for not giving the permissions
 *  if required. If no ErrorCode is returned for E_NOT_OK return then DCM will assign the Error Code
 *  0x22 (Conditions Not Correct).\n
 *
 *  @param[in]   eventType: Event Type of the ROE request\n
 *  @param[in]   storageState: Status of the storage bit.\n
 *  @param[in]   eventWindowTime: Value of the event window time.\n
 *  @param[in]   DcmRxPduId: RxPduId on which the request is received.\n
 *
 *  @param[out]  ErrorCode: Reason for not providing the permissions.\n
 *
 *  @retval      E_OK: Permission is given to process the request\n
 *               E_NOT_OK: No permissions as the data is invalid (Ex: Tester Address)\n
 *               DCM_E_PENDING: Need more time to process the request\n
 *
 */
VAR(PduIdType,AUTOMATIC) DcmAppl_RoeDcmRxPduId;
 #define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmGetRoePermission (
                                          VAR(uint8,AUTOMATIC) eventType,
                                          VAR(boolean,AUTOMATIC) storageState,
                                          VAR(uint8,AUTOMATIC) eventWindowTime,
                                          VAR(PduIdType,AUTOMATIC) DcmRxPduId,
                                          P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
    PARAM_UNUSED(eventType);
    PARAM_UNUSED(storageState);
    PARAM_UNUSED(eventWindowTime);

    *ErrorCode = 0x0;
    DcmAppl_RoeDcmRxPduId = DcmRxPduId;
	/*TESTCODE-START
	 retVal = DcmTest_DcmAppl_DcmGetRoePermission(eventType,storageState,eventWindowTime,DcmRxPduId,ErrorCode);
	TESTCODE-END*/
    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
#endif
