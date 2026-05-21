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
* $Name______:Xcp_UtilsStartStop$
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


#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)

/***************************************************************************************************
* Local function declarations
***************************************************************************************************/
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"
static Std_ReturnType Xcp_DaqSetOdtLength(uint16 daqListNo_u16, uint8 protLayerId);
#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Functions
***************************************************************************************************/

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Function prepares the start of DaqList
\param in : daqListNo_u16 - DAQ to start
\param in : protLayerId   - protocol layer id
\return     none
***************************************************************************************************/
void Xcp_DaqListStart(uint16 daqListNo, uint8 protLayerId)
{
  /* Local variables */
  Xcp_DaqList_t*  DaqListPtr;

  /* initialization */
  DaqListPtr = &XCP_DAQ(daqListNo, protLayerId);

#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  if ((DaqListPtr->Mode_u8 & XCP_DAQLISTMODE_DIRECTION_STIM) != 0u)
  {
    /* enter lock around buffer access */
    SchM_Enter_Xcp_BufferAccessActiveNoNest();
    /* set status flag for STIM */
    DaqListPtr->BufferInfo.Status_u8 = XCP_STATUSBIT_STIM_STARTED;
    /* exit lock around buffer access */
    SchM_Exit_Xcp_BufferAccessActiveNoNest();
  }
  else
  {
    /* set status flag for DAQ */
    DaqListPtr->BufferInfo.Status_u8 = XCP_STATUSBIT_DAQ_STARTED;
  }
#endif
  /* allowed to change write pointer without spinlock because DaqList is not started -> EventChannel processing of this DAQ is disabled */
  Xcp_InitDaqQueue(daqListNo, protLayerId);

  /* Start DaqList without delay */
  DaqListPtr->CycleCnt_u8 = DaqListPtr->Prescaler_u8;

  /* Set DaqList running flag */
  DaqListPtr->Mode_u8 |= XCP_DAQLISTMODE_RUNNING;
}


/**
****************************************************************************************************
Function prepares the start of selected DaqList
\param in : protLayerId   - protocol layer id
\return     none
***************************************************************************************************/
void Xcp_DaqListStartSelected(uint8 protLayerId)
{
  /* Local variables */
  uint16  daqListNo;
  boolean DaqListStarted;

  /* initialization */
  DaqListStarted = FALSE;

  /* Loop all DaqList */
  for (daqListNo = 0; daqListNo < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16; daqListNo++)
  {
    /* Start selected and not running DaqList and reset selected flag */
    if ( (XCP_DAQ_MODE(daqListNo, protLayerId) & (XCP_DAQLISTMODE_RUNNING|XCP_DAQLISTMODE_SELECTED)) == XCP_DAQLISTMODE_SELECTED )
    {
      Xcp_DaqListStart(daqListNo, protLayerId);
      XCP_DAQ_MODE(daqListNo, protLayerId) &= (uint8)(~XCP_DAQLISTMODE_SELECTED);
      DaqListStarted = TRUE;
    }
  }

  if (DaqListStarted == TRUE)
  {
    /* Recalculate PriorityList to add started DaqList */
    Xcp_DaqCalculatePriorityList(protLayerId);
    /* Protect write access to SESSION_STATUS */
    SchM_Enter_Xcp_SessionStatusAccessNoNest();
    /* Set global DAQ running flag */
    XCP_SESSION_STATUS(protLayerId) |= XCP_DAQ_RUNNING;
    SchM_Exit_Xcp_SessionStatusAccessNoNest();
  }
}


/**
****************************************************************************************************
This function stops the DaqList
\param in     : daqListNo       - requested DaqList number
\param in     : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_DaqListStop(uint16 daqListNo, uint8 protLayerId)
{
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  /* enter lock to change buffers */
  SchM_Enter_Xcp_BufferAccessActiveNoNest();
  /* Reset running flag */
  XCP_DAQ_BUFFERINFO(daqListNo, protLayerId).Status_u8 = XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE;
  /* exit lock around buffer access */
  SchM_Exit_Xcp_BufferAccessActiveNoNest();
