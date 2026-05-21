
#ifndef PDUR_CANIF_LO_H
#define PDUR_CANIF_LO_H

#include "PduR_Cfg.h"
#include "PduR.h"

#include "CanIf.h"
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANIF_AR_RELEASE_MINOR_VERSION) || (CANIF_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/* Ensure that the function declarations in this header are located in the code section. */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------- */

#define PduR_CanIf_upIfRxIndicationFuncId(id)       (PDUR_CANIF_RXIND_BASE[(id)].upRxIndicationID)

/* ------------------------------------------------------------------- */
/* PduR_CanIfRxIndication  */
extern FUNC( void, PDUR_CODE ) PduR_CanIfRxIndication( VAR(PduIdType, AUTOMATIC) id,
                                                      PduR_IfRxSduPtr ptr );

#if defined(PDUR_CONFIG_SINGLE_IFRX)
#define PduR_iCanIfRxIndicationID(id)        (id)
#define PduR_iCanIfRxIndicationFunc(id)        (PDUR_CONFIG_SINGLE_IFRX(RxIndication))
#else
#define PduR_iCanIfRxIndicationID(id)        (PDUR_CANIF_RXIND_BASE[(id)].upId)
#define PduR_iCanIfRxIndicationFunc(id)        (PduR_upIfRxIndicationTable[(PDUR_CANIF_RXIND_BASE[(id)].upRxIndicationID)].PduR_upIfRxIndicationFunc)

#endif /* PDUR_CONFIG_SINGLE_IFRX */

extern FUNC( void, PDUR_CODE ) PduR_dCanIfRxIndication( VAR(PduIdType, AUTOMATIC) id,
                                                       PduR_IfRxSduPtr ptr  );

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#define PduR_aCanIfRxIndication(id, ptr)     PduR_dCanIfRxIndication((id), (ptr))
#else
#define PduR_aCanIfRxIndication(id, ptr)     PduR_iCanIfRxIndicationFunc(id)(PduR_iCanIfRxIndicationID(id), (ptr))
#endif /* PDUR_DEV_ERROR_DETECT */

#if defined(PDUR_MIN_ROUTING_PREBUILD_CANIF) && (PDUR_MIN_ROUTING_PREBUILD_CANIF != 0)
#define PduR_rCanIfRxIndication(id, ptr)      PDUR_ROUTINGFN_1ARG( CANIF, LO, UP, RX, IF_RX_INDICATION, \
                                                                   PduR_aCanIfRxIndication, (id), (ptr) )
#else
#define PduR_rCanIfRxIndication(id, ptr)      PduR_aCanIfRxIndication((id), (ptr))
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANIF */


/* ------------------------------------------------------------------- */
/* PduR_CanIfTxConfirmation  */
extern FUNC( void, PDUR_CODE ) PduR_CanIfTxConfirmation(VAR(PduIdType, AUTOMATIC) id);

#if defined(PDUR_CONFIG_SINGLE_IFTX_UP)
#define PduR_iCanIfTxConfirmationID(id)      (id)
#define PduR_iCanIfTxConfirmationFunc(id)      (PDUR_CONFIG_SINGLE_IFTX_UP(TxConfirmation))
#else
#define PduR_iCanIfTxConfirmationID(id)      (PDUR_CANIF_TXCONF_BASE[(id)].upId)
#define PduR_iCanIfTxConfirmationFunc(id)    (PduR_upIfTxConfirmationTable[(PDUR_CANIF_TXCONF_BASE[(id)].upTxConfirmationID)].PduR_upIfTxConfirmationFunc)

#endif

extern FUNC( void, PDUR_CODE ) PduR_dCanIfTxConfirmation( VAR(PduIdType, AUTOMATIC) id );

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#define PduR_aCanIfTxConfirmation(id)        PduR_dCanIfTxConfirmation(id)
#else
#define PduR_aCanIfTxConfirmation(id)        PduR_iCanIfTxConfirmationFunc(id)(PduR_iCanIfTxConfirmationID(id))
#endif /* PDUR_DEV_ERROR_DETECT */

#if defined(PDUR_MIN_ROUTING_PREBUILD_CANIF) && (PDUR_MIN_ROUTING_PREBUILD_CANIF != 0)
#define PduR_rCanIfTxConfirmation(id)         \
 PDUR_ROUTINGFN_0ARG( CANIF, LO, UP, TX, IF_TX_CONFIRMATION, PduR_aCanIfTxConfirmation, (id) )
#else
#define PduR_rCanIfTxConfirmation(id)         PduR_aCanIfTxConfirmation(id)
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANIF */

/* Invalid PDU id handlers ------------------------------------------ */
#define PDUR_IH_CanIfRx_RxIndication_Func     PDUR_DET_API(PduR_invId_IfRxIndication)
#define PDUR_IH_CanIfTx_TxConfirmation_Func   PDUR_DET_API(PduR_invId_IfTxConfirmation)

/* Interface translation layers ------------------------------------- */
#define PduR_RF_CanIf_Transmit_Func   CanIf_Transmit

/* function declaration for monitoring hooks */
#ifdef PDUR_MONITORING_HOOK_CANIF
FUNC( void, PDUR_CODE ) Pdur_monitoringHookCanIf( VAR(PduR_EventType, AUTOMATIC) event, VAR(PduIdType, AUTOMATIC) id );
#endif

/* Anything after this point will not be placed in the code section. */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"


#endif /* PDUR_CANIF_LO_H */

