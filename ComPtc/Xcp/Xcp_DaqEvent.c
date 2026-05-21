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
* $Name______:Xcp_DaqEvent$
* $Variant___:AR40.18.0.0$
* $Revision__:2$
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
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Local function declarations
***************************************************************************************************/
static uint8* Xcp_CopyMeasData(uint16 AbsOdtNum, uint8* dest_pu8, uint32* lastAddressPtr, uint32* lastValuePtr, uint8 protLayerId);
static uint8* Xcp_PutIdField(uint8* dest_pu8, uint16 daqListNo_u16, uint16 AbsOdtNum, uint8 protLayerId);
#if (XCP_TIMESTAMP == STD_ON)
static uint8* Xcp_PutTimestamp(uint8* dest_pu8, uint8 protLayerId);
#endif

/***************************************************************************************************
* Functions
***************************************************************************************************/

/**
****************************************************************************************************
This function processes the DaqList (direction DAQ) by setting the queue destination,
placing IdField and Timestamp and calls the subfunction Xcp_CopyMeasData for each ODT.
\param in     : daqListNo_u16 - daq list number to process
\param in     : protLayerId  - protocol layer id
\return         status bits: \n
                0x01: XCP_STATUSBIT_DAQ_STARTED: always set, because DAQ is being processed \n
                0x02: XCP_STATUSBIT_DAQ_ERR_OVERLOAD: set, when an overload occurs
***************************************************************************************************/
uint8 Xcp_DaqEvent(uint16 daqListNo_u16, uint8 protLayerId)
{
  /* Local variables */
  Xcp_DaqList_t* daqListPtr;
  uint8* dest_pu8;
  uint32 lastAddress;
  uint32 lastValue;
  uint16 WritePos_u16;
  uint16 maxDtoAligned;
  uint16 AbsODTNo_u16;
  uint16 OdtFirst_u16;
  uint8  OdtCnt_u8;
  uint8  retval;

#if (XCP_CAN_DIRECT_TRANSMIT == STD_ON && CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
  uint32  tempval;
  uint32* address;
#endif
  /* when function is called, DAQ was already started */
  retval = XCP_STATUSBIT_DAQ_STARTED;

  /* each ODT buffer shall start at 4 byte aligned address */
  maxDtoAligned = XCP_MAXDTO_4ALIGNED(protLayerId);

  daqListPtr = &(XCP_DAQ(daqListNo_u16, protLayerId));
  /** Start of DAQ_FACTOR_1 Runtime measurement **/
  XCP_RTM(0);
  /* Is the cycle counter equal to prescaler value */
  if(daqListPtr->CycleCnt_u8 == daqListPtr->Prescaler_u8 )
  {
    /* Reset cycle counter */
    daqListPtr->CycleCnt_u8 = 1;

    /* Copy the global ODT values to local variable */
    OdtCnt_u8 = daqListPtr->OdtCnt_u8;
    OdtFirst_u16 = daqListPtr->OdtFirst_u16;

    /* reset last read address/value */
    lastAddress = 0xFFFFFFFFu;
    lastValue = 0xFFFFFFFFu;

    /* fetch write and read position */
    WritePos_u16 = daqListPtr->DaqListQuePos.WritePos_u16;

    /** End of DAQ_FACTOR_1 Runtime measurement **/
    XCP_RTM(1);
    /** Start of ODT_FACTOR_1 Runtime measurement **/
    XCP_RTM(0);
    /* Loop until the last ODT */

    for (AbsODTNo_u16 = OdtFirst_u16; AbsODTNo_u16 < (OdtFirst_u16 + OdtCnt_u8); AbsODTNo_u16++)
    {
      /* check if next item fits into queue */
      if (((WritePos_u16 + 1) % daqListPtr->DaqListQuePos.QueSize_u16) != daqListPtr->DaqListQuePos.ReadPos_u16)
      {
        /* set destination pointer to 4 byte aligned queue buffer */
        dest_pu8 = &(daqListPtr->DaqListQue_p[WritePos_u16 * maxDtoAligned]);
#if (XCP_CAN_DIRECT_TRANSMIT == STD_ON && CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
        /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. address is then used to do an atomic access to 32bit */
        address = (uint32*) (void*)(dest_pu8);
#endif
        /* place identification field inside queue */
        dest_pu8 = Xcp_PutIdField(dest_pu8, daqListNo_u16, AbsODTNo_u16, protLayerId);
#if (XCP_TIMESTAMP == STD_ON)
        /* check if timestamp needs to be put */
        if ( (AbsODTNo_u16 == OdtFirst_u16) && ((daqListPtr->Mode_u8 & XCP_DAQLISTMODE_TIMESTAMP) == XCP_DAQLISTMODE_TIMESTAMP) ) /* only on first ODT and if enabled by master*/
        {
          dest_pu8 = Xcp_PutTimestamp(dest_pu8, protLayerId); /* put the timestamp, store pointer to next available address */
        }
#endif
        /** End of ODT_FACTOR_1 Runtime measurement **/
        XCP_RTM(1);
        /* copy the data to the queue */
        dest_pu8 = Xcp_CopyMeasData(AbsODTNo_u16, dest_pu8, &lastAddress, &lastValue, protLayerId);
#if (XCP_CAN_DIRECT_TRANSMIT == STD_ON && CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
        /* swap endianness in CAN packets */
        if (daqListPtr->XcpTxPduId != XCP_PDU_ID_UNKNOWN)
        {
          /* MR12 RULE 11.4, 11.6 VIOLATION: Cast from pointer to uint32 is OK as the addresses are 32bit long */
          while ( ((uint32) address) < (((uint32) dest_pu8)))
          {
            /* store content temporarily */
            tempval = *address;
            /* change endianness of each byte for faster transmission */
            *address = (tempval << 24u) | ((tempval & 0xFF00u) << 8u) | ((tempval >> 8u) & 0xFF00u) | (tempval >> 24u);
            /* increase address */
            address++;
          }
        }
#endif
        /** Start of ODT_FACTOR_1 Runtime measurement **/
        XCP_RTM(1);
        /* Check if was the end of the queue */
        if (WritePos_u16 == (daqListPtr->DaqListQuePos.QueSize_u16 - 1))
        {
          /* end of the Queue is reached, wrap around */
            WritePos_u16 = 0;
        }
        else
        {
          /* increment index to the next available buffer */
          WritePos_u16++;
        }
      }
      else
      {
        /* overload detected */
        /* no further processing in this event, return overload */
        retval = (XCP_STATUSBIT_DAQ_STARTED|XCP_STATUSBIT_DAQ_ERR_OVERLOAD);
        /** End of DAQ_FACTOR_1 Runtime measurement **/
        XCP_RTM(1);
        break;
      }
    } /* Loop until the last ODT */
    /** Start of DAQ_FACTOR_2 Runtime measurement **/
    XCP_RTM(0);

    /* check if overload occurred */
    if ((retval & XCP_STATUSBIT_DAQ_ERR_OVERLOAD) == 0u)
    {
      /* update the write position of the DAQ queue */
      daqListPtr->DaqListQuePos.WritePos_u16 = WritePos_u16;
      /* transmit first packet */
      Xcp_SendDaq(daqListNo_u16, protLayerId);
    }
    else
    {
      /* overload detected */
#if (XCP_DAQ_OVERLOAD_INDICATION_PID_ENABLED == STD_ON)
      Xcp_NoInit[protLayerId].DaqConfig.OverloadOccurred_b = TRUE;
#endif
      if (Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].OverloadType_en == XCP_DAQ_OVERLOAD_INDICATION_EVENT)
      {
        /* local variables only needed here */
        Xcp_Cto8_t XcpEvPacket;
#if (XCP_DAQ_OVERLOAD_DEBUG_EVENT == STD_ON)
        Xcp_EvDebugOverload_t* EvPtr;
        /* initialize overload debug event packet */
        XcpEvPacket.Length_u32 = XCP_EV_DEBUG_OVERLOAD_LENGTH;
        /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
        EvPtr = (Xcp_EvDebugOverload_t*) (void*) XcpEvPacket.Buffer_au8;
        EvPtr->DaqListNum_u16 = daqListNo_u16;
#else /* (XCP_DAQ_OVERLOAD_DEBUG_EVENT == STD_ON) */
        Xcp_Ev_t*  EvPtr;
        /* initialize event packet */
        XcpEvPacket.Length_u32 = XCP_EV_LENGTH;
        /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
        EvPtr = (Xcp_Ev_t*) (void*) XcpEvPacket.Buffer_au8;
#endif /* (XCP_DAQ_OVERLOAD_DEBUG_EVENT == STD_ON) */

        /* send Event if configured for this transport layer */
        EvPtr->PacketId_u8 = XCP_PACKET_ID_EV;
        EvPtr->EventCode_u8 = XCP_EV_DAQ_OVERLOAD;
        Xcp_SendEv(&XcpEvPacket, protLayerId);
      }
    }
    /** End of DAQ_FACTOR_2 Runtime measurement **/
    XCP_RTM(1);
  }
  else
  {
      /* Increment cycle counter */
      daqListPtr->CycleCnt_u8++;
  }
  return retval;
}


