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
* $Name______:PduR_IpduM$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef PDUR_IPDUM_H
#define PDUR_IPDUM_H
/**
\defgroup PDUR_IPDUM_H    PDUR - Protocol Data Unit Router
*/
/* Support for PduR_IpduMxxx() can be configured out entirely. */ /* PDUR_CUBAS 250 PDUR_CUBAS 242 */
#include "PduR_Cfg.h"
#if defined(PDUR_IPDUM_SUPPORT) && (PDUR_IPDUM_SUPPORT != 0)

#include "PduR.h"                              /* PDUR_CUBAS 132 */
#include "IpduM.h"                             /* Inter Modular Check */
/* Inter Modular Check */
#if (!defined(IPDUM_AR_RELEASE_MAJOR_VERSION) || (IPDUM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(IPDUM_AR_RELEASE_MINOR_VERSION) || (IPDUM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


/* Ensure that the function declarations in this header are located in the code section. */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------- */
/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is called by the IPDUM after the PDU has been received. \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU that has been received. \n
 *  @param  Out:     ptr - Pointer to IPDUM SDU (buffer of received payload) \n
 *
 *  @return None \n
 */
/* PduR_IpduMRxIndication PDUR_CUBAS 166 */

extern FUNC( void, PDUR_CODE ) PduR_IpduMRxIndication( VAR(PduIdType, AUTOMATIC) id, PduR_IfRxSduPtr ptr);

/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM RxIndication Id
 */
#define PduR_iIpduMRxIndicationID(id)        (PDUR_IPDUM_RXIND_BASE[(id)].upId)              /* PDUR_CUBAS 163 */

/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM RxIndication function Id
 */
#define PduR_iIpduMRxIndicationFunc(id)      (PduR_upIfRxIndicationTable[(PDUR_IPDUM_RXIND_BASE[(id)].upRxIndicationID)].PduR_upIfRxIndicationFunc)    /* PDUR_CUBAS 163 */

/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is called by the IPDUM after the PDU has been received. \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU that has been received. \n
 *  @param  Out:     ptr - Pointer to IPDUM SDU (buffer of received payload) \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_dIpduMRxIndication( VAR(PduIdType,AUTOMATIC) id, PduR_IfRxSduPtr ptr);

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)   /* PDUR_CUBAS 227 */
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM RxConfirmation Indication
 */
 #define PduR_rIpduMRxIndication(id, ptr)     PduR_dIpduMRxIndication((id), (ptr))
#else
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM RxConfirmation Indication
 */
 #define PduR_rIpduMRxIndication(id, ptr)     PduR_iIpduMRxIndicationFunc(id)(PduR_iIpduMRxIndicationID(id), (ptr))
#endif /* PDUR_DEV_ERROR_DETECT */

/* ------------------------------------------------------------------- */
/* PduR_IpduMTxConfirmation PDUR_CUBAS 194 */
/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is called by the FlexRay Interface after the PDU has been transmitted on the FlexRay network. \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU to be transmitted. \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_IpduMTxConfirmation( VAR(PduIdType, AUTOMATIC) id);
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM TxConfirmation Id
 */
#define PduR_iIpduMTxConfirmationID(id)      (PDUR_IPDUM_TXCONF_BASE[(id)].upId)                /* PDUR_CUBAS 163 */
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM TxConfirmation Function Id
 */
#define PduR_iIpduMTxConfirmationFunc(id)    (PduR_upIfTxConfirmationTable[(PDUR_IPDUM_TXCONF_BASE[(id)].upTxConfirmationID)].PduR_upIfTxConfirmationFunc)    /* PDUR_CUBAS 163 */

/**
 * @ingroup PDUR_IPDUM_H
 *
 *  Function to be invoked DET enable for PduR_dIpduMTxConfirmation. This function is called by the FlexRay Interface after the PDU has been transmitted on
 *  the FlexRay network. \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU to be transmitted. \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_dIpduMTxConfirmation( VAR(PduIdType,AUTOMATIC) id);

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)   /* PDUR_CUBAS 227 */
/**
 * @ingroup PDUR_IPDUM_H
 *
 *  IpduM TxConfirmation Id
 */
 #define PduR_rIpduMTxConfirmation(id)        PduR_dIpduMTxConfirmation(id)
