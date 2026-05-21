/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */

#ifndef _BSWM_CFG_MRP_H
#define _BSWM_CFG_MRP_H

/* STANDARD TYPES INCLUDE FILE */

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/* DEFINITION OF GLOBAL MACROS */

#define BSWM_CANSM_ENABLED              (TRUE)

#define BSWM_COMM_ENABLED               (TRUE)

#define BSWM_DCM_ENABLED                (TRUE)

#define BSWM_DEV_ERROR_DETECT           (TRUE)

#define BSWM_ECUM_ENABLED               (TRUE)

#define BSWM_ETHSM_ENABLED              (FALSE)

#define BSWM_FRSM_ENABLED               (FALSE)

#define BSWM_GENERIC_REQUEST_ENABLED    (TRUE)

#define BSWM_LINSM_ENABLED              (FALSE)

#define BSWM_LINTP_ENABLED              (FALSE)

#define BSWM_NVM_ENABLED                (TRUE)

#define BSWM_SCHM_ENABLED                (TRUE)

#define BSWM_SD_ENABLED                 (FALSE)

#define BSWM_VERSIONINFO_API            (TRUE)

#define BSWM_WDGM_ENABLED               (TRUE)

#define BSWM_RB_COMMPNC_ENABLED         (FALSE)

#define BSWM_DEBUG                      (FALSE)

#if ( BSWM_ETHSM_ENABLED == TRUE)
#define BSWM_RB_ETHSM_AR4_1_1_USED            (TRUE)
#endif

#define BSWM_RB_INTRPTQUEUE_MAXSIZE     (1)

#define BSWM_CFG_MULTICORE_ENABLED     (TRUE)
#define BSWM_PDUGRPSWT_USED             (TRUE)   /* BswMPduGroupSwitch is used at least in one action list */

#define BSWM_PRV_DMCNTRL_USED             (FALSE)  /* DeadlineMonitoringControl action is not configured */

/* INCLUDE FILES */

#include "EcuM.h"
#if (!defined(ECUM_AR_RELEASE_MAJOR_VERSION) || (ECUM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(ECUM_AR_RELEASE_MINOR_VERSION) || (ECUM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "CanSM.h"
#if (!defined(CANSM_AR_RELEASE_MAJOR_VERSION) || (CANSM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANSM_AR_RELEASE_MINOR_VERSION) || (CANSM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Com.h"
/* Todo version macros not updated in Com
 #if (!defined(COM_AR_RELEASE_MAJOR_VERSION) || (COM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
 #endif
 #if (!defined(COM_AR_RELEASE_MINOR_VERSION) || (COM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
 #error "AUTOSAR minor version undefined or mismatched"
 #endif
 */

#include "ComM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "PduR.h"
/*Todo version macros not updated in PduR
 #if (!defined(PDUR_AR_RELEASE_MAJOR_VERSION) || (PDUR_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
 #endif
 #if (!defined(PDUR_AR_RELEASE_MINOR_VERSION) || (PDUR_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
 #error "AUTOSAR minor version undefined or mismatched"
 #endif
 */

#include "Dcm.h"
/* Todo version macros not updated in Dcm
 #if (!defined(DCM_AR_RELEASE_MAJOR_VERSION) || (DCM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
 #endif
 #if (!defined(DCM_AR_RELEASE_MINOR_VERSION) || (DCM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
 #error "AUTOSAR minor version undefined or mismatched"
 #endif
 */

#include "NvM.h"
#if (!defined(NVM_AR_RELEASE_MAJOR_VERSION) || (NVM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NVM_AR_RELEASE_MINOR_VERSION) || (NVM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Nm.h"
/* Todo version macros not updated in Nm
 #if (!defined(NM_AR_RELEASE_MAJOR_VERSION) || (NM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
 #error "AUTOSAR major version undefined or mismatched"
 #endif
 #if (!defined(NM_AR_RELEASE_MINOR_VERSION) || (NM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
 #error "AUTOSAR minor version undefined or mismatched"
 #endif
 */

