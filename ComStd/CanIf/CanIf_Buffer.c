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
* $Name______:CanIf_Buffer$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/****************************************************************************************************/
/*                                  Include Section                                                 */
/****************************************************************************************************/

#include "CanIf_Priv.h"

/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

/*****************************************************************************************************************/
/* Function name    : CanIf_ClearBuffer                                                                          */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_ClearBuffer(
                                                                VAR(uint8, AUTOMATIC) Controller,
                                                                VAR(CanIf_BufferType, AUTOMATIC) BufferType)     */
/* Description      : Service called by CanIf to clear the transmit/ receive buffer                              */
/* Parameter        : Controller, BufferType                                                                     */
/* Return value     : None                                                                                       */
/*****************************************************************************************************************/
/* FC_DeviationPoint_START */
#if ((CANIF_TRANSMIT_BUFFER != STD_OFF) || (CANIF_RECEIVE_BUFFER != STD_OFF))
/* FC_DeviationPoint_END */

/* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF) || (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_ClearBuffer(
                                            VAR(uint8, AUTOMATIC) Controller,
                                            VAR(CanIf_BufferType, AUTOMATIC) BufferType
                                        )
{
 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
 /* FC_DeviationPoint_END */

        /* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, AUTOMATIC) TxPduCfg_pcs;

    /*Tx-buffer pointer*/
    P2VAR(uint8, AUTOMATIC, AUTOMATIC)TxBuffPtr_Temp;

    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;

    /*Temp variable to hold the status of CanIf_HTHBusyStatusFlag_a_b[]*/
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) HTHStatusPtr_Temp;

    P2VAR(boolean, AUTOMATIC, AUTOMATIC) TxBuffAllocPtr_Temp;
    #endif

   /* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
    /* FC_DeviationPoint_END */

    /* FC_CODE_START */
    //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
    /* Pointer to Rx Pdu configuration */
    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, AUTOMATIC) RxPduCfg_pcs;

    /* Pointer to HRH configuration */
    P2CONST(CanIf_HrhConfigType, AUTOMATIC, AUTOMATIC) HrhCfg_pcs;

    /*Tx-buffer pointer*/
    P2VAR(uint8, AUTOMATIC, AUTOMATIC)RxBuffPtr_Temp;

    VAR (uint16_least, AUTOMATIC) CanIf_Num_CanRxPduId;
    #endif

    /* Store the offset of Buffer */
    VAR(uint16_least, AUTOMATIC) BufferIdx_u16;

    /* Byte position in the buffer */
    VAR(uint16_least, AUTOMATIC) Index_u16;

    /* Variable used as index inside for loop */
    VAR(PduIdType, AUTOMATIC) PduIdIndex_u;


    /*For PRE-COMPILE*/
#if(CANIF_VARIANT_INFO == 1)
 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
 //#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxPduCfg_pcs = CanIf_TxPduConfig_0;
    TxBuffPtr_Temp = CanIf_TxBuffer_0;

    /*Initialise 'CanIf_TotalTxPduId'*/
    CanIf_TotalTxPduId = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;

    /*Initialise HTHStatusPtr_Temp with the appropriate HTH Flag array*/
    HTHStatusPtr_Temp = CanIf_HTHBusyStatusFlag_a_b_0;

    TxBuffAllocPtr_Temp = CanIf_TxBufferAllocated_0;
    #endif

   /* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
        //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
    RxPduCfg_pcs = CanIf_RxPduConfig_0;
    HrhCfg_pcs = CanIf_HrhConfig_0;
    RxBuffPtr_Temp = CanIf_RxBuffer_0;

    /*Initialise 'CanIf_Num_CanRxPduId'*/
    CanIf_Num_CanRxPduId = CANIF_NUM_CANRXPDUIDS_0;
    #endif



    /*For POST-BUILD*/
