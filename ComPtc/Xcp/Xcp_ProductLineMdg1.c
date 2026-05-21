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
* $Name______:Xcp_ProductLineMdg1$
* $Variant___:AR40.18.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp_Cbk.h"

#if (XCP_PRODUCT_LINE == XCP_PRODUCT_LINE_MDG1)
#include "Xcp_Cfg_SchM.h"
#include "rba_Dme.h"
#include "rba_MemLay.h"
#include "rba_EcuSecu.h"
#if (XCP_CMD_RECEIVED_NOTIFICATION == STD_ON)
#include "rba_CalWup.h"
#endif
#if (XCP_TIMESTAMP == STD_ON)
#include "Mcu_Rb_SystemTimer.h"
#endif
#include "Xcp_Priv.h" /* Not really wished but only solution to set the enabledResources without getting recursion */


/***************************************************************************************************
* Variables
***************************************************************************************************/

/************************** START NOINIT UNSPECIFIED  **********************************/
#define XCP_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

typedef struct
{
  uint8 CalPage_u8;
}XcpAppl_Data_t;

/* XcpAppl_Data also needed for BuildChecksum and Up-/Download, when XCP_PAGE_SWITCHING_PAG off */
static XcpAppl_Data_t XcpAppl_Data[XCP_PL_IDS];

#if (XCP_TIMESTAMP == STD_ON)
static uint32 XcpAppl_Timestamp_u32;
#endif /* (XCP_TIMESTAMP == STD_ON) */

#define XCP_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
/************************** STOP NOINIT UNSPECIFIED  ***********************************/


/************************** START CONST UINT32 *****************************************/
#define XCP_START_SEC_CONST_32
#include "Xcp_MemMap.h"

#if(XCP_PL_IDS == 2)
static const uint32 XcpAppl_DmeUser[XCP_PL_IDS] = {RBA_DME_USER_XCP_0, RBA_DME_USER_XCP_1};
#else
static const uint32 XcpAppl_DmeUser[XCP_PL_IDS] = {RBA_DME_USER_XCP_0};
#endif

#define XCP_STOP_SEC_CONST_32
#include "Xcp_MemMap.h"
/************************** STOP CONST UINT32 *******************************************/


/************************** START CLEARED UNSPECIFIED  *********************************/
#define XCP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

#if (XCP_CHECKSUM_TYPE == XCP_CHECKSUM_TYPE_USER_DEFINED)
/* Checksum global data structure */
typedef struct
{
  uint32 BlockSize_u32;
  uint32 ChecksumValue;
  Xcp_AdrPtrConst AddrPtr;
}XcpAppl_BuildChecksum_t;
static XcpAppl_BuildChecksum_t XcpAppl_BuildChecksumData[XCP_PL_IDS];
#endif /* (XCP_CHECKSUM_TYPE == XCP_CHECKSUM_TYPE_USER_DEFINED) */

#if (XCP_TIMESTAMP == STD_ON)
static uint32 XcpAppl_PreviousTime_u32;
#endif /* (XCP_TIMESTAMP == STD_ON) */

#define XCP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
/************************** STOP CLEARED UNSPECIFIED  **********************************/


/***************************************************************************************************
* Local function declarations
***************************************************************************************************/
static void XcpAppl_EcuSecuDisableCalStim(void);


/***************************************************************************************************
* Functions
***************************************************************************************************/
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CALLOUT_CODE
#include "Xcp_MemMap.h"

/***************************************************************************************************
* Xcp_BuildChecksum.c_tpl filled out for MDG1
***************************************************************************************************/
#if (XCP_CHECKSUM_TYPE == XCP_CHECKSUM_TYPE_USER_DEFINED)
/**
****************************************************************************************************
Function triggers checksum calculation
\param in     : AddrPtr         - start address of memory block
\param in     : BlockSize       - size of memory block from which the checksum should be calculated
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR       - calculation started \n
                XCP_ERR_CMD_BUSY   - another calculation in progress
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_BuildChecksumTrigger(Xcp_AdrPtrConst AddrPtr, uint32 BlockSize, uint8 ProtocolLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;

  /* Check if not another calculation in progress */
  if (XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 == 0u)
  {
    /* Store data for background checksum calculation */
    XcpAppl_BuildChecksumData[ProtocolLayerId].AddrPtr = AddrPtr;
    /* Shall be at the end, because BlockSize > 0 is trigger for checksum calculation */
    XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 = BlockSize;

    /* Set return value */
    Error = XCP_NO_ERROR;
  }
  else
  {
    /* Set return value */
    Error = XCP_ERR_CMD_BUSY;
  }
  return (Error);
}


