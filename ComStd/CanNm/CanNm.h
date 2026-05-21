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
* $Name______:CanNm$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

/**
\defgroup CANNM_H    CANNM - AUTOSAR interfaces Upper Layer
*/

#ifndef CANNM_H
#define CANNM_H

/**
 ***************************************************************************************************
 * \module description
 *                      CANNM main header file
 *                      This file contains all the export details
 *
 * \scope
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Version Information Defines
 ***************************************************************************************************
 */
/**
 * @ingroup CANNM_H
 *
 * CanNm module id(according to AUTOSAR BSW module list)
 */
#define CANNM_MODULE_ID                 0x1Fu
/**
 * @ingroup CANNM_H
 *
 * CanNm module id(according to AUTOSAR BSW module list)
 */
#define CANNM_VENDOR_ID                 0x06u

/* Version of AUTOSAR CanNm specification */
/**
 * @ingroup CANNM_H
 *
 * Major Version of AUTOSAR CanNm specification
 */
#define CANNM_AR_RELEASE_MAJOR_VERSION             4u
/**
 * @ingroup CANNM_H
 *
 * Minor Version of AUTOSAR CanNm specification
 */
#define CANNM_AR_RELEASE_MINOR_VERSION             0u
/**
 * @ingroup CANNM_H
 *
 * Revision Version of AUTOSAR CanNm specification
 */
#define CANNM_AR_RELEASE_REVISION_VERSION          2u

/* Version of AUTOSAR CanNm implementation */
/**
 * @ingroup CANNM_H
 *
 * Major Version of AUTOSAR CanNm implementation
 */
#define CANNM_SW_MAJOR_VERSION          18u
/**
 * @ingroup CANNM_H
 *
 * Minor Version of AUTOSAR CanNm implementation
 */
#define CANNM_SW_MINOR_VERSION          0u
/**
 * @ingroup CANNM_H
 *
 * Patch Version of AUTOSAR CanNm implementation
 */
#define CANNM_SW_PATCH_VERSION          0u

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "ComStack_Types.h"
#if (!defined(COMTYPE_AR_RELEASE_MAJOR_VERSION) || (COMTYPE_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMTYPE_AR_RELEASE_MINOR_VERSION) || (COMTYPE_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "Nm.h"
#if (!defined(NM_AR_RELEASE_MAJOR_VERSION) || (NM_AR_RELEASE_MAJOR_VERSION != CANNM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(NM_AR_RELEASE_MINOR_VERSION) || (NM_AR_RELEASE_MINOR_VERSION != CANNM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "CanNm_Cfg.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Development Error Codes for DET Support*/
/**
 * @ingroup CANNM_H
 *
 * Development Error Codes for DET Support - API service used without module initialization
 */
#define CANNM_E_NO_INIT             0x01
/**
 * @ingroup CANNM_H
 *
 * Development Error Codes for DET Support - API service called with wrong channel handle
 */
#define CANNM_E_INVALID_CHANNEL     0x02
/**
 * @ingroup CANNM_H
 *
 * Development Error Codes for DET Support - API service called with wrong PDU-ID
 */
#define CANNM_E_INVALID_PDUID        0x03
/**
 * @ingroup CANNM_H
 *
 * Development Error Codes for DET Support - Reception of NM messages in Bus-Sleep Mode.
 */
#define CANNM_E_NET_START_IND        0x04
/**
 * @ingroup CANNM_H
 *
 * Development Error Codes for DET Support - Null pointer has been passed as an argument
 */
#define CANNM_E_NULL_POINTER        0x12


/* Enabling support of Debug mode: this should not be switched on during delivery of the module */
/* This is only for internal usage */
/**
 * @ingroup CANNM_H
 *
 * Enabling support of Debug mode: this should not be switched on during delivery of the module
 */
#define CANNM_DEBUG_MODE                STD_OFF


/* Debug Feature: Measures Run time of Main Proc if Debug Mode is switched on */
/* This can be used only in Medc17 environment */
#if (CANNM_DEBUG_MODE != STD_OFF)

#ifdef CPU_DEBUG_INTSUSP
    #undef CPU_DEBUG_INTSUSP
#endif

#define CPU_DEBUG_INTSUSP   (1)

#endif

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/**
 * @ingroup CANNM_H
 *
 * Type definition for CanNm Timers
 */
