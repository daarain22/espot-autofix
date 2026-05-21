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
* $Namespace_:\Comp\PduR$
* $Class_____:C$
* $Name______:PduR_InvalidId_Tp$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Functions to be invoked when an invalid ID is encountered.
 */

#include "IPduR.h"
/* Include appropriate header files to declare the
 * prototypes with which we must comply
 */
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_invId_TpCopyRxData
 *            Functions to be invoked when an invalid ID is encountered
 *
 * \param           PduIdType Id:     ID of L-PDU that has been received.
 *                  PduLengthType len:length identifies the overall number of bytes to be received.
 *                  PduR_TpRxPduInfoPtrPtr ptr: Pointer to pointer to PduInfoStructure containing SDU data pointer and
 *                                              SDU length of a receive buffer.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

/* MISRA RULE 81 VIOLATION: AUTOSAR specifies that pointer should be a P2VAR as it can be changed during run time*/
FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_invId_TpCopyRxData(VAR(PduIdType, AUTOMATIC) id,
                                                                PduR_TpTxPduInfoPtr ptr,
                                                                P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr)
{
    /* ptr = ptr;Introduced for MISRA sake. Will be removed by Optimiser anyway */
    /* MISRA 3673 warning :The object addressed by the pointer parameter  is not modified and so the pointer could be of type 'pointer to const'.*/
    /* to remove warning */
    (void)id;
    (void)ptr;
    (void)bufferSizePtr;

    /* nothing - DET not enabled */
    return BUFREQ_E_NOT_OK;
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_invId_TpCopyRxData
 *            Functions to be invoked when an invalid ID is encountered
 *
 * \param           PduIdType Id:     ID of L-PDU that has been received.
 *                  PduLengthType len:length identifies the overall number of bytes to be received.
 *                  PduR_TpRxPduInfoPtrPtr ptr: Pointer to pointer to PduInfoStructure containing SDU data pointer and
 *                                              SDU length of a receive buffer.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

/* MISRA RULE 81 VIOLATION: AUTOSAR specifies that pointer should be a P2VAR as it can be changed during run time*/
FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_invId_TpStartOfReception(VAR(PduIdType, AUTOMATIC) id,
                                                                    VAR(PduLengthType, AUTOMATIC) TpSduLength,
                                                                    P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr)
{
    /* ptr = ptr;Introduced for MISRA sake. Will be removed by Optimiser anyway */
    /* MISRA 3673 warning :The object addressed by the pointer parameter  is not modified and so the pointer could be of type 'pointer to const'.*/
    /* to remove warning */
    (void)id;
    (void)TpSduLength;
    (void)bufferSizePtr;

    /* nothing - DET not enabled */
    return BUFREQ_E_NOT_OK;
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_invId_TpRxIndication
 *            Functions to be invoked when an invalid ID is encountered
 *
 * \param           PduIdType Id:     ID of L-PDU that has been received.
 *                  NotifResultType  result - Result of the TP reception.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( void, PDUR_CODE ) PduR_invId_TpRxIndication(VAR(PduIdType, AUTOMATIC) id,
                                                  VAR(NotifResultType, AUTOMATIC) result)
{
    /* nothing - DET not enabled */
    /* to remove MISRA warning */
    (void)id;
    (void)result;

}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 **************************************************************************************************
 * PduR_invId_TpCopyTxData
 *      Functions to be invoked when an invalid ID is encountered.
 *
 * \param(In)       PduIdType id                    :ID of CAN N-PDU to be transmitted
 *                  PduR_TpTxPduInfoPtr ptr         :Pointer to PduInfoStructure containing SDU data pointer and
 *                                                   SDU length of a transmit buffer.
 *                  RetryInfoType retry             :This parameter is used to retransmit data because
 *                                                   problems occurred in transmitting it the last time.
 *                                                   If the I-PDU is transmitted from a local module (e.g. DCM)
 *                                                   the PDU router module will just forward the parameter value
 *                                                   without check. If the I-PDU is gatewayed from another bus
 *                                                   the PDU Router module will make the following interpretation:
 *                                                   If the transmitted TP I-PDU does not support the retry feature
 *                                                   a NULL_PTR can be provided. Alternatively TpDataState can
 *                                                   indicate TP_NORETRY. Both indicate that the copied transmit
 *                                                   data can be removed from the buffer after it has been copied.
 *                                                   If the retry feature is used by the Tx I-PDU, RetryInfoPtr must
 *                                                   point to a valid RetryInfoType element. If TpDataState
 *                                                   indicates TP_CONFPENDING the previously copied data must
 *                                                   remain in the TP buffer to be available for error recovery.
 *                                                   TP_DATACONF indicates that all data, that have been copied
 *                                                   so far, are confirmed and can be removed from the TP buffer.
 *                                                   Data copied by this API call are excluded and will be confirmed
 *                                                   later. TP_DATARETRY indicates that this API call shall copy
 *                                                   already copied data in order to recover from an error. In
 *                                                   this case TxTpDataCnt specifies the offset of the first byte
 *                                                   to be copied by the API call.
 * \param(Out)      PduLengthType availableDataPtr  :Indicates the remaining number of bytes that are available in the
 *                                                   PduR Tx buffer. AvailableTxDataCntPtr can be used by TP
 *                                                   modules that support dynamic payload lengths (e.g. Iso FrTp)
 *                                                   to determine the size of the following CFs.
 *
 * \retval          E_NOT_OK
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
/* MISRA RULE 81 VIOLATION: AUTOSAR specifies that pointer should be a P2VAR as it can be changed during run time*/
FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_invId_TpCopyTxData( VAR(PduIdType, AUTOMATIC) id,
                                                                PduR_TpTxPduInfoPtr ptr,
                                                                P2VAR(RetryInfoType, TYPEDEF, PDUR_APPL_DATA) retry,
                                                                P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) availableDataPtr )
{

    ptr = ptr;/* Introduced for MISRA sake. Will be removed by Optimiser anyway */
    /* MISRA 3673 warning :The object addressed by the pointer parameter  is not modified and so the pointer could be of type 'pointer to const'.*/
    /* to remove warning */
    (void)id;
    (void)ptr;
    (void)retry;
    (void)availableDataPtr;

    /* nothing - DET not enabled */
    return BUFREQ_E_NOT_OK;
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"
/**
 **************************************************************************************************
 * PduR_invId_TpTxConfirmation
 *      Functions to be invoked when an invalid ID is encountered.
 *
 * \param           PduIdType id          :ID of I-PDU to be transmitted.
 *                  NotifResultType result:Result of the TP reception.
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

FUNC( void, PDUR_CODE ) PduR_invId_TpTxConfirmation(VAR(PduIdType, AUTOMATIC) id,
                                                    VAR(NotifResultType, AUTOMATIC) result)
{
    /* nothing - DET not enabled */
    /* to remove warning */
    (void)id;
    (void)result;
}


/**
 **************************************************************************************************
 * PduR_invId_UpCancelTransmit
 *      Functions to be invoked when an invalid ID is encountered.
 *
 * \param           PduIdType id: ID of UpTp I-PDU to be cancelled the reception.
 *
 *
 * \retval          E_NOT_OK
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
/* MISRA RULE 81 VIOLATION: */
FUNC( Std_ReturnType, PDUR_CODE ) PduR_invId_UpCancelReceive(VAR(PduIdType, AUTOMATIC) id)
{
    /* to remove warning */
    (void)id;
    /* nothing - DET not enabled */
    return E_NOT_OK;
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00586606	[PduR]Provide function-reference of BSW-diagnostics to support
*    DSM MULTICORE concept (call-context)
*   CSCRM00582070	[PduR AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
*   CSCRM00582026	[PduR] oAW TypeSystem BugFix
*   CSCRM00582246	[PduR] Make shortnames in PduRRoutingPath unique
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.5.0.0; 0     25.09.2012 MUS5KOR
*   CSCRM00440940 : [Pdur] Pdur Sources Merging, OAW templates update and RTMG 
*   extensions
* 
* $
*********************************************************************************************************
</BASDKey>*/
