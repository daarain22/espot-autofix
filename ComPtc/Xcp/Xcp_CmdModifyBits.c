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
* $Name______:Xcp_CmdModifyBits$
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
#if (XCP_CALIBRATION_CAL == STD_ON)

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This service handles the modify bits request and its response processing
\param in     : XcpPacket    - Pointer to the received command packet
\param in     : protLayerId  - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_CmdModifyBits(const PduInfoType* XcpPacket, uint8 protLayerId)
{
#if (XCP_COMMAND_MODIFY_BITS == STD_ON)
  /* Command variables */
  /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
  const Xcp_CmdModifyBits_t* const CmdPtr = (const Xcp_CmdModifyBits_t*) (void*) XcpPacket->SduDataPtr;

  /* Local variables */
  Xcp_ErrorCode Error;
  uint8 Length;
  uint32 A;
  uint16 MA;
  uint16 MX;
  uint8 S;

  /* Initial values */
  Length = sizeof(A);

  /* Read Data from current MTA */
  /* MR12 RULE 11.3 VIOLATION: Cast from uint32* to uint8* is no problem */
  Error = Xcp_MemRead((Xcp_AdrPtr)&A, Length, protLayerId);

  if (Error == XCP_NO_ERROR)
  {
    XCP_MTA(protLayerId) -= Length;

    MA = CmdPtr->ANDmask_u16;
    MX = CmdPtr->XORmask_u16;
    S  = CmdPtr->ShiftValue_u8;

    /* Algorithm from ASAM specification - parenthesis adapted to satisfy MISRA*/
    A = ( ( A & (~(((uint32)((uint16)~MA))<<S)) ) ^ (((uint32)MX)<<S) );

    /* Start write process */
    /* MR12 RULE 11.3 VIOLATION: Cast from uint32* to uint8* is no problem */
    Error = Xcp_MemWrite((Xcp_AdrPtrConst)&A, Length, protLayerId);

    /* Xcp_MemWrite modifies MTA if return value is XCP_NO_ERROR or XCP_NO_RESPONSE. So MTA must be reduced to old value. */
    if ((Error == XCP_NO_ERROR) || (Error == XCP_NO_RESPONSE))
    {
      XCP_MTA(protLayerId) -= Length;
    }
  }

  /* Send response */
  Xcp_DownloadRes(Error, protLayerId);

#else /* (XCP_COMMAND_MODIFY_BITS == STD_OFF) */
  XCP_PARAM_UNUSED(XcpPacket);
  /* Send negative response */
  Xcp_SendErrRes(XCP_ERR_CMD_UNKNOWN, protLayerId);
#endif
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#endif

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
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