/**
****************************************************************************************************
Function process checksum calculation
\param out    : ChecksumPtr     - pointer to where calculated checksum should be stored
\param out    : ChecksumType    - type of the checksum calculated by the process
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR           - calculation finished  \n
                XCP_ERR_ACCESS_DENIED  - wrong calpage, addr, etc \n
                XCP_ERR_CMD_BUSY       - another calculation in progress \n
                XCP_NO_RESPONSE        - nothing to do
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_BuildChecksumMainFunction(uint32* ChecksumPtr, uint8* ChecksumType, uint8 ProtocolLayerId)
{
  /* Local variables */
  uint32 DmeStatus;
  Xcp_ErrorCode Error;

  /* Check if calculation in progress - also checked in Xcp_BuildChecksumMainFunction */
  if (XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 > 0u)
  {
    /* Check if triggering calculation */
    if (XcpAppl_BuildChecksumData[ProtocolLayerId].AddrPtr != NULL_PTR)
    {
      /* Call external checksum calculation routine with stored parameters */
      /* MR12 RULE 11.4, 11.6 VIOLATION: The cast from pointer to uint32 (address) is required as the function expects an uint32 as first argument */
      DmeStatus = rba_Dme_BuildChecksumCrc32((uint32)XcpAppl_BuildChecksumData[ProtocolLayerId].AddrPtr,
                                              XcpAppl_Data[ProtocolLayerId].CalPage_u8,
                                              XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32,
                                              &XcpAppl_BuildChecksumData[ProtocolLayerId].ChecksumValue,
                                              XcpAppl_DmeUser[ProtocolLayerId]);

      /* Clear given address to mark, that calculation is started */
      XcpAppl_BuildChecksumData[ProtocolLayerId].AddrPtr = NULL_PTR;
    }
    /* Or checking if calculation if ready */
    else
    {
      /* Check status of calculation */
      DmeStatus = rba_Dme_GetState(XcpAppl_DmeUser[ProtocolLayerId]);
    }

    /* Set type of checksum to return parameter */
    *ChecksumType = XCP_CHECKSUM_TYPE_CRC_32;

    /* Check status */
    switch (DmeStatus)
    {
      case (uint32) RBA_DME_ST_FINISHED:
      {
        /* Set value of checksum to return parameter */
        *ChecksumPtr = XcpAppl_BuildChecksumData[ProtocolLayerId].ChecksumValue;

        /* Clear flag that checksum is being calculated */
        XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 = 0;

        /* Calculation done */
        Error = XCP_NO_ERROR;

        break;
      }
      case (uint32) RBA_DME_ST_BUSY:
      {
        /* Continue calculation */
        Error = XCP_NO_RESPONSE;
        break;
      }
      case (uint32) RBA_DME_ST_REJECTED:
      {
        /* Clear flag that checksum is being calculated */
        XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 = 0;

        /* Set Error code */
        Error = XCP_ERR_CMD_BUSY;
        break;
      }
      case (uint32) RBA_DME_ST_PAGE_NOT_VALID:
      {
        /* Clear flag that checksum is being calculated */
        XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 = 0;

        /* Set Error code. This error code is not available in ASAM for BUILD_CHECKSUM! */
        Error = XCP_ERR_PAGE_NOT_VALID;
        break;
      }
      case (uint32) RBA_DME_ST_IDLE:
      {
        /* Clear flag that checksum is being calculated */
        XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 = 0;

        /* Set Error code */
        Error = XCP_ERR_RES_TEMP_NOT_ACCESS;
        break;
      }
      default:
      {
        /* Clear flag that checksum is being calculated */
        XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 = 0;

        /* unknown return value from DME, set generic error */
        Error = XCP_ERR_GENERIC;
        break;
      }
    }
  }
  else
  {
    Error = XCP_ERR_RES_TEMP_NOT_ACCESS;
  }
  return(Error);
}
#endif /* (XCP_CHECKSUM_TYPE == XCP_CHECKSUM_TYPE_USER_DEFINED) */



