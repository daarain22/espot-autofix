/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanIf$
* $Class_____:C$
* $Name______:CanIf_TxConfirmation$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanIf_Priv.h"

/*Can.h included for Can_Write()*/
/*Version check done in CanIf_SetController.c*/
#include "Can.h"

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */
/********************************************************************************************************************/
/* Function name    : CanIf_TxConfirmation                                                                          */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_TxConfirmation(
                                                                    VAR(PduIdType,AUTOMATIC) CanTxPduId
                                                                 )                                                  */
/* Description      : This service is called by the CAN driver after the CAN L-PDU has been transmitted on the CAN
                      network.                                                                                      */
/* Parameter        : CanTxPduId                                                                                    */
/* Return value     : None                                                                                          */
/********************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_TxConfirmation(
                                            VAR(PduIdType,AUTOMATIC) CanTxPduId
                                           )
{
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, CANIF_CFG_CONST) TxPduConfig_Temp;

    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;
    #endif


 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, CANIF_CFG_CONST) TxPduConfig_pcs;
    P2VAR(uint8,AUTOMATIC,AUTOMATIC) LocalBufferPtr;
    P2VAR(uint8,AUTOMATIC,AUTOMATIC) TxBufferPtr;
    VAR(uint16_least,AUTOMATIC) LoopIdx;
    VAR(uint16,AUTOMATIC) BufferIdx;
    VAR(uint16,AUTOMATIC) BufferEndIdx;
    VAR(Can_PduType,AUTOMATIC) PduInfo;
    VAR(Can_ReturnType,AUTOMATIC) Status;
    /* FC_VariationPoint_START */
#if(CANIF_FD_SUPPORT == STD_OFF)
    /* FC_VariationPoint_END */
    /* Local Copy of the transmit buffer */
    VAR(uint8,AUTOMATIC) PduLocalBuffer[9];
    /* FC_VariationPoint_START */
#else
    /* Local Copy of the transmit buffer */
    VAR(uint8,AUTOMATIC) PduLocalBuffer[65];
#endif
    /* FC_VariationPoint_END */
    VAR(uint8,AUTOMATIC) StartIdx;
    VAR(uint8,AUTOMATIC) EndIdx;
    VAR(uint8_least,AUTOMATIC) PduIdx;

    /*To hold the local copy of pointer to CanIf_TxBufferAllocated[]*/
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) TxBuffAllocPtr_Temp;

    /*To hold the local copy of CanIf_TxBufferAllocated_0*/
    VAR(boolean,AUTOMATIC) TxBuffStatus_Temp;

    /*Temp variable to hold the status of CanIf_HTHBusyStatusFlag_a_b[]*/
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) HTHStatusPtr_Temp;

    /*Flag to decide whether the call for Can_Write()*/
    VAR(boolean, AUTOMATIC ) TxReq;

    #endif




#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    P2VAR (boolean, AUTOMATIC,AUTOMATIC) PNCtrl_Flag_Ptr_Temp;
    #endif

#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    P2VAR(CanIf_NotifStatusType, AUTOMATIC, AUTOMATIC) TxConfStatus_Temp;

    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_Temp;

    /*To store the controller state (Device mode)*/
    VAR (CanIf_ControllerModeType, AUTOMATIC) DeviceMode_Temp;
    #endif

#if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)
    P2VAR(CanIf_NotifStatusType, AUTOMATIC, AUTOMATIC) TxNotifPtr_Temp;
    #endif

#if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
    P2CONST(CanIf_TxCbk_Prototype, AUTOMATIC, AUTOMATIC) TxCbkPtr_Temp;
    #endif

#if(CANIF_VARIANT_INFO == 1)
    TxPduConfig_Temp = CanIf_TxPduConfig_0;
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_TotalTxPduId = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;
    #endif

 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxBuffAllocPtr_Temp = CanIf_TxBufferAllocated_0;

    HTHStatusPtr_Temp = CanIf_HTHBusyStatusFlag_a_b_0;

    TxBuffStatus_Temp = FALSE;

    TxReq = FALSE;
    #endif

