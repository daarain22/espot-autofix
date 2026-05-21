/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\CanSM$
* $Class_____:H$
* $Name______:CanSM$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/**
 * \defgroup CANSM_H    CanSM - AUTOSAR interfaces to Upper Layers
 * This interface provides the public export of Component LinSM and is to be included by the upper layer Components \n
 * To use this interface include the header <b>CanSM.h</b>
 */
#ifndef  CANSM_H
#define  CANSM_H

/*
 ***************************************************************************************************
 * Version Information Defines
 ***************************************************************************************************
*/

 /**
 * @ingroup CANSM_H
 *
 * Vendor Id refers to a unique ID assigned by Autosar to every Member of Autosar Consortium, used during the call of CanSM_GetVersionInfo() \n
 */
#define CANSM_VENDOR_ID                                6u
/**
 * @ingroup CANSM_H
 *
 * Module Id refers to a unique ID assigned by Autosar to every Module/Component within the Autosar, used during the call of CanSM_GetVersionInfo() BSW\n
 */
#define CANSM_MODULE_ID                                140u

/* AUTOSAR specification version */
/**
 * @ingroup CANSM_H
 *
 * Used to declare the Major Release Number of Autosar Main Baseline under which this Component CanSM is delivered
 */

#define CANSM_AR_RELEASE_MAJOR_VERSION                 4u
/**
 * @ingroup CANSM_H
 *
 * Used to declare the Minor Release Number of Autosar Main Baseline under which this Component CanSM is delivered
 */
#define CANSM_AR_RELEASE_MINOR_VERSION                 0u
/**
 * @ingroup CANSM_H
 *
 * Used to declare the Revision Release Number of Autosar Main Baseline under which this Component CanSM is delivered
 */
#define CANSM_AR_RELEASE_REVISION_VERSION              3u
/* Software version information */
/**
 * @ingroup CANSM_H
 *
 * Used to declare Software Major Version number of Component CanSM, used during the call of CanSM_GetVersionInfo()
 */
#define CANSM_SW_MAJOR_VERSION                         18u
/**
 * @ingroup CANSM_H
 *
 * Used to declare Software Minor Version number of Component CanSM, used during the call of CanSM_GetVersionInfo()
 */
#define CANSM_SW_MINOR_VERSION                         0u
/**
 * @ingroup CANSM_H
 *
 * Used to declare Software Patch Version number of Component CanSM, used during the call of CanSM_GetVersionInfo()
 */
#define CANSM_SW_PATCH_VERSION                         1u


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "ComStack_Types.h"
#if (!defined(COMTYPE_AR_RELEASE_MAJOR_VERSION) || (COMTYPE_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMTYPE_AR_RELEASE_MINOR_VERSION) || (COMTYPE_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "CanSM_Cfg.h"
#include "ComM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* CANSM_S_TX_OFF state is now replaced with CANSM_S_BUS_OFF_RECOVERY_L1 and CANSM_S_BUS_OFF_RECOVERY_L2.
 * So, this mapping is used for Backward compatibility. */
#define CANSM_S_TX_OFF  CANSM_S_BUS_OFF_RECOVERY_L1

/* DET Error Definitions*/
/**
 * @ingroup CANSM_H
 *
 * DET error definition for CanSM uninitialised \n
 */
#define CANSM_E_UNINIT                    0x01

/**
 * @ingroup CANSM_H
 *
 * DET error definition for NULL POINTER is passed \n
 */
#define CANSM_E_PARAM_POINTER             0x02

/**
 * @ingroup CANSM_H
 *
 * DET error definition for invalid network handle \n
 */
#define CANSM_E_INVALID_NETWORK_HANDLE    0x03

/**
 * @ingroup CANSM_H
 *
 * DET error definition for invalid  Controller ID \n
 */
#define CANSM_E_PARAM_CONTROLLER          0x04

/**
 * @ingroup CANSM_H
 *
 * DET error definition for invalid  tranceiver ID \n
 */
#define CANSM_E_PARAM_TRANSCEIVER         0x05

/**
 * @ingroup CANSM_H
 *
 * DET error definition for error due to network mode request during bus off recovery \n
 */
#define CANSM_E_BUSOFF_RECOVERY_ACTIVE    0x06

