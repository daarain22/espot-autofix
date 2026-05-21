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
* $Name______:Xcp_Utils$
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


/***************************************************************************************************
* Functions
***************************************************************************************************/
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Function reads data at the requested address with requested length based on the Protocol layer
\param in     : AddrPtrDst   - destination pointer
\param in     : Length       - length of the data to read
\param in     : protLayerId  - protocol layer id
\return         XCP_NO_ERROR           - Reading successful \n
                XCP_ERR_ACCESS_DENIED  - Source or destination is in restricted memory area \n
                XCP_ERR_PAGE_NOT_VALID - Calibration page is not valid
***************************************************************************************************/
Xcp_ErrorCode Xcp_MemRead(Xcp_AdrPtr AddrPtrDst, uint8 Length, uint8 protLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;

  if (XCP_MTA(protLayerId) != NULL_PTR)
  {
    /* Check source memory protection */
    Error = Xcp_MemReadProtectionCheck(XCP_MTA(protLayerId), Length, protLayerId);

    /*  XCP_NO_ACCESS_HIDE */
    if (Error == XCP_NO_ACCESS_HIDE)
    {
      /* Fill destination buffer with zeroes */
      Xcp_MemSet(AddrPtrDst, 0, Length);

      /* Set error code to OK */
      Error = XCP_NO_ERROR;
    }
    else if (Error == XCP_NO_ERROR)
    {
#if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
      /* Copy data with application function */
      Error = XcpAppl_MemRead(AddrPtrDst, XCP_MTA(protLayerId), Length, protLayerId);
#else
      /* Copy data with internal function */
      Xcp_MemCopy(AddrPtrDst, XCP_MTA(protLayerId), Length);
      Error = XCP_NO_ERROR;
#endif

      /* Check if success */
      if (Error == XCP_NO_ERROR)
      {
        /* Update MTA pointer */
        XCP_MTA(protLayerId) += Length;
      }
    }
    else
    {
      /* to remove misra warning */
    }
  }
  else /* XCP_MTA(protLayerId) != NULL_PTR */
  {
    Error = XCP_ERR_ACCESS_DENIED;
  }
  return(Error);
}

#if(XCP_CALIBRATION_CAL == STD_ON)

/**
****************************************************************************************************
Function writes data at the requested address with requested length based on the Protocol layer
\param in     : AddrPtrDst   - destination pointer
\param in     : Length       - length of the data to write
\param in     : protLayerId  - protocol layer id
\return         XCP_NO_ERROR           - Reading successful \n
                XCP_ERR_ACCESS_DENIED  - Source or destination is in restricted memory area \n
                XCP_ERR_PAGE_NOT_VALID - Calibration page is not valid\n
                XCP_ERR_WRITE_PROTECTED- Destination is write protected
***************************************************************************************************/
Xcp_ErrorCode Xcp_MemWrite(Xcp_AdrPtrConst AddrPtrSrc, uint8 Length, uint8 protLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;

  if (XCP_MTA(protLayerId) != NULL_PTR)
  {
    Error = Xcp_MemWriteProtectionCheck(XCP_MTA(protLayerId), Length);

    if (Error == XCP_NO_ERROR)
    {
#if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
      /* Check if data should be copied to global buffer */
      if (Xcp_Cleared[protLayerId].Mem.DownloadBuffer_au8 != AddrPtrSrc)
      {
        /* Copy data to global buffer. XcpAppl_MemWrite might not work with local variable. */
        Xcp_MemCopy(Xcp_Cleared[protLayerId].Mem.DownloadBuffer_au8, AddrPtrSrc, Length);
      }
      /* Write data with application function */
      Error = XcpAppl_MemWrite(XCP_MTA(protLayerId), Xcp_Cleared[protLayerId].Mem.DownloadBuffer_au8, Length, protLayerId);

      /* Check if success */
      if (Error == XCP_NO_ERROR)
      {
        /* Update MTA pointer */
        XCP_MTA(protLayerId) += Length;
      }
      else if (Error == XCP_NO_RESPONSE)
      {
        /* Set Download size to trigger Xcp_MemWriteMainFunction */
        Xcp_Cleared[protLayerId].Mem.DownloadSize_u8 = Length;
      }
      else
      {
        /* other errors are sent out directly */
      }
#else
      /* Lock interrupts */
      SchM_Enter_Xcp_DownloadNoNest();

      /* Copy data with internal function */
      Xcp_MemCopy(XCP_MTA(protLayerId), AddrPtrSrc, Length);

      /* Unlock interrupts */
      SchM_Exit_Xcp_DownloadNoNest();

      /* Update MTA pointer */
      XCP_MTA(protLayerId) += Length;

      Error = XCP_NO_ERROR;
#endif
    }
  }
  else /* XCP_MTA(protLayerId) != NULL_PTR */
  {
    Error = XCP_ERR_WRITE_PROTECTED;
  }
  return(Error);
}