#else
 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
    TxPduCfg_pcs = CanIf_ConfigSetPtr->TxPduConfig;
    TxBuffPtr_Temp =CanIf_ConfigSetPtr->TxBufferPtr;

    /*Initialise 'CanIf_TotalTxPduId'*/
    CanIf_TotalTxPduId = CanIf_ConfigSetPtr->NumCanTxPduId + CanIf_ConfigSetPtr->NumDynamicCanTxPduId;

    /*Initialise HTHStatusPtr_Temp with the appropriate HTH Flag array*/
    HTHStatusPtr_Temp = CanIf_ConfigSetPtr->HTHStatusFlagPtr;
    TxBuffAllocPtr_Temp = CanIf_ConfigSetPtr->TxBufferAllocPtr;
    #endif

   /* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
        //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */
    RxPduCfg_pcs = CanIf_ConfigSetPtr->RxPduConfig;
    HrhCfg_pcs = CanIf_ConfigSetPtr->HrhConfig;
    RxBuffPtr_Temp = CanIf_ConfigSetPtr->RxBufferPtr;

    /*Initialise 'CanIf_Num_CanRxPduId'*/
    CanIf_Num_CanRxPduId = CanIf_ConfigSetPtr->NumCanRxPduId;
    #endif

    #endif/*CANIF_VARIANT_INFO*/



    if((BufferType == CANIF_TRANSMIT))
    {
 /* FC_DeviationPoint_START */
        #if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
        if((TxBuffPtr_Temp != NULL_PTR))
        {
            for(PduIdIndex_u = 0; (PduIdIndex_u < CanIf_TotalTxPduId); PduIdIndex_u++)
            {
                /* Initialize pointer to Tx L-PDU structure */
                //TxPduCfg_pcs = CanIf_TxPduConfig_0 + PduIdIndex_u;

                /* Check whether the Controller matches */
                if((TxPduCfg_pcs +PduIdIndex_u)->ControllerRefId == Controller)
                {
                    /* using the id get the index from the LUT */
                    BufferIdx_u16 = (TxPduCfg_pcs +PduIdIndex_u)->TxBufferOffset;

                    /* If the Tx Buffer Offset is valid */
                    if(BufferIdx_u16 != CANIF_MAX_BUFFER_OFFSET)
                    {
                        /*Enter Critical Section */
                        SchM_Enter_CanIf_TxBufAccessNoNest();

                        /*Clear the HTH Status flags of the BASIC CAN HTHs "belonging to this controller", else the communication may not resume for those HTHs*/
                        /*Clear the corresponding HTH Status flag and the Tx-buffer flag*/
                        if(HTHStatusPtr_Temp != NULL_PTR)
                        {
                            HTHStatusPtr_Temp[(TxPduCfg_pcs +PduIdIndex_u)->HTHStatusFlagIdx] = FALSE;
                        }

                        if(TxBuffAllocPtr_Temp != NULL_PTR)
                        {
                            TxBuffAllocPtr_Temp[PduIdIndex_u] = FALSE;
                        }

                        /* FC_VariationPoint_START */
                        #if (CANIF_CALIBRATION == STD_ON)
                        for(Index_u16 = BufferIdx_u16; Index_u16 <= (BufferIdx_u16 + ((TxPduCfg_pcs +PduIdIndex_u)->getDlc())); Index_u16++)
                        #else
                            /* FC_VariationPoint_END */
                        for(Index_u16 = BufferIdx_u16; Index_u16 <= (BufferIdx_u16 + ((TxPduCfg_pcs +PduIdIndex_u)->Dlc)); Index_u16++)
                            /* FC_VariationPoint_START */
                        #endif
                            /* FC_VariationPoint_END */
                        {
                            *(TxBuffPtr_Temp + Index_u16) = 0;
                        }

                        /* Leave Critical Section */
                        SchM_Exit_CanIf_TxBufAccessNoNest();
                    }


                }
            }
        }

        #endif
    }
    else
    {
         /* FC_DeviationPoint_START */
        #if (CANIF_RECEIVE_BUFFER != STD_OFF)
/* FC_DeviationPoint_END */

/* FC_CODE_START */
        //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
/* FC_CODE_END */

        /*First ensure that the pointer to Rx-buffer is not null*/
        if(RxBuffPtr_Temp != NULL_PTR)
        {
            
           for(PduIdIndex_u = 0; PduIdIndex_u < CanIf_Num_CanRxPduId; PduIdIndex_u++)
           {

               /* Check whether the controller matches */
               if(((HrhCfg_pcs +((RxPduCfg_pcs + PduIdIndex_u)->HrhRef))->ControllerId) == Controller)
               {
                   /* Get the Rx Buffer Offset */
                   BufferIdx_u16 = (RxPduCfg_pcs + PduIdIndex_u)->RxBufferOffset;

                   /* If the Rx Buffer Offset is valid */
                   if(BufferIdx_u16 != CANIF_MAX_BUFFER_OFFSET)
                   {
                       /*Enter Critical Section */
                       SchM_Enter_CanIf_RxBufAccessNoNest();

                       /* FC_VariationPoint_START */
                       #if (CANIF_CALIBRATION == STD_ON)
                       for(Index_u16 = BufferIdx_u16; Index_u16 <= (BufferIdx_u16 + ((RxPduCfg_pcs + PduIdIndex_u)->getDlc())); Index_u16++)
                       #else
                           /* FC_VariationPoint_END */
                       for(Index_u16 = BufferIdx_u16; Index_u16 <= (BufferIdx_u16 + ((RxPduCfg_pcs + PduIdIndex_u)->Dlc)); Index_u16++)
                           /* FC_VariationPoint_START */
                       #endif
                           /* FC_VariationPoint_END */
                       {
                           *(RxBuffPtr_Temp + Index_u16) = 0;
                       }

                    /* Leave Critical Section */
                    SchM_Exit_CanIf_RxBufAccessNoNest();
                   }
               }
           }
        }
        #endif
    }
}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

 /* FC_DeviationPoint_START */
#if (CANIF_TRANSMIT_BUFFER != STD_OFF)
     /* FC_DeviationPoint_END */

        /* FC_CODE_START */
//#if (CANIF_PUBLIC_TX_BUFFERING != STD_OFF)
  /*  FC_CODE_END */
/********************************************************************************************************************/
/* Function name  : CanIf_WriteTxBuffer                                                                             */
/* Syntax         : FUNC(void, CANIF_CODE) CanIf_WriteTxBuffer(
                                                      VAR(PduIdType, AUTOMATIC) CanTxPduId,
                                                      P2CONST (PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr
                                                    )                                                               */
/* Description    : Service called by CanIf function - CanIf_Transmit() to write into the transmit buffer           */
/* Parameter      : CanTxPduId, PduInfoPtr                                                                          */
/* Return value   : None                                                                                            */
/********************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_WriteTxBuffer(
                                            VAR(PduIdType, AUTOMATIC) CanTxPduId,
                                            P2CONST (PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr
                                          )
{
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, AUTOMATIC ) TxPduCfg_pcs;

    /* Pointer to data */
    P2VAR(uint8, AUTOMATIC, AUTOMATIC) PduData_p;

    /* Pointer to Tx Buffer */
    P2VAR(uint8, AUTOMATIC, AUTOMATIC) TxBuffer_p;

    /* Byte position in the buffer */
    VAR(uint16_least, AUTOMATIC) Index_u16;

    /* To store the offset of Tx Buffer */
    VAR(uint16_least, AUTOMATIC ) BufferIdx_u16;

    /* To store the offset of Tx Buffer */
    VAR(uint16_least, AUTOMATIC) BufferEndIdx_u16;

    P2VAR(boolean, AUTOMATIC, AUTOMATIC) TxBuffAllocPtr_Temp;

    /*For PRE-COMPILE*/
#if(CANIF_VARIANT_INFO == 1)
    TxPduCfg_pcs = CanIf_TxPduConfig_0;
    TxBuffer_p = CanIf_TxBuffer_0;
    TxBuffAllocPtr_Temp = CanIf_TxBufferAllocated_0;

    /*For POST-BUILD*/
#else
    TxPduCfg_pcs = CanIf_ConfigSetPtr->TxPduConfig;
    TxBuffer_p = CanIf_ConfigSetPtr->TxBufferPtr;
    TxBuffAllocPtr_Temp = CanIf_ConfigSetPtr->TxBufferAllocPtr;
    #endif/*CANIF_VARIANT_INFO*/


    /*First ensure that the pointer to Tx-buffer is NOT null*/
    if(TxBuffer_p != NULL_PTR)
    {
        /* Get the data pointer */
        PduData_p = PduInfoPtr->SduDataPtr;

        /* Get the Tx Buffer Offset */
        BufferIdx_u16 = (TxPduCfg_pcs +CanTxPduId)->TxBufferOffset;


        /*Enter Critical Section */
        SchM_Enter_CanIf_TxBufAccessNoNest();

        /* Copy the Dlc */
        *(TxBuffer_p + BufferIdx_u16) = (uint8) PduInfoPtr->SduLength;


        /* Calculate the end of the buffer */
        BufferEndIdx_u16 = BufferIdx_u16 + (PduInfoPtr->SduLength);

        /* Copy the Data */
        for(Index_u16 = (BufferIdx_u16 + 1); Index_u16 <= BufferEndIdx_u16; Index_u16++)
        {
            *(TxBuffer_p +Index_u16) = *PduData_p;
            PduData_p++;
        }

        /* Set the buffer allocation status */
        *(TxBuffAllocPtr_Temp +CanTxPduId) = TRUE;

        /* Leave Critical Section */
        SchM_Exit_CanIf_TxBufAccessNoNest();

    }

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

/****************************************************************************************************************/
/* Function name    : CanIf_ClearTxChannelBuffer                                                                */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_ClearTxChannelBuffer(VAR(uint8, AUTOMATIC) Controller)          */
/* Description      : Service called by CanIf function - CanIf_SetChannelMode() to clear the transmit buffer.   */
/* Parameter        : Controller                                                                                   */
/* Return value     : None                                                                                      */
/****************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_ClearTxChannelBuffer(VAR(uint8, AUTOMATIC) Controller)
{
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC,AUTOMATIC) TxPduCfg_pcs;

    /* Byte position in the buffer */
    VAR(uint16_least, AUTOMATIC) Index_u16;

    /* Store the offset of Buffer */
    VAR(uint16_least, AUTOMATIC) BufferIdx_u16;

    /* Variable used as index inside for loop */
    VAR(PduIdType, AUTOMATIC) PduIdIndex_u;

    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;

    /* Pointer to Tx Buffer */
    P2VAR(uint8, AUTOMATIC, AUTOMATIC) TxBuffer_p;


    /*For PRE-COMPILE*/
#if(CANIF_VARIANT_INFO == 1)
    CanIf_TotalTxPduId = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;
    TxPduCfg_pcs = CanIf_TxPduConfig_0;
    TxBuffer_p = CanIf_TxBuffer_0;

    /*For POST-BUILD*/
#else
    /*Initialise 'CanIf_TotalTxPduId'*/
    CanIf_TotalTxPduId = CanIf_ConfigSetPtr->NumCanTxPduId + CanIf_ConfigSetPtr->NumDynamicCanTxPduId;
    TxPduCfg_pcs = CanIf_ConfigSetPtr->TxPduConfig;
    TxBuffer_p = CanIf_ConfigSetPtr->TxBufferPtr;
    #endif/*CANIF_VARIANT_INFO*/

    /*First ensure that the pointer to Tx-buffer is not null*/
    if(TxBuffer_p != NULL_PTR)
    {
        /* Reset the buffers of the Pdus belonging to this channel */
        for(PduIdIndex_u = 0; PduIdIndex_u < CanIf_TotalTxPduId; PduIdIndex_u++)
        {

            /* One Controller corresponds to one Channel */
            if((TxPduCfg_pcs +PduIdIndex_u)->ControllerRefId == Controller)
            {
                /* Get the index from the index table */
                BufferIdx_u16 = (TxPduCfg_pcs+ PduIdIndex_u)->TxBufferOffset;

                /* If the Tx Buffer Offset is valid */
                if(BufferIdx_u16 != CANIF_MAX_BUFFER_OFFSET)
                {
                    /*Enter Critical Section */
                    SchM_Enter_CanIf_TxBufAccessNoNest();

                    /* Reset the buffer */
                    /* FC_VariationPoint_START */
                    #if (CANIF_CALIBRATION == STD_ON)
                    for(Index_u16 = BufferIdx_u16 ; Index_u16 <= (BufferIdx_u16 + ((TxPduCfg_pcs+ PduIdIndex_u)->getDlc())); Index_u16++)
                    #else
                        /* FC_VariationPoint_END */
                    for(Index_u16 = BufferIdx_u16 ; Index_u16 <= (BufferIdx_u16 + ((TxPduCfg_pcs+ PduIdIndex_u)->Dlc)); Index_u16++)
                        /* FC_VariationPoint_START */
                    #endif
                        /* FC_VariationPoint_END */
                    {
                        *(TxBuffer_p + Index_u16) = 0;
                    }

                    /* Leave Critical Section */
                    SchM_Exit_CanIf_TxBufAccessNoNest();
                }
            }
        }/* End of for() loop */
    }

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

