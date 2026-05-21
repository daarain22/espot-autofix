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
* $Name______:CanIf_RxIndication$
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


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

/*******************************************************************************************************************
*/
/* Function name    :
CanIf_RxIndication                                                                            */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_RxIndication(
                                                                VAR(uint8, AUTOMATIC) Hrh,
                                                                VAR(Can_IdType, AUTOMATIC) CanId,
                                                                VAR(uint8, AUTOMATIC) CanDlc,
                                                                P2CONST (uint8, AUTOMATIC, CANIF_APPL_DATA)
CanSduPtr

)                                                   */
/* Description      : This service is called by the CAN driver after a CAN L-PDU has been received. Within this
                      service, the CAN Interface translates the CanId into the configured target PDU ID and routes
                      this indication to the configured upper layer target
service(s).                              */
/* Parameter        : Hrh, CanId, CanDlc,
CanSduPtr                                                                 */
/* Return value     :
None                                                                                          */
/*******************************************************************************************************************
*/

/* FC_VariationPoint_START */
#if(CANIF_FD_SUPPORT == STD_OFF)
/* CanSduDataBuffer[(length+3)/4] */
/* CanSduDataBuffer[(8+3)/4] */
VAR(uint32,AUTOMATIC) CanSduDataBuffer[2];
#else
/* CanSduDataBuffer[(64+3)/4] */
VAR(uint32,AUTOMATIC) CanSduDataBuffer[16];
#endif
/* FC_VariationPoint_END */

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_RxIndication(
                                            VAR(Can_HwHandleType, AUTOMATIC) Hrh,
                                            VAR(Can_IdType, AUTOMATIC) CanId,
                                            VAR(uint8, AUTOMATIC) CanDlc,
                                            P2CONST (uint8, AUTOMATIC, CANIF_APPL_DATA) CanSduPtr
                                         )
{
    /* Pointer to Rx Pdu configuration */
    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CFG_CONST) RxPduCfg_pcs;

    /* Pointer to HRH configuration */
    P2CONST(CanIf_HrhConfigType, AUTOMATIC, CANIF_CFG_CONST) HrhCfg_pcs;

    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    VAR(uint16,AUTOMATIC) Num_Hrh_Handles_Temp;
    #endif

    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_ps;

    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    P2VAR(CanIf_NotifStatusType, AUTOMATIC, AUTOMATIC) TxConfStatus_Temp;
    #endif

    #if(CANIF_CANNM_TXID_FILTER != STD_OFF)
    P2CONST(CanIf_CanIdType, AUTOMATIC, AUTOMATIC) CanNmTxIdPtr_Temp;
    #endif

    #if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
    P2VAR(CanIf_NotifStatusType,AUTOMATIC, AUTOMATIC) RxNotifPtr_Temp;
    #endif

    #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    P2VAR(uint8,AUTOMATIC, AUTOMATIC) NewRxMsgPtr_Temp;
    #endif

    #if (CANIF_CDD_RX_ENABLED != STD_OFF)
    P2CONST(CanIf_CddRxCbk_Prototype,AUTOMATIC, AUTOMATIC) CddRxCbkPtr_Temp;
    #endif

    #if (CANIF_READBUFFERID != STD_OFF)
    P2CONST(CanIf_J1939RxCbk_Prototype,AUTOMATIC, AUTOMATIC) J1939RxCbkPtr_Temp;
    #endif

    #if (CANIF_USER_RX_ENABLED != STD_OFF)
    P2CONST(CanIf_RxCbk_Prototype,AUTOMATIC, AUTOMATIC) RxCbkPtr_Temp;
    #endif


    /* To store the status of the DLC Check */

    /* To store the status of function execution */
    VAR(boolean, AUTOMATIC) StopExe;

    /* To store the Rx L-PDU Id after search */
    VAR(PduIdType, AUTOMATIC) PduId;

    /* FC_VariationPoint_START */
    Can_IdType CanFDMask = 0;
    /* FC_VariationPoint_END */

    VAR(PduLengthType,AUTOMATIC) i = 0;

    /* FC_VariationPoint_START */
    P2VAR(uint8, AUTOMATIC, CANIF_APPL_DATA) CanSduDataBuffer_Ptr = 0;
    /* FC_VariationPoint_END */



    /* Variables used for Binary search */
    #if (CANIF_BASIC_CAN_SUPPORT_LIST != STD_OFF)
    VAR(uint32, AUTOMATIC) LowVal;
    VAR(uint32, AUTOMATIC) HighVal;
    VAR(uint32, AUTOMATIC) MidVal;

    /* Pointer to Rx Pdu configuration supporting list of CanIds */
    P2CONST(CanIf_CanIdListConfigType, AUTOMATIC, AUTOMATIC) CanIdListCfg_pcs;

    #endif

    /* To store the status of search algorithm */
    VAR(boolean, AUTOMATIC) IdFound;

    #if (CANIF_RXPDU_CANID_RANGE != STD_OFF)

    /* Lower Limit of PDU ID*/
    VAR(uint32, AUTOMATIC) LowerLimit;

    /* Upper Limit of PDU ID*/
    VAR(uint32, AUTOMATIC) UpperLimit;

    P2CONST(CanIf_RxPduCanIdRangeConfigType, AUTOMATIC, AUTOMATIC) CanIdRangeCfg_pcs;

    #endif

    /* Variables to hold the contents for Upl(CanTp, CanNm or PduR) */
    #if ((CANIF_CANTP_ENABLED != STD_OFF) || (CANIF_CANNM_ENABLED != STD_OFF) || (CANIF_PDUR_ENABLED != STD_OFF) || (CANIF_CDD_RX_ENABLED != STD_OFF) || (CANIF_XCP_ENABLED != STD_OFF)|| (CANIF_J1939TP_ENABLED != STD_OFF))
    VAR(PduInfoType, AUTOMATIC) UplRxPduPtr;
    VAR(PduIdType, AUTOMATIC) UplRxPduId;
    #endif

    /* Variable to hold the Pdu structure for USER */
    #if (CANIF_USER_RX_ENABLED != STD_OFF)
    VAR(CanIf_PduInfoType, CANIF_VAR) UserRxPduInfo;
    #endif

    /*To store the controller state (Device mode)*/
    VAR (CanIf_ControllerModeType, AUTOMATIC) DeviceMode_Temp;

    /*To store the controller state (Channel mode)*/
    VAR (CanIf_PduGetModeType, AUTOMATIC) ChannelMode_Temp;

    #if ((CANIF_DLC_CHECK == STD_OFF) && (CANIF_DEV_ERROR_DETECT == STD_OFF))
    (void)CanDlc;
    #endif

    #if((CANIF_DEV_ERROR_DETECT == STD_OFF)&&(CANIF_BASIC_CAN_SUPPORT == STD_OFF)&&(CANIF_CANNM_TXID_FILTER == STD_OFF))
    (void)CanId;
    /* #else */
    /* Remove the FD bit passed from the below layer */
    /*  CanId = CanId & CANIF_FDBIT_MASK; */
    /* FC_VariationPoint_END */
    #endif


