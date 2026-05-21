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
* $Name______:Xcp_DaqRam$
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
* Macros
***************************************************************************************************/

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)

/***************************************************************************************************
* Variables
***************************************************************************************************/

/* ------------------------------------------------------------------------ */
/* Begin section for code */
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/***************************************************************************************************
* Local function declarations
***************************************************************************************************/
#if (XCP_DAQRAM_SHIFTING == STD_ON)
static void Xcp_DaqRamReturn(void);
#endif
static uint8 Xcp_DaqRamFindRamSection(boolean EdRamRequested, uint8 protLayerId);

/***************************************************************************************************
* Functions
***************************************************************************************************/

/**
****************************************************************************************************
This function allocates daq ram memory for a protocol layer, when a free daq command is received
\param in     : protLayerId      - Protocol Layer Id
\return         Xcp_ErrorCode: \n
                XCP_NO_ERROR     - required memory is allocated \n
                XCP_ERR_MEMORY_OVERFLOW - required memory not available \n
                XCP_ERR_CMD_BUSY - another protocol layer is in daq config phase, no allocation possible
***************************************************************************************************/
Xcp_ErrorCode Xcp_DaqRamSetRam(uint8 protLayerId)
{
  /* local variables */
  uint8 NumRamSection;
  Xcp_ErrorCode Error;
  boolean EdRamRequested;

  /* initialization */
  EdRamRequested = FALSE;
  NumRamSection = 0xFFu;

  SchM_Enter_Xcp_DaqRam();

#if (XCP_DAQRAM_SHIFTING == STD_ON)
  /* make sure, no other protocol layer is in DAQ config now */
  if (  (Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 == protLayerId)
     || (Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 == XCP_INVALID_PROTLAYER_ID)
     )
  {
    Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 = protLayerId;
    Error = XCP_NO_ERROR;
  }
  else
  {
    /* other protocol layer is configuring at this moment */
    Error = XCP_ERR_CMD_BUSY;
  }

  /* if no other protocol layer is configuring now */
  if (Error == XCP_NO_ERROR)
#endif /* (XCP_DAQRAM_SHIFTING == STD_ON) */
  {
    /* assume error case */
    Error = XCP_ERR_MEMORY_OVERFLOW;

#if (XCP_DAQRAM_SHIFTING == STD_ON)
    /* find biggest ram section */
    NumRamSection = Xcp_DaqRamFindRamSection(EdRamRequested, protLayerId);
    if (NumRamSection < XCP_MAX_DAQRAMSECTIONS)
    {
      /* reserve all memory for this protocol layer */
      Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32 = Xcp_GlobalNoInit.DaqRamSections[NumRamSection].DaqRamFreeSize_u32;
      Error = XCP_NO_ERROR;
    }
#else /* (XCP_DAQRAM_SHIFTING == STD_ON) */

#  if (XCP_EDRAM_CONFIGURED == STD_ON)
    /* if TL has ED_RAM configured, it is assumed, XCP master wants ED RAM memory */
    if (Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].EdRam_u32 > 0u)
    {
      EdRamRequested = TRUE;
      NumRamSection = Xcp_DaqRamFindRamSection(EdRamRequested, protLayerId);
    }
#  endif /* (XCP_EDRAM_CONFIGURED == STD_ON) */

    /* if no section has been found yet, look for PD RAM */
    if ( (NumRamSection >= XCP_MAX_DAQRAMSECTIONS)
      && (Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].PdRam_u32 > 0u)
       )
    {
      EdRamRequested = FALSE;
      NumRamSection = Xcp_DaqRamFindRamSection(EdRamRequested, protLayerId);
    }

    /* if ram section found */
    if (NumRamSection < XCP_MAX_DAQRAMSECTIONS)
    {
      /* valid ram section found, reset error */
      Error = XCP_NO_ERROR;
#  if (XCP_EDRAM_CONFIGURED == STD_ON)
      if(EdRamRequested == TRUE)
      {
        /* use ED ram size */
        Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32 = Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].EdRam_u32;
      }
      else
