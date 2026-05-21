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
* $Name______:Nm$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef NM_H
#define NM_H

/**
\defgroup NM_H    Nm - Autosar Generic Network Management Interface.
*/

/**
 ***************************************************************************************************
 * \moduledescription
 *                      NM Interface main header file
 *
 * \scope               This is included by all the applications controlling NM
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Version Information Defines
 ***************************************************************************************************
 */

/* Common Published information is no more generated in configuration according to AUROSAR 3.0 ParamDef */

/**
 * @ingroup NM_H
 *
 *  BOSCH vendor id according to AUTOSAR vendor list.
 */
#define NM_VENDOR_ID                        0x06u


/**
 * @ingroup NM_H
 *
 * Nm module id(according to AUTOSAR BSW module list) .
 */
#define NM_MODULE_ID                        0x1Du

/* Version of AUTOSAR Nm specification */
/**
 * @ingroup NM_H
 *
 * Major version of Nm.
 */
#define NM_AR_RELEASE_MAJOR_VERSION             4u

/**
 * @ingroup NM_H
 *
 * Minor version of Nm.
 */
#define NM_AR_RELEASE_MINOR_VERSION             0u

/**
 * @ingroup NM_H
 *
 * Revision version of Nm.
 */
#define NM_AR_RELEASE_REVISION_VERSION          2u

/* Version of AUTOSAR Nm implementation */
/**
 * @ingroup NM_H
 *
 * Major version of AUTOSAR Nm Software.
 */
#define NM_SW_MAJOR_VERSION                 18u

/**
 * @ingroup NM_H
 *
 * Minor version of AUTOSAR Nm Software.
 */
#define NM_SW_MINOR_VERSION                 0u

/**
 * @ingroup NM_H
 *
 * Patch version of AUTOSAR Nm Software.
 */
#define NM_SW_PATCH_VERSION                 0u


/* Development Error Codes for DET Support*/
/**
 * @ingroup NM_H
 *
 * Macro to indicate unitialization of Nm.
 */
#define NM_E_UNINIT                0x00

/**
 * @ingroup NM_H
 *
 * Macro to indicate Nm Network handle is not configured.
 */
#define NM_E_HANDLE_UNDEF           0x01

/**
 * @ingroup NM_H
 *
 * Macro to indicate NULL pointer is passed as an argument to a function.
 */
#define    NM_E_PARAM_POINTER       0x02

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* NM Types header for common types */
#include "NmStack_Types.h"

/* NM Interface configuration header */
#include "Nm_Cfg.h"

#include "ComStack_Types.h"
#if (!defined(COMTYPE_AR_RELEASE_MAJOR_VERSION) || (COMTYPE_AR_RELEASE_MAJOR_VERSION != NM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMTYPE_AR_RELEASE_MINOR_VERSION) || (COMTYPE_AR_RELEASE_MINOR_VERSION != NM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/**
 * @ingroup NM_H
 *
 * This typedef is used to define datatype of Nm_TimerType.
 */

typedef uint32 Nm_TimerType;

/* type definition of the configuration structure containing pointers to configuration structures of
   CAN NM, FR NM and UDP NM
 */
/**
 * @ingroup NM_H
 *
 * This is the configuration of Nm  \n
 * typedef struct                   \n
 * {                                \n
 *      Nm_TimerType        ShutdownDelay;      This variable consists the value of configured time, for which \n
 *                                              NmCoordinator can wait in Preparewaitsleep before entering into \n
 *                                              waitsleep. \n
 * #if (NM_STATE_REPORT_ENABLED != STD_OFF) \n
 *      Com_SignalIdType    NMSSignal;          This variable decides whether NMS report is enabled or not  \n
 * #endif \n
 *      Nm_BusType          BusNmType;          This variable stores the type of Bus. \n
 *      NetworkHandleType   ClusterIdx;         This variable Stores the index of the cluster. \n
 *      NetworkHandleType   comMHandle;         This variable stores the handle of comM channel. \n
 * } Nm_ConfigType;
 */