/**
****************************************************************************************************
This function processes each OdtEntry in the given ODT placing the measurement variables into the queue.
\param in     : AbsOdtNum       - absolute ODT number
\param in     : dest_pu8        - pointer to destination
\param in     : lastAddressPtr  - pointer to last address that has been read
\param in     : lastValuePtr    - pointer to last value of that address
\param in     : protLayerId     - protocol layer id
\return         pointer to destination after inserted data
***************************************************************************************************/
static uint8* Xcp_CopyMeasData(uint16 AbsOdtNum, uint8* dest_pu8, uint32* lastAddressPtr, uint32* lastValuePtr, uint8 protLayerId)
{
  /* Local variables */
  uint32 lastReadAddress;
  uint32 lastReadValue;
  const Xcp_AdrPtr* OdtEntryAdrPtr;
  const uint8* OdtEntrySizePtr;
  uint8_least  OdtEntryCnt;
  uint32 address;
  uint8  numBytesToReadAtAddress;
  sint8  index;

  /* Copy last read address and value to local variable for faster access */
  lastReadAddress = *lastAddressPtr;
  lastReadValue   = *lastValuePtr;
  address         = lastReadAddress;

  /* Initialize local pointer to OdtEntryAdr and OdtEntrySize for first OdtEntry of this ODT */
  OdtEntryAdrPtr  = &XCP_ODTENTRY_ADR(XCP_ODT_ODTENTRYFIRST(AbsOdtNum, protLayerId), protLayerId);
  OdtEntrySizePtr = &XCP_ODTENTRY_SIZE(XCP_ODT_ODTENTRYFIRST(AbsOdtNum, protLayerId), protLayerId);

  /* Initialize OdtEntryCnt for first OdtEntry of this ODT */
  OdtEntryCnt = XCP_ODT_ODTENTRYCNT(AbsOdtNum, protLayerId);

  /* loop all OdtEntries for this ODT */
  while(OdtEntryCnt > 0u)
  {
    /** Start of ODT_ENTRY_FACTOR Runtime measurement **/
    XCP_RTM(0);
    /* Get OdtEntryAdr and OdtEntrySize */
    /* MR12 RULE 11.4, 11.6 VIOLATION: The pointer is 4-byte-aligned, so casting is no problem */
    address = (uint32) (*OdtEntryAdrPtr); /* get the value (which is the address) and cast it to uint32 for further operation */
    numBytesToReadAtAddress = *OdtEntrySizePtr;

    if (lastReadAddress != (uint32) (address & (~0x3uL)))
    {
      lastReadAddress = (uint32) (address & (~0x3uL));
      /* MR12 RULE 11.4, 11.6 VIOLATION: The pointer is 4-byte-aligned, so casting is no problem */
      lastReadValue = *((uint32*) lastReadAddress);
    }

    while (TRUE) /* to avoid checking for numBytesToReadAtAddress > 0 twice */
    {
      #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
      {
        /* MR12 RULE 10.8 VIOLATION: cast to signed datatype is not a problem, as only 2 bits of an uint32 are multiplied with 8 -> result < 127 */
        index = (sint8) (8u * (3u - (address & 0x03u)));
        while ((index >= 0) && (numBytesToReadAtAddress > 0))
        {
          /** Start of SIZE_FACTOR_IFX Runtime measurement **/
          XCP_RTM(0);

          *dest_pu8 = (uint8) (lastReadValue >> (uint8) index);
          dest_pu8++;
          /* decrease bytes to copy */
          numBytesToReadAtAddress--;
          /* decrease byte pointer within address */
          index = index - 8;
          /** End of SIZE_FACTOR_IFX Runtime measurement **/
          XCP_RTM(1);
        }
      }
      #else
      {
        /* MR12 RULE 10.8 VIOLATION: cast to signed datatype is not a problem, as only 2 bits of an uint32 are multiplied with 8 -> result < 127 */
        index = (sint8) (8u * ((address & 0x03u)));
        while ((index <= 24) && (numBytesToReadAtAddress > 0))
        {
          /** Start of SIZE_FACTOR_JDP Runtime measurement **/
          XCP_RTM(0);
          *dest_pu8 = (uint8) (lastReadValue >> (uint8) index);
          dest_pu8++;
          /* decrease bytes to copy */
          numBytesToReadAtAddress--;
          /* increase byte pointer within address */
          index = index + 8;
          /** End of SIZE_FACTOR_JDP Runtime measurement **/
          XCP_RTM(1);
        }
      }
      #endif

      if (numBytesToReadAtAddress == 0 ) /* check if no more bytes to read in this OdtEntry */
      {
        /* Increment pointers to next OdtEntry and decrement OdtEntryCnt */
        OdtEntryAdrPtr++;
        OdtEntrySizePtr++;
        OdtEntryCnt--;
        break; /* exit while TRUE */
      }
      else /* OdtEntry is not completed */
      {
        address = (uint32) (address & (~0x3uL)) + 4u; /* increase address to read further bytes */
        /* MR12 RULE 11.4, 11.6 VIOLATION: address is 4-byte-aligned, so cast is not a problem */
        lastReadValue = *((uint32*) (address)); /* fetch the value from the new address */
      } /* continue */
    }

    /** End of ODT_ENTRY_FACTOR Runtime measurement **/
    XCP_RTM(1);
  } /*End of while loop*/

  /* Update last read address and value */
  *lastAddressPtr = (uint32) (address & (~0x3uL));
  *lastValuePtr = lastReadValue;
  return dest_pu8;
}