#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    PNCtrl_Flag_Ptr_Temp = CanIf_PNTxPdu_CntrlFlg_a_0;
    #endif


#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfStatus_Temp = CanIf_TxConf_State;
    ControllerState_Temp = CanIf_ControllerState_0;
    #endif

#if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)
    TxNotifPtr_Temp = CanIf_TxNotification_0;
    #endif

#if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
    TxCbkPtr_Temp = CanIf_TxCbk_0;
    #endif
#else

    /*No need to find the CustId, since CanDrv would be passing the CustId itself.*/
    TxPduConfig_Temp = CanIf_ConfigSetPtr->TxPduConfig;
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_TotalTxPduId = CanIf_ConfigSetPtr->NumCanTxPduId + CanIf_ConfigSetPtr->NumDynamicCanTxPduId;
    #endif

 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxBuffAllocPtr_Temp = CanIf_ConfigSetPtr->TxBufferAllocPtr;
    HTHStatusPtr_Temp = CanIf_ConfigSetPtr->HTHStatusFlagPtr;
    TxBuffStatus_Temp = FALSE;
    TxReq = FALSE;
    #endif
#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    PNCtrl_Flag_Ptr_Temp = CanIf_ConfigSetPtr->PNCtrlsStatusPtr;
    #endif


#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfStatus_Temp = CanIf_ConfigSetPtr->TxConfStatusPtr;
    ControllerState_Temp = CanIf_ConfigSetPtr->CtrlStatePtr;
    #endif

#if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)
    TxNotifPtr_Temp = CanIf_ConfigSetPtr->TxNotifPtr;
    #endif

#if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
    TxCbkPtr_Temp = CanIf_ConfigSetPtr->TxUSER_CDDCbkPtr;
    #endif

    /*Get the CustId of the Tx-Pdu since in CanIf_Transmit() the Can_Write() is passed with the TxPduId itself
     * This neutralises the effect*/
    /* First check if the parametre passed ie the Tx-PduId is a valid one or not. This check is required to avoid "Fencepost error"
     * in CanIf_TxPduId_CustId_LUT[][]*/
    if(CanTxPduId < CANIF_NUM_CUSTID_ENTRIES)
    {
        /* If valid, get the Cust Id and put it in 'CanTxPduId'.
         * Cust Id is required since the CanIf_TxPduConfig[] is arranged as per CustId*/
        CanTxPduId = CanIf_TxPduId_CustId_LUT[CanTxPduId][CanIf_ActiveCfgSet];

        /*Return E_NOT_OK if the CustId  = CANIF_TOTAL_TXPDUS, since it means the Tx-Pdu is
         * not present in the active configset*/
        if(CanTxPduId == CANIF_TOTAL_TXPDUS)
        {
            return;
        }
    }
    else
    {
        /*Else return E_NOT_OK*/
        return;
    }

#endif

    /* If CAN Interface is uninitialized, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((CanIf_Init_Flag == FALSE), CANIF_TX_CONFIRMATION_SID, CANIF_E_UNINIT)

    /* If CanTxPduId is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((CanTxPduId >= CanIf_TotalTxPduId), CANIF_TX_CONFIRMATION_SID, CANIF_E_INVALID_TXPDUID)


    /* Initialise pointer to Tx PDU configuration
     * Get the pointer frmo base address*/
    #if(CANIF_VARIANT_INFO == 1)
    TxPduConfig_Temp = CanIf_TxPduConfig_0 + CanTxPduId;
    #else
    TxPduConfig_Temp = (CanIf_ConfigSetPtr->TxPduConfig) + CanTxPduId;
    #endif


    #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)

    /*Enter critical section*/
    SchM_Enter_CanIf_PNPduStatusNoNest();

    /*Reset CanIf_PNTxPdu_CntrlFlg_a_0[] only if it was not FALSE*/
    if(*(PNCtrl_Flag_Ptr_Temp +(TxPduConfig_Temp->ControllerRefId)) != FALSE)
    {
        /*Reset CanIf_PNTxPdu_Config_Ctrl_a_0[] to FALSE*/
        *(PNCtrl_Flag_Ptr_Temp +(TxPduConfig_Temp->ControllerRefId)) = FALSE;
    }

    /*Enter critical section*/
    SchM_Exit_CanIf_PNPduStatusNoNest();

    #endif


    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)

    /*Initialise pointer to Controller State configuration
     *Get the pointer from base address */