#  endif /* (XCP_EDRAM_CONFIGURED == STD_ON) */
      {
        /* use PD ram size */
        Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32 = Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].PdRam_u32;
      }
    }
#endif /* (XCP_DAQRAM_SHIFTING == STD_ON) */

  }

  /* if ram section found */
  if (Error == XCP_NO_ERROR)
  {

    /* calculate remaining memory */
    Xcp_GlobalNoInit.DaqRamSections[NumRamSection].DaqRamFreeSize_u32 = Xcp_GlobalNoInit.DaqRamSections[NumRamSection].DaqRamFreeSize_u32 - Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32;

    /* check whether other protocol layer is in this section */
#if (XCP_PL_IDS == 2)
    if (Xcp_GlobalNoInit.DaqRamSections[NumRamSection].PLConnected_ab[( (protLayerId + 1) % 2 )] == FALSE)
    {
      /* set pointer to beginning of RAM */
      Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 = Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8;
    }
    else /* already another protocol layer connected */
    {
#  if (XCP_DAQRAM_SHIFTING == STD_ON)
      /* is this found protocol layer beginning at the beginning of free ram ?*/
      if (Xcp_NoInit[(protLayerId + 1) % 2].DaqConfig.DaqRamPtr_pu8 == Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8)
      {
        /* set the beginning of the new protocol layer at the end of the last */
        Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 = &(Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8[Xcp_NoInit[( (protLayerId + 1) % 2 )].DaqConfig.DaqRamSize_u32]);
      }
      else
      {
        /* set pointer to beginning of RAM, other protocol layer is at the end */
        Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 = Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8;
      }
#  else /* -> XCP_DAQRAM_SHIFTING is disabled */
      uint32 pos;

      /* set the beginning of this protocol layer to the end minus requested size. This is only possible, if ensured, that the 2 biggest transport layer requirements fit into one RAM section */
      pos = Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamTotalSize_u32 - Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32;
      Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 = &(Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8[pos]);
#  endif /*  (XCP_DAQRAM_SHIFTING == STD_ON) */
    }
#else /* (XCP_PL_IDS == 2) */
    /* set pointer to beginning of RAM, no other PL is configured */
    Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 = Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8;
#endif /* (XCP_PL_IDS == 2) */

    /* mark this ram section to have this protocol layer */
    Xcp_GlobalNoInit.DaqRamSections[NumRamSection].PLConnected_ab[protLayerId] = TRUE;
    /* Set DaqList array start pointer */
    /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
    Xcp_NoInit[protLayerId].DaqConfig.DaqList_p = (Xcp_DaqList_t*) ((void*)Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8);

    if (Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 == NULL_PTR)
    {
      XCP_DET_REPORT_ERROR_NO_RET(XCP_DAQRAM_SID, XCP_E_DAQRAM_ALLOCATION);
    }
  }
  SchM_Exit_Xcp_DaqRam();
  return Error;
}


/**
****************************************************************************************************
This function searches for a daq ram memory section
\param in     : EdRamRequested   - TRUE: ED memory section is requested
\param in     : protLayerId      - Protocol Layer Id
\return         uint8 NumRamSection, 0xFF: no valid section found
***************************************************************************************************/
static uint8 Xcp_DaqRamFindRamSection(boolean EdRamRequested, uint8 protLayerId)
{
  /* local variables */
  uint8 NumRamSection;
  uint8 i;

  /* initialization */
  NumRamSection = 0xFFu;
#if (XCP_DAQRAM_SHIFTING == STD_ON)
  {
    /* local variables */
    uint32 biggest_size;

    /* initialization */
    biggest_size = 0;

    XCP_PARAM_UNUSED(EdRamRequested);
    XCP_PARAM_UNUSED(protLayerId);
    /* find biggest section in memory */
    for (i = 0; i < XCP_MAX_DAQRAMSECTIONS; i++)
    {
      if (Xcp_GlobalNoInit.DaqRamSections[i].DaqRamFreeSize_u32 > biggest_size)
      {
        /* found a bigger section */
        biggest_size = Xcp_GlobalNoInit.DaqRamSections[i].DaqRamFreeSize_u32;
        NumRamSection = i;
      }
    } /* end of for loop */
  }
#else /* (XCP_DAQRAM_SHIFTING == STD_ON) */
  /* loop through all available ram sections */
  for (i = 0; i < XCP_MAX_DAQRAMSECTIONS; i++)
  {
    /* find section with enough space */
    if ( (   (EdRamRequested == FALSE)
          && (Xcp_PlCfgConst.DaqRamCfg[i].RamSectionType_en == XCP_RAMSECTION_PD)
          && (Xcp_GlobalNoInit.DaqRamSections[i].DaqRamFreeSize_u32 >= Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].PdRam_u32)
         )
#  if (XCP_EDRAM_CONFIGURED == STD_ON)
     ||  (    (EdRamRequested == TRUE)
          && (Xcp_PlCfgConst.DaqRamCfg[i].RamSectionType_en == XCP_RAMSECTION_ED)
          && (Xcp_GlobalNoInit.DaqRamSections[i].DaqRamFreeSize_u32 >= Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].EdRam_u32)
         )
#  endif
       )
    {
      /* section found */
      NumRamSection = i;
      break;
    }
  } /* end of for loop */
