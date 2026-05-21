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
* $Namespace_:\Comp\Nm$
* $Class_____:H$
* $Name______:Nm_Priv$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef NM_PRIV_H
#define NM_PRIV_H

/**
 * \defgroup NM_PRIV_H    Nm_Priv - Private Function of Nm.
 * \n
 */

/**
 ***************************************************************************************************
 * \moduledescription
 *                      NM Interface private header file
 *
 * \scope               This is included only by Nm module
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "Nm.h"


#ifdef NM_TESTCD_CALLBACK
#include "testcd_nm.h"
#endif
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/**
 * @ingroup NM_PRIV_H
 *
 * Macro to get Flexray Timer
 */
#define Nm_GetCurrFRTime()                          (GlobalRamDataPtr->SwFRTimer)
/**
 * @ingroup NM_PRIV_H
 *
 * Macro to check if Timer has expired or not
 */
#define Nm_TimerExpired(PrevTimeStamp, Timeout)     ((Nm_GetCurrFRTime() - (PrevTimeStamp)) >= (Timeout))

/**
 * @ingroup NM_PRIV_H
 *
 * Macro to check if Counter has stopped
 */
#define NM_COUNTER_STOPPED(counter)                 ((counter) == 0xFFu)
/**
 * @ingroup NM_PRIV_H
 *
 * Macro to check if Counter has expired
 */
#define NM_COUNTER_EXPIRED(counter)                 ((counter) == 0)
/**
 * @ingroup NM_PRIV_H
 *
 * Macro to check if Counter is active
 */
#define NM_COUNTER_ACTIVE(counter)                  ((NM_COUNTER_STOPPED(counter) == FALSE) && \
                                                     (NM_COUNTER_EXPIRED(counter) == FALSE))
/**
 * @ingroup NM_PRIV_H
 *
 * Macro to increment counter
 */
#define NM_INC_COUNTER(counter)                     ((counter)++)
/**
 * @ingroup NM_PRIV_H
 *
 * Macro to decrement the counter
 */
#define NM_DEC_COUNTER(counter)                     if (NM_COUNTER_ACTIVE(counter) != FALSE)    \
                                                    {                                           \
                                                        ((counter)--);                            \
                                                    }


/**
 * @ingroup NM_PRIV_H
 *
 *  Used for invalid handle ids
 */
#define NM_INVALID_HANDLE                    0xFFu

/**
 * @ingroup NM_PRIV_H
 *
 *  This value indicates that for a given channel, NMS reporting is disabled
 * The Com_SignalIdType is defined as uint16 in COM spec, hence the value of 0xFFFFu is chosen for the same
 */
#define NM_NMS_REPORT_DISABLED                0xFFFFu

/* Possible events (detected in callback functions) */
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for event wakeup cluster
 */
#define NMEVENT_WAKEUP_CLUSTER                0x01
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for transistion to normal operation state
 */
#define NMEVENT_GOTO_NORMAL                   0x02
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for transistion to bus sleep mode
 */
#define NMEVENT_GOTO_BUSSLEEP                 0x04

/* Service IDs of Nm APIs */

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_INIT                              (0)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_PassiveStartUp
 */
#define NM_SID_PASSIVESTARTUP                    (0x01)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_NetworkRequest
 */
#define NM_SID_NETWORKREQUEST                    (0x02)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_NetworkRelease
 */
#define NM_SID_NETWORKRELEASE                    (0x03)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see  Nm_DisableCommunication
 */
#define NM_SID_DISABLECOMMUNICATION              (0x04)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_EnableCommunication
 */
#define NM_SID_ENABLECOMMUNICATION               (0x05)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_SetUserData
 */
#define NM_SID_SETUSERDATA                       (0x06)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_GetUserData
 */
#define NM_SID_GETUSERDATA                       (0x07)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_GetPduData
 */
#define NM_SID_GETPDUDATA                        (0x08)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_RepeatMessageRequest
 */
