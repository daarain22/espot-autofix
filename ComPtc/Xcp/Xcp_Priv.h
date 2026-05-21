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
* $Name______:Xcp_Priv$
* $Variant___:AR40.18.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _XCP_PRIV_H
#define _XCP_PRIV_H

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp_Cfg_SchM.h"
#include "Xcp_Cbk.h"

/* Errors during development will be reported to DET module */
#if (XCP_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif


/***************************************************************************************************
* Defines/Macros
***************************************************************************************************/
/* Det makros */
#if (XCP_DEV_ERROR_DETECT == STD_ON)

  /* Macro for functions with return type as void */
  #define XCP_DET_REPORT_ERROR(CONDITION, API, ERROR)                                             \
    do                                                                                            \
    {                                                                                             \
      if (CONDITION)                                                                              \
      {                                                                                           \
        (void)Det_ReportError((XCP_MODULE_ID), (XCP_INSTANCE_ID), (uint8)(API), (uint8)(ERROR));  \
        return;                                                                                   \
      }                                                                                           \
    } while (0)

  /* Macro for functions with existing return value */
  #define XCP_DET_REPORT_ERROR_RET(CONDITION, API, ERROR, RETVAL)                                 \
  do                                                                                              \
  {                                                                                               \
    if (CONDITION)                                                                                \
    {                                                                                             \
      (void)Det_ReportError((XCP_MODULE_ID), (XCP_INSTANCE_ID), (uint8)(API), (uint8)(ERROR));    \
      return (RETVAL);                                                                            \
    }                                                                                             \
  } while (0)

  /* Macro for not returning from function (e.g. else paths) */
  #define XCP_DET_REPORT_ERROR_NO_RET(API, ERROR)                                                 \
    do                                                                                            \
    {                                                                                             \
      (void)Det_ReportError((XCP_MODULE_ID), (XCP_INSTANCE_ID), (uint8)(API), (uint8)(ERROR));    \
    } while (0)

  /* Macro for incrementing debug counters */
  #define XCP_DEBUG_CTR_INC(counter)    (counter)++

#else
  #define XCP_DET_REPORT_ERROR(CONDITION, API, ERROR)
  #define XCP_DET_REPORT_ERROR_RET(CONDITION, API, ERROR, RETVAL)
  #define XCP_DET_REPORT_ERROR_NO_RET(API, ERROR)
  #define XCP_DEBUG_CTR_INC(counter)
#endif

#define XCP_RTM(LOCKSTATUS)

/* Macro for byte alignment */
#define XCP_4BYTE_ALIGN(var)    ((((var) + 3u) /4u) * 4u)
#define XCP_2BYTE_ALIGN(var)    ((((var) + 1u) /2u) * 2u)

/* Macro for min, max calculation and swapping */
#define XCP_MIN(a, b)         (((a) < (b)) ? (a) : (b))
#define XCP_MAX(a, b)         (((a) > (b)) ? (a) : (b))
#define XCP_SWAP(a, b, temp)  do { (temp) = (a); (a) = (b); (b) = (temp); } while (0)

/* Macro for accessing global response buffer */
#define XCP_RES_BUFFER_PTR(a)           Xcp_Cleared[a].ResBuffer.Buffer_au8
#define XCP_RES_BUFFER_LENGTH(a)        Xcp_Cleared[a].ResBuffer.Length_u32

/* Macro for accessing global event buffer */
#define XCP_EV_BUFFER_PTR(a)            Xcp_Cleared[a].EvBuffer.Buffer_au8
#define XCP_EV_BUFFER_LENGTH(a)         Xcp_Cleared[a].EvBuffer.Length_u32

/* parameters required for calculating memory consumption */
#define XCP_SIZEOF_DAQ                  sizeof(Xcp_DaqList_t)
#define XCP_SIZEOF_ODT                  sizeof(Xcp_Odt_t)
#define XCP_SIZEOF_ODT_ENTRY            5u

/* for dynamic DAQ config only */
#define XCP_ODT_COUNT_DAQ               0xFCu

/* Start value for Wait4TxConfCtr. Number of Xcp_MainFunction() calls until new transmit can be triggered without TxConfirmation. */
#define XCP_WAIT4TXCONFCTR              5


/*--------------------------------------------------------------------------------------------------
  Macros for accessing protocol layer variables
--------------------------------------------------------------------------------------------------*/

/* Xcp_Session_t */
#define XCP_ACTIVE_TL_ID(a)              Xcp_NoInit[a].Session.ConnectedTlId_u8
#define XCP_SESSION_STATUS(a)            Xcp_NoInit[a].Session.SessionStatus_u8
#define XCP_MTA(a)                       Xcp_NoInit[a].Session.Mta
#define XCP_MAXCTO(a)                    Xcp_NoInit[a].Session.MaxCto_u8
#define XCP_MAXDTO(a)                    Xcp_NoInit[a].Session.MaxDto_u16
#define XCP_MAXDTO_4ALIGNED(a)           Xcp_NoInit[a].Session.MaxDto4Aligned_u16

/* Daq */
#define XCP_DAQ(AbsDaqNum, protLayerId)                     (Xcp_NoInit[(protLayerId)].DaqConfig.DaqList_p[(AbsDaqNum)])
#define XCP_DAQ_ODTFIRST(AbsDaqNum, protLayerId)            (XCP_DAQ(AbsDaqNum, protLayerId).OdtFirst_u16)
#define XCP_DAQ_ODTCNT(AbsDaqNum, protLayerId)              (XCP_DAQ(AbsDaqNum, protLayerId).OdtCnt_u8)
#define XCP_DAQ_BUFFERINFO(AbsDaqNum, protLayerId)          (XCP_DAQ(AbsDaqNum, protLayerId).BufferInfo)
#define XCP_DAQ_MODE(AbsDaqNum, protLayerId)                (XCP_DAQ(AbsDaqNum, protLayerId).Mode_u8)
#define XCP_DAQ_PRIO(AbsDaqNum, protLayerId)                (XCP_DAQ(AbsDaqNum, protLayerId).Priority_u8)
#define XCP_DAQ_FLAGS(AbsDaqNum, protLayerId)               (XCP_DAQ(AbsDaqNum, protLayerId).Flags_u8)
#define XCP_DAQ_ODTMAX(AbsDaqNum, protLayerId)              (XCP_DAQ_ODTFIRST(AbsDaqNum, protLayerId) + XCP_DAQ_ODTCNT(AbsDaqNum, protLayerId))

/* Odt */
#define XCP_ODT(AbsOdtNum, protLayerId)                     (Xcp_NoInit[(protLayerId)].DaqConfig.Odt_p[(AbsOdtNum)])
#define XCP_ODT_ODTENTRYFIRST(AbsOdtNum, protLayerId)       (XCP_ODT(AbsOdtNum, protLayerId).OdtEntryFirst_u16)
#define XCP_ODT_ODTENTRYCNT(AbsOdtNum, protLayerId)         (XCP_ODT(AbsOdtNum, protLayerId).OdtEntryCnt_u8)
#define XCP_ODT_LENGTH(AbsOdtNum, protLayerId)              (XCP_ODT(AbsOdtNum, protLayerId).Length_u16)
#define XCP_ODT_ENTRYMAX(AbsOdtNum, protLayerId)            (XCP_ODT_ODTENTRYFIRST(AbsOdtNum, protLayerId) + XCP_ODT_ODTENTRYCNT(AbsOdtNum, protLayerId))

/* OdtEntry */
#define XCP_ODTENTRY_ADR(AbsOdtEntryNum, protLayerId)       (Xcp_NoInit[(protLayerId)].DaqConfig.OdtEntryAdr_p[(AbsOdtEntryNum)])
#define XCP_ODTENTRY_SIZE(AbsOdtEntryNum, protLayerId)      (Xcp_NoInit[(protLayerId)].DaqConfig.OdtEntrySize_p[(AbsOdtEntryNum)])

