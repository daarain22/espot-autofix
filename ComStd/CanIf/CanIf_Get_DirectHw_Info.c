/* FC_FileVariationPoint_START */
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
* $Name______:CanIf_Get_DirectHw_Info$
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
/****************************************************************************************************************************************/
/* Function name    : CanIf_Get_DirectHw_Info                                                                        */
/* Syntax           : FUNC(Std_ReturnType, CANIF_CODE) CanIf_Get_DirectHw_Info (VAR(PduIdType, AUTOMATIC) CanTxPduId,
                                                                 P2VAR(rba_CanDirectHWInfo_o, AUTOMATIC, CANIF_APPL_DATA) hw_info_po
                                                                )   */
/* Description      : This function returns the needed info for the HW direct access to CAN.
                      Extract the PDU handle from CanIf configuration structure (variant dependent)
                      Then call rba_Can_Get_DirectHw_Info() to fill further information in the info structure.   */
/* Parameter        : CanTxPduId, hw_info_pco                                                                */
/* Return value     : E_OK / E_NOT_OK                                                                       */
/****************************************************************************************************************************************/

#if (CANIF_DIRECT_HW_WRITE == STD_ON)

#define CANIF_START_SEC_CODE_FAST
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_Get_DirectHw_Info (VAR(PduIdType, AUTOMATIC) CanTxPduId,
                                                          P2VAR(rba_CanDirectHWInfo_o, AUTOMATIC, CANIF_APPL_DATA) hw_info_po

                                                                )
{
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, CANIF_CFG_CONST) TxPduConfig_Temp;

    VAR(Can_PduType,AUTOMATIC) PduInfo_Write;
    VAR(Std_ReturnType,AUTOMATIC) Status;
    /* FC_VariationPoint_START */
   #if (CANIF_DYNAMIC_ID != STD_OFF)
    /* FC_VariationPoint_END */
    P2VAR(uint32,AUTOMATIC,AUTOMATIC) DynIdPtr_Temp;
   #endif

    /*Initialise the return value*/
    Status = E_NOT_OK;

   #if(CANIF_VARIANT_INFO == 1)
    TxPduConfig_Temp = CanIf_TxPduConfig_0;
    /* FC_VariationPoint_START */
        #if (CANIF_DYNAMIC_ID != STD_OFF)
        /* FC_VariationPoint_END */
        DynIdPtr_Temp = CanIf_Dynamic_CanTxPdu_CanId_0;
        #endif

    #else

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
    /* FC_VariationPoint_START */
    #if (CANIF_DYNAMIC_ID != STD_OFF)
     /* FC_VariationPoint_END */
    DynIdPtr_Temp = CanIf_ConfigSetPtr->DynTxIdPtr;
    #endif

   #endif

   #if(CANIF_VARIANT_INFO == 1)
    TxPduConfig_Temp = (CanIf_TxPduConfig_0 + CanTxPduId);
    #else
    TxPduConfig_Temp = ((CanIf_ConfigSetPtr->TxPduConfig) + CanTxPduId);
   #endif

   /*Get the L-PDU handle info from TxPduInfo*/
    hw_info_po->swPduHandle = TxPduConfig_Temp->CanTxPduId;
    hw_info_po->Handle_uo = TxPduConfig_Temp->HthRefId;

    /* Get the Sdu Handle*/
    PduInfo_Write.swPduHandle = hw_info_po->swPduHandle;

    #if (CANIF_DYNAMIC_ID != STD_OFF)
    /* Check if the CanTxPduId is configured as Dynamic */
    if((TxPduConfig_Temp->CanTxPduIdType != CANIF_STATIC) && (DynIdPtr_Temp != NULL_PTR))
    {
        PduInfo_Write.id = (Can_IdType)*(DynIdPtr_Temp + (TxPduConfig_Temp->CanTxPduIdType));
    }
    else
    #endif
    {
        /* Get the CAN ID from Can Tx pdu info to outgoing CAN Message structure */
        #if (CANIF_CALIBRATION == STD_ON)
            PduInfo_Write.id = (Can_IdType)((TxPduConfig_Temp->getCanId()));
        #else
            PduInfo_Write.id = (Can_IdType)((TxPduConfig_Temp->CanId));
        #endif
    }

    /*Call rba_Can_Get_DirectHw_Info()*/
    Status = rba_Can_Get_DirectHw_Info(TxPduConfig_Temp->HthRefId, &PduInfo_Write, hw_info_po);

    return (Status);
}
#define CANIF_STOP_SEC_CODE_FAST
#include "CanIf_MemMap.h"

#endif

/* FC_FileVariationPoint_END */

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
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788996	[ComStd][CanIf] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00778731	[CanIf] Add validation check for PduLength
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
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