/**
 * @ingroup CANSM_H
 *
 *  DET error definition for error due to network request during pending indication \n
 */
#define CANSM_E_WAIT_MODE_INDICATION      0x07

/**
 * @ingroup CANSM_H
 *
 * DET error definition for communication mode request \n
 */
#define CANSM_E_INVALID_COMM_REQUEST      0x08

/**
 * @ingroup CANSM_H
 *
 * DET error definition for invalid BaudrateConfig
 * for at least one of the CAN Controllers of the requested CAN network\n
 */
#define CANSM_E_PARAM_INVALID_BAUDRATE    0x09

/**
 * @ingroup CANSM_H
 *
 * DET error definition for invalid  Mode request for a network failed
 * more often as allowed by configuration \n
 */
#define CANSM_E_MODE_REQUEST_TIMEOUT      0x0A


/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_GetVersionInfo API \n
 */
#define CANSM_GETVERSIONINFO_SID             0x01

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_RequestComMode API \n
 */
#define CANSM_REQUESTCOMMODE_SID             0x02

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_GetCurrentComMode API \n
 */
#define CANSM_GETCURRENTCOMMODE_SID          0x03

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_ControllerBusOff API \n
 */
#define CANSM_CONTROLLERBUSOFF_SID           0x04

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_MainFunction API \n
 */
#define CANSM_MAINFUNCTION_SID               0x05

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_ConfirmPnAvailability API \n
 */
#define CANSM_CONFIRMPNAVAILABILITY            0x06

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_ControllerModeIndication API \n
 */
#define CANSM_CTRLMODEINDICATION_SID         0x07

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_CheckTransceiverWakeFlagIndication API \n
 */
#define CANSM_CLEARTRCVWUFFLAGIND_SID        0x08

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_TransceiverModeIndication API \n
 */
#define CANSM_TRCVMODEINDICATION_SID         0x09

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_CheckTransceiverWakeFlagIndication API \n
 */
#define CANSM_CHECKTRCVWAKEFLAGIND_SID        0x0A

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_TxTimeoutException API \n
 */
#define CANSM_TXTIMEOUTEXCEPTION_SID         0x0B

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_CheckBaudrate API \n
 */
#define CANSM_CHECKBAUDRATE_SID              0x0C

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_ChangeBaudrate API \n
 */
#define CANSM_CHANGEBAUDRATE_SID             0x0E

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_GetBusoff_Substate API \n
 */
#define CANSM_GETBUSOFFSUBSTATE_SID              0x0F
/* FC_VariationPoint_START */
/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_SetBaudrate API \n
 */
#define CANSM_SETBAUDRATE_SID            0x10
/* FC_VariationPoint_END */

/**
 * @ingroup CANSM_H
 *
 * Service Id for CanSM_GetNetworkMode_Substate API \n
 */
#define CANSM_GETNETWORKMODESUBSTATE_SID              0x11
/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/**
 * @ingroup CANSM_H
 * This enum is used for Network Mode State Types \n
 *
 * <pre>
 *typedef enum CanSM_NetworkModeStateType_Enum
 *{
 *  CANSM_BSM_S_NOCOM       = (ComM_ModeType)COMM_NO_COMMUNICATION ,
 *  CANSM_BSM_S_SILENTCOM   = (ComM_ModeType)COMM_SILENT_COMMUNICATION ,
 *  CANSM_BSM_S_FULLCOM     = (ComM_ModeType)COMM_FULL_COMMUNICATION ,
 *  CANSM_BSM_S_NOT_INITIALIZED = 3,
 *  CANSM_BSM_S_PRE_NOCOM       = 4,
 *  CANSM_BSM_S_PRE_FULLCOM     = 5,
 *  CANSM_BSM_S_CHANGE_BAUDRATE = 6
 *
 *}CanSM_NetworkModeStateType;
 * </pre>
 */
typedef enum CanSM_NetworkModeStateType_Enum
{
    CANSM_BSM_S_NOCOM       = (ComM_ModeType)COMM_NO_COMMUNICATION ,
    CANSM_BSM_S_SILENTCOM   = (ComM_ModeType)COMM_SILENT_COMMUNICATION ,
    CANSM_BSM_S_FULLCOM     = (ComM_ModeType)COMM_FULL_COMMUNICATION ,
    CANSM_BSM_S_NOT_INITIALIZED    = 3,
    CANSM_BSM_S_PRE_NOCOM        = 4,
    CANSM_BSM_S_PRE_FULLCOM        = 5,
    CANSM_BSM_S_CHANGE_BAUDRATE    = 6

}CanSM_NetworkModeStateType;