#else
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM TxConfirmation Function Id
 */
 #define PduR_rIpduMTxConfirmation(id)        PduR_iIpduMTxConfirmationFunc(id)(PduR_iIpduMTxConfirmationID(id))
#endif /* PDUR_DEV_ERROR_DETECT */

/* ------------------------------------------------------------------- */
/* PduR_IpduMTransmit PDUR_CUBAS 168 PDUR_CUBAS 237 */
/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is called by IPDUM to request a transmission on a lower layer module \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU to be transmitted. \n
 *  @param  Out:     ptr -  A pointer to a structure with I-PDU related data that shall be transmitted- data length and pointer to I-SDU buffer \n
 *
 *  @return          E_OK: if the request is accepted \n
 *                   E_NOT_OK: if the request is not accepted \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_IpduMTransmit( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr ptr);

/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM Transmit Id
 */
#define PduR_iIpduMTransmitID(id)           (PDUR_IPDUM_TX_BASE[(id)].loId)            /* PDUR_CUBAS 163 */

/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM Transmit function Id
 */
#define PduR_iIpduMTransmitFunc(id)           (PduR_loTransmitTable[(PDUR_IPDUM_TX_BASE[(id)].loTransmitID)].PduR_loTransmitFunc)      /* PDUR_CUBAS 163 */

/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is called by IPDUM to request a transmission on a lower layer module \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU to be transmitted. \n
 *  @param  Out:     ptr -  A pointer to a structure with I-PDU related data that shall be transmitted- data length and pointer to I-SDU buffer \n
 *
 *  @return          E_OK: if the request is accepted \n
 *                   E_NOT_OK: if the request is not accepted \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_dIpduMTransmit( VAR(PduIdType,AUTOMATIC) id, PduR_TxPduInfoPtr ptr);

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)   /* PDUR_CUBAS 227 */
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM Transmit for PduR DEV Error Detect
 */
 #define PduR_rIpduMTransmit(id, ptr)        PduR_dIpduMTransmit((id), (ptr))
#else
 /* PDUR_CUBAS 142 */ /* PDUR_CUBAS 143 */ /* PDUR_CUBAS 169 */
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM Transmit for PduR DEV Error Detect
 */
 #define PduR_rIpduMTransmit(id, ptr)        PduR_iIpduMTransmitFunc(id)(PduR_iIpduMTransmitID(id), (ptr))
#endif /* PDUR_DEV_ERROR_DETECT */

/* Multicast mapping ------------------------------------------------ */
/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is called by the PDU-Router to request a transmission for multicast mapping \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU to be transmitted. \n
 *  @param  Out:  info -  PduR Tx Pdu Info pointer \n
 *
 *  @return          E_OK: if the request is accepted \n
 *                   E_NOT_OK: if the request is not accepted \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_IpduM_Transmit_Func( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr info );

#if defined(PDUR_IPDUM_CANCELTX_SUPPORT) && (PDUR_IPDUM_CANCELTX_SUPPORT != 0)
/* PDUR481: PduR Cancel Transmit Feature */

/* ------------------------------------------------------------------- */
/**
 * @ingroup PDUR_IPDUM_H
 *      This function is called by the IPDUM to request a transmission cancellation.\n
 *\n
 * @param in        id: ID of IPDUM I-PDU to be cancelled the transmission.\n
 *\n
 * @return          E_OK: Cancellation request has been accepted.\n
 *                  E_NOT_OK: Cancellation request has not been accepted.\n
 *
 **************************************************************************************************
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_IpduMCancelTransmit( VAR(PduIdType,AUTOMATIC) id);

#if defined(PDUR_CONFIG_SINGLE_IFCANCELTX_LO)
#define PduR_iIpduMCancelTransmitID(id)           (id)
#define PduR_iIpduMCancelTransmitFunc(id)         (PDUR_CONFIG_SINGLE_IFCANCELTX_LO(CancelTransmit))
#else
#define PduR_iIpduMCancelTransmitID(id)           (PDUR_IPDUM_TX_BASE[(id)].loId)
#define PduR_iIpduMCancelTransmitFunc(id)         (PduR_loCancelTransmitTable[(PDUR_IPDUM_TX_BASE[(id)].loCancelTransmitID)].PduR_loCancelTransmitFunc)
#endif /* PDUR_CONFIG_SINGLE_IFCANCELTX_LO */

