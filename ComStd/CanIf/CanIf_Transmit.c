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
* $Name______:CanIf_Transmit$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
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

/************************************************************************************************************/
/* Function name    : CanIf_Transmit                                                                        */
/* Syntax           : FUNC(Std_ReturnType, CANIF_CODE) CanIf_Transmit(
                                                                        VAR(PduIdType,AUTOMATIC) CanTxPduId,
                                                                        P2CONST(PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr
                                                                      )   */
/* Description      : This service initiates a request for transmission of the CAN L-PDU specified by the
                      CanTxPduId and CAN related data in the L-PDU structure.                               */
/* Parameter        : CanTxPduId, PduInfoPtr                                                                */
/* Return value     : E_OK / E_NOT_OK                                                                       */
/************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_Transmit(
                                                    VAR(PduIdType,AUTOMATIC) CanTxPduId,
                                                    P2CONST(PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr
                                               )
{
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, CANIF_CFG_CONST) TxPduConfig_Temp;

    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_Temp;


    VAR(Can_PduType,AUTOMATIC) PduInfo_Write;
    VAR(Can_ReturnType,AUTOMATIC) CanStatus;
    VAR(Std_ReturnType, AUTOMATIC ) Status;

    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;
    #endif

    /*To store the controller state (Device mode)*/
    VAR (CanIf_ControllerModeType, AUTOMATIC) DeviceMode_Temp;

    /*To store the controller state (Channel mode)*/
    VAR (CanIf_PduGetModeType, AUTOMATIC) ChannelMode_Temp;

    /*Flag to decide whether the call for Can_Write()*/
    VAR(boolean, AUTOMATIC ) TxReq = FALSE;
 /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */
               /* FC_CODE_START */
        //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
             /* FC_CODE_END */
    P2VAR(uint32,AUTOMATIC,AUTOMATIC) DynIdPtr_Temp;
    #endif

    #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    P2VAR (boolean, AUTOMATIC,AUTOMATIC) PNCtrl_Flag_Ptr_Temp;

    /*To store the local copy of PN-Pdu flag status*/
    VAR (boolean, AUTOMATIC) PNCtrlFlagStatus_Temp;
    #endif

 /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /*Temp variable to hold the status of CanIf_TxBufferAllocated[]*/
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) TxBuffAllocPtr_Temp;

    /*Temp variable to hold the status of CanIf_HTHBusyStatusFlag_a_b[]*/
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) HTHStatusPtr_Temp;

    /*Temp variable to hold the HTH status*/
    VAR(boolean, AUTOMATIC ) HTHBusyStatus_Temp = FALSE;

    /*Temp variable to hold the TxBuffer status*/
    VAR(boolean, AUTOMATIC ) TxBuffAllocStatus_Temp =FALSE;
    #endif

#if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
    P2CONST(CanIf_TxCbk_Prototype, AUTOMATIC, AUTOMATIC) TxCbkPtr_Temp;
    #endif

    /*Initialise the return value*/
    Status = E_NOT_OK;
    CanStatus = CAN_NOT_OK;


    #if(CANIF_VARIANT_INFO == 1)
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_TotalTxPduId = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;
    #endif
    TxPduConfig_Temp = CanIf_TxPduConfig_0;
    ControllerState_Temp = CanIf_ControllerState_0;
     /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */
     /* FC_CODE_START */
    //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
     /* FC_CODE_END */
    DynIdPtr_Temp = CanIf_Dynamic_CanTxPdu_CanId_0;
    #endif
    #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    PNCtrl_Flag_Ptr_Temp = CanIf_PNTxPdu_CntrlFlg_a_0;
    #endif
 /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxBuffAllocPtr_Temp = CanIf_TxBufferAllocated_0;

    HTHStatusPtr_Temp = CanIf_HTHBusyStatusFlag_a_b_0;
    #endif

#if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
    TxCbkPtr_Temp = CanIf_TxCbk_0;
    #endif

    #else
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    CanIf_TotalTxPduId = (CanIf_ConfigSetPtr->NumCanTxPduId) + (CanIf_ConfigSetPtr->NumDynamicCanTxPduId);
    #endif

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
            return (Status);
        }
    }
    else
    {
        /*Else return E_NOT_OK*/
        return (Status);
    }
    TxPduConfig_Temp = CanIf_ConfigSetPtr->TxPduConfig;
    ControllerState_Temp = CanIf_ConfigSetPtr->CtrlStatePtr;
 /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */
               /* FC_CODE_START */
        //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
             /* FC_CODE_END */
    DynIdPtr_Temp = CanIf_ConfigSetPtr->DynTxIdPtr;
    #endif
    #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
    PNCtrl_Flag_Ptr_Temp = CanIf_ConfigSetPtr->PNCtrlsStatusPtr;
    #endif
 /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxBuffAllocPtr_Temp = CanIf_ConfigSetPtr->TxBufferAllocPtr;
    HTHStatusPtr_Temp = CanIf_ConfigSetPtr->HTHStatusFlagPtr;
    #endif

