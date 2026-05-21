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
* $Class_____:C$
* $Name______:Xcp_Stim$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"
#include "Xcp_Priv.h"


/***************************************************************************************************
* Variables
***************************************************************************************************/


/***************************************************************************************************
* Functions
***************************************************************************************************/
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

static void Xcp_StoreStim(const PduInfoType* XcpPacketPtr, Xcp_DaqList_t* daqListPtr, uint16 AbsOdtNo, uint8 protLayerId);

/**
****************************************************************************************************
This function stores the Odt into the STIM buffer and updates the buffer information
\param in : XcpPacketPtr  - pointer to Odt data and length
\param in : daqListPtr - pointer to DaqList
\param in : AbsOdtNo      - absolute Odt number
\param in : protLayerId   - protocol layer id
\return     none
***************************************************************************************************/
static void Xcp_StoreStim(const PduInfoType* XcpPacketPtr, Xcp_DaqList_t* daqListPtr, uint16 AbsOdtNo, uint8 protLayerId)
{
  /* local variables */
  uint8* destBufPos_pu8;
  uint16 bytesToCopy;
  uint8  OdtCnt;
  uint8  BufferNumWriteActive;
  uint8  copyOffset;

  /* initialization */
  BufferNumWriteActive = 0xFFu;

#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
  copyOffset = (uint8) Xcp_NoInit[protLayerId].Session.IdFieldType_en;
#else
  copyOffset = (uint8) (XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE);
#endif

  /* if in direction STIM */
  if (  ( (daqListPtr->Mode_u8 & XCP_DAQLISTMODE_DIRECTION_STIM) != 0u )
      /* check if daq config is in right state */
      &&  (Xcp_NoInit[protLayerId].DaqConfig.DaqState_en >= XCP_DAQ_STATE_START_STOP)
      /* check if Odt has the right length */
      && ( XCP_ODT_LENGTH(AbsOdtNo, protLayerId) >= XcpPacketPtr->SduLength )
     )
  {
    /* store stim data into buffer */
    /* substract id field bytes */
    bytesToCopy = XCP_ODT_LENGTH(AbsOdtNo, protLayerId) - copyOffset;
    /* cache into local variables */
    OdtCnt = daqListPtr->OdtCnt_u8;

    /* enter lock to change buffers */
    SchM_Enter_Xcp_BufferAccessActiveNoNest();

    if (AbsOdtNo != daqListPtr->OdtFirst_u16)
    {
      /* fetch active buffer */
      BufferNumWriteActive = daqListPtr->BufferInfo.BufferNumWriteActive_u8;
      daqListPtr->BufferInfo.OdtReceiveCtr_u8++;
      /* exit lock around buffer access */
      SchM_Exit_Xcp_BufferAccessActiveNoNest();
    }
    else /* new loop begins, pid == FirstPID */
    {
      /* local variables needed only here */
      uint8 BufferNumReadActive;
      uint8 BufferNumReadNext;

      BufferNumReadNext   = daqListPtr->BufferInfo.BufferNumReadNext_u8;
      BufferNumReadActive = daqListPtr->BufferInfo.BufferNumReadActive_u8;

      /* find next available buffer to write */
      for (BufferNumWriteActive = 0; BufferNumWriteActive < XCP_ODT_STIM_BUFFER_ELEMENT_SIZE; BufferNumWriteActive++)
      {
        if(   (BufferNumWriteActive != BufferNumReadActive)
           && (BufferNumWriteActive != BufferNumReadNext)
          )
        {
          /* store buffer to use for next receive */
          daqListPtr->BufferInfo.BufferNumWriteActive_u8 = BufferNumWriteActive;
          daqListPtr->BufferInfo.OdtReceiveCtr_u8 = 1;
          break;
        }
      }
#if ( XCP_ODT_STIM_BUFFER_ELEMENT_SIZE < 3u )
     if (  (BufferNumWriteActive >= XCP_ODT_STIM_BUFFER_ELEMENT_SIZE)
        && (BufferNumReadNext != BufferNumReadActive)
        )
     {
       /* no available buffer found, use ReadNext Buffer */
       BufferNumWriteActive = BufferNumReadNext;
       daqListPtr->BufferInfo.BufferNumWriteActive_u8 = BufferNumWriteActive;

  #if ( XCP_ODT_STIM_BUFFER_ELEMENT_SIZE < 2u )
       /* mark ReadNext as invalid */
       daqListPtr->BufferInfo.BufferNumReadNext_u8 = 0xFFu;
       /* for single buffer, no full data set available */
       daqListPtr->BufferInfo.Status_u8 = (uint8) (daqListPtr->BufferInfo.Status_u8 | XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE);
  #else
       /* for double buffer, reuse old buffer for now */
       daqListPtr->BufferInfo.BufferNumReadNext_u8 = BufferNumReadActive;
  #endif
     }
#endif /* ( XCP_ODT_STIM_BUFFER_ELEMENT_SIZE < 3 ) */
      /* exit lock around buffer access */
      SchM_Exit_Xcp_BufferAccessActiveNoNest();
#if (XCP_TIMESTAMP == STD_ON)
      if((daqListPtr->Mode_u8 & XCP_DAQLISTMODE_TIMESTAMP) != 0u)
      {
        uint8 timestampBytes = (uint8) (Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].TimestampType_en);

        /* substract timestamp bytes, because we are in 1st ODT and timestamp is enabled */
        bytesToCopy = bytesToCopy - timestampBytes;
        /* add timestamp to offset */
        copyOffset = copyOffset + timestampBytes;
      }
#endif
    }

    if (BufferNumWriteActive < XCP_ODT_STIM_BUFFER_ELEMENT_SIZE)
    {
      /* store the received data */
      /* calculate the destination buffer position */
      destBufPos_pu8 = &(daqListPtr->DaqListQue_p[ XCP_MAXDTO_4ALIGNED(protLayerId) * ( ((BufferNumWriteActive * OdtCnt) + AbsOdtNo) - daqListPtr->OdtFirst_u16) ]);
      /* store into buffer, only copy expected length */
      Xcp_MemCopy( destBufPos_pu8, &(XcpPacketPtr->SduDataPtr[copyOffset]), bytesToCopy );

      /* check if all Odts have been received */
      if (daqListPtr->BufferInfo.OdtReceiveCtr_u8 == OdtCnt)
      {
        /* enter lock to change buffers */
        SchM_Enter_Xcp_BufferAccessActiveNoNest();

        /* set buffer to read for next eventchannel */
        daqListPtr->BufferInfo.BufferNumReadNext_u8 = BufferNumWriteActive;
        daqListPtr->BufferInfo.BufferNumWriteActive_u8 = 0xFFu;

        /* increase number of complete stim buffers received */
        if (daqListPtr->BufferInfo.CntStimReceived_u8 < 0xFE)
        {
          daqListPtr->BufferInfo.CntStimReceived_u8++;
        }

        daqListPtr->BufferInfo.Status_u8 = (daqListPtr->BufferInfo.Status_u8 & (uint8) (~XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE));

        daqListPtr->BufferInfo.OdtReceiveCtr_u8 = 0;

        /* exit lock around buffer access */
        SchM_Exit_Xcp_BufferAccessActiveNoNest();
      }
    }
    else /* if (BufferNumWriteActive_u8 < XCP_ODT_STIM_BUFFER_ELEMENT_SIZE) */
    {
      /* do not process any further */
      /* enter lock to change buffers */
      SchM_Enter_Xcp_BufferAccessActiveNoNest();

      daqListPtr->BufferInfo.OdtReceiveCtr_u8 = 0;

      /* exit lock around buffer access */
      SchM_Exit_Xcp_BufferAccessActiveNoNest();
      XCP_DET_REPORT_ERROR_NO_RET(XCP_STIM_SID, XCP_E_NO_BUF_AVAIL);
    }
  }
  else /* not (XCP_DAQLISTMODE_RUNNING|XCP_DAQLISTMODE_DIRECTION_STIM) or wrong length */
  {
    /* received STIM packets for DAQ not in STIM mode, not started yet, or pdu length is wrong */
    XCP_DET_REPORT_ERROR_NO_RET(XCP_STIM_SID, XCP_E_STIM_PACKET_NOK);
  }
}


