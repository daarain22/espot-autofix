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
 * $Namespace_:\Comp\Com$
 * $Class_____:C$
 * $Name______:Com_CopyTxData$
 * $Variant___:AR40.18.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"

#ifdef COM_TP_IPDUTYPE

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_CopyTxData
 Syntax           : BufReq_ReturnType Com_CopyTxData( PduIdType PduId, PduInfoType* PduInfoPtr, RetryInfoType* RetryInfoPtr, PduLengthType* TxDataCntPtr )
 Description      : At invocation of Com_CopyTxData the AUTOSAR COM module copies the re-quested transmit data of the
                    large IPDU with ID PduId from its internal transmit buffer to the location specified by the PduInfoPtr.
                    The function Com_CopyTxData also calculates and sets the TxDataCntPtr to the amount of remaining
                    bytes for the transmission of this large I-PDU. When TpDataState is TP_DATARETRY,
                    Com_CopyTxData copies previously transmitted data again.
 Parameter        : PduId,PduInfoPtr,RetryInfoPtr,TxDataCntPtr(out)
 Return value     : BufReq_ReturnType
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/* MISRA RULE 16.7 VIOLATION: A pointer parameter in a function prototype should be declared as pointer to const if the pointer is not used to modify the addressed object.
 But AUTOSAR SWS specification signature is as below, Hence suppressed */
FUNC(BufReq_ReturnType, COM_CODE) Com_CopyTxData( PduIdType PduId, PduInfoType* PduInfoPtr, RetryInfoType* RetryInfoPtr, PduLengthType* TxDataCntPtr )
{
    Com_TxIpduConstPtrType TxIPduConstPtr;      /* Local pointer to the Tx ipdu static configuration */
    Com_TxIpduRamPtrType TxIpduRamPtr;          /* Local pointer to the Tx ipdu status structure */
    VAR(BufReq_ReturnType, AUTOMATIC) return_value;

    /* Start: Det */
    COM_REPORT_ERROR3((Com_Uninit_Flag == COM_UNINIT), COMServiceId_CopyTxData, COM_E_UNINIT)

    COM_REPORT_ERROR3((PduId >= COM_NUM_TX_IPDU), COMServiceId_CopyTxData, COM_E_PARAM)

    COM_REPORT_ERROR3((PduInfoPtr == NULL_PTR), COMServiceId_CopyTxData, COM_E_PARAM_POINTER)
    /* End: Det */

    TxIPduConstPtr = &Com_TxIpdu[PduId];
    TxIpduRamPtr = &Com_TxIpduRam_s[PduId];
    return_value = BUFREQ_OK;

    /*Currently Retransmission feature is not supported*/
    (void)RetryInfoPtr;

    if(COM_CheckTxIPduStatus(PduId))
    {
        /* Check whether the large data pdu flag has been set */
        if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags))
        {
            /* Ensure that this is not query request */
            if(PduInfoPtr->SduLength != 0)
            {
                /* Requested length should be less than the PduLength */
                if((PduInfoPtr->SduLength + TxIpduRamPtr->TxTPIPduLength) <= Com_PduInfo_s[PduId].SduLength)
                {

                    /* Now Copy the Data from the IPDU buffer to SduDataPointer */
                    Com_ByteCopy((uint8*)(PduInfoPtr ->SduDataPtr),(TxIPduConstPtr->BuffPtr + TxIpduRamPtr->TxTPIPduLength),PduInfoPtr->SduLength);

                    /* Keep track of how many bytes of data has been copied into the lower layer buffer,
                     * which is used as an offset for Ipdu buffer */
                    TxIpduRamPtr->TxTPIPduLength += PduInfoPtr->SduLength;

                    /* Update the out parameter TxDataCntPtr, with the number of bytes remaining */
                    *TxDataCntPtr = Com_PduInfo_s[PduId].SduLength - TxIpduRamPtr->TxTPIPduLength;

                }
                else
                {
                    return_value = BUFREQ_E_NOT_OK;
                }
            }
            else
            {
                /* Update the out parameter TxDataCntPtr, with the number of bytes remaining */
                *TxDataCntPtr = Com_PduInfo_s[PduId].SduLength - TxIpduRamPtr->TxTPIPduLength;
            }

        }
        else
        {
            return_value = BUFREQ_E_NOT_OK;
        }

    }
    else
    {
        return_value = BUFREQ_E_NOT_OK;
    }

    return return_value;

}

#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif /* COM_TP_IPDUTYPE */

/*<BASDKey>
 *********************************************************************************************************
 * $History___:
 * 
 * AR40.18.0.0; 1     15.07.2015 BSH4KOR
 *   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM
 *   00882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM00910
 *   219;CSCRM00938201
 * 
 * AR40.18.0.0; 0     10.07.2015 BSH4KOR
 *   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM
 *   00882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM00910
 *   219;CSCRM00938201
 * 
 * AR40.17.2.0; 0     15.06.2015 BSH4KOR
 *   CSCRM00514070;CSCRM00892826;CSCRM00882158;CSCRM00878614;CSCRM00874884;CSCRM
 *   00880573
 * 
 * AR40.17.1.0; 0     15.05.2015 BSH4KOR
 *   CSCRM00848828;CSCRM00874858;CSCRM00857403
 * 
 * $
 *********************************************************************************************************
</BASDKey>*/
