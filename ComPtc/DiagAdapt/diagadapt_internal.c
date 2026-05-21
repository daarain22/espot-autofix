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
* $Namespace_:\Misc\DiagAdapt$
* $Class_____:C$
* $Name______:diagadapt_internal$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/



/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "diagadapt_inf.h"
#include "diagadapt_prot.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/*
 * Global service table pointer in ADAPTER.
 * This holds the pointer to currently active service in the ADAPTER service table.
 * This is initialised with current service  in function DiagAdapt_ProcessService()
 */
static DiagAdapt_SrvTable_t* DiagAdaptServiceTable_pcs;

/*
 * Relevant while calling MEDC17 service only.This variable used to remember the data copy direction.
 * TRUE : Contents are copied from reqData to resData, dBuf_pu8 is assigned with resData and service is called.
 * Copying the response after the service execution is not required.
 * FALSE : dBuf_pu8 is assigned with reqData and service is called. After the service execution contents should be
 * copied from reqData to resData.
 */
static bool    DiagAdapt_CopyDir_b;

/*
 * DiagCom message structure
 * While calling MEDC17 services, pointer to this structure is passed as a parameter.
 * The variable dMulRespAllow_b is used by KWP services.
 * This has no relevance for UDS/OBD services.
 * Hence this is initialised as FALSE and not referenced in later part of the code.
 */
static DiagCom_Msg_t DiagAdapt_Msg_s;


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */


static void DiagAdapt_ConvertInterface(const Dcm_MsgContextType* pMsgContext);
static void DiagAdapt_ProcessReturnValue(void);

/* The file contains all the internal functions of ADAPTER */

/**
 ***************************************************************************************************
 * DiagAdapt_ProcessService -  Process the received service.
 *  This function is called by the ADAPTER service interpreter, after receiving a valid tester request.
 *  This function decides whether to call MEDC17 or DCM-DSP service based on the service type and
 *  associated configuration information.
 *
 * \param           pMsgContext - Pointer to Dcm_MsgContextType.
 * \return
 * \retval          none
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void DiagAdapt_ProcessService(Dcm_MsgContextType* pMsgContext)
{
    /* Definition of local variables */
    /* Pointer to service table element */
    DiagAdapt_SrvTable_t* ServiceTable_pcs;

    /* If this is the first call of the service by DCM , update the global variable DiagAdaptServiceTable_pcs */
    if (DiagAdapt_State_s.CurrentActiveService_e == DIAGADAPT_INI)
    {
        /*
         * Pointer to the current service in ADAPTER service table.
         * The variable DiagAdapt_State_s.index_u8 will be updated with the index of the current service in
         * ADAPTER service interpreter.
         * Update the global variable DiagAdaptServiceTable_pcs with pointer to active service in service table.
         * This variable is used in DiagAdapt_Co_Proc() function to directly access the current service.
         */
        DiagAdaptServiceTable_pcs = DiagAdapt_Config_pcs->ServiceTable_pcs;
        DiagAdaptServiceTable_pcs += DiagAdapt_State_s.index_u8;
    }
    /* Initialise local pointer ServiceTable_pcs */
    ServiceTable_pcs = DiagAdaptServiceTable_pcs;

    /* Handle MEDC17 application mode */
    /* First call of the service */
    if (DiagAdapt_State_s.CurrentActiveService_e == DIAGADAPT_INI)
    {
        /*
         * Update the category of current service and pointer to Dcm_MsgContextType in the state variable for later
         * reference.
         */
        DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_MEDC17_SRV;
        DiagAdapt_State_s.pMsgContext = pMsgContext;
        /* Reset the Response Length before calling the service */
        pMsgContext->resDataLen = 0x00;

        /* Set scheduling to TRUE initially. */
        /* The variable will be retained in TRUE state in function DiagAdapt_ProcessReturnValue(). */
        DiagAdapt_State_s.ScheduleActive_b = TRUE;


        /* Call the function to convert the interface from DiagCom_Msg_t to Dcm_MsgContextType */
        DiagAdapt_ConvertInterface(pMsgContext);

        /* Call MEDC17 service */
        ServiceTable_pcs->MEDC17ServiceHandler_pf((const void *)ServiceTable_pcs->Config_pv, &DiagAdapt_Msg_s);

        /* Analyse the return value of MEDC17 service and take appropriate actions */
        DiagAdapt_ProcessReturnValue();
    }
}



