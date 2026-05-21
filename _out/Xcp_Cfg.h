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

/*<VersionHead>
****************************************************************************************************
* This Configuration File is generated using versions (automatically filled in) as listed below.
*
* $Generator__: Xcp / AR40.18.0.0                 Module Package Version
* $Editor_____: ECU.WorX_2015.1.1             Tool Version
****************************************************************************************************
</VersionHead>*/

#ifndef  _XCP_CFG_H
#define  _XCP_CFG_H

/***************************************************************************************************
* Includes
***************************************************************************************************/


/***************************************************************************************************
* Defines/Macros
***************************************************************************************************/
/* Number of protocol layer instances */
#define  XCP_PL_IDS  1u

/* Number of transport layers  */
#define  XCP_TL_IDS  2u

/* Maximum number of bytes for data and command transmissions */
#define XCP_MAX_CTO  8u

#define XCP_ASAM_MAJOR_VERSION          1u
#define XCP_ASAM_MINOR_VERSION          2u

/* Constants from Xcp_CodeFileConstants.ext and Xcp_Utils.ext - do not change here */
#define XCP_DAQ_SIZE 28u
#define XCP_ODT_SIZE 6u
#define XCP_ODT_ENTRY_SIZE 5u
#define XCP_ODT_DAQ_BUFFER_ELEMENT_SIZE   2.0f
#define XCP_ODT_STIM_BUFFER_ELEMENT_SIZE  0u

/* Resource parameter */
#define XCP_CALIBRATION_CAL                     STD_ON              /* Calibration (CAL) Resource */
#define XCP_PAGE_SWITCHING_PAG                  STD_ON              /* Paging (PAG) Resource */
#define XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ    STD_ON              /* Synchronous Data Acquisition (DAQ) Resource */
#define XCP_SYNCHRONOUS_DATA_STIMULATION_STIM   STD_OFF             /* Synchronous Data Stimulation (STIM) Resource */
#define XCP_FLASH_PROGRAMMING                   STD_OFF             /* Flash Programming (PGM) Resource */
/* Complete Resource parameter depending on configuration */
#define XCP_RESOURCE_ENABLED                   (XCP_RESOURCE_NONE \
                                              | XCP_RESOURCE_CALPAG \
                                              | XCP_RESOURCE_DAQ \
                                              | XCP_RESOURCE_NONE)


#define XCP_MAX_DAQ                 0xFFFFu
#define XCP_MAX_ODT                 0xFFFFu
#define XCP_MAX_ODTENTRY            0xFFFFu

#define XCP_EDRAM_CONFIGURED        STD_ON
#define XCP_MAX_DAQRAMSECTIONS      2u

/* Maximum number of bytes for block transfer */
#define XCP_BLOCK_TRANSFER_MAX_BS  43u
/* minimum separation time */
#define XCP_BLOCK_TRANSFER_MIN_ST  0u

/* Checksum calculation type */
#define XCP_CHECKSUM_TYPE  XCP_CHECKSUM_TYPE_USER_DEFINED
/* Maximum block size for Checksum */
#define XCP_CHECKSUM_MAX_BLOCK_SIZE 0xFFFFFFFFu
/* Checksum Mta BlockSize Alignment */
#define XCP_MTA_BLOCK_SIZE_ALIGN 1u

/**************************************************************************/
/* Description : Enables or disables the RESUME MODE                      */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_RESUME_MODE                     STD_OFF

/**************************************************************************/
/* Description :  Enables/disables the existence of the                   */
/* XCP_GetVersionInfo() API service                                       */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_VERSION_INFO_API                STD_OFF

/**************************************************************************/
/* Description :  Enables or disables the development error detection &   */
/*                notification mechanism                                  */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_DEV_ERROR_DETECT          STD_OFF

/**************************************************************************/
/* Description : Enabling of XCPonCAN functionality                       */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_ON_CAN_ENABLED                  STD_ON

/**************************************************************************/
/* Description :  Enables or disables the CAN complex device driver for   */
/*                CAN Direct Transmit                                     */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_CAN_DIRECT_TRANSMIT             STD_OFF

/**************************************************************************/
/* Description : Enabling of XCPonEthernet functionality                  */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_ON_ETHERNET_ENABLED             STD_OFF

/**************************************************************************/
/* Description : Enabling of XCPonFlexRay functionality                   */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_ON_FLEXRAY_ENABLED              STD_OFF