/***************************************************************************************************
* Xcp_CalPage.c_tpl filled out for MDG1
***************************************************************************************************/
#if ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_PAGE_SWITCHING_PAG == STD_ON))
/**
****************************************************************************************************
Function sets active calibration page
\param in     : Mode            - mode given from the command (ECU, XCP, All)
\param in     : SegNum          - segment number
\param in     : PageNum         - calibration data page
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR              - sucess \n
                XCP_ERR_PAGE_NOT_VALID    - Page not valid \n
                XCP_ERR_SEGMENT_NOT_VALID - Segment not valid
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_SetCalPage(uint8 Mode, uint8 SegNum, uint8 PageNum, uint8 ProtocolLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;

  /* Remove when parameter used */
  XCP_PARAM_UNUSED(SegNum);
  XCP_PARAM_UNUSED(ProtocolLayerId);

  /* Initial values */
  Error = XCP_ERR_MODE_NOT_VALID;

  /* Check if valid page number */
  if(PageNum < RBA_DME_NUM_PAGE)
  {
    /* Check if ECU mode request */
    if((Mode & XCP_CAL_PAGE_MODE_ECU) != 0u)
    {
      /* Local variables */
      uint32 DmeStatus;

      /* Call external function */
      DmeStatus = rba_Dme_SetCalPage(PageNum);

      /* Check return value */
      switch (DmeStatus)
      {
        case (uint32) RBA_DME_ST_FINISHED:
        {
          /* set Error Code */
          Error = XCP_NO_ERROR;
          break;
        }
        case (uint32) RBA_DME_ST_PAGE_NOT_VALID:
        {
          /* set Error Code */
          Error = XCP_ERR_PAGE_NOT_VALID;
          break;
        }
        default:
        {
          /* unknown return value from DME, set generic Error */
          Error = XCP_ERR_GENERIC;
          break;
        }
      }
    }

    /* Check if XCP mode request */
    if((Mode & XCP_CAL_PAGE_MODE_XCP) != 0u)
    {
      /* Store Calibration Page number */
      XcpAppl_Data[ProtocolLayerId].CalPage_u8 = PageNum;
      Error = XCP_NO_ERROR;
    }
  }
  else
  {
    /* set Error Code */
    Error = XCP_ERR_PAGE_NOT_VALID;
  }

  /* return Error Code */
  return(Error);
}


/**
****************************************************************************************************
Function gets active calibration page
\param in     : Mode            - mode given from the command (ECU, XCP, All)
\param in     : SegNum          - segment number
\param out    : PageNum         - calibration data page
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR              - sucess \n
                XCP_ERR_SEGMENT_NOT_VALID - Segment not valid
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_GetCalPage(uint8 Mode, uint8 SegNum, uint8* PageNum, uint8 ProtocolLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;

  /* Remove when parameter used */
  XCP_PARAM_UNUSED(SegNum);
  XCP_PARAM_UNUSED(ProtocolLayerId);

  if(Mode == XCP_CAL_PAGE_MODE_ECU)
  {
    /* Call external function */
    *PageNum = rba_Dme_GetCalPage();
    Error = XCP_NO_ERROR;
  }
  /* Check if XCP mode request */
  else if(Mode == XCP_CAL_PAGE_MODE_XCP)
  {
    /* Get locally stored CalPage Number */
    *PageNum = XcpAppl_Data[ProtocolLayerId].CalPage_u8;
    Error = XCP_NO_ERROR;
  }
  /* All other possibilities are invalid */
  else
  {
    /* Mode is not supported */
    Error = XCP_ERR_MODE_NOT_VALID;
  }

  /* Return currently active calibration page  */
  return(Error);
}