#if(CANIF_VARIANT_INFO == 1)
    RxPduCfg_pcs = CanIf_RxPduConfig_0;
    HrhCfg_pcs = CanIf_HrhConfig_0;
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    Num_Hrh_Handles_Temp = CANIF_NUM_HRH_HANDLES_0;
    #endif
    ControllerState_ps = CanIf_ControllerState_0;
#if (CANIF_BASIC_CAN_SUPPORT_LIST != STD_OFF)
    CanIdListCfg_pcs = CanIf_CanIdListConfig_0;
    #endif
#if (CANIF_RXPDU_CANID_RANGE != STD_OFF)
    CanIdRangeCfg_pcs = CanIf_RxPduCanIdRangeConfig_0;
    #endif
#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfStatus_Temp = CanIf_TxConf_State;
    #endif
#if(CANIF_CANNM_TXID_FILTER != STD_OFF)
    CanNmTxIdPtr_Temp = CanIf_CanNmTxId_0;
    #endif
#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
    RxNotifPtr_Temp = CanIf_RxNotification_0;
    #endif
#if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    NewRxMsgPtr_Temp = CanIf_NewMsg_Rx;
    #endif
#if (CANIF_CDD_RX_ENABLED != STD_OFF)
    CddRxCbkPtr_Temp = CanIf_CddRxCbk_0;
    #endif
#if (CANIF_READBUFFERID != STD_OFF)
    J1939RxCbkPtr_Temp = &CanIf_J1939RxCbk_0;
    #endif
#if (CANIF_USER_RX_ENABLED != STD_OFF)
    RxCbkPtr_Temp = CanIf_RxCbk_0;
    #endif

    #else
    RxPduCfg_pcs = CanIf_ConfigSetPtr->RxPduConfig;
    HrhCfg_pcs = CanIf_ConfigSetPtr->HrhConfig;
    #if CANIF_DEV_ERROR_DETECT != STD_OFF
    Num_Hrh_Handles_Temp = CanIf_ConfigSetPtr->NumHrhHandles;
    #endif
    ControllerState_ps = CanIf_ConfigSetPtr->CtrlStatePtr;
