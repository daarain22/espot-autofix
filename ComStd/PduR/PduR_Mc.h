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
* $Class_____:H$
* $Name______:PduR_Mc$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Multicast support functions */

#ifndef PDUR_MC_H
#define PDUR_MC_H
/**
\defgroup PDUR_MC_H    PDUR - Protocol Data Unit Router
*/
#include "PduR_Types.h"
#if defined(PDUR_MULTICAST_TO_IF_SUPPORT) && PDUR_MULTICAST_TO_IF_SUPPORT == 1
#include "PduR_Multicast_TxConfirmation.h"
#endif
/* ------------------------------------------------------------------------ */
/**
 * @ingroup PDUR_MC_H
 *
 * Begin section for code
 */


#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/* PDUR_CUBAS 164 begin */

/**
 * @ingroup PDUR_MC_H
 *
 *  This function is Support function to handle multicast from upper layers to lower layers \n
 *
 *  @param  In:      upToLoTable - This parameter represents Multicast routing table \n
 *  @param  In:      mcId - This parameter represents ID of I-PDU to be transmitted \n
 *  @param  Out:     info - This parameter represents a pointer to PduInfoStructure containing SDU data pointer and
 *                          SDU length of a transmit buffer. \n
 *
 *
 *  @return          E_OK: if the request is accepted\n
 *                   E_NOT_OK: if the request is not accepted  just for testing\n
 *
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_UpToLo( P2CONST( PduR_MT_UpToLo, AUTOMATIC, PDUR_CONST) upToLoTable,
                                                         VAR(PduIdType,AUTOMATIC) mcId,
                                                         PduR_TxPduInfoPtr info);

/**
 * @ingroup PDUR_MC_H
 *
 *      Support function to handle Cancel Transmission request for multicast routes \n
 *
 * @param  In:      PduR_MT_UpToLo upToLoTable: Multicast routing table \n
 * @param  In:      PduIdType mcId            : ID of I-PDU to be transmitted \n
 *
 * @return          E_OK: if the request is accepted \n
 *                  E_NOT_OK: if the request is not accepted  just for testing \n
 *
 **************************************************************************************************
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_CancelTransmit_UpToLo(P2CONST( PduR_MT_UpToLo, AUTOMATIC, PDUR_CONST) upToLoTable,
                                                 VAR(PduIdType, AUTOMATIC) mcId);

/**
 * @ingroup PDUR_MC_H
 *
 *  This function is Support function for multicast transmission via CanIf layers \n
 *
 *  @param  In:      id - This parameter represents the multicast transmission for Can If ID \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McIfTx_CanIf_TxConfirmation(VAR(PduIdType,AUTOMATIC) id);

/**
 * @ingroup PDUR_MC_H
 *
 *  This function is Support function for multicast transmission via FrIf layers \n
 *
 *  @param  In:      id - This parameter represents the multicast transmission for FrIf ID \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McIfTx_FrIf_TxConfirmation( VAR(PduIdType,AUTOMATIC) id);

/**
 * @ingroup PDUR_MC_H
 *
 *  This function is Support function for multicast transmission via LinIF layers \n
 *
 *  @param  In:      id - This parameter represents the multicast transmission for LinIF ID \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McIfTx_LinIf_TxConfirmation(VAR(PduIdType,AUTOMATIC) id);

/* Support functions for multicast transmission via If layers
 * Only needed when combining gatewaying and multicast */
/**
 * @ingroup PDUR_MC_H
 *
 *  This function is Support functions for multicast transmission via If layers
 *  Only needed when combining gatewaying and multicast \n
 *
 *  @param  In:      id - This parameter represents the multicast transmission ID \n
 *  @param  Out:     ptr- This parameter represents the Tx Trigger pointer \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McIfTx_TriggerTransmit(VAR(PduIdType,AUTOMATIC) id, PduR_IfTrigTxSduPtr ptr);
/* CanIf does not support TriggerTransmit */
/**
 * @ingroup PDUR_MC_H
 *
 * FrIf Trigger Transmit
 */
#define PduR_MF_McIfTx_FrIf_TriggerTransmit  PduR_MF_McIfTx_TriggerTransmit

/**
 * @ingroup PDUR_MC_H
 *
 * LinIf Trigger Transmit
 */
#define PduR_MF_McIfTx_LinIf_TriggerTransmit PduR_MF_McIfTx_TriggerTransmit


/* Support functions for multicast transmission via Tp layers */
/* extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_MF_McTpTx_ProvideTxBuffer( VAR(PduIdType,AUTOMATIC) mcId,
                                                                            PduR_TpRxPduInfoPtrPtr ptr,
                                                                            VAR(uint16,AUTOMATIC) len);*/