#include "Os.h"
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "BswM_Types.h"
#include "BswM_Cfg_ModeManagerId.h"
#include "BswM_Prv_IntrptQueue.h"
#include "BswM_Prv_ProcessDelayedReqst.h"

#if ( BSWM_CANSM_ENABLED == TRUE )
#include "BswM_CanSM.h"
#endif

#if ( BSWM_COMM_ENABLED == TRUE )
#include "BswM_ComM.h"
#endif

#if ( BSWM_DCM_ENABLED == TRUE )
#include "BswM_DCM.h"
#endif

#if ( BSWM_ECUM_ENABLED == TRUE )
#include "BswM_EcuM.h"
#endif

#if ( BSWM_LINSM_ENABLED == TRUE )
#include "BswM_LinSM.h"
#endif

#if ( BSWM_LINTP_ENABLED == TRUE )
#include "BswM_LinTp.h"
#endif

#if ( BSWM_FRSM_ENABLED == TRUE )
#include "BswM_FrSM.h"
#endif

#if ( BSWM_NVM_ENABLED == TRUE )
#include "BswM_NvM.h"
#endif

#if ( BSWM_ETHSM_ENABLED == TRUE )
#include "BswM_EthSM.h"
#endif

#if ( BSWM_WDGM_ENABLED == TRUE )
#include "BswM_WdgM.h"
#endif

#if ( BSWM_SD_ENABLED == TRUE )
#include "BswM_Sd.h"
#endif

/* DEFINITION OF GLOBAL MACROS */

#define BSWM_ANY_REQ_DFRD               (TRUE) /* At least one deferred request is configured */

/* BswMNvmServices : Identifies the Nvm job which is related to the mode request - BswMNvMJobModeIndication.*/

#define BSWM_NVMWRITEALL                (0x0d)

#define BSWM_NVMREADALL                 (0x0c)

#ifdef NVM_SERVICE_ID_RB_FIRST_INIT_ALL
#define BSWM_NVMRBFIRSTINITALL             (NVM_SERVICE_ID_RB_FIRST_INIT_ALL)
#endif /* NVM_SERVICE_ID_RB_FIRST_INIT_ALL */

#ifdef NVM_SERVICE_ID_RB_REMOVE_NON_RESISTANT
#define BSWM_NVMRBREMOVENONRESISTANT       (NVM_SERVICE_ID_RB_REMOVE_NON_RESISTANT)
#endif /* NVM_SERVICE_ID_RB_REMOVE_NON_RESISTANT */

#define BSWM_NO_OF_RULES                (8)   /* Number Of Rules Available in the Configuration */

#if (CPU_TYPE < CPU_TYPE_16)
#define BSWM_USR_MAX_MODE               (0xFF)    /* Maximum mode that can be requested by a generic user in 8-bit platform */
#else
#define BSWM_USR_MAX_MODE               (0xFFFF)  /* Maximum mode that can be requested by a generic user in non 8-bit platform */
#endif

#define BSWM_NO_OF_COMM_CHANNELS        (2) /* configured ComM channels */

#define BSWM_NO_OF_COMMPNC              (0) /* configured ComM PNCs */

#define BSWM_NO_OF_DCMCOMM_CHANNELS     (1) /* configured DcmComM channels */

#define BSWM_NO_OF_CANSM_CHANNELS       (2) /* configured CanSM channels */

#define BSWM_NO_OF_LINSM_CHANNELS       (0) /* configured LinSM channels */

#define BSWM_NO_OF_LINSMSCH_CHANNELS    (0) /* configured Schedules corresponding to LinSM channels */

#define BSWM_NO_OF_LINTP_CHANNELS       (0) /* configured LinTp channels */

#define BSWM_NO_OF_FRSM_CHANNELS        (0) /* configured FrSM channels */

#define BSWM_NO_OF_ETHSM_CHANNELS       (0) /* configured EthSM channels */