#define NM_SID_REPEATMESSAGEREQUEST              (0x09)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError .
 */
#define NM_SID_GETNODEIDENTIFIER                 (0x0A)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_GetLocalNodeIdentifier
 */
#define NM_SID_GETLOCALNODEIDENTIFIER            (0x0B)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_CHECKREMOTESLEEPINDICATION        (0x0D)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError corresponds to @see Nm_GetState
 */
#define NM_SID_GETSTATE                          (0x0E)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError .
 */
#define NM_SID_GETVERSIONINFO                    (0x0F)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_MAINFUNCTION                         (0x10)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_NETWORKSTARTINDICATION            (0x11)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError .
 */
#define NM_SID_NETWORKMODE                         (0x12)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_PREPAREBUSSLEEPMODE                 (0x13)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError .
 */
#define NM_SID_BUSSLEEPMODE                         (0x14)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError .
 */
#define NM_SID_PDURXINDCATION                       (0x15)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_STATECHANGENOTIFICATION              (0x16)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_REMOTESLEEPINDICATION                (0x17)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError .
 */
#define NM_SID_REMOTESLEEPCANCELLATION              (0x18)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_SYNCHRONIZATIONPOINT                 (0x19)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError .
 */
#define NM_SID_REPEATMSGINDICATION                  (0x1A)

/**
 * @ingroup NM_PRIV_H
 *
 * Indicates that Api Id passed in the call of Det_ReportError.
 */
#define NM_SID_TXTIMEOUTEXCEPTION                   (0x1B)

/* MACRO for DET Support */
#if (NM_DEV_ERROR_DETECT != STD_OFF)
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for functions with return type as void
 */
#define NM_DET_REPORT_ERROR(InstanceId, ApiId, ErrorId)       Det_ReportError((NM_MODULE_ID),(InstanceId),(ApiId),(ErrorId))

#else
/**
 * @ingroup NM_PRIV_H
 *
 * Macro to handle DET error report if device error detection is disabled
 */
#define NM_DET_REPORT_ERROR(InstanceId, ApiId, ErrorId)       do{}while(0)
#endif

/* Defines for NM State Report Feature Implementation */
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for NMS value due to transistion from bus sleep mode to repeat message state
 */
#define NM_NMS_RM_BSM                0x01
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for NMS value due to transistion from prepare bus sleep mode to repeat message state
 */
#define NM_NMS_RM_PBSM                0x02
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for NMS value due to transistion from repeat message to normal operation state
 */
#define NM_NMS_NO_RM                0x04
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for NMS value due to transistion from ready sleep to normal operation state
 */
#define NM_NMS_NO_RS                0x08
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for NMS value due to transistion from ready sleep to repeat message state
 */
#define NM_NMS_RM_RS                0x16
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for NMS value due to transistion from normal operation to repeat message state
 */
#define NM_NMS_RM_NO                0x32


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/**
 * @ingroup NM_PRIV_H
 *
 * Macro for Nm event type
 */
typedef uint8 Nm_EventType;

 /**
  * @ingroup NM_PRIV_H
  *
  * typedef enum
  *  {\n
  *  NM_E_RELEASED = 0,\n
  *  NM_E_REQUESTED\n
  *  } Nm_NetworkStateType;\n
  *
  */
typedef enum
{
    NM_E_RELEASED = 0,
    NM_E_REQUESTED
} Nm_NetworkStateType;


/**
 * @ingroup NM_PRIV_H
 *
 *  typedef enum
 *  {\n
 *   NM_CLUSTER_PASSIVE = 0,                     Coordinated shutdown process is initiated \n
 *   NM_CLUSTER_ACTIVE                           Coordinated shutdown process is not initiated \n
 *  } Nm_ClusterStateType;
 */