/**
 * @ingroup PDUR_MC_H
 *
 *  Provide the support functions for mapping TpTx callbacks to the upper layer \n
 *
 *  @param  In:      mcId - This parameter represents the multicast ID that has to be transmitted \n
 *  @param  In:      len - This parameter represents the length of the requested transmit buffer \n
 *  @param  Out:     ptr- This parameter represents the pointer to PduInfoStructure containing SDU data pointer and
 *                        SDU length of a transmit buffer. \n
 *
 *  @return         BUFREQ_OK- Buffer request accomplished successful \n
 *  @return         BUFREQ_E_BUSY - Currently no buffer of the requested size is available \n
 *  @return         BUFREQ_E_NOT_OK - Buffer request not successful, no buffer provided \n
 */
extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_MF_McTpTx_CopyTxData( VAR(PduIdType, AUTOMATIC) mcId,
                                                                            PduR_TpTxPduInfoPtr ptr,
                                                                            P2VAR(RetryInfoType, TYPEDEF, PDUR_APPL_DATA) retry,
                                                                            P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) availableDataPtr );

/**
 * @ingroup PDUR_MC_H
 *
 *  Provide the support functions for mapping TpTx callbacks to the upper layer \n
 *
 *  @param  In:      mcId - This parameter represents the multicast ID that has to be transmitted \n
 *  @param  In:      layerId - This parameter represents the layer ID \n
 *  @param  In:      result- Result of the TP reception. \n
 *
 * @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_TxConfirmation( VAR(PduR_LayerType,AUTOMATIC) layerId,
                                                              VAR(PduIdType,AUTOMATIC) mcId,
                                                              VAR(NotifResultType,AUTOMATIC) result);

/**
 * @ingroup PDUR_MC_H
 *
 *  Provide support for multicast transmission via CanTp \n
 *
 *  @param  In:      mcId - multicast ID that has been transmitted \n
 *  @param  Out:     result- Result of the Tx confirmation. \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_CanTp_TxConfirmation_Func(VAR(PduIdType,AUTOMATIC) mcId, VAR(NotifResultType,AUTOMATIC) result);

/**
 * @ingroup PDUR_MC_H
 *
 *  Provide support for multicast transmission via FrTp \n
 *
 *  @param  In:      mcId - multicast ID that has been transmitted \n
 *  @param  Out:     result- Result of the Tx confirmation. \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_FrTp_TxConfirmation_Func( VAR(PduIdType,AUTOMATIC) mcId, VAR(NotifResultType,AUTOMATIC) result);

/**
 * @ingroup PDUR_MC_H
 *
 *  Provide support for multicast transmission via LinTp \n
 *
 *  @param  In:      mcId - multicast ID that has been transmitted \n
 *  @param  Out:     result- Result of the Tx confirmation. \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_LinTp_TxConfirmation_Func(VAR(PduIdType,AUTOMATIC) mcId, VAR(NotifResultType,AUTOMATIC) result);

/**
 * @ingroup PDUR_MC_H
 *
 *  Provide support for multicast transmission via J1939Tp \n
 *
 *  @param  In:      mcId - multicast ID that has been transmitted \n
 *  @param  Out:     result- Result of the Tx confirmation. \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_MF_McTpTx_J1939Tp_TxConfirmation_Func( VAR(PduIdType, AUTOMATIC) mcId, VAR(NotifResultType, AUTOMATIC) result);

/**
 * @ingroup PDUR_MC_H
 *
 * CanTp Copy Tx Data
 */
#define PduR_MF_McTpTx_CanTp_CopyTxData_Func  PduR_MF_McTpTx_CopyTxData

/**
 * @ingroup PDUR_MC_H
 *
 * FrTp Copy Tx Data
 */
#define PduR_MF_McTpTx_FrTp_CopyTxData_Func   PduR_MF_McTpTx_CopyTxData

/**
 * @ingroup PDUR_MC_H
 *
 * LinTp Copy Tx Data
 */
#define PduR_MF_McTpTx_LinTp_CopyTxData_Func  PduR_MF_McTpTx_CopyTxData

/* PDUR_CUBAS 164 end */

/* ------------------------------------------------------------------------ */
/**
 * @ingroup PDUR_MC_H
 *
 * End section for code
 */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif /* PDUR_MC_H */

/*<BASDKey>
*********************************************************************************************************
*End of header file:$Name_____:$
*********************************************************************************************************
</BASDKey>*/