typedef uint32  CanNm_TimerType;

/**
 * @ingroup CANNM_H
 * type definition for variables to hold Network States \n
 *
 * typedef enum \n
 * { \n
 *     CANNM_NETWORK_RELEASED_E = 0, \n
 *     CANNM_NETWORK_REQUESTED_E \n
 * } CanNm_NetworkStateType;
 */
typedef enum
{
    CANNM_NETWORK_RELEASED_E = 0,
    CANNM_NETWORK_REQUESTED_E

} CanNm_NetworkStateType;

/**
 * @ingroup CANNM_H
 * Configuration data structure \n
 *
 *  typedef struct                                                                                                      \n
 *  {                                                                                                                   \n
 *     CanNm_TimerType     MsgCycleTime;                    Timer for message cycle                                     \n
 *     CanNm_TimerType     MsgCycleOffset;                  Timer for message cycle offset                              \n
 *     CanNm_TimerType     MsgTimeoutTime;                  Timer for message timeout time                              \n
 *     CanNm_TimerType     MsgReducedTime;                  Timer for message reduced time                              \n
 *     CanNm_TimerType      ImmediateNmCycleTime;           Timer for Immediate Nm cycle                                \n
 *     CanNm_TimerType     NMTimeoutTime;                   Network Timeout for NM-Messages                             \n
 *     CanNm_TimerType     RepeatMessageTime;               Timeout for Repeat Message State                            \n
 *     CanNm_TimerType     RemoteSleepIndTime;              Timeout for Remote Sleep Indication                         \n
 *     CanNm_TimerType     WaitBusSleepTime;                Timeout for bus calm down phase                             \n
 *     PduIdType           TxPduId;                         Holds the CanIf transmit PDU Id                             \n
 *#if (CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
 *     PduIdType            PduRId;                         Holds the Handle Id of the PduR for TxConfimation           \n
 *#endif
 *     NetworkHandleType   NetworkHandle;                    Holds the Handle Id of the ComM channel                    \n                                                    and TriggerTransmit                                         \n
 *     uint8               PduLength_u8;                    Holds the length of Pdu data                                \n
 *     uint8               NodeIdPos_u8;                    Holds the position of Node Id in the Pdu                    \n
 *     uint8               ControlBitVectorPos_u8;          Holds the position of Control Bit Vector in the Pdu         \n
 *     uint8               NodeId_u8;                       Holds the Node Id                                           \n
 *     uint8               UserDataLength_u8;               Holds the length of user data                               \n
 *     uint8                ImmediateNmTransmissions_u8;    Holds the number of Immediate Nm Pdus                       \n
 *#if (CANNM_ERACALC_ENABLED != STD_OFF)
 *     uint8                ERA_ComPduId_u8;                Pdu id of ERA referred pdu in Com                           \n
 *     uint8                ChannelOffset_u8;               channel offset in the list of channels with ERA configured  \n
 *     boolean              EraCalcStatus_b;                ERA status for each channel                                 \n
 *#endif
 *     boolean             stChannelActive_b;               To configure which channel has to be initialized            \n
 *     boolean             stBusLoadReductionActive_b;      Indicates whether the bus load reduction shall be           \n
 *                                                           en-abled or disabled                                       \n
 *#if (CANNM_PN_ENABLED != STD_OFF)
 *todo : All the booleans can be clubbed into bitmask
 *     boolean              PnEnabled_b;                     PN enabled for the channel ?                               \n
 *     boolean              AllNmMessagesKeepAwake_b;        Keep awake on any message                                  \n
 *     boolean              PnHandleMultipleNetworkRequests_b;  Indicates whether the pn multiple network request       \n
 *                                                              handle is enabled                                       \n
 *#endif
 *     boolean             ActiveWakeupBitEnabled_b;          Enables/Disables the handling of the Active Wakeup Bit    \n
 *  } CanNm_ConfigType;
 */
