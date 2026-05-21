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
 * $Name______:Com_CopyRxData$
 * $Variant___:AR40.18.0.0$
 * $Revision__:0$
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
 Function name    : Com_CopyRxData
 Syntax           : BufReq_ReturnType Com_CopyRxData( PduIdType PduId, const PduInfoType* PduInfoPointer, PduLengthType* RxBufferSizePtr )
 Description      : Called once upon reception of each segment. Within this call, the received data is copied to the
                    receive TP buffer. The API should only be called with an SduLength greater 0 if the RxBufferSizePtr
                    returned by the previous API call indicates sufficient receive buffer (SduLength = RxBufferSizePtr).
                    The function must only be called if the connection has been accepted by an initial call to
                    Com_StartOfReception.
 Parameter        : PduId,PduInfoPointer,RxBufferSizePtr(out)
 Return value     : BufReq_ReturnType
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/* MISRA RULE 16.7 VIOLATION: A pointer parameter in a function prototype should be declared as pointer to const if the pointer is not used to modify the addressed object.
 But AUTOSAR SWS specification signature is as below, Hence suppressed */
FUNC(BufReq_ReturnType, COM_CODE) Com_CopyRxData( PduIdType PduId, PduInfoType* PduInfoPointer, PduLengthType* RxBufferSizePtr )
{

    /* Start: Variable declarations */
    Com_RxIpduConstPtrType RxIPduConstPtr;
    Com_RxIpduRamPtrType RxIPduRamPtr;
    VAR(BufReq_ReturnType, AUTOMATIC) return_value;
    /* End: Variable declarations */

    /* Start: Det */
    COM_REPORT_ERROR3((Com_Uninit_Flag == COM_UNINIT), COMServiceId_CopyRxData, COM_E_UNINIT)

    COM_REPORT_ERROR3((PduId >= COM_NUM_RX_IPDU), COMServiceId_CopyRxData, COM_E_PARAM)

    COM_REPORT_ERROR3((PduInfoPointer == NULL_PTR), COMServiceId_CopyRxData, COM_E_PARAM_POINTER)
    /* End: Det */

    RxIPduConstPtr = &Com_RxIpdu[PduId];
    RxIPduRamPtr = &Com_RxIpduRam_s[PduId];
    return_value = BUFREQ_OK;

    /* Check whether RxPdu flag is set, which will be done in Com_StartOfReception */
        if(Com_GetRamValue(RXIPDU,_LARGEDATAINPROG,RxIPduRamPtr->RxFlags))
        {
            /* Check whether the requested length fits the Ipdu */
            /* This check is to protect from RAM corruption when TP recieves more than what was expected */
            if((RxIPduRamPtr->RxTPIPduLength + PduInfoPointer->SduLength) <= RxIPduConstPtr->Size)
            {
                /*Check if the requested length is a non-zero value*/
                if(PduInfoPointer->SduLength != 0)
                {
                    /* Now Copy the Data into the IPDU buffer */
                     Com_ByteCopy((RxIPduConstPtr->BuffPtr + RxIPduRamPtr->RxTPIPduLength),(uint8*)(PduInfoPointer ->SduDataPtr),PduInfoPointer->SduLength);
                     RxIPduRamPtr->RxTPIPduLength += PduInfoPointer->SduLength ;
                }
                    /* Update the out parameter with the remaining buffer length */
                    *RxBufferSizePtr = RxIPduConstPtr->Size - RxIPduRamPtr->RxTPIPduLength;

            } /* if((RxIPduRamPtr->RxTPIPduLength + PduInfoPointer->SduLength) <= RxIPduConstPtr->Size) */
            else
            {
                /* If the TP request more than the available RxBuffer size */
                return_value = BUFREQ_E_OVFL;
            }

        }/* if(Com_GetRamValue(RXIPDU,_LARGEDATAINPROG,RxIPduRamPtr->RxFlags)) */

        else
        {
            /*This flag(_LARGEDATAINPROG) will be reset, when IpduGroup is stopped
             * Hence no explicit check for IpduGroup is required*/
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
 * AR40.18.0.0; 0     15.07.2015 BSH4KOR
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
