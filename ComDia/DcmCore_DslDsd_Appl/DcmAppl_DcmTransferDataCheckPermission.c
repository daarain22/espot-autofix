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
* $Name______:DcmAppl_DcmTransferDataCheckPermission$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_TransferData_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

/**
 * @ingroup DCM_TPL
 * DcmAppl_Dcm_CheckPermissionForTransferData :
 * DCM shall call this callout function to allow application to do checks before calling DcmAppl_Dcm_ReadMemory to read the data in the TransferData service.
 * The application can do the below checks and update the ErrorCode parameter accordingly if the checks fail -
 * a) If the length of TransferRequestParameterRecord is correct and contents of TransferRequestParameterRecord are valid
 * b) If data is correctly altered
 * c) Voltage conditions are ok
 * d) Manufacturer/Supplier Specific Check
 *
 * Dcm shall return NRC 0x22 in case error code is not updated by application , but the return type is E_NOT_OK.
 *
 * @param[in]            BlockSequenceCounter - The received block sequence counter from the tester request
 * @param[in]            memoryId             - The memoryIdentifier of the memory block being read, requested in the RequestUpload service
 * @param[in]            memoryAddress        - The memory address from where the data is read in this TransferData request
 * @param[in]            memorySize           - The  memory size requested to be transfered in this TransferData request
 *
 * @param[in]            TransferRequestParameterRecord - Pointer to buffer with TransferRequestParameterRecord present in the request.
 *                                                        Will be passed as NULL_PTR in case no data is present in the request(Applicable if the previous request is RequestUpload)
 *
 * @param[in]            TransferRequestParameterRecordLength - The length of the transferRequestParameterRecord in the request.
 *                                                              Will be passed as 0 in case TransferRequestParameterRecord is not present in the request
 *
 * @param[inout]         ErrorCode            - The Errorcode to be updated by the application if there are any error
 *
 * @retval               E_OK -          If all permission checks are successful
 *                       DCM_E_PENDING - If more time is needed to complete the operation
 *                       E_NOT_OK - If permission checks are not successful
 *
 */
#if ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_TRANSFERDATA_ENABLED!= DCM_CFG_OFF))
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_Dcm_CheckPermissionForTransferData(
                                                    VAR(uint8,AUTOMATIC) BlockSequenceCounter,
                                                    VAR(uint8,AUTOMATIC) memoryId,
                                                    VAR(uint32,AUTOMATIC) memoryAddress,
                                                    VAR(uint32,AUTOMATIC) memorySize,
                                                    P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) TransferRequestParameterRecord,
                                                    VAR(uint32,AUTOMATIC) TransferRequestParameterRecordLength,
                                                    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode
                                                    )
{
    VAR(uint8,AUTOMATIC) dataReturnValue_u8;
    dataReturnValue_u8 = E_OK;
    /*TESTCODE-START
    dataReturnValue_u8 = DcmTest_DcmAppl_Dcm_CheckPermissionForTransferData(BlockSequenceCounter,
                                                                            memoryId,
                                                                            memoryAddress,
                                                                            memorySize,
                                                                            TransferRequestParameterRecord,
                                                                            TransferRequestParameterRecordLength,
                                                                            ErrorCode);
    TESTCODE-END*/
    return dataReturnValue_u8;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif


