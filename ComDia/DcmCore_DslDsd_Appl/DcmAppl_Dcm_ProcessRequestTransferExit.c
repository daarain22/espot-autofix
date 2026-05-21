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
* $Name______:DcmAppl_Dcm_ProcessRequestTransferExit$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_REQUESTTRANSFEREXIT_ENABLED != DCM_CFG_OFF)
/**
 *  @ingroup DCM_TPL
 *  DcmAppl_Dcm_ProcessRequestTransferExit :
 *  This function is to ter-minate a download or upload process. This callout is needed for the implementation of UDS service RequestTransferExit.
 *
 *  @param[in]       OpStatus                            Opstatus passed  \n
 *  @param[in]       transferRequestParameterRecord      TransferRequestParameterRecord from the request  \n
 *  @param[in]       transferRequestParameterRecordSize  Size of transferRequestParameterRecord in the request  \n
 *  @param[out]      transferResponseParameterRecord     TransferResponsetParameterRecord from the request  \n
 *  @param[out]      transferResponseParameterRecordSize Size of transferResponseParameterRecord in the request  \n*
 *  @param[out]      ErrorCode             Used to update negative response code in case of errors   \n
 *
 *  @retval          Std_ReturnType   E_OK : If the upload process is successfully terminated \n
 *                                    E_NOT_OK : If upload process is not terminated successfully\n
 *                                    DCM_E_PENDING : If the termination process needs more time\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_Dcm_ProcessRequestTransferExit(
                                                                VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
                                                                P2VAR(uint8,DCM_INTERN_DATA,AUTOMATIC) transferRequestParameterRecord,
                                                                VAR(uint32,AUTOMATIC) transferRequestParameterRecordSize,
                                                                P2VAR(uint8,DCM_INTERN_DATA,AUTOMATIC) transferResponseParameterRecord,
                                                                P2VAR(uint32,DCM_INTERN_DATA,AUTOMATIC) transferResponseParameterRecordSize,
                                                                P2VAR(Dcm_NegativeResponseCodeType,DCM_INTERN_DATA,AUTOMATIC) ErrorCode)

{
    VAR(Std_ReturnType,AUTOMATIC) retVal_u8;
    retVal_u8 = E_OK;
    /*TESTCODE-START
    retVal_u8 = DcmTest_DcmAppl_Dcm_ProcessRequestTransferExit(OpStatus,transferRequestParameterRecord,transferRequestParameterRecordSize,transferResponseParameterRecord,transferResponseParameterRecordSize,ErrorCode);
    TESTCODE-END*/
    (void)OpStatus;
    (void)transferRequestParameterRecord;
    (void)transferRequestParameterRecordSize;
    (void)transferResponseParameterRecord;
    (void)transferResponseParameterRecordSize;
    (void)ErrorCode;
    return retVal_u8;
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