/**
****************************************************************************************************
Background process of WriteMTA for the requested Protocol layer
\param in     : protLayerId - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_MemWriteMainFunction(uint8 protLayerId)
{
#if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
  /* check if download request exist */
  if (Xcp_Cleared[protLayerId].Mem.DownloadSize_u8 > 0)
  {
    /* Local variables */
    Xcp_ErrorCode Error;

    /* Call application function */
    Error = XcpAppl_MemWriteMainFunction(protLayerId);

    if (Error == XCP_NO_ERROR)
    {
      /* Update MTA pointer */
      XCP_MTA(protLayerId) += Xcp_Cleared[protLayerId].Mem.DownloadSize_u8;

      /* Clear download size */
      Xcp_Cleared[protLayerId].Mem.DownloadSize_u8 = 0;
    }

    /* Send response */
    Xcp_DownloadRes(Error, protLayerId);
  }
#else
  XCP_PARAM_UNUSED(protLayerId);
#endif /* #if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON) */
}

#endif /* #if(XCP_CALIBRATION_CAL == STD_ON) */


#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
/**
****************************************************************************************************
This function calculates the memory consumption of the daq config.
\param in     : AddDaqList - number of DaqList to add for memory calculation
\param in     : AddOdt - number of Odt to add for memory calculation
\param in     : AddOdtEntry - number of OdtEntry to add for memory calculation
\param in     : protLayerId - protocol layer id
\return         bytes required for daq configuration
***************************************************************************************************/
uint32 Xcp_DaqRamCalc(uint16 AddDaqList, uint8 AddOdt, uint8 AddOdtEntry, uint8 protLayerId)
{
  /* Local variables */
  Xcp_DaqConfig_t* DaqConfig;
  uint32  memReq;
  uint32  DaqListCntNew_u32;
  uint32  OdtCntNew_u32;
  uint32  OdtEntryCntNew_u32;

  /* initialization */
  DaqConfig = &Xcp_NoInit[protLayerId].DaqConfig;

  DaqListCntNew_u32  = DaqConfig->DaqListCnt_u16  + AddDaqList;
  OdtCntNew_u32      = DaqConfig->OdtCnt_u16      + AddOdt;
  OdtEntryCntNew_u32 = DaqConfig->OdtEntryCnt_u16 + AddOdtEntry;

  /* check if all (new) values are within limits */
  if ( (DaqListCntNew_u32  > XCP_MAX_DAQ)
    || (OdtCntNew_u32      > XCP_MAX_ODT)
    || (OdtEntryCntNew_u32 > XCP_MAX_ODTENTRY)
    || (Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 == NULL_PTR)
     )
  {
    /* to prevent counter overflow, force memory overflow error */
    memReq = 0xFFFFFFFFu;
  }
  else
  {
    /*--------------------------------------------------------------------------------------------------
      DAQ memory requirement
    --------------------------------------------------------------------------------------------------*/
    memReq = DaqListCntNew_u32 * XCP_SIZEOF_DAQ; /* memory consumption of each DAQ */

    /* take over daqlist pointer from dynamic ram pointer */
    /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. No other possibility to assign the pointer to the other pointer */
    DaqConfig->DaqList_p = (Xcp_DaqList_t*) (void*) Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8;

    /*--------------------------------------------------------------------------------------------------
      ODT pointer and memory requirement
    --------------------------------------------------------------------------------------------------*/
    /* MR12 RULE 11.4, 11.5, 11.6 VIOLATION: We want to have a pointer to a 2-byte-aligned address at/after the given element (address), hence casting is necessary */
    DaqConfig->Odt_p = (Xcp_Odt_t*) (void*)(XCP_2BYTE_ALIGN((uint32)&DaqConfig->DaqList_p[DaqListCntNew_u32]));
    memReq = XCP_2BYTE_ALIGN(memReq); /* should make no difference, because daqlists are 4 byte aligned */
    memReq += (OdtCntNew_u32 * XCP_SIZEOF_ODT); /* memory consumption of each ODT */


    /*--------------------------------------------------------------------------------------------------
      ODT Entry address and size pointer and memory requirement
    --------------------------------------------------------------------------------------------------*/
    /* MR12 RULE 11.4, 11.5, 11.6 VIOLATION: We want to have a pointer to a 2-byte-aligned address at/after the given element (address), hence casting is necessary */
    DaqConfig->OdtEntryAdr_p  = (Xcp_AdrPtr*) (void*)(XCP_4BYTE_ALIGN((uint32)&DaqConfig->Odt_p[OdtCntNew_u32]));
    /* MR12 RULE 11.5 VIOLATION: No problem with alignment as an OdtEntry is 1 byte */
    DaqConfig->OdtEntrySize_p = (uint8*) (void*)(&DaqConfig->OdtEntryAdr_p[OdtEntryCntNew_u32]);

    memReq = XCP_4BYTE_ALIGN(memReq); /* 0 or 2 bytes alignment */
    memReq += (OdtEntryCntNew_u32 * XCP_SIZEOF_ODT_ENTRY); /* 5 Bytes = 4 Bytes Address + 1 Byte Size per ODT Entry */


    /*--------------------------------------------------------------------------------------------------
      Priority List pointer and memory requirement
    --------------------------------------------------------------------------------------------------*/
    /* MR12 RULE 11.4, 11.5, 11.6 VIOLATION: We want to have a pointer to a 2-byte-aligned address at/after the given element (address), hence casting is necessary */
    DaqConfig->PriorityList_p = (uint16*) (void*)(XCP_2BYTE_ALIGN((uint32)&DaqConfig->OdtEntrySize_p[OdtEntryCntNew_u32]));

    memReq = XCP_2BYTE_ALIGN(memReq); /* 0 or 1 byte alignment needed */
    memReq += (DaqListCntNew_u32 * sizeof(DaqConfig->DaqListCnt_u16)); /* 2 Bytes per configured DaqList (although STIM DAQs do not need an entry) */


    /*--------------------------------------------------------------------------------------------------
     Queue pointer and memory requirement
    --------------------------------------------------------------------------------------------------*/

    /* MR12 RULE 11.4, 11.5, 11.6 VIOLATION: We want to have a pointer to a 4-byte-aligned address at/after the given element (address), hence casting is necessary */
    DaqConfig->DaqQue_p = (uint8*) (void*)(XCP_4BYTE_ALIGN((uint32)&DaqConfig->PriorityList_p[DaqListCntNew_u32]));

    memReq = XCP_4BYTE_ALIGN(memReq); /* 0 or 2 bytes alignment */
    memReq += Xcp_DaqQueRamCalc(AddOdt, FALSE, protLayerId);
  }

  return memReq;
}


