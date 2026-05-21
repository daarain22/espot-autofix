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
* $Namespace_:\Comp\CanNm$
* $Class_____:H$
* $Name______:CanNm_Priv$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef CANNM_PRIV_H
#define CANNM_PRIV_H

/**
 * \defgroup CANNM_PRIV_H    CanNm_Priv - Private Function of CanNm.
 * \n
 */

/**
 ***************************************************************************************************
 * \module description
 *                      Can NM private header file.
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "CanNm.h"

#include "CanNm_Cfg_SchM.h"
#if (!defined(SCHM_AR_RELEASE_MAJOR_VERSION) || (SCHM_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SCHM_AR_RELEASE_MINOR_VERSION) || (SCHM_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "CanNm_Cbk.h"

#include "Dem.h"
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "CanSM.h"
#if (!defined(CANSM_AR_RELEASE_MAJOR_VERSION) || (CANSM_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANSM_AR_RELEASE_MINOR_VERSION) || (CANSM_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


#if ( CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
#include "PduR_CanNm.h"
#if (!defined(PDUR_AR_RELEASE_MAJOR_VERSION) || (PDUR_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PDUR_AR_RELEASE_MINOR_VERSION) || (PDUR_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 * @ingroup CANNM_PRIV_H
 *
 * get current Sw Free Running time
 */
#define CanNm_GetCurrFRTime()                                 (RamPtr_ps->ctSwFrTimer)


/**
 * @ingroup CANNM_PRIV_H
 *
 *  Check whether a certain timer has timed-out or not
 */
#define CanNm_TimerExpired(PrevTimeStamp, Timeout)            ((CanNm_GetCurrFRTime() - (PrevTimeStamp)) >= (Timeout))


/**
 * @ingroup CANNM_PRIV_H
 *
 * Start the timer Timer
 */
#define CanNm_StartTimer(Timer)                               ((Timer) = (CanNm_GetCurrFRTime()))

/* Definition for variables to hold the Pdu position */
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro when Byte 0 is used
 */
#define CANNM_PDU_BYTE_0                    0x00

/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro when Byte 1 is used
 */
#define CANNM_PDU_BYTE_1                    0x01

/**
 * @ingroup CANNM_PRIV_H
 *
 * macro when Node Identification is not used
 */
#define CANNM_PDU_OFF                       0xFFu

/**
 * @ingroup CANNM_PRIV_H
 *
 * macro used for Default user byte
 */
#define CANNM_DEFAULT_USER_BYTE             0xFFu


/**
 * @ingroup CANNM_PRIV_H
 *
 * Used for invalid handle ids
 */
#define CANNM_INVALID_HANDLE                   0xFFu


/**
 * @ingroup CANNM_PRIV_H
 *
 * Used to read the Repeat Message bit
 */
#define CANNM_READ_RPTMSG_MASK              0x01


/**
 * @ingroup CANNM_PRIV_H
 *
 * Used to reset the Repeat Message Bit inside Control Bit Vector
 */
#define CANNM_RESET_RPTMSG_MASK             0xFEu


/**
 * @ingroup CANNM_PRIV_H
 *
 * Used to reset the Control Bit Vector
 */
#define CANNM_RESET_CONTROL_BIT_VECTOR_MASK 0x00u


/**
 * @ingroup CANNM_PRIV_H
 *
 * Used to read the NM Coord bits
 */
#define CANNM_READ_NMCOORD_MASK             0x06


/**
 * @ingroup CANNM_PRIV_H
 *
 * Position of the PNI status in CBV
 */
#define CANNM_CBV_PNI_STATUS                0x40


/**
 * @ingroup CANNM_PRIV_H
 *
 * Position of the active wakeup bit position in CBV
 */
#define CANNM_ACTIVE_WAKEUP_BIT_POS         (0x10)


/* Service IDs of CanNm APIs */

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANNM_SID_INIT                              (0)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_PassiveStartUp
 */
#define CANNM_SID_PASSIVESTARTUP                    (0x01)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_NetworkRequest
 */
#define CANNM_SID_NETWORKREQUEST                    (0x02)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_NetworkRelease
 */
