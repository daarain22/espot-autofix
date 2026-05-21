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
 * $Name______:DcmDspUds_TransferData$
 * $Variant___:AR40.10.0.0$
 * $Revision__:2$
 **********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_TransferData_Inf.h"
#include "DcmCore_DslDsd_Inf.h"

#if((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_TRANSFERDATA_ENABLED!= DCM_CFG_OFF))
#include "DcmDspUds_TransferData_Priv.h"

#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_DspTransferDataStates_ten,       DCM_VAR  ) s_stTransferDataState_en; /*State machine control variable for ECU Reset service*/
VAR (Dcm_TransferData_tst,DCM_VAR) Dcm_TransferData_st;     /* TransferData structure to store all the required parameters */
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(uint32,DCM_VAR) s_dataCurrentBlockSize_u32; /* The variable to store the size of the block requested */
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static VAR(Dcm_OpStatusType,  DCM_VAR) s_stTransferOpstatus_u8;     /* opstatus for handling transfer Data */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 **************************************************************************************************
 * Dcm_Dsp_TransferDataIni : Initialisation function for TransferData (0x36) Service
 *
 * \param           None
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_Dsp_TransferDataIni(void)
{
    /* Canceling the read operation if INI of the service is called */
    if(DCM_PENDING == s_stTransferOpstatus_u8 )
    {
        /* canceling the read operation if INI is called due to general reject behaviour */
        (void)(DcmAppl_Dcm_ReadMemory(DCM_CANCEL,
                                      Dcm_DataTransfer_st.dataMemoryIdentifier_u8,
                                      Dcm_DataTransfer_st.dataMemoryAddress_u32,
                                      s_dataCurrentBlockSize_u32,
                                      NULL_PTR));
    }

    /* Initializing the block sequence counter */
    Dcm_TransferData_st.cntCurrentBlockCount = 0u;
    /* Number of completed transfers */
    Dcm_TransferData_st.nrCompletedTransfer_u32 = 0u;
    /* Initializing the opstatus to INITIAL */
    s_stTransferOpstatus_u8 = DCM_INITIAL;
    /* Initializing the state variable of Transfer data to IDLE state */
    s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_IDLE;
    /* Resetting the complete context of sequence */
    Dcm_DspDeactivateRequestUploadPermission();
}