typedef struct
{
    CanNm_TimerType     MsgCycleTime;
    CanNm_TimerType     MsgCycleOffset;
    CanNm_TimerType     MsgTimeoutTime;
    CanNm_TimerType     MsgReducedTime;
    CanNm_TimerType        ImmediateNmCycleTime;
    CanNm_TimerType     NMTimeoutTime;
    CanNm_TimerType     RepeatMessageTime;
    CanNm_TimerType     RemoteSleepIndTime;
    CanNm_TimerType     WaitBusSleepTime;
    PduIdType           TxPduId;
#if (CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
    PduIdType            PduRId;
#endif
    NetworkHandleType   NetworkHandle;
    uint8               PduLength_u8;
    uint8               NodeIdPos_u8;
    uint8               ControlBitVectorPos_u8;
    uint8               NodeId_u8;
    uint8               UserDataLength_u8;
    uint8                ImmediateNmTransmissions_u8;
#if (CANNM_ERACALC_ENABLED != STD_OFF)
    uint8                 ERA_ComPduId_u8;
    uint8                 ChannelOffset_u8;
    boolean                EraCalcStatus_b;
#endif
    boolean             stChannelActive_b;
    boolean             stBusLoadReductionActive_b;
#if (CANNM_PN_ENABLED != STD_OFF)
//todo : All the booleans can be clubbed into bitmask
    boolean                PnEnabled_b;
    boolean                AllNmMessagesKeepAwake_b;
    boolean                PnHandleMultipleNetworkRequests_b;
#endif
    boolean             ActiveWakeupBitEnabled_b;
} CanNm_ConfigType;

/**
 * @ingroup CANNM_H
 * CanNm configuration structure for each Pn \n
 *
 * typedef struct               \n
 * {                            \n
 *      uint8    ByteNum ;     The Byte which the PN is part of \n
 *      uint8    BitMask ;     Corresponding Filter Mask to extract the PN info from the byte  \n
 * } CanNm_PNConfigType;
 */
typedef struct
{
    uint8    ByteNum ;
    uint8    BitMask ;

} CanNm_PNConfigType;

/**
 * @ingroup CANNM_H
 * CanNm global configuration structure \n
 *
 * typedef struct                                                                                                   \n
 * {                                                                                                                \n
 *      Pointer to handle mapping table (ComM - CanNm mapping)                                                      \n
 *      P2CONST(NetworkHandleType, TYPEDEF, CANNM_APPL_CONST)  HandleMappingTable_pcu8;                             \n
 *      Pointer to PN Filter Mask. This mask holds the info about which PN is relevant for the ECU                  \n
 *      P2CONST(uint8, TYPEDEF, CANNM_APPL_CONST)  PnFilterMask_pcu8;                                               \n
 *      P2CONST(CanNm_PNConfigType, TYPEDEF, CANNM_APPL_CONST)  PnInfo_pcs;                                         \n
 *      CanNm_TimerType    PnResetTime  ;                    Timer for the reset of PN requests in the EIRA and ERA. \n
 * } CanNm_GlobalConfigType;
 */
typedef struct
{
    /* Pointer to handle mapping table (ComM - CanNm mapping) */
    P2CONST(NetworkHandleType, TYPEDEF, CANNM_APPL_CONST)  HandleMappingTable_pcu8;
#if (CANNM_PN_ENABLED != STD_OFF)
    /* Pointer to PN Filter Mask. This mask holds the info about which PN is relevant for the ECU */
    P2CONST(uint8, TYPEDEF, CANNM_APPL_CONST)  PnFilterMask_pcu8;
#endif
#if (CANNM_EIRACALC_ENABLED != STD_OFF) || (CANNM_ERACALC_ENABLED != STD_OFF)
    P2CONST(CanNm_PNConfigType, TYPEDEF, CANNM_APPL_CONST)  PnInfo_pcs;
    CanNm_TimerType    PnResetTime    ;                    /* Timer for the reset of PN requests in the EIRA and ERA. */
#endif
} CanNm_GlobalConfigType;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* configuration data structure */
#if defined(BSWSIM)
//Override the CONST definition -> change it to VAR, for testing purpose
#define CONST(type, memclass) type
#endif

#define CANNM_START_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"
extern CONST(CanNm_ConfigType, CANNM_CONST) CanNm_ConfigData_cs[];
#define CANNM_STOP_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"

#if defined(BSWSIM)
//Change the definition back to CONST
#define CONST(type, memclass) const type
#endif