#define CANNM_SID_NETWORKRELEASE                    (0x03)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_DisableCommunication
 */
#define CANNM_SID_DISABLECOMMUNICATION              (0x0C)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_EnableCommunication
 */
#define CANNM_SID_ENABLECOMMUNICATION               (0x0D)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_SetUserData
 */
#define CANNM_SID_SETUSERDATA                       (0x04)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_GetUserData
 */
#define CANNM_SID_GETUSERDATA                       (0x05)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANNM_SID_GETNODEIDENTIFIER                 (0x06)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANNM_SID_GETLOCALNODEIDENTIFIER            (0x07)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANNM_SID_REPEATMESSAGEREQUEST              (0x08)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_GetPduData
 */
#define CANNM_SID_GETPDUDATA                        (0x0A)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_GetState
 */
#define CANNM_SID_GETSTATE                          (0x0B)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANNM_SID_GETVERSIONINFO                    (0xF1)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_RequestBusSynchronization
 */
#define CANNM_SID_REQUESTBUSSYNCHRONIZATION         (0xC0)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_CheckRemoteSleepIndication
 */
#define CANNM_SID_CHECKREMOTESLEEPINDICATION        (0xD0)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANNM_SID_TRANSMIT                          (0x14)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_SetCoordBits
 */
#define CANNM_SID_SETCOORDBITS                      (0x15)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_TxConfirmation
 */
#define CANNM_SID_TXCONFIRMATION                    (0x40)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_RxIndication
 */
#define CANNM_SID_RXINDICATION                      (0x42)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see CanNm_InternalMainProcess
 */
#define CANNM_SID_MAINFUNCTION                      (0x13)

/**
 * @ingroup CANNM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define CANNM_SID_CONFIRMPNAVAILABILITY                (0x16)

#if (CANNM_DEV_ERROR_DETECT != STD_OFF)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macros For functions with return type as 'void'.
 */
#define CANNM_DET_REPORT_ERROR(CONDITION,InstanceId, ApiId, ErrorId)                                              \
                                   if(CONDITION)                                                                \
                                   {                                                                            \
                                        Det_ReportError((CANNM_MODULE_ID),(InstanceId),(ApiId),(ErrorId));      \
                                        return;                                                                 \
                                   }
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macros For functions with return type as 'Nm_ReturnType'
 */
#define CANNM_DET_REPORT_ERROR_NOK(CONDITION,InstanceId, ApiId, ErrorId)                                         \
                                   if(CONDITION)                                                                \
                                   {                                                                            \
                                        Det_ReportError((CANNM_MODULE_ID),(InstanceId),(ApiId),(ErrorId));      \
                                        return NM_E_NOT_OK;                                                     \
                                   }

#else
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macros For functions with return type as 'void'.
 */
#define CANNM_DET_REPORT_ERROR(CONDITION,InstanceId, ApiId, ErrorId)       do{}while(0);

/**
 * @ingroup CANNM_PRIV_H
 *
 * Macros For functions with return type as 'Nm_ReturnType'
 */
#define CANNM_DET_REPORT_ERROR_NOK(CONDITION,InstanceId, ApiId, ErrorId)       do{}while(0);

#endif

/*
 ***************************************************************************************************
 * Macros
 ***************************************************************************************************
 */

/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to get RemoteSleepInd status which is used to check remote sleep indication takes place or not.
 */
#define CANNM_REMOTE_SLEEP_DETECTED()         ((RamPtr_ps->stRemoteSleepInd) != (FALSE))

/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to Reset RemoteSleepInd status
 */
#define CANNM_RESET_REMOTE_SLEEP()            ((RamPtr_ps->stRemoteSleepInd) = (FALSE))

/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to Set RemoteSleepInd status
 */
#define CANNM_SET_REMOTE_SLEEP()              ((RamPtr_ps->stRemoteSleepInd) = (TRUE))

/***** GETTERS for config parameters ******/
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to get Partial Networking enabled status
 */
#define CANNM_GetPnEnabledStatus(ConfigPtr_pcs)            ((ConfigPtr_pcs)->PnEnabled_b)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to get All Nm Message Keep Awake status
 */
