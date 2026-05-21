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
* $Name______:DcmAppl_ManufacturerNotification$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 * DcmAppl_ManufacturerNotification :-\n
 *  This function indicates that successful reception of a new request to manufacturer application
 *  and it is called right before before the DSD verification (SID, security access,diagnostic session).
 *  Within this function application can examine the permission of the diagnostic service /
 *  environment (e.g. ECU state afterrun).
 * @param[in]           RequestData   Pointer to the request data buffer.
 * @param[in]           SID           Value of service identifier
 * @param[in]           RequestLength Request data length.
 * @param[in]           RequestType   It says whwther the request is FUNCTIONAL/PHYSICAL.
 * @param[in]           DcmRxPduId    RxPduId on which the request is received.
 * @param[in]           SourceAddress This variable gives the source address.
 * @param[in]           pMsgContext   This variable holds the details of the completed received msg.
 * @param[out]          ErrorCode     Ponter to the variable to update the error code.
 * @retval              E_OK: diagnostic request accepted.\n
 *                      DCM_E_REQUEST_PROCESS_COMPLETED : application can call some hidden or application specific services here,
                        and if the service is successfully called, then the return value is send, so that DCM will send positive/negative response. \n
 *                      DCM_E_REQUEST_NOT_ACCEPTED: application rejects diagnostic request -> DSD will ignore
 *                      diagnostic request, no further processing of request, no response will be send.\n
 *                      E_NOT_OK : application rejected the diagnostic request, and negative response response will be send
 *                      DCM_E_REQUEST_ENV_NOK: Environmental conditions are not ok -> DSD will generate
 *                      negative response with NRC 0x22 (ConditionsNotCorrect)\n
 */


#if (DCM_CFG_MANUFACTURER_NOTIFICATION_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_ManufacturerNotification (
                                              VAR(uint8,AUTOMATIC) SID,
                                              CONSTP2VAR(uint8, AUTOMATIC, DCM_INTERN_DATA) RequestData,
                                              VAR(uint16,AUTOMATIC)RequestLength,
                                              VAR(uint8,AUTOMATIC) RequestType,
                                              VAR(PduIdType,AUTOMATIC) DcmRxPduId,
                                              VAR(uint16,AUTOMATIC) SourceAddress,
                                              P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_CONST) adrMsgContext_pcst,
                                              P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                                  )
{
    /* dummy code to remove compiler warning */
    /* User hints:
     * Application should not use manufacturer notification function to call services, which supports page buffer handling.
     * Dcm will not support, DCM_E_PENDING state to the services called from the appl function, which means that,
     * the service should be completed in a single raster.
     * Dcm_ProcessingDone will be called by DCM.
     */
    VAR(Std_ReturnType,AUTOMATIC) retVal = E_OK;
    PARAM_UNUSED(RequestData);
    PARAM_UNUSED(SID);
    PARAM_UNUSED(RequestLength);
    PARAM_UNUSED(RequestType);
    PARAM_UNUSED(DcmRxPduId);
    PARAM_UNUSED(SourceAddress);
	/*TESTCODE-START
	retVal = DcmTest_DcmAppl_ManufacturerNotification(SID, RequestData, RequestLength, RequestType, DcmRxPduId, SourceAddress, adrMsgContext_pst, ErrorCode);
	TESTCODE-END*/

    return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

