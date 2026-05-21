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
 * $Name______:Com_TpTxConfirmation$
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
 Function name    : Com_TpTxConfirmation
 Syntax           : void Com_TpTxConfirmation( PduIdType PduId, NotifResultType Result )
 Description      : This function is called by the PduR after a large I-PDU has been transmitted via the transport protocol on its network.
 Parameter        : PduId,Result
 Return value     : Void
 ***************************************************************************************************/

#define COM_START_SEC_CODE
#include "Com_MemMap.h"

FUNC(void, COM_CODE) Com_TpTxConfirmation( PduIdType PduId, NotifResultType Result )
{

    /* Start: Variable declarations */
    Com_TxIpduConstPtrType TxIPduConstPtr;
    Com_TxIpduRamPtrType TxIPduRamPtr;
    /* End: Variable declarations */

    /* Start: Det */
    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_TpTxConfirmation, COM_E_UNINIT)

    COM_REPORT_ERROR((PduId >= COM_NUM_TX_IPDU), COMServiceId_TpTxConfirmation, COM_E_PARAM)
    /* End: Det */

    TxIPduConstPtr = &Com_TxIpdu[PduId];
    TxIPduRamPtr = &Com_TxIpduRam_s[PduId];

    if(COM_CheckTxIPduStatus(PduId))
    {
        /* Check whether the large data pdu flag has been set */
        if(Com_GetRamValue(TXIPDU,_LARGEDATAINPROG,TxIPduRamPtr->Com_TxFlags))
        {
            Com_SetRamValue(TXIPDU,_LARGEDATAINPROG,TxIPduRamPtr->Com_TxFlags,(uint8)COM_RESET);

            if(Result == NTFRSLT_OK)
            {

                /* Call the internal function Com_ProcessTxConfirmation, to process this TxConfirmation */
                Com_ProcessTxConfirmation(PduId);

            }
        }
    }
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