#endif

  /* Reset DaqList running flag */
  XCP_DAQ_MODE(daqListNo, protLayerId) &= (uint8)(~XCP_DAQLISTMODE_RUNNING);

  /* mark DAQ configuration to be stopped */
  Xcp_GlobalNoInit.DaqConfigStopped_b = TRUE;
}


/**
****************************************************************************************************
This function stops selected DaqList
\param in     : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_DaqListStopSelected(uint8 protLayerId)
{
  /* Local variables */
  uint16_least daqListNo;
  boolean DaqListStopped;

  /* initialization */
  DaqListStopped = FALSE;

#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  /* enter lock to change buffers */
  SchM_Enter_Xcp_BufferAccessActiveNoNest();
#endif

  /* Loop all DaqList */
  for (daqListNo = 0; daqListNo < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16; daqListNo++)
  {
    /* Stop selected DaqList */
    if ( (XCP_DAQ_MODE(daqListNo, protLayerId) & XCP_DAQLISTMODE_SELECTED) == XCP_DAQLISTMODE_SELECTED )
    {
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
      /* Reset running flag */
      XCP_DAQ_BUFFERINFO(daqListNo, protLayerId).Status_u8 = XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE;
#endif
      /* Reset the running and selected flag of the given DaqList */
      XCP_DAQ_MODE(daqListNo, protLayerId) &= (uint8)(~(XCP_DAQLISTMODE_RUNNING|XCP_DAQLISTMODE_SELECTED));
      DaqListStopped = TRUE;
    }
  }

#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  /* exit lock around buffer access */
  SchM_Exit_Xcp_BufferAccessActiveNoNest();
#endif

  if (DaqListStopped == TRUE)
  {
    /* Recalculate PriorityList to remove stopped DaqList */
    Xcp_DaqCalculatePriorityList(protLayerId);
    /* Process DAQ running flag */
    Xcp_DaqProcessRunningFlag(protLayerId);
    /* mark DAQ configuration to be stopped */
    Xcp_GlobalNoInit.DaqConfigStopped_b = TRUE;
  }
}


/**
****************************************************************************************************
This function stops all DaqList.
\param in     : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_DaqListStopAll(uint8 protLayerId)
{
  /* Local variables */
  uint16_least daqListNo;

  /* Protect write access to SESSION_STATUS */
  SchM_Enter_Xcp_SessionStatusAccessNoNest();
  /* Reset global DAQ running flag */
  XCP_SESSION_STATUS(protLayerId) &= ((uint8)(~XCP_DAQ_RUNNING));
  SchM_Exit_Xcp_SessionStatusAccessNoNest();

#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  /* enter lock to change buffers */
  SchM_Enter_Xcp_BufferAccessActiveNoNest();
#endif

  /* Loop all DaqList */
  for (daqListNo = 0; daqListNo < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16; daqListNo++)
  {
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
    /* Reset running flag */
    XCP_DAQ_BUFFERINFO(daqListNo, protLayerId).Status_u8 = XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE;
#endif
    /* Reset the running and selected flag of the given DaqList */
    XCP_DAQ_MODE(daqListNo, protLayerId) &= (uint8)(~(XCP_DAQLISTMODE_RUNNING|XCP_DAQLISTMODE_SELECTED));
  }

#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  /* exit lock around buffer access */
  SchM_Exit_Xcp_BufferAccessActiveNoNest();
#endif

  /* mark DAQ configuration to be stopped */
  Xcp_GlobalNoInit.DaqConfigStopped_b = TRUE;
}