typedef struct
{
    Nm_TimerType        ShutdownDelay;
#if (NM_STATE_REPORT_ENABLED != STD_OFF)
    Com_SignalIdType    NMSSignal;
#endif
    Nm_BusType          BusNmType;
    NetworkHandleType   ClusterIdx;
    NetworkHandleType   comMHandle;

} Nm_ConfigType;


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**
 * @ingroup NM_H
 *
 *  This is the main function of NM Coordinator \n
 *
 *  @Param None \n
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_MainFunction(void);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"


/**
 * @ingroup NM_H
 *
 *  To get the current state of NM Coordinator  \n
 *
 *  @param  NetworkHandle   - Identification of the NM-channel.                                \n
 *  @param  nmCoordStatePtr - Pointer to the location where the coordinator state shall be copied        \n
 *
 *  @return NM_E_OK             - No error.                                                     \n
 *          NM_E_NOT_OK         - Getting of NmCoord state has failed.               \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_GetCoordState
(
    const NetworkHandleType NetworkHandle,
    CONSTP2VAR(Nm_CoordStateType, AUTOMATIC, NM_APPL_DATA) nmCoordStatePtr
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"


/**
 * @ingroup NM_H
 *
 *  This function initializes the NM Interface. \n
 *
 * @Param None \n
 * @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_Init(void);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the AUTOSAR interface for triggering passive start up of NM, this API calls either  \n
 *  CanNm_PassiveStartUp or FrNm_PassiveStartUp based on the configuration.                     \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                \n
 *
 *  @return NM_E_OK             - No error.                                                     \n
 *          NM_E_NOT_OK         - Passive start of network management has failed.               \n
 *          NM_E_NOT_EXECUTED   - Passive start of network management not allowed.              \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_PassiveStartUp(const NetworkHandleType NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the AUTOSAR interface to request Network. This API calls either CanNm_NetworkRequest\n
 *  or FrNm_NetworkRequest based on the configuration.                                          \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                \n
 *
 *  @return NM_E_OK             - No error.                                                     \n
 *          NM_E_NOT_OK         - Request for bus communication has failed.                     \n
 *          NM_E_NOT_EXECUTED   - Function to request bus communication is not executed.        \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_NetworkRequest(const NetworkHandleType NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the AUTOSAR interface to release Network, this API calls either CanNm_NetworkRelease\n
 *  or FrNm_NetworkRelease based on the configuration.                                          \n
 *
 *  @param  In: NetworkHandle- Identification of the NM-channel.                                \n
 *
 *  @return NM_E_OK             - No error                                                      \n
 *          NM_E_NOT_OK         - Release for bus communication has failed.                     \n
 *          NM_E_NOT_EXECUTED   - Function to release bus communication not executed.           \n
 *
 */

#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_NetworkRelease(const NetworkHandleType NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the AUTOSAR interface to get the current state of NM,                           \n
 *  this API calls either CanNm_GetState or FrNm_GetState based on the configuration.       \n
 *
 *  @param  In:     NetworkHandle-  Identification of the NM-channel.                       \n
 *  @param  out:    nmStatePtr   -  Pointer to the location where the state of the network  \n
 *                                  management shall be copied.                             \n
 *  @param  out:    nmModePtr    -  Pointer to the location where the mode of the network   \n
 *                                  management shall be copied.                             \n
 *
 *  @return NM_E_OK              -  No error.                                               \n
 *          NM_E_NOT_OK          -  Getting of NM state has failed.                         \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_GetState