typedef enum
{
    NM_CLUSTER_PASSIVE = 0,
    NM_CLUSTER_ACTIVE
} Nm_ClusterStateType;


/**
 * @ingroup NM_PRIV_H
 *
 * typedef struct
 * {\n
 *   Nm_CoordStateType   CoordState;              holds Coordinator state \n
 *   Nm_NetworkStateType NetworkState;            holds application network request status \n
 *   Nm_TimerType        ShutdownDelayTimeStamp;  variable to monitor shutdown delay \n
 *   Nm_EventType        EventFlags;              holds the events to be processed \n
 *   boolean             RemoteSleepStatus;       status of remote sleep detection \n

 *  } Nm_NetworkRamType;
 */
typedef struct
{
    Nm_CoordStateType   CoordState;
    Nm_NetworkStateType NetworkState;
    Nm_TimerType        ShutdownDelayTimeStamp;
    Nm_EventType        EventFlags;
    boolean             RemoteSleepStatus;
 } Nm_NetworkRamType ;


/**
 * @ingroup NM_PRIV_H
 *
 * typedef struct
 * { \n
 *   Nm_ClusterStateType ClusterState;       Holds cluster status \n
 *   Nm_TimerType        SwFRTimer;          Free running Timer  \n
 *   uint8               ctNormal;           tracks num of networks in Normal state \n
 *   uint8               ctBusSleep;         tracks num of networks that indicated BusSleep \n
 *   boolean             InitStatus;         initialisation status \n
 * } Nm_GlobalRamType;
 */
typedef struct
{
    Nm_ClusterStateType ClusterState;
    Nm_TimerType        SwFRTimer;
    uint8               ctNormal;
    uint8               ctBusSleep;
    boolean             InitStatus;
} Nm_GlobalRamType;


/**
 * @ingroup NM_PRIV_H
 *
 *  typedef struct
 *   {\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_NetworkRelease)(const NetworkHandleType);\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_NetworkRequest)(const NetworkHandleType);\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_PassiveStartUp)(const NetworkHandleType);\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_RequestBusSynchronization)(const NetworkHandleType);\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_CheckRemoteSleepIndication)(const NetworkHandleType,\n
 *                                                                       CONSTP2VAR(boolean, AUTOMATIC, FRNM_APPL_DATA));\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_DisableCommunication)(const NetworkHandleType);\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_EnableCommunication)(const NetworkHandleType);\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetLocalNodeIdentifier)(const NetworkHandleType,\n
 *                                                                     CONSTP2VAR(uint8,AUTOMATIC,FRNM_APPL_DATA));\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetNodeIdentifier)(const NetworkHandleType,\n
 *                                                                CONSTP2VAR(uint8, AUTOMATIC, FRNM_APPL_DATA));\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetPduData)(const NetworkHandleType,\n
 *                                                         CONSTP2VAR(uint8, AUTOMATIC, FRNM_APPL_DATA));\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetState)(const NetworkHandleType,\n
 *                                                       CONSTP2VAR(Nm_StateType, AUTOMATIC, FRNM_APPL_DATA),\n
 *                                                       CONSTP2VAR(Nm_ModeType, AUTOMATIC, FRNM_APPL_DATA));\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetUserData)(const NetworkHandleType,\n
 *                                                          CONSTP2VAR(uint8, AUTOMATIC, FRNM_APPL_DATA));\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_RepeatMessageRequest)(const NetworkHandleType);\n
 *   P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_SetUserData)(const NetworkHandleType,\n
 *                                                          CONSTP2CONST(uint8, AUTOMATIC, FRNM_APPL_DATA));\n
 *   } Nm_BusNmApiType;
 */