/**
 **************************************************************************************************
 * Dcm_DcmTransferData : TransferData (0x36) Service
 * The TransferData service is used by the client to transfer data either from the client to the server (download)
 * or from the server to the client (upload).The service currently supports onlu upload of data
 *
 * \param           pMsgContext: Pointer to message structure
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC(void,DCM_CODE) Dcm_DcmTransferData(P2VAR(Dcm_MsgContextType,AUTOMATIC,DCM_INTERN_DATA) pMsgContext)
{
    VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) dataNegResponseCode_u8;    /* Negative response code indicator */
    VAR(Dcm_ReadMemoryRet_t,AUTOMATIC) dataReadMemRetValue_en;
    VAR(uint8,AUTOMATIC) dataReturnValue_u8;    /* return value from the application */
    VAR(uint8,AUTOMATIC) dataReceivedBlockSequenceNr_u8;    /* Block sequence number from the request */

    /* Initializing the local variables */
    dataNegResponseCode_u8 = 0u;
    /* Storing the block sequence number in the request locally */
    dataReceivedBlockSequenceNr_u8 = pMsgContext->reqData[0];

    if(s_stTransferDataState_en == DCM_DSP_TRANSFERDATA_IDLE)
    {
        /* setting the state to Error state before doing all the NRC checks */
        s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_ERROR;

        /* Minimum length check if Previous request was RequestUpload - NRC 0X13*/
        if(pMsgContext->reqDataLen < DCM_TRANSFERDATA_MIN_LEN)
        {
            dataNegResponseCode_u8 = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
        }
        /* RequestSequence check if Previous request was RequestUpload - NRC 0X24*/
        /* If the requested memory size from requestUpload service is already uploaded to the client and the sequence number is not repeated -  NRC 0x24 */
        /* MR12 RULE VIOLATION:This is required for implementation*/
        else if((Dcm_DataTransfer_st.isUploadStarted_b == FALSE) ||  ((Dcm_DataTransfer_st.isUploadStarted_b != FALSE) &&  (Dcm_TransferData_st.nrCompletedTransfer_u32 == Dcm_GetMaxTranferRequestNumber()) && (dataReceivedBlockSequenceNr_u8 !=  Dcm_TransferData_st.cntCurrentBlockCount)))
        {
            dataNegResponseCode_u8 = DCM_E_REQUESTSEQUENCEERROR;
        }

        /* NRC 0x71 check has to be done here if Request Download service is active before */
        /* Checking if the TransferData begins with Block sequence count 0x01 */
        else if((Dcm_TransferData_st.nrCompletedTransfer_u32 == 0u)&&(dataReceivedBlockSequenceNr_u8!=1u))
        {
            dataNegResponseCode_u8 = DCM_E_WRONGBLOCKSEQUENCECOUNTER;
        }
        /* Checking if the block sequence count rolls over to zero after reaching oxff */
        else if((Dcm_TransferData_st.cntCurrentBlockCount == 0xFFu) && (dataReceivedBlockSequenceNr_u8!=0x00u) && (dataReceivedBlockSequenceNr_u8!=0xFFu))
        {
            /* When the block sequence counter reaches 0xff */
            dataNegResponseCode_u8 = DCM_E_WRONGBLOCKSEQUENCECOUNTER;
        }
        /* Block sequence check - checking if the block is repeated or if it is the next block - NRC 0X73 */
        else if((Dcm_TransferData_st.cntCurrentBlockCount != 0xffu)&&(dataReceivedBlockSequenceNr_u8 != Dcm_TransferData_st.cntCurrentBlockCount) && (dataReceivedBlockSequenceNr_u8 != (Dcm_TransferData_st.cntCurrentBlockCount+1u)))
        {
            /* When the block sequence is less than 0xff */
            dataNegResponseCode_u8 = DCM_E_WRONGBLOCKSEQUENCECOUNTER;
        }
        else
        {
            /* increment the address and the block size only if it is the next block */
            if(((Dcm_TransferData_st.cntCurrentBlockCount == 0xffu) && (dataReceivedBlockSequenceNr_u8==0x00u)) ||
                    ((Dcm_TransferData_st.cntCurrentBlockCount != 0xffu)&&(dataReceivedBlockSequenceNr_u8 == (Dcm_TransferData_st.cntCurrentBlockCount+1u))))
            {
                /* updatint the block size */
                /* Checking if the block expected is not the last block */
                if(Dcm_TransferData_st.nrCompletedTransfer_u32 < (Dcm_GetMaxTranferRequestNumber()-1u))
                {
                    s_dataCurrentBlockSize_u32 = Dcm_DataTransfer_st.dataMaxBlockLength_u32-2u;
                }
                /* Checking if the block expected is the last block */
                else
                {
                    /* if the last block is a multiple of MaxBlockLength */
                    if((Dcm_DataTransfer_st.dataMemorySize_u32 % (Dcm_DataTransfer_st.dataMaxBlockLength_u32 - 2u))==0u)
                    {
                        s_dataCurrentBlockSize_u32 = Dcm_DataTransfer_st.dataMaxBlockLength_u32 - 2u;
                    }
                    /* if the last block is not a multiple of MaxBlockLength */
                    else
                    {
                        s_dataCurrentBlockSize_u32 = (Dcm_DataTransfer_st.dataMemorySize_u32 % (Dcm_DataTransfer_st.dataMaxBlockLength_u32 - 2u));
                    }
                }

                /* incrementing the address */
                /* Updating the memory address to read the requested block */
                /* if it is not the 1st block, increment the address. The base address has to be sent for the first block */
                if(Dcm_TransferData_st.nrCompletedTransfer_u32!=0u)
                {
                    /* The memory address is incremented in terms of MaxBlockSize */
                    Dcm_DataTransfer_st.dataMemoryAddress_u32 = Dcm_DataTransfer_st.dataMemoryAddress_u32 + (Dcm_DataTransfer_st.dataMaxBlockLength_u32-2u);
                }
            }

            /* Moving the state to check the permission from application */
            s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_CHECKACCESS;
        }
    }

    if(s_stTransferDataState_en == DCM_DSP_TRANSFERDATA_CHECKACCESS)
    {
        /* calling the application to do NRC checks for 0x31,0x72,0x92,0x93 and manufacturer/supplier specific checks */
        /* If Transfer request paramter record is present in the request */
        if(pMsgContext->reqDataLen>1u)
        {
            dataReturnValue_u8 = DcmAppl_Dcm_CheckPermissionForTransferData(dataReceivedBlockSequenceNr_u8,
                    Dcm_DataTransfer_st.dataMemoryIdentifier_u8,
                    Dcm_DataTransfer_st.dataMemoryAddress_u32,
                    s_dataCurrentBlockSize_u32,
                    &pMsgContext->reqData[1],
                    (pMsgContext->reqDataLen)-1u,
                    &dataNegResponseCode_u8
            );
        }
        /* If Transfer request paramter record is not present in the request */
        else
        {
            dataReturnValue_u8 = DcmAppl_Dcm_CheckPermissionForTransferData(dataReceivedBlockSequenceNr_u8,
                    Dcm_DataTransfer_st.dataMemoryIdentifier_u8,
                    Dcm_DataTransfer_st.dataMemoryAddress_u32,
                    s_dataCurrentBlockSize_u32,
                    NULL_PTR,
                    0,
                    &dataNegResponseCode_u8
            );

        }
        if(dataNegResponseCode_u8 != 0)
        {
            /* Moving to the error state */
            s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_ERROR;
        }
        else if(dataReturnValue_u8 == DCM_E_PENDING)
        {
            /* Do nothing. Be in the same state */
        }
        else if(dataReturnValue_u8 == E_OK)
        {
            /* Moving the state to call the application to read from the memory if requestUpload service is active previously */
            s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_READWRITE;
        }
        else
        {
            /* In case the application does not NRC, but returns E_NOT_OK(or any value other than E_OK, E_PENDING and E_NOT_OK), then Dcm shall send NRC 0x22 */
            dataNegResponseCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
            /* Moving to the error state */
            s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_ERROR;
        }

    }

    if(s_stTransferDataState_en == DCM_DSP_TRANSFERDATA_READWRITE)
    {

        /* Call the application if the requested memory size is less than the Dcm transmission buffer size */
        if(s_dataCurrentBlockSize_u32 <=pMsgContext->resMaxDataLen)
        {
            /* Calling the application to read the data from the memory */
            dataReadMemRetValue_en =  DcmAppl_Dcm_ReadMemory(s_stTransferOpstatus_u8,
                                                         Dcm_DataTransfer_st.dataMemoryIdentifier_u8,
                                                         Dcm_DataTransfer_st.dataMemoryAddress_u32,
                                                         s_dataCurrentBlockSize_u32,
                                                         &pMsgContext->resData[1]);

            if(DCM_READ_PENDING==dataReadMemRetValue_en)
            {
                s_stTransferOpstatus_u8 = DCM_PENDING;
                /* Be in the same state */
            }
            else if(DCM_READ_OK == dataReadMemRetValue_en)
            {
                /* if this is not the repeated block, update the block sequence count and the number of completed transfers */
                /* update the block sequence count to zero when it reaches 0xff and the tester client requests for the next block which is 0x00 */
                if((Dcm_TransferData_st.cntCurrentBlockCount == 0xffu)&&(dataReceivedBlockSequenceNr_u8==0u))
                {
                    /* increment the block sequence counter everytime the trasnferData is done for a new block and not the repeated block */
                    Dcm_TransferData_st.cntCurrentBlockCount = 0;
                    /* incrementing the number of transfers completed excluding the repeated ones */
                    Dcm_TransferData_st.nrCompletedTransfer_u32++;
                }
                /* If the block sequence counter is below 0xff and the client has requested for the next block,
                 * increment the internal block sequence count and the number of completed transfers */
                else if((Dcm_TransferData_st.cntCurrentBlockCount != 0xffu)&&(dataReceivedBlockSequenceNr_u8 == (Dcm_TransferData_st.cntCurrentBlockCount+1u)))
                {
                    /* increment the block sequence counter everytime the trasnferData is done for a new block and not the repeated block */
                    Dcm_TransferData_st.cntCurrentBlockCount++;
                    /* incrementing the number of transfers completed excluding the repeated ones */
                    Dcm_TransferData_st.nrCompletedTransfer_u32++;
                }
                else
                {
                    /* dummy else */
                }

                    /*Response is already filled by the application*/
                    /* updating the block sequence count in the response */
                    pMsgContext->resData[0]= dataReceivedBlockSequenceNr_u8;
                    /* Set final response length */
                    pMsgContext->resDataLen =  s_dataCurrentBlockSize_u32+1u;
                    /* Reset the state of transferData state machine to IDLE */
                    s_stTransferDataState_en  = DCM_DSP_TRANSFERDATA_IDLE;
                    /* reset the opstatus to INITIAL */
                    s_stTransferOpstatus_u8    = DCM_INITIAL;
                    /* Finish processing of service */
                    Dcm_ProcessingDone(pMsgContext);

            }
            else
            {
                /*Read has failed*/
                dataNegResponseCode_u8 = DCM_E_GENERALREJECT;
                s_stTransferOpstatus_u8 = DCM_INITIAL;
                s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_ERROR;
            }
        }
        else
        {
            /* in case the requested memory size exceeds the Dcm buffer size */
            dataNegResponseCode_u8 = DCM_E_RESPONSE_TOO_LONG;
            s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_ERROR;
            /* Report development error "DCM_E_INTERFACE_BUFFER_OVERFLOW" to DET module if the DET module is enabled */
            DCM_DET_ERROR(DCM_TRANSFERDATA_ID, DCM_E_INTERFACE_BUFFER_OVERFLOW)
        }
    }

    if(s_stTransferDataState_en == DCM_DSP_TRANSFERDATA_ERROR)
    {
        /* If negative response code is not set, send NRC 0x22 */
        if(dataNegResponseCode_u8==0x00)
        {
            dataNegResponseCode_u8 = DCM_E_CONDITIONSNOTCORRECT;
        }
        /* resetting the complete context of sequence */
        Dcm_DspDeactivateRequestUploadPermission();
        /* Reset the TransferData state machine */
        s_stTransferDataState_en = DCM_DSP_TRANSFERDATA_IDLE;
        /* reset the opstatus to INITIAL */
        s_stTransferOpstatus_u8    = DCM_INITIAL;
        /* Call the API to prepare negative response */
        Dcm_SetNegResponse(pMsgContext, dataNegResponseCode_u8);
        /* Call the API to send the response */
        Dcm_ProcessingDone (pMsgContext);
    }
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /* ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_TRANSFERDATA_ENABLED!= DCM_CFG_OFF)) */