#define CANNM_GetAllNmMessagesKeepAwake(ConfigPtr_pcs)    ((ConfigPtr_pcs)->AllNmMessagesKeepAwake_b)
#if (CANNM_ERACALC_ENABLED != STD_OFF)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to get ERA Calculation enabled status
 */
#define CANNM_GetEraEnabledStatus(ConfigPtr_pcs)            ((ConfigPtr_pcs)->EraCalcStatus_b)
#endif
/***** GETTERS & SETTERS for RAM parameters ******/
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to get PN message filtering enabled status
 */
#define CANNM_GetPnMsgFilteringStatus(RamPtr_ps)                ((RamPtr_ps)->PnMsgFilteringEnabled_u8)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to Set PN message filtering enabled status
 */
#define CANNM_SetPnMsgFilteringStatus(RamPtr_ps)                ((RamPtr_ps)->PnMsgFilteringEnabled_u8 = 0x01)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to Reset PN message filtering enabled status
 */
#define CANNM_ResetPnMsgFilteringStatus(RamPtr_ps)            ((RamPtr_ps)->PnMsgFilteringEnabled_u8 = 0x00)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to calculate ERA Start index
 */

#define CANNM_GetStartIndex_ERAStatus(ChannelOffset)        ((ChannelOffset) * CANNM_PN_INFOLENGTH)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Macro to calculate ERA Timer Start index
 */

#define CANNM_GetStartIndex_ERATimer(ChannelOffset)        ((ChannelOffset) * CANNM_NUMBER_OF_PNS)

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/**
 * @ingroup CANNM_PRIV_H
 * RAM data structure\n
 * typedef struct
 *  {\n
 *   PduInfoType         Pdu_s;                      To store Tx PDU information   \n
 *   CanNm_TimerType     ctSwFrTimer;                Free running Timer    \n
 *   CanNm_TimerType     MsgCyclePeriod;             To hold the timer values \n
 *   CanNm_TimerType     PrevMsgCycleTimestamp;      To monitor the message cycle timer \n
 *   CanNm_TimerType     PrevMsgTimeoutTimestamp;    To monitor the timeout timer  \n
 *   CanNm_TimerType     ctRepeatMessageTimer;       monitors Repeat Message Time   \n
 *   CanNm_TimerType     ctNMTimeoutTimer;           monitors NM-Timeout Time   \n
 *   CanNm_TimerType     ctWaitBusSleepTimer;        monitors Wait Bus Sleep \n
 *   CanNm_TimerType     ctRemoteSleepIndTimer;      monitors Remote Sleep indication time\n
 *   uint8               RxBuffer_au8[8];            To store the received Pdu    \n
 *   uint8               TxBuffer_au8[8];            To store the Tx Pdu        \n
 *   uint8               State_u8;                   stores current NM state        \n
 *   uint8               NetworkReqState_u8;         stores current Network Request state     \n
 *   uint8               UserDataBuffer_au8[8];      To store the received User bytes \n
 *   uint8               Mode_u8;                    stores current NM mode \n
 *   uint8               RxNodeId_u8;                To store the received Node Id   \n
 *   uint8               RxCtrlBitVector_u8;         To store the received Control bit vector   \n
 *   uint8               TxCtrlBitVector_u8;         To store the Tx Control bit vector    \n
 *   uint8               ImmediateNmTx_u8;           To store number of Immediate Nm Pdus to be transmitted \n
 *   #if (CANNM_PN_ENABLED != STD_OFF)\n
 *   uint8               PnMsgFilteringEnabled_u8;   Is PN active for this channel, at a given point of time \n
 *   boolean             PnHandleMultipleNetworkRequests_b; Flag to store pn multiple network request handle status \n
 *   #endif\n
 *   boolean             MsgTxStatus_b;              To maintain the status of message \n
 *   #if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)\n
 *   boolean             TxRptMsgStatus_b;           To maintain the status of repeat message bit   \n
 *   #endif\n
 *   boolean             RxIndication_b;             stores Rx indication      \n
 *   boolean             TxConfirmation_b;           stores Tx confirmation    \n
 *   boolean             RxStatus_b;                 holds reception status for one NM Sleep-Cycle  \n
 *  boolean             stCanNmComm;                stores CanNm communication status     \n
 *   boolean             stRemoteSleepInd;           stores Remote Sleep Indication status      \n
 *  } CanNm_RamType;
 */