#define BSWM_NO_OF_ECUM_WKP_SOURCES     (0) /* configured EcuM wakeup sources */

#define BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS     (0) /* configured Sd ClientService HandleIds */

#define BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS     (0) /* configured Sd ConsumedEventGroup HandleIds */

#define BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS     (0) /* configured Sd EventHandler HandleIds */

#define BSWM_NO_OF_NVM_SERVICE_IDS          (0)  /* configured NvM services */

#define BSWM_NVM_LIST_DELIMITER         (0)  /* configured NvM Requests */

#define BSWM_NO_OF_RTESTART_COREIDS          (0)  /* configured CoreID's for Rte Start */

#define BSWM_NO_OF_RTESTOP_COREIDS          (0)  /* configured CoreID's for Rte Stop */

/* CanSM Indication -- Indexes of the CanSM Channels referenced by BswM */
#define BSWM_IDX_CANSTATEMANAGERNETWORKS_PT_CAN          (0)
#define BSWM_IDX_CANSTATEMANAGERNETWORKS_APPL_CAN          (1)

/* COMM Indication -- Indexes of the ComM Channels referenced by BswM */
#define BSWM_IDX_COMMCHANNEL_PT_CAN          (0)
#define BSWM_IDX_COMMCHANNEL_APPL_CAN          (1)

/* DCM COMM Indication -- Indexes of the DcmComM Channels referenced by BswM */
#define BSWM_IDX_DCMCOMMCHANNEL_PT_CAN       (0)

/******************************************************************************/
/* To define no return values for Actions */
/* E_OK 0x00, E_NOT_OK   0x01 */
#define BSWM_NO_RET_VALUE   0x03

/*--------------------------------------------------------------------------*/
/*- exported data types                                                    -*/
/*--------------------------------------------------------------------------*/

/* Enum to define Request processing possibilities */
typedef enum {
	BSWM_DEFERRED, BSWM_IMMEDIATE
} BswM_ReqProcessing_ten;

/* Structure to hold the Mode request information which are common for all Mode requests */
typedef struct {
	const BswM_ReqProcessing_ten ReqProcessing_en; /* Request processing */
	boolean ModeReqVld_bl;
} BswM_ModeManagement_tst;

/* Enum defines the "previous evaluation result" of a rule to be used after initialization of the BswM */
typedef enum {
	BSWM_FALSE, BSWM_TRUE, BSWM_UNDEFINED
} BswM_RuleInitState_ten;

/******************************************************************************/

/* Declaration of Mode request state Variables */

#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

#define BSWM_START_SEC_VAR_INIT_16
#include "BswM_Cfg_MemMap.h"

/* Interrupt data buffer */
extern VAR(BswM_Prv_IntrptQueueBuf_tst, BSWM_VAR) BswM_Prv_BufIntrptQueue_ast[BSWM_RB_INTRPTQUEUE_MAXSIZE];

#define BSWM_STOP_SEC_VAR_INIT_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

/* Interrupt buffer info(Head index, Tail index)  */
extern VAR(BswM_Prv_IntrptQueueInfo_tst, BSWM_VAR) BswM_Prv_InfoIntrptQueue_st;

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if (BSWM_GENERIC_REQUEST_ENABLED == TRUE)

#if (BSWM_NO_OF_USERS > 0)
/* Mode Request */
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern CONST(BswM_UserType, BSWM_CONST) BswM_Prv_idUsrTab_cauo[BSWM_NO_OF_USERS];

extern CONST(BswM_ModeType, BSWM_CONST) BswM_Prv_MaxMode_idUsrTab_cauo[BSWM_NO_OF_USERS];

#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_ModeReq_ab[BSWM_NO_OF_USERS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(BswM_ModeType, BSWM_VAR) BswM_Prv_ModeReq_auo[BSWM_NO_OF_USERS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_ModeReqInfo_ast[BSWM_NO_OF_USERS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_USERS > 0 ) */