/**
 * @ingroup CANSM_H
 * This enum is used for BOR substates \n
 *
 * <pre>
 *typedef enum CanSM_BusOffRecoveryStateType_Enum
 *{
 *  CANSM_BOR_IDLE          = 1, Idle state
 *  CANSM_S_BUS_OFF_CHECK   = 2,  Initial bus-off check at beginning of full-communication
 *  CANSM_S_NO_BUS_OFF      = 3,  Regular state during full-communication without detected bus-off events
 *  CANSM_S_TX_OFF          = 4,  Bus-off recovery level 1 & level 2 state, TX disabled
 *  CANSM_S_RESTART_CC      = 5,  Restarting the controllers after Bus-off
 *  CANSM_S_RESTART_CC_WAIT = 6  Request for STARTED has returned E_OK, but mode indications not received
 *
 *}CanSM_BusOffRecoveryStateType
 * </pre>
 */
typedef enum CanSM_BusOffRecoveryStateType_Enum
{
    CANSM_BOR_IDLE              = 1,
    CANSM_S_BUS_OFF_CHECK       = 2,
    CANSM_S_NO_BUS_OFF          = 3,
    CANSM_S_BUS_OFF_RECOVERY_L1 = 4,
    CANSM_S_RESTART_CC          = 5,
    CANSM_S_RESTART_CC_WAIT     = 6,
    CANSM_S_BUS_OFF_RECOVERY_L2 = 7

}CanSM_BusOffRecoveryStateType;

/**
 * @ingroup CANSM_H
 * This enum is used for States notified to the BswM module  \n
 *
 * <pre>
 * typedef enum CanSM_BswMCurrentStateType_Enum
 *{
 *CANSM_BSWM_NO_COMMUNICATION       = 0,
 *CANSM_BSWM_SILENT_COMMUNICATION   = 1,
 *CANSM_BSWM_FULL_COMMUNICATION     = 2,
 *CANSM_BSWM_BUS_OFF                = 3,
 *CANSM_BSWM_CHANGE_BAUDRATE        = 4
 *
 *} CanSM_BswMCurrentStateType;
 * </pre>
 */
typedef enum CanSM_BswMCurrentStateType_Enum
{
  CANSM_BSWM_NO_COMMUNICATION         = 0,
  CANSM_BSWM_SILENT_COMMUNICATION     = 1,
  CANSM_BSWM_FULL_COMMUNICATION        = 2,
  CANSM_BSWM_BUS_OFF                = 3,
  CANSM_BSWM_CHANGE_BAUDRATE        = 4

} CanSM_BswMCurrentStateType;
/**
 * @ingroup CANSM_H
 * This is a dummy structure according to AUTOSAR.
 * It is meant for POST build support which is not currently supported  \n
 *
 */
typedef struct  CanSM_ConfigType_ST
{
    uint8 ConfigIndex;      /*Config set index (based on CanDrv)*/
#if (CANSM_VARIANT_INFO == 2)
    uint8 ChnlStartIdx;     /*Starting Channel index of the network belonging to this config set*/
    uint8 NumChannels;      /*Number of channels belonging to this config set*/
    #endif
}CanSM_ConfigType;

#if(CANSM_VARIANT_INFO == 2)

#define CANSM_START_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
extern const CanSM_ConfigType CanSM_Config[CANSM_NUM_CFGSETS_IN_CANIF];
#define CANSM_STOP_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"

#else

#define CANSM_START_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
extern const CanSM_ConfigType CanSM_Config;
#define CANSM_STOP_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"

#endif