(
    const NetworkHandleType NetworkHandle,
    CONSTP2VAR(Nm_StateType, AUTOMATIC, NM_APPL_DATA) nmStatePtr,
    CONSTP2VAR(Nm_ModeType, AUTOMATIC, NM_APPL_DATA) nmModePtr
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the AUTOSAR interface for setting the user data for NM messages transmitted next on \n
 *  the bus, this API calls either CanNm_SetUserData or FrNm_SetUserData based on the channel   \n
 *  handle passed.                                                                              \n
 *
 *  @param  In: NetworkHandle - Identification of the NM-channel.                               \n
 *  @param  In: nmUserDataPtr - Pointer where the user data for the next transmitted NM message \n
 *                              shall be copied from.                                           \n
 *
 *  @return NM_E_OK           - No error.                                                       \n
 *          NM_E_NOT_OK       - Setting of user data has failed.                                \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_SetUserData
(
    const NetworkHandleType NetworkHandle,
    CONSTP2CONST(uint8, AUTOMATIC, NM_APPL_DATA) nmUserDataPtr
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the AUTOSAR interface for getting the user data out of the most recently received   \n
 *  NM message, this API calls either CanNm_GetUserData or FrNm_GetUserData based on the        \n
 *  channel handle.                                                                             \n
 *
 *  @param  In:     NetworkHandle - Identification of the NM-channel.                           \n
 *  @param  out:    nmUserDataPtr - Pointer where user data out of the last successfully received   \n
 *                                  NM message shall be copied to.                              \n
 *
 *  @return NM_E_OK               - No error.                                                   \n
 *          NM_E_NOT_OK           - Getting of user data has failed                             \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_GetUserData
(
    const NetworkHandleType NetworkHandle,
    CONSTP2VAR(uint8, AUTOMATIC, NM_APPL_DATA) nmUserDataPtr
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the AUTOSAR interface for getting the whole NM PDU out of the most recently received        \n
 *  NM message, this API calls either CanNm_GetPduData or FrNm_GetPduData based on the channel handle.  \n
 *
 *  @param  In:     NetworkHandle - Identification of the NM-channel.                                   \n
 *  @param  out:    nmPduData     - Pointer where whole Pdu data out of the most recently received NM   \n
 *                                  message shall be copied to.                                         \n
 *
 *  @return NM_E_OK               - No error.                                                           \n
 *          NM_E_NOT_OK           - Getting of PDU has failed.                                          \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_GetPduData
(
    const NetworkHandleType NetworkHandle,
    CONSTP2VAR(uint8, AUTOMATIC, NM_APPL_DATA) nmPduData
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This function is used to get the node identifier out of the last NM message received on the bus.    \n
 *
 *  @param  In:     NetworkHandle - Identification of the NM-channel.                                   \n
 *  @param  out:    nmNodeIdPtr   - Pointer where node identifier out of the last successfully          \n
 *                                  received NM message shall be copied to.                             \n
 *
 *  @return NM_E_OK               - Getting of node identifier is successful.                           \n
 *          NM_E_NOT_OK           - Getting of node identifier has failed.                              \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_GetNodeIdentifier
(
    const NetworkHandleType NetworkHandle,
    CONSTP2VAR(uint8, AUTOMATIC, NM_APPL_DATA) nmNodeIdPtr
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This function is used to get the node identifier of the host ECU.                               \n
 *
 *  @param  In:     NetworkHandle - Identification of the NM-channel.                               \n
 *  @param  out:    nmNodeIdPtr   - Pointer where node identifier of host ECU shall be copied to.   \n
 *
 *  @return NM_E_OK               - Getting of node identifier of the host ECU is successful.       \n
 *          NM_E_NOT_OK           - Getting of node identifier of the host ECU has failed.          \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_GetLocalNodeIdentifier
(
    const NetworkHandleType NetworkHandle,
    CONSTP2VAR(uint8, AUTOMATIC, NM_APPL_DATA) nmNodeIdPtr
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This AUTOSAR interface gets the status of remote sleep detection.                               \n
 *
 *  @param  In:     NetworkHandle       - Identification of the NM-channel.                         \n
 *  @param  out:    nmRemoteSleepIndPtr - Pointer to the location where the check result of remote sleep    \n
 *                                        indication shall be copied.                               \n
 *
 *  @return NM_E_OK               - No error.                                                       \n
 *          NM_E_NOT_OK           - Checking of remote sleep indication state has failed.           \n
 *          NM_E_NOT_EXECUTED     - Checking of remote sleep indication state is not executed.      \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_CheckRemoteSleepIndication
(
    const NetworkHandleType NetworkHandle,
    CONSTP2VAR(boolean, AUTOMATIC, NM_APPL_DATA) nmRemoteSleepIndPtr
);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This AUTOSAR interface causes Repeat Message Request to be transmitted next on the bus.         \n
 *
 *  @param  In: NetworkHandle   - Identification of the NM-channel.                                 \n
 *
 *  @return NM_E_OK             - No error.                                                         \n
 *          NM_E_NOT_OK         - Repeat Message Request has failed.                                \n
 *          NM_E_NOT_EXECUTED   - Repeat Message Request is currently not executed.                 \n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_RepeatMessageRequest(const NetworkHandleType NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the interface to disable NM transmission.                                               \n
 *
 *  @param  In: NetworkHandle   - Identification of the NM-channel.                                 \n
 *
 *  @return NM_E_OK             - No error.                                                         \n
 *          NM_E_NOT_OK         - disabling of transmission has failed.                             \n
 *          NM_E_NOT_EXECUTED   - service is not executed (e.g., as <Bus>Nm is not in Network mode).\n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_DisableCommunication(const NetworkHandleType NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This is the interface to enable NM transmission.                                                \n
 *
 *  @param  In: NetworkHandle   - Identification of the NM-channel.                                 \n
 *
 *  @return NM_E_OK             - No error.                                                         \n
 *          NM_E_NOT_OK         - enabling of transmission has failed.
 *          NM_E_NOT_EXECUTED   - Service is not executed (e.g., as <Bus>Nm is not in Network mode).\n
 *
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(Nm_ReturnType, NM_CODE) Nm_EnableCommunication(const NetworkHandleType NetworkHandle);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/**
 * @ingroup NM_H
 *
 *  This service returns the version information of this module.                                        \n
 *
 *  @param  out:    nmVerInfoPtr    - Pointer to where to store the version information of this module. \n
 *
 *  @return None \n
 */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
extern FUNC(void, NM_CODE) Nm_GetVersionInfo (P2VAR(Std_VersionInfoType, AUTOMATIC, NM_APPL_CONST) nmVerInfoPtr);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

#endif /* NM_H */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782245;CSCRM00881943;CSCRM00882000;CSCRM00882018;CSCRM00893792;CSCRM0
*   0893937;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 0     16.06.2015 BSH4KOR
*   CSCRM00874884;CSCRM00880573;CSCRM00878620
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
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
* AR40.16.0.0; 0     08.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
* 
* AR40.15.2.0; 0     01.12.2014 BSH4KOR
*   CSCRM00715521	[ComStd][Nm] Activation of INPUT_VALIDATION1 in the AR4.0 COMP
*    specific BAMF
* 
* AR40.15.0.0; 0     16.10.2014 BSH4KOR
*   CSCRM00719184	[ComStd][Nm] Adapt Nm to support UdpNm AR 4 0 2 version info
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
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
* AR40.12.0.0; 0     30.04.2014 BSH4KOR
*   CSCRM00655744	[Nm 40] : Postfixing of #defines for AR version information 
*   shall be done same in all ComStd components
*   CSCRM00662149	[ComStd]Integration tasks for April baseline
* 
* AR40.11.0.0; 0     06.03.2014 BSH4KOR
*   CSCRM00630713	[ComStd] BSWMD adaptions due to new RTE generator
*   CSCRM00630688	[ComStd] The comp structure and the ComStd.clf does not match
*   CSCRM00637666	[CanIf]correct the  mapping of Boolean application data type 
*   to  /AUTOSAR_Platform/ImplementationDataTypes/uint8
*   CSCRM00637667	[ComM]correct the  mapping of Boolean application data type to
*     /AUTOSAR_Platform/ImplementationDataTypes/uint8
*   CSCRM00637668	[FrIf]correct the  mapping of Boolean application data type to
*     /AUTOSAR_Platform/ImplementationDataTypes/uint8
*   CSCRM00637669	[FrSM]correct the  mapping of Boolean application data type to
*     /AUTOSAR_Platform/ImplementationDataTypes/uint8
*   CSCRM00632524	[ComStd 4.0] Prepare Integration stand for February baseline.
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<BASDKey>
*********************************************************************************************************
* End of header file : $Name______:Nm$
*********************************************************************************************************
</BASDKey>*/
