
#ifndef PDUR_DCM_UP_H
#define PDUR_DCM_UP_H
#include "PduR_Cfg.h"
#include "PduR.h"

#include "Dcm.h"
#if (!defined(DCM_AR_RELEASE_MAJOR_VERSION) || (DCM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DCM_AR_RELEASE_MINOR_VERSION) || (DCM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "Dcm_Cbk.h"

#if defined(PDUR_ZERO_COST_OPERATION) && (PDUR_ZERO_COST_OPERATION != 0)
#include "PduR_ZeroCost_Cfg.h"
#endif

/**
 * @ingroup PDUR_DCM_H
 *
 * To ensure that the function declarations in this header are located in the code section.
 */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------- */
/* PduR_DcmTransmit PDUR_CUBAS 168 PDUR_CUBAS 202 */

/**
 * @ingroup PDUR_DCM_H
 *
 *  This function is called by the DCM to request a transmission.
 *\n
 * @param in          id -  ID of DCM I-PDU to be transmitted.\n
 * @param out         PduR_TxPduInfoPtr ptr -   Pointer to a structure with I-PDU related data that shall be transmitted:
 *                                         data length and pointer to I-SDU buffer\n
 *\n
 * @return            E_OK: Transmit request has been accepted.\n
 *                    E_NOT_OK: Transmit request has not been accepted.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_DcmTransmit( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr ptr );

#if defined(PDUR_CONFIG_SINGLE_TPTX_LO)
#define PduR_iDcmTransmitID(id)           (id)                                   /* PDUR_CUBAS 287 */
#define PduR_iDcmTransmitFunc(id)           (PDUR_CONFIG_SINGLE_TPTX_LO(Transmit)) /* PDUR_CUBAS 287 */
#else
#define PduR_iDcmTransmitID(id)           (PDUR_DCM_TX_BASE[(id)].loId)          /* PDUR_CUBAS 163 */
#define PduR_iDcmTransmitFunc(id)           (PduR_loTransmitTable[(PDUR_DCM_TX_BASE[(id)].loTransmitID)].PduR_loTransmitFunc)    /* PDUR_CUBAS 163 */
#endif /* PDUR_CONFIG_SINGLE_TPTX_LO */

/**
 * @ingroup PDUR_DCM_H
 *      This function is called by the DCM to request a transmission. \n
 * \n
 * @param in        id: ID of DCM I-PDU to be transmitted. \n
 *                  PduR_TxPduInfoPtr ptr: Pointer to a structure with I-PDU related data that shall be transmitted:
 *                                         data length and pointer to I-SDU buffer. \n
 * \n
 * @return          E_OK: Transmit request has been accepted.\n
 *                  E_NOT_OK: Transmit request has not been accepted.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_dDcmTransmit( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr ptr );

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
 #define PduR_aDcmTransmit(id, ptr)        PduR_dDcmTransmit((id), (ptr))
#else

 #define PduR_aDcmTransmit(id, ptr)        PduR_iDcmTransmitFunc(id)(PduR_iDcmTransmitID(id), (ptr))
#endif /* PDUR_DEV_ERROR_DETECT */


#if defined(PDUR_MIN_ROUTING_PREBUILD_DCM) && (PDUR_MIN_ROUTING_PREBUILD_DCM != 0)
 #define PduR_rDcmTransmit(id, ptr)         PDUR_ROUTINGFN_1ARG( DCM, UP, LO, TX, TRANSMIT, PduR_aDcmTransmit, (id), \
                                                                    (ptr) )
#else


 #define PduR_rDcmTransmit(id, ptr)         PduR_aDcmTransmit((id), (ptr))

#endif /* PDUR_MIN_ROUTING_PREBUILD_DCM */


/* Multicast mapping ------------------------------------------------ */

/**
 * @ingroup PDUR_DCM_H
 *      Support function to handle multicast from PduR_DcmTransmit.\n
 *
 * @param in        id                      : multicast ID to be transmitted.\n
 * @param in        PduR_TxPduInfoPtr info  : Pointer to a structure with PDU related data that shall be transmitted:
 *                                            data length and pointer to buffer.\n
 * \n
 * @return          E_OK: Transmit request has been accepted.\n
 *                  E_NOT_OK: Transmit request has not been accepted.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_MF_Dcm_Transmit_Func( VAR(PduIdType, AUTOMATIC) id, PduR_TxPduInfoPtr info );

/* Invalid PDU id handlers ------------------------------------------ */
#define PDUR_IH_Dcm_Transmit_Func    PDUR_DET_API(PduR_invId_UpTransmit)


