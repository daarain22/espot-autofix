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
* $Name______:IPduR$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* Internal header file for library functions */
/**
 * \defgroup IPDUR_H    iPduR - Internal header file for library functions.
 */

#ifndef IPDUR_H
#define IPDUR_H

#include "PduR.h"
#include "PduR_Cfg_SchM.h"
#if (!defined(SCHM_AR_RELEASE_MAJOR_VERSION) || (SCHM_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SCHM_AR_RELEASE_MINOR_VERSION) || (SCHM_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
#include "Det.h"   /* For Det_ReportError() */	 /* Inter Modular Check */
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != PDUR_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != PDUR_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

/* ------------------------------------------------------------------- */
/**
 * @ingroup IPDUR_H
 *
 * Checking for PDUR init state
 * */
#define  PDUR_CHECK_STATE_VOID(sid)                     \
   if ( PduR_State == PDUR_UNINIT )                     \
   {                                                    \
      PDUR_REPORT_ERROR((sid), PDUR_E_INVALID_REQUEST); \
      return;                                           \
   }

/**
 * @ingroup IPDUR_H
 *
 * Returns the state and if the PDU Router has not been initialized (PDUR_UNINIT state) all services except PduR_Init() will
 * report the error PDUR_E_INVALID_REQUEST through the Development Error Tracer (DET) when called
 */

#define  PDUR_CHECK_STATE_RET(sid,ret)                  \
   if ( PduR_State == PDUR_UNINIT )                     \
   {                                                    \
      PDUR_REPORT_ERROR((sid), PDUR_E_INVALID_REQUEST); \
      return (ret);                                       \
   }

/**
 * @ingroup IPDUR_H
 *
 * Checks for invalid pointer.If the pointer is invalid, PDUR_E_NULL_POINTER is reported via DET
 */
#define  PDUR_CHECK_PTR_RET(sid, ptr, ret)                      \
   if ( !(ptr) )                                                \
   {                                                            \
      PDUR_REPORT_ERROR((sid), PDUR_E_NULL_POINTER);        \
      return (ret);                                               \
   }

/**
 * @ingroup IPDUR_H
 *
 * checking for NULL or void pointer
 * */

#define  PDUR_CHECK_PTR_VOID(sid, ptr)                          \
   if ( !(ptr) )                                                \
   {                                                            \
      PDUR_REPORT_ERROR((sid), PDUR_E_NULL_POINTER);        \
      return;                                                   \
   }

/* ------------------------------------------------------------------- */
/* Log check points , required for PDUR testing  */
#ifdef PDUR_LOG_CHECK_POINTS
  /* Section code start
  */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"
/**
 * @ingroup IPDUR_H
 *
 *  This function is used to Log check points for PDUR testing \n
 *
 *  @param  In:      PduR_Log_CheckPoint - This parameter is used to log checkpoints \n
 *
 */
extern FUNC( void, PDUR_CODE ) PduR_Log_CheckPoint(VAR(uint8,AUTOMATIC));

 /* Section code stop
*/
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"
/**
 * @ingroup IPDUR_H
 *
 * PDUR_LOG_CHECK_POINTS
 */
#define PDUR_LOG_CHECK_POINT(serviceId)  PduR_Log_CheckPoint(serviceId);
#else
/**
 * @ingroup IPDUR_H
 *
 * PDUR_LOG_CHECK_POINTS
 */
#define PDUR_LOG_CHECK_POINT(serviceId)  /* nothing */
#endif /* PDUR_LOG_CHECK_POINTS */

/* PDUR_CUBAS_begin 100 */
#if defined(PDUR_DEV_ERROR_DETECT) && (PDUR_DEV_ERROR_DETECT != 0)
/**
 * @ingroup IPDUR_H
 *
 * Instance id is added - Autosar Release2.1
 */
#define PDUR_REPORT_ERROR(serviceId, errorId) Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID /*InstanceID*/ , serviceId, errorId)  /* PDUR_CUBAS 102 */
#else
/**
 * @ingroup IPDUR_H
 *
 * To remove MISRA warning
 */