/* FC_DeviationPoint_START */
#if (CANIF_RECEIVE_BUFFER != STD_OFF)
 /* FC_DeviationPoint_END */

  /* FC_CODE_START */
 //#if (CANIF_READRXPDU_DATA_API != STD_OFF)
 /* FC_CODE_END */
/**********************************************************************************************************************/
/* Function name    : CanIf_WriteRxBuffer                                                                             */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_WriteRxBuffer(
                                                    P2CONST (uint8, AUTOMATIC, CANIF_APPL_CONST) CanSduPtr,
                                                    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, AUTOMATIC) RxPduCfgPtr
                                                  )                                                                   */
/* Description      : Service called by CanIf function - CanIf_RxIndication() to write data into the receive buffer   */
/* Parameter        : CanSduPtr, RxPduCfgPtr                                                                          */
/* Return value     : None                                                                                            */
/**********************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_WriteRxBuffer(
                                            P2CONST (uint8, AUTOMATIC, CANIF_APPL_CONST) CanSduPtr,
                                            P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CFG_CONST) RxPduCfgPtr
                                          )
{
    /* To store the offset of Rx Buffer in RAM */
    VAR(uint16_least, AUTOMATIC) BufferIdx_u16;

    /* Byte position in the Rx buffer */
    VAR(uint16_least, AUTOMATIC) Index_u16;

    /*Tx-buffer pointer*/
    P2VAR(uint8, AUTOMATIC, AUTOMATIC)RxBuffPtr_Temp;


    /*For PRE-COMPILE*/
#if(CANIF_VARIANT_INFO ==1)
    RxBuffPtr_Temp = CanIf_RxBuffer_0;

    /*For POST-BUILD*/
#else
    RxBuffPtr_Temp = CanIf_ConfigSetPtr->RxBufferPtr;
    #endif/*CANIF_VARIANT_INFO*/


    /* Get the Rx Buffer Offset */
    BufferIdx_u16 = RxPduCfgPtr->RxBufferOffset;

    /* Check if the buffer is allocated */
    if((BufferIdx_u16 != CANIF_MAX_BUFFER_OFFSET) && (RxBuffPtr_Temp != NULL_PTR))
    {
           /*Enter Critical Section */
           SchM_Enter_CanIf_RxBufAccessNoNest();

        /* Copy the DLC */
        /* FC_VariationPoint_START */
        #if (CANIF_CALIBRATION == STD_ON)
        *(RxBuffPtr_Temp + BufferIdx_u16) = (RxPduCfgPtr->getDlc());
        #else
        /* FC_VariationPoint_END */
        *(RxBuffPtr_Temp + BufferIdx_u16) = (RxPduCfgPtr->Dlc);
        /* FC_VariationPoint_START */
        #endif
        /* FC_VariationPoint_END */

        /* Copy the Data */
        /* FC_VariationPoint_START */
        #if (CANIF_CALIBRATION == STD_ON)
        for(Index_u16 = (BufferIdx_u16 + 1); Index_u16 <= (BufferIdx_u16 + (RxPduCfgPtr->getDlc())); Index_u16++)
        #else
            /* FC_VariationPoint_END */
        for(Index_u16 = (BufferIdx_u16 + 1); Index_u16 <= (BufferIdx_u16 + (RxPduCfgPtr->Dlc)); Index_u16++)
            /* FC_VariationPoint_START */
        #endif
            /* FC_VariationPoint_END */
        {
            *(RxBuffPtr_Temp + Index_u16) = *CanSduPtr;
            CanSduPtr++;
        }

        /* Leave Critical Section */
        SchM_Exit_CanIf_RxBufAccessNoNest();
    }
}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

/**********************************************************************************************************************/
/* Function name    : CanIf_ReadRxBuffer                                                                              */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_ReadRxBuffer(
                                                    P2VAR (PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr,
                                                    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, AUTOMATIC) RxPduCfgPtr
                                                    )                                                                 */