/**
****************************************************************************************************
This function finds out the daq list number and Odt number of given STIM packet and calls Xcp_StoreStim
\param in : XcpPacketPtr - pointer to xcp packet data and length
\param in : protLayerId  - protocol layer id
\return     none
***************************************************************************************************/
void Xcp_ReceiveStim(const PduInfoType* XcpPacketPtr, uint8 protLayerId)
{
  /* Local variables */
  Xcp_DaqList_t* daqListPtr;
  uint16_least daqNo;
  uint16 CntDAQListsAvailable_u16;
  uint16 AbsOdtNo;
  uint8  pid;
  uint8  FirstPID;

  /* Initialization */
  pid = XcpPacketPtr->SduDataPtr[0];
  FirstPID = 0;
  daqListPtr = NULL_PTR;

#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
  {
    Xcp_IdField_t IdFieldType;
    IdFieldType = Xcp_NoInit[protLayerId].Session.IdFieldType_en;

    if (IdFieldType == XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE)
    {
#endif
      /* ID Field Type == Absolute */
      AbsOdtNo = pid;
      CntDAQListsAvailable_u16 = Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16;
      /* find daq containing this pid */
      for (daqNo = 0; daqNo < CntDAQListsAvailable_u16; daqNo++)
      {
        daqListPtr = &(XCP_DAQ(daqNo, protLayerId));
        FirstPID = (uint8) daqListPtr->OdtFirst_u16; /* absolute ID Field is smaller than 256 */
        if (   (pid >= FirstPID)
            && (pid < (FirstPID + daqListPtr->OdtCnt_u8))
           )
        {
          /* found the right daq */
          break;
        }
      }
      /* check, if end of loop has been reached without finding DAQ */
      if ( daqNo == CntDAQListsAvailable_u16 )
      {
        /* no corresponding daq found */
        XCP_DET_REPORT_ERROR_NO_RET(XCP_STIM_SID, XCP_E_STIM_PACKET_NOK);
      }

#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
    }
    else if (IdFieldType == XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_BYTE)
    {
      daqListPtr = &(XCP_DAQ(XcpPacketPtr->SduDataPtr[1], protLayerId));
      AbsOdtNo = daqListPtr->OdtFirst_u16 + pid;
    }
    else if (IdFieldType == XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_WORD)
    {
  #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
      daqNo = (XcpPacketPtr->SduDataPtr[1]) | ((uint16_least)(XcpPacketPtr->SduDataPtr[2]) << 8u);
  #else /* CPU_BYTE_ORDER != HIGH_BYTE_FIRST */
      daqNo = (XcpPacketPtr->SduDataPtr[2]) | ((uint16_least)(XcpPacketPtr->SduDataPtr[1]) << 8u);
  #endif
      daqListPtr = &(XCP_DAQ(daqNo, protLayerId));
      AbsOdtNo = daqListPtr->OdtFirst_u16 + pid;
    }
    else /* IdFieldType_en == XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_WORD_ALIGNED */
    {
  #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
      daqNo = (XcpPacketPtr->SduDataPtr[2]) | ((uint16_least)(XcpPacketPtr->SduDataPtr[3]) << 8u);
  #else /* CPU_BYTE_ORDER != HIGH_BYTE_FIRST */
      daqNo = (XcpPacketPtr->SduDataPtr[3]) | ((uint16_least)(XcpPacketPtr->SduDataPtr[2]) << 8u);
  #endif
      daqListPtr = &(XCP_DAQ(daqNo, protLayerId));
      AbsOdtNo = daqListPtr->OdtFirst_u16 + pid;
    }
  }
#endif

  if (daqListPtr != NULL_PTR)
  {
    /* corresponding daq was found, process received stim packet*/
    Xcp_StoreStim(XcpPacketPtr, daqListPtr, AbsOdtNo, protLayerId);
  }
  else /* daqListPtr != NULL_PTR */
  {
    /* daq list could not be determined */
    XCP_DET_REPORT_ERROR_NO_RET(XCP_STIM_SID, XCP_E_STIM_PACKET_NOK);
  }
}


