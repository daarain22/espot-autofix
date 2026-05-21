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
* $Name______:CanIf_Init$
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

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

/********************************************************************************************************************/
/* Function name    : CanIf_Init                                                                                    */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_Init(P2CONST(CanIf_ConfigType, AUTOMATIC, CANIF_APPL_CONST)ConfigPtr)   */
/* Description      : This service initializes internal and external interfaces of the CAN Interface for the
                      further processing and initiates the setup of all underlying CAN drivers and CAN controllers.
                      All underlying CAN controllers still remain non operational.                                  */
/* Parameter        : ConfigPtr                                                                                     */
/* Return value     : None                                                                                          */
/********************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(void, CANIF_CODE) CanIf_Init(P2CONST (CanIf_ConfigType, AUTOMATIC, CANIF_APPL_CONST) ConfigPtr)
{

    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_Temp;


    /* FC_DeviationPoint_START */
    #if ((CANIF_DYNAMIC_ID != STD_OFF) || (CANIF_TRANSMIT_BUFFER != STD_OFF) || (CANIF_RECEIVE_BUFFER != STD_OFF))
    /* Index variable to loop through the Tx and Rx buffers */
    VAR(uint16_least, AUTOMATIC) index_u16;
    #endif
    /* FC_DeviationPoint_END */

    /* FC_CODE_START */
    //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)||(CANIF_SETDYNAMICTXID_API != STD_OFF) || (CANIF_READRXPDU_DATA_API != STD_OFF)
    //VAR(uint16_least, AUTOMATIC) index_u16;
    //#endif
 /* FC_CODE_END */

    /*Index variable to loop through the Controllers*/
    VAR(uint8_least,AUTOMATIC) i;

    /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
    /* FC_DeviationPoint_END */

            /* FC_CODE_START */
    //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
     /* FC_CODE_END */
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, AUTOMATIC) TxPduConfig_Temp;

    /*Pointer to Dynamic Id array*/
    P2VAR(uint32, AUTOMATIC, AUTOMATIC) DynamicTxPduPtr_Temp;
    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;
    #endif

    #if(CANIF_PUBLIC_PN_SUPPORT != STD_OFF)
    /*Pointer to PNPdu-controller flag, CanIf_PNTxPdu_CntrlFlg_a_0[] */
    P2VAR(boolean, AUTOMATIC,AUTOMATIC) PNPduStatusPtr_Temp;
    #endif

    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    /*Pointer to hold the Tx-Confirmation state for each controller*/
    P2VAR(CanIf_NotifStatusType, AUTOMATIC,AUTOMATIC) TxConfStatePtr_Temp;
    #endif


    #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    /*Pointer to hold the wakeup event of each controller*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) WkpEventPtr_Temp;

    /*Pointer to hold the new Rx-msg status for each controller*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) NewRxMsgPtr_Temp;
    #endif

 /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /*Pointer to the Tx-buffer*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) TxBuffPtr_Temp;
    VAR (uint16_least, AUTOMATIC) CanIf_TxBuffer_Size;
    #endif

   /* FC_DeviationPoint_START */
    #if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
        //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
    /*Pointer to Rx-buffer*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) RxBuffPtr_Temp;
    VAR (uint16_least, AUTOMATIC) CanIf_RxBuffer_Size;
    #endif


    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;



    /*For PRE-COMPILE*/
    #if(CANIF_VARIANT_INFO == 1)

    /*initialise 'CanIf_Num_Controllers'*/
    CanIf_Num_Controllers = CANIF_NUM_CONTROLLERS_0;





    /*Initiliase 'ControllerState_Temp'*/
    ControllerState_Temp = CanIf_ControllerState_0;

    /*Initialise 'TxPduConfig_Temp' and 'DynamicTxPduPtr_Temp'*/
    /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
    /* FC_DeviationPoint_END */

            /* FC_CODE_START */
    //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
     /* FC_CODE_END */
    /*Initialise 'CanIf_TotalTxPduId'*/
    CanIf_TotalTxPduId = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;
    TxPduConfig_Temp = CanIf_TxPduConfig_0;
    DynamicTxPduPtr_Temp = CanIf_Dynamic_CanTxPdu_CanId_0;
    #endif


    /*Initialise 'PNPduStatusPtr_Temp'*/
    #if(CANIF_PUBLIC_PN_SUPPORT != STD_OFF)
    PNPduStatusPtr_Temp = CanIf_PNTxPdu_CntrlFlg_a_0;
    #endif

    /*Initialise 'TxConfStatePtr_Temp'*/
    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfStatePtr_Temp = CanIf_TxConf_State;
    #endif

    /*Initialise 'WkpEventPtr_Temp' and 'NewRxMsgPtr_Temp'*/
    #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    WkpEventPtr_Temp = CanIf_WakeUp_Event;
    NewRxMsgPtr_Temp = CanIf_NewMsg_Rx;
    #endif

    /*Intialise 'TxBuffPtr_Temp'*/
 /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxBuffPtr_Temp = CanIf_TxBuffer_0;

    /*Initialise 'CanIf_TxBuffer_Size'*/
    CanIf_TxBuffer_Size = CANIF_TXBUFFER_SIZE_0;
    #endif



    /*initialise 'RxBuffPtr_Temp'*/
   /* FC_DeviationPoint_START */
    #if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
        //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
    RxBuffPtr_Temp = CanIf_RxBuffer_0;
    /*Initialise 'CanIf_RxBuffer_Size'*/
    CanIf_RxBuffer_Size = CANIF_RXBUFFER_SIZE_0;
    #endif

    /* The parameter ConfigPtr is not used */
    (void)ConfigPtr;


    /*For POST-BUILD*/
    #else
    /*Store the current config set pointer*/
    CanIf_ConfigSetPtr = ConfigPtr;

    /*Store the active config set*/
    CanIf_ActiveCfgSet = CanIf_ConfigSetPtr->CfgSetIndex;

    CanIf_Num_Controllers = CanIf_ConfigSetPtr->NumControllers;


    /*Initialise 'ControllerState_Temp'*/
    ControllerState_Temp = CanIf_ConfigSetPtr->CtrlStatePtr;

    /*Initialise 'TxPduConfig_Temp' and 'DynamicTxPduPtr_Temp'*/
    /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
    /* FC_DeviationPoint_END */

            /* FC_CODE_START */
    //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
     /* FC_CODE_END */
    CanIf_TotalTxPduId = CanIf_ConfigSetPtr->NumCanTxPduId + CanIf_ConfigSetPtr->NumDynamicCanTxPduId;
    TxPduConfig_Temp = CanIf_ConfigSetPtr->TxPduConfig;
    DynamicTxPduPtr_Temp = CanIf_ConfigSetPtr->DynTxIdPtr;
    #endif

    /*Initialise 'PNPduStatusPtr_Temp'*/
    #if(CANIF_PUBLIC_PN_SUPPORT != STD_OFF)
    PNPduStatusPtr_Temp = CanIf_ConfigSetPtr->PNCtrlsStatusPtr;
    #endif

    /*Initialise 'TxConfStatePtr_Temp'*/
    #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    TxConfStatePtr_Temp = CanIf_ConfigSetPtr->TxConfStatusPtr;
    #endif

    /*Initialise 'WkpEventPtr_Temp' and 'NewRxMsgPtr_Temp'*/
    #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    WkpEventPtr_Temp = CanIf_ConfigSetPtr->WkpEventPtr;
    NewRxMsgPtr_Temp = CanIf_ConfigSetPtr->NewRxMsgPtr;
    #endif

    /*Intialise 'TxBuffPtr_Temp'*/
     /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxBuffPtr_Temp = CanIf_ConfigSetPtr->TxBufferPtr;
    CanIf_TxBuffer_Size = CanIf_ConfigSetPtr->TxBufferSize;
    #endif

    /*initialise 'RxBuffPtr_Temp'*/
   /* FC_DeviationPoint_START */
    #if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
        //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
    RxBuffPtr_Temp = CanIf_ConfigSetPtr->RxBufferPtr;
    CanIf_RxBuffer_Size = CanIf_ConfigSetPtr->RxBufferSize;
    #endif

    #endif/*CANIF_VARIANT_INFO*/






    /* Reset all the global variables and flags */
    for(i=0; i < CanIf_Num_Controllers; i++)
    {
        /* Update the DeviceMode to CANIF_CS_UNINIT & ChannelMode to CANIF_GET_OFFLINE of each Controller */
        //ControllerState_Temp = CanIf_ControllerState_0 + i;
        (ControllerState_Temp+i)->DeviceMode = CANIF_CS_UNINIT;
        (ControllerState_Temp+i)->ChannelMode = CANIF_GET_OFFLINE;

        #if(CANIF_PUBLIC_PN_SUPPORT != STD_OFF)
        /*Initialise CanIf_PNTxPdu_CntrlFlg_a_0[] of the controller to TRUE only if the controller has PN-Pdus configured under it*/
        //CanIf_PNTxPdu_CntrlFlg_a_0[i] = FALSE;
        *(PNPduStatusPtr_Temp +i) = FALSE;
        #endif

        #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
        /* Reset Tx Confirmation state for each controller*/
        *(TxConfStatePtr_Temp + i) = CANIF_NO_NOTIFICATION;
        #endif

        #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
        /* Reset the WakeUp Event for each Controller */
        *(WkpEventPtr_Temp + i) = CANIF_RESET;

        /* Reset the 'new message received' status */
        *(NewRxMsgPtr_Temp + i) = CANIF_RESET;
        #endif
    }


    /* Copy the CanIds of dynamic TxPduIds from the configuration to the global array */
    /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */

           /* FC_CODE_START */
         //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
         /* FC_CODE_END */

    /*First check if Dynamic Tx-Ids are configured for this configset*/
    if(DynamicTxPduPtr_Temp != NULL_PTR)
    {
        for(index_u16 = 0; index_u16 < CanIf_TotalTxPduId; index_u16++)
        {
            //TxPduConfig_Temp = CanIf_TxPduConfig_0 + index_u16;
            if((TxPduConfig_Temp +index_u16)->CanTxPduIdType != CANIF_STATIC)
            {
                 /* FC_VariationPoint_START */
                #if (CANIF_CALIBRATION == STD_ON)
                *(DynamicTxPduPtr_Temp + ((TxPduConfig_Temp +index_u16)->CanTxPduIdType)) = ((TxPduConfig_Temp +index_u16)->getCanId());
                #else
                /* FC_VariationPoint_END */
                *(DynamicTxPduPtr_Temp + ((TxPduConfig_Temp +index_u16)->CanTxPduIdType)) = ((TxPduConfig_Temp +index_u16)->CanId);
                 /* FC_VariationPoint_START */
                #endif
                /* FC_VariationPoint_END */
            }
        }
    }

    #endif

    /* Reset TxBuffer */
   /* FC_DeviationPoint_START */
    #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /*First ensure that the pointer to Tx-buffer is not null*/
    if(TxBuffPtr_Temp != NULL_PTR)
    {
        for(index_u16 = 0; index_u16 < CanIf_TxBuffer_Size; index_u16++)
        {

            *(TxBuffPtr_Temp +index_u16) = 0x00;

        }
    }
    #endif

    /* Reset RxBuffer */
    /* FC_DeviationPoint_START */
    #if (CANIF_RECEIVE_BUFFER != STD_OFF)
    /* FC_DeviationPoint_END */

        /* FC_CODE_START */
     //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
     /* FC_CODE_END */

    /*First ensure that the pointer to the Rx-buffer is not null*/
    if(RxBuffPtr_Temp != NULL_PTR)
    {
        for(index_u16 = 0; index_u16 < CanIf_RxBuffer_Size; index_u16++)
        {
            *(RxBuffPtr_Temp +index_u16) = 0x00;
        }
    }
    #endif

    /* Update the DeviceMode to CANIF_CS_STOPPED
     * IMPORTANT: Update the device mode to STOPPED only after all the variables / flags are initialised.
     *            Hence this has been done in a separate loop*/
    for(i=0; i < CanIf_Num_Controllers; i++)
    {
        //ControllerState_Temp = CanIf_ControllerState_0 + i;
        (ControllerState_Temp +i)->DeviceMode = CANIF_CS_STOPPED;
    }



    /* TRUE implies CAN Interface is Initialised */
    CanIf_Init_Flag = TRUE;

/* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
}/* End of CanIf_Init() */

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"






/*CanIf_DeInit() function is required to de-initialise all the RAM areas of the previously active configset
 * This function is used only when Post-build is enabled. This function shall be exported via CanIf.h since
 * this needs to be used in the Integration code of EcuM*/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(void, CANIF_CODE) CanIf_DeInit(P2CONST (CanIf_ConfigType, AUTOMATIC, CANIF_APPL_CONST) ConfigPtr)
{
#if (CANIF_VARIANT_INFO == 2)
    /* Index variable to loop through the Tx and Rx buffers */
    VAR(uint16_least, AUTOMATIC) index_u16;


    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;

    VAR (uint16_least, CANIF_CONST) CanIf_Num_CanRxPduId;

    VAR (uint8, AUTOMATIC) CanIf_Num_Controllers;

    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, AUTOMATIC) TxPduConfig_Temp;

    /*-------------------------------------------------------------------------------*/
    /*Pointers to the variable (Arrays) to be cleared during configset switch-over   */
    /*-------------------------------------------------------------------------------*/

 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
 /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /*Pointer to the Tx-buffer*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) TxBuffPtr_Temp;
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) TxBuffAllocPtr_Temp;
    VAR (uint16_least, AUTOMATIC) CanIf_TxBuffer_Size;
    #endif

    /* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
    /* FC_DeviationPoint_END */

        /* FC_CODE_START */
     //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
     /* FC_CODE_END */
    /*Pointer to Rx-buffer*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) RxBuffPtr_Temp;
    VAR (uint16_least, AUTOMATIC) CanIf_RxBuffer_Size;
    #endif

#if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)
    /*Pointer to read Tx-Notif status of the Tx-Pdu*/
    P2VAR(CanIf_NotifStatusType, AUTOMATIC,AUTOMATIC) TxNotifPtr_Temp;
    #endif

#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
    /*Pointer to read Rx-Notif status of the Rx-Pdu*/
    P2VAR(CanIf_NotifStatusType,TYPEDEF,CANIF_CFG_CONST)    RxNotifPtr_Temp;
    #endif

#if(CANIF_PUBLIC_PN_SUPPORT != STD_OFF)
    /*Pointer to PNPdu-controller flag, CanIf_PNTxPdu_CntrlFlg_a_0[] */
    P2VAR(boolean, AUTOMATIC,AUTOMATIC) PNPduStatusPtr_Temp;
    #endif

#if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    /*Pointer to hold the wakeup event of each controller*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) WkpEventPtr_Temp;

    /*Pointer to hold the new Rx-msg status for each controller*/
    P2VAR(uint8, AUTOMATIC,AUTOMATIC) NewRxMsgPtr_Temp;
    #endif

    /* Pointer to Controller State configuration */
    P2VAR(CanIf_ControllerStateType, AUTOMATIC, AUTOMATIC) ControllerState_Temp;

#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    /*Pointer to hold the Tx-Confirmation state for each controller*/
    P2VAR(CanIf_NotifStatusType, AUTOMATIC,AUTOMATIC) TxConfStatePtr_Temp;
    #endif

    /* FC_DeviationPoint_START */
#if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */

           /* FC_CODE_START */
         //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
         /* FC_CODE_END */
    /*Pointer to Dynamic Id array*/
    P2VAR(uint32, AUTOMATIC, AUTOMATIC) DynamicTxPduPtr_Temp;
    #endif

    /*-------------------------------------------------------------------------------*/
    /*Initialising the pointers with - the location to be cleared   */
    /*-------------------------------------------------------------------------------*/

    /* Set CanIf as Un-Initialised. This will be set to TRUE in the subsequent call of CanIf_Init() */
    CanIf_Init_Flag = FALSE;

    /*Get the buffer size*/

    /*Get the total number of Tx-Pdus in the given configset*/
    CanIf_TotalTxPduId = (ConfigPtr->NumCanTxPduId) + (ConfigPtr->NumDynamicCanTxPduId);

    /*Get the total number of Rx-Pdus in the given configset*/
    CanIf_Num_CanRxPduId = ConfigPtr->NumCanRxPduId;

    /*Get the total number of Ctrls in the given configset*/
    CanIf_Num_Controllers = ConfigPtr->NumControllers;

    /* Pointer to Tx Pdu configuration */
    TxPduConfig_Temp = ConfigPtr->TxPduConfig;

 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /*Get the Tx-buffer pointer of the required configset*/
    TxBuffPtr_Temp = ConfigPtr->TxBufferPtr;

    /*Get the Tx-buffer flag array's pointer of the required configset*/
    TxBuffAllocPtr_Temp = ConfigPtr->TxBufferAllocPtr;

    /*Get the buffer size*/
    CanIf_TxBuffer_Size = ConfigPtr->TxBufferSize;
    #endif

    /* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
    /* FC_DeviationPoint_END */

        /* FC_CODE_START */
     //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
     /* FC_CODE_END */
    /*Get the Tx-buffer pointer of the required configset*/
    RxBuffPtr_Temp = ConfigPtr->RxBufferPtr;
    CanIf_RxBuffer_Size = ConfigPtr->RxBufferSize;
    #endif


#if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)
    /*Pointer to read Tx-Notif status of the Tx-Pdus*/
    TxNotifPtr_Temp = ConfigPtr->TxNotifPtr;
    #endif

#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
    /*Pointer to read Rx-Notif status of the Rx-Pdus*/
    RxNotifPtr_Temp = ConfigPtr->RxNotifPtr;
    #endif

#if(CANIF_PUBLIC_PN_SUPPORT != STD_OFF)
    /*Pointer to PNPdu-controller flag, CanIf_PNTxPdu_CntrlFlg_a_0[] */
    PNPduStatusPtr_Temp = ConfigPtr->PNCtrlsStatusPtr;
    #endif


#if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
    /*Pointer to hold the wakeup event of each controller*/
    WkpEventPtr_Temp = ConfigPtr->WkpEventPtr;

    /*Pointer to hold the new Rx-msg status for each controller*/
    NewRxMsgPtr_Temp = ConfigPtr->NewRxMsgPtr;
    #endif


    /* Pointer to Controller State configuration */
    ControllerState_Temp = ConfigPtr->CtrlStatePtr;

#if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
    /*Pointer to hold the Tx-Confirmation state for each controller*/
    TxConfStatePtr_Temp = ConfigPtr->TxConfStatusPtr;
    #endif


    /* FC_DeviationPoint_START */