/**
****************************************************************************************************
This function processes the global DaqList running flag
\param in     : protLayerId     - protocol layer id
\return         none
***************************************************************************************************/
void Xcp_DaqProcessRunningFlag(uint8 protLayerId)
{
  /* Local variables */
  uint16_least  DaqListNo;
  boolean DaqRunning;

  /* initialization */
  DaqRunning = FALSE;

  /* Loop through all DaqList */
  for (DaqListNo = 0; DaqListNo < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16; DaqListNo++)
  {
    /* If a running DaqList is found return TRUE */
    if ( (XCP_DAQ_MODE(DaqListNo, protLayerId) & XCP_DAQLISTMODE_RUNNING) == XCP_DAQLISTMODE_RUNNING )
    {
      DaqRunning = TRUE;
      break;
    }
  }

  /* Protect write access to SESSION_STATUS */
  SchM_Enter_Xcp_SessionStatusAccessNoNest();
  if (DaqRunning == TRUE)
  {
    /* Set global DAQ running flag */
    XCP_SESSION_STATUS(protLayerId) |= (XCP_DAQ_RUNNING);
  }
  else
  {
    /* Reset global DAQ running flag */
    XCP_SESSION_STATUS(protLayerId) &= (uint8)(~XCP_DAQ_RUNNING);
  }
  SchM_Exit_Xcp_SessionStatusAccessNoNest();
}


/**
****************************************************************************************************
This function calculates the priority list.
\param in     : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_DaqCalculatePriorityList(uint8 protLayerId)
{
  /* Local variables */
  uint16* PriorityList;
  uint16  daqListNo;
  uint16  DaqListSendingCnt;
  uint16_least  i;
  uint16_least  j;
  uint16  daqListNoTemp;


  /* initialization */
  PriorityList = Xcp_NoInit[protLayerId].DaqConfig.PriorityList_p;
  DaqListSendingCnt = 0;

  /* Spin lock around reorganizing PriorityList */
  SchM_Enter_Xcp_SendingLong();
  SchM_Enter_Xcp_SendingShort();

  /* Loop all DaqList */
  for (daqListNo = 0; daqListNo < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16; daqListNo++)
  {
    /* only running DaqList with direction DAQ */
    if ((XCP_DAQ_MODE(daqListNo, protLayerId) & (XCP_DAQLISTMODE_RUNNING|XCP_DAQLISTMODE_DIRECTION_STIM)) == XCP_DAQLISTMODE_RUNNING)
    {
      PriorityList[DaqListSendingCnt] = daqListNo;
      DaqListSendingCnt++;
    }
  }

  /* save number of sending DaqList globally */
  Xcp_NoInit[protLayerId].DaqConfig.DaqListSendingCnt_u16 = DaqListSendingCnt;

  /* Insertion sort: Sorting by DaqList Priority (high value first)*/
  for (i = 1u; i < DaqListSendingCnt; i++)
  {
    j = i;
    while ( (j > 0u) && (XCP_DAQ_PRIO(PriorityList[j-1u], protLayerId) < XCP_DAQ_PRIO(PriorityList[j], protLayerId)) )
    {
      XCP_SWAP(PriorityList[j-1u], PriorityList[j], daqListNoTemp);
      j--;
    }
  }

  /* Spin lock around reorganizing PriorityList */
  SchM_Exit_Xcp_SendingLong();
  SchM_Exit_Xcp_SendingShort();
}