typedef struct
{
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_NetworkRelease)(const NetworkHandleType);
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_NetworkRequest)(const NetworkHandleType);
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_PassiveStartUp)(const NetworkHandleType);
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_RequestBusSynchronization)(const NetworkHandleType);
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_CheckRemoteSleepIndication)(const NetworkHandleType,
                                                                        CONSTP2VAR(boolean, AUTOMATIC, FRNM_APPL_DATA));
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_DisableCommunication)(const NetworkHandleType);
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_EnableCommunication)(const NetworkHandleType);
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetLocalNodeIdentifier)(const NetworkHandleType,
                                                                      CONSTP2VAR(uint8,AUTOMATIC,FRNM_APPL_DATA));
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetNodeIdentifier)(const NetworkHandleType,
                                                                 CONSTP2VAR(uint8, AUTOMATIC, FRNM_APPL_DATA));
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetPduData)(const NetworkHandleType,
                                                          CONSTP2VAR(uint8, AUTOMATIC, FRNM_APPL_DATA));
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetState)(const NetworkHandleType,
                                                        CONSTP2VAR(Nm_StateType, AUTOMATIC, FRNM_APPL_DATA),
                                                        CONSTP2VAR(Nm_ModeType, AUTOMATIC, FRNM_APPL_DATA));
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_GetUserData)(const NetworkHandleType,
                                                           CONSTP2VAR(uint8, AUTOMATIC, FRNM_APPL_DATA));
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_RepeatMessageRequest)(const NetworkHandleType);
    P2FUNC(Nm_ReturnType, NM_APPL_CODE, BusNm_SetUserData)(const NetworkHandleType,
                                                           CONSTP2CONST(uint8, AUTOMATIC, FRNM_APPL_DATA));

} Nm_BusNmApiType;

/**
 * @ingroup NM_PRIV_H
 *
 *  typedef struct
 * {\n
 *   P2FUNC(void, NM_APPL_CODE, PduRxIndication)(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);\n
 *   P2FUNC(void, NM_APPL_CODE, RemoteSleepCancellation)(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);\n
 *   P2FUNC(void, NM_APPL_CODE, RemoteSleepIndication)(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);\n
 *   P2FUNC(void, NM_APPL_CODE, StateChangeInd)(\n
 *                                              CONST(NetworkHandleType, AUTOMATIC)  NetworkHandle,\n
 *                                              CONST(Nm_StateType, AUTOMATIC)   nmPreviousState,\n
 *                                              CONST(Nm_StateType, AUTOMATIC)   nmCurrentState\n
 *                                             );\n
 *  } Nm_UserCallbackType;
 *
 */