#endif /* (XCP_DAQRAM_SHIFTING == STD_ON) */
  return NumRamSection;
}


/**
****************************************************************************************************
This function frees the protocol layer's allocated daq ram memory
\param in     : protLayerId      - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_DaqRamRemove(uint8 protLayerId)
{
  /* local variables */
  uint8_least NumRamSection;

  /* search for ram section of protocol layer */
  for (NumRamSection = 0; NumRamSection < XCP_MAX_DAQRAMSECTIONS; NumRamSection++)
  {
    if (Xcp_GlobalNoInit.DaqRamSections[NumRamSection].PLConnected_ab[protLayerId] == TRUE)
    {
      /* ram section found */
      break;
    }
  }

  /* ensure ram section exists */
  if (NumRamSection < XCP_MAX_DAQRAMSECTIONS)
  {
    SchM_Enter_Xcp_DaqRam();
#if (XCP_DAQRAM_SHIFTING == STD_ON)

    if (Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 == protLayerId)
    {
      Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 = XCP_INVALID_PROTLAYER_ID;
    }
#endif
    /* is this protocol layer still marked active in this section */
    if ( Xcp_GlobalNoInit.DaqRamSections[NumRamSection].PLConnected_ab[protLayerId] == TRUE )
    {
      /* Free section memory */
      Xcp_GlobalNoInit.DaqRamSections[NumRamSection].DaqRamFreeSize_u32 = Xcp_GlobalNoInit.DaqRamSections[NumRamSection].DaqRamFreeSize_u32 + Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32;
      /* reset protocol layer */
      Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 = NULL_PTR;
      Xcp_NoInit[protLayerId].DaqConfig.DaqList_p = NULL_PTR;
      Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32 = 0;
      /* delete connection marker from section */
      Xcp_GlobalNoInit.DaqRamSections[NumRamSection].PLConnected_ab[protLayerId] = FALSE;
    }
    else
    {
      XCP_DET_REPORT_ERROR_NO_RET(XCP_DAQRAM_SID, XCP_E_DAQRAM_INCONSISTENCY);
    }

    SchM_Exit_Xcp_DaqRam();
  }
}

