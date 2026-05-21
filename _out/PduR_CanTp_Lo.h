
#ifndef PDUR_CANTP_LO_H
#define PDUR_CANTP_LO_H
#include "PduR_Cfg.h"
#include "PduR.h"

#include "CanTp.h"
#if (!defined(CANTP_AR_RELEASE_MAJOR_VERSION) || (CANTP_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANTP_AR_RELEASE_MINOR_VERSION) || (CANTP_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_CanTpProvideTxBuffer( VAR(PduIdType, AUTOMATIC) id,
                                                                     PduR_TpTxPduInfoPtrPtr ptr,
                                                                     VAR(uint16, AUTOMATIC) len );

extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_CanTpProvideRxBuffer( VAR(PduIdType, AUTOMATIC) id,
                                                                     VAR(PduLengthType, AUTOMATIC) len,
                                                                     PduR_TpRxPduInfoPtrPtr ptr );

/* Ensure that the function declarations in this header are located in the code section. */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------- */
/* PduR_CanTpCopyRxData  */
extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_CanTpCopyRxData( VAR(PduIdType, AUTOMATIC) id,
                                                                    PduR_TpTxPduInfoPtr ptr,
                                                                    P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr);

#if defined(PDUR_CONFIG_SINGLE_TPRX)
#define PduR_iCanTpCopyRxDataID(id)        (id)
#define PduR_iCanTpCopyRxDataFunc(id)        (PDUR_CONFIG_SINGLE_TPRX(CopyRxData))
#else
#define PduR_iCanTpCopyRxDataID(id)        (PDUR_CANTP_RXIND_BASE[(id)].upId)
#define PduR_iCanTpCopyRxDataFunc(id)      (PduR_upTpCopyRxDataTable[(PDUR_CANTP_RXIND_BASE[(id)].upProvideRxBufID)].PduR_upTpCopyRxDataFunc)

#endif /* PDUR_CONFIG_SINGLE_TPRX */

extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_dCanTpCopyRxData( VAR(PduIdType, AUTOMATIC) id,
                                                                        PduR_TpTxPduInfoPtr ptr,
                                                                        P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr);

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#define PduR_aCanTpCopyRxData(id,ptr,bufSizePtr)   PduR_dCanTpCopyRxData((id),(ptr),(bufSizePtr))
#else
#define PduR_aCanTpCopyRxData(id,ptr,bufSizePtr)   PduR_iCanTpCopyRxDataFunc(id)(PduR_iCanTpCopyRxDataID(id),(ptr),(bufSizePtr))
#endif /* PDUR_DEV_ERROR_DETECT */

#if defined(PDUR_MIN_ROUTING_PREBUILD_CANTP) && (PDUR_MIN_ROUTING_PREBUILD_CANTP != 0)
#define PduR_rCanTpCopyRxData(id,ptr,bufSizePtr)   PDUR_ROUTINGFN_2ARG( CANTP, LO, UP, RX, PROVIDE_RX_BUFFER, \
                                                                    PduR_aCanTpCopyRxData, (id),(ptr),(bufSizePtr) )
#else
#define PduR_rCanTpCopyRxData(id,ptr,bufSizePtr)   PduR_aCanTpCopyRxData((id),(ptr),(bufSizePtr))
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANTP */

/* ------------------------------------------------------------------- */
/* PduR_CanTpCopyRxData */
extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_CanTpStartOfReception( VAR(PduIdType, AUTOMATIC) id,
                                                                        P2VAR(PduInfoType,TYPEDEF,PDUR_APPL_DATA) info,
                                                                        VAR(PduLengthType, AUTOMATIC) TpSduLength,
                                                                        P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr);


#if defined(PDUR_CONFIG_SINGLE_TPRX)
#define PduR_iCanTpStartOfReceptionID(id)        (id)
#define PduR_iCanTpStartOfReceptionFunc(id)        (PDUR_CONFIG_SINGLE_TPRX(StartOfReception))
#else
#define PduR_iCanTpStartOfReceptionID(id)        (PDUR_CANTP_RXIND_BASE[(id)].upId)
#define PduR_iCanTpStartOfReceptionFunc(id)      (PduR_upTpStartOfReceptionTable[(PDUR_CANTP_RXIND_BASE[(id)].upStartOfReceptionID)].PduR_upTpStartOfReceptionFunc)

#endif /* PDUR_CONFIG_SINGLE_TPRX */

extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_dCanTpStartOfReception( VAR(PduIdType, AUTOMATIC) id,
                                                                        P2VAR(PduInfoType,TYPEDEF,PDUR_APPL_DATA) info,
                                                                        VAR(PduLengthType, AUTOMATIC) TpSduLength,
                                                                        P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) bufferSizePtr);

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#define PduR_aCanTpStartOfReception(id,info,TpSduLength,bufSizePtr)   PduR_dCanTpStartOfReception((id),(info),(TpSduLength),(bufSizePtr))
#else
#define PduR_aCanTpStartOfReception(id,info,TpSduLength,bufSizePtr)   PduR_iCanTpStartOfReceptionFunc(id)(PduR_iCanTpStartOfReceptionID(id),(info),(TpSduLength),(bufSizePtr))
#endif /* PDUR_DEV_ERROR_DETECT */

#if defined(PDUR_MIN_ROUTING_PREBUILD_CANTP) && (PDUR_MIN_ROUTING_PREBUILD_CANTP != 0)
#define PduR_rCanTpStartOfReception(id,info,TpSduLength,bufSizePtr)   PDUR_ROUTINGFN_2ARG( CANTP, LO, UP, RX, PROVIDE_RX_BUFFER, \
                                                                    PduR_aCanTpStartOfReception, (id),(info),(TpSduLength),(bufSizePtr) )
#else
#define PduR_rCanTpStartOfReception(id,info,TpSduLength,bufSizePtr)   PduR_aCanTpStartOfReception((id),(info),(TpSduLength),(bufSizePtr))
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANTP */

/* ------------------------------------------------------------------- */
/* PduR_CanTpRxIndication  */
extern FUNC( void, PDUR_CODE ) PduR_CanTpRxIndication( VAR(PduIdType, AUTOMATIC) id,
                                                      VAR(NotifResultType, AUTOMATIC) nrt );

#if defined(PDUR_CONFIG_SINGLE_TPRX)
#define PduR_iCanTpRxIndicationID(id)           (id)
#define PduR_iCanTpRxIndicationFunc(id)           (PDUR_CONFIG_SINGLE_TPRX(TpRxIndication))
#else
#define PduR_iCanTpRxIndicationID(id)           (PDUR_CANTP_RXIND_BASE[(id)].upId)
#define PduR_iCanTpRxIndicationFunc(id)         (PduR_upTpRxIndicationTable[(PDUR_CANTP_RXIND_BASE[(id)].upRxIndicationID)].PduR_upTpRxIndicationFunc)

#endif /* PDUR_CONFIG_SINGLE_TPRX */

extern FUNC( void, PDUR_CODE ) PduR_dCanTpRxIndication( VAR(PduIdType, AUTOMATIC) id,
                                                       VAR(NotifResultType, AUTOMATIC) nrt );

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#define PduR_aCanTpRxIndication(id,result)      PduR_dCanTpRxIndication((id), (result))
#else
#define PduR_aCanTpRxIndication(id,result)      PduR_iCanTpRxIndicationFunc(id)(PduR_iCanTpRxIndicationID(id), (result))
#endif /* PDUR_DEV_ERROR_DETECT */

#if defined(PDUR_MIN_ROUTING_PREBUILD_CANTP) && (PDUR_MIN_ROUTING_PREBUILD_CANTP != 0)
#define PduR_rCanTpRxIndication(id,result)       PDUR_ROUTINGFN_1ARG( CANTP, LO, UP, RX, TP_RX_INDICATION,\
PduR_aCanTpRxIndication, (id), (result) )
#else
#define PduR_rCanTpRxIndication(id,result)       PduR_aCanTpRxIndication((id),(result))
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANTP */

/* ------------------------------------------------------------------- */
/* PduR_CanTpCopyTxData  */
extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_CanTpCopyTxData( VAR(PduIdType, AUTOMATIC) id,
                                                                    PduR_TpTxPduInfoPtr ptr,
                                                                    P2VAR(RetryInfoType, TYPEDEF, PDUR_APPL_DATA) retry,
                                                                      P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) availableDataPtr );

#if defined(PDUR_CONFIG_SINGLE_TPTX_UP)
#define PduR_iCanTpCopyTxDataID(id)        (id)
#define PduR_iCanTpCopyTxDataFunc(id)        (PDUR_CONFIG_SINGLE_TPTX_UP(CopyTxData))
#else
#define PduR_iCanTpCopyTxDataID(id)        (PDUR_CANTP_TXCONF_BASE[(id)].upId)
#define PduR_iCanTpCopyTxDataFunc(id)      (PduR_upTpCopyTxDataTable[(PDUR_CANTP_TXCONF_BASE[(id)].upProvideTxBufID)].PduR_upTpCopyTxDataFunc)

#endif /* PDUR_CONFIG_SINGLE_TPTX_UP */