#if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */

           /* FC_CODE_START */
         //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
         /* FC_CODE_END */
    /*Pointer to Dynamic Id array*/
    DynamicTxPduPtr_Temp = CanIf_ConfigSetPtr->DynTxIdPtr;
    #endif




 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /*First ensure that the pointer to Tx-buffer is not null*/
    if(TxBuffPtr_Temp != NULL_PTR)
    {
        /* Reset TxBuffer */
        for(index_u16 = 0; index_u16 < CanIf_TxBuffer_Size; index_u16++)
        {

               *(TxBuffPtr_Temp +index_u16) = 0x00;

        }
    }

    /*First ensure that the pointer to Tx-buffer flag is not null*/
    if(TxBuffAllocPtr_Temp != NULL_PTR)
    {
        /*Reset the TxBuffer flag*/
        for(index_u16 = 0; index_u16 < CanIf_TotalTxPduId; index_u16++)
        {

            *(TxBuffAllocPtr_Temp +index_u16) = FALSE;

        }
    }

    #endif


    /* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
    /* FC_DeviationPoint_END */

        /* FC_CODE_START */
     //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
     /* FC_CODE_END */
    /* Reset RxBuffer */

    /*First ensure that the pointer to Rx-buffer is not null*/
    if(RxBuffPtr_Temp != NULL_PTR)
    {
        for(index_u16 = 0; index_u16 < CanIf_RxBuffer_Size; index_u16++)
        {
            *(RxBuffPtr_Temp +index_u16) = 0x00;
        }
    }
    #endif