/**
****************************************************************************************************
Function copies calibration page
\param in     : SegNumSrc       - Source Segment
\param in     : PageNumSrc      - Source Page
\param in     : SegNumDst       - Destination Segment
\param in     : PageNumDst      - Destination Page
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR              - sucess \n
                XCP_ERR_PAGE_NOT_VALID    - Page not valid  \n
                XCP_ERR_SEGMENT_NOT_VALID - Segment not valid
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_CopyCalPage(uint8 SegNumSrc, uint8 PageNumSrc, uint8 SegNumDst, uint8 PageNumDst, uint8 ProtocolLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;

  /* Remove when parameter used */
  XCP_PARAM_UNUSED(SegNumSrc);
  XCP_PARAM_UNUSED(SegNumDst);
  XCP_PARAM_UNUSED(ProtocolLayerId);

  /* Only copy from page 0 to page 1 is supported */
  if ((PageNumSrc==0) && (PageNumDst == 1))
  {
    rba_Dme_Reset();
    Error = XCP_NO_ERROR;
  }
  else
  {
    Error = XCP_ERR_PAGE_NOT_VALID;
  }

  /* return Error Code */
  return(Error);
}
#endif /* ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_PAGE_SWITCHING_PAG == STD_ON)) */



/***************************************************************************************************
* Xcp_CmdReceived.c_tpl filled out for MDG1
***************************************************************************************************/
#if (XCP_CMD_RECEIVED_NOTIFICATION == STD_ON)
/**
****************************************************************************************************
Function is called when a XCP CMD is received
\param in     : XcpCmd          - Source Segment
\param in     : Length          - Source Page
\param in     : ProtocolLayerId - protocol layer id
\return         none
***************************************************************************************************/
void XcpAppl_CmdReceived(const uint8* XcpCmd, uint8 Length, uint8 ProtocolLayerId)
{
  XCP_PARAM_UNUSED(XcpCmd);
  XCP_PARAM_UNUSED(Length);
  XCP_PARAM_UNUSED(ProtocolLayerId);
  /* Indicate received command to rba_CalWup to reset timer */
  rba_CalWup_PendingRequest();
}
#endif /* (XCP_CMD_RECEIVED_NOTIFICATION == STD_ON) */



/***************************************************************************************************
* Xcp_Init.c_tpl filled out for MDG1
***************************************************************************************************/
#if ( (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM) \
   || ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)) )
/**
****************************************************************************************************
Function to do specific initialization or cancel pending background process
\param in     : XcpInitStatus         - Xcp Initialization status: XCP_INIT or XCP_UNINIT
\param in     : ProtocolLayerId       - protocol layer id
\return         E_OK                  - Initialization is finished
                E_NOT_OK              - Initialization is not finished, this function will be called
                                        in next Xcp_MainFunction() again until it returns E_OK
***************************************************************************************************/
Std_ReturnType XcpAppl_Init(uint8 XcpInitStatus, uint8 ProtocolLayerId)
{
  /* Local variables */
  Std_ReturnType status;

  XCP_PARAM_UNUSED(XcpInitStatus);

  /* Disable CAL and STIM depending of EcuSecu EcuMode */
  XcpAppl_EcuSecuDisableCalStim();

  /* Call cancel function to cancel background action */
  if (rba_Dme_CancelBackgroundAction(XcpAppl_DmeUser[ProtocolLayerId]) == (uint32)RBA_DME_ST_FINISHED)
  {
    /* Assign as E_OK if cancelled successfully */
    status = E_OK;
  }
  else
  {
    /* Assign as E_NOT_OK if cancellation is still ongoing or busy */
    status = E_NOT_OK;
  }
#if (XCP_CHECKSUM_TYPE == XCP_CHECKSUM_TYPE_USER_DEFINED)
  /* Reset necessary variable */
  XcpAppl_BuildChecksumData[ProtocolLayerId].BlockSize_u32 = 0;
#endif

  return(status);
}
#endif