/* Other calculations */
#define Xcp_Daq_GetAbsOdtNum(AbsDaqNum, RelOdtNum, protLayerId) ((RelOdtNum) + XCP_DAQ_ODTFIRST(AbsDaqNum, protLayerId))
#define Xcp_Daq_GetRelOdtNum(AbsDaqNum, AbsOdtNum, protLayerId) ((AbsOdtNum) - XCP_DAQ_ODTFIRST(AbsDaqNum, protLayerId))
#define Xcp_Daq_OdtElementsInDaqQue(OdtCnt)                 ((((OdtCnt) * (uint32)((XCP_ODT_DAQ_BUFFER_ELEMENT_SIZE * 65536.0f) + 0.5f)) / 65536u) + 1u)


/***************************************************************************************************
* Type definitions
***************************************************************************************************/
/* Command function pointer */
typedef void (*Xcp_CmdFunctionPtr)(const PduInfoType* XcpPacket, uint8 protLayerId);

/* Command table */
typedef struct
{
  Xcp_CmdFunctionPtr Command_pfct;  /* Pointer to command handler function */
  uint8 ResourceMask_u8;            /* BitMask of resources, which have to unlocked to run the command */
  uint8 CmdMinLength_u8;            /* Minimum length of the command packet */
}Xcp_CmdTable_t;

/* daq queue position structure */
typedef struct
{
  uint16 WritePos_u16;
  uint16 ReadPos_u16;
  uint16 ReadNextOdt_u16;
  uint16 QueSize_u16;
} Xcp_Que_t;

/** Running XCP session variables */
typedef struct
{
  Xcp_State_t     XcpState_en;                              /**< ASAM: state machine, additional states are added */
  boolean         DisconnectRequest_b;                      /**< Disconnect is requested */
  uint8           ConnectedTlId_u8;                         /**< Connected transport layer Id */
  uint8           SessionStatus_u8;                         /**< ASAM: Current Session status */
  Xcp_AdrPtr      Mta;                                      /**< ASAM: MTA (Memory Transfer Address) */
  uint16          MaxDto_u16;                               /**< ASAM: MAX_DTO, copy from const */
  uint16          MaxDto4Aligned_u16;                       /**< MAX_DTO aligned to 4 byte */
  uint8           MaxCto_u8;                                /**< ASAM: MAX_CTO, copy from const */
  uint8           ResourceProtStatus_u8;                    /**< ASAM: Current resource protection status */
#if (XCP_RESUME_MODE == STD_ON)
  uint16          SessionConfId_u16;                        /**< ASAM: Session Configuration Id for resume mode */
#endif
#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
  Xcp_IdField_t   IdFieldType_en;                           /**< ASAM: Identification field type, copy from const */
#endif
}Xcp_Session_t;

/** GetId position for upload */
#if (XCP_GET_ID_SLAVE == STD_ON && XCP_MEMORY_READ_PROTECTION == STD_ON)
typedef struct
{
  Xcp_AdrPtr      GetIdPtr;                                 /**< GetId Pointer*/
  uint32          GetIdLen_u32;                             /**< GetId Length*/
}Xcp_GetId_t;
#endif

typedef struct
{
  uint8           Buffer_au8[XCP_MAX_CTO];                  /**< Data buffer with length of MAX_CTO */
  uint32          Length_u32;                               /**< Length, must be uint32 to align Buffer_au8 */
}Xcp_CtoMax_t;

/** Memory access variables */
#if (XCP_BLOCK_TRANSFER_UPLOAD == STD_ON || XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON || XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
typedef struct
{
  #if (XCP_BLOCK_TRANSFER_UPLOAD == STD_ON)
  boolean         UploadRunning_b;
  #endif
  #if ((XCP_BLOCK_TRANSFER_UPLOAD == STD_ON) || (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON))
  uint8           RemainingSize_u8;                         /**< Used for download and upload block transfer */
  #endif
  #if (XCP_CALIBRATION_CAL == STD_ON)
    #if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
  uint8           DownloadSize_u8;                          /**< Trigger for Xcp_MemWriteMainFunction() */
    #endif
    #if (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON)
  uint8           ReceivedSize_u8;
  uint8           DownloadBuffer_au8[XCP_DOWNLOAD_NEXT_BUFFER_SIZE];
    #else
      #if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
  uint8           DownloadBuffer_au8[XCP_MAX_CTO];          /**< In non-block transfer the buffer size is MAX_CTO */
      #endif
    #endif
  #endif
}Xcp_Mem_t;
#endif