#if (CANIF_READTXPDU_NOTIFY_STATUS_API != STD_OFF)
    /* Reset Tx-Notif buffer */
    for(index_u16 = 0; index_u16 < CanIf_TotalTxPduId; index_u16++)
    {
        *(TxNotifPtr_Temp +index_u16) = CANIF_NO_NOTIFICATION;
    }
    #endif

#if (CANIF_READRXPDU_NOTIFY_STATUS_API != STD_OFF)
    /* Reset Rx-Notif buffer */
    for(index_u16 = 0; index_u16 < CanIf_Num_CanRxPduId; index_u16++)
    {
        *(RxNotifPtr_Temp +index_u16) = CANIF_NO_NOTIFICATION;
    }
    #endif

    for(index_u16 = 0; index_u16 < CanIf_Num_Controllers; index_u16++)
    {
        #if(CANIF_PUBLIC_PN_SUPPORT != STD_OFF)

        /* Reset PN-Pdu controller flag for each controller */
        *(PNPduStatusPtr_Temp +index_u16) = FALSE;

        #endif

        #if (CANIF_WAKEUP_SUPPORT != STD_OFF || CANIF_PUBLIC_WAKEUP_CHECK_VALIDATION_API != STD_OFF)
        /* Reset the WakeUp Event for each Controller */
        *(WkpEventPtr_Temp + index_u16) = CANIF_RESET;

        /* Reset the 'new message received' status */
        *(NewRxMsgPtr_Temp + index_u16) = CANIF_RESET;

        #endif

        /* Reset the DeviceMode to CANIF_CS_STOPPED & ChannelMode to CANIF_GET_OFFLINE of each Controller */
        (ControllerState_Temp +index_u16)->ChannelMode = CANIF_GET_OFFLINE;

        #if (CANIF_PUBLIC_TXCONFIRM_SUPPORT != STD_OFF)
        *(TxConfStatePtr_Temp + index_u16) = CANIF_NO_NOTIFICATION;
        #endif

    }


    /* FC_DeviationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_DeviationPoint_END */

           /* FC_CODE_START */
         //#if (CANIF_SETDYNAMICTXID_API != STD_OFF)
         /* FC_CODE_END */
    /*First check if Dynamic Tx-Ids are configured for this configset*/
    if(DynamicTxPduPtr_Temp != NULL_PTR)
    {
        for(index_u16 = 0; index_u16 < CanIf_TotalTxPduId; index_u16++)
        {
            if((TxPduConfig_Temp +index_u16)->CanTxPduIdType != CANIF_STATIC)
            {
                /* FC_VariationPoint_START */
                #if (CANIF_CALIBRATION == STD_ON)
                *(DynamicTxPduPtr_Temp + ((TxPduConfig_Temp +index_u16)->CanTxPduIdType)) = ((TxPduConfig_Temp +index_u16)->getCanId());
                #else
                /* FC_VariationPoint_END */
                *(DynamicTxPduPtr_Temp + ((TxPduConfig_Temp +index_u16)->CanTxPduIdType)) = ((TxPduConfig_Temp +index_u16)->CanId);
                /* FC_VariationPoint_START */
                #endif
                /* FC_VariationPoint_END */
            }
        }
    }
    #endif

#else
    /*To avoid compiler warning*/
    (void)ConfigPtr;
#endif
}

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
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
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
* AR40.11.0.0; 0     05.03.2014 BSH4KOR
*   CSCRM00622492	[CanIf AR40] Modify Rx-Pdu Range checks
*   CSCRM00636094	[CanIf][AR4.0]: Memmap changes for CanIf and CanSM
*   CSCRM00631443	[CanIf][AR4.0]Changes made to solve defect CSCRM00619989 to be
*    taken in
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
* AR40.9.0.0; 0     27.09.2013 KHS4KOR
*   CSCRM00515861	[CanIf4.0]Support of OFFLINE_ACTIVE modes
*   CSCRM00540043	[ComStd_CanIf] move function switch from function declaration 
*   into function definition
*   CSCRM00570851	[CanIf4.0] remove compiler warnings in CanIf COMP
* 
* $
*********************************************************************************************************
</BASDKey>*/