/**
****************************************************************************************************
This function calculates the memory consumption of the daq queue and initializes the queue pointers.
\param in     : AddOdt - number of Odt to add for memory calculation
\param in     : setQuePointers - TRUE: Queue pointers are set, FALSE: only memory calculation
\param in     : protLayerId - protocol layer id
\return         uint32 bytes required for daqlist queue
***************************************************************************************************/
uint32 Xcp_DaqQueRamCalc(uint8 AddOdt, boolean setQuePointers, uint8 protLayerId)
{
    /* Local variables */
    Xcp_DaqList_t *daqListPtr;
    uint32 MemReq;
    uint16_least DAQListNo;
    uint16 OdtElementsInQue;
    uint8  Odts;

    /* initialization */
    MemReq = 0;

    /* Loop through all DaqList */
    for (DAQListNo = 0; DAQListNo < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16; DAQListNo++)
    {
      daqListPtr = &(XCP_DAQ(DAQListNo, protLayerId));
      if (setQuePointers == TRUE)
      {
        /* alloc Buffer */
        daqListPtr->DaqListQue_p = &(Xcp_NoInit[protLayerId].DaqConfig.DaqQue_p[MemReq]);
      }

      /* fetch the numbers of ODTs in this daqlist */
      Odts = daqListPtr->OdtCnt_u8;

      if (Odts == 0)
      {
        /* first daqlist with no odts, assume odts are added to this daqlist */
        Odts = AddOdt;
        /* reset AddOdt to avoid multiple counting */
        AddOdt = 0;
      }
      /* calc the memory needed */
  #if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
      if ( (daqListPtr->Mode_u8 & XCP_DAQLISTMODE_DIRECTION_STIM) != 0u)
      {
        MemReq += (Odts * XCP_MAXDTO_4ALIGNED(protLayerId) * XCP_ODT_STIM_BUFFER_ELEMENT_SIZE);
      }
      else
  #endif
      {
        OdtElementsInQue = (uint16) Xcp_Daq_OdtElementsInDaqQue(Odts); /*PRQA S 4119*/ /* Cast from float to uint32: rounding is intended */
        MemReq += (OdtElementsInQue * XCP_MAXDTO_4ALIGNED(protLayerId));

        if (setQuePointers == TRUE)
        {
          /* Initialize the DAQ Queue */
          Xcp_CreateQue(daqListPtr, OdtElementsInQue);
        }
      }
      /* alignment for next item */
      MemReq = XCP_4BYTE_ALIGN(MemReq);

    } /* end of loop through DAQs */

    return MemReq;
}


