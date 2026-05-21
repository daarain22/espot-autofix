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
* $Name______:PduR_Com$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/**
*\defgroup PDUR_COM_H    PDUR - Protocol Data Unit Router Communication Interface
*/
#ifndef PDUR_COM_H
#define PDUR_COM_H

/* Support for PduR_Comxxx() can be configured out entirely. */ /* PDUR_CUBAS 250 PDUR_CUBAS 242 */
#include "PduR_Cfg.h"
#if defined(PDUR_COM_SUPPORT) && (PDUR_COM_SUPPORT != 0)

#include "PduR.h"                        /* PDUR_CUBAS 132 */

#include "Com.h"						/* Inter Modular Check */
#if (!defined(COM_AR_RELEASE_MAJOR_VERSION) || (COM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COM_AR_RELEASE_MINOR_VERSION) || (COM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#if defined(PDUR_ZERO_COST_OPERATION) && (PDUR_ZERO_COST_OPERATION != 0)
#include "PduR_ZeroCost_Cfg.h"
#endif

/**
 * @ingroup PDUR_COM_H
 *
 * Ensure that the function declarations in this header are located in the code section.
 */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/**
 * @ingroup PDUR_COM_H
 *
 *  This function is called by AUTOSAR COM to request a transmission. \n
 *
 *  @param  In:      id - ID of AUTOSAR COM I-PDU to be transmitted. \n
 *  @param  Out:     ptr  - A pointer to a structure with I-PDU related data that shall be transmitted
 *                          data length and pointer to I-SDU buffer \n
 *
 *  @return          E_OK: if the request is accepted \n
 *                   E_NOT_OK: if the request is not accepted  just for testing \n
 */
/*
 * PduR_ComTransmit PDUR_CUBAS 168 PDUR_CUBAS 201*/
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_ComTransmit( VAR(PduIdType, AUTOMATIC) id,
                                                           PduR_TxPduInfoPtr ptr );

#if defined(PDUR_CONFIG_SINGLE_IFTX_LO)

/**
 * @ingroup PDUR_COM_H
 *
 * Com Transmit ID
 */
 #define PduR_iComTransmitID(id)           (id)                                     /* PDUR_CUBAS 287 */

/**
 * @ingroup PDUR_COM_H
 *
 * Com Transmit function ID
 */
 #define PduR_iComTransmitFunc(id)           (PDUR_CONFIG_SINGLE_IFTX_LO(Transmit))   /* PDUR_CUBAS 287 */
#else

/**
 * @ingroup PDUR_COM_H
 *
 * Com Transmit ID
 */
 #define PduR_iComTransmitID(id)           (PDUR_COM_TX_BASE[(id)].loId)         /* PDUR_CUBAS 163 */

/**
 * @ingroup PDUR_COM_H
 *
 * Com Transmit function ID
 */
 #define PduR_iComTransmitFunc(id)         (PduR_loTransmitTable[(PDUR_COM_TX_BASE[(id)].loTransmitID)].PduR_loTransmitFunc)   /* PDUR_CUBAS 163 */

#endif
/**
 * @ingroup PDUR_COM_H
 *
 *  This function is called by AUTOSAR COM to request a transmission. \n
 *
 *  @param  In:      id - ID of AUTOSAR COM I-PDU to be transmitted. \n
 *  @param  Out:     ptr  - A pointer to a structure with I-PDU related data that shall be transmitted
 *                          data length and pointer to I-SDU buffer \n
 *
 *  @return          E_OK: if the request is accepted \n
 *                   E_NOT_OK: if the request is not accepted  just for testing \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_dComTransmit( VAR(PduIdType, AUTOMATIC) id,
                                                            PduR_TxPduInfoPtr ptr );


/* Multicast mapping ------------------------------------------------ */
/**
 * @ingroup PDUR_COM_H
 *
 *  This function is called by AUTOSAR COM to request a transmission for multicast mapping. \n
 *
 *  @param  In:      id - multicast ID to be transmitted. \n
 *  @param  In:      info - Pointer to a structure with PDU related data that shall be transmitted
 *                           data length and pointer to buffer \n
 *
 *  @return          E_OK: if the request is accepted \n
 *                   E_NOT_OK: if the request is not accepted  just for testing \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_Com_Transmit_Func( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr info );

#if defined(PDUR_COM_CANCELTX_SUPPORT) && (PDUR_COM_CANCELTX_SUPPORT != 0)
/* PDUR481: PduR Cancel Transmit Feature */

/* ------------------------------------------------------------------- */
/**
 * @ingroup PDUR_COM_H
 *      This function is called by the COM to request a transmission cancellation.\n
 *\n
 * @param in        id: ID of COM I-PDU to be cancelled the transmission.\n
 *\n
 * @return          E_OK: Cancellation request has been accepted.\n
 *                  E_NOT_OK: Cancellation request has not been accepted.\n
 *
 **************************************************************************************************
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_ComCancelTransmit( VAR(PduIdType,AUTOMATIC) id);

#if defined(PDUR_CONFIG_SINGLE_IFCANCELTX_LO)
#define PduR_iComCancelTransmitID(id)           (id)
#define PduR_iComCancelTransmitFunc(id)         (PDUR_CONFIG_SINGLE_IFCANCELTX_LO(CancelTransmit))
#else
#define PduR_iComCancelTransmitID(id)           (PDUR_COM_TX_BASE[(id)].loId)
#define PduR_iComCancelTransmitFunc(id)         (PduR_loCancelTransmitTable[(PDUR_COM_TX_BASE[(id)].loCancelTransmitID)].PduR_loCancelTransmitFunc)
#endif /* PDUR_CONFIG_SINGLE_IFCANCELTX_LO */