#if defined(PDUR_MULTICAST_TO_IF_SUPPORT) && (PDUR_MULTICAST_TO_IF_SUPPORT != 0)
/* Multicast mapping ------------------------------------------------ */

/**
 * @ingroup PDUR_IPDUM_H
 *      Support function to handle multicast from PduR_CancelTransmit.\n
 *
 * @param in        id            :multicast ID whose transmission is to be cancelled.\n
 *
 * @return          E_NOT_OK - cancellation of Multi-cast transmission is not supported.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_IpduM_CancelTransmit_Func( VAR(PduIdType, AUTOMATIC) id);
#endif /* PDUR_MULTICAST_TO_IF_SUPPORT */

#endif /* PDUR_IPDUM_CANCELTX_SUPPORT */

/* Null functions --------------------------------------------------- */
/**
 * @ingroup PDUR_IPDUM_H
 *
 *  Null functions used to discard any unnecessary notification \n
 *
 *  @param  In:      id - ID of IPDUM I-PDU to be transmitted. \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_null_IpduMTxConfirmation_Func( VAR(PduIdType, AUTOMATIC) id );

/* Invalid PDU id handlers ------------------------------------------ */
/**
 * @ingroup PDUR_IPDUM_H
 *
 * IpduM Transmit for invalid PDU ID handlers
 */
#define PDUR_IH_IpduM_Transmit_Func       PDUR_DET_API(PduR_invId_UpTransmit)

/**
 * @ingroup PDUR_IPDUM_H
 *
 * Invalid PDU ID handlers for IPDUM Rx Indication
 */
#define PDUR_IH_IpduMRx_RxIndication_Func   PDUR_DET_API(PduR_invId_IfRxIndication)

/**
 * @ingroup PDUR_IPDUM_H
 *
 * Invalid PDU ID handlers for IPDUM Tx Confirmation
 */
#define PDUR_IH_IpduMTx_TxConfirmation_Func PDUR_DET_API(PduR_invId_IfTxConfirmation)

/* Interface translation layers ------------------------------------- */
/**
 * @ingroup PDUR_IPDUM_H
 *
 * Interface translation layers for Trigger Transmit
 */
#define PduR_RF_IpduM_TriggerTransmit_Func   IpduM_TriggerTransmit

/**
 * @ingroup PDUR_IPDUM_H
 *
 * Interface translation layers for RxIndication
 */
#define PduR_RF_IpduM_RxIndication_Func      IpduM_RxIndication

/**
 * @ingroup PDUR_IPDUM_H
 *
 * Interface translation layers for TxConfirmation
 */
#define PduR_RF_IpduM_TxConfirmation_Func    IpduM_TxConfirmation

/**
 * @ingroup PDUR_IPDUM_H
 *
 * Interface translation layers for IpduM RF transmit
 */
#define PduR_RF_IpduM_Transmit_Func          IpduM_Transmit

#ifdef PDUR_MONITORING_HOOK_IPDUM
/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is used for monitoring hooks \n
 *
 *  @param  In:      event - PduR event type \n
 *  @param  In:      Id -  PduR Id type \n
 *
 *  @return None \n
 */
FUNC( void, PDUR_CODE ) Pdur_monitoringHookIpduM( VAR(PduR_EventType, AUTOMATIC) event, VAR(PduIdType, AUTOMATIC) id);
#endif

/**
 * @ingroup PDUR_IPDUM_H
 *
 *  This function is used for IpduM buffer initialization to get Com Init Values\n
 *
 *  @param  In:      PdumTxPduId - Pdu ID type \n
 *  @param  In:      IpduM_BuffInitValues -  Pdu Info type for Buffer Init values\n
 *
 *  @return          E_OK: if the request is accepted \n
 *                   E_NOT_OK: if the request is not accepted \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_IpduMTriggerTransmit( VAR(PduIdType, AUTOMATIC) PdumTxPduId, P2VAR(PduInfoType, AUTOMATIC, IPDUM_APPL_DATA)   IpduM_BuffInitValues );

/**
 * @ingroup PDUR_IPDUM_H
 *
 *  Anything after this point will not be placed in the code section.
 */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif /* PDUR_IPDUM_SUPPORT */


#endif /* PDUR_IPDUM_H */

/*<BASDKey>
*********************************************************************************************************
*End of header file:$Name_____:$
*********************************************************************************************************
</BASDKey>*/