/**
****************************************************************************************************
This function checks the memory consumption of the daq config. If it fits into the reserved
memory, it will give a positive return value.
\param in     : AddDaqList - number of DaqList to add for memory calculation
\param in     : AddOdt - number of Odt to add for memory calculation
\param in     : AddOdtEntry - number of OdtEntry to add for memory calculation
\param in     : protLayerId - protocol layer id
\return         TRUE: memory is sufficient
***************************************************************************************************/
boolean Xcp_DaqRamCheck(uint16 AddDaqList, uint8 AddOdt, uint8 AddOdtEntry, uint8 protLayerId)
{
  /* Local variables */
  boolean retval;

  /* initialization */
  retval = FALSE;

  if (Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32 >= Xcp_DaqRamCalc(AddDaqList, AddOdt, AddOdtEntry, protLayerId))
  {
    retval = TRUE;
  }
  return retval;
}
#endif

#if (XCP_CALIBRATION_CAL == STD_ON || XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)

/**
****************************************************************************************************
Function checks the write destination lies within xcp boundaries or not
\param in     : Address  - destination pointer
\param in     : Length   - length of the data to check write access
\return         XCP_NO_ERROR           - Reading successful \n
                XCP_ERR_ACCESS_DENIED  - Source or destination is in restricted memory area \n
                XCP_ERR_PAGE_NOT_VALID - Calibration page is not valid
***************************************************************************************************/
Xcp_ErrorCode Xcp_MemWriteProtectionCheck(Xcp_AdrPtrConst Address, uint8 Length)
{

  Xcp_ErrorCode Error;
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  uint8_least i;
#endif

  /* initialization */
  Error = XCP_NO_ERROR;

  /* If address lies with in static xcp memory Access denied error */
  /* MR12 RULE 11.3 VIOLATION: The pointer cast is required to be able to compare the addresses (targets) of the pointers - no problem when casting to uint8* */
  if ( (((Address + Length) > (Xcp_AdrPtr)&Xcp_NoInit[0])    && (Address < ((Xcp_AdrPtr)&Xcp_NoInit[0]      + (sizeof(Xcp_NoInit_t) * XCP_PL_IDS))))
    /* MR12 RULE 11.3 VIOLATION: The pointer cast is required to be able to compare the addresses (targets) of the pointers - no problem when casting to uint8* */
    || (((Address + Length) > (Xcp_AdrPtr)&Xcp_GlobalNoInit) && (Address < ((Xcp_AdrPtr)&Xcp_GlobalNoInit   + (sizeof(Xcp_GlobalNoInit_t)))))
    /* MR12 RULE 11.3 VIOLATION: The pointer cast is required to be able to compare the addresses (targets) of the pointers - no problem when casting to uint8* */
    || (((Address + Length) > (Xcp_AdrPtr)&Xcp_Cleared[0])   && (Address < ((Xcp_AdrPtr)&Xcp_Cleared[0]     + (sizeof(Xcp_Cleared_t) * XCP_PL_IDS))))
    )
  {
    Error = XCP_ERR_ACCESS_DENIED;
  }
  else
  {
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
    for (i = 0; i < XCP_PL_IDS; i++)
    {
      /* check if address lies within the dynamic memory of any protocol layer */
      if ( ((Address + Length) > (Xcp_AdrPtr)Xcp_NoInit[i].DaqConfig.DaqRamPtr_pu8)
        && (Address < ((Xcp_AdrPtr)Xcp_NoInit[i].DaqConfig.DaqRamPtr_pu8 + Xcp_NoInit[i].DaqConfig.DaqRamSize_u32)) )
      {
        Error = XCP_ERR_ACCESS_DENIED;
        break;
      }
    }
#endif
  }

#if(XCP_MEMORY_WRITE_PROTECTION == STD_ON)
  if (Error == XCP_NO_ERROR)
  {
    Error = XcpAppl_MemWriteProtection(Address, Length);
  }
#endif

  return(Error);
}
#endif