#endif /* ( BSWM_GENERIC_REQUEST_ENABLED == TRUE ) */
#endif /* BSWM_GENERIC_REQUEST_ENABLED */

#ifdef BSWM_COMM_ENABLED
#if (BSWM_COMM_ENABLED == TRUE)

#if (BSWM_NO_OF_COMM_CHANNELS > 0)
/* ComM */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idComMChnTab_cau8[BSWM_NO_OF_COMM_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_ComMMode_ab[BSWM_NO_OF_COMM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(ComM_ModeType, BSWM_VAR) BswM_Prv_ComMChnMode_aen[BSWM_NO_OF_COMM_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_ComMModeInfo_ast[BSWM_NO_OF_COMM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif  /* ( BSWM_NO_OF_COMM_CHANNELS > 0 ) */

#endif /* ( BSWM_COMM_ENABLED == TRUE ) */
#endif /* BSWM_COMM_ENABLED */

#ifdef BSWM_RB_COMMPNC_ENABLED
#if (BSWM_RB_COMMPNC_ENABLED == TRUE)

#if (BSWM_NO_OF_COMMPNC > 0)
/* ComM */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idComMPncTab_cau8[BSWM_NO_OF_COMMPNC];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_ComMPncMode_ab[BSWM_NO_OF_COMMPNC];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(ComM_PncModeType, BSWM_VAR) BswM_Prv_ComMPncMode_aen[BSWM_NO_OF_COMMPNC];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_ComMPncModeInfo_ast[BSWM_NO_OF_COMMPNC];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif  /* ( BSWM_NO_OF_COMMPNC > 0 ) */

#endif /* ( BSWM_RB_COMMPNC_ENABLED == TRUE ) */
#endif /* BSWM_RB_COMMPNC_ENABLED */

#ifdef BSWM_DCM_ENABLED
#if (BSWM_DCM_ENABLED == TRUE)

#if (BSWM_NO_OF_DCMCOMM_CHANNELS > 0)

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idDcmComMChnTab_cau8[BSWM_NO_OF_DCMCOMM_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_DcmReqComMode_ab[BSWM_NO_OF_DCMCOMM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(Dcm_CommunicationModeType, BSWM_VAR) BswM_Prv_DcmComMode_aen[BSWM_NO_OF_DCMCOMM_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_DcmComModeInfo_ast[BSWM_NO_OF_DCMCOMM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_DCMCOMM_CHANNELS > 0 ) */

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_DcmAppUpdIndModeInfo_st;

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_DcmAppUpdInd_b;

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_DCM_ENABLED == TRUE ) */
#endif /* BSWM_DCM_ENABLED */

#ifdef BSWM_LINSM_ENABLED
#if (BSWM_LINSM_ENABLED == TRUE)

#if (BSWM_NO_OF_LINSM_CHANNELS > 0)

/* LinSM Mode */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idLinSMChnTab_cau8[BSWM_NO_OF_LINSM_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_LinSmMode_ab[BSWM_NO_OF_LINSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(LinSM_ModeType, BSWM_VAR) BswM_Prv_LinSmChnMode_aen[BSWM_NO_OF_LINSM_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_LinSmModeInfo_ast[BSWM_NO_OF_LINSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_LINSM_CHANNELS > 0 ) */

#if (BSWM_NO_OF_LINSMSCH_CHANNELS > 0)
/* LinSM Schedule */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idLinSMSchChnTab_cau8[BSWM_NO_OF_LINSMSCH_CHANNELS];

extern CONST(uint8, BSWM_CONST) BswM_Prv_idLinSMMaxSchTab_cau8[BSWM_NO_OF_LINSMSCH_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_LinSmSch_ab[BSWM_NO_OF_LINSMSCH_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(LinIf_SchHandleType, BSWM_VAR) BswM_Prv_LinSmSchMode_au8[BSWM_NO_OF_LINSMSCH_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_LinSmSchInfo_ast[BSWM_NO_OF_LINSMSCH_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif  /* ( BSWM_NO_OF_LINSMSCH_CHANNELS > 0 ) */

#endif /* ( BSWM_LINSM_ENABLED == TRUE ) */
#endif /* BSWM_LINSM_ENABLED */

#ifdef BSWM_LINTP_ENABLED
#if (BSWM_LINTP_ENABLED == TRUE)

#if (BSWM_NO_OF_LINTP_CHANNELS > 0)
/* LinTp */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idLinTPChnTab_cau8[BSWM_NO_OF_LINTP_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_LinTpMode_ab[BSWM_NO_OF_LINTP_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(LinTp_Mode, BSWM_VAR) BswM_Prv_LinTpChnMode_aen[BSWM_NO_OF_LINTP_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_LinTpModeInfo_ast[BSWM_NO_OF_LINTP_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif  /* ( BSWM_NO_OF_LINTP_CHANNELS > 0 ) */

#endif /* ( BSWM_LINTP_ENABLED == TRUE ) */
#endif /* BSWM_LINTP_ENABLED */

#ifdef BSWM_CANSM_ENABLED
#if (BSWM_CANSM_ENABLED == TRUE)

#if (BSWM_NO_OF_CANSM_CHANNELS > 0)

/* CanSM */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idCanSMChnTab_cau8[BSWM_NO_OF_CANSM_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_CanSMState_ab[BSWM_NO_OF_CANSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(CanSM_BswMCurrentStateType, BSWM_VAR) BswM_Prv_CanSMChnState_aen[BSWM_NO_OF_CANSM_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_CanSMStateInfo_ast[BSWM_NO_OF_CANSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_CANSM_CHANNELS > 0 ) */

#endif /* ( BSWM_CANSM_ENABLED == TRUE ) */
#endif /* BSWM_CANSM_ENABLED */

#ifdef BSWM_ECUM_ENABLED
#if (BSWM_ECUM_ENABLED == TRUE)
/* EcuM */
#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_EcuMModeInfo_st;

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

extern VAR(EcuM_StateType, BSWM_VAR) BswM_Prv_EcuMMode_u8;

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

#if (BSWM_NO_OF_ECUM_WKP_SOURCES > 0)

/* EcuM Wakeup */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idEcuMWakSrcTab_cau8[BSWM_NO_OF_ECUM_WKP_SOURCES];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_EcuMWakeup_ab[BSWM_NO_OF_ECUM_WKP_SOURCES];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(EcuM_WakeupStatusType, BSWM_VAR) BswM_Prv_EcuMWakeup_au8[BSWM_NO_OF_ECUM_WKP_SOURCES];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_EcuMWakeupInfo_ast[BSWM_NO_OF_ECUM_WKP_SOURCES];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_ECUM_WKP_SOURCES > 0 ) */

#endif /* ( BSWM_ECUM_ENABLED == TRUE ) */
#endif /* BSWM_ECUM_ENABLED */

#ifdef BSWM_ETHSM_ENABLED
#if (BSWM_ETHSM_ENABLED == TRUE)

#if (BSWM_NO_OF_ETHSM_CHANNELS > 0)
/* EthSM */
#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idEthSMChnTab_cau8[BSWM_NO_OF_ETHSM_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_EthSMState_ab[BSWM_NO_OF_ETHSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(EthSM_NetworkModeStateType, BSWM_VAR) BswM_Prv_EthSMChnState_aen[BSWM_NO_OF_ETHSM_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_EthSMStateInfo_ast[BSWM_NO_OF_ETHSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_ETHSM_CHANNELS > 0 ) */

#endif /* ( BSWM_ETHSM_ENABLED == TRUE ) */
#endif /* BSWM_ETHSM_ENABLED */

#ifdef BSWM_NVM_ENABLED
#if (BSWM_NVM_ENABLED == TRUE)

#if (BSWM_NVM_LIST_DELIMITER > 0)

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

extern CONST(uint16, BSWM_CONST) BswM_Prv_idNvMCrntBlkModeTab_cau16[BSWM_NVM_LIST_DELIMITER];

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_NvMReqCrntBlkMode_ab[BSWM_NVM_LIST_DELIMITER];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(NvM_RequestResultType, BSWM_VAR) BswM_Prv_NvMCrntBlkMode_aen[BSWM_NVM_LIST_DELIMITER];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_NvMCrntBlkModeInfo_ast[BSWM_NVM_LIST_DELIMITER];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NVM_LIST_DELIMITER > 0 ) */

#if (BSWM_NO_OF_NVM_SERVICE_IDS > 0)

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idNvMServTab_cau8[BSWM_NO_OF_NVM_SERVICE_IDS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_NvMReqCrntJbMode_ab[BSWM_NO_OF_NVM_SERVICE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(NvM_RequestResultType, BSWM_VAR) BswM_Prv_NvMCrntJbMode_aen[BSWM_NO_OF_NVM_SERVICE_IDS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_NvMCrntJbModeInfo_ast[BSWM_NO_OF_NVM_SERVICE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_NVM_SERVICE_IDS > 0 ) */

#endif /* ( BSWM_NVM_ENABLED == TRUE ) */
#endif /* BSWM_NVM_ENABLED */

#ifdef BSWM_SD_ENABLED
#if (BSWM_SD_ENABLED == TRUE)

#if (BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0)

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

extern CONST(uint16, BSWM_CONST) BswM_Prv_idSdClientServiceTab_cau16[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS];

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_SdClientService_ab[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(Sd_ClientServiceCurrentStateType, BSWM_VAR) BswM_Prv_StateSdClientService_aen[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_SdClientServiceInfo_ast[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0 ) */

#if (BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0)

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

extern CONST(uint16, BSWM_CONST) BswM_Prv_idSdConsumedEventGroupTab_cau16[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS];

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_SdConsumedEventGroup_ab[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(Sd_ConsumedEventGroupCurrentStateType, BSWM_VAR) BswM_Prv_StateSdConsumedEventGroup_aen[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_SdConsumedEventGroupInfo_ast[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0 ) */

#if (BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0)

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

extern CONST(uint16, BSWM_CONST) BswM_Prv_idSdEventHandleTab_cau16[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS];

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_SdEventHandler_ab[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(Sd_EventHandlerCurrentStateType, BSWM_VAR) BswM_Prv_StateSdEventHandler_aen[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_SdEventHandlerInfo_ast[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0 ) */

#endif /* ( BSWM_SD_ENABLED == TRUE ) */
#endif /* BSWM_SD_ENABLED */

#ifdef BSWM_FRSM_ENABLED
#if (BSWM_FRSM_ENABLED == TRUE)
/* FrSM */
#if (BSWM_NO_OF_FRSM_CHANNELS > 0)

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

extern CONST(uint8, BSWM_CONST) BswM_Prv_idFrSMChnTab_cau8[BSWM_NO_OF_FRSM_CHANNELS];

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_FrSMState_ab[BSWM_NO_OF_FRSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(FrSM_BswM_StateType, BSWM_VAR) BswM_Prv_FrSMChnState_aen[BSWM_NO_OF_FRSM_CHANNELS];

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_FrSMStateInfo_ast[BSWM_NO_OF_FRSM_CHANNELS];

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif  /* ( BSWM_NO_OF_FRSM_CHANNELS > 0 ) */

#endif /* ( BSWM_FRSM_ENABLED == TRUE ) */
#endif /* BSWM_FRSM_ENABLED */

#ifdef BSWM_WDGM_ENABLED
#if ( BSWM_WDGM_ENABLED == TRUE )
/* WdgM */
#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

extern VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_WdgMApp_b;

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

extern VAR(ApplicationType, BSWM_VAR) BswM_Prv_WdgMApp_u8;

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

extern VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_WdgMAppInfo_st;

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_WDGM_ENABLED == TRUE ) */
#endif /* BSWM_WDGM_ENABLED */

#endif /* BSWM_CFG_MRP_H */