#if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
    TxCbkPtr_Temp = CanIf_ConfigSetPtr->TxUSER_CDDCbkPtr;
    #endif

    #endif

    /* If CAN Interface is uninitialized, report to DET and return E_NOT_OK */
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_TRANSMIT_SID, CANIF_E_UNINIT)

   /* If CanTxPduId is invalid, report to DET and return E_NOT_OK */
    CANIF_DET_REPORT_ERROR_NOK((CanTxPduId >= CanIf_TotalTxPduId), CANIF_TRANSMIT_SID, CANIF_E_INVALID_TXPDUID)

    /* If PduInfoPtr is null, report to DET and return E_NOT_OK */
    CANIF_DET_REPORT_ERROR_NOK((NULL_PTR == PduInfoPtr), CANIF_TRANSMIT_SID,CANIF_E_PARAM_POINTER)


    /* Find the controller to which CanTxPduId belongs to and check for the controller Mode Type
     * Get the pointer from base address*/


    /*Enter critical section*/
    SchM_Enter_CanIf_ControllerState();

#if(CANIF_VARIANT_INFO == 1)
    TxPduConfig_Temp = (CanIf_TxPduConfig_0 + CanTxPduId);
    ControllerState_Temp = CanIf_ControllerState_0 + (TxPduConfig_Temp->ControllerRefId);
#else
    TxPduConfig_Temp = ((CanIf_ConfigSetPtr->TxPduConfig) + CanTxPduId);
    ControllerState_Temp = (CanIf_ConfigSetPtr->CtrlStatePtr) + (TxPduConfig_Temp->ControllerRefId);
