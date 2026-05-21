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
 * $Name______:Com_StartOfReception$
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
 Function name    : Com_StartOfReception
 Syntax           : BufReq_ReturnType Com_StartOfReception( PduIdType ComRxPduId, PduInfoType* TpSduInfoPtr, PduLengthType TpSduLength, PduLengthType* RxBufferSizePtr )
 Description      : Com_StartOfReception initiates reception of the TP I-PDU with ID ComRxPduId. It returns the size of the internal receive buffer for the I-PDU via RxBufferSizePtr.
 Parameter        : ComRxPduId,TpSduInfoPtr,TpSduLength,RxBufferSizePtr(out)
 Return value     : BufReq_ReturnType
 ***************************************************************************************************/

#define COM_START_SEC_CODE
#include "Com_MemMap.h"

FUNC(BufReq_ReturnType, COM_CODE) Com_StartOfReception(PduIdType ComRxPduId, PduInfoType* TpSduInfoPtr, PduLengthType TpSduLength, PduLengthType* RxBufferSizePtr )
{

    /* Start: Variable declarations */
    Com_RxIpduConstPtrType RxIPduConstPtr;
    Com_RxIpduRamPtrType RxIPduRamPtr;
    VAR(BufReq_ReturnType, AUTOMATIC) return_value;
    /* End: Variable declarations */

    /* Start: Det */
    COM_REPORT_ERROR3((Com_Uninit_Flag == COM_UNINIT), COMServiceId_StartOfReception, COM_E_UNINIT)

    COM_REPORT_ERROR3((ComRxPduId >= COM_NUM_RX_IPDU), COMServiceId_StartOfReception, COM_E_PARAM)
    /* End: Det */

    RxIPduConstPtr = &Com_RxIpdu[ComRxPduId];
    RxIPduRamPtr = &Com_RxIpduRam_s[ComRxPduId];
    return_value = BUFREQ_OK;

    /* Check if the Ipdu group containing this IPDU is started */
    if(COM_CheckRxIPduStatus(ComRxPduId))
    {
        /* Check if the reception requests fits Ipdu size,
         * else return overflow as we cannot accomodate this */
        if(TpSduLength <= RxIPduConstPtr->Size)
        {
            /* As all the checks are passed, then we accept this reception and
             * set flag which will be monitored in CopyRxData calls */
            Com_SetRamValue(RXIPDU,_LARGEDATAINPROG,RxIPduRamPtr ->RxFlags,(uint8)COM_SET);
            /* Initialise the received length RAM variable to zero here,
             * This length variable will be incremented in the Com_CopyRxData API */
            RxIPduRamPtr->RxTPIPduLength = 0;

            /* Update the TP with Ipdu size for buffer size out parameter */
           *RxBufferSizePtr = RxIPduConstPtr->Size;
        }
        else
        {
            return_value = BUFREQ_E_OVFL;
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