extern FUNC( BufReq_ReturnType, PDUR_CODE ) PduR_dCanTpCopyTxData( VAR(PduIdType, AUTOMATIC) id,
                                                                    PduR_TpTxPduInfoPtr ptr,
                                                                    P2VAR(RetryInfoType, TYPEDEF, PDUR_APPL_DATA) retry,
                                                                    P2VAR(PduLengthType, TYPEDEF, PDUR_APPL_DATA) availableDataPtr );

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#define PduR_aCanTpCopyTxData(id,ptr,retry,avdataptr)    PduR_dCanTpCopyTxData((id),(ptr),(retry),(avdataptr))
#else
#define PduR_aCanTpCopyTxData(id,ptr,retry,avdataptr)    PduR_iCanTpCopyTxDataFunc(id)(PduR_iCanTpCopyTxDataID(id), (ptr),(retry),(avdataptr))
#endif /* PDUR_DEV_ERROR_DETECT */

#if defined(PDUR_MIN_ROUTING_PREBUILD_CANTP) && (PDUR_MIN_ROUTING_PREBUILD_CANTP != 0)
#define PduR_rCanTpCopyTxData(id,ptr,retry,avdataptr)     PDUR_ROUTINGFN_2ARG( CANTP, LO, UP, TX, PROVIDE_TX_BUFFER, \
                                                                      PduR_aCanTpCopyTxData, (id),(ptr),(retry),(avdataptr) )
#else
#define PduR_rCanTpCopyTxData(id,ptr,retry,avdataptr)     PduR_aCanTpCopyTxData((id),(ptr),(retry),(avdataptr))
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANTP */

/* ------------------------------------------------------------------- */
/* PduR_CanTpTxConfirmation  */
extern FUNC( void, PDUR_CODE ) PduR_CanTpTxConfirmation( VAR(PduIdType, AUTOMATIC) id,
                                                        VAR(NotifResultType, AUTOMATIC) nrt );

#if defined(PDUR_CONFIG_SINGLE_TPTX_UP)
#define PduR_iCanTpTxConfirmationID(id)         (id)
#define PduR_iCanTpTxConfirmationFunc(id)         (PDUR_CONFIG_SINGLE_TPTX_UP(TpTxConfirmation))
#else
#define PduR_iCanTpTxConfirmationID(id)         (PDUR_CANTP_TXCONF_BASE[(id)].upId)
#define PduR_iCanTpTxConfirmationFunc(id)       (PduR_upTpTxConfirmationTable[(PDUR_CANTP_TXCONF_BASE[(id)].upTxConfirmationID)].PduR_upTpTxConfirmationFunc)

#endif /* PDUR_CONFIG_SINGLE_TPTX_UP */

extern FUNC( void, PDUR_CODE ) PduR_dCanTpTxConfirmation( VAR(PduIdType, AUTOMATIC) id,
                                                         VAR(NotifResultType, AUTOMATIC) nrt );

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#define PduR_aCanTpTxConfirmation(id,result)    PduR_dCanTpTxConfirmation((id), (result))
#else
#define PduR_aCanTpTxConfirmation(id,result)    PduR_iCanTpTxConfirmationFunc(id)(PduR_iCanTpTxConfirmationID(id), (result))
#endif /* PDUR_DEV_ERROR_DETECT */

#if defined(PDUR_MIN_ROUTING_PREBUILD_CANTP) && (PDUR_MIN_ROUTING_PREBUILD_CANTP != 0)
#define PduR_rCanTpTxConfirmation(id, result)    PDUR_ROUTINGFN_1ARG( CANTP, LO, UP, TX, TP_TX_CONFIRMATION, \
                                                                      PduR_aCanTpTxConfirmation, (id), (result) )
#else
#define PduR_rCanTpTxConfirmation(id, result)    PduR_aCanTpTxConfirmation((id),(result))
#endif /* PDUR_MIN_ROUTING_PREBUILD_CANTP */

/* Invalid PDU id handlers ------------------------------------------ */
#define PDUR_IH_CanTpRx_StartOfReception_Func   PDUR_DET_API(PduR_invId_TpStartOfReception)
#define PDUR_IH_CanTpRx_CopyRxData_Func            PDUR_DET_API(PduR_invId_TpCopyRxData)
#define PDUR_IH_CanTpRx_RxIndication_Func       PDUR_DET_API(PduR_invId_TpRxIndication)
#define PDUR_IH_CanTpTx_CopyTxData_Func            PDUR_DET_API(PduR_invId_TpCopyTxData)
#define PDUR_IH_CanTpTx_TxConfirmation_Func     PDUR_DET_API(PduR_invId_TpTxConfirmation)

/* Interface translation layers ------------------------------------- */
#define PduR_RF_CanTp_Transmit_Func             CanTp_Transmit


/* function declaration for monitoring hooks */
#ifdef PDUR_MONITORING_HOOK_CANTP
FUNC( void, PDUR_CODE ) Pdur_monitoringHookCanTp( VAR(PduR_EventType, AUTOMATIC) event, VAR(PduIdType, AUTOMATIC) id);
#endif

/* Anything after this point will not be placed in the code section. */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"


#endif /* PDUR_CANTP_LO_H */