#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function stimulates the data by copying the data from the buffer into ecu memory
\param in     : daqNo       - daq list number
\param in     : protLayerId - protocol layer id
\return         Xcp_EventChannelStatus_t: \n
                status_u8: status bits for stim: \n
                -0x10: XCP_STATUSBIT_STIM_STARTED: set, when STIM is being processed \n
                -0x20: XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE: set, when STIM does not have complete set of data \n
                numOfReceivedStimdata_u8: counter, how many complete sets of STIM data have been received
***************************************************************************************************/
Xcp_EventChannelStatus_t Xcp_StimEvent(uint16 daqNo, uint8 protLayerId)
{
  /* Local variables */
  Xcp_DaqList_t*    daqListPtr;
  const Xcp_AdrPtr* OdtEntryAdrPtr;
  const uint8*      OdtEntrySizePtr;
  uint8             OdtEntrySize;
  const uint8*      source_pu8;
  Xcp_EventChannelStatus_t RetSt;
  uint16 maxDtoAligned;
  uint16 OdtFirst;
  uint16_least AbsOdt_i;
  uint16_least OdtEntry_i;
  uint16 OdtEntryMax;
  uint8  OdtCnt;
  uint8  readBufferActive;

  daqListPtr = &(XCP_DAQ(daqNo, protLayerId));
  RetSt.reserved_u16 = 0;

  /* enter lock around buffer access */
  SchM_Enter_Xcp_BufferAccessActiveNoNest();
  /* store status */
  RetSt.status_u8 = daqListPtr->BufferInfo.Status_u8;
  /* store received stim counter */
  RetSt.numOfReceivedStimdata_u8 = daqListPtr->BufferInfo.CntStimReceived_u8;

  /* check, if a complete data set has been received */
  if ((RetSt.status_u8 & XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE) == 0u)
  {
    readBufferActive = daqListPtr->BufferInfo.BufferNumReadNext_u8;
    /* set active buffer */
    daqListPtr->BufferInfo.BufferNumReadActive_u8 = readBufferActive;
    /* reset receive counter */
    daqListPtr->BufferInfo.CntStimReceived_u8 = 0;

    /* exit lock around buffer access */
    SchM_Exit_Xcp_BufferAccessActiveNoNest();

    /* get data into local variables for fast access */
    OdtFirst = daqListPtr->OdtFirst_u16;
    OdtCnt   = daqListPtr->OdtCnt_u8;
    maxDtoAligned = XCP_MAXDTO_4ALIGNED(protLayerId);

    /*--------------------------------------------------------------------------------------------------
      Main loop for STIM
    --------------------------------------------------------------------------------------------------*/
    /* loop all Odts */
    for (AbsOdt_i = OdtFirst; AbsOdt_i < (OdtFirst + OdtCnt); AbsOdt_i++)
    {
      OdtEntry_i = XCP_ODT_ODTENTRYFIRST(AbsOdt_i, protLayerId);
      /* Initialize local pointer to OdtEntryAdr and OdtEntrySize for first OdtEntry of this ODT */
      OdtEntryAdrPtr  = &XCP_ODTENTRY_ADR(OdtEntry_i, protLayerId);
      OdtEntrySizePtr = &XCP_ODTENTRY_SIZE(OdtEntry_i, protLayerId);

      /* Get pointer to STIM buffer */
      source_pu8 = &(daqListPtr->DaqListQue_p[ maxDtoAligned * ( ((readBufferActive * OdtCnt) + AbsOdt_i) - OdtFirst) ]);

      /* Fetch number of OdtEntries for this Odt */
      OdtEntryMax = XCP_ODT_ENTRYMAX(AbsOdt_i, protLayerId);

      /* loop all OdtEntries for this Odt */
      for (/* OdtEntry_i already initialized */; OdtEntry_i < OdtEntryMax; OdtEntry_i++)
      {
        /* Local copy of OdtEntrySize for faster access */
        OdtEntrySize = *OdtEntrySizePtr;
        /* copy the STIM data */
        Xcp_MemCopy( (*OdtEntryAdrPtr), source_pu8, OdtEntrySize);
        /* increment source pointer */
        source_pu8 = source_pu8 + OdtEntrySize;
        /* Increment pointers to next OdtEntry */
        OdtEntryAdrPtr++;
        OdtEntrySizePtr++;
      }
    }

    /* enter lock around buffer access */
    SchM_Enter_Xcp_BufferAccessActiveNoNest();
    /* reset read active Buffer */
    daqListPtr->BufferInfo.BufferNumReadActive_u8 = 0xFFu;
    /* exit lock around buffer access */
    SchM_Exit_Xcp_BufferAccessActiveNoNest();

#if (XCP_EV_STIM_TIMEOUT_ENABLED == STD_ON)
    /* if no fresh data has been received */
    if (RetSt.numOfReceivedStimdata_u8 == 0u)
    {
      /* local variables only needed here */
      Xcp_Cto8_t XcpEvPacket;
      Xcp_EvStimTimeout_t* EvPtr;

      /* initialize event packet */
      XcpEvPacket.Length_u32 = XCP_EV_STIM_TIMEOUT_LENGTH;
      EvPtr = (Xcp_EvStimTimeout_t*) (void*) XcpEvPacket.Buffer_au8;

      /* prepare timeout event */
      EvPtr->PacketId_u8  = XCP_PACKET_ID_EV;
      EvPtr->EventCode_u8 = XCP_EV_STIM_TIMEOUT;
      EvPtr->InfoType_u8  = XCP_EV_STIM_TIMEOUT_INFOTYPE_DAQLISTNO;
      EvPtr->Reserved_u8  = 0;
      EvPtr->Number_u16   = daqNo;

      /* send out event */
      Xcp_SendEv(&XcpEvPacket, protLayerId);
    }
#endif
  }
  else
  {
    /* no complete stim dataset received */
    /* exit lock around buffer access */
    SchM_Exit_Xcp_BufferAccessActiveNoNest();
  }
  return RetSt;
}


#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

#endif /* XCP_SYNCHRONOUS_DATA_STIMULATION_STIM */

/*<BASDKey>
*********************************************************************************************************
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
*********************************************************************************************************
</BASDKey>*/