/* PDUR481: PduR Cancel Transmit Feature */

/* ------------------------------------------------------------------- */
/**
 * @ingroup PDUR_DCM_H
 *      This function is called by the DCM to request a transmission cancellation.\n
 *\n
 * @param in        id: ID of DCM I-PDU to be cancelled the transmission.\n
 *\n
 * @return          E_OK: Cancellation request has been accepted.\n
 *                  E_NOT_OK: Cancellation request has not been accepted.\n
 *
 **************************************************************************************************
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_DcmCancelTransmit( VAR(PduIdType,AUTOMATIC) id);

#if defined(PDUR_CONFIG_SINGLE_TPCANCELTX_LO)
#define PduR_iDcmCancelTransmitID(id)           (id)
#define PduR_iDcmCancelTransmitFunc(id)         (PDUR_CONFIG_SINGLE_TPCANCELTX_LO(CancelTransmit))
#else
#define PduR_iDcmCancelTransmitID(id)           (PDUR_DCM_TX_BASE[(id)].loId)
#define PduR_iDcmCancelTransmitFunc(id)         (PduR_loCancelTransmitTable[(PDUR_DCM_TX_BASE[(id)].loCancelTransmitID)].PduR_loCancelTransmitFunc)
#endif /* PDUR_CONFIG_SINGLE_TPCANCELTX_LO */



/* Interface translation layers ------------------------------------- */
/**
 * @ingroup PDUR_DCM_H
 *
 *This Macro gets generated through code generation which will be mapped to actual API
 */
#define PduR_RF_Dcm_StartOfReception_Func        Dcm_StartOfReception
#define PduR_RF_Dcm_CopyRxData_Func              Dcm_CopyRxData
#define PduR_RF_Dcm_CopyTxData_Func              Dcm_CopyTxData
#define PduR_RF_Dcm_TpRxIndication_Func          Dcm_TpRxIndication
#define PduR_RF_Dcm_TpTxConfirmation_Func        Dcm_TpTxConfirmation

/* Function declaration for monitoring hooks */
#ifdef PDUR_MONITORING_HOOK_DCM
/**
 * @ingroup PDUR_DCM_H
 *
 * function declaration for monitoring hooks
 */
FUNC( void, PDUR_CODE ) Pdur_monitoringHookDcm( VAR(PduR_EventType, AUTOMATIC) event, VAR(PduIdType, AUTOMATIC) id );
#endif

 /**
 * @ingroup PDUR_DCM_H
 *
 * This service primitive is used to request the change of the value of the PDUR_STMIN parameter.\n
 *\n
 * @param in         parameter - Specify the parameter to which the value has to be changed (BS or STmin). \n
 * @param in         Id - Gives the ID of the connection (message) for whose channel the change shall be done.\n
 * @param in         value - The new value of the parameter. \n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_DcmChangeParameter(VAR(PduIdType, AUTOMATIC) id,
                                                           VAR(TPParameterType, AUTOMATIC) parameter,
                                                           VAR(uint16, AUTOMATIC) value);

/**
 * @ingroup PDUR_DCM_H
 *      This service primitive is used to request the change of the value of the PDUR_STMIN parameter.\n
 *\n
 * @param in          parameter - Specify the parameter to which the value has to be read (BS or STmin).\n
 * @param in          id        - Gives the ID of the connection (message).\n
 * @param in          value     - Pointer where the parameter value is stored\n
 *\n
 * @return            E_OK: The STmin value is updated in the buffer provided.\n
 *                    E_NOT_OK: Invalid request / NULL_PTR passed etc.\n
 */
extern FUNC( Std_ReturnType, PDUR_CODE ) PduR_DcmReadParameter(VAR(PduIdType, AUTOMATIC) id,
                                                          VAR(TPParameterType, AUTOMATIC) parameter,
                                                          P2VAR(uint16, AUTOMATIC, PDUR_APPL_DATA) value);


/**
 * @ingroup PDUR_DCM_H
 *
 * Anything after this point will not be placed in the code section.
 */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
#endif /* PDUR_DCM_UP_H */