/**
****************************************************************************************************
Function prepares the start of DaqList
\param in : XcpPacket     - Xcp Packet Pointer to command
\param in : protLayerId   - protocol layer id
\return     ErrorCode:
             XCP_NO_ERROR          - ok to start \n
             XCP_NO_RESPONSE       - DaqRam shifting in progress, don't send response
             XCP_ERR_ACCESS_DENIED - requested address is protected \n
             XCP_ERR_DAQ_CONFIG    - DaqList is not correctly configured \n
             XCP_ERR_SEQUENCE      - SetDaqListMode has not been sent
***************************************************************************************************/
Xcp_ErrorCode Xcp_DaqTriggerStateStartStop(const PduInfoType* XcpPacket, uint8 protLayerId)
{
  /* local variables */
  Xcp_ErrorCode Error;

  /* initialization */
  Error = XCP_NO_ERROR;

  /* Check for state XCP_DAQ_STATE_PREPARE_START */
  if (Xcp_NoInit[protLayerId].DaqConfig.DaqState_en == XCP_DAQ_STATE_PREPARE_START)
  {
    uint16 DaqList = 0;

    /* check, if all DaqList are completed */
    while ( (Error == XCP_NO_ERROR) && (DaqList < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16) )
    {
      Error = Xcp_DaqListCheck(DaqList, protLayerId);
      DaqList++;
    }
    if (Error == XCP_NO_ERROR)
    {
#if (XCP_DAQRAM_SHIFTING == STD_ON)
      if (Xcp_DaqRamTriggerMovePL(XcpPacket, protLayerId) == TRUE)
      {
        /* protocol layer now busy moving */
        Xcp_NoInit[protLayerId].DaqConfig.DaqState_en = XCP_DAQ_STATE_SHIFTING;
        Error = XCP_NO_RESPONSE;
      }
      else
#else
      XCP_PARAM_UNUSED(XcpPacket);
#endif
      {
        /* set queue pointers */
        (void) Xcp_DaqQueRamCalc(0, TRUE, protLayerId);
        /* Set final DaqState to start DAQ and STIM */
        Xcp_NoInit[protLayerId].DaqConfig.DaqState_en = XCP_DAQ_STATE_START_STOP;
      }
    }
  } /* Xcp_NoInit[protLayerId].DaqConfig.DaqState_en == XCP_DAQ_STATE_PREPARE_START */
#if (XCP_DAQRAM_SHIFTING == STD_ON)
  /* Check for state XCP_DAQ_STATE_SHIFTING */
  else if (Xcp_NoInit[protLayerId].DaqConfig.DaqState_en == XCP_DAQ_STATE_SHIFTING)
  {
    /* shifting is active, no further commands possible */
    Error = XCP_ERR_CMD_BUSY;
  }
#endif
  /* Check for not allowed states */
  else if (Xcp_NoInit[protLayerId].DaqConfig.DaqState_en != XCP_DAQ_STATE_START_STOP)
  {
    Error = XCP_ERR_SEQUENCE;
  }
  /* State is XCP_DAQ_STATE_SHIFTING */
  else
  {
    /* Error = XCP_NO_ERROR; already set before */
  }

  return Error;
}


/**
****************************************************************************************************
This function checks the access protection, ODT entry NULL and ODT entry size for a DaqList.
\param in     : daqListNo_u16   - DaqList number
\param in     : protLayerId     - Protocol Layer Id
\return         Xcp_ErrorCode: \n
                XCP_NO_ERROR          - required memory is allocated \n
                XCP_ERR_SEQUENCE      - DaqListMode not received \n
                XCP_ERR_ACCESS_DENIED - requested address is protected \n
                XCP_ERR_DAQ_CONFIG    - DaqList is not correctly configured
***************************************************************************************************/
/* HIS METRIC LEVEL VIOLATION IN Xcp_DaqListCheck: Function contains very simple "else if" statements. HIS metric compliance would decrease readability and maintainability. */
Xcp_ErrorCode Xcp_DaqListCheck(uint16 daqListNo_u16, uint8 protLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;

  /* Check if DaqList already checked */
  if ((XCP_DAQ_FLAGS(daqListNo_u16, protLayerId) & XCP_DAQFLAG_CONFIG_COMPLETED) != 0u)
  {
    /* DaqList already checked, all other checks can be skipped */
    Error = XCP_NO_ERROR;
  }
  /* Check if SetDaqListMode has been received */
  else if ((XCP_DAQ_FLAGS(daqListNo_u16, protLayerId) & XCP_DAQFLAG_RECEIVED_DAQ_LIST_MODE) == 0u)
  {
    Error = XCP_ERR_SEQUENCE;
  }
#if (XCP_MEMORY_READ_PROTECTION == STD_ON)
  /* Check if read protected */
  else if( ((XCP_DAQ_FLAGS(daqListNo_u16, protLayerId) & XCP_DAQFLAG_READ_PROTECTED) != 0u)
        && ((XCP_DAQ_MODE(daqListNo_u16, protLayerId) & XCP_DAQLISTMODE_DIRECTION_STIM) == 0u)
         )
  {
    Error = XCP_ERR_ACCESS_DENIED;
  }
#endif
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  /* Check if write protected */
  else if( ((XCP_DAQ_FLAGS(daqListNo_u16, protLayerId) & XCP_DAQFLAG_WRITE_PROTECTED) != 0u)
        && ((XCP_DAQ_MODE(daqListNo_u16, protLayerId) & XCP_DAQLISTMODE_DIRECTION_STIM) != 0u)
         )
  {
    Error = XCP_ERR_ACCESS_DENIED;
  }
#endif /*(XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)*/
  /* Check for correct OdtLength and wrong OdtEntries */
  else if (Xcp_DaqSetOdtLength(daqListNo_u16, protLayerId) == E_NOT_OK)
  {
    Error = XCP_ERR_DAQ_CONFIG;
  }
  /* All checks passed, DaqList OK */
  else
  {
    /* If all the checks passed the DaqList is completed. */
    XCP_DAQ_FLAGS(daqListNo_u16, protLayerId) = XCP_DAQ_FLAGS(daqListNo_u16, protLayerId) | XCP_DAQFLAG_CONFIG_COMPLETED;
    Error = XCP_NO_ERROR;
  }

  return Error;
}