/**************************************************************************/
/* Description : Enable/Disables Seed and key                             */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_SEED_AND_KEY                    STD_OFF

/**************************************************************************/
/* Description : Enables or disables buffering in Transport Layer         */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_TL_TRANSMIT_BUFFER        STD_OFF

/**************************************************************************/
/* Description : Enable/Disables call of user function                    */
/*               XcpAppl_CmdReceived()                                    */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_CMD_RECEIVED_NOTIFICATION   STD_ON

/**************************************************************************/
/* Description : Enable/Disables call of user function                    */
/*               XcpAppl_ConnectTransportLayer()                          */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_CONNECT_TRANSPORT_LAYER_CALLOUT   STD_OFF

/**************************************************************************/
/* Description : Enables/Disables the ASAM XCP feature SLAVE_BLOCK_MODE   */
/*               (block transfer from slave to master)                    */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_BLOCK_TRANSFER_UPLOAD   STD_ON

/**************************************************************************/
/* Description : Enables/Disables the ASAM XCP feature MASTER_BLOCK_MODE  */
/*               (block transfer from master to slave)                    */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_BLOCK_TRANSFER_DOWNLOAD   STD_ON

/**************************************************************************/
/* Description : Enables/Disables the protection for reading memory.      */
/* User function XcpAppl_MemoryReadProtection() is called if enabled.     */
/* Range       : STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_MEMORY_READ_PROTECTION    STD_ON

/**************************************************************************/
/* Description : Enables/Disables the protection for writing memory.      */
/* User function XcpAppl_MemoryWriteProtection() is called if enabled.    */
/* Range       : STD_ON/STD_OFF                                           */
/**************************************************************************/
#define XCP_MEMORY_WRITE_PROTECTION   STD_ON

/**************************************************************************/
/* Description : Enables/Disables call of user functions                  */
/*               XcpAppl_MemRead() and XcpAppl_MemWrite().                */
/* Range       : STD_ON/STD_OFF                                           */
/**************************************************************************/
#define XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL   STD_ON

/**************************************************************************/
/* Description : Enables/Disables shifting of dynamic DAQ                 */
/*               memory                                                   */
/* Range       : STD_ON/STD_OFF                                           */
/**************************************************************************/
#define XCP_DAQRAM_SHIFTING STD_OFF

/**************************************************************************/
/* Description : Macro to replace XCP_MAX_CTO_PGM with XCP_MAX_CTO        */
/**************************************************************************/
#define XCP_MAX_CTO_PGM   XCP_MAX_CTO

/**************************************************************************/
/* Description : Enables the product line specific API .                  */
/**************************************************************************/
#define XCP_PRODUCT_LINE    XCP_PRODUCT_LINE_MDG1

/**************************************************************************/
/* Description :  Enables or disables the support for overload            */
/*                indication type PID                                     */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_DAQ_OVERLOAD_INDICATION_PID_ENABLED     STD_OFF

/**************************************************************************/
/* Description :  Enables or disables the support for timestamps          */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_TIMESTAMP                               STD_OFF

/**************************************************************************/
/* Description :  Enables or disables command GetCommModeInfo to get      */
/*                supported communication information                     */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_COMMAND_GET_COMM_MODE_INFO     STD_OFF

/**************************************************************************/
/* Description : Enables/Disables command GET_ID to get the Identification*/
/*               from slave                                               */
/* User function XcpAppl_GetIdSlave() is called if enabled                */
/* Range       : STD_ON/STD_OFF                                           */
/**************************************************************************/
#define XCP_GET_ID_SLAVE     STD_OFF

/**************************************************************************/
/* Description : Enables/Disables command MODIFY_BITS which allows to     */
/*               modify bits in an atomic way.                          */
/* Range       : STD_ON/STD_OFF                                           */
/**************************************************************************/
#define XCP_COMMAND_MODIFY_BITS     STD_OFF

/**************************************************************************/
/* Description :  Enables or disables command GetPagProcessorInfo         */
/*                GetPageInfo, GetSegmentInfo                             */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_COMMANDS_GET_PAG_INFO     STD_OFF

/**************************************************************************/
/* Description :  Enables or disables User Defined Command USER_CMD       */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_COMMAND_USER_CMD     STD_OFF