/* Description      : Service called by CanIf function CanIf_ReadRxPduData() to read data from the receive buffer.    */
/* Parameter        : PduInfoPtr, RxPduCfgPtr                                                                         */
/* Return value     : None                                                                                            */
/**********************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_ReadRxBuffer(
                                            P2VAR (PduInfoType, AUTOMATIC, CANIF_APPL_CONST) PduInfoPtr,
                                            P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CFG_CONST) RxPduCfgPtr
                                         )
{
    /* Pointer to data */
    P2VAR(uint8, AUTOMATIC, AUTOMATIC) PduData_p;

    /* To store the offset of Rx Buffer in RAM */
    VAR(uint16_least, AUTOMATIC) BufferIdx_u16;

    /* Byte position in the Rx buffer */
    VAR(uint16_least, AUTOMATIC) Index_u16;

    /*Tx-buffer pointer*/
    P2VAR(uint8, AUTOMATIC, AUTOMATIC)RxBuffPtr_Temp;


    /*For PRE-COMPILE*/
#if(CANIF_VARIANT_INFO ==1)
    RxBuffPtr_Temp = CanIf_RxBuffer_0;

    /*For POST-BUILD*/
#else
    RxBuffPtr_Temp = CanIf_ConfigSetPtr->RxBufferPtr;
    #endif/*CANIF_VARIANT_INFO*/


    /* Get the Rx Buffer Offset */
    BufferIdx_u16 = RxPduCfgPtr->RxBufferOffset;

    /* Get the Data Pointer */
    PduData_p = PduInfoPtr->SduDataPtr;

    /* Check if the buffer is allocated */
    if((BufferIdx_u16 != CANIF_MAX_BUFFER_OFFSET) && (RxBuffPtr_Temp != NULL_PTR))
    {
           /*Enter Critical Section */
           SchM_Enter_CanIf_RxBufAccessNoNest();

        /* Copy the Dlc */
        PduInfoPtr->SduLength = *(RxBuffPtr_Temp + BufferIdx_u16);

        /* Copy the data */
        for(Index_u16 = (BufferIdx_u16 + 1); Index_u16 <= (BufferIdx_u16 + PduInfoPtr->SduLength); Index_u16++ )
        {
            *PduData_p = *(RxBuffPtr_Temp + Index_u16);
            PduData_p++;
        }

        /* Leave Critical Section */
        SchM_Exit_CanIf_RxBufAccessNoNest();
    }
}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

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
* AR40.8.0.0; 1     08.07.2013 KHS4KOR
*   CSCRM00525201	[CanTp][CanIf] ComStd should use symbolic name references for 
*   Diagnosis path
*   CSCRM00541941	[CanTp][CanIf AR40]Introduction of null checks for optional 
*   parametres in CanTp_CanIf_Aspects.ext
*   CSCRM00505883	[ComStd][CANIF] Introduction of PostBuildSelectable for 
*   Master/Slave use-case
*   CSCRM00533002	[CanIf] provide getRxHandleNumber(PduName) function in oAW
*   CSCRM00542753	[J1939Tp][CanIf] ComStd should use symbolic name references 
*   for Diagnosis path
*   CSCRM00537048	[CanIf_AR4.0]Bugfix for CanIf_Transmit()
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00525201	[CanTp][CanIf] ComStd should use symbolic name references for 
*   Diagnosis path
*   CSCRM00541941	[CanTp][CanIf AR40]Introduction of null checks for optional 
*   parametres in CanTp_CanIf_Aspects.ext
*   CSCRM00505883	[ComStd][CANIF] Introduction of PostBuildSelectable for 
*   Master/Slave use-case
*   CSCRM00533002	[CanIf] provide getRxHandleNumber(PduName) function in oAW
*   CSCRM00542753	[J1939Tp][CanIf] ComStd should use symbolic name references 
*   for Diagnosis path
*   CSCRM00537048	[CanIf_AR4.0]Bugfix for CanIf_Transmit()
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS modules
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00492400 [CanIf AR40]Update OAW scripts due to discontinuation of CUBEC
*    compatiblity support.
*   CSCRM00409784 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
* 
* $
*********************************************************************************************************
</BASDKey>*/