/** Seed and Key variables */
#if (XCP_SEED_AND_KEY == STD_ON)
typedef struct
{
  boolean         SeedWaitingKey_b;                         /**< Flag indicating that Key is expected */
  uint8           SeedRemaingSize_u8;                       /**< Remaining size of the seed to be sent */
}Xcp_SeedAndKey_t;
#endif

/** BuildChecksum variables */
#if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
typedef struct
{
  uint32          BlockSize_u32;                            /**< Size for checksum calculation */
  #if (XCP_MEMORY_READ_PROTECTION == STD_ON)
  boolean         FakeChecksum_b;
  #endif
}Xcp_Checksum_t;
#endif

/** Debug counter */
#if (XCP_DEV_ERROR_DETECT == STD_ON)
typedef struct
{
  uint16          Xcp_Debug_TransmitOkCtr;
  uint16          Xcp_Debug_TransmitNotOkCtr;
  uint16          Xcp_Debug_SendResTxConfCtr;
  uint16          Xcp_Debug_SendResCtr;
  uint16          Xcp_Debug_SendEvTxConfCtr;
  uint16          Xcp_Debug_SendEvCtr;
  #if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  uint16          Xcp_Debug_SendDaqTxConfCtr;
  uint16          Xcp_Debug_SendDaqCtr;
  #endif
  uint16          Xcp_Debug_TxConfCtr;
}Xcp_Debug_t;
#endif

/*--------------------------------------------------------------------------------------------------
  Daq configuration
--------------------------------------------------------------------------------------------------*/
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)

/** Odt structure (for Daq and Stim) */
typedef struct
{
  uint16          OdtEntryFirst_u16;                        /**< Absolute OdtEntry number */
  uint8           OdtEntryCnt_u8;                           /**< OdtEntry count for this Odt */
  uint16          Length_u16;                               /**< Odt length */
}Xcp_Odt_t;

/** Stim buffer handling per Daq */
typedef struct
{
  uint8           OdtReceiveCtr_u8;
  uint8           BufferNumReadActive_u8;
  uint8           BufferNumReadNext_u8;
  uint8           BufferNumWriteActive_u8;
  uint8           CntStimReceived_u8;
  uint8           Status_u8;
}Xcp_BufferInfo_t;

/** Daq structure */
typedef struct
{
  uint8*          DaqListQue_p;                             /**< DaqListQue start pointer (aligned to uint32) */
  Xcp_Que_t       DaqListQuePos;
  uint16          OdtFirst_u16;                             /**< Absolute Odt number = First PID */
  uint8           OdtCnt_u8;                                /**< Odt count for this DaqList */
  uint16          EventChannelNum_u16;
  #if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  Xcp_BufferInfo_t  BufferInfo;
  #endif
  Xcp_PduIdType   XcpTxPduId;
  uint8           Prescaler_u8;
  uint8           CycleCnt_u8;
  uint8           Mode_u8;
  uint8           Priority_u8;                              /**< 0xFF = highest */
  uint8           Flags_u8;                                 /**< Flags */
}Xcp_DaqList_t;

/** Single Daq config structure */
typedef struct
{
  /* Array start pointers */
  Xcp_DaqList_t*  DaqList_p;                                /**< DaqList array start pointer */
  Xcp_Odt_t*      Odt_p;                                    /**< Odt array start pointer */
  Xcp_AdrPtr*     OdtEntryAdr_p;                            /**< OdtEntryAdr array start pointer */
  uint8*          OdtEntrySize_p;                           /**< OdtEntrySize array start pointer */
  uint16*         PriorityList_p;                           /**< PriorityList array start pointer */
  uint8*          DaqQue_p;                                 /**< DaqQue start pointer (aligned to uint32) */

  /* Total counters */
  uint16          DaqListCnt_u16;
  uint16          OdtCnt_u16;
  uint16          OdtEntryCnt_u16;
  #if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  uint16          OdtStimCnt_u16;
  #endif

  /* Daq list pointer for SET_DAQ_PTR */
  uint16          DaqListPtrOdtEntryPos_u16;                /**< Pointing to absolute OdtEntry */
  uint16          DaqListPtrOdtEntryMax_u16;                /**< Maximum allowed absolute OdtEntry (security reason) */
  uint16          DaqListPtrDaqListNum_u16;                 /**< DaqListPtr set for which absolute DaqList number */

  /* Daq ram variables */
  uint8*          DaqRamPtr_pu8;                            /**< Start of Daq ram (aligned to uint32), same as DaqList_p */
  uint32          DaqRamSize_u32;                           /**< Size of Daq ram */

  /* Mixed variables */
  uint16          DaqListSendingCnt_u16;                    /**< Counter for running DaqList with direction DAQ (needed for PriorityList) */
  uint16          DaqListSending_u16;                       /**< Absolute sending DaqList number */
  #if (XCP_DAQ_OVERLOAD_INDICATION_PID_ENABLED == STD_ON)
  boolean         OverloadOccurred_b;                       /**< Overload occurred in any DaqList */
  #endif
  Xcp_DaqState_t  DaqState_en;                              /**< Daq state machine */
}Xcp_DaqConfig_t;

#endif  /* #if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON) */


/*--------------------------------------------------------------------------------------------------
  Main structures
--------------------------------------------------------------------------------------------------*/

/*** No-init configuration for protocol layer *****************************************************/
typedef struct
{
  Xcp_Session_t   Session;                                  /**< Running XCP session variables */
#if (XCP_GET_ID_SLAVE == STD_ON && XCP_MEMORY_READ_PROTECTION == STD_ON)
  Xcp_GetId_t     GetId;                                    /**< GetId position for upload */
#endif
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  Xcp_DaqConfig_t DaqConfig;                                /**< Daq config (static ram) */
#endif
}Xcp_NoInit_t;

typedef struct
{
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  Xcp_DaqRamSections_t DaqRamSections[XCP_MAX_DAQRAMSECTIONS]; /**< Ram section main variables (PD and/or ED) */
  #if(XCP_DAQRAM_SHIFTING == STD_ON)
  Xcp_DaqRamMove_t DaqRamMove;                               /**< DaqRamShifting variables */
  uint8           PlBlocksDaqConfig_u8;                     /**< Protocol layer which blocks Daq configuration */
  #endif
  boolean         DaqConfigStopped_b;                       /**< Daq stopped in any protocol layer */
#endif
  uint8           Tl2PlRef_au8[XCP_TL_IDS];                 /**< dynamic Tl2Pl table */
  uint8           EnabledResources_u8;                      /**< globally enabled/disabled resources by external API */
  uint8           InitStatus_u8;                            /**< Initialization status */
}Xcp_GlobalNoInit_t;

/*** Cleared configuration for protocol layer *****************************************************/
typedef struct
{
  uint8           Wait4TxConfCtr_u8;                        /**< Wait for TxConfirmation (>0), don't wait (0) */
  boolean         TxPending_b;                              /**< Transmit didn't work, transmission must be retriggered */
  Xcp_CtoMax_t    ResBuffer;
  Xcp_Cto8_t      EvBuffer;
#if (XCP_BLOCK_TRANSFER_UPLOAD == STD_ON || XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON || XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
  Xcp_Mem_t       Mem;                                      /**< Memory access variables */
#endif
#if (XCP_SEED_AND_KEY == STD_ON)
  Xcp_SeedAndKey_t SeedAndKey;                              /**< Seed an Key variables */
#endif
#if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
  Xcp_Checksum_t  Checksum;                                 /**< Checksum variables */
#endif
#if ( (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM) \
   || ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)) )
  boolean         CancelStatus_b;                           /**< Status of background cancellation process */
