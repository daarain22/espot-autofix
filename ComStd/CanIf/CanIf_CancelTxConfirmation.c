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
* $Name______:CanIf_CancelTxConfirmation$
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
/* Function name    : CanIf_CancelTxConfirmation                                                                          */
/* Syntax           : FUNC(void, CANIF_CODE) CanIf_CancelTxConfirmation(
                                                                      P2CONST(Can_PduType,AUTOMATIC,CANIF_APPL_CONST) PduInfoPtr
                                                                       )                                                  */
/* Description      : This service is called by the CAN driver after a previous request for cancellation of a
                      pending L-PDU transmit request was successfully performed.                                                                                      */
/* Parameter        : PduInfoPtr                                                                                    */
/* Return value     : None                                                                                          */
/********************************************************************************************************************/

#if (CANIF_TRANSMIT_CANCELLATION != STD_OFF)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_CancelTxConfirmation(
                                                  P2CONST(Can_PduType,AUTOMATIC,CANIF_APPL_CONST) PduInfoPtr
                                                 )
{
    VAR(PduIdType,AUTOMATIC) CanTxPduId;
    /* Local pointer to Can Tx Buffer */
    P2VAR(uint8,AUTOMATIC,AUTOMATIC) TxBufferPtr_Temp;
    VAR(uint8,AUTOMATIC) StartIdx;
    VAR(uint8,AUTOMATIC) EndIdx;
    VAR(uint8_least,AUTOMATIC) PduIdx;
    VAR(uint16_least,AUTOMATIC) LoopIdx;
    VAR(uint16,AUTOMATIC) BufferIdx;
    VAR(uint16,AUTOMATIC) BufferEndIdx;

    VAR(Can_PduType,AUTOMATIC) PduInfo;
    VAR(Can_ReturnType,AUTOMATIC) Status;
    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPduId;

    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, AUTOMATIC) TxPduConfig_pcs;
    P2VAR(boolean, AUTOMATIC, AUTOMATIC) TxBuffAllocPtr_Temp;

    /* Pointer to Data and DLC */
    VAR(PduInfoType, AUTOMATIC) PduInfo_Temp;

    /*To hold the local copy of CanIf_TxBufferAllocated[]*/
    VAR(boolean,AUTOMATIC) TxBuffStatus_Temp;

    /*For PRE-COMPILE*/
    #if(CANIF_VARIANT_INFO == 1)
    TxBufferPtr_Temp = CanIf_TxBuffer_0;
    TxPduConfig_pcs = CanIf_TxPduConfig_0;
    CanIf_TotalTxPduId = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;
    TxBuffAllocPtr_Temp = CanIf_TxBufferAllocated_0;
    /*Get the 'CanTxPduId'*/
    CanTxPduId = PduInfoPtr->swPduHandle;

    #else
    TxBufferPtr_Temp = CanIf_ConfigSetPtr->TxBufferPtr;
    TxPduConfig_pcs = CanIf_ConfigSetPtr->TxPduConfig;
    CanIf_TotalTxPduId = CanIf_ConfigSetPtr->NumCanTxPduId + CanIf_ConfigSetPtr->NumDynamicCanTxPduId;
    TxBuffAllocPtr_Temp = CanIf_ConfigSetPtr->TxBufferAllocPtr;

    /*Get the CustId from 'CanTxPduId'*/
    CanTxPduId = PduInfoPtr->swPduHandle;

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
        /*Else return*/
        return;
    }

    #endif



    CANIF_DET_REPORT_ERROR(PduInfoPtr == NULL_PTR,CANIF_CANCEL_TX_CONFIRMATION_SID,CANIF_E_PARAM_POINTER)

    /* If CAN Interface is uninitialized, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((CanIf_Init_Flag == FALSE), CANIF_CANCEL_TX_CONFIRMATION_SID, CANIF_E_UNINIT)

    /* If CanTxPduId is invalid, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((CanTxPduId >= CanIf_TotalTxPduId),CANIF_CANCEL_TX_CONFIRMATION_SID, CANIF_E_PARAM_LPDU)


    /* Check if the PDU belongs to a basic CAN HTH
     * Also first ensure that the pointer to TX-buffer and Tx-buffer flag is NOT null*/
    if (((TxPduConfig_pcs +CanTxPduId)->StartIdx != CANIF_MAX_PDU_INDEX) &&
        (TxBufferPtr_Temp != NULL_PTR) &&
        (TxBuffAllocPtr_Temp != NULL_PTR)
       )
    {
        /*Enter Critical Section */
        SchM_Enter_CanIf_TxBufAccessNoNest();

        /*Make local copy of *(TxBuffAllocPtr_Temp + CanTxPduId)*/
        TxBuffStatus_Temp = *(TxBuffAllocPtr_Temp + CanTxPduId);

        /* Leave Critical Section */
        SchM_Exit_CanIf_TxBufAccessNoNest();


        /*Check if the Tx-Buffer is free */
        if (TxBuffStatus_Temp == FALSE)
        {
            /*Copy the data pointer  */
            PduInfo_Temp.SduDataPtr = PduInfoPtr->sdu;

            /*Copy the length Pdu Length*/
            PduInfo_Temp.SduLength =  (PduLengthType) PduInfoPtr->length;

            /*Write the data into the Tx-buffer*/
            CanIf_WriteTxBuffer( CanTxPduId, &(PduInfo_Temp));

        }

        /* Get the list of Pdus whose buffers has to be checked */
        /*Until here, 'CanTxPduId' passed to this function is the CustId (POST-BUILD).*/
        StartIdx = (TxPduConfig_pcs +CanTxPduId)->StartIdx;
        EndIdx = (TxPduConfig_pcs +CanTxPduId)->EndIdx;

        /* Search for pending transmission in all Pdus allocated to the corresponding Hth
         * 'PduIdx' is also based on Cust Id*/
        for(PduIdx = StartIdx; PduIdx <= EndIdx; PduIdx++)
        {
            /*Enter Critical Section */
            SchM_Enter_CanIf_TxBufAccessNoNest();

            /*Make local copy of *(TxBuffAllocPtr_Temp +PduIdx) before using it*/
            TxBuffStatus_Temp = *(TxBuffAllocPtr_Temp +PduIdx);

            /* Leave Critical Section */
            SchM_Exit_CanIf_TxBufAccessNoNest();

            /* Check if buffer is allocated */
            if(TxBuffStatus_Temp != FALSE)
            {
                /* Initialise pointer to pending Tx PDU configuration
                 * Get the pointer by using the base address of Tx-Pdu config*/
                #if(CANIF_VARIANT_INFO == 1)
                TxPduConfig_pcs = (CanIf_TxPduConfig_0) + PduIdx;
                #else
                TxPduConfig_pcs = (CanIf_ConfigSetPtr->TxPduConfig) + PduIdx;
                #endif

                /* Get the buffer index */
                BufferIdx = TxPduConfig_pcs->TxBufferOffset;

                /* Pointer to CanIf_TxBuffer_0
                 * Get the base address again, since we are in a loop.*/
                #if (CANIF_VARIANT_INFO == 1)
                TxBufferPtr_Temp = CanIf_TxBuffer_0 + BufferIdx;
                #else
                TxBufferPtr_Temp = (CanIf_ConfigSetPtr->TxBufferPtr) + BufferIdx;
                #endif

                /*Enter Critical Section */
                SchM_Enter_CanIf_TxBufAccessNoNest();

                /* Copy the DLC into the local buffer */
                PduInfo.length = *(TxBufferPtr_Temp);

                /* Calculate the end of the buffer */
                BufferEndIdx = BufferIdx + *(TxBufferPtr_Temp);

                /* Increment the buffer pointer to copy data pointer */
                TxBufferPtr_Temp++;

                /* Copy the data pointer */
                PduInfo.sdu =TxBufferPtr_Temp;

                /* Leave Critical Section */
                SchM_Exit_CanIf_TxBufAccessNoNest();


                /* Copy the CanIfTxPduId */
                PduInfo.swPduHandle = TxPduConfig_pcs->CanTxPduId;


                /* Copy the CanId */
                /* FC_VariationPoint_START */
                #if (CANIF_CALIBRATION == STD_ON)
                PduInfo.id = (Can_IdType)((TxPduConfig_pcs->getCanId()));
                #else
                /* FC_VariationPoint_END */
                PduInfo.id = (Can_IdType)((TxPduConfig_pcs->CanId));
                /* FC_VariationPoint_START */
                #endif

                /* FC_VariationPoint_END */
                /* Pending L-PDUs in the transmit buffers with the highest priority order are sent via Can_Write() */
                Status = Can_Write(TxPduConfig_pcs->HthRefId, &PduInfo);

                if(Status == E_OK)
                {

                    #if(CANIF_VARIANT_INFO ==1)
                    TxBufferPtr_Temp = CanIf_TxBuffer_0 + BufferIdx;
                    #else
                    TxBufferPtr_Temp = (CanIf_ConfigSetPtr->TxBufferPtr) + BufferIdx;
                    #endif


                    /*Enter Critical Section */
                    SchM_Enter_CanIf_TxBufAccessNoNest();

                    /* The L-PDU pending for transmission is removed from the transmission buffer */
                    for(LoopIdx = (BufferIdx); LoopIdx <= BufferEndIdx; LoopIdx++)
                    {
                        /* Delete the L-Pdu from the Tx buffer */
                        *(TxBufferPtr_Temp) = 0;

                        /* Increment the buffer pointer to clear the next data */
                        TxBufferPtr_Temp++;
                    }
                    /* Reset the buffer allocation status as free */
                    *(TxBuffAllocPtr_Temp+PduIdx) = FALSE;

                    /* Leave Critical Section */
                    SchM_Exit_CanIf_TxBufAccessNoNest();
                }

                /*Break statement is used so that only the highest priority Pdu is transmitted here*/
                break;

            }/* End of if(CanIf_TxBufferAllocated_0[PduIdx] != FALSE) */

        }/* End of for loop */

    }/* End of if(TxPduConfig_pcs->StartIdx != CANIF_MAX_PDU_INDEX) */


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
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00823532;CSCRM00782054;CSCRM00774551;CSCRM00797886;CSCRM00835835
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
* AR40.6.0.0; 1     01.01.2013 MOR5COB
*   MISRA changes
* 
* AR40.6.0.0; 0     31.12.2012 MOR5COB
*   MISRA warnings removed
* 
* AR40.4.0.0; 2     29.06.2012 KNA1COB
*   BSWMD update
*   Schm Section update
* 
* $
*********************************************************************************************************
</BASDKey>*/