#define CANNM_START_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"
extern CONST(CanNm_GlobalConfigType, CANNM_CONST) CanNm_GlobalConfigData_cs;
#define CANNM_STOP_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**
 * @ingroup CANNM_H
 *
 *  API to get the remote sleep indication  \n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *  @param  Out:    nmRemoteSleepIndPtr - Pointer where check result of remote sleep indication shall be copied \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Checking of remote sleep indication bits has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_CheckRemoteSleepIndication(
                                                                        CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                                        CONSTP2VAR(boolean, AUTOMATIC, CANNM_APPL_DATA) nmRemoteSleepIndPtr
                                                                       );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 * This is the AUTOSAR interface to disable NM PDU transmission. When NM messages
 * have to be stopped temporarily, this interface should be called. It should be
 * ensured that CanNm_EnableCommunication is called after this API call.\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Disabling of NM PDU transmission ability has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_DisableCommunication(
                                                                  CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                                 );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 * This is the AUTOSAR interface to enable NM PDU transmission this must be called after calling CanNm_DisableCommunication.\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Enabling of NM PDU transmission ability has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_EnableCommunication(
                                                                 CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                                );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 * This is the AUTOSAR interface to Get node identifier configured for the local node.\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *          out:    nmNodeIdPtr -  Pointer where node identifier of the local node shall be copied to \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Getting of the node identifier of the local node has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_GetLocalNodeIdentifier(
                                                                    CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                                    CONSTP2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) nmNodeIdPtr
                                                                   );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 * This is the AUTOSAR interface to Get node identifier out of the most recently received NM PDU .\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *          out:    nmNodeIdPtr -  Pointer where node identifier out of the most recently received NM PDU shall be copied to \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Getting of the node identifier out of the most recently received NM PDU has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_GetNodeIdentifier(
                                                               CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                               CONSTP2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) nmNodeIdPtr
                                                              );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 * This is the AUTOSAR interface for getting the whole PDU data out of the mostrecently received NM message.\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *  @param  Out:    nmPduDataPtr - Pointer where NM PDU shall be copied to \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK:Getting of NM PDU data has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_GetPduData(
                                                        CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                        CONSTP2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) nmPduDataPtr
                                                       );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *     API to get current state and mode of NM \n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel  \n
 *  @param  Out:    nmStatePtr - Pointer where state of the network management shall be copied to \n
 *  @param  Out:    nmModePtr - Pointer where the mode of the network management shall be copied to \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Getting of NM state has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_GetState(
                                                      CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                      CONSTP2VAR(Nm_StateType, AUTOMATIC, CANNM_APPL_DATA) nmStatePtr,
                                                      CONSTP2VAR(Nm_ModeType, AUTOMATIC, CANNM_APPL_DATA) nmModePtr
                                                     );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *This is the AUTOSAR interface for getting the user data out of the last successfully received NM message.\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel  \n
 *  @param  Out:    nmUserDataPtr - Pointer where user data out of the most recently received NM message shall be copied to \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Getting of user data has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_GetUserData(
                                                         CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                         CONSTP2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) nmUserDataPtr
                                                        );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *  API to get version information \n
 *
 *  @param  Out:    versioninfo - Pointer to where to store the version information of this module \n
 *
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_GetVersionInfo (
                                                    P2VAR(Std_VersionInfoType, AUTOMATIC, CANNM_APPL_CONST) VersionInfo
                                                    );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *     APIs to initialize CanNm \n
 *
 *  @param  In:     cannmConfigPtr - Pointer to a selected configuration structure \n
 *
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_Init(
                                         CONSTP2CONST(CanNm_ConfigType, AUTOMATIC, CANNM_APPL_CONST) cannmConfigPtr
                                         );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *     API to release Network when bus is not needed by application \n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel  \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Releasing of network has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_NetworkRelease(
                                                            CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                              );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *     This is the AUTOSAR interface to request Network whenever ECU needs to
 *     communicate, this interface shall be called\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel  \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Requesting of network has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_NetworkRequest(
                                                            CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                              );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 * This is the AUTOSAR interface for triggering CANNM start up.
 *   It is called either by ComM or by Nm Interface when NetworkStartIndication is given.\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Passive startup of network management has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_PassiveStartUp(
                                                            CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                              );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *  This is the AUTOSAR interface to Support repeat message request. \n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Request for repeat message request has failed \n
 *                  E_NOT_EXECUTED : Request for repeat message request is not executed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_RepeatMessageRequest(
                                                                  CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                                     );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *  This is the AUTOSAR interface to trigger non-periodic NM PDU transmission. \n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Requesting of bus synchronization has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_RequestBusSynchronization(
                                                                    CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle
                                                                      );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *  API to set the user data \n
 *  This is the AUTOSAR interface to set user data for messages transmitted next on the bus\n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel  \n
 *  @param  In:     nmUserDataPtr - Pointer where the user data for the next transmitted NM message shall be copied from \n
 *
 *  @return         E_OK: No error \n
 *                  E_NOT_OK: Setting of user data has failed \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Nm_ReturnType, CANNM_CODE) CanNm_SetUserData(
                                                         CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                         CONSTP2CONST(uint8, AUTOMATIC, CANNM_APPL_DATA) nmUserDataPtr
                                                        );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *   This is the AUTOSAR interface; it is an empty function returning E_NOT_OK at any time.
 *   This interface is relevant to avoid linker errors as PduR expects this API to be provided.\n
 *
 *  @param  In:     CanNmTxPduId - L-PDU handle of CAN L-PDU to be transmitted. This handle specifies the corresponding CAN L-PDU ID and \n
 *                                  implicitly the CAN Driver instance as well as the corresponding CAN controller device.      \n
 *  @param  In:     PduInfoPtr - Pointer to a structure with CAN L-PDU related data: DLC and pointer to CAN L-SDU buffer. \n
 *
 *  @return         E_OK: Transmit request has been accepted \n
 *                  E_NOT_OK: Transmit request has not been accepted \n
 *
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(Std_ReturnType, CANNM_CODE) CanNm_Transmit(
                                                        PduIdType CanNmTxPduId,
                                                        P2CONST(PduInfoType, AUTOMATIC, CANNM_APPL_DATA) PduInfoPtr
                                                      );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *  API to call the main function \n
 *
 *  @Param  None \n
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_MainFunction( void );
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
/**
 * @ingroup CANNM_H
 *
 *  API to enable the PN filter functionality on the indicated NM channel \n
 *
 *  @param  In:     nmChannelHandle - Identification of the NM-channel \n
 *
 *  @return None \n
 */
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_ConfirmPnAvailability(const NetworkHandleType nmChannelHandle);
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_SetPnState(const NetworkHandleType nmChannelHandle,boolean state);
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_SetAllMessageKeepAwake(const NetworkHandleType nmChannelHandle,boolean state);
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
extern FUNC(void, CANNM_CODE) CanNm_SetPnHandleMultipleNetworkReqState(const NetworkHandleType nmChannelHandle,boolean state);
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"