/**
 ***************************************************************************************************
 * DiagAdapt_ConvertInterface
 *  This function is called by DiagAdapt_ProcessService(),before calling MEDC17 service .
 *  This function will convert the interface structure of DCM (Dcm_MsgContextType) to interface
 *  structure of MEDC17(DiagCom_Msg_t).
 *
 * \param           pMsgContext - pointer to Dcm_MsgContextType.
 * \return          No explicit return value.
 *                  Update the structure DiagAdapt_Msg_s with relevant information.
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
static void DiagAdapt_ConvertInterface(const Dcm_MsgContextType* pMsgContext)
{
    /* Define local variables */
    /* Temporary pointers */
    Dcm_MsgType DestBuffer_pau8;
    Dcm_MsgType SourceBuffer_pau8;
    uint32 Index_u32;

    /* Give reqData buffer to MEDC17 service */
    DiagAdapt_Msg_s.dBuf_pu8 = pMsgContext->reqData;
    /*
     * Default value in this function is FALSE.
     * FALSE : dBuf_pu8 is assigned with reqData and service is called. After the service execution contents should be
     * copied from reqData to resData.
     */
    DiagAdapt_CopyDir_b = FALSE;

    /* Same buffer is used for Rx & Tx */
    if (RxTxBuffer_b != FALSE)
    {
    #if (DIAGADAPT_RXBUFFER_OFFSET != 0)
        /*
         * resData pointer is leading reqData pointer by offset DIAGADAPT_RXBUFFER_OFFSET
         * Copy the request into response buffer , if request length is smaller than or equal to
         * DIAGADAPT_OPTIMAL_REQUEST_LENGTH
         * Request length should also be less than or equal to the available response buffer length.
         */
        if ((pMsgContext->reqDataLen <= DIAGADAPT_OPTIMAL_REQUEST_LENGTH) &&
                (pMsgContext->reqDataLen <= pMsgContext->resMaxDataLen))
        {
            /* Copy the contents from reqData to resData */
            DiagAdapt_CopyDir_b = TRUE;

            /*
             * Initialise DestBuffer_pau8 & SourceBuffer_pau8.
             * The copy operation has to be done from the end of data, to avoid over writing(Since Rx & Tx buffers
             * are shared and resData is a leading pointer, if copy operation is done from beginning it may result in
             * overwriting the contents of reqData).
             */
            DestBuffer_pau8 = (pMsgContext->resData + pMsgContext->reqDataLen) - 1;
            SourceBuffer_pau8 = (pMsgContext->reqData + pMsgContext->reqDataLen) - 1;
            /* Copy contents from reqData to resData */
            for (Index_u32 =pMsgContext->reqDataLen; Index_u32 !=0u; Index_u32--)
            {
                *DestBuffer_pau8 = *SourceBuffer_pau8;
                DestBuffer_pau8--;
                SourceBuffer_pau8--;
            }
            /* Give resData buffer to MEDC17 service */
            DiagAdapt_Msg_s.dBuf_pu8 = pMsgContext->resData;

        }
        else
        {
            /* This is the default case and is already done in the beginning. */
            /* DiagAdapt_CopyDir_b = FALSE; */
            /* Give reqData buffer to MEDC17 service */
            /* DiagAdapt_Msg_s.dBuf_pu8 = pMsgContext->reqData; */

        }
    #elif (DIAGADAPT_TXBUFFER_OFFSET != 0)
    /* Currently not implemented */
    #else
        /*
         * reqData & resData are same
         * Assign dBuf_pu8 with reqData and call the service.
         * This is the default case and is already done in the beginning
         */
         /* DiagAdapt_Msg_s.dBuf_pu8 = pMsgContext->reqData; */
         /* After the service execution, copying the response is not required*/
         DiagAdapt_CopyDir_b = TRUE;

    #endif
    }
    /* Different buffer is used for Rx & Tx */
    else
    {
        if (pMsgContext->reqDataLen <= pMsgContext->resMaxDataLen)
        {
            /* Copy the contents from reqData to resData */
            DiagAdapt_CopyDir_b = TRUE;
            /* Initialise DestBuffer_pau8 & SourceBuffer_pau8 pointers */
            DestBuffer_pau8 = pMsgContext->resData;
            SourceBuffer_pau8 = pMsgContext->reqData;
            /* Copy reqData to resData */
            for (Index_u32 = pMsgContext->reqDataLen; Index_u32 !=0u; Index_u32--)
            {
                *DestBuffer_pau8 = *SourceBuffer_pau8;
                DestBuffer_pau8++;
                SourceBuffer_pau8++;
            }
            /* Give resData buffer to MEDC17 service */
            DiagAdapt_Msg_s.dBuf_pu8 = pMsgContext->resData;
        }
        /*
         * Request data can not be fit into result data buffer.
         * Hence call the service with reqData pointer and copy the response to resData pointer,after
         * the execution of the service.
         */
        else
        {
            /* This is the default case and is already done in the beginning. */
            /* DiagAdapt_CopyDir_b = FALSE; */
            /* Give reqData buffer to MEDC17 service */
            /* DiagAdapt_Msg_s.dBuf_pu8 = pMsgContext->reqData; */

        }
    }/* if (RxTxBuffer_b == TRUE) */

    /* Read SID value from the current element of ADAPTER service table */
    DiagAdapt_Msg_s.dSID_u8 = DiagAdaptServiceTable_pcs->SID_u8;

    /* Maximum buffer available for response */
    DiagAdapt_Msg_s.dBufSize_u16 = (uint16)pMsgContext->resMaxDataLen;

    /* Length of the request message */
    DiagAdapt_Msg_s.numBytesReq_u16 = (uint16)pMsgContext->reqDataLen;

    /* Read the first parameter from the request buffer */
    DiagAdapt_Msg_s.dFirstPara_u8 = pMsgContext->reqData[DIAGADAPT_SUBFUNCTION_POSITION];

    /* First call of the service. Hence make the previous response type as DIAGCOM_NIL */
    DiagAdapt_Msg_s.stPrevResp_u8 = DIAGCOM_NIL;
}