/**
****************************************************************************************************
This function will write the id field at the given destination. The information, how many
bytes shall be written, will be read out of the protocol layer structure.
\param in     : dest_pu8      - pointer to destination
\param in     : daqListNo_u16 - DaqList
\param in     : AbsOdtNum     - absolute ODT number
\param in     : protLayerId   - protocol layer id
\return         pointer to destination after inserted data
***************************************************************************************************/
static uint8* Xcp_PutIdField(uint8* dest_pu8, uint16 daqListNo_u16, uint16 AbsOdtNum, uint8 protLayerId)
{
#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
  /* Local variables */
  Xcp_IdField_t IdFieldType_en;

  IdFieldType_en = Xcp_NoInit[protLayerId].Session.IdFieldType_en;

  if (IdFieldType_en == XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE)
  {
#endif
    /* when ID Field Type is absolute, AbsOdtNum is smaller than 256 */
    *dest_pu8 = (uint8) AbsOdtNum;
    /* to point to next byte in the buffer */
    dest_pu8++;
#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
  }
  else /* not XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE */
  {
    *dest_pu8 = (uint8) Xcp_Daq_GetRelOdtNum(daqListNo_u16, AbsOdtNum, protLayerId);
    dest_pu8++;

    /* add fill byte only if ID Field Type is word aligned */
    if (IdFieldType_en == XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_WORD_ALIGNED)
    {
      *dest_pu8 = 0; /* fill byte */
      dest_pu8++;
    }
    else
    {
      /* no else */
    }
  #if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
    /* fetch low byte of absolute DaqList number */
    *dest_pu8 = (uint8) (daqListNo_u16 >> 8u);
    dest_pu8++;

    if (IdFieldType_en != XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_BYTE)
    {
      /* fetch high byte of absolute DaqList number */
      *dest_pu8 = (uint8) daqListNo_u16;
      dest_pu8++;
    }
  #else /* CPU_BYTE_ORDER != HIGH_BYTE_FIRST */
    /* fetch low byte of absolute DaqList number */
    *dest_pu8 = (uint8)daqListNo_u16;
    dest_pu8++;

    if (IdFieldType_en != XCP_IDENTIFICATION_FIELD_TYPE_RELATIVE_BYTE)
    {
      /* fetch high byte of absolute DaqList number */
      *dest_pu8 = (uint8)(daqListNo_u16 >> 8u);
      dest_pu8++;
    }
  #endif /* CPU_BYTE_ORDER */
  }
#else
  XCP_PARAM_UNUSED(daqListNo_u16);
  XCP_PARAM_UNUSED(protLayerId);
#endif /* XCP_IDFIELD_OTHER_THAN_ABSOLUTE */

  return dest_pu8;
}