#if (XCP_DAQRAM_SHIFTING == STD_ON)
/**
****************************************************************************************************
This trigger function decides, whether a protocol layer's daq ram has to be shifted.
\param in     : XcpPacket   - pointer to Xcp Cmd Packet copied for later response
\param in     : protLayerId - Protocol Layer Id
\return         TRUE: daq ram will be shifted
***************************************************************************************************/
boolean Xcp_DaqRamTriggerMovePL(const PduInfoType* XcpPacket, uint8 protLayerId)
{
  /* local variables */
  uint32  PLsize;
  uint32  FreedSize;
  uint8_least  NumRamSection;
  boolean shifting;


  PLsize = Xcp_DaqRamCalc(0, 0, 0, protLayerId);
  /* FreedSize unsigned, because dynamic RAM must be greater or same size as PL, otherwise ERR_MEM_OVERFLOW during DAQ configuration */
  FreedSize = Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32 - PLsize;

  for (NumRamSection = 0; NumRamSection < XCP_MAX_DAQRAMSECTIONS; NumRamSection++)
  {
    if (Xcp_GlobalNoInit.DaqRamSections[NumRamSection].PLConnected_ab[protLayerId] == TRUE)
    {
      /* ram section found */
      break;
    }
  }

  XCP_DET_REPORT_ERROR_RET((NumRamSection >= XCP_MAX_DAQRAMSECTIONS), XCP_DAQRAM_SID, XCP_E_DAQRAM_INCONSISTENCY, FALSE);

  XCP_DET_REPORT_ERROR_RET((Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 != protLayerId), XCP_DAQRAM_SID, XCP_E_DAQRAM_INCONSISTENCY, FALSE);
  SchM_Enter_Xcp_DaqRam();

  /* only one shifting is allowed at a time, shall be ensured by setting the PlInDaqConfig to this PL */
  if(   (Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8 != Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8)
     && (FreedSize != 0u)
    )
  {
    shifting = TRUE;

    /* store the length of Cmd Packet */
    Xcp_GlobalNoInit.DaqRamMove.XcpPacket.Length_u32 = XcpPacket->SduLength;
    /* Copy the command packet to trigger response later */
    Xcp_MemCopy(Xcp_GlobalNoInit.DaqRamMove.XcpPacket.Buffer_au8, XcpPacket->SduDataPtr, XCP_MIN(XcpPacket->SduLength, 8u));
    /* store necessary data for the move routine */
    /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
    Xcp_GlobalNoInit.DaqRamMove.source_pu32 = (uint32*) ((void*) Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8);
    /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
    Xcp_GlobalNoInit.DaqRamMove.destination_pu32 = (uint32*) ((void*)&(Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamPtr_pu8[Xcp_PlCfgConst.DaqRamCfg[NumRamSection].DaqRamTotalSize_u32 - PLsize]));
    Xcp_GlobalNoInit.DaqRamMove.totalSize_u32 = PLsize;
    /* prio list and queue memory does not need to be moved, prio list is not 4 byte aligned */
    /* MR12 RULE 11.4, 11.6 VIOLATION: moveSize is determined of the two pointers - as addresses are uint32 the cast is OK */
    Xcp_GlobalNoInit.DaqRamMove.moveSize_u32 = XCP_4BYTE_ALIGN((uint32) Xcp_NoInit[protLayerId].DaqConfig.PriorityList_p) - (uint32) Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8;

    /* remaining size must be set at last, this is trigger for MainFunction */
    Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32 = Xcp_GlobalNoInit.DaqRamMove.moveSize_u32;
  }
  else
  {
    /* no shift required */
    shifting = FALSE;
    /* daq config complete. enable other protocol layers to start daq configuration */
    Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 = XCP_INVALID_PROTLAYER_ID;
  }

  /* shrink the protocol layer to the smallest size, can only be done under lock */
  Xcp_NoInit[protLayerId].DaqConfig.DaqRamSize_u32 = PLsize;
  Xcp_GlobalNoInit.DaqRamSections[NumRamSection].DaqRamFreeSize_u32 = Xcp_GlobalNoInit.DaqRamSections[NumRamSection].DaqRamFreeSize_u32 + FreedSize;
  SchM_Exit_Xcp_DaqRam();
  return shifting;
}

