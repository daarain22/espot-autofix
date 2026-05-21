/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2015. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Xcp$
* $Class_____:C$
* $Name______:Xcp_CmdUserCmd$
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
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This command is user defined command
\param in     : XcpPacket    - Pointer to the received command packet
\param in     : protLayerId  - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_CmdUserCmd(const PduInfoType* XcpPacket, uint8 protLayerId)
{
#if (XCP_COMMAND_USER_CMD == STD_ON)
  /* Local variables */
  Xcp_ErrorCode Error;
  uint8 ResLength;

  /* Call application function to get complete response */
  Error = XcpAppl_UserCmd(XcpPacket->SduDataPtr, (uint8)XCP_MIN(XcpPacket->SduLength,255u), XCP_RES_BUFFER_PTR(protLayerId), &ResLength, protLayerId);

  if (Error == XCP_NO_ERROR)
  {
    /* Updated response data already in XcpAppl_UserCmd */
    /* Update Response length */
    XCP_RES_BUFFER_LENGTH(protLayerId) = ResLength;
    Xcp_SendRes(protLayerId);
  }
  else
  {
    /* Send negative response */
    Xcp_SendErrRes(Error, protLayerId);
  }

#else /* (XCP_COMMAND_USER_CMD == STD_OFF) */
  XCP_PARAM_UNUSED(XcpPacket);
  /* Send negative response */
  Xcp_SendErrRes(XCP_ERR_CMD_UNKNOWN, protLayerId);
#endif
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
