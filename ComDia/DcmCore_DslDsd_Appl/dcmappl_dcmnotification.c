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
* $Name______:DcmAppl_DcmNotification$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmNotification :\n
 *  This function indicates the successful reception of a new request to application and it is
 *  called right before processing the diagnostic service XXX_Dcm<DiagnosticService>.
 *  Within this function application can examine the permission of the diagnostic service / environment
 *  (e.g. ECU state after run). Return of application will lead to an acceptance of diagnostic request,
 *  reject of diagnostic request (-> no response will be send) or to an NRC 0x22 (ConditionsNotCorrect).\n
 *
 * @param[in]           RequestData
 * @param[in]           SID           Value of service identifier
 * @param[in]			RequestLength
 * @param[in] 			RequestType   (FUNCTIONAL/PHYSICAL)
 * @param[in]			DcmRxPduId
 * @param[in]			SourceAddress
 * @param[out]			ErrorCode
 *
 * @retval          DCM_E_OK: diagnostic request accepted\n
 *                  DCM_E_REQUEST_NOT_ACCEPTED: application rejects diagnostic request -> DSD will ignore\n
 *                  diagnostic request, no further processing of request, no response will be send\n
 *                  DCM_E_REQUEST_ENV_NOK: Environmental conditions are not ok -> DSD will generate
 *                  negative response with NRC 0x22 (ConditionsNotCorrect)\n
 *
 */


#if (DCM_CFG_SUPPLIER_NOTIFICATION_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_DcmNotification (
                                                VAR(uint8,AUTOMATIC) SID,
                                                CONSTP2VAR(uint8, AUTOMATIC, DCM_INTERN_DATA) RequestData,
                                                VAR(uint16,AUTOMATIC) RequestLength,
                                                VAR(uint8,AUTOMATIC) RequestType,
                                                VAR(PduIdType,AUTOMATIC) DcmRxPduId,
                                                VAR(uint16,AUTOMATIC) SourceAddress,
                                                P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                         )
{
	VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
    /* dummy code to remove compiler warning */
	PARAM_UNUSED(RequestData);
	PARAM_UNUSED(SID);
	PARAM_UNUSED(RequestLength);
	PARAM_UNUSED(RequestType);
	PARAM_UNUSED(DcmRxPduId);
	PARAM_UNUSED(SourceAddress);

	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_DcmNotification(SID,RequestData,RequestLength,RequestType,DcmRxPduId,SourceAddress,ErrorCode);
	TESTCODE-END*/

    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