/**************************************************************************/
/* Description :  Enables or disables support of other ID Field Types     */
/*                than XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE             */
/* Range       :  STD_ON/STD_OFF                                          */
/**************************************************************************/
#define XCP_IDFIELD_OTHER_THAN_ABSOLUTE  STD_OFF

/**************************************************************************/
/* Description : Enables or disables Event Stim Timeout                   */
/* Range       : STD_ON/STD_OFF                                           */
/**************************************************************************/
#define XCP_EV_STIM_TIMEOUT_ENABLED      STD_OFF

/**************************************************************************/
/* Description : Enables or disables Debug Overload Event:                */
/*               DAQ List Number inside event message, not ASAM compliant */
/* Range       : STD_ON/STD_OFF                                           */
/**************************************************************************/
#define XCP_DAQ_OVERLOAD_DEBUG_EVENT     STD_OFF


/**************************************************************************/
/*******       Event Channel number definition          *******************/
/**************************************************************************/
#define XCP_EVENT_CHANNEL_NUMBER_SEG_SYNC            0u
#define XCP_EVENT_CHANNEL_NUMBER_10_MS            1u
#define XCP_EVENT_CHANNEL_NUMBER_100_MS            2u

/**************************************************************************/
/*******       Transport Layer Number definition        *******************/
/**************************************************************************/
#define XCP_TRANSPORT_LAYER_ID_XCPTRANSPORTLAYER_APPL            0u
#define XCP_TRANSPORT_LAYER_ID_XCPTRANSPORTLAYER_PT            1u

/***************************************************************************************************
* Type definitions
***************************************************************************************************/
/* const Protocol layer's configuration structure for different transport layers */
typedef struct
{
  Std_ReturnType  (*TLTransmit_pfct)          (const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId, Xcp_PduIdType XcpTxPduId);
  void            (*TLInit_pfct)              (uint8 XcpTransportLayerId, uint8 XcpInitStatus);
  void            (*TLConnect_pfct)           (uint8 XcpTransportLayerId);
  Std_ReturnType  (*TLDisconnect_pfct)        (uint8 XcpTransportLayerId);
  void            (*TLTransportLayerCmd_pfct) (const PduInfoType* XcpCmdPacketPtr, PduInfoType* XcpResPacketPtr, uint8 XcpTransportLayerId);
  Xcp_PduIdType   (*TLGetTxPduId_pfct)        (uint8 XcpPacketId, uint16 XcpEventChannelNumber, uint8 XcpTransportLayerId);
  uint8  MaxCto_u8;
  uint16 MaxDto_u16;
  Xcp_Timestamp_t TimestampType_en;
  Xcp_IdField_t   IdFieldType_en;
  Xcp_Overload_t  OverloadType_en;
  uint32 PdRam_u32;
  uint32 EdRam_u32;
}Xcp_PL_TL_Cfg_t;


/* DaqRam typedefs */
typedef enum
{
  XCP_RAMSECTION_INVALID = 0,
  XCP_RAMSECTION_PD = 1,
  XCP_RAMSECTION_ED = 2
}Xcp_RamSectionType_t;

typedef struct
{
  uint8*  DaqRamPtr_pu8;
  uint32  DaqRamTotalSize_u32;
  Xcp_RamSectionType_t RamSectionType_en;
}Xcp_DaqRamSection_Cfg_t;

/* Protocol layer's ram structure for different transport layers */
typedef struct{
  uint32  DaqRamFreeSize_u32;
  boolean PLConnected_ab[XCP_PL_IDS];
}Xcp_DaqRamSections_t;


/*** Const configuration for protocol layer **************************************************************/
typedef struct
{
  Xcp_PL_TL_Cfg_t         TlCfg[XCP_TL_IDS];                                  /* Transport layer config */
  Xcp_DaqRamSection_Cfg_t DaqRamCfg[XCP_MAX_DAQRAMSECTIONS];                      /* DaqRam config */
}Xcp_PlCfgConst_t;

/***************************************************************************************************
* Variables
***************************************************************************************************/
#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"

extern const Xcp_PlCfgConst_t Xcp_PlCfgConst;

extern const Xcp_ConfigType Xcp_Config;

#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Function prototypes
***************************************************************************************************/
#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

extern void Xcp_EventChannel_seg_sync(void);
extern void Xcp_EventChannel_10_ms(void);
extern void Xcp_EventChannel_100_ms(void);


#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"


#endif   /* #ifndef _XCP_CFG_H */