#if (PDUR_MULTICAST_TO_IF_SUPPORT != 0) || (PDUR_MULTICAST_TO_TP_SUPPORT != 0)
/* Multicast mapping ------------------------------------------------ */

/**
 * @ingroup PDUR_COM_H
 *      Support function to handle multicast from PduR_CancelTransmit.\n
 *
 * @param in        id            :multicast ID whose transmission is to be cancelled.\n
 *
 * @return          E_NOT_OK - cancellation of Multi-cast transmission is not supported.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_Com_CancelTransmit_Func( VAR(PduIdType, AUTOMATIC) id);

#endif /* (PDUR_MULTICAST_TO_IF_SUPPORT != 0) || (PDUR_MULTICAST_TO_TP_SUPPORT != 0) */

#endif /* PDUR_COM_CANCELTX_SUPPORT */


#if defined(PDUR_COM_CANCELRX_SUPPORT) && (PDUR_COM_CANCELRX_SUPPORT != 0)
/* Cancel Receive Feature------------------------------------------------ */
/**
 * @ingroup PDUR_COM_H
 *
 *  This function is called by AUTOSAR COM to request a receive cancellation. \n
 *
 *  @param  In:      id - ID of AUTOSAR COM I-PDU to be transmitted. \n
 *\n
 *  @return          E_OK: Cancellation request has been accepted.\n
 *                   E_NOT_OK: Cancellation request has not been accepted.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_ComCancelReceive( VAR(PduIdType, AUTOMATIC) id );

#if defined(PDUR_CONFIG_SINGLE_TPCANCELRX_LO)

/**
 * @ingroup PDUR_COM_H
 *
 * Com CancelReceive ID
 */
 #define PduR_iComCancelReceiveID(id)           (id)                                     /* PDUR_CUBAS 287 */

/**
 * @ingroup PDUR_COM_H
 *
 * Com CancelReceive function ID
 */
 #define PduR_iComCancelReceiveFunc(id)           (PDUR_CONFIG_SINGLE_TPCANCELRX_LO(CancelReceive))   /* PDUR_CUBAS 287 */
#else

/**
 * @ingroup PDUR_COM_H
 *
 * Com CancelReceive ID
 */
 #define PduR_iComCancelReceiveID(id)           (PDUR_COM_CANCELRX_BASE[(id)].LoTpRxId)         /* PDUR_CUBAS 163 */

/**
 * @ingroup PDUR_COM_H
 *
 * Com CancelReceive function ID
 */
 #define PduR_iComCancelReceiveFunc(id)         (PduR_loCancelRxTable[(PDUR_COM_CANCELRX_BASE[(id)].CancelRxFP)].PduR_loCancelReceiveFunc)   /* PDUR_CUBAS 163 */

#endif  /* PDUR_CONFIG_SINGLE_TPCANCELRX_LO */
#endif  /* #if defined(PDUR_COM_CANCELRX_SUPPORT) && (PDUR_COM_CANCELRX_SUPPORT != 0) */

/* Invalid PDU id handlers ------------------------------------------ */
/**
 * @ingroup PDUR_COM_H
 *
 * Invalid PDU id handlers
 */
#define PDUR_IH_Com_Transmit_Func    PDUR_DET_API(PduR_invId_UpTransmit)

/* Null functions --------------------------------------------------- */
/**
 * @ingroup PDUR_COM_H
 *
 *  Null functions to discard any unnecessary notification \n
 *
 *  @param  In:      id - multicast ID to be transmitted. \n
 *  @param  In:      info - Pointer to a structure with PDU related data that shall be transmitted
 *                           data length and pointer to buffer \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_null_ComTxConfirmation_Func( VAR(PduIdType, AUTOMATIC) id);

/* Interface translation layers ------------------------------------- */
/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com RxIndication
 */
#define PduR_RF_Com_RxIndication_Func       Com_RxIndication
/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com Trigger Transmit
 */
#define PduR_RF_Com_TriggerTransmit_Func    Com_TriggerTransmit
/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com Tx Confirmation
 */
#define PduR_RF_Com_TxConfirmation_Func     Com_TxConfirmation

/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com Start Of Reception
 */
#define PduR_RF_Com_StartOfReception_Func       Com_StartOfReception
/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com TpRX Indication
 */
#define PduR_RF_Com_TpRxIndication_Func    Com_TpRxIndication
/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com Copy  RX Data
 */
#define PduR_RF_Com_CopyRxData_Func           Com_CopyRxData
/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com Copy  TX Data
 */
#define PduR_RF_Com_CopyTxData_Func           Com_CopyTxData
/**
 * @ingroup PDUR_COM_H
 *
 * Interface translation layers for Com TpTx Confirmation
 */
#define PduR_RF_Com_TpTxConfirmation_Func     Com_TpTxConfirmation


/* function declaration for monitoring hooks */
#ifdef PDUR_MONITORING_HOOK_COM
/**
 * @ingroup PDUR_COM_H
 *
 *
 *  Function declaration for monitoring hooks \n
 *
 *  @param  In:      id - Id of the Pdu \n
 *  @param  In:      event - PduR event \n
 *
 *  @return None \n
 */
FUNC( void, PDUR_CODE ) Pdur_monitoringHookCom( VAR(PduR_EventType, AUTOMATIC) event, VAR(PduIdType, AUTOMATIC) id);
#endif

/* Anything after this point will not be placed in the code section. */
/**
 * @ingroup PDUR_COM_H
 *
 * End Section for the Code
 */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif /* PDUR_COM_SUPPORT */

#endif /* PDUR_COM_H */

/*<BASDKey>
*********************************************************************************************************
*End of header file:$Name_____:$
*********************************************************************************************************
</BASDKey>*/