/***************************************************************************************************
* Xcp_MemoryReadWrite.c_tpl filled out for MDG1
***************************************************************************************************/
#if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
/**
****************************************************************************************************
Read data from source to destination
\param in     : AddrPtrDst      - destination address
\param in     : AddrPtrSrc      - source address
\param in     : Length          - length of the data to read
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR            - All Ok, process finished successfully \n
                XCP_NO_RESPONSE         - Process started, but not finished \n
                XCP_ERR_MEMORY_OVERFLOW - Memory overflow \n
                XCP_ERR_ACCESS_DENIED   - Access denied
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_MemRead(Xcp_AdrPtr AddrPtrDst, Xcp_AdrPtrConst AddrPtrSrc, uint8 Length, uint8 ProtocolLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;
  uint32 DmeStatus;

  /* Remove when parameter used */
  XCP_PARAM_UNUSED(ProtocolLayerId);

  /* Read data by external function */
  /* MR12 RULE 11.4, 11.6 VIOLATION: rba_Dme_Read wants as first param an uint32 (address) but not a pointer, so we have to cast */
  DmeStatus = rba_Dme_Read((uint32)AddrPtrSrc, XcpAppl_Data[ProtocolLayerId].CalPage_u8, Length, AddrPtrDst, XcpAppl_DmeUser[ProtocolLayerId]);

  /* Check read operation status and convert to Xcp_ErrorCode */
  switch(DmeStatus)
  {
    case (uint32) RBA_DME_ST_FINISHED:
    {
      Error = XCP_NO_ERROR;
      break;
    }
    case (uint32) RBA_DME_ST_PAGE_NOT_VALID:
    {
      /* Set Error code. This error code is not available in ASAM for UPLOAD! */
      Error = XCP_ERR_PAGE_NOT_VALID;
      break;
    }
    case (uint32) RBA_DME_ST_REJECTED:
    {
      Error = XCP_ERR_CMD_BUSY;
      break;
    }
    case (uint32) RBA_DME_ST_BUSY:
    {
      Error = XCP_ERR_RES_TEMP_NOT_ACCESS;
      break;
    }
    default:
    {
      /* unknown return value from DME, set generic Error */
      Error = XCP_ERR_GENERIC;
      break;
    }
  }
  return(Error);
}


  #if (XCP_CALIBRATION_CAL == STD_ON)
/**
****************************************************************************************************
Write data from source to destination
\param in     : AddrPtrDst      - destination address
\param in     : AddrPtrSrc      - source address
\param in     : Length          - length of the data to read
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR            - All Ok, process finished successfully \n
                XCP_NO_RESPONSE         - Process started, but not finished \n
                XCP_ERR_MEMORY_OVERFLOW - Memory overflow \n
                XCP_ERR_ACCESS_DENIED   - Access denied
***************************************************************************************************/
/* MR12 RULE 8.13 VIOLATION: AddrPtrDst cannot be const as the data is modified in rba_Dme_Write */
Xcp_ErrorCode XcpAppl_MemWrite(Xcp_AdrPtr AddrPtrDst, Xcp_AdrPtrConst AddrPtrSrc, uint8 Length, uint8 ProtocolLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;
  uint32 DmeStatus;

  /* Remove when parameter used */
  XCP_PARAM_UNUSED(ProtocolLayerId);

  /* Write data by external function */
  /* MR12 RULE 11.4, 11.6 VIOLATION: rba_Dme_Write wants as first param an uint32 (address) but not a pointer, so we have to cast;
                                     the third argument needs to be a uint8-pointer, AddrPtrSrc is const - to avoid compiler-warning we cast to uint32 first */
  DmeStatus = rba_Dme_Write((uint32)AddrPtrDst, XcpAppl_Data[ProtocolLayerId].CalPage_u8, Length, (uint8*)((uint32)AddrPtrSrc), XcpAppl_DmeUser[ProtocolLayerId]);

  /* Check write operation status and convert to Xcp_ErrorCode */
  switch(DmeStatus)
  {
    case (uint32) RBA_DME_ST_FINISHED:
    {
      Error = XCP_NO_ERROR;
      break;
    }
    case (uint32) RBA_DME_ST_BUSY:
    {
      /* Request accepted, will be processed in background, do not send any response */
      Error = XCP_NO_RESPONSE;
      break;
    }
    case (uint32) RBA_DME_ST_OUT_OF_RAM:
    {
      Error = XCP_ERR_MEMORY_OVERFLOW;
      break;
    }
    case (uint32) RBA_DME_ST_PAGE_NOT_VALID:
    {
      /* Set Error code. This error code is not available in ASAM for DOWNLOAD! */
      Error = XCP_ERR_PAGE_NOT_VALID;
      break;
    }
    case (uint32) RBA_DME_ST_REJECTED:
    {
      Error = XCP_ERR_CMD_BUSY;
      break;
    }
    default:
    {
      Error = XCP_ERR_GENERIC;
      break;
    }
  }
  return(Error);
}


