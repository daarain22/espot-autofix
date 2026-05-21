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
* $Name______:DcmAppl_DcmReportActiveRoeEvents$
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
  * DcmAppl_DcmReportActiveRoeEvents:
  *  This API is called by ROE service after receiving the eventType reportActivatedEvents to read
  *  all the activated events in the server.
  *  Application should perform the following operations after this API is called.\n
  *  1. Fill the response buffer with information of the activated events (in ISO recommended format).\n
  *     The filled content should contain the following in order.\n
  *     Number Of Activated Events\n
  *     Event type1\n
  *     Event window time 1\n
  *     Event Record bytes\n
  *     SID parameter bytes\n
  *     Event type2\n
  *     Event window time 2\n
  *     Event Record bytes 2\n
  *     SID parameter bytes 2 etc for all the active events.\n
  *  2. Update the length in bytes for the activated events filled in the response buffer.
  *     If there are no active events the response length returned should be 1 byte with the
  *     number of activated events as 0.\n
  *  3. Return E_OK if the event buffer was filled successfully with the activated events by application.\n
  *  4. Return E_NOT_OK with appropriate ErrorCode if the events are not reported because of internal error.
  *     If there is no error code DCM will trigger NRC 0x22 (Conditions Not Correct).\n
  *  5. Return DCM_E_PENDING if more time in required to process the request.\n
  *
  * @param[in]         eventType: Event Type of the ROE request
  * @param[in]         storageState: Status of the storage bit
  * @param[in]         eventWindowTime: Value of the event window time
  *
  * @param[out]        ErrorCode: Reason for not reporting the active events
  * @param[out]        RespBuffer: The length in bytes filled in the response buffer
  * @param[out]        RespLength: The pointer to the buffer where the activated events will be filled
  *
  * @retval            E_OK: All the activated events are reported successfully\n
  *                    E_NOT_OK: Activated events cannot be reported because of errors\n
  *                    DCM_E_PENDING: Need more time to report active events\n
  */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmReportActiveRoeEvents (
                                     VAR(uint8,AUTOMATIC) eventType,
                                     VAR(boolean,AUTOMATIC) storageState,
                                     VAR(uint8,AUTOMATIC) eventWindowTime,
                                     P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) RespBuffer,
                                     P2VAR(uint16,AUTOMATIC,DCM_INTERN_DATA) RespLength,
                                     P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
    PARAM_UNUSED(eventType);
    PARAM_UNUSED(storageState);
    PARAM_UNUSED(eventWindowTime);
    *RespBuffer = 0x0;
    *RespLength =0x1;
    *ErrorCode = 0x0;

	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_DcmReportActiveRoeEvents(eventType,storageState,eventWindowTime,RespBuffer,RespLength,ErrorCode);
	TESTCODE-END*/
    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif
