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
* $Name______:Xcp_Commands$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _XCP_COMMANDS_H
#define _XCP_COMMANDS_H

/***************************************************************************************************
* Command function definition
***************************************************************************************************/
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"
extern void Xcp_CmdConnect          (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdDisconnect       (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetStatus        (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdSynch            (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetCommModeInfo  (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetId            (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetSeed          (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdUnlock           (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdSetMta           (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdUpload           (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdShortUpload      (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdBuildChecksum    (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdTransportLayerCmd(const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdUserCmd          (const PduInfoType* XcpPacket, uint8 protLayerId);
#if(XCP_CALIBRATION_CAL == STD_ON)
extern void Xcp_CmdDownload         (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdDownloadNext     (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdDownloadMax      (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdShortDownload    (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdModifyBits       (const PduInfoType* XcpPacket, uint8 protLayerId);
#endif
#if((XCP_CALIBRATION_CAL == STD_ON) && (XCP_PAGE_SWITCHING_PAG == STD_ON))
extern void Xcp_CmdSetCalPage       (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetCalPage       (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdCopyCalPage      (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetPagProcessorInfo(const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetSegmentInfo   (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetPageInfo      (const PduInfoType* XcpPacket, uint8 protLayerId);
#endif
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
extern void Xcp_CmdSetDaqPtr        (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdWriteDaq         (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdWriteDaqMultiple (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdSetDaqListMode   (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdStartStopDaqList (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdStartStopSynch   (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetDaqClock      (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdGetDaqListMode   (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdClearDaqList     (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdFreeDaq          (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdAllocDaq         (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdAllocOdt         (const PduInfoType* XcpPacket, uint8 protLayerId);
extern void Xcp_CmdAllocOdtEntry    (const PduInfoType* XcpPacket, uint8 protLayerId);
#endif
#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Standard Commands
***************************************************************************************************/

/* CONNECT */

#define XCP_CMD_CONNECT_LENGTH                    2u
typedef struct
{
  uint8  CommandCode_u8;                          /**< 0xFF */
  uint8  Mode_u8;                                 /**< Mode - 00 -> Normal; 01 -> User defined */
}Xcp_CmdConnect_t;

#define XCP_RES_CONNECT_LENGTH                    8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Resource_u8;                             /**< Resource */
  uint8  CommModeBasic_u8;                        /**< Communication Mode Basic */
  uint8  MaxCto_u8;                               /**< Maximum CTO */
  uint16 MaxDto_u16;                              /**< Maximum DTO */
  uint8  XcpProtocolLayerVersion_u8;              /**< Xcp Protocol Layer Version */
  uint8  XcpTransportLayerVersion_u8;             /**< Xcp Transport Layer Version */
}Xcp_ResConnect_t;


/* DISCONNECT */

#define XCP_CMD_DISCONNECT_LENGTH                 1u
typedef struct
{
  uint8  CommandCode_u8;                          /**< 0xFE */
}Xcp_CmdDisconnect_t;

#define XCP_RES_DISCONNECT_LENGTH                 1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResDisconnect_t;


/* GET_STATUS */

#define XCP_CMD_GET_STATUS_LENGTH                 1u
typedef struct
{
  uint8  CommandCode_u8;                          /**< 0xFD */
}Xcp_CmdGetStatus_t;

#define XCP_RES_GET_STATUS_LENGTH                 6u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Status_u8;                               /**< Current session status */
  uint8  ProtectionStatus_u8;                     /**< Current resource protection status */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 SessionConfigID_u16;                     /**< Session configuration id */
}Xcp_ResGetStatus_t;


/* SYNCH */

#define XCP_CMD_SYNCH_LENGTH                      1u
typedef struct
{
  uint8  CommandCode_u8;                          /**< 0xFC */
}Xcp_CmdSynch_t;

/* SYNCH doesn't have an positive response, only negative response */


/* GET_COMM_MODE_INFO */

#define XCP_CMD_GET_COMM_MODE_INFO_LENGTH         1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xFB */
}Xcp_CmdGetCommModeInfo_t;

#define XCP_RES_GET_COMM_MODE_INFO_LENGTH         8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint8  CommModeOptional_u8;                     /**< COMM_MODE_OPTIONAL */
  uint8  Reserved2_u8;                            /**< Reserved */
  uint8  MaxBs_u8;                                /**< MAX_BS */
  uint8  MinSt_u8;                                /**< MIN_ST */
  uint8  QueueSize_u8;                            /**< QUEUE_SIZE */
  uint8  XcpDriverVerNum_u8;                      /**< Xcp Driver Version Number */
}Xcp_ResGetCommModeInfo_t;


/* GET_ID */

#define XCP_CMD_GET_ID_LENGTH                     2u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xFA */
  uint8  ReqIdentificationType_u8;                /**< Requested Identification Type */
}Xcp_CmdGetId_t;

#define XCP_RES_GET_ID_LENGTH                     XCP_LENGTH_UNDEFINED
#define XCP_RES_GET_ID_LENGTH_MIN                 8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Mode_u8;                                 /**< Mode */
  uint16 Reserved_u16;                            /**< Reserved */
  uint32 Length_u32;                              /**< Length in Bytes */
#if (XCP_MAX_CTO>8)
  uint8  IdentificationByte_au8[XCP_MAX_CTO-8u];  /**< Position 8..MAX_CTO-1 */
#endif
}Xcp_ResGetId_t;


/* SET_REQUEST */

#define XCP_CMD_SET_REQUEST_LENGTH                4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF9 */
  uint8  Mode_u8;                                 /**< Mode */
  uint16 SessionConfigID_u16;                     /**< Session configuration ID */
}Xcp_CmdSetRequest_t;

#define XCP_RES_SET_REQUEST_LENGTH                1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResSetRequest_t;


/* GET_SEED */

#define XCP_CMD_GET_SEED_LENGTH                   3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF8 */
  uint8  Mode_u8;                                 /**< 0 = (first part of) seed; 1 = remaining part of seed */
  uint8  Resource_u8;                             /**< if Mode=0 -> Resource ; Mode = 1 -> Do not care */
}Xcp_CmdGetSeed_t;

#define XCP_RES_GET_SEED_LENGTH                   XCP_LENGTH_UNDEFINED
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  LengthOfSeed_u8;                         /**< Length of Seed */
  uint8  Seed_au8[XCP_MAX_CTO-2u];                /**< Position 2..MAX_CTO-1 */
}Xcp_ResGetSeed_t;


/* UNLOCK */

#define XCP_CMD_UNLOCK_LENGTH                     XCP_LENGTH_UNDEFINED
#define XCP_CMD_UNLOCK_LENGTH_MIN                 3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF7 */
  uint8  LengthOfKey_u8;                          /**< Length of Key */
  uint8  Key_au8[XCP_MAX_CTO-2u];                 /**< Position 2..MAX_CTO-1 */
}Xcp_CmdUnlock_t;

#define XCP_RES_UNLOCK_LENGTH                     2u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  ProtectionStatus_u8;                     /**< Current resource protection status */
}Xcp_ResUnlock_t;


/* SET_MTA */

#define XCP_CMD_SET_MTA_LENGTH                    8u
typedef struct {
  uint8       CommandCode_u8;                     /**< 0xF6 */
  uint8       Reserved_u8;                        /**< Reserved */
  uint8       Reserved2_u8;                       /**< Reserved */
  uint8       AddrExtension_u8;                   /**< Address Extension */
  Xcp_AdrPtr  Address_Ptr;                        /**< Address Pointer */
}Xcp_CmdSetMta_t;

#define XCP_RES_SET_MTA_LENGTH                    1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResSetMta_t;


/* UPLOAD */

#define XCP_CMD_UPLOAD_LENGTH                     2u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF5 */
  uint8  NumOfDataElements_u8;                    /**< Number of Data Elements */
}Xcp_CmdUpload_t;

#define XCP_RES_UPLOAD_LENGTH                     XCP_LENGTH_UNDEFINED
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  DataElement_au8[XCP_MAX_CTO-1u];         /**< Position 1..MAX_CTO-1 */
}Xcp_ResUpload_t;


/* SHORT_UPLOAD */

#define XCP_CMD_SHORT_UPLOAD_LENGTH              8u
typedef struct {
  uint8       CommandCode_u8;                    /**< 0xF4 */
  uint8       NumOfDataElements_u8;              /**< Number of Data Elements */
  uint8       Reserved_u8;                       /**< Reserved */
  uint8       AddrExtension_u8;                  /**< Address Extension */
  Xcp_AdrPtr  Address_Ptr;                       /**< Address Pointer */
}Xcp_CmdShortUpload_t;

#define XCP_RES_SHORT_UPLOAD_LENGTH              XCP_LENGTH_UNDEFINED
typedef struct {
  uint8  PacketId_u8;                            /**< 0xFF */
  uint8  DataElement_au8[XCP_MAX_CTO-1u];        /**< Position 1..MAX_CTO-1 */
}Xcp_ResShortUpload_t;


/* BUILD_CHECKSUM */

#define XCP_CMD_BUILD_CHECKSUM_LENGTH             8u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF3 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 Reserved_u16;                            /**< Reserved */
  uint32 BlockSize_u32;                           /**< Size of block from which Checksum should be calculated */
}Xcp_CmdBuildChecksum_t;

#define XCP_RES_BUILD_CHECKSUM_LENGTH             8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  ChecksumType_u8;                         /**< Type of checksum */
  uint16 Reserved_u16;                            /**< Reserved */
  uint32 Checksum_u32;                            /**< Calculated checksum */
}Xcp_ResBuildChecksum_t;


/* TRANSPORT_LAYER_CMD for CAN and FlexRay */

#define XCP_CMD_TRANSPORT_LAYER_CMD_LENGTH        XCP_LENGTH_UNDEFINED
#define XCP_CMD_TRANSPORT_LAYER_CMD_LENGTH_MIN    2u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF2 */
  uint8  SubCmdcode_u8;                           /**< Sub command code */
  uint8  Parameters_au8[XCP_MAX_CTO-2u];          /**< Position 2..MAX_CTO-1 */
}Xcp_CmdTransportLayerCmd_t;

#define XCP_RES_TRANSPORT_LAYER_CMD_LENGTH        8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Data_au8[XCP_MAX_CTO-1u];                /**< Position 1..MAX_CTO-1 */
}Xcp_ResTransportLayerCmd_t;


/* USER_CMD */

#define XCP_CMD_USER_CMD_LENGTH                   XCP_LENGTH_UNDEFINED
#define XCP_CMD_USER_CMD_LENGTH_MIN               2u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF1 */
  uint8  SubCommandCode_u8;                       /**< Sub Command Code */
  uint8  Parameters_au8[XCP_MAX_CTO-2u];          /**< Position 2..MAX_CTO-1 */
}Xcp_CmdUserCmd_t;

#define XCP_RES_USER_CMD_LENGTH                   XCP_LENGTH_UNDEFINED
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  DataElement_au8[XCP_MAX_CTO-1u];         /**< Position 1..MAX_CTO-1 */
}Xcp_ResUserCmd_t;


/***************************************************************************************************
* Calibration Commands
***************************************************************************************************/

/* DOWNLOAD */

#define XCP_CMD_DOWNLOAD_LENGTH                   XCP_LENGTH_UNDEFINED
#define XCP_CMD_DOWNLOAD_LENGTH_MIN               3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xF0 */
  uint8  NumOfDataElements_u8;                    /**< Number of data elements */
  uint8  DataElement_au8[XCP_MAX_CTO-2u];         /**< Position 2..MAX_CTO-1 */
}Xcp_CmdDownload_t;

#define XCP_RES_DOWNLOAD_LENGTH                   1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResDownload_t;


/* DOWNLOAD_NEXT */

#define XCP_CMD_DOWNLOAD_NEXT_LENGTH              XCP_LENGTH_UNDEFINED
#define XCP_CMD_DOWNLOAD_NEXT_LENGTH_MIN          3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xEF */
  uint8  NumOfDataElements_u8;                    /**< Number of data elements */
  uint8  DataElement_au8[XCP_MAX_CTO-2u];         /**< Position 2..MAX_CTO-1 */
}Xcp_CmdDownloadNext_t;

#define XCP_RES_DOWNLOAD_NEXT_LENGTH              1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResDownloadNext_t;

#define XCP_ERR_SEQ_DOWNLOAD_NEXT_LENGTH          3u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFE */
  uint8  ErrCode_u8;                              /**< ERR_SEQUENCE 0x29 */
  uint8  NumOfDataElements_u8;                    /**< Number of expected data elements */
}Xcp_ErrResDownloadNext_t;


/* DOWNLOAD_MAX */

#define XCP_CMD_DOWNLOAD_MAX_LENGTH               XCP_LENGTH_UNDEFINED
#define XCP_CMD_DOWNLOAD_MAX_LENGTH_MIN           8u    /**< It is not possible that transport layer has smaller MAX_CTO than 8 */
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xEE */
  uint8  DataElement_au8[XCP_MAX_CTO-1u];         /**< Position 1..MAX_CTO-1 */
}Xcp_CmdDownloadMax_t;

#define XCP_RES_DOWNLOAD_MAX_LENGTH               1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResDownloadMax_t;


/* SHORT_DOWNLOAD */

#define XCP_CMD_SHORT_DOWNLOAD_LENGTH             XCP_LENGTH_UNDEFINED
/* Min length of command ShortDownload is set to 8 instead of 9,
   because ERR_CMD_UNKNOWN must be send when MAX_CTO is 8,
   this is provided in ShortDownload function, not in ReceiveCommand
   to avoid checking this for every command.*/
#define XCP_CMD_SHORT_DOWNLOAD_LENGTH_MIN         8u
typedef struct {
  uint8       CommandCode_u8;                     /**< 0xED */
  uint8       NumOfDataElements_u8;               /**< Number of Data Elements */
  uint8       Reserved_u8;                        /**< Reserved */
  uint8       AddrExtension_u8;                   /**< Address Extension */
  Xcp_AdrPtr  Address_Ptr;                        /**< Address Pointer */
#if (XCP_MAX_CTO>8)
  uint8  DataElement_au8[XCP_MAX_CTO-8u];         /**< Position 8..MAX_CTO-1 */
#endif
}Xcp_CmdShortDownload_t;

#define XCP_RES_SHORT_DOWNLOAD_LENGTH             1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResShortDownload_t;


/* MODIFY_BITS */

#define XCP_CMD_MODIFY_BITS_LENGTH                6u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xEC */
  uint8  ShiftValue_u8;                           /**< Shift value (s) */
  uint16 ANDmask_u16;                             /**< AND Mask(MA) */
  uint16 XORmask_u16;                             /**< XOR Mask(MX) */
}Xcp_CmdModifyBits_t;

#define XCP_RES_MODIFY_BITS_LENGTH                1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResModifyBits_t;


/***************************************************************************************************
*  Page Switching Commands
***************************************************************************************************/

/* SET_CAL_PAGE */

#define XCP_CMD_SET_CAL_PAGE_LENGTH               4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xEB */
  uint8  Mode_u8;                                 /**< Mode */
  uint8  LogicalDataSegNum_u8;                    /**< Logical data segment number */
  uint8  LogicalDataPgNum_u8;                     /**< Logical data page number */
}Xcp_CmdSetCalPage_t;

#define XCP_RES_SET_CAL_PAGE_LENGTH               1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResSetCalPage_t;


/* GET_CAL_PAGE */

#define XCP_CMD_GET_CAL_PAGE_LENGTH               3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xEA */
  uint8  AccessMode_u8;                           /**< Access Mode */
  uint8  LogicalDataSegNum_u8;                    /**< Logical data segment number */
}Xcp_CmdGetCalPage_t;

#define XCP_RES_GET_CAL_PAGE_LENGTH               4u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint8  Reserved2_u8;                            /**< Reserved */
  uint8  LogicalDataPgNum_u8;                     /**< Logical Data page number */
}Xcp_ResGetCalPage_t;


/* GET_PAG_PROCESSOR_INFO */

#define XCP_CMD_GET_PAG_PROCESSOR_INFO_LENGTH     1u
typedef struct
{
  uint8  CommandCode_u8;                          /**< 0xE9 */
}Xcp_CmdGetPagProcessorInfo_t;

#define XCP_RES_GET_PAG_PROCESSOR_INFO_LENGTH     3u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  MaxSegment_u8;                           /**< MAX_SEGMENT */
  uint8  PagProperties_u8;                        /**< PAG_PROPERTIES */
}Xcp_ResGetPagProcessorInfo_t;


/* GET_SEGMENT_INFO */

#define XCP_CMD_GET_SEGMENT_INFO_LENGTH           5u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE8 */
  uint8  Mode_u8;                                 /**< Mode */
  uint8  SegmentNum_u8;                           /**< SEGMENT_NUMBER */
  uint8  SegmentInfo_u8;                          /**< SEGMENT_INFO */
  uint8  MappingIndex_u8;                         /**< MAPPING_INDEX */
}Xcp_CmdGetSegmentInfo_t;

#define XCP_RES_GET_SEGMENT_INFO_MODE0_LENGTH     8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 Reserved_u16;                            /**< Reserved */
  uint32 BasicInfo_u32;                           /**< BASIC_INFO */
}Xcp_ResGetSegmentInfo_Mode0_t;

#define XCP_RES_GET_SEGMENT_INFO_MODE1_LENGTH     6u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  MaxPages_u8;                             /**< MAX_PAGES */
  uint8  AddrExtension_u8;                        /**< Address Extension */
  uint8  MaxMapping_u8;                           /**< MAX_MAPPING (number of mapped address ranges within this SEGMENT) */
  uint8  CompressionMethod_u8;                    /**< Compression method */
  uint8  EncryptionMethod_u8;                     /**< Encryption method */
}Xcp_ResGetSegmentInfo_Mode1_t;

#define XCP_RES_GET_SEGMENT_INFO_MODE2_LENGTH     8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 Reserved_u16;                            /**< Reserved */
  uint32 MappingInfo_u32;                         /**< MAPPING_INFO */
}Xcp_ResGetSegmentInfo_Mode2_t;

#define XCP_RES_GET_SEGMENT_INFO_MODE0_MODE2_LEN  8u


/* GET_PAGE_INFO */

#define XCP_CMD_GET_PAGE_INFO_LENGTH              4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE7 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint8  SegmentNum_u8;                           /**< SEGMENT_NUMBER */
  uint8  PageNumber_u8;                           /**< PAGE_NUMBER */
}Xcp_CmdGetPageInfo_t;

#define XCP_RES_GET_PAGE_INFO_LENGTH              3u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  PageProperties_u8;                       /**< PAGE_PROPERTIES */
  uint8  InitSegment_u8;                          /**< INIT_SEGMENT */
}Xcp_ResGetPageInfo_t;


/* SET_SEGMENT_MODE */

#define XCP_CMD_SET_SEGMENT_MODE_LENGTH           3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE6 */
  uint8  Mode_u8;                                 /**< Mode */
  uint8  SegmentNum_u8;                           /**< SEGMENT_NUMBER */
}Xcp_CmdSetSegmentMode_t;

#define XCP_RES_SET_SEGMENT_MODE_LENGTH           1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResSetSegmentMode_t;


/* GET_SEGMENT_MODE */

#define XCP_CMD_GET_SEGMENT_MODE_LENGTH           3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE5 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint8  SegmentNum_u8;                           /**< SEGMENT_NUMBER */
}Xcp_CmdGetSegmentMode_t;

#define XCP_RES_GET_SEGMENT_MODE_LENGTH           3u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint8  Mode_u8;                                 /**< Mode */
}Xcp_ResGetSegmentMode_t;


/* COPY_CAL_PAGE */

#define XCP_CMD_COPY_CAL_PAGE_LENGTH              5u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE4 */
  uint8  LogicalDataSegNumSource_u8;              /**< Logical data segment number source */
  uint8  LogicalDataSegPageNumSource_u8;          /**< Logical data page number source */
  uint8  LogicalDataSegNumDest_u8;                /**< Logical data segment number destination */
  uint8  LogicalDataSegPageNumDest_u8;            /**< Logical data page number destination */
}Xcp_CmdCopyCalPage_t;

#define XCP_RES_COPY_CAL_PAGE_LENGTH              1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResCopyCalPage_t;


/***************************************************************************************************
*  Basic Data Acquisition and Stimulation Commands
***************************************************************************************************/

/* CLEAR_DAQ_LIST */

#define XCP_CMD_CLEAR_DAQ_LIST_LENGTH             4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE3 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 DaqListNum_u16;                          /**< Daq list number */
}Xcp_CmdClrDaqList_t;

#define XCP_RES_CLEAR_DAQ_LIST_LENGTH             1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResClrDaqList_t;


/* SET_DAQ_PTR */

#define XCP_CMD_SET_DAQ_PTR_LENGTH                6u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE2 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 DaqListNum_u16;                          /**< Daq List Number */
  uint8  OdtNum_u8;                               /**< ODT Number*/
  uint8  OdtEntryNum_u8;                          /**< ODT Entry number */
}Xcp_CmdSetDaqPtr_t;

#define XCP_RES_SET_DAQ_PTR_LENGTH                1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResSetDaqPtr_t;


/* WRITE_DAQ */

#define XCP_CMD_WRITE_DAQ_LENGTH                  8u
typedef struct {
  uint8       CommandCode_u8;                     /**< 0xE1 */
  uint8       BitOffset_u8;                       /**< Bit offset position */
  uint8       Size_u8;                            /**< Size of DAQ element */
  uint8       AddrExtension_u8;                   /**< Address Extension */
  Xcp_AdrPtr  Address_Ptr;                        /**< Address Pointer */
}Xcp_CmdWriteDaq_t;

#define XCP_RES_WRITE_DAQ_LENGTH                  1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResWriteDaq_t;


/* SET_DAQ_LIST_MODE */
#define XCP_CMD_SET_DAQ_LIST_MODE_LENGTH          8u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xE0 */
  uint8  Mode_u8;                                 /**< Mode */
  uint16 DaqListNum_u16;                          /**< DAQ list number */
  uint16 EventChannelNum_u16;                     /**< Event Channel Number */
  uint8  TransmissionRatePrescaler_u8;            /**< Transmission rate prescaler (=>1) */
  uint8  DaqListPriority_u8;                      /**< DAQ list priority (0xFF = highest) */
}Xcp_CmdSetDaqListMode_t;

#define XCP_RES_SET_DAQ_LIST_MODE_LENGTH          1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResSetDaqListMode_t;


/* GET_DAQ_LIST_MODE */
#define XCP_CMD_GET_DAQ_LIST_MODE_LENGTH          4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xDF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 DaqListNum_u16;                          /**< Daq list number */
}Xcp_CmdGetDaqListMode_t;

#define XCP_RES_GET_DAQ_LIST_MODE_LENGTH          8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Mode_u8;                                 /**< Current Mode */
  uint16 Reserved_u16;                            /**< Reserved */
  uint16 EventChannelNum_u16;                     /**< Current Event Channel Number */
  uint8  Prescaler_u8;                            /**< Current Prescaler */
  uint8  DaqListPriority_u8;                      /**< Current DAQ list priority (0xFF = highest) */
}Xcp_ResGetDaqListMode_t;


/* START_STOP_DAQ_LIST */

#define XCP_CMD_START_STOP_DAQ_LIST_LENGTH        4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xDE */
  uint8  Mode_u8;                                 /**< Mode */
  uint16 DaqListNum_u16;                          /**< DAQ list number */
}Xcp_CmdStartStopDaqList_t;

#define XCP_RES_START_STOP_DAQ_LIST_LENGTH        2u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  FirstPid_u8;                             /**< FIRST_PID */
}Xcp_ResStartStopDaqList_t;


/* START_STOP_SYNCH*/

#define XCP_CMD_START_STOP_SYNCH_LENGTH           2u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xDD */
  uint8  Mode_u8;                                 /**< Mode */
}Xcp_CmdStartStopSynch_t;

#define XCP_RES_START_STOP_SYNCH_LENGTH           1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResStartStopSynch_t;


/* WRITE_DAQ_MULTIPLE */

#define XCP_CMD_WRITE_DAQ_MULTIPLE_LENGTH         XCP_LENGTH_UNDEFINED
/* Min length of command WriteDaqMultiple is set to 8 instead of 10,
   because ERR_CMD_UNKNOWN must be send when MAX_CTO is < 10,
   this is provided in WriteDaqMultiple function, not in ReceiveCommand
   to avoid checking this for every command.*/
#define XCP_CMD_WRITE_DAQ_MULTIPLE_LENGTH_MIN     8u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xC7 */
  uint8  NumDaq_u8;
  uint8  Data_au8[XCP_MAX_CTO-2u];                /**< Use Xcp_CmdWriteDaqMultiple_SingleElement_t to access data*/
}Xcp_CmdWriteDaqMultiple_t;

typedef struct {
  uint16      DummySelfDefined_u16;               /**< Dummy, not defined by ASAM! */
  uint8       BitOffset_u8;                       /**< Bit offset position */
  uint8       Size_u8;                            /**< Size of DAQ element */
  Xcp_AdrPtr  Address_Ptr;                        /**< Address Pointer */
  uint8       AddrExtension_u8;                   /**< Address Extension */
  uint8       Dummy_u8;                           /**< Dummy for alignment of the next element */
}Xcp_CmdWriteDaqMultiple_SingleElement_t;

#define XCP_RES_WRITE_DAQ_MULTIPLE_LENGTH         1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResWriteDaqMultiple_t;


/* GET_DAQ_CLOCK */

#define XCP_CMD_GET_DAQ_CLOCK_LENGTH              1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xDC */
}Xcp_CmdGetDaqClock_t;

#define XCP_RES_GET_DAQ_CLOCK_LENGTH              8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 Reserved_u16;                            /**< Reserved */
  uint32 Timestamp_u32;                           /**< Receive Timestamp */
}Xcp_ResGetDaqClock_t;


/* READ_DAQ */

#define XCP_CMD_READ_DAQ_LENGTH                   1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xDB */
}Xcp_CmdReadDaq_t;

#define XCP_RES_READ_DAQ_LENGTH                   8u
typedef struct {
  uint8       PacketId_u8;                        /**< 0xFF */
  uint8       BitOffset_u8;                       /**< Bit offset position */
  uint8       SizeOfDaqElement_u8;                /**< Size of DAQ element */
  uint8       AddrExtension_u8;                   /**< Address Extension */
  Xcp_AdrPtr  Address_Ptr;                        /**< Address Pointer */
}Xcp_ResReadDaq_t;


/* GET_DAQ_PROCESSOR_INFO */

#define XCP_CMD_GET_DAQ_PROCESSOR_INFO_LENGTH     1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xDA */
}Xcp_CmdGetDaqProcInfo_t;

#define XCP_RES_GET_DAQ_PROCESSOR_INFO_LENGTH     8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  DaqProperties_u8;                        /**< Daq Properties */
  uint16 MaxDaq_u16;                              /**< Max Daq */
  uint16 MaxEventChannel_u16;                     /**< Max Event Channel */
  uint8  MinDaq_u8;                               /**< Min Daq */
  uint8  DaqkeyByte_u8;                           /**< Daq key byte */
}Xcp_ResGetDaqProcInfo_t;


/* GET_DAQ_RESOLUTION_INFO */

#define XCP_CMD_GET_DAQ_RESOLUTION_INFO_LENGTH    1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD9 */
}Xcp_CmdGetDaqResolutionInfo_t;

#define XCP_RES_GET_DAQ_RESOLUTION_INFO_LENGTH    8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  GranularityOdtEntrySizeDaq_u8;           /**< Granularity ODT Entry Size DAQ direction */
  uint8  MaxOdtEntrySizeDaq_u8;                   /**< Max ODT Entry Size for DAQ */
  uint8  GranularityOdtEntrySizeStim_u8;          /**< Granularity ODT Entry Size STIM direction */
  uint8  MaxOdtEntrySizeStim_u8;                  /**< Max ODT Entry Size for STIM */
  uint8  TimeStampMode_u8;                        /**< Timestamp mode */
  uint16 TimeStampTicks_u16;                      /**< Timestamp ticks per unit */
}Xcp_ResGetDaqResolutionInfo_t;


/* GET_DAQ_LIST_INFO */

#define XCP_CMD_GET_DAQ_LIST_INFO_LENGTH          4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD8 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 DaqListNum_u16;                          /**< DAQ list number */
}Xcp_CmdGetDaqListInfo_t;

#define XCP_RES_GET_DAQ_LIST_INFO_LENGTH          6u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  DaqListProperties_u8;                    /**< Daq List Priorty */
  uint8  MaxOdt_u8;                               /**< Max ODT */
  uint8  MaxOdtEntries_u8;                        /**< Max ODT Entries */
  uint16 FixedEvent_u16;                          /**< Fixed Event */
}Xcp_ResGetDaqListInfo_t;


/* GET_DAQ_EVENT_INFO */

#define XCP_CMD_GET_DAQ_EVENT_INFO_LENGTH         4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD7 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 EventChannelNum_u16;                     /**< Event Channel Number */
}Xcp_CmdGetDaqEventInfo_t;

#define XCP_RES_GET_DAQ_EVENT_INFO_LENGTH         7u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  DaqEventProperties_u8;                   /**< Daq Event Properties */
  uint8  MaxDaqList_u8;                           /**< Max Daq list */
  uint8  EventChannelNameLength_u8;               /**< Event Channel Name length */
  uint8  EventChannelTimeCycle_u8;                /**< Event Channel Time Cycle */
  uint8  EventChannelTimeUnit_u8;                 /**< Event Channel Time Unit */
  uint8  EventChannelPriority_u8;                 /**< Event Channel Priority (0xFF = highest) */
}Xcp_ResGetDaqEventInfo_t;


/***************************************************************************************************
* Dynamic Data Acquisition and Stimulation Commands
***************************************************************************************************/

/* FREE_DAQ */

#define XCP_CMD_FREE_DAQ_LENGTH                   1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD6 */
}Xcp_CmdFreeDaq_t;

#define XCP_RES_FREE_DAQ_LENGTH                   1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResFreeDaq_t;


/* ALLOC_DAQ */

#define XCP_CMD_ALLOC_DAQ_LENGTH                  4u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD5 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 DaqCount_u16;                            /**< DAQ Count */
}Xcp_CmdAllocDaq_t;

#define XCP_RES_ALLOC_DAQ_LENGTH                  1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResAllocDaq_t;


/* ALLOC_ODT */

#define XCP_CMD_ALLOC_ODT_LENGTH                  5u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD4 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 DaqListNum_u16;                          /**< DAQ List number */
  uint8  OdtCount_u8;                             /**< ODT count */
}Xcp_CmdAllocOdt_t;

#define XCP_RES_ALLOC_ODT_LENGTH                  1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResAllocOdt_t;


/* ALLOC_ODT_ENTRY */

#define XCP_CMD_ALLOC_ODT_ENTRY_LENGTH            6u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD3 */
  uint8  Reserved_u8;                             /**< Reserved */
  uint16 DaqListNum_u16;                          /**< DAQ List number */
  uint8  OdtNum_u8;                               /**< ODT number */
  uint8  OdtEntriesCount_u8;                      /**< ODT Entries count */
}Xcp_CmdAllocOdtEntry_t;

#define XCP_RES_ALLOC_ODT_ENTRY_LENGTH            1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResAllocOdtEntry_t;


/***************************************************************************************************
* Non-volatile Memory programming Commands
***************************************************************************************************/

/* PROGRAM_START */

#define XCP_CMD_PROGRAM_START_LENGTH              1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD2 */
}Xcp_CmdProgramStart_t;

#define XCP_RES_PROGRAM_START_LENGTH              7u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  Reserved_u8;                             /**< Reserved */
  uint8  CommModePgm_u8;                          /**< COMM_MODE_PGM */
  uint8  MaxCtoPgm_u8;                            /**< Maximum CTO size for PGM */
  uint8  MaxBsPgm_u8;                             /**< MAX_BS_PGM */
  uint8  MinStPgm_u8;                             /**< MIN_ST_PGM */
  uint8  QueSizePgm_u8;                           /**< Queue size PGM */
}Xcp_ResProgramStart_t;


/* PROGRAM_CLEAR */

#define XCP_CMD_PROGRAM_CLEAR_LENGTH              8u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD1 */
  uint8  Mode_u8;                                 /**< Mode */
  uint16 Reserved_u16;                            /**< Reserved */
  uint32 ClearRange_u32;                          /**< Clear Range */
}Xcp_CmdProgramClear_t;

#define XCP_RES_PROGRAM_CLEAR_LENGTH              1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgramClear_t;


/* PROGRAM */

#define XCP_CMD_PROGRAM_LENGTH                    XCP_LENGTH_UNDEFINED
#define XCP_CMD_PROGRAM_LENGTH_MIN                3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xD0 */
  uint8  NumOfDataElements_u8;                    /**< Number of data elements */
  uint8  DataElement_au8[XCP_MAX_CTO_PGM-2u];     /**< Position 2..MAX_CTO_PGM-1 */
}Xcp_CmdProgram_t;

#define XCP_RES_PROGRAM_LENGTH                    1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgram_t;


/* PROGRAM_RESET */

#define XCP_CMD_PROGRAM_RESET_LENGTH              1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xCF */
}Xcp_CmdProgramReset_t;

#define XCP_RES_PROGRAM_RESET_LENGTH              1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgramReset_t;


/* GET_PGM_PROCESSOR_INFO */

#define XCP_CMD_PGM_PROCESSOR_INFO_LENGTH         1u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xCE */
}Xcp_CmdGetProgramProcessorInfo_t;

#define XCP_RES_PGM_PROCESSOR_INFO_LENGTH         3u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  PgmProperties_u8;                        /**< PGM_PROPERTIES */
  uint8  MaxSector_u8;                            /**< MAX_SECTOR */
}Xcp_ResGetProgramProcessorInfo_t;


/* GET_SECTOR_INFO */

/* Response packet is based on mode0, mode1 and mode2 */
#define XCP_CMD_GET_SECTOR_INFO_LENGTH            3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xCD */
  uint8  Mode_u8;                                 /**< Mode */
  uint8  SectorNum_u8;                            /**< Sector Number */
}Xcp_CmdGetSectorInfo_t;

#define XCP_RES_GET_SECTOR_MODE0_INFO_LENGTH     8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  ClrSequenceNum_u8;                       /**< Clear Sequence number */
  uint8  PgmSequenceNum_u8;                       /**< Program Sequence number */
  uint8  PgmMethod_u8;                            /**< Program Method */
  uint32 SectorInfo_u32;                          /**< Sector Info: Start address for this SECTOR */
}Xcp_ResGetSectorInfo_Mode0_t;

#define XCP_RES_GET_SECTOR_MODE1_INFO_LENGTH      8u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  ClrSequenceNum_u8;                       /**< Clear Sequence number */
  uint8  PgmSequenceNum_u8;                       /**< Program Sequence number */
  uint8  PgmMethod_u8;                            /**< Program Method */
  uint32 SectorInfo_u32;                          /**< Sector Info: Length of this SECTOR */
}Xcp_ResGetSectorInfo_Mode1_t;

#define XCP_RES_GET_SECTOR_MODE2_INFO_LENGTH      2u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
  uint8  SectorNameLength_u8;                     /**< Sector name length */
}Xcp_ResGetSectorInfo_Mode2_t;


/* PROGRAM_PREPARE */

#define XCP_CMD_PROGRAM_PREPARE_LENGTH            3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xCC */
  uint8  NotUsed_u8;                              /**< Not used */
  uint8  CodeSize_u16;                            /**< Code Size */
}Xcp_CmdProgramPrepare_t;

#define XCP_RES_PROGRAM_PREPARE_LENGTH            1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgramPrepare_t;


/* PROGRAM_FORMAT */

#define XCP_CMD_PROGRAM_FORMAT_LENGTH             5u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xCB */
  uint8  CompressionMethod_u8;                    /**< Compression Method */
  uint8  EncryptionMethod_u8;                     /**< Encryption Method */
  uint8  PgmMethod_u8;                            /**< Programming Method */
  uint8  AccessMethod_u8;                         /**< Access Method */
}Xcp_CmdProgramFormat_t;

#define XCP_RES_PROGRAM_FORMAT_LENGTH             1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgramFormat_t;


/* PROGRAM_NEXT */

#define XCP_CMD_PROGRAM_NEXT_LENGTH               XCP_LENGTH_UNDEFINED
#define XCP_CMD_PROGRAM_NEXT_LENGTH_MIN           3u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xCA */
  uint8  NumOfDataElements_u8;                    /**< Number of data elements*/
  uint8  DataElement_au8[XCP_MAX_CTO_PGM-2u];     /**< Position 2..MAX_CTO_PGM-1 */
}Xcp_CmdProgramNext_t;

#define XCP_RES_PROGRAM_NEXT_LENGTH               1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgramNext_t;


/* PROGRAM_MAX */

#define XCP_CMD_PROGRAM_MAX_LENGTH                XCP_LENGTH_UNDEFINED
#define XCP_CMD_PROGRAM_MAX_LENGTH_MIN            8u    /**< It is not possible that transport layer has smaller MAX_CTO than 8 */
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xC9 */
  uint8  DataElement_au8[XCP_MAX_CTO_PGM-2u];     /**< Position 1..MAX_CTO_PGM-1 */
}Xcp_CmdProgramMax_t;

#define XCP_RES_PROGRAM_MAX_LENGTH                1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgramMax_t;


/* PROGRAM_VERIFY */

#define XCP_CMD_PROGRAM_VERIFY_LENGTH             8u
typedef struct {
  uint8  CommandCode_u8;                          /**< 0xC8 */
  uint8  VerficationMode_u8;                      /**< Verification Mode*/
  uint16 VerficationType_u16;                     /**< Verification type*/
  uint32 VerficationValue_u32;                    /**< Verification Value*/
}Xcp_CmdProgramVerify_t;

#define XCP_RES_PROGRAM_VERIFY_LENGTH             1u
typedef struct {
  uint8  PacketId_u8;                             /**< 0xFF */
}Xcp_ResProgramVerify_t;


/***************************************************************************************************
* Events
***************************************************************************************************/

/* General EV */

#define XCP_EV_LENGTH                            2u
typedef struct {
  uint8  PacketId_u8;                            /**< 0xFD */
  uint8  EventCode_u8;
}Xcp_Ev_t;


#if (XCP_DAQ_OVERLOAD_DEBUG_EVENT == STD_ON)
/* DAQ Overload Debugging with DAQ List Number inside event message, not ASAM compliant */

#define XCP_EV_DEBUG_OVERLOAD_LENGTH             3u
typedef struct {
  uint8  PacketId_u8;                            /**< 0xFD */
  uint8  EventCode_u8;                           /**< XCP_EV_DAQ_OVERLOAD */
  uint16 DaqListNum_u16;                         /**< DAQ List number */
}Xcp_EvDebugOverload_t;
#endif


/* EV_STIM_TIMEOUT */

#define XCP_EV_STIM_TIMEOUT_LENGTH               6u
typedef struct {
  uint8  PacketId_u8;                            /**< 0xFD */
  uint8  EventCode_u8;                           /**< 0x09 */
  uint8  InfoType_u8;                            /**< 0: Eventchannel, 1: DAQ number */
  uint8  Reserved_u8;                            /**< Reserved */
  uint16 Number_u16;                             /**< either Eventchannel or DAQ number */
}Xcp_EvStimTimeout_t;


#endif   /* #ifndef _XCP_COMMANDS_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
* 
* AR40.17.2.0; 0     12.06.2015 BSH4KOR
*   CSCRM00868961;CSCRM00868964;CSCRM00877970;CSCRM00813985;CSCRM00880810;CSCRM0
*   0813998;CSCRM00877803;CSCRM00877437;CSCRM00877155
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
* AR40.14.2.0; 0     15.09.2014 BSH4KOR
*   CSCRM00701273	[XCP] Access Protection (3) - add additional features
*   CSCRM00697131	[XCP] Validation check modification
*   CSCRM00701275	[Xcp][DGS] Use of "Complex Driver" for Can-Transmit used in 
*   XCP - PROTOTYPE -> not part of official CUBAS baseline
*   CSCRM00711252	[XCP] Rework SHORT_DOWNLOAD Command - Review
*   CSCRM00673748	[XCP] XCPonEth - Basic Feature TCP
*   CSCRM00708826	[XCP] XCPonEth - TCP review task
*   CSCRM00707653	[XCP] RxIndication with const pointer according to AR 4.1.3
*   CSCRM00701931	[ComPtc-Xcp][DGS] Disable STIM in series
*   CSCRM00701232	[ComPtc-Xcp][DGS] XCP ReadProtection setting validation in BCT
*    run
*   CSCRM00709667	[XCP] Review July baseline
*   CSCRM00701932	[ComPtc-Xcp][DGS] Review: Disable STIM in series
*   CSCRM00698380	[XCP] Compiler error if DAQ is turned off
*   CSCRM00664691	[XCP] Functions returning TRUE and FALSE should have 
*   Std_ReturnType or boolean
*   CSCRM00696249	[XCP] Rework SHORT_DOWNLOAD Command
* 
* AR40.12.0.0; 1     29.05.2014 BSH4KOR
*   CSCRM00592022	[XCP] Command GET_ID
*   CSCRM00671250	[XCP] [DGS] Additional validation checks for Productline MDG1
*   CSCRM00647160	[XCP] Validation check for STIM
*   CSCRM00664689	[XCP] Xcp parameter description with additional information
*   CSCRM00676408	[Xcp] Provide final Xcp for iCam2 on 17.06.2014 (Errata Fixes 
*   for Xcp inclusive for iCam2 QGP2) - dummy task
*   CSCRM00666606	[XCP] XcpChecksumType = XCP_CRC_32
*   CSCRM00490260	[XCP] Stimulation process (service based bypass) shall be 
*   supported
*   CSCRM00674066	[XCP] TransportLayer Init functions must have TlId or shall 
*   not be part of Xcp_PL_TL_Cfg_t structure
*   CSCRM00660900	[XCP] DAQ List priority
*   CSCRM00517658	[XCP] Xcp shall support timestamp feature
*   CSCRM00656405	[XCP] MDG1C: SplitBSW
*   CSCRM00512543	[XCP] Dummy task
*   CSCRM00568465	[XCP] XCPonEth - Basic Feature
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
* 
* AR40.12.0.0; 0     30.04.2014 BSH4KOR
*   CSCRM00650624	[XCP] Command: SYNCH
*   CSCRM00649872	[XCP] Harware Testign shall be done for Xcp
*   CSCRM00650625	[XCP] Introduce Xcp_InitXxx functions
*   CSCRM00650630	[XCP] New XcpTxPacketType RES_ERR_EV_SERV
*   CSCRM00655094	[XCP] New XcpTxPacketType RES_ERR_EV_SERV
*   CSCRM00639792	[XCP] QUALITY updates for March baseline
*   CSCRM00640296	[XCP] QUALITY updates for March baseline - DOORS
*   CSCRM00662156	[XCP] QUALITY updates for March baseline - Review
*   CSCRM00658943	[XCP] QUALITY updates for March baseline - RTMG
*   CSCRM00658944	[XCP] QUALITY updates for March baseline - RTRT
*   CSCRM00641293	[XCP] Rework function Xcp_Receive() and Xcp_ReceiveCommand()
*   CSCRM00642432	[XCP] Rework Upload and Download commands
*   CSCRM00640310	[XCP] SIM test cases shall be updated
*   CSCRM00650063	[XCP] XCP shall support 252 ODTs per DAQ (0x00...0xFB)
*   CSCRM00658978	[XCP]Postfixing of #defines for AR version information shall 
*   be done same in all ComStd components
*   CSCRM00662149	[ComStd]Integration tasks for April baseline
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:Xcp_Commands$
**********************************************************************************************************************
</BASDKey>*/