#endif

    /*Make a local copy of Device Mode and Channel mode*/
    DeviceMode_Temp = ControllerState_Temp->DeviceMode;
    ChannelMode_Temp = ControllerState_Temp->ChannelMode;

    /*Exit critical section*/
    SchM_Exit_CanIf_ControllerState();

    /* Check the Controller mode and the Channel mode */
    if((CANIF_CS_STARTED == DeviceMode_Temp)   &&
        (((ChannelMode_Temp == CANIF_GET_ONLINE)
        || (ChannelMode_Temp == CANIF_GET_TX_ONLINE))
        /* FC_VariationPoint_START */
        #if (CANIF_USER_TP_TX_OFFLINE_MODE != STD_OFF)
        || (((ChannelMode_Temp == CANIF_GET_TX_TP_ONLINE) && (TxPduConfig_Temp->TxUser == CANTP)) ||
        ((ChannelMode_Temp == CANIF_GET_TX_USER_TP_ONLINE) &&
            ((TxPduConfig_Temp->TxUser == USER) || (TxPduConfig_Temp->TxUser == CANTP))))
        #endif
            /* FC_VariationPoint_END */
        ))
    {
        #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
        /*Enter critical section*/
        SchM_Enter_CanIf_PNPduStatusNoNest();

        /*Make a local copy of *(PNCtrl_Flag_Ptr_Temp +(TxPduConfig_Temp->ControllerRefId)*/
        PNCtrlFlagStatus_Temp = *(PNCtrl_Flag_Ptr_Temp +(TxPduConfig_Temp->ControllerRefId));

        /*Exit critical section*/
        SchM_Exit_CanIf_PNPduStatusNoNest();
        #endif

        /* FC_DeviationPoint_START */
        #if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */
               /* FC_CODE_START */
        //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
             /* FC_CODE_END */
        /* Check if the CanTxPduId is configured as Dynamic */
        if((TxPduConfig_Temp->CanTxPduIdType != CANIF_STATIC) && (DynIdPtr_Temp != NULL_PTR))
        {
            /* Enter Critical Section */
            SchM_Enter_CanIf_DynIdNoNest();

            /* Copy the CanId from the array */
            PduInfo_Write.id = (Can_IdType)*(DynIdPtr_Temp + (TxPduConfig_Temp->CanTxPduIdType));

            /* Leave Critical Section */
            SchM_Exit_CanIf_DynIdNoNest();
        }
        else
        #endif
        {
            /* Get the CAN ID from Can Tx pdu info to outgoing CAN Message structure */
            /* FC_VariationPoint_START */
            #if (CANIF_CALIBRATION == STD_ON)
            PduInfo_Write.id = (Can_IdType)((TxPduConfig_Temp->getCanId()));
            #else
             /* FC_VariationPoint_END */
            PduInfo_Write.id = (Can_IdType)((TxPduConfig_Temp->CanId));
              /* FC_VariationPoint_START */
            #endif
             /* FC_VariationPoint_END */
        }

        /* FC_CODE_START */
       // /* Code required to set the MSB bits of extended CAN ID */
        //if(TxPduConfig_Temp->CanIdType == CANIF_XTD)
        //{
        //    PduInfo_Write.id = PduInfo_Write.id | 0x80000000;
        //}
        /* FC_CODE_END */


        /*Get the sdu length*/
        /* FC_VariationPoint_START */
            #if (CANIF_CALIBRATION == STD_ON)
            if(TxPduConfig_Temp->isComULforPDUR == TRUE)
            {
               PduInfo_Write.length = TxPduConfig_Temp->getDlc();
            }
            else
            {
               PduInfo_Write.length = (uint8)PduInfoPtr->SduLength;
            }

            #else
            /* FC_VariationPoint_END */
            /* Get the sdu length */

            PduInfo_Write.length = (uint8)PduInfoPtr->SduLength;
            /* FC_VariationPoint_START */
            #endif
            /* FC_VariationPoint_END*/

        PduInfo_Write.sdu = PduInfoPtr->SduDataPtr;
        PduInfo_Write.swPduHandle = TxPduConfig_Temp->CanTxPduId;

        #if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
        /*If CanIf_PNTxPdu_CntrlFlg_a_0[] for the controller is TRUE, then before calling Can_Write(), also check if the requested Tx-Pdu is a PN-pdu*/
        if(PNCtrlFlagStatus_Temp == TRUE)
        {
            /*Check if the tx-Pdu is a PN-Pdu*/
            if((TxPduConfig_Temp->PnSupport) != TRUE)
            {
                /*Return E_NOT_OK if PN-Pdu was suposed to be transmitted but the given Pdu is not a PN-Pdu*/
                return E_NOT_OK;
            }
        }
        /*If PN-Pdu is not required to be transmitted, then proceed normally*/
        #endif

        /*If TX-multiplexing is enabled*/
        /* FC_DeviationPoint_START */
        #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
            /* FC_DeviationPoint_END */
                /* FC_CODE_START */
        //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
          /*  FC_CODE_END */

        /* Enter Critical Section */
        SchM_Enter_CanIf_TxMuxing();

        /*If the given Pdu belongs to BASIC CAN HTH*/
        if((CANIF_MAX_BUFFER_OFFSET != TxPduConfig_Temp->TxBufferOffset) && (NULL_PTR != TxBuffAllocPtr_Temp) && (NULL_PTR != HTHStatusPtr_Temp))
        {
            /* Get the BUSY status of the required HTH
             * TRUE = Busy / Occupied
             * FALSE = Free*/
            HTHBusyStatus_Temp = HTHStatusPtr_Temp[TxPduConfig_Temp->HTHStatusFlagIdx];

            /*Enter Critical Section */
            SchM_Enter_CanIf_TxBufAccessNoNest();

            /* Get the TxBuffer status for the given Pdu*/
            TxBuffAllocStatus_Temp = TxBuffAllocPtr_Temp[CanTxPduId];

            /* Leave Critical Section */
            SchM_Exit_CanIf_TxBufAccessNoNest();

            if((FALSE == HTHBusyStatus_Temp)  && (FALSE == TxBuffAllocStatus_Temp))
            /*Call Can_Write() since the required HTH is free*/
            {
                /*Update the HTH status to indicate it is BUSY now*/
                HTHStatusPtr_Temp[TxPduConfig_Temp->HTHStatusFlagIdx] = TRUE;

                /*Call to Can_Write()*/
                TxReq = TRUE;

            }

            else if((FALSE == HTHBusyStatus_Temp) && (TRUE == TxBuffAllocStatus_Temp))
            {
                /*This is a weird state! since the HTH is available, but the message is not yet transmitted.
                This condition does not occur in CanIf_Transmit() but is kept here for safety.

                Clear the Tx-buffer for safety*/
                TxBuffAllocPtr_Temp[CanTxPduId] = FALSE;

            }

            else if(TRUE == HTHBusyStatus_Temp)
            /*Don't call the Can_Write() since the HTH is busy. Irrespective of the Tx-Buffer flag status, copy the newer data into the Txbuffer*/
            {
                /* FC_VariationPoint_START */
                /* If Passed length is greater then configured length then , report to DET and return E_NOT_OK */
                #if (CANIF_CALIBRATION == STD_ON)
                CANIF_DET_REPORT_ERROR_NOK(((uint8)PduInfoPtr->SduLength > TxPduConfig_Temp->getDlc()), CANIF_TRANSMIT_SID,CANIF_TX_DLC_ERROR)
                #else
                /* FC_VariationPoint_END */
                CANIF_DET_REPORT_ERROR_NOK(((uint8)PduInfoPtr->SduLength > TxPduConfig_Temp->Dlc), CANIF_TRANSMIT_SID,CANIF_TX_DLC_ERROR)
                /* FC_VariationPoint_START */
                #endif
                 /* FC_VariationPoint_END */
                /* Copy the data into the Tx buffer */
                CanIf_WriteTxBuffer(CanTxPduId, PduInfoPtr);
                Status = E_OK;
            }

            else
            {
                /* Dummy else to avoid MISRA violation MISRA-C:2004 Rule 14.10 */
                ;
            }

        }
        /*If the given Pdu belongs to FULL CAN HTH*/
        else
        {
            /*Call Can_Write() always*/
            TxReq = TRUE;
        }

        /* Exit Critical Section */
        SchM_Exit_CanIf_TxMuxing();

        /*If TX-multiplexing is NOT enabled*/
        #else
        /*Call to Can_Write()*/
        TxReq = TRUE;
        #endif

        /*If its allowed to call Can_Write()...*/
        if(TRUE == TxReq)
        {
            /*Call Can_Write()*/
            CanStatus = Can_Write(TxPduConfig_Temp->HthRefId, &PduInfo_Write);

            /* If transmission request accepted successful */
            if(CAN_OK == CanStatus)
            {
                /*Return E_OK*/
                Status = E_OK;

         /* FC_DeviationPoint_START */
                #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */
        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */

                if (NULL_PTR != TxBuffAllocPtr_Temp)
                {
                /*Enter Critical Section */
                SchM_Enter_CanIf_TxBufAccessNoNest();

                /*Clear the Tx-buffer flag*/
                TxBuffAllocPtr_Temp[CanTxPduId] = FALSE;

                /*Exit Critical Section */
                SchM_Exit_CanIf_TxBufAccessNoNest();
                }
                #endif
            }

            /* CAN_NOT_OK or CAN_BUSY will not be returned since the HTH was free.
             * If CAN_NOT_OK or CAN_BUSY i.e Transmission failure then E_NOT_OK is returned. This condition is reached
               in case of an abnormal behaviour (Eg: Busoff) */

        }//end of if(TRUE == TxReq)

    }/*end of "Check the Controller mode and the Channel mode" */

    /*Check if the Pdu mode is OFFLINE-ACTIVE*/
    else if((CANIF_CS_STARTED == DeviceMode_Temp)&&
            ((ChannelMode_Temp == CANIF_GET_OFFLINE_ACTIVE)||(ChannelMode_Temp == CANIF_GET_OFFLINE_ACTIVE_RX_ONLINE)))
    {
        /* Simulate Tx-confirmation for the UL */
        switch(TxPduConfig_Temp->TxUser)
        {
            #if (CANIF_PDUR_ENABLED != STD_OFF)
            case PDUR:
            /* Notify Tx-Confirmation to PDUR */
            PduR_CanIfTxConfirmation(TxPduConfig_Temp->TargetTxPduId);
            break;
            #endif

            #if (CANIF_CANNM_ENABLED != STD_OFF)
            case CANNM:
            /* Notify Tx-Confirmation to CANNM */
            CanNm_TxConfirmation(TxPduConfig_Temp->TargetTxPduId);
            break;
            #endif

            #if (CANIF_CANTP_ENABLED != STD_OFF)
            case CANTP:
            /* Notify Tx-Confirmation to CANTP */
            CanTp_TxConfirmation(TxPduConfig_Temp->TargetTxPduId);
            break;
            #endif

            #if (CANIF_XCP_ENABLED != STD_OFF)
            case XCP:
            /* Notify Tx-Confirmation to XCP */
            Xcp_CanIfTxConfirmation(TxPduConfig_Temp->TargetTxPduId);
            break;
            #endif

            #if (CANIF_J1939TP_ENABLED != STD_OFF)
            case J1939TP:
            /* Notify Tx-Confirmation to J1939TP */
            J1939Tp_TxConfirmation(TxPduConfig_Temp->TargetTxPduId);
            break;
            #endif

            #if (CANIF_USER_CDD_TX_ENABLED != STD_OFF)
            case CDD:
            case USER:
            if((TxCbkPtr_Temp != NULL_PTR) && (NULL_PTR != (TxCbkPtr_Temp +(TxPduConfig_Temp->CbkIdx))->UserTxConfirmation))
            {
                /* Notify Tx-Confirmation to CDD/USER */
                (TxCbkPtr_Temp +(TxPduConfig_Temp->CbkIdx))->UserTxConfirmation(TxPduConfig_Temp->TargetTxPduId);
            }
            break;
            #endif

            default:
            break;
        }

        /*Return E_OK*/
        Status = E_OK;

    }/*end of check for OFFLINE-ACTIVE mode*/

    else
    {
        /* If Pdu mode is OFFLINE, report to DET and return E_NOT_OK */
        CANIF_DET_REPORT_ERROR_NOK(TRUE, CANIF_TRANSMIT_SID, CANIF_E_CTRL_STOPPED);

    }

    return(Status);

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
} /* End of CanIf_Transmit() */

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"



