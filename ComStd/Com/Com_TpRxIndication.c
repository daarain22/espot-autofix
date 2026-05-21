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
 * $Name______:Com_TpRxIndication$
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
 Function name    : Com_TpRxIndication
 Syntax           : void Com_TpRxIndication( PduIdType PduId, NotifResultType Result )
 Description      : By a call to Com_TpRxIndication the AUTOSAR COM module starts the processing of the received large or dynamic length IPDU.
 Parameter        : PduId,Result
 Return value     : Void
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"

FUNC(void, COM_CODE) Com_TpRxIndication( PduIdType PduId, NotifResultType Result )
{

    /* Start: Variable declarations */
    Com_RxIpduConstPtrType RxIPduConstPtr;
    Com_RxIpduRamPtrType RxIPduRamPtr;
    VAR(uint8, AUTOMATIC) ConstByteValue_u8;
    /* End: Variable declarations */

    /* Start: Det */
    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_TpRxIndication, COM_E_UNINIT)

    COM_REPORT_ERROR((PduId >= COM_NUM_RX_IPDU), COMServiceId_TpRxIndication, COM_E_PARAM)
    /* End: Det */

    RxIPduConstPtr = &Com_RxIpdu[PduId];
    RxIPduRamPtr = &Com_RxIpduRam_s[PduId];
    ConstByteValue_u8 = RxIPduConstPtr->rxIPduFields;

    /* Check whether RxPdu flag is set, which will be done in Com_StartOfReception */
        if(Com_GetRamValue(RXIPDU,_LARGEDATAINPROG,RxIPduRamPtr ->RxFlags))
        {
            if(Result == NTFRSLT_OK)
            {
                /*Reset The large pdu Rx flag, to accept new reception*/
                Com_SetRamValue(RXIPDU,_LARGEDATAINPROG,RxIPduRamPtr ->RxFlags,(uint8)COM_RESET);

                /*Set the RxIndication flag*/
                Com_SetRamValue(RXIPDU,_INDICATION,RxIPduRamPtr ->RxFlags,(uint8)COM_SET);

                RxIPduRamPtr->RxIPduLength = RxIPduRamPtr->RxTPIPduLength;

                /* END: Now Copy the Data into the Local IPDU buffer */
                if (Com_GetValue(RXIPDU,_SIGPROC,ConstByteValue_u8) == COM_IMMEDIATE)
                {
                    /* Assign the Address and the length to the Global variable */
                    Com_PduInfo_s[PduId].SduDataPtr = RxIPduConstPtr->BuffPtr;
                    Com_PduInfo_s[PduId].SduLength = RxIPduRamPtr->RxIPduLength;

                    Com_ProcessRxIPdu(PduId,&Com_PduInfo_s[PduId]);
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