/**
 * @ingroup CANSM_H
 * This enum is used for PRE_NOCOM (without PN support) substates   \n
 *
 * <pre>
 * typedef enum Pre_NoCom_No_PN_Substates_Enum
 * {
 *  CANSM_NO_PN_DEFAULT             = 0,
 *  CANSM_NO_PN_S_CC_STOPPED        = 1,
 *  CANSM_NO_PN_S_CC_STOPPED_WAIT   = 2,
 *  CANSM_NO_PN_S_CC_SLEEP          = 3,
 *  CANSM_NO_PN_S_CC_SLEEP_WAIT     = 4,
 *  CANSM_NO_PN_S_TRCV_NORMAL       = 5,
 *  CANSM_NO_PN_S_TRCV_NORMAL_WAIT  = 6,
 *  CANSM_NO_PN_S_TRCV_STANDBY      = 7,
 *  CANSM_NO_PN_S_TRCV_STANDBY_WAIT = 8
 *
 *}CanSM_NoPN_PreNoCom_Substates;
 * </pre>
 */
typedef enum Pre_NoCom_No_PN_Substates_Enum
{
    CANSM_NO_PN_DEFAULT                = 0,
    CANSM_NO_PN_S_CC_STOPPED        = 1,
    CANSM_NO_PN_S_CC_STOPPED_WAIT    = 2,
    CANSM_NO_PN_S_CC_SLEEP            = 3,
    CANSM_NO_PN_S_CC_SLEEP_WAIT        = 4,
    CANSM_NO_PN_S_TRCV_NORMAL        = 5,
    CANSM_NO_PN_S_TRCV_NORMAL_WAIT    = 6,
    CANSM_NO_PN_S_TRCV_STANDBY        = 7,
    CANSM_NO_PN_S_TRCV_STANDBY_WAIT    = 8

}CanSM_NoPN_PreNoCom_Substates;

/**
 * @ingroup CANSM_H
 * This enum is used for PRE_NOCOM (with PN support) substates   \n
 *
 * <pre>
 *typedef enum Pre_NoCom_PN_Substates_Enum
 *{
 *  CANSM_PN_DEFAULT                            = 0,
 *  CANSM_PN_S_CLEAR_WUF                        = 1,
 *  CANSM_PN_S_CLEAR_WUF_WAIT                   = 2,
 *  CANSM_PN_S_CC_STOPPED                       = 3,
 *  CANSM_PN_S_CC_STOPPED_WAIT                  = 4,
 *  CANSM_PN_S_TRCV_NORMAL                      = 5,
 *  CANSM_PN_S_TRCV_NORMAL_WAIT                 = 6,
 *  CANSM_PN_S_TRCV_STANDBY                     = 7,
 *  CANSM_PN_S_TRCV_STANDBY_WAIT                = 8,
 *  CANSM_PN_S_CC_SLEEP                         = 9,
 *  CANSM_PN_S_CC_SLEEP_WAIT                    = 10,
 *  CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP          = 11,
 *  CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP_WAIT     = 12,
 *  CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP      = 13,
 *  CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP_WAIT = 14
 *
 *}CanSM_PN_PreNoCom_Substates;
 * </pre>
 */
typedef enum Pre_NoCom_PN_Substates_Enum
{
    CANSM_PN_DEFAULT                            = 0,
    CANSM_PN_S_CLEAR_WUF                        = 1,
    CANSM_PN_S_CLEAR_WUF_WAIT                    = 2,
    CANSM_PN_S_CC_STOPPED                        = 3,
    CANSM_PN_S_CC_STOPPED_WAIT                    = 4,
    CANSM_PN_S_TRCV_NORMAL                        = 5,
    CANSM_PN_S_TRCV_NORMAL_WAIT                    = 6,
    CANSM_PN_S_TRCV_STANDBY                        = 7,
    CANSM_PN_S_TRCV_STANDBY_WAIT                = 8,
    CANSM_PN_S_CC_SLEEP                         = 9,
    CANSM_PN_S_CC_SLEEP_WAIT                    = 10,
    CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP            = 11,
    CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP_WAIT        = 12,
    CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP        = 13,
    CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP_WAIT = 14

}CanSM_PN_PreNoCom_Substates;