#endif
#if (XCP_DEV_ERROR_DETECT == STD_ON)
  Xcp_Debug_t     Debug;                                    /**< Debug counter */
#endif
}Xcp_Cleared_t;


/***************************************************************************************************
* Variables
***************************************************************************************************/
#define XCP_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
extern Xcp_NoInit_t         Xcp_NoInit[XCP_PL_IDS];
extern Xcp_GlobalNoInit_t   Xcp_GlobalNoInit;
#define XCP_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
extern Xcp_Cleared_t        Xcp_Cleared[XCP_PL_IDS];
#define XCP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Function prototypes
***************************************************************************************************/
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/* XCP Transmit related functions */
extern void Xcp_SendRes(uint8 protLayerId);
extern void Xcp_SendPosRes(uint8 protLayerId);
extern void Xcp_SendErrRes(Xcp_ErrorCode ErrorCode, uint8 protLayerId);
extern void Xcp_SendEv(Xcp_Cto8_t* XcpPacketCtoPtr, uint8 protLayerId);
extern void Xcp_RetriggerTransmit(uint8 protLayerId);

/* DAQ functions */
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
extern boolean Xcp_DaqRamCheck(uint16 AddDaqList, uint8 AddOdt, uint8 AddOdtEntry, uint8 protLayerId);
extern uint32  Xcp_DaqRamCalc(uint16 AddDaqList, uint8 AddOdt, uint8 AddOdtEntry, uint8 protLayerId);
extern uint32  Xcp_DaqQueRamCalc(uint8 AddOdt, boolean setQuePointers, uint8 protLayerId);
extern void    Xcp_DaqListStart(uint16 daqListNo, uint8 protLayerId);
extern void    Xcp_DaqListStartSelected(uint8 protLayerId);
extern void    Xcp_DaqListStop(uint16 daqListNo, uint8 protLayerId);
extern void    Xcp_DaqListStopSelected(uint8 protLayerId);
extern void    Xcp_DaqListStopAll(uint8 protLayerId);
extern void    Xcp_DaqProcessRunningFlag(uint8 protLayerId);
extern void    Xcp_DaqCalculatePriorityList(uint8 protLayerId);
extern Xcp_ErrorCode  Xcp_DaqTriggerStateStartStop(const PduInfoType* XcpPacket, uint8 protLayerId);
extern Xcp_ErrorCode  Xcp_DaqListCheck(uint16 daqListNo_u16, uint8 protLayerId);
extern Xcp_ErrorCode  Xcp_DaqWriteDaq(Xcp_AdrPtr Address, uint8 Size, uint8 protLayerId);
extern void    Xcp_InitRam(void);
extern void    Xcp_InitDaqConfig(uint8 protLayerId);
extern void    Xcp_DaqRamRemove(uint8 protLayerId);
extern Xcp_ErrorCode  Xcp_DaqRamSetRam(uint8 protLayerId);
  #if (XCP_DAQRAM_SHIFTING == STD_ON)
extern void    Xcp_DaqRamMainMovePL(void);
extern boolean Xcp_DaqRamTriggerMovePL(const PduInfoType* XcpPacket, uint8 protLayerId);
extern void    Xcp_DaqRamResetShift(uint8 protLayerId);
  #endif
#endif

#if(XCP_BLOCK_TRANSFER_UPLOAD == STD_ON)
extern void Xcp_BlockUpload(uint8 protLayerId);
#endif
extern void Xcp_DownloadRes(Xcp_ErrorCode Error, uint8 protLayerId);

/* Disconnect Xcp protocol layer */
extern void Xcp_Disconnect(uint8 protLayerId);

#if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
extern void Xcp_BuildChecksumMainFunction(uint8 protLayerId);
#endif