#if (CANIF_BASIC_CAN_SUPPORT_LIST != STD_OFF)
    CanIdListCfg_pcs = CanIf_ConfigSetPtr->ListCfgPtr;
    #endif
#if (CANIF_RXPDU_CANID_RANGE != STD_OFF)
    CanIdRangeCfg_pcs = CanIf_ConfigSetPtr->RangeCfgPtr;
    #endif
#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfStatus_Temp = CanIf_ConfigSetPtr->TxConfStatusPtr;
    #endif
#if(CANIF_CANNM_TXID_FILTER != STD_OFF)
    CanNmTxIdPtr_Temp = CanIf_ConfigSetPtr->NmtxIdPtr;
    #endif
#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
    RxNotifPtr_Temp = CanIf_ConfigSetPtr->RxNotifPtr;
    #endif
#if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    NewRxMsgPtr_Temp = CanIf_ConfigSetPtr->NewRxMsgPtr;
    #endif
#if (CANIF_CDD_RX_ENABLED != STD_OFF)
    CddRxCbkPtr_Temp = CanIf_ConfigSetPtr->RxCDDCbkPtr;
	#endif
#if (CANIF_READBUFFERID != STD_OFF)
    J1939RxCbkPtr_Temp = CanIf_ConfigSetPtr->RxJ1939CbkPtr;
    #endif