/**
 * @ingroup CANSM_H
 * This enum is used for Sub states to prepare full communication   \n
 *
 * <pre>
 *typedef enum
 *{
 *  CANSM_PRE_FULLCOM_DEFAULT               = 0,
 *  CANSM_PRE_FULLCOM_S_TRCV_NORMAL         = 1,
 *  CANSM_PRE_FULLCOM_S_TRCV_NORMAL_WAIT    = 2,
 *  CANSM_PRE_FULLCOM_S_CC_STOPPED          = 3,
 *  CANSM_PRE_FULLCOM_S_CC_STOPPED_WAIT     = 4,
 *  CANSM_PRE_FULLCOM_S_CC_STARTED          = 5,
 *  CANSM_PRE_FULLCOM_S_CC_STARTED_WAIT     = 6
 *
 *}CanSM_Pre_FullCom_Substates;
 * </pre>
 */
typedef enum
{
    CANSM_PRE_FULLCOM_DEFAULT                = 0,
    CANSM_PRE_FULLCOM_S_TRCV_NORMAL            = 1,
    CANSM_PRE_FULLCOM_S_TRCV_NORMAL_WAIT    = 2,
    CANSM_PRE_FULLCOM_S_CC_STOPPED            = 3,
    CANSM_PRE_FULLCOM_S_CC_STOPPED_WAIT        = 4,
    CANSM_PRE_FULLCOM_S_CC_STARTED            = 5,
    CANSM_PRE_FULLCOM_S_CC_STARTED_WAIT        = 6

}CanSM_Pre_FullCom_Substates;
/**
 * @ingroup CANSM_H
 * This enum is used for Sub states of change baudrate    \n
 *
 * <pre>
 *typedef enum
 *{
 *  CANSM_BR_DEFAULT            = 0,
 *  CANSM_BR_S_CC_STOPPED       = 1,
 *  CANSM_BR_S_CC_STOPPED_WAIT  = 2,
 *  CANSM_BR_S_CC_STARTED       = 3,
 *  CANSM_BR_S_CC_STARTED_WAIT  = 4
 *
 *}CanSM_ChangeBR_Substates;
 * </pre>
 */
typedef enum
{
    CANSM_BR_DEFAULT            = 0,
    CANSM_BR_S_CC_STOPPED        = 1,
    CANSM_BR_S_CC_STOPPED_WAIT    = 2,
    CANSM_BR_S_CC_STARTED        = 3,
    CANSM_BR_S_CC_STARTED_WAIT    = 4

}CanSM_ChangeBR_Substates;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
/**
 * @ingroup CANSM_H
 *
 * This function initializes the CANSM. This Function initializes all the static variables to default
 * value.It sets the CanIf and CanTrcv to Init values and also sets the CanSM Network Mode State
 * Machine to OFFLINE. It further sends an OFFLINE Bus Indication to the ComM.
 *\n
 * @param   In:        ConfigPtr - Configuration pointer
 *\n
 * @return None \n
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(void, CANSM_CODE) CanSM_Init( const CanSM_ConfigType* ConfigPtr );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
/**
 * @ingroup CANSM_H
 *
 * This function is to fill the version info of s/w. It fills CanSm_VersionInfoPtr with vendor id, Module id,
 * SW major, minor and patch version if CANSM_VERSION_INFO_API is ON.
 *\n
 * @param   Out:         versioninfo - Pointer to Std_VersionInfoType
 *\n
 * @return None \n
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(void, CANSM_CODE) CanSM_GetVersionInfo( P2VAR(Std_VersionInfoType, AUTOMATIC, CANSM_APPL_CODE) VersionInfo );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/**
 * @ingroup CANSM_H
 *
 * This function checks if the given baudrate is configured for all the controllers in the Network.
 * The function returns E_OK if the baud rate is configured for all the CanControllers in the Network.
 * The function returns E_NOT_OK if the baud rate is not configured for any one of the CanControllers
 * in the Network
 *\n
 * @param   In:         Indx_Network - Index of the Network Configuration structure.
 * @param   In:         dBaudRate_u32 - BaudRate in bps.
 *\n
 *
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(Std_ReturnType, CANSM_CODE) CanSM_CheckBaudrate(
                                                VAR(uint8, AUTOMATIC) Indx_Network,
                                                CONST(uint32,AUTOMATIC) dBaudRate_u32
                                                );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
/**
 * @ingroup CANSM_H
 *
 * This function checks if the given baudrate is configured for all the controllers in the Network and
 * the network is in FULLCOM. The baudrate change is allowed only if the network is in FULLCOM.The
 * function returns E_OK if the baudrate change is possible else returns E_NOT_OK and sets the
 * baudrate = 0xFFFFFFFFu.
 *\n
 * @param   In:         Indx_Network - Index of the Network Configuration structure.
 * @param   In:         dBaudRate_u32 - BaudRate in bps.
 *\n
 *
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(Std_ReturnType, CANSM_CODE) CanSM_ChangeBaudrate(
                                                VAR(uint8, AUTOMATIC) Indx_Network,
                                                CONST(uint32,AUTOMATIC) dBaudRate_u32
                                                );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif
/* FC_VariationPoint_START */
#if (CANSM_SET_BAUDRATE_API == STD_ON)
/**
 * @ingroup CANSM_H
 *
 * This service shall start an asynchronous process to change the baud rate for the configured CAN controllers of a certain CAN network.
 * Depending on necessary baud rate modifications the controllers might have to reset.
 * This function returns E_OK if the Service request is accepted and setting of (new) baud rate started.
 * This function returns E_NOT_OK if the Service request is not accepted.
 *\n
 * @param   In:         Network - Handle of the addressed CAN network for the baud rate change.
 * @param   In:         BaudRateConfigID - references a baud rate configuration by ID.
 *\n
 *
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(Std_ReturnType, CANSM_CODE) CanSM_SetBaudrate(
                                                VAR(NetworkHandleType, AUTOMATIC) Network,
                                                CONST(uint16,AUTOMATIC) BaudRateConfigID
                                                );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif
/* FC_VariationPoint_END */
/**
 * @ingroup CANSM_H
 *
 * This function notify the CanSM module, that the CanNm has detected for the
 * affected partial CAN network a tx timeout exception, which shall be recovered by
 * the CanSM module with a transition to no communication and back to the requested
 * communication mode again.
 *\n
 * @param   In:         NetworkHandle- Affected CAN network
 *\n
 * @return None \n
 */