/* Init functions */
extern void Xcp_InitChecksum(uint8 protLayerId);
extern void Xcp_InitSeedKey(uint8 protLayerId);
extern void Xcp_InitUpload(uint8 protLayerId);
#if(XCP_CALIBRATION_CAL == STD_ON)
extern void Xcp_InitDownload(uint8 protLayerId);
#endif

/* Receive command */
extern void   Xcp_ReceiveCommand(const PduInfoType* XcpPacketPtr, uint8 protLayerId);
extern void   Xcp_Receive(const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId);

#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
extern void   Xcp_ReceiveStim(const PduInfoType* XcpPacketPtr, uint8 protLayerId);
#endif

/* Memory access functions */
#define Xcp_MemCopy32(xDest_pu32, xSrc_pcu32, numBytes_u32)         rba_BswSrv_MemCopy32((xDest_pu32), (xSrc_pcu32), (numBytes_u32))
#define Xcp_MemCopy16(xDest_pu16, xSrc_pcu16, numBytes_u32)         rba_BswSrv_MemCopy16((xDest_pu16), (xSrc_pcu16), (numBytes_u32))
#define Xcp_MemCopy8( xDest_pu8,  xSrc_pcu8,  numBytes_u32)         rba_BswSrv_MemCopy8( (xDest_pu8),  (xSrc_pcu8),  (numBytes_u32))
#define Xcp_MemCopy(  xDest_pv,   xSrc_pcv,   numBytes_u32)   (void)rba_BswSrv_MemCopy(  (xDest_pv),   (xSrc_pcv),   (numBytes_u32))
#define Xcp_MemSet32(xDest_pu32, xPattern_u32, numBytes_u32)        rba_BswSrv_MemSet32((xDest_pu32), (xPattern_u32), (numBytes_u32))
#define Xcp_MemSet16(xDest_pu16, xPattern_u32, numBytes_u32)        rba_BswSrv_MemSet16((xDest_pu16), (xPattern_u32), (numBytes_u32))
#define Xcp_MemSet8( xDest_pu8,  xPattern_u32, numBytes_u32)        rba_BswSrv_MemSet8( (xDest_pu8),  (xPattern_u32), (numBytes_u32))
#define Xcp_MemSet(  xDest_pv,   xPattern_s32, numBytes_u32)  (void)rba_BswSrv_MemSet(  (xDest_pv),   (xPattern_s32), (numBytes_u32))
extern Xcp_ErrorCode Xcp_MemRead(Xcp_AdrPtr AddrPtrDst, uint8 Length, uint8 protLayerId);
#if(XCP_CALIBRATION_CAL == STD_ON)
extern Xcp_ErrorCode Xcp_MemWrite(Xcp_AdrPtrConst AddrPtrSrc, uint8 Length, uint8 protLayerId);
extern void Xcp_MemWriteMainFunction(uint8 protLayerId);
#endif /*XCP_CALIBRATION_CAL == STD_ON*/

#if (XCP_CALIBRATION_CAL == STD_ON || XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
extern Xcp_ErrorCode Xcp_MemWriteProtectionCheck(Xcp_AdrPtrConst Address, uint8 Length);
#endif
extern Xcp_ErrorCode Xcp_MemReadProtectionCheck(Xcp_AdrPtrConst Address, uint8 Length, uint8 protLayerId);
#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"
extern void   Xcp_TxConfirmation(uint8 XcpTransportLayerId);
#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
extern Xcp_EventChannelStatus_t Xcp_StimEvent(uint16 daqNo, uint8 protLayerId);
#endif
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
extern void  Xcp_SendDaq(uint16 daqListNo_u16, uint8 protLayerId);
extern uint8 Xcp_DaqEvent(uint16 daqListNo_u16, uint8 protLayerId);
#endif
#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