#if (XCP_TIMESTAMP == STD_ON)
/**
****************************************************************************************************
This function will write the actual timestamp at the given destination. The information, how many
bytes shall be written, will be read out of the protocol layer structure.
\param in     : dest_pu8    - pointer to destination
\param in     : protLayerId - protocol layer id
\return         pointer to destination after inserted data
***************************************************************************************************/
static uint8* Xcp_PutTimestamp(uint8* dest_pu8, uint8 protLayerId)
{
  /* Local variables */
  uint32 timestamp;
  sint8  i;

  timestamp = XcpAppl_GetTimestamp(); /* get timestamp */

#if (CPU_BYTE_ORDER == HIGH_BYTE_FIRST)
  for (i = ((uint8) Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].TimestampType_en - 1); i >= 0; i--)
#else /* LOW_BYTE_FIRST */
  for (i = 0; i < (uint8) Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].TimestampType_en; i++)
#endif
  {
    /* put single bytes from timestamp */
    *dest_pu8 = (uint8) (timestamp >> ((uint8)i*8));
    dest_pu8++; /* increment destination pointer */
  }

  return dest_pu8; /* return pointer to next available buffer */
}
#endif


/* ------------------------------------------------------------------------ */
/* End section for code */

#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

#endif

/*<BASDKey>
*********************************************************************************************************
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
* $
*********************************************************************************************************
</BASDKey>*/