#if (CANIF_USER_RX_ENABLED != STD_OFF)
    RxCbkPtr_Temp = CanIf_ConfigSetPtr->RxUSERCbkPtr;
    #endif
    #endif



    /* If CAN Interface is uninitialized, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((FALSE == CanIf_Init_Flag), CANIF_RX_INDICATION_SID, CANIF_E_UNINIT)

    /* If HRH is invalid, report to DET and exit the function*/
    CANIF_DET_REPORT_ERROR((Hrh >= Num_Hrh_Handles_Temp), CANIF_RX_INDICATION_SID, CANIF_E_PARAM_HRH)

    /* If Dlc is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((CanDlc > CANIF_MAX_DLC), CANIF_RX_INDICATION_SID, CANIF_E_PARAM_DLC)

    /* If CanSduPtr is null, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((NULL_PTR == CanSduPtr), CANIF_RX_INDICATION_SID, CANIF_E_PARAM_POINTER)

    /* Initialize pointer to HRH configuration structure
     * Get the location by using the Base address of the HRH structure*/
    #if(CANIF_VARIANT_INFO == 1)
    HrhCfg_pcs = CanIf_HrhConfig_0 + Hrh;
    #else
    HrhCfg_pcs = (CanIf_ConfigSetPtr->HrhConfig) + Hrh;
    #endif


    /*The calling of CanIf_RxIndication() also indicates that the controller has recovered from bus-off */
    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF && CANIF_PUBLIC_BUSOFF_RECOVERY_FROM_RXINDICATION != STD_OFF )

    /* Enter Critical Section */
    SchM_Enter_CanIf_TxRxNotifNoNest();

    if( *(TxConfStatus_Temp + (HrhCfg_pcs->ControllerId)) != CANIF_TX_RX_NOTIFICATION)
    {
        /* Reset Rx Confirmation state for each controller*/
        *(TxConfStatus_Temp + (HrhCfg_pcs->ControllerId)) = CANIF_TX_RX_NOTIFICATION;

    }

    /* Leave Critical Section */
    SchM_Exit_CanIf_TxRxNotifNoNest();

    #endif

    /* If CanId is invalid, report to DET and exit the function */
    /* FC_VariationPoint_START */
  #if (CANIF_CALIBRATION == STD_ON)
    /* Remove the FD bit for cmparision */
    CANIF_DET_REPORT_ERROR(((CANIF_FULL == HrhCfg_pcs->HrhInfo) && ((CanId & CANIF_FDBIT_MASK) != (HrhCfg_pcs->getCanId()))),
                                                                    CANIF_RX_INDICATION_SID, CANIF_E_PARAM_CANID)
  #else
    /* FC_VariationPoint_END */

    /* FC_DeviationPoint_START */
    CANIF_DET_REPORT_ERROR(((CANIF_FULL == HrhCfg_pcs->HrhInfo) && ((CanId & CANIF_FDBIT_MASK) != (HrhCfg_pcs->CanId))),
                                                                        CANIF_RX_INDICATION_SID, CANIF_E_PARAM_CANID)
    /*FC_DeviationPoint_END */

    /* FC_CODE_START */
    //CANIF_DET_REPORT_ERROR(((CANIF_FULL == HrhCfg_pcs->HrhInfo) && ((CanId) != (HrhCfg_pcs->CanId))),
    //                                                                    CANIF_RX_INDICATION_SID, CANIF_E_PARAM_CANID)
    /* FC_CODE_END */

    /* FC_VariationPoint_START */
  #endif
      /* FC_VariationPoint_END */
    /* Initialization */
    StopExe = FALSE;
    IdFound = FALSE;
    PduId = 0;

    /* Initialize the pointer to ControllerState
     * Get the location by using the Base address of the Controller state structure*/

    /*Enter critical section*/
    SchM_Enter_CanIf_ControllerState();

    #if(CANIF_VARIANT_INFO == 1)
    ControllerState_ps =  CanIf_ControllerState_0 + (HrhCfg_pcs->ControllerId);
    #else
    ControllerState_ps = (CanIf_ConfigSetPtr->CtrlStatePtr) + (HrhCfg_pcs->ControllerId);
    #endif

    /*Make a local copy of Device mode and Channel mode*/
    DeviceMode_Temp = ControllerState_ps->DeviceMode;
    ChannelMode_Temp = ControllerState_ps->ChannelMode;

    /*Leave critical section*/
    SchM_Exit_CanIf_ControllerState();

    /* FC_VariationPoint_START */
    #if (CANIF_EXTENDED_ID != STD_OFF)
    CanFDMask = 0x40000000UL;
    #else
    CanFDMask = 0x4000UL;
    #endif
    /* FC_VariationPoint_END */

    /* Check the controller mode and the channel mode of the Rx path */
    if(    (CANIF_CS_STARTED == DeviceMode_Temp)
        && (CANIF_GET_OFFLINE != ChannelMode_Temp)
        && (CANIF_GET_TX_ONLINE != ChannelMode_Temp)
        && (CANIF_GET_OFFLINE_ACTIVE != ChannelMode_Temp)
      )
    {
        switch(HrhCfg_pcs->HrhInfo)
        {
            /* FULL CAN Support */
            case CANIF_FULL:

            /* Get the Rx L-Pdu Id from the HRH configuration as there is one to one mapping
               between HRH and Rx L-Pdu */
            PduId = HrhCfg_pcs->PduIdx;

            /* The Rx L-Pdu is found */
            IdFound = TRUE;
            break;


            #if (CANIF_BASIC_CAN_SUPPORT != STD_OFF)

            /* Only if configuration of list of CanIds is supported */
            #if (CANIF_BASIC_CAN_SUPPORT_LIST != STD_OFF)

            /* List of CanIds with S/w filter True */
            case CANIF_BASIC_LIST_SFON:
            /*Proceed to check in the List-CanIds only if the current config set supports CanId List*/
            if(CanIdListCfg_pcs != NULL_PTR)
            {
                /* Initialize the start and end index of the list for searching */
                LowVal  = HrhCfg_pcs->PduIdx;
                HighVal = (LowVal + HrhCfg_pcs->NumCanId) - 1;
                /* FC_VariationPoint_START */
                #if(CANIF_FD_SUPPORT != STD_OFF)
                /* Search among all the configured CanIds using Linear search algorithm till the Rx L-Pdu Id is found */
                while((LowVal <= HighVal) && (IdFound == FALSE))
                {
                    /*Point to the next location
                    * Get the location by using the Base address of the CanIf List structure*/
                  #if(CANIF_VARIANT_INFO == 1)
                    CanIdListCfg_pcs = CanIf_CanIdListConfig_0 + LowVal;
                  #else
                    CanIdListCfg_pcs = (CanIf_ConfigSetPtr->ListCfgPtr) + LowVal;
                  #endif

                    /* Check whether the CanId lies in the upper half of the list */
                  #if(CANIF_FD_SUPPORT == STD_OFF)
                    if(CanId == CanIdListCfg_pcs->CanId)
                  #else
                    if( (CanId & (~CanFDMask)) == CanIdListCfg_pcs->CanId )
                  #endif
                    {
                      PduId = CanIdListCfg_pcs->PduIdx;
                        /* Initialize pointer to Rx L-PDU structure
                       * Get the location by using the Base address of the Rx-Pdu structure*/
                      #if(CANIF_VARIANT_INFO == 1)
                      RxPduCfg_pcs = CanIf_RxPduConfig_0 + PduId;
                      #else
                      RxPduCfg_pcs = (CanIf_ConfigSetPtr->RxPduConfig) + PduId;
                      #endif
                      if(((RxPduCfg_pcs->CanIdType == CANIF_STD) || (RxPduCfg_pcs->CanIdType == CANIF_XTD)) && ((CanFDMask & CanId) == 0))
                      {
                        IdFound = TRUE;
                      }
                      else if(((RxPduCfg_pcs->CanIdType == CANIF_STD_FD) || (RxPduCfg_pcs->CanIdType == CANIF_XTD_FD)) && (CanFDMask & CanId))
                      {
                        IdFound = TRUE;
                      }
                      else
                      {
                        LowVal++;
                      }
                    }
                    else
                    {
                      LowVal++;
                    }

                }
                #else
                /* FC_VariationPoint_END */
                /* Search among all the configured CanIds using Binary search algorithm till the Rx L-Pdu Id is found */
                while((LowVal <= HighVal) && (IdFound == FALSE))
                {
                    /* Divide the list into two halves */
                    MidVal = (LowVal + HighVal)/2;

                    /*Point to the next location
                     * Get the location by using the Base address of the CanIf List structure*/
                    #if(CANIF_VARIANT_INFO == 1)
                    CanIdListCfg_pcs = CanIf_CanIdListConfig_0 + MidVal;
                    #else
                    CanIdListCfg_pcs = (CanIf_ConfigSetPtr->ListCfgPtr) + MidVal;
                    #endif



                    /* Check whether the CanId lies in the upper half of the list */
                    if(CanId < CanIdListCfg_pcs->CanId)
                    {
                        if(MidVal > 0)
                        {
                            /* Recalculate the end index of the list */
                            HighVal = MidVal - 1;
                        }
                        else
                        {
                            /* The Rx L-Pdu is not found */
                            IdFound = FALSE;

                            break;
                        }
                    }
                    /* Check whether the CanId lies in the lower half of the list */
                    else if(CanId > CanIdListCfg_pcs->CanId)
                    {
                        /* Recalculate the start index of the list */
                        LowVal = MidVal + 1;
                    }
                    /* The CanId is found in the middle of the list */
                    else
                    {
                        /* Get the Rx L-Pdu Id from the CanId list configuration */
                        PduId = CanIdListCfg_pcs->PduIdx;

                        /* The Rx L-Pdu is found */
                        IdFound = TRUE;


                    }
                }
              /* FC_VariationPoint_START */
              #endif
              /* FC_VariationPoint_END */
            }
            break;
            #endif


            /* Only if configuration of Multiple Range of CanIds is supported */
            #if (CANIF_RXPDU_CANID_RANGE != STD_OFF)

            /* Range of CanIds with S/w filter True and supporting multiple target Id */
            case CANIF_BASIC_RANGE_SFON_MULTGT:
            if(CanIdRangeCfg_pcs != NULL_PTR)
            {
                /* Initialize the index of the list for searching */
                LowerLimit  = HrhCfg_pcs->PduIdx;
                UpperLimit = (LowerLimit + HrhCfg_pcs->NumCanId) - 1;

                /* Search among all the configured CanIds till the Rx L-Pdu Id is found */
                while((LowerLimit <= UpperLimit) && (IdFound == FALSE))
                {

                    /*Point the CanId-Range location
                     * Get the location by using the Base address of the CanIf List structure*/
                    #if(CANIF_VARIANT_INFO == 1)
                    CanIdRangeCfg_pcs = CanIf_RxPduCanIdRangeConfig_0 + LowerLimit;
                    #else
                    CanIdRangeCfg_pcs = (CanIf_ConfigSetPtr->RangeCfgPtr) + LowerLimit;
                    #endif

                    /* FC_VariationPoint_START */
                    #if(CANIF_FD_SUPPORT == STD_OFF)
                    /* FC_VariationPoint_END */
                    /* Check whether the CanId lies in the range */
                    if((CanId >= CanIdRangeCfg_pcs->LowerCanId) && (CanId <= CanIdRangeCfg_pcs->UpperCanId))
                    /* FC_VariationPoint_START */
                    #else
                    if( ((CanId & (~CanFDMask)) >= CanIdRangeCfg_pcs->LowerCanId) && ((CanId & (~CanFDMask)) <= CanIdRangeCfg_pcs->UpperCanId))
                    #endif
                    /* FC_VariationPoint_END */
                    {

                        /* Get the Rx L-Pdu Id from the CanId Range configuration */
                        PduId = CanIdRangeCfg_pcs->PduIdx;

                        /* The Rx L-Pdu is found */
                        IdFound = TRUE;

                        break;

                   }

                   else
                  {

                    LowerLimit = LowerLimit + 1;

                    if(LowerLimit > UpperLimit)
                    {
                         /* The Rx L-Pdu is not found */
                         IdFound = FALSE;

                    }

                  }

                }/*End-of while loop */
            }

            break;

            #endif



            /* Range of CanIds with S/w filter True and supporting single target Id */
            case CANIF_BASIC_RANGE_SFON_SINTGT:

            /* Check whether the CanId is present within the range */
            /* FC_VariationPoint_START */
            #if (CANIF_CALIBRATION == STD_ON)
            #if(CANIF_FD_SUPPORT == STD_OFF)
                if((CanId >= (HrhCfg_pcs->getCanId())) && (CanId <= (((HrhCfg_pcs->getCanId()) + (HrhCfg_pcs->NumCanId)) - 1)))
            #else
                if(((CanId & (~CanFDMask)) >= (HrhCfg_pcs->getCanId())) && ((CanId & (~CanFDMask)) <= (((HrhCfg_pcs->getCanId()) + (HrhCfg_pcs->NumCanId)) - 1)))
            #endif
            #else
            /* FC_VariationPoint_END */
            /* FC_VariationPoint_START */
            #if(CANIF_FD_SUPPORT == STD_OFF)
            /* FC_VariationPoint_END */
            if((CanId >= (HrhCfg_pcs->CanId)) && (CanId <= (((HrhCfg_pcs->CanId) + (HrhCfg_pcs->NumCanId)) - 1)))
            /* FC_VariationPoint_START */
            #else
            if(((CanId & (~CanFDMask)) >= (HrhCfg_pcs->CanId)) && ((CanId & (~CanFDMask)) <= (((HrhCfg_pcs->CanId) + (HrhCfg_pcs->NumCanId)) - 1)))
            #endif
            /* FC_VariationPoint_END */
            /* FC_VariationPoint_START */
            #endif
            /* FC_VariationPoint_END */
            {
                /* Get the Rx L-Pdu Id from the HRH configuration as there is one to one mapping
                   between HRH and Rx L-Pdu */
                PduId = HrhCfg_pcs->PduIdx;

                /* The Rx L-Pdu is found */
                IdFound = TRUE;
            }
            break;

            #endif

            default:

            /* The Rx L-Pdu is not found */
            IdFound = FALSE;
            break;

        }

        /* If the Rx L-Pdu Id is found, initialize pointer to Rx L-Pdu structure */
        if(IdFound != FALSE)
        {
            /* Initialize pointer to Rx L-PDU structure
             * Get the location by using the Base address of the Rx-Pdu structure*/
            #if(CANIF_VARIANT_INFO == 1)
            RxPduCfg_pcs = CanIf_RxPduConfig_0 + PduId;
            #else
            RxPduCfg_pcs = (CanIf_ConfigSetPtr->RxPduConfig) + PduId;
            #endif

          /* FC_VariationPoint_START */
          #if(CANIF_FD_SUPPORT != STD_OFF)
          /* Verify for CanFD Bit if CanFD is enabled */
          if(RxPduCfg_pcs->FDbitChk == TRUE)
          {
            #if (CANIF_EXTENDED_ID != STD_OFF)
            if(0x40000000UL & CanId)
            #else
            if(0x4000UL & CanId)
            #endif
            {
              switch (RxPduCfg_pcs->CanIdType)
              {
                case  CANIF_STD:
                #if (CANIF_EXTENDED_ID != STD_OFF)
                case  CANIF_XTD:
                #endif
                      StopExe = TRUE;     /* FD bit SET for Standard ID Wrong CanIdType */
                    break;

                case  CANIF_STD_FD:
                #if (CANIF_EXTENDED_ID != STD_OFF)
                case  CANIF_XTD_FD:
                #endif
                      StopExe = FALSE;     /* FD bit SET for Standard FD ID CanIdType */
                    break;

                default:
                    StopExe = TRUE;     /* Wrong CanIdType */
                    break;
              }
            }
          }
          #endif
          /* FC_VariationPoint_END */
        }
        else
        /* If the Rx L-Pdu Id is not found, stop the execution of the function */
        {
            StopExe = TRUE;
        }

        /* Filtering of CanId if it belongs to CANNM */
        #if(CANIF_CANNM_TXID_FILTER != STD_OFF)

        /* MISRA RULE 1.2 VIOLATION: The pointer will never be dereferenced when it is NULL       */
        /* Check if the received CanId is among the CanNm transmit CanIds */
        if(    (FALSE == StopExe)
            && (RxPduCfg_pcs->User == CANNM)
            && (CanNmTxIdPtr_Temp != NULL_PTR)
            && (*(CanNmTxIdPtr_Temp + (RxPduCfg_pcs->TargetRxPduId)) == CanId))
        {
            StopExe = TRUE;
        }
        #endif

        /* DLC check */
        #if (CANIF_DLC_CHECK != STD_OFF)

        /* MISRA RULE 1.2 VIOLATION: The pointer will never be dereferenced when it is NULL       */
        /* Check whether a non zero DLC is configured and if the received DLC is less than the configured DLC */
        /* FC_VariationPoint_START */
        #if (CANIF_CALIBRATION == STD_ON)
        if((FALSE == StopExe) && ((RxPduCfg_pcs->getDlc()) != 0) && (CanDlc < (RxPduCfg_pcs->getDlc())))
        #else
        /* FC_VariationPoint_END */
        if((FALSE == StopExe) && ((RxPduCfg_pcs->Dlc) != 0) && (CanDlc < (RxPduCfg_pcs->Dlc)))
        /* FC_VariationPoint_START */
        #endif
        /* FC_VariationPoint_END */
        {
            StopExe = TRUE;
            /* FC_VariationPoint_START */
            /* Check whether the Dlc error function has been configured */
            if(NULL_PTR != CanIf_Callback.Dlc_Error_Notification)
            {
                /* Report DLC error */
                (void)CanIf_Callback.Dlc_Error_Notification(RxPduCfg_pcs->RxPduId, CanDlc);

                    /* Invalid Dlc */
            }
            /* FC_VariationPoint_END */

            /* Indicate DET about error in Dlc */
            /* TRUE is passed since the check (CanDlc < RxPduCfg_pcs->Dlc) is already satisfied above */
            CANIF_DET_REPORT_ERROR(TRUE, CANIF_RX_INDICATION_SID, CANIF_E_INVALID_DLC);

        }
        #endif

        if(FALSE == StopExe)
        {
            #if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
            /* Check whether the notification can be read */
            if((HrhCfg_pcs->ReadRxPdu == CANIF_READ_NOTIFSTATUS_DATA) ||
               (HrhCfg_pcs->ReadRxPdu == CANIF_READ_NOTIFSTATUS))
            {
                /* Enter Critical Section */
                SchM_Enter_CanIf_TxRxNotifNoNest();

                /* Update the notification status */
                *(RxNotifPtr_Temp + PduId) = CANIF_TX_RX_NOTIFICATION;

                /* Leave Critical Section */
                SchM_Exit_CanIf_TxRxNotifNoNest();

            }
            #endif

            #if (CANIF_READRXPDU_DATA_API != STD_OFF)
            /* Check whether the data can be read */
            if((HrhCfg_pcs->ReadRxPdu == CANIF_READ_NOTIFSTATUS_DATA) || (HrhCfg_pcs->ReadRxPdu == CANIF_READ_DATA))
            {
                /* Update the Rx buffer */
                CanIf_WriteRxBuffer(CanSduPtr, RxPduCfg_pcs);
            }
            #endif

            /*Check if the validation is to be stored for the controller*/
            #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)

            /*If CANIF_PUBLIC_WAKEUP_CHECK_VALID_BY_NM is STD_ON, update CanIf_NewMsg_Rx[] only if the
             * Rx-Pdu belongs to CANNM. If STD_OFF, update for any Rx-Pdu.*/
            #if(STD_OFF != CANIF_PUBLIC_WAKEUP_CHECK_VALID_BY_NM)
            if(CANNM == RxPduCfg_pcs->User)
            #endif
            {
                /*Enter critical section*/
                SchM_Enter_CanIf_NewMsgRxWkpEvtNoNest();

                /*Update the validation status for the controller only if it was reset*/
                if(*(NewRxMsgPtr_Temp + (HrhCfg_pcs->ControllerId)) == CANIF_RESET)
                {
                    /* Store the reception of a new CAN message after wakeup */
                    *(NewRxMsgPtr_Temp + (HrhCfg_pcs->ControllerId)) = CANIF_SET;
                }

                /*Leave critical section*/
                SchM_Exit_CanIf_NewMsgRxWkpEvtNoNest();
            }
            #endif

            /* Indicate application about reception of a message */
            /* MISRA RULE 1.2 VIOLATION: The pointer will never be dereferenced when it is NULL       */
            switch(RxPduCfg_pcs->User)
            {
                #if (CANIF_PDUR_ENABLED != STD_OFF)
                case (PDUR):
                UplRxPduId = RxPduCfg_pcs->TargetRxPduId;
                UplRxPduPtr.SduLength = (PduLengthType)CanDlc;
                /* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                UplRxPduPtr.SduDataPtr = (uint8*)(uint32)CanSduPtr;

                PduR_CanIfRxIndication(UplRxPduId, &UplRxPduPtr);
                break;
                #endif

                #if (CANIF_CANNM_ENABLED != STD_OFF)
                case (CANNM):
                UplRxPduId = RxPduCfg_pcs->TargetRxPduId;
                UplRxPduPtr.SduLength = (PduLengthType)CanDlc;
                /* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                UplRxPduPtr.SduDataPtr = (uint8*)(uint32)CanSduPtr;

                CanNm_RxIndication(UplRxPduId, &UplRxPduPtr);
                break;
                #endif

                #if (CANIF_CANTP_ENABLED != STD_OFF)
                case CANTP:
                UplRxPduId = RxPduCfg_pcs->TargetRxPduId;
                UplRxPduPtr.SduLength = (PduLengthType)CanDlc;
                /* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                UplRxPduPtr.SduDataPtr = (uint8*)(uint32)CanSduPtr;

                CanTp_RxIndication(UplRxPduId, &UplRxPduPtr);
                break;
                #endif

                #if (CANIF_XCP_ENABLED != STD_OFF)
                case XCP:
                UplRxPduId = RxPduCfg_pcs->TargetRxPduId;
                UplRxPduPtr.SduLength = (PduLengthType)CanDlc;

                /* FC_DeviationPoint_START */
                /*Enter Critical Section */
                SchM_Enter_CanIf_RxBufAccessNoNest();

                CanSduDataBuffer_Ptr = (uint8*)CanSduDataBuffer;
                for(i = 0; i < CanDlc; i++)
                {
                    CanSduDataBuffer_Ptr[i] = CanSduPtr[i];
                }

                /* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                UplRxPduPtr.SduDataPtr = (uint8*)CanSduDataBuffer_Ptr;
                /* Leave Critical Section */
                SchM_Exit_CanIf_RxBufAccessNoNest();
                /* FC_DeviationPoint_END */

                /* FC_CODE_START */
                ///* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                //UplRxPduPtr.SduDataPtr = (uint8*)(uint32)CanSduPtr;
                /* FC_CODE_END */

                Xcp_CanIfRxIndication(UplRxPduId, &UplRxPduPtr);
                break;
                #endif
                #if (CANIF_J1939TP_ENABLED != STD_OFF)
                case J1939TP:
                UplRxPduId = RxPduCfg_pcs->TargetRxPduId;
                UplRxPduPtr.SduLength = (PduLengthType)CanDlc;
                /* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                UplRxPduPtr.SduDataPtr = (uint8*)(uint32)CanSduPtr;
                J1939Tp_RxIndication(UplRxPduId, &UplRxPduPtr);
                break;
                #endif
                #if (CANIF_CDD_RX_ENABLED != STD_OFF)
                case CDD:
                if((CddRxCbkPtr_Temp != NULL_PTR) && (NULL_PTR != ((CddRxCbkPtr_Temp +(RxPduCfg_pcs->CbkIdx))->CddRxIndication)))
                {
                    UplRxPduId = RxPduCfg_pcs->TargetRxPduId;
                    UplRxPduPtr.SduLength = (PduLengthType)CanDlc;
                    /* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                    UplRxPduPtr.SduDataPtr = (uint8*)(uint32)CanSduPtr;

                    (CddRxCbkPtr_Temp +(RxPduCfg_pcs->CbkIdx))->CddRxIndication(UplRxPduId, &UplRxPduPtr);
                }
                break;
                #endif

                #if (CANIF_USER_RX_ENABLED != STD_OFF)
                case USER:
                if((RxCbkPtr_Temp != NULL_PTR) && (NULL_PTR != ((RxCbkPtr_Temp +(RxPduCfg_pcs->CbkIdx))->UserRxIndication)))
                {
                    UserRxPduInfo.SduLength = (PduLengthType)CanDlc;
                    /* MISRA RULE 11.3 VIOLATION: The pointer cast is required      */
                    UserRxPduInfo.SduDataPtr = (uint8*)(uint32)CanSduPtr;
                    UserRxPduInfo.SduCanId = CanId;

                    (RxCbkPtr_Temp +(RxPduCfg_pcs->CbkIdx))->UserRxIndication(RxPduCfg_pcs->TargetRxPduId, &UserRxPduInfo);
                }
                break;
                #endif

                #if (CANIF_READBUFFERID != STD_OFF)
                case J1939:
                if(J1939RxCbkPtr_Temp != NULL_PTR)
                {
                    J1939RxCbkPtr_Temp->J1939RxIndication(Hrh, CanId, CanDlc, CanSduPtr);
                }
                break;
                #endif

                default:
                break;
            }


        }/* End of if(FALSE == StopExe) condition */

    }
/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}/* End of CanIf_RxIndication() */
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
* AR40.16.0.0; 2     13.01.2015 BSH4KOR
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
* AR40.11.0.0; 1     05.03.2014 BSH4KOR
*   CSCRM00622492	[CanIf AR40] Modify Rx-Pdu Range checks
*   CSCRM00636094	[CanIf][AR4.0]: Memmap changes for CanIf and CanSM
*   CSCRM00631443	[CanIf][AR4.0]Changes made to solve defect CSCRM00619989 to be
*    taken in
* 
* $
*********************************************************************************************************
</BASDKey>*/