/* Queue specific functions */
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
extern void Xcp_CreateQue(Xcp_DaqList_t* DaqListPtr, uint16 Size_u16);
extern void Xcp_InitDaqQueue(uint16 daqListNo_u16, uint8 protLayerId);
#endif
extern void Xcp_QueClearAll(uint8 protLayerId);

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"
extern void Xcp_QueReadNext(Xcp_DaqList_t* DaqListPtr);
#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"
extern void Xcp_QueSetBack(Xcp_DaqList_t* DaqListPtr);
#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"
#endif /* (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON) */

#endif   /* #ifndef _XCP_PRIV_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 2     29.07.2015 BSH4KOR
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
* AR40.18.0.0; 1     15.07.2015 SHO2ABT
*   CSCRM00785144;CSCRM00845976;CSCRM00882544;CSCRM00883951;CSCRM00894500;CSCRM0
*   0909142;CSCRM00909836;CSCRM00909837;CSCRM00934565;CSCRM00935701;CSCRM0094456
*   6;CSCRM00785145;CSCRM00882622;CSCRM00883961;CSCRM00902504;CSCRM00902506;CSCR
*   M00902509;CSCRM00934305;CSCRM00949599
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
* AR40.16.0.0; 1     13.01.2015 BSH4KOR
*   CSCRM00730288	[XCP] XCPonFlexRay - Release artifacts Unit Testing Part 1
*   CSCRM00759210	[XCP] XCPonFlexRay - Release artifacts Unit Testing Part2
*   CSCRM00768133	[XCP] Release artifacts - SIM Test case updation and RTMG
*   CSCRM00768140	[XCP] Release artifacts - Hardware Testing
*   CSCRM00759215	[XCP] XCPonFlexRay - Release artifacts for Detailed design
*   CSCRM00768139	[XCP] Release artifacts - RTRT
*   CSCRM00730655	[XCP] review, test, testplan - Rework aspect files for CAN and
*    SoAd
*   CSCRM00758483	[XCP] XCPonCAN: TxPdu shall support RES_ERR_EV_SERV_DAQ
*   CSCRM00736157	[ComPtc-Xcp][DGS] Dynamical Memory Management ED/PD
*   CSCRM00754497	[XCP] Length check before use of Xcp_MemCopy
*   CSCRM00762644	[ComPtc-Xcp][DGS] Disable STIM and CAL
*   CSCRM00754086	[ComPtc-Xcp][DGS] XCP WriteProtection setting validation in 
*   BCT run
*   CSCRM00754088	[XCP] AEEE support for XcpTimestampUnit and 
*   Xcp_Cfg_Bswmd.arxml
*   CSCRM00770030	[XCP] Use information from BusSM
*   CSCRM00760033	[XCP] Rework DAQ Commands task
*   CSCRM00723536	[ComPtc-Xcp][DGS] Master-Slave for XCP1.2
*   CSCRM00709751	[ComPtc-Xcp][DGS] Use of "Complex Driver" for Can-Transmit 
*   used in XCP
*   CSCRM00756496	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx
*   CSCRM00760035	[XCP] Rework DAQ Commands review and test task
*   CSCRM00757284	[XCP] Rework aspect file SoAd_Xcp_Aspects.ext
*   CSCRM00763296	[XCP] Command: GET_DAQ_LIST_MODE task
*   CSCRM00763297	[XCP] Command: GET_DAQ_LIST_MODE review and test task
*   CSCRM00740692	[ComPtc-Xcp][DGS] Test, Review Dynamical Memory Management 
*   ED/PD
*   CSCRM00739188	[XCP] A2L file support for extended CAN-ID
*   CSCRM00756497	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx - review 
*   and test task
*   CSCRM00765489	[XCP] test and review: Check SetMTA is sent before MTA is used
*   CSCRM00755778	[XCP] Tests for WRITE_DAQ_MULTIPLE
*   CSCRM00710151	[ComPtc-Xcp][DGS]Review: Use of "Complex Driver" for 
*   Can-Transmit used in XCP
*   CSCRM00730648	[XCP] Release notes must contain visible changes for 
*   integrator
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
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:Xcp_Priv$
**********************************************************************************************************************
</BASDKey>*/