typedef struct
{
    PduInfoType         Pdu_s;
    CanNm_TimerType     ctSwFrTimer;
    CanNm_TimerType     MsgCyclePeriod;
    CanNm_TimerType     PrevMsgCycleTimestamp;
    CanNm_TimerType     PrevMsgTimeoutTimestamp;
    CanNm_TimerType     ctRepeatMessageTimer;
    CanNm_TimerType     ctNMTimeoutTimer;
    CanNm_TimerType     ctWaitBusSleepTimer;
    CanNm_TimerType     ctRemoteSleepIndTimer;
    uint8               RxBuffer_au8[8];
    uint8               TxBuffer_au8[8];
    uint8               State_u8;
    uint8               NetworkReqState_u8;
    uint8               UserDataBuffer_au8[8];
    uint8               Mode_u8;
    uint8               RxNodeId_u8;
    uint8               RxCtrlBitVector_u8;
    uint8               TxCtrlBitVector_u8;
    uint8                ImmediateNmTx_u8;
#if (CANNM_PN_ENABLED != STD_OFF)
    uint8                PnMsgFilteringEnabled_u8;
    boolean                PnHandleMultipleNetworkRequests_b;
#endif
    boolean             MsgTxStatus_b;
#if (CANNM_NODE_DETECTION_ENABLED != STD_OFF)
    boolean             TxRptMsgStatus_b;
#endif
    boolean             RxIndication_b;
    boolean             TxConfirmation_b;
    boolean             RxStatus_b;
    boolean             stCanNmComm;
    boolean             stRemoteSleepInd;

} CanNm_RamType;


#if (CANNM_DEBUG_MODE != STD_OFF)
/**
 * @ingroup CANNM_PRIV_H
 * Data type for debugging
   typedef struct
   {\n
     Nm_StateType            State_e;               stores current NM state\n
     CanNm_NetworkStateType  NetworkState_e;         stores current Network Request state\n
     Nm_ModeType             Mode_e;                 stores current NM mode\n
   } CanNm_DebugInfo_t;
 */
typedef struct
{
    Nm_StateType            State_e;
    CanNm_NetworkStateType  NetworkState_e;
    Nm_ModeType             Mode_e;

} CanNm_DebugInfo_t;

#endif


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


/**
 * @ingroup CANNM_PRIV_H
 *
 * RAM data structure
 */
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
extern VAR(CanNm_RamType, CANNM_VAR) CanNm_RamData_s[];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_PRIV_H
 *
 * CanNm Internal Handle Table
 */
#define CANNM_START_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"
extern CONST(NetworkHandleType, CANNM_CONST) CanNm_HandleTable[];
#define CANNM_STOP_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_PRIV_H
 *
 * Pointer to constant structure which holds the global config data main related to Partial Networking
 */
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
extern P2CONST(CanNm_GlobalConfigType,CANNM_VAR,CANNM_APPL_CONST) CanNm_GlobalConfigData_pcs;
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_PRIV_H
 *
 * Array to hold the information about Byte number and bit mask for each relevant PN
 */
#define CANNM_START_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"
extern CONST(CanNm_PNConfigType, CANNM_CONST) CanNm_PNInfoTable[];
#define CANNM_STOP_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_PRIV_H
 *
 * Timer for each PN
 */
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
extern VAR(CanNm_TimerType, CANNM_VAR) CanNm_PNTimer_au32[];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"

#define CANNM_START_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_PRIV_H
 *
 * Array to hold the EIRA Global status of all relevant PN
 */
extern VAR(uint8,CANNM_VAR) CanNM_EIRAGlobalStatus_au8[];
/**
 * @ingroup CANNM_PRIV_H
 *
 * Array to hold the EIRA Current status of all relevant PN
 */
extern VAR(uint8,CANNM_VAR) CanNM_EIRACurrentStatus_au8[];
#define CANNM_STOP_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_PRIV_H
 *
 * Timer for each PN across the channels for ERA calculation
 */
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
extern VAR(CanNm_TimerType, CANNM_VAR) CanNm_PNTimer_ERA_au32[];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"