/**
 ***************************************************************************************************
 * DiagAdapt_ProcessReturnValue
 *  This function is called by DiagAdapt_ProcessService(),after calling the MEDC17 service.
 *  This function will analyse the return value of the MEDC17 service and invokes coresponding DCM
 *  operations.
 *
 * \param           No explicit parameter.
 *                  Works on static variable DiagAdapt_Msg_s
 * \return          none
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
static void DiagAdapt_ProcessReturnValue(void)
{
    Dcm_MsgType DestBuffer_pau8;
    Dcm_MsgType SourceBuffer_pau8;
    uint16 Index_u16;

    /* Update the previous response type */
    DiagAdapt_Msg_s.stPrevResp_u8 = DiagAdapt_Msg_s.stResp_u8;
    /* Invoke DCM based on the current response type */
    switch (DiagAdapt_Msg_s.stResp_u8)
    {
        case (uint8)DIAGCOM_POS:
        /* Update the response length */
        DiagAdapt_State_s.pMsgContext->resDataLen = DiagAdapt_Msg_s.numBytesResp_u16;

        /* Check if it is required to copy the response */
        if (DiagAdapt_CopyDir_b == FALSE)
        {
            /*
             * Initialise DestBuffer_pau8 & SourceBuffer_pau8.
             * The copy operation is  done from the end of data, to avoid over writing in case Rx & Tx buffers
             * are shared(If Rx & Tx buffers are shared and resData is a leading pointer, if copy operation is done
             * from beginning it may result in overwriting the contents of reqData).
             * If different buffers are used for Rx & Tx , then also this copy operation works.
             */
            DestBuffer_pau8 = (DiagAdapt_State_s.pMsgContext->resData + DiagAdapt_Msg_s.numBytesResp_u16) - 1;
            SourceBuffer_pau8 = (DiagAdapt_State_s.pMsgContext->reqData + DiagAdapt_Msg_s.numBytesResp_u16) - 1;
            /* Copy contents from reqData to resData */
            for (Index_u16 = DiagAdapt_Msg_s.numBytesResp_u16; Index_u16 != 0; Index_u16--)
            {
                *DestBuffer_pau8 = *SourceBuffer_pau8;
                DestBuffer_pau8--;
                SourceBuffer_pau8--;
            }
        }

        /* Inform DCM that the service has finished processing. */
        Dcm_ProcessingDone(DiagAdapt_State_s.pMsgContext);

        /* Stop the scheduling */
        DiagAdapt_State_s.ScheduleActive_b = FALSE;
        /* Change the DiagAdapt state to wait for confirmation*/
        DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_CONFIRMATION;

        break;

        case (uint8)DIAGCOM_NEG:
        Dcm_SetNegResponse (DiagAdapt_State_s.pMsgContext, DiagAdapt_Msg_s.dBuf_pu8[DIAGCOM_NRPOS_DU8]);
        /* Inform DCM about the same */
        Dcm_ProcessingDone(DiagAdapt_State_s.pMsgContext);

        /* Stop the scheduling */
        DiagAdapt_State_s.ScheduleActive_b = FALSE;
        /* Change the DiagAdapt state to wait for confirmation*/
        DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_CONFIRMATION;

        break;

        case (uint8)DIAGCOM_NORESP:
        /*
         * OBD services can return DIAGCOM_NORESP.
         * Suppress the response in this case.
         */
        DiagAdapt_State_s.pMsgContext->msgAddInfo.suppressPosResponse = TRUE;
        Dcm_ProcessingDone(DiagAdapt_State_s.pMsgContext);

        /* Stop the scheduling */
        DiagAdapt_State_s.ScheduleActive_b = FALSE;
        /* Change the DiagAdapt state to wait for confirmation*/
        DiagAdapt_State_s.CurrentActiveService_e = DIAGADAPT_CONFIRMATION;
        break;

        case (uint8)DIAGCOM_WAITPENDIMM:
#if (DCM_FORCE_RESPPEND_ENABLED != DCM_CFG_OFF)
        /* Force Response Pend response */
        (void)Dcm_ForceRespPend();
#endif /* #if (DCM_FORCE_RESPPEND_ENABLED != DCM_CFG_OFF) */
        break;

        case (uint8)DIAGCOM_WAIT:
        case (uint8)DIAGCOM_WAITPEND:
        /* Keep quiet.Call the service in the next cycle again */
        break;

            /* The following return values are not supported */
        case (uint8)DIAGCOM_NIL:
        case (uint8)DIAGCOM_POSAGAIN:
        case (uint8)DIAGCOM_NEGAGAIN:
        case (uint8)DIAGCOM_NORESPAGAIN:
        case (uint8)DIAGCOM_WAITHS:
        case (uint8)DIAGCOM_WAITHSIMM:
        break;

        default:
        break;

    }

}


/**
 ***************************************************************************************************
 * DiagAdapt_Co_Proc - Cyclic process in ADAPTER
 *  This process should be configured in the same raster in which DCM proc is configured.
 *  This proc should be configured after the DCM proc.
 *  This proc is used to schedule services, if scheduling is enabled in ADAPTER.
 *
 * \param           none.
 * \return          none
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DiagAdapt_Co_Proc(void)
{
    /* Pointer to the current service in ADAPTER service table */
    DiagAdapt_SrvTable_t* ServiceTable_pcs;
    ServiceTable_pcs = DiagAdaptServiceTable_pcs;

    /* Check if scheduling is active */
    if (DiagAdapt_State_s.ScheduleActive_b != FALSE)
    {
        /* Call MEDC17 service */
        ServiceTable_pcs->MEDC17ServiceHandler_pf((const void *)ServiceTable_pcs->Config_pv, &DiagAdapt_Msg_s);
        DiagAdapt_ProcessReturnValue();

    }
}