#endif /* CANNM_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     10.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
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
* AR40.17.0.0; 0     06.04.2015 BSH4KOR
*   CSCRM00835835	[ComStd]Archive all the sources through eASEE_Synch tool to 
*   AR40.17.0.0
*   CSCRM00774569	[CUBAS] [iSolar][ComStd] EcucParamDef - general cleanup
*   CSCRM00797886	[CUBAS] [iSolar][ComSrv] [ASW4X_BSWMD_0001][ComStd] - Missing 
*   or wrong category for BSW module
*   CSCRM00813329	[ComStd]Porting BswDoc.arxml files for ComStd into AR40.17.0.0
*    baseline
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788994	[ComStd][CanNm] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00761163	[ComStd][Integrate most current available SysDescrImporter 
*   from EMT]Integration activities for ComStd AR40.16.0.0
* 
* AR40.15.2.0; 0     01.12.2014 BSH4KOR
*   CSCRM00715519	[ComStd][CanNm] Activation of INPUT_VALIDATION1 in the AR4.0 
*   COMP specific BAMF
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00717409	[CanNm AR4.0] Incorrect generation of PduR Handle Id for 
*   TxConfirmation when CANNM_COM_USER_DATA_SUPPORT is STD_OFF
*   CSCRM00708203	[CanNm][AR40] : Validate upper limit of CanNmPnResetTime with 
*   CanNmTimeoutTime
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
* 
* AR40.14.1.0; 0     06.08.2014 BSH4KOR
*   CSCRM00687706	[CanNm AR40] : Support of Repeat Message Request Bit shall be 
*   statically configurable with use of CANNM_NODE_DETECTION_ENABLED switch
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanNm$
**********************************************************************************************************************
</BASDKey>*/