#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(void, CANSM_CODE) CanSM_TxTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle);
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(void, CANSM_CODE) CanSM_MainFunction(void);
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(void, CANSM_CODE) CanSM_DeInit(const CanSM_ConfigType* ConfigPtr);
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetBusoff_Substate(uint8 ControllerId, CanSM_BusOffRecoveryStateType* BORStatePtr);
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
extern FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetNetworkMode_Substate(
                                        VAR(uint8, AUTOMATIC) Indx_Network,
                                        P2VAR(CanSM_NetworkModeStateType, AUTOMATIC, CANSM_APPL_DATA) NetworkMode_SubstatePtr
                                        );
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"



/*#define  CANSM_H*/
#endif
/* FC_VariationPoint_START */
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     19.08.2015 BSH4KOR
*   CSCRM00965901	[ComStd] [CanSM18.0.1] Provide Substate Informations
* 
* AR40.18.0.0; 1     10.07.2015 BSH4KOR
*   CSCRM00784040;CSCRM00893937;CSCRM00894636;CSCRM00934604;CSCRM00723824;CSCRM0
*   0892708;CSCRM00902183;CSCRM00910862;CSCRM00938201
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784040;CSCRM00893937;CSCRM00894636;CSCRM00934604;CSCRM00723824;CSCRM0
*   0892708;CSCRM00902183;CSCRM00910862;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00797122;CSCRM00878628;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 1     03.06.2015 BSH4KOR
*   CSCRM00874858;CSCRM00797149
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00614659;CSCRM00797164;CSCRM00823542;CSCRM00782091;CSCRM00824660
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788996	[ComStd][CanIf] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00766043	[CanSM4.0] Incorrect Dem event callback function forwarded to 
*   Dem from CanSM
*   CSCRM00759289	[ComStd][CanSm]: Data output declaration in BAMF
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
*   CSCRM00763481	[ComStd][CanSm] Update doors specifications for Aspice 
*   compliant
* 
* AR40.15.2.0; 0     08.12.2014 BSH4KOR
*   CSCRM00732313	[CUBAS] Optimisation of oAW performance. Also, migrate to AEEE
*    and modify oAW scripts to support generators for Enum values.
*   CSCRM00614662	[CanIf Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code. Also, migrate to AEEE and modify oAW scripts to support generators 
*   for Enum values.
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanSM$
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
