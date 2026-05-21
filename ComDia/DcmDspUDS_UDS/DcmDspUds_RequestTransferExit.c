/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C$
* $Name______:DcmDspUds_RequestTransferExit$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_RequestTransferExit_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_REQUESTTRANSFEREXIT_ENABLED != DCM_CFG_OFF)

#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_OpStatusType,  DCM_VAR) Dcm_stRequestTranferExitOpstatus_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE
#include "Dcm_Cfg_MemMap.h"

/**
 **************************************************************************************************
 * Dcm_Dsp_RequestTransferExit_Ini : Initialisation function for RequestTransferExit  (0x37) Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_Dsp_RequestTransferExit_Ini (void)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8;   /* Variable to store Negative response code                   */
    VAR(uint32,AUTOMATIC) transferResponseParameterRecordSize_u32;   /* Variable to store the transferResponseParameterRecord size */

    /* Cancel in the operation in case Opstatus is DCM_PENDING */
    if(Dcm_stRequestTranferExitOpstatus_u8 == DCM_PENDING)
    {
        /* Call the DcmAppl API to do the cancellation with Opstatus as DCM_CANCEL */
        (void)DcmAppl_Dcm_ProcessRequestTransferExit( DCM_CANCEL,NULL_PTR,0,NULL_PTR,&transferResponseParameterRecordSize_u32,&dataNegResCode_u8);
        (void)dataNegResCode_u8;
        (void)transferResponseParameterRecordSize_u32;
    }
    /* Reset of opstatus to INITIAL */
    Dcm_stRequestTranferExitOpstatus_u8 = DCM_INITIAL;
    Dcm_DspDeactivateRequestUploadPermission();
}


/**
 **************************************************************************************************
 * Dcm_DcmRequestTransferExit : Service handler for RequestTransferExit service (0x37) . The service
 * is used to terminate the upload or download of data between client and server
 *
 * \param           pMsgContext: Pointer to message structure
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */



FUNC(void,DCM_CODE) Dcm_DcmRequestTransferExit (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8;   /* Variable to store Negative response code                   */
    VAR(Std_ReturnType,AUTOMATIC)  dataRetVal_u8;                    /* Variable to store the return Value                         */
    VAR(uint32,AUTOMATIC) transferRequestParameterRecordSize_u32;    /* Variable to store the transferRequestParameterRecord size  */
    VAR(uint32,AUTOMATIC) transferResponseParameterRecordSize_u32;   /* Variable to store the transferResponseParameterRecord size */

    /* Initialization of variables to 0 */
    dataNegResCode_u8 = 0x00;
    transferResponseParameterRecordSize_u32 = 0x00;


    /* If upload is already active and the complete transfer of data is over */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if(Dcm_GetRequestUploadStatus() != FALSE )
    {
        if(Dcm_GetMaxTranferRequestNumber() == Dcm_TransferData_st.nrCompletedTransfer_u32)
        {

            /* Get the length of transferRequestParameterRecordSize in the request */
            transferRequestParameterRecordSize_u32 = pMsgContext->reqDataLen;
            /* If the transferRequestParameterRecord is  present in the request call the DcmAppl API with the request record and size*/
            if(transferRequestParameterRecordSize_u32 >0u)
            {
                dataRetVal_u8 = DcmAppl_Dcm_ProcessRequestTransferExit(  Dcm_stRequestTranferExitOpstatus_u8,
                                                                         &pMsgContext->reqData[0],
                                                                         transferRequestParameterRecordSize_u32,
                                                                         &pMsgContext->resData[0],
                                                                         &transferResponseParameterRecordSize_u32,
                                                                         &dataNegResCode_u8);
            }
            /* If the transferRequestParameterRecord is not present in the request call the DcmAppl API with transferRequestParameterRecord as NULL_PTR and
             *  transferRequestParameterRecordSize as 0 */
            else
            {
                dataRetVal_u8 = DcmAppl_Dcm_ProcessRequestTransferExit(  Dcm_stRequestTranferExitOpstatus_u8,
                                                                         NULL_PTR,
                                                                         0,
                                                                         &pMsgContext->resData[0],
                                                                         &transferResponseParameterRecordSize_u32,
                                                                         &dataNegResCode_u8);
            }
            /* If negative response is not set by the application*/
            if(dataNegResCode_u8==0x00)
            {
                /* If application returns E_OK */
                if(dataRetVal_u8==E_OK)
                {
                    /* Reset the OpStatus to INITIAL */
                    Dcm_stRequestTranferExitOpstatus_u8 = DCM_INITIAL;

                    /* If length of the transferResponseParameterRecord is greater than the available response buffer */
                    if(transferResponseParameterRecordSize_u32>pMsgContext->resMaxDataLen)
                    {
                        dataNegResCode_u8 = DCM_E_RESPONSE_TOO_LONG;
                        /* Report development error "DCM_E_INTERFACE_BUFFER_OVERFLOW" to DET module if the DET module is enabled */
                        DCM_DET_ERROR(DCM_TRANSFEREXIT_ID, DCM_E_INTERFACE_BUFFER_OVERFLOW)
                    }
                    else
                    {
                        /* Update the response data length to indicate the length of the transferResponseParameterRecord */
                        pMsgContext->resDataLen=transferResponseParameterRecordSize_u32;
                        /* Call the API to complete the transfer of data */
                        Dcm_DspDeactivateRequestUploadPermission();
                        Dcm_ProcessingDone(pMsgContext);
                    }
                }
                /* If application needs more time for processing*/
                else if(dataRetVal_u8==DCM_E_PENDING)
                {
                    /* Set the Opstatus to DCM_PENDING */
                    Dcm_stRequestTranferExitOpstatus_u8 = DCM_PENDING;
                }
                /* Fo any other return values */
                else
                {
                    dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                }

            }
        }
        else
        {
            dataNegResCode_u8 = DCM_E_REQUESTSEQUENCEERROR;
        }
    }
    /* If RequestUpload is not active or TansferData is not complete */
    else
    {
        dataNegResCode_u8 = DCM_E_REQUESTSEQUENCEERROR;
    }

    /* If negative response code is set */
    if(dataNegResCode_u8!=0x00)
    {
        /* Reset the Opstatus to INITIAL */
        Dcm_stRequestTranferExitOpstatus_u8 = DCM_INITIAL;
        /* Deactivate upload */
        Dcm_DspDeactivateRequestUploadPermission();
        /* Call the DCM API to set the negative response */
        Dcm_SetNegResponse(pMsgContext, dataNegResCode_u8);
        /* Finish processing of service */
        Dcm_ProcessingDone(pMsgContext);
    }
}



#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 2     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 1     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 0     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
