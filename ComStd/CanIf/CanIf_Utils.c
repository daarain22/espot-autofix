/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2015 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanIf$
* $Class_____:C$
* $Name______:CanIf_Utils$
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
/*******************************************************************************************************************************************************************/
/* Function name    : CanIf_SearchRxPduId
   Syntax           : FUNC(PduIdType, CANIF_CODE) CanIf_SearchRxPduId(P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CONST) CanIf_RxPduConfigPtr,
                                                                      VAR(PduIdType, AUTOMATIC) CanRxPduId,
                                                                      P2VAR(uint8, AUTOMATIC, CANIF_APPL_CONST) SearchStatusPtr)
 Description      : This function searches for CanRxPduId in the CanIf_RxPduConfigPtr table and returns the index of the searched element.Also, updates the SearchStatusPtr
                    as 0 if search is successful else updates it as 0xFF
 Parameter        : CanIf_RxPduConfigPtr, CanRxPduId, SearchStatusPtr
 Return value     : Index of the searched element in the CanIf_RxPduConfig table

 Notes:
 - This is a Non-AUTOSAR function.
********************************************************************************************************************************************************************/
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(PduIdType, CANIF_CODE) CanIf_SearchRxPduId(P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CONST) CanIf_RxPduConfigPtr,
                                                VAR(uint16, AUTOMATIC) CanIf_Num_Elements,
                                                VAR(PduIdType, AUTOMATIC) CanRxPduId,
                                                P2VAR(uint8, AUTOMATIC, CANIF_APPL_CONST) SearchStatusPtr)
{
    /* Pointer to Rx Pdu configuration */
    P2CONST(CanIf_RxPduConfigType, AUTOMATIC, CANIF_CFG_CONST) RxPduCfg_pcs;

    VAR(PduIdType, AUTOMATIC) index;

    /* Initialize as search failed */
    *SearchStatusPtr = 0xFF;

    for(index = 0; index < CanIf_Num_Elements; index++)
    {
        RxPduCfg_pcs = CanIf_RxPduConfigPtr + index;
        if(RxPduCfg_pcs->RxPduId == CanRxPduId)
        {
            *SearchStatusPtr = 0;
            break;
        }
    }

    return index;

}

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


/************************************************************************************************************/
/* Function name    : CanIf_ReadTxMsgId                                                                     */
/* Syntax           : FUNC(uint32, CANIF_CODE) CanIf_ReadTxMsgId( VAR(uint16,AUTOMATIC) msgHandleTx_u16 )   */
/* Description      : This function is used to get the message identifier configured in message             */
/*                    configuration table (HOH table of CanDriver).                                         */
/* Parameter        : msgHandleTx_u16                                                                       */
/* Return value     : Configured CanID for the given HOH handle                                             */
/************************************************************************************************************/
#if (CANIF_READMSGID_API != STD_OFF)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(uint32, CANIF_CODE) CanIf_ReadTxMsgId( VAR(uint16, AUTOMATIC) msgHandleTx_u16 )
{
    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, CANIF_CFG_CONST) TxPduConfigTable_Temp;

    /* Pointer to Tx Pdu configuration */
    P2CONST(CanIf_TxPduInfo, AUTOMATIC, CANIF_CFG_CONST) TxPduConfig_pcs;

    VAR(CanIf_CanIdType, AUTOMATIC) CanId;

    VAR(PduIdType, AUTOMATIC) index;

    VAR (uint16_least, AUTOMATIC) CanIf_TotalTxPdus;


    CanId = 0;

	#if(CANIF_VARIANT_INFO == 1)
    TxPduConfigTable_Temp = CanIf_TxPduConfig_0;
    CanIf_TotalTxPdus = CANIF_NUM_CANTXPDUIDS_0 + CANIF_NUM_DYNAMIC_CANTXPDUIDS_0;
    #else
    TxPduConfigTable_Temp = CanIf_ConfigSetPtr->TxPduConfig;
    CanIf_TotalTxPdus = (CanIf_ConfigSetPtr->NumCanTxPduId) + (CanIf_ConfigSetPtr->NumDynamicCanTxPduId);
    #endif

    for(index = 0; index < CanIf_TotalTxPdus; index++)
    {
        TxPduConfig_pcs = TxPduConfigTable_Temp + index;
        if( (uint16)(TxPduConfig_pcs->HthRefId) == msgHandleTx_u16 )
        {
            #if (CANIF_CALIBRATION == STD_ON)
            CanId = TxPduConfig_pcs->getCanId();
            #else
            CanId = TxPduConfig_pcs->CanId;
            #endif

            break;
        }
    }

    /* CanIf_CanIdType will be 32-bits if Extended CanID is supported, else it will be 16-bits.
     * But, the caller always wants the MsgId to be returned as 32-bits.
     * So, typecasting to 32-bits before returning. */
    return ( (uint32)CanId );

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif



/************************************************************************************************************/
/* Function name    : CanIf_ReadRxMsgId                                                                     */
/* Syntax           : FUNC(uint32, CANIF_CODE) CanIf_ReadRxMsgId( VAR(uint16,AUTOMATIC) msgHandleRx_u16 )   */
/* Description      : This function is used to get the message identifier configured in message             */
/*                    configuration table (HOH table of CanDriver).                                         */
/* Parameter        : msgHandleRx_u16                                                                       */
/* Return value     : Configured CanID for the given HOH handle                                             */
/************************************************************************************************************/
#if (CANIF_READMSGID_API != STD_OFF)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(uint32, CANIF_CODE) CanIf_ReadRxMsgId( VAR(uint16, AUTOMATIC) msgHandleRx_u16 )
{
    /* Pointer to HRH table */
    P2CONST(CanIf_HrhConfigType, AUTOMATIC, CANIF_CFG_CONST) HrhCfgTable_Temp;

    /* Pointer to HRH configuration */
    P2CONST(CanIf_HrhConfigType, AUTOMATIC, CANIF_CFG_CONST) HrhCfg_pcs;

    VAR(CanIf_CanIdType, AUTOMATIC) CanId;

    VAR(uint16, AUTOMATIC) index;

    VAR(uint16,AUTOMATIC) Num_Hrh_Handles_Temp;


	CanId = 0;

    #if(CANIF_VARIANT_INFO == 1)
    HrhCfgTable_Temp = CanIf_HrhConfig_0;
    Num_Hrh_Handles_Temp = CANIF_NUM_HRH_HANDLES_0;
    #else
    HrhCfgTable_Temp = CanIf_ConfigSetPtr->HrhConfig;
    Num_Hrh_Handles_Temp = CanIf_ConfigSetPtr->NumHrhHandles;
    #endif

    for(index = 0; index < Num_Hrh_Handles_Temp; index++)
    {
        HrhCfg_pcs = HrhCfgTable_Temp + index;
        if( (uint16)(HrhCfg_pcs->CanHardwareObjectHandle) == msgHandleRx_u16 )
        {
            #if (CANIF_CALIBRATION == STD_ON)
			CanId = HrhCfg_pcs->getCanId();
			#else
			CanId = HrhCfg_pcs->CanId;
			#endif
            break;
        }
    }

    /* CanIf_CanIdType will be 32-bits if Extended CanID is supported, else it will be 16-bits.
     * But, the caller always wants the MsgId to be returned as 32-bits.
     * So, typecasting to 32-bits before returning. */
    return ( (uint32)CanId );

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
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
* $
*********************************************************************************************************
</BASDKey>*/