/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     10.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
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
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788996	[ComStd][CanIf] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00778731	[CanIf] Add validation check for PduLength
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00763718	[CanIf & Xcp] CanIf_Xcp_Aspects.ext file shall be updated.
*   CSCRM00762010	[ComStd][CanIf]: "null evaluation" error for optional enum 
*   values in AEEE-Pro tool
*   CSCRM00723839	[ComStd][CanIf] change DEM errors to DET according to AR4.0.3
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00759288	[ComStd][CanIf]: Data output declaration in BAMF
*   CSCRM00752755	[ComStd][CanIf] INPUT_VALIDATION fails for not generated Id's
*   CSCRM00752781	[ComStd][CanIf 4.0] - PDU for XCP shall have no DLC check --> 
*   Validator
*   CSCRM00766092	[CanIf 4.0]Stack overflow of BCT happens during code 
*   generation when the CanId range exceeds the value of 1052
*   CSCRM00637819	[ComStd][CanIf] validation error missing for CanIds
*   CSCRM00763480	[ComStd][CanIf] Update doors specifications for Aspice 
*   compliant
*   CSCRM00766065	[CanIf 4.0] rba_ArxmlGen_validate throws error when 
*   calibration is supported
* 
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00723242	[ComStd][CanIf] CAN-FD support 64 Bytes
*   CSCRM00717205	[ComStd][CanIf][CanSm]Remove valid warnings which were 
*   identified in MISRA QAC.
*   CSCRM00712606	[ComStd][Can] Activation of INPUT_VALIDATION1 in the AR4.0 
*   COMP specific BAMF
* 
* AR40.14.2.0; 0     15.09.2014 BSH4KOR
*   CSCRM00708026	[CanIf]: CanIf_Transmit should return E_OK if 
*   CANIF_TX_BUFFERING equals true and a 2nd transmit is requested for the same 
*   L-PDU
*   CSCRM00706008	[CUBAS_CAN]CANIF Provide delievery note in ARML format as 
*   described in CDG documentation process
* 
* AR40.14.0.0; 1     15.07.2014 KHS4KOR
*   CSCRM00670223	[ComStd][CanIf][AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration ans measurement data in A2L
*   CSCRM00669664	[CUBAS][CanIf] CDG-SMT identification in BAMF
*   CSCRM00671602	[CanIf AR40]Updating J1939Tp_CanIf_Aspects.ext file
*   CSCRM00686084	[ComStd][CanIf]Ignore the CanFD bit in CanIf
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00641074	[ComStd 4.0]: Seperation of ComStd Configuration files for Xcp
*    testing purpose.
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00676217	[ComStd 4.0]: Integrate & Provide sources of all the tasks for
*    ComStd modules for AR40.12.0.0 Release.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* $
*********************************************************************************************************
</BASDKey>*/
