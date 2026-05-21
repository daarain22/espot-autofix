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
* $Name______:CanIf_CancelTransmit$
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


/************************************************************************************************************/
/* Function name    : CanIf_CancelTransmit                                                                        */
/* Syntax           : FUNC(Std_ReturnType, CANIF_CODE) CanIf_Transmit(VAR(PduIdType,AUTOMATIC) CanTxPduId)   */
/* Description      : This is a dummy API introduced for interface compatibility. This is
 *                    called by PduR to achieve bus agnostic behavior                               */
/* Parameter        : CanTxPduId                                                          */
/* Return value     : Always E_OK                                                                   */
/************************************************************************************************************/
#if (STD_ON == CANIF_PUBLIC_CANCEL_TRANSMIT_SUPPORT)

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_CancelTransmit(
                                                    VAR(PduIdType,AUTOMATIC) CanTxPduId

                                               )
{


#if (1 == CANIF_VARIANT_INFO)

     /* If CanTxPduId is invalid, report to DET and return E_OK*/
    if(CanTxPduId >= (CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0))
    {
        Det_ReportError((CANIF_MODULE_ID), (CANIF_INSTANCE_ID), (CANIF_CANCELTRANSMIT_SID), (CANIF_E_INVALID_TXPDUID));

    }


#else


   /* First check if the parametre passed ie the Tx-PduId is a valid one or not. This check is required to avoid "Fencepost error"
     * in CanIf_TxPduId_CustId_LUT[][]*/
    if(CanTxPduId < CANIF_NUM_CUSTID_ENTRIES)
    {
        /* If valid, get the Cust Id and put it in 'CanTxPduId'.
         * Cust Id is required since the CanIf_TxPduConfig[] is arranged as per CustId*/
        CanTxPduId = CanIf_TxPduId_CustId_LUT[CanTxPduId][CanIf_ActiveCfgSet];

        /*Report DET if the CustId  = CANIF_TOTAL_TXPDUS, since it means the Tx-Pdu is
         * not present in the active configset*/
        if(CanTxPduId == CANIF_TOTAL_TXPDUS)
        {
             /* If CanTxPduId is invalid, report to DET and return E_OK*/
            Det_ReportError((CANIF_MODULE_ID), (CANIF_INSTANCE_ID), (CANIF_CANCELTRANSMIT_SID), (CANIF_E_INVALID_TXPDUID));

        }

    }
    else
    {
        /* If CanTxPduId is invalid, report to DET and return E_OK*/
        Det_ReportError((CANIF_MODULE_ID), (CANIF_INSTANCE_ID), (CANIF_CANCELTRANSMIT_SID), (CANIF_E_INVALID_TXPDUID));


    }
#endif

    /*Always return E_OK*/
    return E_OK;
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
* AR40.9.0.0; 0     28.08.2013 KHS4KOR
*   CSCRM00515863 [CanIfAR4.0]Transmit cancellation
* 
* $
*********************************************************************************************************
</BASDKey>*/