#define PDUR_REPORT_ERROR(serviceId, errorId) do {} while(0) /* To remove MISRA warning */
#endif
 /* PDUR_CUBAS_end 100 */

/* ------------------------------------------------------------------- */

/**
 * @ingroup IPDUR_H
 *
 * Begin section for code
 */
#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"
/**
* @ingroup IPDUR_H
*
*  This function is to Initialize a multicast state variable to default value. \n
*
*  @param  In:      state - This parameter is used to identify the state of multicast state variable. \n
*
*  @return None \n
*/
extern FUNC( void, PDUR_CODE ) PduR_iInit_multicast(P2VAR( PduR_MS_LoTpTxToUp, AUTOMATIC, PDUR_VAR_NOINIT) state);

/**
 * @ingroup IPDUR_H
 *
 *  This function is to handle TxConfirmation for TP gatewaying, when a single entry buffer
 *  decrements the lock pointer counter for destination PDUs \n
 *
 *  @param  In:      layer - This parameter is used to indicate the PduR layer. \n
 *  @param  In:      gwId  - This parameter is used to indicate the gateway ID. \n
 *  @param  In:      result- This parameter is used to notify the result. \n
 *
 *  @return None \n
 */

extern FUNC( void, PDUR_CODE ) PduR_GF_Tp_Buf_TxConfirmation( VAR(PduR_LayerType,AUTOMATIC) layer,
                                                              VAR(PduIdType,AUTOMATIC) gwId,
                                                              VAR(NotifResultType,AUTOMATIC) result );
/**
 * @ingroup IPDUR_H
 *
 *  PduR_GF_Tp_FIFO_TxConfirmation is used to handle TxConfirmation for TP gatewaying, when a FIFO is being used \n
 *
 *  @param  In:      layer - This parameter is used to indicate the PduR layer \n
 *  @param  In:      gwId  - This parameter is used to indicate the gateway ID \n
 *  @param  In:      result- This parameter is used to notify the result \n
 *
 *  @return None \n
 */
extern FUNC( void, PDUR_CODE ) PduR_GF_Tp_FIFO_TxConfirmation( VAR(PduR_LayerType, AUTOMATIC) layer,
                                                               VAR(PduIdType, AUTOMATIC) gwId,
                                                               VAR(NotifResultType, AUTOMATIC) result);

/**
 * @ingroup IPDUR_H
 *
 * End section for code
 */
#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/* ------------------------------------------------------------------- */
/**
 * @ingroup IPDUR_H
 *
 * FIFO routines
 */
#define PDUR_FIFO_INC_AND_WRAP(fifo, val)                         \
   do {                                                           \
      (val) = (val) + (fifo)->eltSize;                              \
      if ((val) >= ((fifo)->begin + ((fifo)->eltSize * (fifo)->nrElts))) {  \
         (val) = (fifo)->begin;                                     \
      }                                                           \
   } while (0)


/* ------------------------------------------------------------------- */
/* Flags */

/* These flags share a byte with the count of the number of lower layers which we are gatewaying
 * to, therefore they should have large values. */
/**
 * @ingroup IPDUR_H
 *
 * This flag share a byte with the count of the number of lower layers which we are gatewaying
 * to, therefore they should have large values. This is used for the need of Tx \n
 */
#define PDUR_GW_TP_NEED_TX    ((uint8)0x40)
/**
 * @ingroup IPDUR_H
 *
 * This flag share a byte with the count of the number of lower layers which we are gatewaying
 * to, therefore they should have large values. This is used when transmit is called \n
 */
#define PDUR_GW_TP_TX_CALLED  ((uint8)0x20)
/**
 * @ingroup IPDUR_H
 *
 * This flag share a byte with the count of the number of lower layers which we are gatewaying
 * to, therefore they should have large values. This is used when transmit is failed \n
 */
#define PDUR_GW_TP_TX_FAILED  ((uint8)0x80)

#endif /* IPDUR_H */

/*<BASDKey>
*********************************************************************************************************
*End of header file:$Name_____:$
*********************************************************************************************************
</BASDKey>*/