/**
****************************************************************************************************
Function checks the read destination lies within protect area or not, if it lies within GetID
boundaries then avoid read protect.
\param in     : Address     - destination pointer
\param in     : Length      - length of the data to check read access
\param in     : protLayerId - Protocol Layer Id
\return         XCP_NO_ERROR           - Reading successful \n
                XCP_ERR_ACCESS_DENIED  - Source or destination is in restricted memory area \n
                XCP_ERR_PAGE_NOT_VALID - Calibration page is not valid
***************************************************************************************************/
Xcp_ErrorCode Xcp_MemReadProtectionCheck(Xcp_AdrPtrConst Address, uint8 Length, uint8 protLayerId)
{
  Xcp_ErrorCode Error;

#if (XCP_MEMORY_READ_PROTECTION == STD_ON)
  #if (XCP_GET_ID_SLAVE == STD_ON)
  /* If address lies in Xcp GET_ID boundaries then no error */
  if ( ((Xcp_NoInit[protLayerId].GetId.GetIdLen_u32 != 0u)
    && ((Address) >= Xcp_NoInit[protLayerId].GetId.GetIdPtr))
    && ((Address + Length) <= (Xcp_NoInit[protLayerId].GetId.GetIdPtr + Xcp_NoInit[protLayerId].GetId.GetIdLen_u32)) )
  {
    Error = XCP_NO_ERROR;
  }
  else
  #endif /*(XCP_GET_ID_SLAVE == STD_ON)*/
  {
    Error = XcpAppl_MemReadProtection(Address, Length);
  }
#else
  Error = XCP_NO_ERROR;
  XCP_PARAM_UNUSED(Address);
  XCP_PARAM_UNUSED(Length);
  XCP_PARAM_UNUSED(protLayerId);
#endif /*(XCP_MEMORY_READ_PROTECTION == STD_ON)*/

  return(Error);
}


#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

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