/**
****************************************************************************************************
Copy data from source to destination - background process
\param in     : ProtocolLayerId - protocol layer id
\return         XCP_NO_ERROR            - All Ok, process finished successfully \n
                XCP_NO_RESPONSE         - Process started, but not finished \n
                XCP_ERR_MEMORY_OVERFLOW - Memory overflow \n
                XCP_ERR_ACCESS_DENIED   - Access denied
***************************************************************************************************/
Xcp_ErrorCode XcpAppl_MemWriteMainFunction(uint8 ProtocolLayerId)
{
  /* Local variables */
  Xcp_ErrorCode Error;
  uint32 DmeStatus;

  /* Remove when parameter used */
  XCP_PARAM_UNUSED(ProtocolLayerId);

  /* command triggered to write */
  DmeStatus = rba_Dme_GetState(XcpAppl_DmeUser[ProtocolLayerId]);

  /* Check write operation status and convert to Xcp_ErrorCode */
  switch(DmeStatus)
  {
    case (uint32) RBA_DME_ST_FINISHED:
    {
      Error = XCP_NO_ERROR;
      break;
    }
    case (uint32) RBA_DME_ST_BUSY:
    {
      /* Request accepted, will be processed in background, do not send any response */
      Error = XCP_NO_RESPONSE;
      break;
    }
    case (uint32) RBA_DME_ST_OUT_OF_RAM:
    {
      Error = XCP_ERR_MEMORY_OVERFLOW;
      break;
    }
    case (uint32) RBA_DME_ST_IDLE:
    {
      Error = XCP_ERR_RES_TEMP_NOT_ACCESS;
      break;
    }
    default:
    {
      Error = XCP_ERR_GENERIC;
      break;
    }
  }
  return(Error);
}
  #endif /* (XCP_CALIBRATION_CAL == STD_ON) */
#endif /* (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON) */



/***************************************************************************************************
* Xcp_Timestamp.c_tpl filled out for MDG1
***************************************************************************************************/
#if (XCP_TIMESTAMP == STD_ON)
/**
****************************************************************************************************
Function returns the current value of the synchronous data transfer clock (timestamp). The data
transfer clock is a free running counter, which is never reset or modified and wraps around if an
overflow occurs. Behaviour of timestamp shall be according to configured "Timestamp Ticks" and
"Timestamp Unit".
\param in     : none
\return         timestamp
***************************************************************************************************/
uint32 XcpAppl_GetTimestamp(void)
{
  uint32 XcpAppl_CurrentTime_u32;

  /* Disable interrupts */
  SchM_Enter_Xcp_GetTimestamp();

  /* Get current timer value */
  XcpAppl_CurrentTime_u32 = Mcu_Rb_GetSysTimePart(TIM3);

  /* Calculate time elapsed since last read of timer value and add it to actual timestamp */
  /* MR12 RULE 10.4, 10.8 VIOLATION: RBA Library macro is used, this macro must not be changed (casting in this macro is correct) */
  XcpAppl_Timestamp_u32 += ((MCU_RB_TIM3TICKS_TO_US(XcpAppl_CurrentTime_u32-XcpAppl_PreviousTime_u32)*XCP_TIMESTAMP_TICKS)/(XCP_TIMESTAMP_UNIT/1000000u)); /*PRQA S 4118,4119*/ /* Cast from float to uint32: rounding is intended */

  /* Save current timer value */
  XcpAppl_PreviousTime_u32 = XcpAppl_CurrentTime_u32;

  /* Enable interrupts */
  SchM_Exit_Xcp_GetTimestamp();

  return XcpAppl_Timestamp_u32;
}
#endif /* (XCP_TIMESTAMP == STD_ON) */



