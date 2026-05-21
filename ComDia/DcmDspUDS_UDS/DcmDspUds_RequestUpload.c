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
* $Name______:DcmDspUds_RequestUpload$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_RequestUpload_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)

#include "DcmDspUds_RequestUpload_Priv.h"
/* Global varibale declaration */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DspRequestUploadStates_ten,DCM_VAR) Dcm_stDspStateRequestUpload_en;   /* RequestUpload state */
VAR(Dcm_DataTransfer_tst,AUTOMATIC) Dcm_DataTransfer_st;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint32,            DCM_VAR) Dcm_dataMemoryAddress_u32; /*Variable to store the memory address requested by the tester*/
static VAR(uint32,            DCM_VAR) Dcm_dataMemoryLength_u32;  /*Variable to store the memory length requested by the tester*/
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint8,  DCM_VAR) Dcm_dataMemdatasize_u8;                /* Variable for storing the length of memory size */
/* MR12 RULE VIOLATION: Objects shall be defined at block scope if they are only accessed from within a single function.- MISRA warning 8.7 is accepted by AUTOSAR */
static VAR (uint8,  DCM_VAR) Dcm_dataMemaddrsize_u8;                /* Variable for storing the memory address size*/
static VAR (uint8,  DCM_VAR) Dcm_dataFormatIdentifier_u8;           /* Variable for storing the dataFormatIdentifier in tester request */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_OpStatusType,  DCM_VAR) Dcm_stRequestUploadOpstatus_u8; /* Variable to store the RequestUpload opstatus*/
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_RequestUpload_Ini : Initialisation function for RequestUpload  (0x35) Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_Dsp_RequestUpload_Ini (void)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8; /* Variable to store Negative response code */
    VAR(uint32,AUTOMATIC)  dataBlockLength_u32;                    /* Variable to store the block length returned by application */

    /* Cancel in the operation in case Opstatus is DCM_PENDING */
    if(Dcm_stRequestUploadOpstatus_u8 == DCM_PENDING)
    {
        /* Call the DcmAppl API to do the cancellation with Opstatus as DCM_CANCEL */
        (void)DcmAppl_Dcm_ProcessRequestUpload(DCM_CANCEL,Dcm_dataFormatIdentifier_u8,Dcm_dataMemoryAddress_u32,Dcm_dataMemoryLength_u32,&dataBlockLength_u32,&dataNegResCode_u8);
        (void)dataNegResCode_u8;
        (void)dataBlockLength_u32;
    }
    /* Reset of opstatus , RequestUpload state machine and upload status*/
    Dcm_stRequestUploadOpstatus_u8 = DCM_INITIAL;
    Dcm_stDspStateRequestUpload_en = DCM_DSP_REQUESTUPLOAD_IDLE;
    Dcm_DspDeactivateRequestUploadPermission();
}


