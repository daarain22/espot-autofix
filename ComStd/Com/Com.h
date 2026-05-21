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
* $Namespace_:\Comp\Com$
* $Class_____:H$
* $Name______:Com$
* $Variant___:AR40.18.0.2$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef COM_H
#define COM_H

/*Start: Common Published information*/
/**
 * \defgroup COM_H    COM - AUTOSAR interfaces to upper layers and lower layers.
 * This interface provides the public export of Component Com and is to be included by the upper layer Component
 * and lower layer Component.\n
 * To use this interface include the header <b>Com.h</b>
 */

/**
 * @ingroup COM_H
 *
 * Vendor Id refers to a unique ID assigned by Autosar to every Member of Autosar Consortium. It is used in Com_GetVersionInfo() API\n
 */
#define COM_VENDOR_ID  6u

/**
 * @ingroup COM_H
 *
 * Module Id refers to a unique ID assigned by Autosar to every Module/Component within the Autosar BSW, used to indicate that module which is reporting the error during the call of Det_ReportError()\n
 */
#define COM_MODULE_ID 50u

/**
 * @ingroup COM_H
 *
 * Used to declare the Major Release Number of Autosar Main Baseline under which this Component Com is delivered
 */
#define COM_AR_RELEASE_MAJOR_VERSION 4u
/**
 * @ingroup COM_H
 *
 * Used to declare the Minor Release Number of Autosar Main Baseline under which this Component Com is delivered
 */
#define COM_AR_RELEASE_MINOR_VERSION  0u
/**
 * @ingroup COM_H
 *
 * Used to declare the Revision Release Number of Autosar Main Baseline under which this Component Com is delivered
 */
#define COM_AR_RELEASE_REVISION_VERSION  2u

/**
 * @ingroup COM_H
 *
 * Used to declare Software Major Version number of Component Com.
 */
#define COM_SW_MAJOR_VERSION  18u
/**
 * @ingroup COM_H
 *
 * Used to declare Software Minor Version number of Component Com.
 */
#define COM_SW_MINOR_VERSION  0u
/**
 * @ingroup COM_H
 *
 * Used to declare Software Patch Version number of Component Com.
 */
#define COM_SW_PATCH_VERSION  2u
/*End: Common Published information*/

/* START: Include Part   */
#include "ComStack_Types.h"
#if (!defined(COMTYPE_AR_RELEASE_MAJOR_VERSION) || (COMTYPE_AR_RELEASE_MAJOR_VERSION != COM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMTYPE_AR_RELEASE_MINOR_VERSION) || (COMTYPE_AR_RELEASE_MINOR_VERSION != COM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "Com_Cfg.h"
#if(COM_CONFIGURATION_USE_DET == STD_ON)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != COM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != COM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif
/* END: Include Part   */

/* DET Error ID's */

/**
 * @ingroup COM_H
 *
 * This macro represents the Error Id for the event when API service is called with wrong parameter. \n
 */
#define COM_E_PARAM         0x01
/**
 * @ingroup COM_H
 *
 * This macro represents the Error Id for the event when API service is called before COM module is uninitialised. \n
 */
#define COM_E_UNINIT        0x02
/**
 * @ingroup COM_H
 *
 * This macro represents the Error Id for the event when API service is called with NULL pointer. \n
 */
#define COM_E_PARAM_POINTER    0x03
/**
 * @ingroup COM_H
 *
 * This macro represents the Return code for the event when the service is currently not available. \n
 */
#define COM_SERVICE_NOT_AVAILABLE   0x80

/**
 * @ingroup COM_H
 *
 * This macro represents the Return code for the event when the buffer of a large I-PDU is locked. \n
 */
#define COM_BUSY                    0x81
/**
 * @ingroup COM_H
 *
 * This macro represents the identifier of the index based instance of COM module. \n
 */
#define COM_INSTANCE_ID  0u



/* START: Service Id's   */

/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_Init(). \n
 */
#define COMServiceId_Init                       0x01
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_DeInit(). \n
 */
#define COMServiceId_Deinit                     0x02
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_IpduGroupControl(). \n
 */