/**
****************************************************************************************************
This function shifts the daq memory piece by piece (slices). It determines the protocol layer to \n
shift by the global structure Xcp_GlobalNoInit.DaqRamMove
\param in     : none
\return         none
***************************************************************************************************/
void Xcp_DaqRamMainMovePL(void)
{
  /* checking the trigger */
  if (Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32 > 0u)
  {
    /* local variables */
    uint32 slice_size;
    uint32 slice_pos;
    uint32 i;

    XCP_DET_REPORT_ERROR( (Xcp_GlobalNoInit.DaqRamMove.destination_pu32 <= Xcp_GlobalNoInit.DaqRamMove.source_pu32), XCP_DAQRAM_SID, XCP_E_DAQRAM_SHIFTING );

    slice_size = Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32;

    /* reduce size to be shifted this call to the configured max */
    if(slice_size > XCP_DAQRAM_MAX_SHIFT_SIZE)
    {
      slice_size = XCP_DAQRAM_MAX_SHIFT_SIZE;
    }

    /* DaqRam is shifted forward.
     * This means the whole memory area is moved to a higher address.
     *
     * The moving is started at the end of the memory area and then continues until it reaches the start of the area.
     * It is important to do it this way as it is not known if the two areas are distinct.
     * If they overlap and the move is started at the beginning of the area, the move would overwrite data.
     *
     * Moving areas backward is currently not supported, as there is no usecase for it.
     * Hint: In this case, the movement has to begin at the start of the area - otherwise it is again possible to overwrite data
     */
    /* start shifting with the last bytes */
    slice_pos = (Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32)/4u;

    for (i = 1; i <= (slice_size/4u); i++)
    { /* move 4 byte wise */
      Xcp_GlobalNoInit.DaqRamMove.destination_pu32[slice_pos - i] = Xcp_GlobalNoInit.DaqRamMove.source_pu32[slice_pos - i];
    }

    /* adjust bytes to be moved */
    Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32 = Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32 - slice_size;

    if (Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32 == 0u)
    {
      /* moving finished */
      Xcp_DaqRamReturn();
    }
  }
}

/**
****************************************************************************************************
This function cancels the daq ram shifting, leaving an invalid daq config
\param in     : protLayerId - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_DaqRamResetShift(uint8 protLayerId)
{
  if ( (Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 == protLayerId)
     &&
       (  (Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32 > 0u)
       || (Xcp_NoInit[protLayerId].DaqConfig.DaqState_en == XCP_DAQ_STATE_SHIFTING)
       )
     )
  {
  Xcp_GlobalNoInit.DaqRamMove.remainingSize_u32 = 0;
  Xcp_NoInit[protLayerId].DaqConfig.DaqState_en = XCP_DAQ_STATE_NO_DAQ;
  Xcp_DaqRamRemove(protLayerId);
  }
}


/***************************************************************************************************
* Local functions
***************************************************************************************************/

/**
****************************************************************************************************
This function triggers another StartStopDaqList command to create a response after the daq \n
shifting is completely finished
\param in     : none
\return         none
***************************************************************************************************/
static void Xcp_DaqRamReturn(void)
{
  /* local variables */
  PduInfoType XcpPacket;
  uint8 protLayerId;

  /* initialization */
  protLayerId = Xcp_GlobalNoInit.PlBlocksDaqConfig_u8;

  /* move protocol layer pointer */
  /* MR12 RULE 11.3 VIOLATION: Cast from uint32* to uint8* is no problem */
  Xcp_NoInit[protLayerId].DaqConfig.DaqRamPtr_pu8 = (uint8*) Xcp_GlobalNoInit.DaqRamMove.destination_pu32;

  /* calling Xcp_DaqRamCalc to reset daq, odt and odtentry pointers, return value not needed */
  (void)Xcp_DaqRamCalc(0, 0, 0, protLayerId);

  /* prepare command packet to stimulate response */
  XcpPacket.SduDataPtr = Xcp_GlobalNoInit.DaqRamMove.XcpPacket.Buffer_au8;
  XcpPacket.SduLength  = Xcp_GlobalNoInit.DaqRamMove.XcpPacket.Length_u32;
  Xcp_NoInit[protLayerId].DaqConfig.DaqState_en = XCP_DAQ_STATE_PREPARE_START;

  /* Trigger command again, now shifting is finished */
  Xcp_ReceiveCommand(&XcpPacket, protLayerId);

  /* daq config shifting complete. enable other protocol layers to start daq configuration */
  Xcp_GlobalNoInit.PlBlocksDaqConfig_u8 = XCP_INVALID_PROTLAYER_ID;
}

#endif

/* ------------------------------------------------------------------------ */
/* End section for code */

#define XCP_STOP_SEC_CODE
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
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