/**
 **************************************************************************************************
 * Dcm_GetIndexOfRequestUploadMemory_u8 : Function to check if the memory address is supported and
 * memprySize is within the supported range
 *
 * \param[in]           dataMemAddr_u32 :MemoryAddress where data is to be read
 * \param[in]           nrMemLength_u32 : Length of data to be read
 * \param[out]          idxIndex_u16    :Index of the memory range in which memoryAddress lies
 *
 * \retval          Std_ReturnType E_OK : If the memory range is supported and memory size is valid
 *                                 DCM_E_REQUEST_NOT_ACCEPTED :If the memory range is not supported or memory size is invalid
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
static FUNC (Std_ReturnType,DCM_CODE) Dcm_GetIndexOfRequestUploadMemory_u8(VAR   (uint32,AUTOMATIC) dataMemAddr_u32,
                                                                           VAR   (uint32,AUTOMATIC) nrMemLength_u32,
                                                                           P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA) idxIndex_u16);
static FUNC (Std_ReturnType,DCM_CODE) Dcm_GetIndexOfRequestUploadMemory_u8(VAR   (uint32,AUTOMATIC) dataMemAddr_u32,
                                                                           VAR   (uint32,AUTOMATIC) nrMemLength_u32,
                                                                           P2VAR (uint16,AUTOMATIC,DCM_INTERN_DATA) idxIndex_u16)
{

    VAR (uint16,         AUTOMATIC) dataSize_u16;
    VAR (uint16,         AUTOMATIC) idxLoop_u16;
    VAR (Std_ReturnType, AUTOMATIC) dataRetVal_u8;
    dataRetVal_u8=DCM_E_REQUEST_NOT_ACCEPTED;
    /* Calculate the size of the RequestUpload Structure generated */
    dataSize_u16 = Dcm_RequestUploadCalculateTableSize_u16();

    if(0 != nrMemLength_u32)
    {
        /* Loop through the memoryRanges configured to see if the memoryAddress and memorySize is supported */
         for(idxLoop_u16 = 0;idxLoop_u16<dataSize_u16;idxLoop_u16++)
        {
             if((dataMemAddr_u32 >= Dcm_RequestUploadConfig_cast[idxLoop_u16].dataRequestUploadMemoryRangeLow_u32) && ((dataMemAddr_u32 + (nrMemLength_u32-1u))<=(Dcm_RequestUploadConfig_cast[idxLoop_u16].dataRequestUploadMemoryRangeHigh_u32)))
             {
                 *idxIndex_u16 = idxLoop_u16;
                 dataRetVal_u8 = E_OK;
                 Dcm_DataTransfer_st.dataMemoryIdentifier_u8 = Dcm_RequestUploadConfig_cast[idxLoop_u16].dataMemoryValue_u8;
                 break;
             }
        }
    }
     return (dataRetVal_u8);
}

/**
 ******************************************************************************************************************************
 * Dcm_UpdateTransferRequestCount : Function to update the number of Transfer data calls expected before RequestTransferExit
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 *******************************************************************************************************************************
 */
static FUNC(void,DCM_CODE) Dcm_UpdateTransferRequestCount(void);
static FUNC(void,DCM_CODE) Dcm_UpdateTransferRequestCount(void)
{
    /* Check is upload is active */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    if(Dcm_DataTransfer_st.isUploadStarted_b!=FALSE)
    {
        /* Calcualte the total number of TransferData requests to complete the upload process */
        /* MR12 RULE 14.4 VIOLATION: Controlling expression is not 'essentially Boolean' expression. MISRA C:2012 Rule-14.4 */
        if((Dcm_DataTransfer_st.dataMemorySize_u32 % (Dcm_DataTransfer_st.dataMaxBlockLength_u32-2u)))
        {
            Dcm_DataTransfer_st.nrMaxBlockSequenceNum_u32 = (Dcm_DataTransfer_st.dataMemorySize_u32 / (Dcm_DataTransfer_st.dataMaxBlockLength_u32-2u)) +1u;
        }
        else
        {
            Dcm_DataTransfer_st.nrMaxBlockSequenceNum_u32 = (Dcm_DataTransfer_st.dataMemorySize_u32 / (Dcm_DataTransfer_st.dataMaxBlockLength_u32-2u));
        }
    }
}



/**
 **************************************************************************************************
 * Dcm_DcmRequestUpload : Function to implement RequestUpload Service (0x35) according to Autosar
 * specifications.
 *
 * \param           pMsgContext: Pointer to message structure
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */



FUNC(void,DCM_CODE) Dcm_DcmRequestUpload (P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(uint8,AUTOMATIC) dataCompressionMethod_u8;                 /* Variable to store the compression method in tester request */
    VAR(uint8,AUTOMATIC) dataEncryptionMethod_u8;                  /* Variable to store the encryption method in tester request  */
    VAR(Std_ReturnType,AUTOMATIC)  dataretVal_u8;                  /* Variable to store the returnType from DcmAppl API          */
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResCode_u8; /* Variable to store Negative response code                   */
    VAR(uint16,AUTOMATIC) idxIndex_u16;                            /* Variable to store the index of memory range                */
    VAR(uint32,AUTOMATIC)  dataBlockLength_u32;                    /* Variable to store the block length returned by application */

    /* Initialize the error code to 0x00 */
    dataNegResCode_u8 =0x00;
    dataBlockLength_u32=0x00;

    /* If statemachine is in IDLE state */
    if(Dcm_stDspStateRequestUpload_en==DCM_DSP_REQUESTUPLOAD_IDLE)
    {
        /* Minimum Length check */
        if(pMsgContext->reqDataLen >= DCM_DSP_REQUESTUPLOAD_MINREQLEN)
        {
            /* Extract the DataFormatIdentifier from the tester request */
            Dcm_dataFormatIdentifier_u8 = pMsgContext->reqData[0];
            /* Extract the encryption method from the lower nibble of dataFormatIdentifier present in the first byte after SID  */
            dataEncryptionMethod_u8 = (Dcm_dataFormatIdentifier_u8& (0xFu));
            /* Extract the compression method from the higher nibble of dataFormatIdentifier present in the first byte after SID  */
            dataCompressionMethod_u8 = (uint8)((Dcm_dataFormatIdentifier_u8 & (0xF0u))>>4u);

            /* Call the DcmAppl API to check if the compression and encryption method passed in the dataFormatIdentifier is valid */
            dataretVal_u8 = DcmAppl_CheckEncryptionCompressionMethod (dataCompressionMethod_u8,dataEncryptionMethod_u8);
            /* If the function returns E_OK and also the memoryAddress size and memoryData size is atleast 1 byte and less than or equal to 4 bytes */
            if(dataretVal_u8==E_OK)
            {
                /* Extract the MemoryAddess size  from the lower nibble of addressAndLengthFormatIdentifier present in the second byte after SID  */
                Dcm_dataMemaddrsize_u8 = ((pMsgContext->reqData[1])& (0xFu));
                /* Extract the size of the data from the higher nibble of addressAndLengthFormatIdentifier present in the second byte after SID  */
                Dcm_dataMemdatasize_u8 = (uint8)(((pMsgContext->reqData[1])& (0xF0u))>>4u);

                if ((0u!=Dcm_dataMemaddrsize_u8)&&(0u!=Dcm_dataMemdatasize_u8)&&(Dcm_dataMemdatasize_u8 <=4u)&&(Dcm_dataMemaddrsize_u8<=4u))
                {
                    /*Total Length Check, 1 added is for the address length field format identifier field*/
                if(pMsgContext->reqDataLen == (Dcm_dataMemaddrsize_u8 + Dcm_dataMemdatasize_u8 + 2u))
                {
                    /*Calculate the Memory address to write requested by the tester*/
                    Dcm_GetMemoryInfo(Dcm_dataMemaddrsize_u8,&(pMsgContext->reqData[2]),&Dcm_dataMemoryAddress_u32);
                    /*Calculate the memory size requested by the tester*/
                    Dcm_GetMemoryInfo(Dcm_dataMemdatasize_u8,&(pMsgContext->reqData[Dcm_dataMemaddrsize_u8+2]),&Dcm_dataMemoryLength_u32);
                    /* Check if the Memory Address sent from tester is configured in the Server and memorySize is within the configured range */
                    dataretVal_u8 = Dcm_GetIndexOfRequestUploadMemory_u8(Dcm_dataMemoryAddress_u32,Dcm_dataMemoryLength_u32,&idxIndex_u16);
                    /* If the memoryAddress is within the limits */
                    if(E_OK == dataretVal_u8)
                    {
                        /* Check if the Read is allowed in the active security level*/
                        if ((Dcm_DsldGetActiveSecurityMask_u32 () &  Dcm_RequestUploadConfig_cast[idxIndex_u16].dataAllowedSec_u32) != 0x0uL)
                        {
#if( DCM_CFG_DSP_REQUESTUPLOAD_SEQUENCECHECK_ENABLED !=DCM_CFG_OFF)
                           /* Check if RequestUpload is already active */
						   /*MR12 RULE VIOLATION: The is required for implementation*/
                            if(Dcm_DataTransfer_st.isUploadStarted_b != FALSE)
                            {
                                dataNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
                            }
                            /* Set NRC if request upload is already active */
                            else
#endif
                            {
                                Dcm_stRequestUploadOpstatus_u8 = DCM_INITIAL;
                                Dcm_stDspStateRequestUpload_en = DCM_DSP_REQUESTUPLOAD_GETBLOCKNUM;
                            }
                        }
                        /* Set NRC if security access is denied to read the memory range */
                        else
                        {
                            dataNegResCode_u8 = DCM_E_SECURITYACCESSDENIED;
                        }
                    }
                    /*Set NRC 0x31 Memory address is not configured or it is outside the boundaries of lower and upper limits configured */
                    else
                    {
                          dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                    }
                }
                else
                {
                    /*Set NRC 0x31 Total Length check has failed */
                    dataNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
                    }
                }
                else
                {
                    /*Incorrect addressLengthFormatIdentifier parameterst */
                    dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
                }
            }
            else if(dataretVal_u8 == DCM_E_PENDING)
            {
                /* Be in the same state as the application has returned E_PENDING */
            }
            else
            {
                /*Incorrect dataFormatIdentifier - encryption and compression method - NRC 0x31 is set */
                dataNegResCode_u8 = DCM_E_REQUESTOUTOFRANGE;
            }
        }
        else
        {
            /*Set NRC Request Length incorrect */
            dataNegResCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
        }
        /* If NRC is set in the above checks,update state machine to send negative response */
        if (dataNegResCode_u8!=0x00)
        {
            Dcm_stDspStateRequestUpload_en = DCM_DSP_REQUESTUPLOAD_ERROR;
        }
    }

    /* The state to call application for condition checks and to get the BlockLength */
    if(Dcm_stDspStateRequestUpload_en==DCM_DSP_REQUESTUPLOAD_GETBLOCKNUM)
    {
        /* Call the DcmAppl API for the application to do the conditions checks and to retrieve the block length of each TranferData request from the application */
        dataretVal_u8 = DcmAppl_Dcm_ProcessRequestUpload(Dcm_stRequestUploadOpstatus_u8,Dcm_dataFormatIdentifier_u8,Dcm_dataMemoryAddress_u32,Dcm_dataMemoryLength_u32,&dataBlockLength_u32,&dataNegResCode_u8);
        /* If NRC is not set by application */
        if(dataNegResCode_u8==0x00)
        {
            /* If the application returns OK */
            if(dataretVal_u8==E_OK)
            {
                Dcm_DataTransfer_st.dataMaxBlockLength_u32  = dataBlockLength_u32;
                Dcm_DataTransfer_st.dataMemoryAddress_u32   = Dcm_dataMemoryAddress_u32;
                Dcm_DataTransfer_st.dataMemorySize_u32      = Dcm_dataMemoryLength_u32;

                /* Reset the state back to idle */
                Dcm_stDspStateRequestUpload_en=DCM_DSP_REQUESTUPLOAD_IDLE;
                Dcm_stRequestUploadOpstatus_u8 = DCM_INITIAL;
                /* Logic for getting response bytes */
                if(dataBlockLength_u32<=0xFFu)
                {
                    pMsgContext->resData[0]=0x10;
                    pMsgContext->resData[1]=(uint8)dataBlockLength_u32;
                    pMsgContext->resDataLen=0x02;
                }
                else if(dataBlockLength_u32<=0xFFFFuL)
                {
                    pMsgContext->resData[0]=0x20;
                    pMsgContext->resData[1]= (uint8)(dataBlockLength_u32>>8u);
                    pMsgContext->resData[2]=(uint8)dataBlockLength_u32;
                    pMsgContext->resDataLen=0x03;
                }
                else if(dataBlockLength_u32<=0xFFFFFFuL)
                {
                    pMsgContext->resData[0]=0x30;
                    pMsgContext->resData[1]= (uint8)(dataBlockLength_u32>>16u);
                    pMsgContext->resData[2]= (uint8)(dataBlockLength_u32>>8u);
                    pMsgContext->resData[3]=(uint8)dataBlockLength_u32;
                    pMsgContext->resDataLen=0x04;
                }
                else
                {
                    pMsgContext->resData[0]=0x40;
                    pMsgContext->resData[1]= (uint8)(dataBlockLength_u32>>24u);
                    pMsgContext->resData[2]= (uint8)(dataBlockLength_u32>>16u);
                    pMsgContext->resData[3]= (uint8)(dataBlockLength_u32>>8u);
                    pMsgContext->resData[4]= (uint8)dataBlockLength_u32;
                    pMsgContext->resDataLen=0x05;
                }

                Dcm_ProcessingDone(pMsgContext);
            }
            /* If application needs more time for processing, update the Opstatus to PENDING */
            else if(dataretVal_u8==DCM_E_PENDING)
            {
                Dcm_stRequestUploadOpstatus_u8 = DCM_PENDING;
                /* Do nothing as state is unchanged */
            }
            /* If application returns any value other than E_OK and E_PENDING */
            else
            {
                dataNegResCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
            }
        }
        /* If NRC is set by application , reset the Opstatus to INITIAL state  and update state machine to send negative response*/
        if(dataNegResCode_u8!=0x00u)
        {
            Dcm_stDspStateRequestUpload_en = DCM_DSP_REQUESTUPLOAD_ERROR;
        }
    }
    /* State to send negative response code to the tester */
    if(Dcm_stDspStateRequestUpload_en==DCM_DSP_REQUESTUPLOAD_ERROR)
    {
        Dcm_stRequestUploadOpstatus_u8 = DCM_INITIAL;
        /* Call the DCM API to set the negative response */
        Dcm_SetNegResponse(pMsgContext, dataNegResCode_u8);
        /* Reset the state of WMBA state machine to IDLE */
        Dcm_stDspStateRequestUpload_en=DCM_DSP_REQUESTUPLOAD_IDLE;
        /* Finish processing of service */
        Dcm_ProcessingDone(pMsgContext);
    }
}


/**
 ***********************************************************************************************************************
 * Dcm_DspDeactivateRequestUploadPermission :Function called to stop the permission for Transfer Data after RequestUpload
 * and reset the necessary global variables set
 *
 * \param           void:
 *
 * \retval          None
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_DspDeactivateRequestUploadPermission(void)
{
	/*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_DataTransfer_st.isUploadStarted_b       = FALSE;
    Dcm_DataTransfer_st.nrMaxBlockSequenceNum_u32 = 0x00;
    Dcm_TransferData_st.cntCurrentBlockCount = 0x00;
    Dcm_TransferData_st.nrCompletedTransfer_u32 = 0x00;
}

/**
 ***********************************************************************************************************************
 * Dcm_DspActivateRequestUploadPermission :Function called to start the permission for Transfer Data after RequestUpload
 * and set the necessary global variables
 *
 * \param           void:
 *
 * \retval          None
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DspActivateRequestUploadPermission(void)
{
    /*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_DataTransfer_st.isUploadStarted_b  = TRUE;
    Dcm_TransferData_st.nrCompletedTransfer_u32 = 0u;
    Dcm_TransferData_st.cntCurrentBlockCount = 0x00;
    Dcm_UpdateTransferRequestCount();
}


/**
 ***********************************************************************************************************************
 * Dcm_GetRequestUploadStatus :Function called to get the status if RequestUpload is started
 *
 * \param           void:
 *
 * \retval          boolean : Status if RequestUpload is started
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
FUNC(boolean,DCM_CODE)Dcm_GetRequestUploadStatus(void)
{
    return (Dcm_DataTransfer_st.isUploadStarted_b);
}

/**
 ***********************************************************************************************************************
 * Dcm_GetMaxTranferRequestNumber :Function called to get the number of RequestTransfer requests expected  which is caluclated based
 * on memory size and blockLength
 *
 * \param           void:
 *
 * \retval          uint32 : The Number of blocks (TransferData calls) required for completing upload process
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
FUNC(uint32,DCM_CODE)Dcm_GetMaxTranferRequestNumber(void)
{
    return (Dcm_DataTransfer_st.nrMaxBlockSequenceNum_u32);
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