#define COMServiceId_IpduGroupControl           0x03
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_ReceptionDMControl(). \n
 */
#define COMServiceId_ReceptionDMControl            0x06
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_GetStatus(). \n
 */
#define COMServiceId_GetStatus                  0x07
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_GetConfigurationId(). \n
 */
#define COMServiceId_GetConfigurationId         0x08
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_GetVersionInfo(). \n
 */
#define COMServiceId_GetVersionInfo             0x09

/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_SendSignal(). \n
 */
#define COMServiceId_SendSignal                 0x0a
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_ReceiveSignal(). \n
 */
#define COMServiceId_ReceiveSignal              0x0b

/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_ReceiveDynSignal(). \n
 */
#define COMServiceId_ReceiveDynSignal           0x22

/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_SendDynSignal(). \n
 */
#define COMServiceId_SendDynSignal              0x21
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_UpdateShadowSignal(). \n
 */
#define COMServiceId_UpdateShadowSignal         0x0c
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_SendSignalGroup(). \n
 */
#define COMServiceId_SendSignalGroup            0x0d
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_ReceiveSignalGroup(). \n
 */
#define COMServiceId_ReceiveSignalGroup         0x0e
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_ReceiveShadowSignal(). \n
 */
#define COMServiceId_ReceiveShadowSignal        0x0f
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_InvalidateSignal(). \n
 */
#define COMServiceId_InvalidateSignal           0x10
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_InvalidateShadowSignal(). \n
 */
#define COMServiceId_InvalidateShadowSignal     0x16
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_InvalidateSignalGroup(). \n
 */
#define COMServiceId_InvalidateSignalGroup      0x1b
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_TriggerIpduSend(). \n
 */
#define COMServiceId_TriggerIpduSend            0x17
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_MainFunctionRx(). \n
 */
#define COMServiceId_MainFunctionRx             0x18
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_MainFunctionTx(). \n
 */
#define COMServiceId_MainFunctionTx             0x19
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_MainFunctionRouteSignals(). \n
 */
#define COMServiceId_MainFunctionRouteSignals   0x1a
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_TxConfirmation(). \n
 */
#define COMServiceId_TxConfirmation             0x40
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_TriggerTransmit(). \n
 */
#define COMServiceId_TriggerTransmit            0x41
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_RxIndication(). \n
 */
#define COMServiceId_RxIndication               0x42
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_ClearIpduGroupVector(). \n
 */
#define COMServiceId_ClearIpduGroupVector        0x1C
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_SetIpduGroup(). \n
 */
#define COMServiceId_SetIpduGroup               0x1D
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_SwitchIpduTxMode(). \n
 */
#define COMServiceId_SwitchIpduTxMode           0x27
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_StartOfReception(). \n
 */
#define COMServiceId_StartOfReception           0x25
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_CopyRxData(). \n
 */
#define COMServiceId_CopyRxData                 0x23
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_CopyTxData(). \n
 */
#define COMServiceId_CopyTxData                 0x24
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_TpRxIndication(). \n
 */
#define COMServiceId_TpRxIndication             0x1E
/**
 * @ingroup COM_H
 *
 * This macro represents the service ID for the API Com_TpTxConfirmation(). \n
 */
#define COMServiceId_TpTxConfirmation           0x26
/**
 * @ingroup COM_H
 *
 * This Macro used by EcuM to initialize COM module. \n
 */
#define Com_Config NULL_PTR




/* END: Service Id's   */

/****************************************************************************************************************
**                                   Global Function Prototypes                                                **
****************************************************************************************************************/


/* START: API declarations  */

/**
 * @ingroup COM_H
 *
 * This API initializes the Com Interface.\n
 *
 * @param in       config - Pointer to Com module's configuration data.\n
 *
 * @Param None \n
 * @return None \n
 */
/*COM432: Com_Init()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_Init(P2CONST(Com_ConfigType, AUTOMATIC, COM_APPL_CONST) config);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
  * @ingroup COM_H
  *
  * This API deinitializes the Com Interface.\n
  *
  * @param None \n
  * @return None \n
  */
/*COM130: Com_DeInit()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_DeInit(void);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service for controlling the Ipdu groups.\n
 *
 * @param in       ipduGroupVector - I-PDU group vector containing the activation state (stopped = 0/ started = 1) for all I-PDU groups.\n
 * @param in       initialize - Flag to request initialization of the I-PDUs which are newly started.\n
 *
 * @return None \n
 */
/*COM564: Com_IpduGroupControl()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_IpduGroupControl(VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector, VAR(boolean, AUTOMATIC) initialize );
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service to clear Ipdu group vector.\n
 *
 * @param in       ipduGroupVector - I-PDU group vector containing the activation state (stopped = 0/ started = 1) for all I-PDU groups.\n
 *
 * @return None \n
 */
/*COM562: Com_ClearIpduGroupVector()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_ClearIpduGroupVector(VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service to set bit of the given Ipdu group vector that corresponds to the given I-PDU group.\n
 *
 * @param in       ipduGroupVector - I-PDU group vector containing the activation state (stopped = 0/ started = 1) for all I-PDU groups.\n
 * @param in       IpduGroupId - Id of the IpduGroup.\n
 * @param in       bitval - New value of the corresponding bit.\n
 *
 * @return None \n
 */
/*COM563: Com_SetIpduGroup()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_SetIpduGroup(VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector, VAR(Com_IpduGroupIdType, AUTOMATIC) IpduGroupId, VAR(boolean, AUTOMATIC) bitval );
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service to enable deadline monitoring for the I-PDU groups within the given I-PDU group.\n
 *
 * @param in       ipduGroupVector - Contains the requested deadline monitoring state (disabled = 0/ enabled = 1) for all I-PDU groups.\n
 *
 * @return None \n
 */
/*COM193: Com_EnableReceptionDM()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_ReceptionDMControl(VAR(Com_IpduGroupVector, AUTOMATIC)  ipduGroupVector);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service to get the status of the AUTOSAR COM module.\n
 *
 * @return       COM_INIT :the AUTOSAR COM module is initialized and usable.\n
 * @return       COM_UNINIT:AUTOSAR COM module is not initialized and not usable \n
 */
/*COM194: Com_GetStatus()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(Com_StatusType, COM_CODE) Com_GetStatus(void);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/**
 * @ingroup COM_H
 *
 *  Service provides the configuration ID.\n
 *
 * @return          Configuration ID
 */
/*COM375: Com_GetConfigurationId()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint32, COM_CODE) Com_GetConfigurationId(void);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/*COM425:This function shall be pre compile time configurable On/Off by the configuration
            parameter: COM_VERSION_INFO_API */
#if (COM_VERSION_INFO_API == STD_ON)

/**
 * @ingroup COM_H
 *
 * Service for obtaining the Version info.\n
 * @param out       versioninfo - Pointer to where to store the version information of this module.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, COM_APPL_DATA) versioninfo);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif

/**
 * @ingroup COM_H
 *
 * Service updates the signal object identified by SignalId with the signal referenced by the SignalDataPtr parameter.\n
 *
 * @param in       SignalId - Id of the signal.\n
 * @param in       SignalDataPtr - The pointer to the address where the application data is available.\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_SendSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId, P2CONST(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service for receiving the signal, This API copies the data to the application buffer.\n
 *
 * @param in       SignalId - Id of the signal.\n
 * @param in       SignalDataPtr - The pointer to the address where the application data is available.\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_ReceiveSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId,P2VAR(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service for Invalidating the signal.\n
 *
 * @param in       SignalId - Id of the signal.\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_InvalidateSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#ifdef COM_TX_SIGNALGROUP

/**
 * @ingroup COM_H
 *
 *  service updates a group signal with the data, referenced by SignalDataPtr
 *  The update of the group signal data is done in the shadow buffer\n
 *
 * @param in       SignalId - Id of the signal.\n
 * @param in       SignalDataPtr - The pointer to the address where the application data is available.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_UpdateShadowSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId,P2CONST(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service copies the content of the associated shadow buffer to the associated I-PDU buffer.Prior to this call,
   all group signals should be updated in the shadow buffer by the call of Com_UpdateShadowSignal.\n
 *
 * @param in       SignalGroupId - Id of the SignalGroup.\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_SendSignalGroup(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGroupId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service for Invalidating the shadow signal (i.e Group signal).\n
 *
 * @param in       SignalId - Id of the signal.\n
 *
 * @return None \n
 */
/*COM288: Com_InvalidateShadowSignal()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_InvalidateShadowSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service for Invalidating the Signal Group.\n
 *
 * @param in       SignalGroupId - Id of the Signal Group.\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_InvalidateSignalGroup(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGroupId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif
#ifdef COM_RX_SIGNALGROUP

/**
 * @ingroup COM_H
 *
 * Service used to copy the SignalGroup content from IpduBuffer to Shadowbuffer.\n
 *
 * @param in       SignalGroupId - Id of the Signal Group.\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.\n
 */
/*COM201: Com_ReceiveSignalGroup()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_ReceiveSignalGroup(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGroupId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service for receiving the shadow Signal.\n
 *
 * @param in       SignalId - Id of the signal.\n
 * @param in       SignalDataPtr - Pointer to the the signal data .\n
 *
 * @return None \n
 */
/*COM202: Com_ReceiveShadowSignal()*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_ReceiveShadowSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId,P2VAR(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif

/**
 * @ingroup COM_H
 *
 * Service updates the signal object identified by SignalId with the signal referenced by the SignalDataPtr parameter,
 * with length referenced by length parameter.\n
 * @param in       SignalId         - Id of the signal.\n
 * @param in       SignalDataPtr - The pointer to the address where the application data is available.\n
 * @param in       Length         - The Length of the signal to be transmitted.\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.\n
                   E_NOT_OK    - if the requested length is greater than maximum configured length.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_SendDynSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId, P2CONST(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr,
        VAR(uint16, AUTOMATIC) Length);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service for receiving the signal, This API copies the data to the application buffer, with length in LengthPtr.\n
 *
 * @param in       SignalId - Id of the signal.\n
 * @param in       SignalDataPtr - The pointer to the address where the application data is available.\n
 * @param in/out   LengthPtr - The pointer to the address where the received length of the signal is updated.\n
 *                     LengthPtr - The pointer to the address where the received length is expected to be greater or equal to received length\n
 * @return         E_OK - Service has been accepted.\n
                   COM_SERVICE_NOT_AVAILABLE - Corresponding I-PDU group was stopped.
                   E_NOT_OK - if application requests for length less than the received length\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_ReceiveDynSignal(VAR(Com_SignalIdType, AUTOMATIC) SignalId,P2VAR(void, AUTOMATIC, COM_APPL_DATA) SignalDataPtr,
        P2VAR(uint16, AUTOMATIC, COM_APPL_DATA) LengthPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/**
 * @ingroup COM_H
 *
 * Service used within the Ipdu-Callout. The I-PDU with the given ID is triggered for transmission.\n
 *
 * @param in       PduId - Id of the Tx Ipdu.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_TriggerIPDUSend(VAR(PduIdType, AUTOMATIC) PduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service called by the lower layer when an AUTOSAR COM I-PDU shall be transmitted. Copies the contents of
   I-PDU transmit buffer to the L-PDU buffer given by PduInfoPtr.\n
 *
 * @param in       TxPduId - Id of the Tx Ipdu.\n
 * @param in       PduInfoPtr - Pointer to the address where the COM module shall copy the Ipdu data and length information.\n
 * @return         E_OK - SDU has been copied and SduLength indicates the number of copied bytes. \n
                   E_NOT_OK - No SDU has been copied. PduInfoPtr must not be used since it may contain a\n
                              NULL pointer or point to invalid data.
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(Std_ReturnType, COM_CODE) Com_TriggerTransmit(VAR(PduIdType, AUTOMATIC) TxPduId,P2VAR(PduInfoType, AUTOMATIC, COM_APPL_DATA) PduInfoPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service called by the lower layer after an I-PDU has been received.\n
 *
 * @param in       RxPduId - Id of the received Ipdu.\n
 * @param in       PduInfoPtr - Contains the length of the received I-PDU and a pointer to a buffer containing the I-PDU.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_RxIndication(VAR(PduIdType, AUTOMATIC) RxPduId,P2CONST(PduInfoType, AUTOMATIC, COM_APPL_DATA) PduInfoPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service called by the lower layer after the PDU has been transmitted on the network.\n
 *
 * @param in       TxPduId - Id of the Tx Ipdu.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_TxConfirmation(VAR(PduIdType, AUTOMATIC) TxPduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service to perform the processing of the AUTOSAR COM reception activities that are not directly initiated by the calls from the RTE and PDU-R.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_MainFunctionRx(void);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Service to perform the processing of the AUTOSAR COM transmission activities that are not directly initiated by the calls from the RTE and PDU-R.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_MainFunctionTx(void);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
 * @ingroup COM_H
 *
 * Calls the signal gateway part of the AUTOSAR COM module to forward received signals to be routed.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_MainFunctionRouteSignals(void);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_START */
#if (COM_COMMON_TX_PERIOD == STD_ON)
/**
* @ingroup COM_H
*
* The below function is used to change the Periodicity of all the Tx frames .\n
*
* @param in      CommonPeriod - New period (interms of multiples of Com_mainFunctionTx() raster time)\n
*
* @return None \n
*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_ReduceBusload(VAR(uint16, AUTOMATIC) CommonPeriod);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/**
* @ingroup COM_H
*
* The below function is used to change the period of all the Tx frames to a old period from common TX period, set by \n
* function Com_ReduceBusload().\n
*
* @return None \n
*/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_RestoreBusload (void);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* COM_COMMON_TX_PERIOD */
/* FC_VariationPoint_END */

/* FC_VariationPoint_START */
/* CC specific function */
 /**
 * @ingroup COM_H
 *
 * this function checks whether the Tx frame is scheduled to be sent in the coming cycle.\n
 *
 * @param in       ComTxPduId - Tx ipdu ID.\n
 * @param ComCallerTaskCycle , this parameter is the value of caller's task cycle in ms.
 * i.e : if the Caller is in 1ms, then the ComCallerTaskCycle = 1
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
#ifndef COM_TXSCHEDULED_DIFF_TIMEBASE
extern FUNC(boolean, COM_CODE) Com_IsTxScheduled(VAR(PduIdType, AUTOMATIC) ComTxPduId);
#else
extern FUNC(boolean, COM_CODE) Com_IsTxScheduled(VAR(PduIdType, AUTOMATIC) ComTxPduId, VAR(uint16, AUTOMATIC)ComCallerTaskCycle);
#endif
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_END */
/* FC_VariationPoint_START */
/**
 * @ingroup COM_H
 *
 *  Service for Reading the length of the received IPdu.\n
 *
 * @param in       ComRxPduId - Id of the I-PDU of which the transmission mode shall be changed.\n
 * @param in       RxIPduLengthPtr - The transmission mode that shall be set.\n
 *
 * @return         E_OK - Service has been accepted.\n
 * @return         COM_SERVICE_NOT_AVAILABLE-\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(uint8, COM_CODE) Com_ReadRxIPduLength(VAR(PduIdType, AUTOMATIC) ComRxPduId, P2VAR(PduLengthType, AUTOMATIC, COM_APPL_DATA) RxIPduLengthPtr);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_END */
/**
 * @ingroup COM_H
 *
 * The service Com_SwitchIpduTxMode sets the transmission mode of the I-PDU referenced by PduId to Mode.\n
 *
 * @param in       PduId - Id of the I-PDU of which the transmission mode shall be changed.\n
 * @param in       Mode - The transmission mode that shall be set.\n
 *
 * @return None \n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void,COM_CODE) Com_SwitchIpduTxMode(VAR(PduIdType, AUTOMATIC) PduId, VAR(boolean, AUTOMATIC)  Mode);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#ifdef COM_PROVIDE_IPDU_STATUS
/**
 * @ingroup COM_H
 *
 * The service COM_ProvideRxIpduStatus returns the status of Rx I-PDU referenced by PduId.\n
 *
 * @param in       PduId - Id of the I-PDU of which the IPDU status is required.\n
 *
 * @return boolean - the service returns TRUE,  if the Ipdu is STARTED,\n
 *                                  returns FALSE, if the Ipdu is STOPPED.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(boolean,COM_CODE) Com_ProvideRxIpduStatus(VAR(PduIdType, AUTOMATIC) PduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/**
 * @ingroup COM_H
 *
 * The service COM_ProvideTxIpduStatus returns the status of Tx I-PDU referenced by PduId.\n
 *
 * @param in       PduId - Id of the I-PDU of which the IPDU status is required.\n
 *
 * @return boolean - the service returns TRUE,  if the Ipdu is STARTED,\n
 *                                  returns FALSE, if the Ipdu is STOPPED.\n
 */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(boolean,COM_CODE) Com_ProvideTxIpduStatus(VAR(PduIdType, AUTOMATIC) PduId);
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif/* #ifdef COM_PROVIDE_IPDU_STATUS */

#ifdef COM_TP_IPDUTYPE

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(BufReq_ReturnType, COM_CODE) Com_StartOfReception(PduIdType ComRxPduId, PduInfoType* TpSduInfoPtr, PduLengthType TpSduLength, PduLengthType* RxBufferSizePtr );
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(BufReq_ReturnType, COM_CODE) Com_CopyRxData( PduIdType PduId, PduInfoType* PduInfoPointer, PduLengthType* RxBufferSizePtr );
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(BufReq_ReturnType, COM_CODE) Com_CopyTxData( PduIdType PduId, PduInfoType* PduInfoPtr, RetryInfoType* RetryInfoPtr, PduLengthType* TxDataCntPtr );
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_TpRxIndication( PduIdType PduId, NotifResultType Result );
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#define COM_START_SEC_CODE
#include "Com_MemMap.h"
extern FUNC(void, COM_CODE) Com_TpTxConfirmation( PduIdType PduId, NotifResultType Result );
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif /* COM_TP_IPDUTYPE */

/* END: API declarations  */

#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.2; 0     24.09.2015 BSH4KOR
*   CSCRM00977787	[Com] Cycle time shall be calibratable for Rx frames too
* 
* AR40.18.0.1; 0     19.08.2015 BSH4KOR
*   CSCRM00969573	[ComStd]Com: Importer Delivery to  Rev_21_AR40.18.0.1 bug fix
* 
* AR40.18.0.0; 1     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00514070;CSCRM00892826;CSCRM00882158;CSCRM00878614;CSCRM00874884;CSCRM0
*   0880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     06.04.2015 BSH4KOR
*   CSCRM00823946	[Com]Issue with providing ComEcuCValues for RteGenerator with 
*   TDATA-ARB class
*   CSCRM00827954	[ComStd]Nissan XHk2: New API implementation for Enablement 
*   status of ComIpdu
*   CSCRM00774569	[CUBAS] [iSolar][ComStd] EcucParamDef - general cleanup
*   CSCRM00797886	[CUBAS] [iSolar][ComSrv] [ASW4X_BSWMD_0001][ComStd] - Missing 
*   or wrong category for BSW module
*   CSCRM00813329	[ComStd]Porting BswDoc.arxml files for ComStd into AR40.17.0.0
*    baseline
*   CSCRM00835835	[ComStd]Archive all the sources through eASEE_Synch tool to 
*   AR40.17.0.0
* 
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00782409	[ComStd][COM] Support Callout out of an I-PDU callout, 
*   AR.4.0.3 [COM381], [COM346],...
*   CSCRM00792708	Com4.0: Porting AR4016.2.0 tasks into CI repo
*   CSCRM00781519	[Com 4.0] Provide missing features needed for GM-IOT
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00719929	[COM 4.0]No immediate Com_IpduSend for EventSignals
*   CSCRM00765014	Com4.0: Fix Errata 4455 --> CSCRM00764822
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
*   CSCRM00761163	[ComStd][Integrate most current available SysDescrImporter 
*   from EMT]Integration activities for ComStd AR40.16.0.0
* 
* AR40.15.2.0; 0     04.12.2014 BSH4KOR
*   CSCRM00690795	[FrIf] Fr_GeneralTypes limits FlexRay to 256 PDUs so extend to
*    uint16
* 
* $
*********************************************************************************************************
</BASDKey>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