#define CANNM_START_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_PRIV_H
 *
 * Array to hold the ERA Global status of all relevant PN
 */
extern VAR(uint8,CANNM_VAR) CanNM_ERAGlobalStatus_au8[];
/**
 * @ingroup CANNM_PRIV_H
 *
 * Array to hold the ERA Current status of all relevant PN
 */
extern VAR(uint8,CANNM_VAR) CanNM_ERACurrentStatus_au8[];
#define CANNM_STOP_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"



#if (CANNM_DEBUG_MODE != STD_OFF)
/**
 * @ingroup CANNM_PRIV_H
 *
 * Array for debug values
 */
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
extern VAR(CanNm_DebugInfo_t, CANNM_VAR) CanNm_DebugData_s[];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
#endif


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**
 * @ingroup CANNM_PRIV_H
 *
 *  This is an internal main function of CANNM,                           \n
 *  This is an internal function that does processing of state machine for all channels.       \n
 *
 *  @param    CanNm_NetworkHandle-  Identification of the CANNM-channel.                       \n
 *
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_InternalMainProcess(
                                                    CONST(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle
                                                );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_PRIV_H
 *
 *  This is the internal function of CanNm for transmission of Nm messages on CAN.       \n
 *
 *  @param   CanNm_NetworkHandle - Identification of the CANNM-channel                       \n
 *
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_MainFunctionTx( CONST(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_PRIV_H
 *
 *  This is an internal function of CanNm. This function changes the state and mode of              \n
 *  CanNm without any data-inconsistency problem.       \n
 *
 *  @param  RamPtr_ps - pointer to the RAM data structure of the current channel.           \n
 *  @param  nmState_e - state to be changed to  \n
 *  @param  nmMode_e    -  Pointer to the location where the mode of the network   \n
 *
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_ChangeState(
                                                  P2VAR(CanNm_RamType, AUTOMATIC, CANNM_APPL_DATA) RamPtr_ps,
                                                  VAR(Nm_StateType, AUTOMATIC) nmState_e,
                                                  VAR(Nm_ModeType, AUTOMATIC) nmMode_e
                                               );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

/**
 * @ingroup CANNM_PRIV_H
 *
 *  This is the internal function of CanNm for starting transmission of Nm messages on CAN.            \n
 *  This function is called by the CanNm Main Function, CanNm_EnableCommunication and CanNm_PassiveStartUp       \n
 *
 *  @param    CanNm_NetworkHandle-  Identification of the CANNM-channel.                       \n
 *
 *  @return None \n
 */

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_StartTransmission( CONST(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"


/**
 * @ingroup CANNM_PRIV_H
 *
 *  This is the AUTOSAR interface to set the NM Coord bits for messages transmitted next on the bus    \n
 *
 *  @param      nmChannelHandle - Identification of the NM-channel            \n
 *  @param      nmCoordBits     - The bits received from NM which has to be set in the CBV  for the next NM message.  \n
 *                                  management shall be copied.                             \n
 *
 *
 *  @return NM_E_OK              -  Setting of NM Coord bits was successful       \n
 *          NM_E_NOT_OK          -  Setting of NM Coord bits failed.           \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_SetCoordBits(
                                                    CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                    CONST(uint8, AUTOMATIC) nmCoordBits
                                               );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

#endif /* CANNM_PRIV_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00855633;CSCRM00878621;CSCRM00874726;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00855712;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835
* 
* AR40.14.1.0; 0     06.08.2014 BSH4KOR
*   CSCRM00687706	[CanNm AR40] : Support of Repeat Message Request Bit shall be 
*   statically configurable with use of CANNM_NODE_DETECTION_ENABLED switch
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00677301	[CanNm Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582038	[CanNm AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513158 [CanNm40] Fix integration issues
*   CSCRM00499233 [NM40] Change certain validation ERROR to WARNING
* 
* AR40.7.0.0; 0     28.02.2013 KHS4KOR
*   CSCRM00497757 [BSW4.0] Availability of BSW Module Description Template
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   for AWB 1.6.0 templates are updated.
*   Comments updated in all files.
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanNm_Priv$
**********************************************************************************************************************
</BASDKey>*/