#if(CANIF_VARIANT_INFO == 1)
    ControllerState_Temp = CanIf_ControllerState_0 + (TxPduConfig_Temp->ControllerRefId);
#else
    ControllerState_Temp = CanIf_ConfigSetPtr->CtrlStatePtr + (TxPduConfig_Temp->ControllerRefId);
#endif


    /*Enter critical section*/
    SchM_Enter_CanIf_ControllerState();

    /*Make local copy of Device mode*/
    DeviceMode_Temp = ControllerState_Temp->DeviceMode;

    /*Exit critical section*/
    SchM_Exit_CanIf_ControllerState();

    /* Enter Critical Section */
    SchM_Enter_CanIf_TxRxNotifNoNest();

    /*Update the CanIf_TxConf_State[] if controller is in STARTED mode*/
    if( (*(TxConfStatus_Temp + (TxPduConfig_Temp->ControllerRefId)) != CANIF_TX_RX_NOTIFICATION) && (DeviceMode_Temp == CANIF_CS_STARTED))
    {
        /* Reset Tx Confirmation state for each controller*/
        *(TxConfStatus_Temp + (TxPduConfig_Temp->ControllerRefId)) = CANIF_TX_RX_NOTIFICATION;

    }

    /* Leave Critical Section */
    SchM_Exit_CanIf_TxRxNotifNoNest();

    #endif


    /* Check if Tx buffering is configured */
  /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /* Enter Critical Section */
    SchM_Enter_CanIf_TxMuxing();

    /* Initialize the pointers */
    LocalBufferPtr = NULL_PTR;
    TxBufferPtr = NULL_PTR;

    /* Check if the Pdu belongs to a BASIC CAN HTH */
    if((TxPduConfig_Temp->StartIdx != CANIF_MAX_PDU_INDEX) &&
       (TxBuffAllocPtr_Temp != NULL_PTR) && (NULL_PTR != HTHStatusPtr_Temp)
        #if CANIF_VARIANT_INFO == 2
       &&
       ((CanIf_ConfigSetPtr->TxBufferPtr) != NULL_PTR)
        #endif
      )
    {
        /*If the given Pdu belongs to BASIC CAN HTH and the configset has BASIC HTHs...*/
        if((CANIF_MAX_BUFFER_OFFSET != TxPduConfig_Temp->TxBufferOffset) && (NULL_PTR != HTHStatusPtr_Temp))
        {
            /*First clear the Tx-buffer status and HTH status of the corresponding HTH i.e its free now*/
            HTHStatusPtr_Temp[TxPduConfig_Temp->HTHStatusFlagIdx] = FALSE;

        }


        /* Get the list of Pdus whose buffers has to be checked */
        StartIdx = TxPduConfig_Temp->StartIdx;
        EndIdx = TxPduConfig_Temp->EndIdx;


        /* Search for pending transmission in all Pdus allocated to the corresponding Hth */
        for(PduIdx = StartIdx; PduIdx <= EndIdx; PduIdx++)
        {

            /* Check if the Tx-Buffer is allocated */
            if(*(TxBuffAllocPtr_Temp +PduIdx) != FALSE)
            {

                /*Enter Critical Section */
                SchM_Enter_CanIf_TxBufAccessNoNest();

                /*Store the Tx-buffer status of the pending message*/
                TxBuffStatus_Temp = *(TxBuffAllocPtr_Temp +PduIdx) ;

                /* Leave Critical Section */
                SchM_Exit_CanIf_TxBufAccessNoNest();

                break;
            }

        }

        if(TRUE == TxBuffStatus_Temp)
        /*Some messages are pending...*/
        {

            /* Initialise pointer to pending Tx PDU configuration */
            #if(CANIF_VARIANT_INFO == 1)
            TxPduConfig_pcs = CanIf_TxPduConfig_0 + PduIdx;
            #else
            TxPduConfig_pcs = (CanIf_ConfigSetPtr->TxPduConfig) + PduIdx;
            #endif

            /*Update the HTH status as busy*/
            HTHStatusPtr_Temp[TxPduConfig_pcs->HTHStatusFlagIdx] =  TRUE;

            /* Get the Tx-buffer index */
            BufferIdx = TxPduConfig_pcs->TxBufferOffset;

            /* Initialize pointers to data and TxBuffer */
            LocalBufferPtr = &(PduLocalBuffer[0]);

            #if(CANIF_VARIANT_INFO == 1)
            TxBufferPtr = CanIf_TxBuffer_0 + BufferIdx;
            #else
            TxBufferPtr = (CanIf_ConfigSetPtr->TxBufferPtr) + BufferIdx;
            #endif

            /*Enter Critical Section */
            SchM_Enter_CanIf_TxBufAccessNoNest();

            /* Copy the DLC into the local buffer */
            *(LocalBufferPtr) = *(TxBufferPtr);


            /* Increment the buffer pointer to copy data */
            TxBufferPtr++;
            LocalBufferPtr++;

            /* Calculate the end of the buffer */
            BufferEndIdx = BufferIdx + PduLocalBuffer[0];

            /* Copy L-Pdu data into a local buffer */
            for(LoopIdx = (BufferIdx + 1); LoopIdx <= BufferEndIdx; LoopIdx++)
            {
                /* Copy data */
                *(LocalBufferPtr) = *(TxBufferPtr);


                /* Jump to next byte of data */
                LocalBufferPtr++;
                TxBufferPtr++;
            }


            /* Leave Critical Section */
            SchM_Exit_CanIf_TxBufAccessNoNest();

            /* Copy the length */
            PduInfo.length = PduLocalBuffer[0];

            /* Copy the data pointer */
            PduInfo.sdu = &(PduLocalBuffer[1]);

            /* Copy the CanIfTxPduId */
            PduInfo.swPduHandle = TxPduConfig_pcs->CanTxPduId;

            /* Copy the CanId */
            /* FC_VariationPoint_START */
            #if (CANIF_CALIBRATION == STD_ON)
            PduInfo.id = (Can_IdType)((TxPduConfig_pcs->getCanId()));
            #else
            /* FC_VariationPoint_END */
            PduInfo.id = (Can_IdType)(TxPduConfig_pcs->CanId);
            /* FC_VariationPoint_START */
            #endif
            /* FC_VariationPoint_END */

            /* FC_CODE_START */
           // /* Code required to set the MSB bits of extended CAN ID */
            //if(TxPduConfig_pcs->CanIdType == CANIF_XTD)
            //{
            //    PduInfo.id = PduInfo.id | 0x80000000;
            //}
            /* FC_CODE_END */

            /* Transmit the data */
            TxReq = TRUE;
        }

        else
        {
            /*No pending messages left*/
        }

    }/* End of if(TxPduConfig_Temp->StartIdx != CANIF_MAX_PDU_INDEX) */

    /* Exit Critical Section */
    SchM_Exit_CanIf_TxMuxing();

    /*If its allowed to call Can_Write()...*/
    if(TRUE == TxReq)
    {
        /*Call Can_Write()*/
        Status = Can_Write(TxPduConfig_pcs->HthRefId, &PduInfo);

        /* Reset flag only if CAN_OK was returned else it shall remain as TRUE.*/
        if(Status == CAN_OK)
        {
            /*Enter Critical Section */
            SchM_Enter_CanIf_TxBufAccessNoNest();

            /* Reset the Tx-buffer allocation status as free */
            *(TxBuffAllocPtr_Temp +PduIdx) = FALSE;

            /* Leave Critical Section */
            SchM_Exit_CanIf_TxBufAccessNoNest();
        }
    }
    #endif

    #if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)

    /* Enter Critical Section */
    SchM_Enter_CanIf_TxRxNotifNoNest();

    /* Update the notification status */
    *(TxNotifPtr_Temp + CanTxPduId) = CANIF_TX_RX_NOTIFICATION;

    /* Leave Critical Section */
    SchM_Exit_CanIf_TxRxNotifNoNest();
    #endif

    /* Indicate application about confirmation of data transmission */
    switch(TxPduConfig_Temp->TxUser)
    {
        #if (CANIF_PDUR_ENABLED != STD_OFF)
        case PDUR:
            /* Callback function to indicate the transmit confirmation to CANIF */
        PduR_CanIfTxConfirmation(TxPduConfig_Temp->TargetTxPduId);
        break;
        #endif

        #if (CANIF_CANNM_ENABLED != STD_OFF)
        case CANNM:
            /* notify confirmation of a tranmsitted NM message over CAN */
        CanNm_TxConfirmation(TxPduConfig_Temp->TargetTxPduId);
        break;
        #endif

        #if (CANIF_CANTP_ENABLED != STD_OFF)
        case CANTP:
            /* notify confirmation of a tranmsitted CANTP message over CAN */
        CanTp_TxConfirmation(TxPduConfig_Temp->TargetTxPduId);
        break;
        #endif

        #if (CANIF_XCP_ENABLED != STD_OFF)
        case XCP:
            /* notify confirmation of a tranmsitted XCP message over CAN */
        Xcp_CanIfTxConfirmation(TxPduConfig_Temp->TargetTxPduId);
        break;
        #endif

        #if (CANIF_J1939TP_ENABLED != STD_OFF)
        case J1939TP:
           /* notify confirmation of a tranmsitted J1939TP message over CAN */
        J1939Tp_TxConfirmation(TxPduConfig_Temp->TargetTxPduId);
        break;
        #endif

        #if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
        case CDD:
        case USER:
        if((TxCbkPtr_Temp != NULL_PTR) && (NULL_PTR != (TxCbkPtr_Temp +(TxPduConfig_Temp->CbkIdx))->UserTxConfirmation))
        {
            /* notify confirmation of a tranmsitted CDD/USER message over CAN */
            (TxCbkPtr_Temp +(TxPduConfig_Temp->CbkIdx))->UserTxConfirmation(TxPduConfig_Temp->TargetTxPduId);
        }
        break;
        #endif

        default:
        break;
    }

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
} /* End of CanIf_TxConfirmation() */
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00893279;CSCRM00835761;CSCRM00878627;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.16.0.0; 1     13.01.2015 BSH4KOR
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00752788	[ComStd][CanIf] provide XCP direct HW write access
*   CSCRM00752781	[ComStd][CanIf 4.0] - PDU for XCP shall have no DLC check --> 
*   Validator
*   CSCRM00763480	[ComStd][CanIf] Update doors specifications for Aspice 
*   compliant
*   CSCRM00762010	[ComStd][CanIf]: "null evaluation" error for optional enum 
*   values in AEEE-Pro tool
*   CSCRM00723839	[ComStd][CanIf] change DEM errors to DET according to AR4.0.3
*   CSCRM00752772	[CanStack] <UL>_CanIfRxIndication PduInfoType->SduDataPtr 
*   shall be aligned to 4 byte
*   CSCRM00763684	[ComStd][CanIf] Direct Hardware Access for a faster XCP 
*   Transmit
*   CSCRM00766092	[CanIf 4.0]Stack overflow of BCT happens during code 
*   generation when the CanId range exceeds the value of 1052
*   CSCRM00763718	[CanIf & Xcp] CanIf_Xcp_Aspects.ext file shall be updated.
*   CSCRM00759939	[CUBAS_CanIf]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00637819	[ComStd][CanIf] validation error missing for CanIds
*   CSCRM00759288	[ComStd][CanIf]: Data output declaration in BAMF
*   CSCRM00769009	[Comstack/CanIf] BASIC CAN-FD reception doesn't work
*   CSCRM00752755	[ComStd][CanIf] INPUT_VALIDATION fails for not generated Id's
*   CSCRM00766065	[CanIf 4.0] rba_ArxmlGen_validate throws error when 
*   calibration is supported
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
* 
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00752788	[ComStd][CanIf] provide XCP direct HW write access
*   CSCRM00752781	[ComStd][CanIf 4.0] - PDU for XCP shall have no DLC check --> 
*   Validator
*   CSCRM00763480	[ComStd][CanIf] Update doors specifications for Aspice 
*   compliant
*   CSCRM00762010	[ComStd][CanIf]: "null evaluation" error for optional enum 
*   values in AEEE-Pro tool
*   CSCRM00723839	[ComStd][CanIf] change DEM errors to DET according to AR4.0.3
*   CSCRM00752772	[CanStack] <UL>_CanIfRxIndication PduInfoType->SduDataPtr 
*   shall be aligned to 4 byte
*   CSCRM00763684	[ComStd][CanIf] Direct Hardware Access for a faster XCP 
*   Transmit
*   CSCRM00766092	[CanIf 4.0]Stack overflow of BCT happens during code 
*   generation when the CanId range exceeds the value of 1052
*   CSCRM00763718	[CanIf & Xcp] CanIf_Xcp_Aspects.ext file shall be updated.
*   CSCRM00759939	[CUBAS_CanIf]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00637819	[ComStd][CanIf] validation error missing for CanIds
*   CSCRM00759288	[ComStd][CanIf]: Data output declaration in BAMF
*   CSCRM00769009	[Comstack/CanIf] BASIC CAN-FD reception doesn't work
*   CSCRM00752755	[ComStd][CanIf] INPUT_VALIDATION fails for not generated Id's
*   CSCRM00766065	[CanIf 4.0] rba_ArxmlGen_validate throws error when 
*   calibration is supported
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
* 
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00723242	[ComStd][CanIf] CAN-FD support 64 Bytes
*   CSCRM00717205	[ComStd][CanIf][CanSm]Remove valid warnings which were 
*   identified in MISRA QAC.
*   CSCRM00712606	[ComStd][Can] Activation of INPUT_VALIDATION1 in the AR4.0 
*   COMP specific BAMF
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00670223	[ComStd][CanIf][AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration ans measurement data in A2L
*   CSCRM00669664	[CUBAS][CanIf] CDG-SMT identification in BAMF
*   CSCRM00671602	[CanIf AR40]Updating J1939Tp_CanIf_Aspects.ext file
*   CSCRM00686084	[ComStd][CanIf]Ignore the CanFD bit in CanIf
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 2     01.01.2014 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00611680	[CanIf][AR40]Change MemMap tags from __SPRAM to __DEFAULT
*   CSCRM00601711	[CanIf] Multi-Core Support
*   CSCRM00588419	[CanIf4.0] Defect correction [Can] pending Rx indication will 
*   be processed by next Can Rx interrupt
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00610596	[CanIf AR40]Add J1939Tp in the IF case of 
*   CanIf_CfgC_TxPduCfg.xpt
*   CSCRM00599582	[CanIf]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00605299	[CanIf AR40]To fix code generation issues in CanIf
*   CSCRM00608086	[ComStd]CanIf: Service for CanIfTxPduTargetPduId -> 
*   CanIfTxPduId conversion - Improvement
* 
* AR40.10.0.0; 1     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00611680	[CanIf][AR40]Change MemMap tags from __SPRAM to __DEFAULT
*   CSCRM00601711	[CanIf] Multi-Core Support
*   CSCRM00588419	[CanIf4.0] Defect correction [Can] pending Rx indication will 
*   be processed by next Can Rx interrupt
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00610596	[CanIf AR40]Add J1939Tp in the IF case of 
*   CanIf_CfgC_TxPduCfg.xpt
*   CSCRM00599582	[CanIf]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00605299	[CanIf AR40]To fix code generation issues in CanIf
*   CSCRM00608086	[ComStd]CanIf: Service for CanIfTxPduTargetPduId -> 
*   CanIfTxPduId conversion - Improvement
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00581166	[CanIf AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582101	[CanIf AR40]Correction in CanIf header file structure.
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* $
*********************************************************************************************************
</BASDKey>*/
