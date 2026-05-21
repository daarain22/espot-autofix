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
* $Namespace_:\Comp\Xcp$
* $Class_____:H$
* $Name______:Xcp_Types$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _XCP_TYPES_H
#define _XCP_TYPES_H

/***************************************************************************************************
* Includes
***************************************************************************************************/


/***************************************************************************************************
* Protocol parameters
***************************************************************************************************/
/* Current Session Status parameter
   7 6 5 4 3 2 1 0
   | | | | | | | |
   | | | | | | | +- STORE_CAL_REQ
   | | | | | | +--- reserved
   | | | | | +----- STORE_DAQ_REQ
   | | | | +------- CLEAR_DAQ_REQ
   | | | +--------- reserved
   | | +----------- reserved
   | +------------- DAQ_RUNNING
   +--------------- RESUME
*/

/**
 * @ingroup XCP_TYPES_H
 *
 *  REQuest to STORE CALibration data (1-set, 0-reset)
 */
#define XCP_STORE_CAL_REQ        0x01u

/**
 * @ingroup XCP_TYPES_H
 *
 *  REQuest to STORE DAQ list  (1-set, 0-reset)
 */
#define XCP_STORE_DAQ_REQ        0x04u

/**
 * @ingroup XCP_TYPES_H
 *
 *  REQuest to CLEAR DAQ configuration (1-set, 0-reset)
 */
#define XCP_CLEAR_DAQ_REQ        0x08u

/**
 * @ingroup XCP_TYPES_H
 *
 *  Data Transfer (1-running, 0-not running)
 */
#define XCP_DAQ_RUNNING          0x40u

/**
 * @ingroup XCP_TYPES_H
 *
 *  RESUME Mode
 */
#define XCP_RESUME               0x80u

/**
 * @ingroup XCP_TYPES_H
 *
 *  not in ASAM but needed to handle upload size > 7 bytes
 */
#define XCP_UPLOAD_RUNNING       0x20u


/* DAQ_LIST_MODE Flags
   7 6 5 4 3 2 1 0
   | | | | | | | |
   | | | | | | | +- SELECTED  /  ALTERNATING
   | | | | | | +--- DIRECTION
   | | | | | +----- reserved
   | | | | +------- reserved
   | | | +--------- TIMESTAMP
   | | +----------- PID_OFF
   | +------------- RUNNING
   +--------------- RESUME
*/
/**
 * @ingroup XCP_TYPES_H
 *
 *  0 - DAQ list is not part of configuration used in RESUME mode
 *  1 - DAQ list is part of configuration used in RESUME mode
 */
#define XCP_DAQLISTMODE_RESUME          0x80u

/**
 * @ingroup XCP_TYPES_H
 *
 *  0 - DAQ list is inactive
 *  1 - DAQ list is active"
 */
#define XCP_DAQLISTMODE_RUNNING         0x40u

/**
 * @ingroup XCP_TYPES_H
 *
 *  0 - DTO is transmitted with Identification field
 *  1 - DTO is transmitted withot Identification field
 */
#define XCP_DAQLISTMODE_PID_OFF         0x20u

/**
 * @ingroup XCP_TYPES_H
 *
 *  0 - Timestamp is disabled
 *  1 - Timestamp is enabled."
 */
#define XCP_DAQLISTMODE_TIMESTAMP       0x10u

/**
 * @ingroup XCP_TYPES_H
 *
 *  0 - XCP DAQ Data Acquisition Mode (Slave -> Master) is set
 *  1 - XCP STIM Data Stimulation Mode ( Master -> Slave) is set
 */
#define XCP_DAQLISTMODE_DIRECTION       0x02u

/**
 * @ingroup XCP_TYPES_H
 *
 *  0 - XCP DAQ list not SELECTED
 *  1 - XCP DAQ list SELECTED
 */
#define XCP_DAQLISTMODE_SELECTED        0x01u
#define XCP_DAQLISTMODE_ALTERNATING     0x01u


/* RESOURCE parameter
   7 6 5 4 3 2 1 0
   | | | | | | | |
   | | | | | | | +- calibration/paging available(1) or not (0)
   | | | | | | +--- reserved
   | | | | | +----- DAQ lists available (1) or not (0)
   | | | | +------- stimulation available (1) or not (0)
   | | | +--------- Flash programming available (1) or not (0)
   | | +----------- reserved
   | +------------- reserved
   +--------------- reserved
*/
/**
 * @ingroup XCP_TYPES_H
 *
 *  CALibration and PAGing
 *  0 - Calibration/paging not available
 *  1 - Calibration/paging available
 */
#define XCP_RESOURCE_CALPAG      0x01u

/**
 * @ingroup XCP_TYPES_H
 *
 *  DAQ list supported
 *  0 - DAQ list not available
 *  1 - DAQ list available
 */
#define XCP_RESOURCE_DAQ         0x04u

/**
 * @ingroup XCP_TYPES_H
 *
 *  STIMulation
 *  0 - Stimulation not available
 *  1 - Stimulation available
 *  Data stimulation mode of a DAQ list available
 */
#define XCP_RESOURCE_STIM        0x08u


/**
 * @ingroup XCP_TYPES_H
 *
 *  ProGraMming
 *  0 - Flash programming not available
 *  1 - Flash programming available"
 */
#define XCP_RESOURCE_PGM         0x10u

/**
 * @ingroup XCP_TYPES_H
 *
 *  None of the XCP resource are supported
 */
#define XCP_RESOURCE_NONE        0x00u

/* COMM MODE BASIC parameter
   7 6 5 4 3 2 1 0
   | | | | | | | |
   | | | | | | | +- BYTE_ORDER Motorola(1) or Intel (0)
   | | | | | | +--- ADDRESS_GRANULARITY_0 indicates the size of an element contained at a single addr.
   | | | | | +----- ADDRESS_GRANULARITY_1 BYTE:00, WORD:01, DWORD:10, reserved:11
   | | | | +------- reserved
   | | | +--------- reserved
   | | +----------- reserved
   | +------------- SLAVE_BLOCK_MODE indicates if the block mode is available
   +--------------- OPTIONAL indicates whether additional info is available
*/
/**
 * @ingroup XCP_TYPES_H
 *
 *  BYTE_ORDER indicates the byte order used for transferring multi-byte parameter
 */
#define XCP_BYTE_ORDER_MASK      0x01u

/**
 * @ingroup XCP_TYPES_H
 *
 *  SLAVE_BLOCK_MODE indicates if the block mode is available
 */
#define XCP_SLAVE_BLOCK_MASK     0x40u

/**
 * @ingroup XCP_TYPES_H
 *
 *  OPTIONAL indicates whether additional info is available
 */
#define XCP_OPTIONAL_MASK        0x80u

/* COMM MODE OPTIONAL parameter
   7 6 5 4 3 2 1 0
   | | | | | | | |
   | | | | | | | +- MASTER_BLOCK_MODE indicates whether the master block mode is available
   | | | | | | +--- INTERLEAVED_MODE indicates whether the interleaved mode is available
   | | | | | +----- reserved
   | | | | +------- reserved
   | | | +--------- reserved
   | | +----------- reserved
   | +------------- reserved
   +--------------- reserved
*/
/**
 * @ingroup XCP_TYPES_H
 *
 * The XCP_COMM_MODE_OPTIONAL_MASTER_BLOCK_MODE flag indicates whether the Master Block Mode available.
 */
#define XCP_COMM_MODE_OPTIONAL_MASTER_BLOCK_MODE    0x01u

/**
 * @ingroup XCP_TYPES_H
 *
 * The XCP_COMM_MODE_OPTIONAL_INTERLEAVED_MODE flag indicates whether the Interleaved Mode available.
 */
#define XCP_COMM_MODE_OPTIONAL_INTERLEAVED_MODE     0x02u


/* GET_ID MODE parameter
   7 6 5 4 3 2 1 0
   | | | | | | | |
   | | | | | | | +- TRANSFER_MODE 1: the identification is transferred in the remaining bytes of the response
   | | | | | | |                  0: the slave device sets the Memory Transfer Address(upload request)
   | | | | | | +--- COMPRESSED_ENCRYPTED not supported must be 0
   | | | | | +----- reserved
   | | | | +------- reserved
   | | | +--------- reserved
   | | +----------- reserved
   | +------------- reserved
   +--------------- reserved
*/
/**
 * @ingroup XCP_TYPES_H
 *
 * The XCP_GETID_TRANSFER_MODE0 indicates the slave device sets the Memory Transfer Address(UPLOAD request)
 */

#define XCP_GETID_TRANSFER_MODE0     0x00u
/**
 * @ingroup XCP_TYPES_H
 *
 * The XCP_GETID_TRANSFER_MODE1 indicates the identification is transferred in the remaining bytes of the response
 */
#define XCP_GETID_TRANSFER_MODE1     0x01u


/***************************************************************************************************
* Defines/Macros
***************************************************************************************************/
/* --- Communication status of the XCP ----------------------------------------------- */

/* XCP State Disconnected */
typedef enum{
  XCP_STATE_DISCONNECTED = 0x00u,
  XCP_STATE_CONNECTED    = 0x01u,
  XCP_STATE_RESUME       = 0x02u,
  XCP_STATE_DISABLED     = 0xF0u
}Xcp_State_t;


/* --- Initialisation status of XCP -------------------------------------------------- */

/* XCP Uninitialisation */
#define XCP_UNINIT  0x00u

/* XCP Initialisation */
#define XCP_INIT    0x01u

/* --- DAQ List start stop mode parameter options ------------------------------------ */

/* XCP Undefined DAQ List */
#define XCP_DAQLIST_UNDEF               0xFFFFu

/* XCP Start DAQ list */
#define XCP_DAQLIST_START               0x01u

/* XCP Stop DAQ list */
#define XCP_DAQLIST_STOP                0x00u

/* XCP Select DAQ list */
#define XCP_DAQLIST_SELECT              0x02u

/* XCP Stop All for DAQ list */
#define XCP_DAQLIST_SYNC_STOPALL        0x00u

/* XCP Start Selected DAQ list */
#define XCP_DAQLIST_SYNC_STARTSEL       0x01u

/* XCP Stop Selected DAQ list */
#define XCP_DAQLIST_SYNC_STOPSEL        0x02u

/* XCP Direction for DAQ */
#define XCP_DAQLISTMODE_DIRECTION_DAQ   0x00u

/* XCP Direction for STIM */
#define XCP_DAQLISTMODE_DIRECTION_STIM  0x02u

/* XCP Buffer size for DOWNLOAD_NEXT command */
#define XCP_DOWNLOAD_NEXT_BUFFER_SIZE   255u


/* --- Event Codes ------------------------------------------------------------------- */

/* Slave starting in RESUME mode */
#define XCP_EV_RESUME_MODE          0x00u

/* The DAQ configuration in nonvolatile memory has been cleared */
#define XCP_EV_CLEAR_DAQ            0x01u

/* The DAQ configuration has been stored into non-volatile memory */
#define XCP_EV_STORE_DAQ            0x02u

/* The calibration data has been stored into non-volatile memory */
#define XCP_EV_STORE_CAL            0x03u

/* Slave requesting to restart timeout */
#define XCP_EV_CMD_PENDING          0x05u

/* DAQ processor overload */
#define XCP_EV_DAQ_OVERLOAD         0x06u

/* Session terminated by slave device */
#define XCP_EV_SESSION_TERMINATED   0x07u

/* Transfer of externally triggered timestamp */
#define XCP_EV_TIME_SYNC            0x08u

/* Indication of a STIM timeout */
#define XCP_EV_STIM_TIMEOUT         0x09u

/* Slave entering SLEEP mode */
#define XCP_EV_SLEEP                0x0Au

/* Slave leaving SLEEP mode */
#define XCP_EV_WAKE_UP              0x0Bu

/* User-defined event */
#define XCP_EV_USER                 0xFEu

/* Transport layer specific event */
#define XCP_EV_TRANSPORT            0xFFu

/* --- Checksum types ---------------------------------------------------------------- */

/* No checksum used */
#define XCP_CHECKSUM_TYPE_NO_CHECKSUM   0x00u

/* Add BYTE into a BYTE checksum, ignore overflows */
#define XCP_CHECKSUM_TYPE_ADD_11        0x01u

/*  Add BYTE into a WORD checksum, ignore overflows */
#define XCP_CHECKSUM_TYPE_ADD_12        0x02u

/* Add BYTE into a DWORD checksum, ignore overflows */
#define XCP_CHECKSUM_TYPE_ADD_14        0x03u

/* Add WORD into a WORD checksum, ignore overflows,block size must be modulo 2 */
#define XCP_CHECKSUM_TYPE_ADD_22        0x04u

/* Add WORD into a DWORD checksum, ignore overflows, block size must be modulo 2 */
#define XCP_CHECKSUM_TYPE_ADD_24        0x05u

/* Add DWORD into DWORD, ignore overflows, block size must be modulo 4 */
#define XCP_CHECKSUM_TYPE_ADD_44        0x06u

/* Checksum method calculation for CRC 16 */
#define XCP_CHECKSUM_TYPE_CRC_16        0x07u

/* Checksum method calculation for CRC 16 with CITT */
#define XCP_CHECKSUM_TYPE_CRC_16_CITT   0x08u

/* Checksum method calculation for CRC 32 */
#define XCP_CHECKSUM_TYPE_CRC_32        0x09u

/* User defined algorithm, in externally calculated function */
#define XCP_CHECKSUM_TYPE_USER_DEFINED  0xFFu

/* DAQ Flags */
#define XCP_DAQFLAG_RECEIVED_DAQ_LIST_MODE      0x01u  /**< set, when SetDaqListMode has been received for this DAQ */
#define XCP_DAQFLAG_CONFIG_COMPLETED            0x02u  /**< set, when the DAQ Config has been completed */
#define XCP_DAQFLAG_READ_PROTECTED              0x10u  /**< set, when at least one address in DAQ is read protected */
#define XCP_DAQFLAG_WRITE_PROTECTED             0x20u  /**< set, when at least one address in DAQ is write protected */


/* --- Calibration page related parameters and definitions -------------------------------- */
#define XCP_CAL_PAGE_MODE_ECU   0x01u   /* The given page will be used by the slave device application. */
#define XCP_CAL_PAGE_MODE_XCP   0x02u   /* The slave device XCP driver will access the given page. */
#define XCP_CAL_PAGE_MODE_ALL   0x80u   /* The logical segment number is ignored. The command applies to all segments */

/* --- XCP packet Identifiers - defined by ASAM --------------- */
#define XCP_PACKET_ID_CMD_MIN   0xC0u   /* Command Packet */
#define XCP_PACKET_ID_STIM_MAX  0xBFu   /* Stimulation Packet */
#define XCP_PACKET_ID_DAQ_MAX   0xFBu   /* DAQ Packet */
#define XCP_PACKET_ID_SERV      0xFCu   /* Service Packet */
#define XCP_PACKET_ID_EV        0xFDu   /* Event Packet */
#define XCP_PACKET_ID_ERR       0xFEu   /* Error Packet */
#define XCP_PACKET_ID_RES       0xFFu   /* Response Packet */


/* Xcp_EventChannel_Status */
#define XCP_STATUSBIT_DAQ_STARTED                  0x01u
#define XCP_STATUSBIT_DAQ_ERR_OVERLOAD             0x02u
#define XCP_STATUSBIT_STIM_STARTED                 0x10u
#define XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE   0x20u

/* Xcp_GetState */
#define XCP_STATE_DAQ_HAS_STOPPED          0x01u
#define XCP_STATE_ALL_STIM_DATA_RECEIVED   0x02u

/* Indication of time out Infotype at STIM */
#define XCP_EV_STIM_TIMEOUT_INFOTYPE_EVENTCHANNEL  0u  /* Event channel number */
#define XCP_EV_STIM_TIMEOUT_INFOTYPE_DAQLISTNO     1u  /* Daq list number */

/* Listing of all Frame Types in combined mode */
#define XCP_PACKET_TYPE_NONE                  0x00u                                                             /**< None */
#define XCP_PACKET_TYPE_VARIABLE              0x80u                                                             /**< Frame is variable - allowed types are set additionally */
/* RX-Frames */
#define XCP_PACKET_TYPE_CMD                   0x01u                                                             /**< Command */
#define XCP_PACKET_TYPE_STIM                  0x02u                                                             /**< STIM */
#define XCP_PACKET_TYPE_CMD_STIM              (XCP_PACKET_TYPE_CMD | XCP_PACKET_TYPE_STIM)                      /**< Command, STIM */
#define XCP_PACKET_TYPE_VARIABLE_RX           (XCP_PACKET_TYPE_VARIABLE | XCP_PACKET_TYPE_CMD_STIM)             /**< Variable RX-frame */
/* TX-Frames */
#define XCP_PACKET_TYPE_RES_ERR               0x04u                                                             /**< Response, Error */
#define XCP_PACKET_TYPE_EV_SERV               0x08u                                                             /**< Event, Service */
#define XCP_PACKET_TYPE_DAQ                   0x10u                                                             /**< DAQ */
#define XCP_PACKET_TYPE_RES_ERR_EV_SERV       (XCP_PACKET_TYPE_RES_ERR | XCP_PACKET_TYPE_EV_SERV)               /**< Response, Error, Event, Service */
#define XCP_PACKET_TYPE_RES_ERR_DAQ           (XCP_PACKET_TYPE_RES_ERR | XCP_PACKET_TYPE_DAQ)                   /**< Response, Error, DAQ */
#define XCP_PACKET_TYPE_EV_SERV_DAQ           (XCP_PACKET_TYPE_EV_SERV | XCP_PACKET_TYPE_DAQ)                   /**< Event, Service, DAQ */
#define XCP_PACKET_TYPE_RES_ERR_EV_SERV_DAQ   (XCP_PACKET_TYPE_RES_ERR_EV_SERV | XCP_PACKET_TYPE_DAQ)           /**< Response, Error, Event, Service, DAQ */
#define XCP_PACKET_TYPE_VARIABLE_TX           (XCP_PACKET_TYPE_VARIABLE | XCP_PACKET_TYPE_RES_ERR_EV_SERV_DAQ)  /**< Variable TX-frame */

/* --- Unused / reserved values ------------------------------------------------------ */

/* Id of empty / not used Event Channel */
#define XCP_EVENT_CHANNEL_NOT_USED 0xFFFFu

/* Default XcpPduId of not recognized data packet */
#define XCP_PDU_ID_UNKNOWN         0xFFu

#define XCP_INVALID_PROTLAYER_ID   0xFFu


#define XCP_PRODUCT_LINE_OTHER      0u         /* Macro supports product line OTHER */
#define XCP_PRODUCT_LINE_CSMOSAR    1u         /* Macro supports product line CSMOSAR */
#define XCP_PRODUCT_LINE_MDG1       2u         /* Macro supports product line MDG1 */


/***************************************************************************************************
* Type definitions
***************************************************************************************************/
typedef struct
{
  uint8 Dummy_u8;
}Xcp_ConfigType;

typedef uint8 Xcp_PacketType_t;         /**< Transmit Frame Type */

/* Address pointers */
typedef const uint8* Xcp_AdrPtrConst;   /**< Address-Pointer to data of an unknown type. Shall be used in XCP if addresses are used */
typedef uint8* Xcp_AdrPtr;              /**< Const address-pointer to data of an unknown type. Shall be used in XCP if addresses for const data are used */
typedef uint8 Xcp_PduIdType;            /**< Xcp_PduIdType is used for internal PduIds, it is always uint8 */

/** Error codes */
typedef enum
{
  XCP_ERR_CMD_SYNCH                     = 0x00u,  /**< Command processor synchronization */
  XCP_ERR_CMD_BUSY                      = 0x10u,  /**< Command was not executed */
  XCP_ERR_DAQ_ACTIVE                    = 0x11u,  /**< Command rejected because DAQ is running */
  XCP_ERR_PGM_ACTIVE                    = 0x12u,  /**< Command rejected because PGM is running */
  XCP_ERR_CMD_UNKNOWN                   = 0x20u,  /**< Unknown command or not implemented optional command */
  XCP_ERR_CMD_SYNTAX                    = 0x21u,  /**< Command syntax invalid */
  XCP_ERR_OUT_OF_RANGE                  = 0x22u,  /**< Command syntax valid but command parameter(s) out of range */
  XCP_ERR_WRITE_PROTECTED               = 0x23u,  /**< The memory location is write protected */
  XCP_ERR_ACCESS_DENIED                 = 0x24u,  /**< The memory location is not accessible */
  XCP_ERR_ACCESS_LOCKED                 = 0x25u,  /**< Access denied, Seed & Key is required */
  XCP_ERR_PAGE_NOT_VALID                = 0x26u,  /**< Selected page not available */
  XCP_ERR_MODE_NOT_VALID                = 0x27u,  /**< Selected page mode not available */
  XCP_ERR_SEGMENT_NOT_VALID             = 0x28u,  /**< Selected segment not valid */
  XCP_ERR_SEQUENCE                      = 0x29u,  /**< Sequence error */
  XCP_ERR_DAQ_CONFIG                    = 0x2Au,  /**< DAQ configuration not valid */
  XCP_ERR_MEMORY_OVERFLOW               = 0x30u,  /**< Memory overflow error */
  XCP_ERR_GENERIC                       = 0x31u,  /**< Generic error */
  XCP_ERR_VERIFY                        = 0x32u,  /**< The slave internal program verify routine detects an error */
  XCP_ERR_RES_TEMP_NOT_ACCESS           = 0x33u,  /**< Access to the requested resource is temporary not possible */
  /* Following Error Codes are additional to ASAM and not sent to XCP master */
  XCP_NO_ACCESS_HIDE                    = 0xFDu,  /**< Internal usage - ACCESS_DENIED, but hidden to XCP master by sending zero or random values */
  XCP_NO_RESPONSE                       = 0xFEu,  /**< Internal usage - All OK, but don't send any response */
  XCP_NO_ERROR                          = 0xFFu   /**< Internal usage - All OK, send positive response */
}Xcp_ErrorCode;

/* Dynamic DAQ command sequence */
typedef enum
{
  XCP_DAQ_STATE_NO_DAQ = 0u,
  XCP_DAQ_STATE_FREE_DAQ,
  XCP_DAQ_STATE_ALLOC_DAQ,
  XCP_DAQ_STATE_ALLOC_ODT,
  XCP_DAQ_STATE_ALLOC_ODT_ENTRY,
  XCP_DAQ_STATE_WRITE_DAQ,
  XCP_DAQ_STATE_PREPARE_START,
  XCP_DAQ_STATE_SHIFTING,
  XCP_DAQ_STATE_START_STOP
}Xcp_DaqState_t;

/* XCP_DAQ_OVERLOAD_INDICATION */
typedef enum
{
  XCP_DAQ_NO_OVERLOAD_INDICATION = 0u,
  XCP_DAQ_OVERLOAD_INDICATION_PID,
  XCP_DAQ_OVERLOAD_INDICATION_EVENT
}Xcp_Overload_t;

#define XCP_OVERLOAD_INDICATION_PID_BIT    0x80u

/* XCP_IDENTIFICATION_FIELD_TYPE */
typedef enum
{
  XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE = 1u,
  XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_BYTE = 2u,
  XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_WORD = 3u,
  XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_WORD_ALIGNED = 4u
}Xcp_IdField_t;

/* XCP_TIMESTAMP_TYPE */
typedef enum
{
  XCP_TIMESTAMP_TYPE_NO_TIME_STAMP = 0u,
  XCP_TIMESTAMP_TYPE_ONE_BYTE = 1u,
  XCP_TIMESTAMP_TYPE_TWO_BYTE = 2u,
  XCP_TIMESTAMP_TYPE_FOUR_BYTE = 4u
}Xcp_Timestamp_t;

typedef struct
{
  uint8  status_u8;
  uint8  numOfReceivedStimdata_u8;
  uint16 reserved_u16;
}Xcp_EventChannelStatus_t;

typedef struct
{
  Xcp_State_t XcpState_en;
  uint8       DaqState_u8;
  uint8       StimState_u8;
  uint8       reserved_u8;
}Xcp_GetState_t;

typedef struct
{
  uint8  Buffer_au8[8];
  uint32 Length_u32;
}Xcp_Cto8_t;

/** DET service IDs */
typedef enum
{
  /* Autosar */
  XCP_INITIALIZE_SID                    = 0x00u,  /**< Service Id for Xcp_Init */
  XCP_GET_VERSION_INFO_SID              = 0x01u,  /**< Service Id for Xcp_GetVersionInfo */
  XCP_TX_CONFIRMATION_SID               = 0x02u,  /**< Service Id for Xcp_<module>TxConfirmation */
  XCP_RX_INDICATION_SID                 = 0x03u,  /**< Service Id for Xcp_<module>RxIndication */
  XCP_MAINFUNCTION_SID                  = 0x04u,  /**< Service Id for Xcp_MainFunction */
  XCP_SET_TRANSMISSION_MODE_SID         = 0x05u,  /**< Service Id for Xcp_SetTransmissionMode */
  XCP_TRIGGER_TRANSMIT_SID              = 0x41u,  /**< Service Id for Xcp_<module>TriggerTransmit */
  /* RB */
  XCP_RECEIVE_SID                       = 0x50u,  /**< Service Id for Xcp_Receive */
  XCP_TRANSMIT_SID                      = 0x51u,  /**< Service Id for Xcp_<module>Transmit */
  XCP_CMD_SID                           = 0x52u,  /**< Service Id for Xcp_Cmd Functions */
  XCP_CONNECT_SID                       = 0x53u,  /**< Service Id for Xcp_<module>Connect */
  XCP_DISCONNECT_SID                    = 0x54u,  /**< Service Id for Xcp_<module>Disconnect */
  XCP_TRANSPORT_LAYER_CMD_SID           = 0x55u,  /**< Service Id for Xcp_<module>TransportLayerCmd */
  XCP_STIM_SID                          = 0x56u,  /**< Service Id for Xcp_Stim */
  XCP_DAQRAM_SID                        = 0x57u,  /**< Service Id for Xcp_DaqRam */
  XCP_PRODUCTLINE_SID                   = 0x60u   /**< Service Id for Product Line specific functions */
}Xcp_DetServiceId_t;

/** DET error IDs */
typedef enum
{
  /* Autosar */
  XCP_E_INV_POINTER                     = 0x01u,
  XCP_E_NOT_INITIALIZED                 = 0x02u,
  XCP_E_INVALID_PDUID                   = 0x03u,
  XCP_E_INIT_FAILED                     = 0x04u,
  XCP_E_NULL_POINTER                    = 0x12u,
  /* RB: Init error */
  XCP_E_DAQ_SIZE_MISMATCH               = 0x30u,
  XCP_E_ODT_SIZE_MISMATCH               = 0x31u,
  XCP_E_ODTENTRY_SIZE_MISMATCH          = 0x32u,
  /* RB: ID checks */
  XCP_E_INVALID_TRANSPORT_LAYER_ID      = 0x40u,
  XCP_E_INVALID_PROTOCOL_LAYER_ID       = 0x41u,
  /* RB: Connection checks */
  XCP_E_ALREADY_CONNECTED               = 0x50u,
  XCP_E_DISCONNECT_FAILED               = 0x51u,
  XCP_E_RESOURCE_DISABLED               = 0x52u,
  XCP_E_CONNECT_FAILED                  = 0x53u,
  /* RB: Packet checks */
  XCP_E_DATA_PACKET_EMPTY               = 0x60u,
  XCP_E_DATA_PACKET_TOO_LONG            = 0x61u,
  XCP_E_DATA_PACKET_NOK                 = 0x62u,
  /* RB: DAQ checks*/
  /* XCP_E_DAQ_PLACEHOLDER              = 0x70u, */
  /* RB: STIM checks */
  XCP_E_RX_STIM_DISABLED                = 0x80u,
  XCP_E_STIM_PACKET_NOK                 = 0x81u,
  XCP_E_NO_BUF_AVAIL                    = 0x82u,
  /* RB: DAQRAM checks */
  XCP_E_DAQRAM_SHIFTING                 = 0x90u,
  XCP_E_DAQRAM_INCONSISTENCY            = 0x91u,
  XCP_E_DAQRAM_ALLOCATION               = 0x92u,
  /* RB: General checks */
  XCP_E_UNEXPECTED_FUNCTION_CALL        = 0xA0u,
  /* RB: Product Line specific checks */
  XCP_E_ECUSECU_NOK                     = 0xB0u
}Xcp_DetErrorId_t;


/***************************************************************************************************
* Variables
***************************************************************************************************/


/***************************************************************************************************
* Function prototypes
***************************************************************************************************/


#endif   /* #ifndef _XCP_TYPES_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     29.07.2015 BSH4KOR
*   CSCRM00785144	[XCP] XCPonFlexRay improvements
*   CSCRM00845976	[ComStd][FleXcp] Coding Guideline cleanup
*   CSCRM00882544	[XCP] Interface to HSM - Pending state not considered properly
*   CSCRM00883951	[XCP] Command: USER_CMD
*   CSCRM00894500	[XCP] compiler warnings shall be fixed
*   CSCRM00909142	[XCP] MISRA warnings shall be fixed
*   CSCRM00909836	[ComPtc-Xcp] Support of TCP for XCPonEth
*   CSCRM00909837	[ComPtc-Xcp] Support of TCP for XCPonEth - review task
*   CSCRM00935701	[ComStd][Xcp]BASDKey updates in ComStd Modules
*   CSCRM00944566	[ComPtc-Xcp] CalWup doesn't work with CAN direct HW driver - 
*   AR40.18.0.0
*   CSCRM00785145	[XCP] XCPonFlexRay improvements - review + test
*   CSCRM00882622	[XCP] Release notes must contain visible changes for 
*   integrator
*   CSCRM00883961	[XCP] Review, Test, Process: Remove "open" markers in code
*   CSCRM00902504	[XCP] Release artifacts - EA
*   CSCRM00902506	[XCP] Release Artifacts - RTMG ITMG and DOORS Updates
*   CSCRM00902509	[XCP] Release Artifacts - RTRT
*   CSCRM00934305	[CUBAS] [ComStd, AR4.0] [Xcp] activities to make a full 
*   incremental build behaviour possible with BCT processing
*   CSCRM00949599	[XCP] Remove "open" markers in code
*   CSCRM00957121	[XCP] MISRA-2012
*   CSCRM00958968	[XCP] Process: MISRA-2012, HIS, Compiler-Warnings removal
*   CSCRM00960605	[XCP] Code: Improve error message for oAW throwError
*   CSCRM00960606	[XCP] Process: Improve error message for oAW throwError
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874878;CSCRM00847320;CSCRM00798071;CSCRM00845865;CSCRM00792375;CSCRM0
*   0868191;CSCRM00836960;CSCRM00847319
* 
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00642435;CSCRM00656399;CSCRM00774556;CSCRM00787368;CSCRM00790704;CSCRM0
*   0791627;CSCRM00791628;CSCRM00792217;CSCRM00792218;CSCRM00792220;CSCRM0079222
*   1;CSCRM00792315;CSCRM00792316;CSCRM00792325;CSCRM00;92326;CSCRM00792327;CSCR
*   M00792381;CSCRM00792541;CSCRM00792542;CSCRM00792586;CSCRM00796541;CSCRM00796
*   542;CSCRM00798129;CSCRM00811572;CSCRM00826907;CSCRM00828094;CSCRM00774569;CS
*   CRM00797886;CSCRM00813329;CSCRM00835835
* 
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00795427	[XCP] Re-checkin of Xcp_BswDoc.arxml without history
*   CSCRM00789004	[ComStd][Xcp] Porting of all the changes from AR40.16.0.1 to 
*   AR40.16.2.0
*   CSCRM00784171	[XCP] XCP 1.3 preparation
*   CSCRM00786167	[ComPtc-Xcp][DGS][XCP1.3] BUILD_CHECKSUM
*   CSCRM00785141	[XCP] Non functional changes to fulfill HIS metrics
*   CSCRM00782769	[XCP] New API Xcp_GetConnectedTransportLayerId()
*   CSCRM00781565	[XCP] Offset based DAQ configuration
*   CSCRM00785142	[XCP] Non functional changes to fulfill HIS metrics - review +
*    test
*   CSCRM00775078	[XCP] Xcp shall validate and generate with empty XcpA2LFile 
*   configuration
* 
* AR40.16.1.0; 0     30.01.2015 BSH4KOR
*   CSCRM00666518	[XCP] Review findings shall be fixed
*   CSCRM00771787	[XCP] Change global variable suffixes
*   CSCRM00776838	[XCP] Change global variable suffixes - Testing
*   CSCRM00778319	[XCP][DGS] DAQ config change from pointer based to offset 
*   based
* 
* AR40.16.0.0; 0     08.01.2015 KHS4KOR
*   CSCRM00756497	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx - review 
*   and test task
*   CSCRM00760035	[XCP] Rework DAQ Commands review and test task
*   CSCRM00758175	[XCP] Length check before use of Xcp_MemCopy - review and test
*   CSCRM00763297	[XCP] Command: GET_DAQ_LIST_MODE review and test task
*   CSCRM00710151	[ComPtc-Xcp][DGS]Review: Use of "Complex Driver" for 
*   Can-Transmit used in XCP
*   CSCRM00730655	[XCP] review, test, testplan - Rework aspect files for CAN and
*    SoAd
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765020	[XCP] Change Ethernet Transmit approach like in FlexRay - 
*   review and test task
*   CSCRM00754088	[XCP] AEEE support for XcpTimestampUnit and 
*   Xcp_Cfg_Bswmd.arxml
*   CSCRM00758483	[XCP] XCPonCAN: TxPdu shall support RES_ERR_EV_SERV_DAQ
*   CSCRM00754086	[ComPtc-Xcp][DGS] XCP WriteProtection setting validation in 
*   BCT run
*   CSCRM00765489	[XCP] test and review: Check SetMTA is sent before MTA is used
*   CSCRM00691169	[XCP] Activation of INPUT_VALIDATION1 in the AR4.0 COMP 
*   specific BAMF
*   CSCRM00756496	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx
*   CSCRM00754497	[XCP] Length check before use of Xcp_MemCopy
*   CSCRM00757284	[XCP] Rework aspect file SoAd_Xcp_Aspects.ext
*   CSCRM00760033	[XCP] Rework DAQ Commands task
*   CSCRM00765019	[XCP] Change Ethernet Transmit approach like in FlexRay
*   CSCRM00762644	[ComPtc-Xcp][DGS] Disable STIM and CAL
*   CSCRM00709751	[ComPtc-Xcp][DGS] Use of "Complex Driver" for Can-Transmit 
*   used in XCP
*   CSCRM00736157	[ComPtc-Xcp][DGS] Dynamical Memory Management ED/PD
*   CSCRM00765488	[XCP] Check SetMTA is sent before MTA is used
*   CSCRM00739188	[XCP] A2L file support for extended CAN-ID
*   CSCRM00723536	[ComPtc-Xcp][DGS] Master-Slave for XCP1.2
* 
* AR40.15.2.0; 0     01.12.2014 BSH4KOR
*   CSCRM00660595	[XCP] Command: WRITE_DAQ and WRITE_DAQ_MULTIPLE
*   CSCRM00741591	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
*    - test task
*   CSCRM00719480	[XCP] test, testplan, review Command: WRITE_DAQ and 
*   WRITE_DAQ_MULTIPLE
*   CSCRM00739650	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands
*   CSCRM00748177	[XCP] Doxygen shall be done for Xcp
*   CSCRM00747404	[XCP] XCPonFlexRay: necessary bugfixes
*   CSCRM00742177	[XCP] Bugfix Bits in Connect Command
*   CSCRM00751990	[XCP] test & review APIs Xcp_Sendxxx shall be called with 
*   pointer to global variable
*   CSCRM00737687	[XCP] XCPonFlexRay: Add validation checks
*   CSCRM00742178	[XCP] review and test: Bugfix Bits in Connect Command
*   CSCRM00740432	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP
*   CSCRM00745959	[ComPtc-Xcp][DGS] Rework BCT interface SvBB and XCP - Review, 
*   Test
*   CSCRM00751968	[XCP] APIs Xcp_Sendxxx shall be called with pointer to global 
*   variable
*   CSCRM00739653	[XCP] Rework SET_DAQ_PTR and SET_DAQ_LIST_MODE commands - test
*    task
*   CSCRM00743983	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h
*   CSCRM00743871	[XCP] DAQ commands: commands sequence updated
*   CSCRM00745558	[XCP] Command types shall not use enum
*   CSCRM00740304	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*    - test  task
*   CSCRM00743872	[XCP] DAQ commands: commands sequence updated - test task
*   CSCRM00740302	[XCP] Rework START_STOP_DAQ_LIST and START_STOP_SYNCH commands
*   CSCRM00743986	[XCP] Move callout functions from Xcp.h to Xcp_Cbk.h - Review 
*   + Test
*   CSCRM00741587	[XCP] CmdUnlock sends only XCP_ERR_SEQUENCE, when error occurs
* 
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00729716	[XCP] XCPonFlexRay - Frame concatenation
*   CSCRM00732881	[XCP] XCPonFlexRay - Basic Hardware Testing for updated code
*   CSCRM00737294	XCPonFlexRay - TL commands
*   CSCRM00733591	[XCP] Commands ALLOC_ODT and ALLOC_ODT_ENTRY reworked
*   CSCRM00733593	[XCP] Commands: ALLOC_ODT and ALLOC_ODT_ENTRY rework - review 
*   and test task
*   CSCRM00730030	[ComPtc-Xcp][DGS] ReadProtection in BuildChecksum command
*   CSCRM00718388	[XCP] testplan, test and review: DET check for else paths
*   CSCRM00718387	[XCP] DET check for else paths
*   CSCRM00729564	[XCP]test, review: stim shall store data, if daq is not 
*   running
*   CSCRM00729563	[XCP] stim shall store data, if daq is not running
*   CSCRM00729672	[XCP] Rework FREE_DAQ and ALLOC_DAQ commands
*   CSCRM00729674	[XCP] Rework FREE_DAQ and ALLOC_DAQ commands - review and test
*    task
*   CSCRM00735050	[XCP] Bugfix Alignment of DAQ Buffers
*   CSCRM00735051	[XCP] Review Bugfix Alignment of DAQ Buffers
* 
* AR40.15.0.0; 0     16.10.2014 BSH4KOR
*   CSCRM00713318	[XCP] [DGS] Change used MemMap sections
*   CSCRM00715507	[XCP] Add check for PduLength >= 1 in Xcp_CanIfRxIndication
*   CSCRM00719478	[XCP] test, review, testplan Add check for PduLength >= 1 in 
*   Xcp_CanIfRxIndication
*   CSCRM00712309	[XCP] Command: CONNECT: Change error response of unsupported 
*   modes
*   CSCRM00711959	[XCP] Provide MemMap section for XcpAppl_ functions
*   CSCRM00729524	[XCP] Release notes must contain visible changes for 
*   integrator
*   CSCRM00716844	[XCP] Rework BAMF file
*   CSCRM00715081	[XCP] Split XcpTransportLayerType - review, testplan, test
*   CSCRM00714549	[XCP] Split XcpTransportLayerType from ETHERNET to 
*   ETHERNET_TCP and ETHERNET_UDP
*   CSCRM00721313	[XCP] test and review: Stim shall work with timestamp
*   CSCRM00721305	[XCP] Stim shall work with timestamp
*   CSCRM00719685	[XCP] Testplans and tests for August and July 2014 baselines
*   CSCRM00713740	[XCP] XCPonEth - Remove XcpOnEthernet_Cbk.h file after 
*   SoAd_PBcfg_c.xpt update
*   CSCRM00717248	[XCP] XCPonEth - Review task for remove of XcpOnEthernet_Cbk.h
*    file
*   CSCRM00699191	[XCP] XCPonFlexRay - First test on hardware
*   CSCRM00656398	[XCP] XCPonFlexRay - Basic Feature for BMW 35up project.
*   CSCRM00679846	[XCP] XcpOnFlexRay - configuration generation
*   CSCRM00717107	[XCP] XCPonFlexRay - Test XcpOnFr for DAQ
*   CSCRM00717111	[XCP] XCPonFlexRay - SIM environment shall support 
*   XcpOnFlexRay
*   CSCRM00682163	[XCP] XCPonFlexRay - A2L file generation
*   CSCRM00723045	[XCP][DGS] Timestamp shall be fixed
*   CSCRM00708673	[CUBAS] XCP:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
*   CSCRM00708667	[ComStd] XCP: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:Xcp_Types$
**********************************************************************************************************************
</BASDKey>*/