/***************************************************************************************************
* Local functions
***************************************************************************************************/
#if ( (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM) \
   || ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)) )
/**
****************************************************************************************************
Function disables Cal and Stim feature depending of EcuSecu EcuMode
\param in     : none
\return         none
***************************************************************************************************/
static void XcpAppl_EcuSecuDisableCalStim(void)
{
  /* Local variables */
  boolean DisableCalStim = TRUE;
  /* function pointer to GetEcuMode function of EcuSecu */
  rba_EcuSecu_EcuMode_GetEcuMode_tfct *getEcuMode_pfn = NULL_PTR;
  /* pointer to MemLay info tab entry */
  rba_MemLay_InfoTable_tst *infoTable_ptr = NULL_PTR;


  /* get info table pointer from Memlay to determine ECU state application resp. series */
  if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, RBA_MEMLAY_ECUSECU_GETECUMODE, &infoTable_ptr) == (uint32)E_OK)
  {
    /* Get function pointer to GetEcuMode function of EcuSecu - cast between a pointer to function is needed */
    /* MISRA RULE 11.1 VIOLATION: Cast between a pointer to function is needed (CDG-MemLay-Demand) */
    getEcuMode_pfn = (rba_EcuSecu_EcuMode_GetEcuMode_tfct*) rba_MemLay_GetAddresPtrFromInfotableEntry(infoTable_ptr);

    if (getEcuMode_pfn != NULL_PTR)
    {
      /* call GetEcuMode function to determine ECU state application resp. series */
      /* NULL_PTR is used on purpose, according to EcuSecu doku this is supported */
      if (getEcuMode_pfn(NULL_PTR) == (uint32)RBA_ECUSECU_ECUMODE_APPLICATION_E)
      {
        /* ECU is in development mode -> nothing to do as XCP is per default active */
        DisableCalStim = FALSE;
      }
      else
      {
        /* ECU is in series mode -> CAL and STIM to be disabled if not already done */
        /* DisableCalStim = TRUE is set in beginning */
      }
    }
    else
    {
      /* Something went wrong, GetEcuMode function pointer could not be retrieved */
      /* DisableCalStim = TRUE is set in beginning */
    }
  }
  else
  {
    /* Something went wrong, pointer to memlay info table could not be retrieved */
    /* DisableCalStim = TRUE is set in beginning */
  }

  if (DisableCalStim != FALSE)
  {
    /* Disable CAL and STIM */

    /* Use of Xcp_SetControlMode not possible as we would get a recursion with the following path:
     * XcpAppl_Init -> XcpAppl_EcuSecuDisableCalStim.c -> Xcp_SetControlMode -> Xcp_Disconnect -> XcpAppl_Init */
    Xcp_GlobalNoInit.EnabledResources_u8 = (Xcp_GetControlMode() & ((uint8)~(XCP_RESOURCE_CALPAG|XCP_RESOURCE_STIM))) & XCP_RESOURCE_ENABLED;
  }
}
#endif

/* ------------------------------------------------------------------------ */
/* End section for code */

#define XCP_STOP_SEC_CALLOUT_CODE
#include "Xcp_MemMap.h"

#endif  /* #if (XCP_PRODUCT_LINE == XCP_PRODUCT_LINE_MDG1) */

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
* $
*********************************************************************************************************
</BASDKey>*/