typedef struct
{
    P2FUNC(void, NM_APPL_CODE, PduRxIndication)(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
    P2FUNC(void, NM_APPL_CODE, RemoteSleepCancellation)(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
    P2FUNC(void, NM_APPL_CODE, RemoteSleepIndication)(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
    P2FUNC(void, NM_APPL_CODE, StateChangeInd)(
                                               CONST(NetworkHandleType, AUTOMATIC)  NetworkHandle,
                                               CONST(Nm_StateType, AUTOMATIC)   nmPreviousState,
                                               CONST(Nm_StateType, AUTOMATIC)   nmCurrentState
                                              );

} Nm_UserCallbackType;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/**
 * @ingroup NM_PRIV_H
 *
 * Array to hold configuration data structure
 */
#define NM_START_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"
extern CONST(Nm_ConfigType, NM_CONST) Nm_ConfData_cs[];
#define NM_STOP_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"

/**
 * @ingroup NM_PRIV_H
 *
 * Array to hold Nm coordinate data structure
 */
#define NM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"
extern VAR(Nm_NetworkRamType, NM_VAR) Nm_CoordData_s[];
#define NM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"

/**
 * @ingroup NM_PRIV_H
 *
 * Array to hold global configuration data structure
 */
#define NM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"
extern VAR(Nm_GlobalRamType, NM_VAR) Nm_GlobalData_s;
#define NM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"

/**
 * @ingroup NM_PRIV_H
 *
 * Array to hold the address of <Bus>Nm apis'
 */
#define NM_START_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"
extern CONST(Nm_BusNmApiType, NM_CONST) Nm_BusNmApi[];
#define NM_STOP_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"

/**
 * @ingroup NM_PRIV_H
 *
 * Array to hold the address of user callback functions
 */
#define NM_START_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"
extern CONST(Nm_UserCallbackType, NM_CONST) Nm_UserCallbacks;
#define NM_STOP_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"

/**
 * @ingroup NM_PRIV_H
 *
 * Array to hold ComM Id mapped to <Bus>Nm
 */
#define NM_START_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"
extern CONST(NetworkHandleType, NM_CONST) Nm_HandleTable[];
#define NM_STOP_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
/**
 * @ingroup NM_PRIV_H
 *
 * This internal function wakes up networks of a given Coordination cluster.
 *
 * @param  ClusterId \n
 * @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_WakeupCluster(const NetworkHandleType ClusterId);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"
/**
 * @ingroup NM_PRIV_H
 *
 * This is an internal Nm function. This function is used to process the flagged
 *               events (events are flagged in callback functions). Events are not processed
 *               directly in callback functions, as they can be called in interrupt and could lead to
 *               race conditions. This is called by either Nm_NetworkRequest(),Nm_PassiveStartUp() or
 *               Nm_MainFunction(). These events are processed in every call of main function.
 *               It is not possible that two events happen at the same time between two consecutive
 *               executions of main function. This function is only available if NM_COORDINATOR_SUPPORT_ENABLED is STD_ON\n
 *
 * @param  EventFlags \n
 * @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_ProcessEvents(const NetworkHandleType NetworkHandle,const Nm_EventType EventFlags);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

#endif /* NM_PRIV_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782245;CSCRM00881943;CSCRM00882000;CSCRM00882018;CSCRM00893792;CSCRM0
*   0893937;CSCRM00902183;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329
* 
* AR40.14.0.0; 0     02.07.2014 KHS4KOR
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
*   CSCRM00629084	[EthStd][Nm] Handle Version check fo UdpNm with AUTOSAR 
*   Version 4.1.1
*   CSCRM00677304	[Nm Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00582043	[Nm AR40] Provide a MemMap header for each COMP (AR4.0.x) with
*    default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd package for March baseline.
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   Variant name changed to 
*   AR40.6.0.0.
*   for AWB 1.6.0 templates are updated.
*   CSCRM00476593 : Integration of freeCUBAS changes(Hex Neutral) into CUBAS 
*   development line.
* 
* AR40.5.0.0; 0     20.09.2012 PBT2KOR
*   CSCRM00425071 : [UdpNm 4.0.2] UdpNm shall be supported by NM and the UdpNm 
*   module shall be implemented
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00403964	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00404997	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00405010	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00403961	[NMIF4.0] P10 Nm_TxTimeoutException
*   CSCRM00403962	[NMIF4.0] P11 Version Check
*   CSCRM00403965	[NMIF4.0] P5 DET
*   CSCRM00403967	[NMIF4.0] P6 shutdown timer per channel
*   CSCRM00403968	[NMIF4.0] P7 Nm_GetVersionInfo
*   CSCRM00403970	[NMIF4.0] P8 NmStateReportEnabled
*   CSCRM00403971	[NMIF4.0] P9 Nm_RepeatMessageIndication
*   
*   CSCRM00410384	DNC_CUBAS_ComStack_COMMON	[ComStd] Package Delivery AR40.4.0.0
*   CSCRM00417080	DNC_CUBAS_ComStack_COMMON	[ComStd]EcuC-ParamDef change of path
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   CSCRM00367637 [NMIF4.0] P4 ChannelID harmonization
*   CSCRM00367645 [NMIF4.0] P11 Version Check
*   CSCRM00367641 [NMIF4.0] P7 Nm_GetVersionInfo
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:Nm_Priv$
**********************************************************************************************************************
</BASDKey>*/