/***************************************************************************************************
* Local functions
***************************************************************************************************/
/**
****************************************************************************************************
This function set Odt length for given DaqList
\param in     : daqListNo_u16   - DaqList number
\param in     : protLayerId     - Protocol Layer Id
\return         Std_ReturnType
***************************************************************************************************/
static Std_ReturnType Xcp_DaqSetOdtLength(uint16 daqListNo_u16, uint8 protLayerId)
{
  /* Local variables */
  Std_ReturnType RetValue;
  uint32 OdtLength;
  uint16 OdtFirst;
  uint16 OdtMax;
  uint16_least OdtNo;
  uint16_least AbsOdtEntryNo;

  /* Initial values */
  RetValue = E_OK;
  OdtFirst = XCP_DAQ_ODTFIRST(daqListNo_u16, protLayerId);
  OdtMax = XCP_DAQ_ODTMAX(daqListNo_u16, protLayerId);

  /* Loop through all the ODTs of this DaqList */
  for (OdtNo = OdtFirst; OdtNo < OdtMax; OdtNo++)
  {
    /* header size */
#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
    OdtLength = (uint8) (Xcp_NoInit[protLayerId].Session.IdFieldType_en);  /* DAQ header size */
#else
    OdtLength = (uint8) (XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE);  /* DAQ header size absolute = 1 Byte */
#endif
#if (XCP_TIMESTAMP == STD_ON)
    /* If ODT with timestamp, Add number of bytes required for timestamp */
    if ( (OdtNo == OdtFirst)
      && ((XCP_DAQ_MODE(daqListNo_u16, protLayerId) & XCP_DAQLISTMODE_TIMESTAMP) != 0u)
       )
    {
      /* bytes for timestamp according TL config*/
      OdtLength = OdtLength + (uint8) (Xcp_PlCfgConst.TlCfg[XCP_ACTIVE_TL_ID(protLayerId)].TimestampType_en);
    }
#endif

    /* Loop through all OdtEntries of this ODT */
    for (AbsOdtEntryNo = XCP_ODT_ODTENTRYFIRST(OdtNo, protLayerId); AbsOdtEntryNo < XCP_ODT_ENTRYMAX(OdtNo, protLayerId); AbsOdtEntryNo++)
    {
      if ( (XCP_ODTENTRY_ADR(AbsOdtEntryNo, protLayerId)  == NULL_PTR)
        || (XCP_ODTENTRY_SIZE(AbsOdtEntryNo, protLayerId) == 0)
         )
      {
        /* DaqList is not correctly configured. */
        RetValue = E_NOT_OK;
        OdtLength = 0xFFFFFFFFu;
        break;
      }
      else
      {
        OdtLength += XCP_ODTENTRY_SIZE(AbsOdtEntryNo, protLayerId);
      }
    }

    /* Check if OdtLength <= MaxDto */
    if (OdtLength <= XCP_MAXDTO(protLayerId))
    {
      /* store OdtLength */
      XCP_ODT_LENGTH(OdtNo, protLayerId) = (uint16) OdtLength;
    }
    else
    {
      /* OdtLength too big */
      RetValue = E_NOT_OK;
      break;
    }
  } /* end of loop through ODTs */

  return RetValue;
}


#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#endif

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
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
