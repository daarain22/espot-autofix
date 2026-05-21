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
* $Name______:Xcp_CmdDownload$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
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
#if(XCP_CALIBRATION_CAL == STD_ON)
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function initializes all parameters used by Download command
\param in     : protLayerId  - Protocol Layer id
\return         none
***************************************************************************************************/
void Xcp_InitDownload(uint8 protLayerId)
{
  /* Initialize command parameters */
  #if (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)
  Xcp_Cleared[protLayerId].Mem.DownloadSize_u8 = 0;
  #endif
  #if (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON)
  Xcp_Cleared[protLayerId].Mem.RemainingSize_u8 = 0;
  Xcp_Cleared[protLayerId].Mem.ReceivedSize_u8 = 0;
  #endif
  #if ( (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_OFF) && (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_OFF) )
  XCP_PARAM_UNUSED(protLayerId);
  #endif
}

/**
****************************************************************************************************
This command writes data into memory (download data from master to slave)
\param in     : XcpPacket    - Pointer to the received command packet
\param in     : protLayerId  - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_CmdDownload(const PduInfoType* XcpPacket, uint8 protLayerId)
{
  /* Command variables */
  /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
  const Xcp_CmdDownload_t* const CmdPtr = (const Xcp_CmdDownload_t*) (void*) XcpPacket->SduDataPtr;

  /* Local variables */
  Xcp_ErrorCode Error;

  #if (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON)
  /* Clear remaining size because new Download sequence is started */
  Xcp_Cleared[protLayerId].Mem.RemainingSize_u8 = 0;
  #endif

  /* Check if block download shall be used */
  if(CmdPtr->NumOfDataElements_u8 > (XCP_MAXCTO(protLayerId) - 2))
  {
    /* Check if Block Download is supported */
  #if (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON)
    /* Check if length of the XcpPacket is valid */
    if (XcpPacket->SduLength >= XCP_MAXCTO(protLayerId))
    {
      /* Copy data to global buffer */
      Xcp_MemCopy(Xcp_Cleared[protLayerId].Mem.DownloadBuffer_au8, CmdPtr->DataElement_au8, XCP_MAXCTO(protLayerId) - 2);

      /* set requested size to write to maximum */
      Xcp_Cleared[protLayerId].Mem.RemainingSize_u8 = CmdPtr->NumOfDataElements_u8 - (XCP_MAXCTO(protLayerId) - 2);
      Xcp_Cleared[protLayerId].Mem.ReceivedSize_u8 = XCP_MAXCTO(protLayerId) - 2;

      /* No response, waiting for the rest of data */
      Error = XCP_NO_RESPONSE;
    }
    else
    {
      /* Command Syntax error - Xcp Packet too short */
      Error = XCP_ERR_CMD_SYNTAX;
    }
  #else
    /* Set error code */
    Error = XCP_ERR_OUT_OF_RANGE;
  #endif /* XCP_BLOCK_TRANSFER_DOWNLOAD */
  }
  else
  {
    /* Check if any elements in packet and the packet is big enough to contain them */
    if ((CmdPtr->NumOfDataElements_u8 > 0u) && (CmdPtr->NumOfDataElements_u8 <= (XcpPacket->SduLength - 2u)))
    {
      /* Start write process */
      Error = Xcp_MemWrite(CmdPtr->DataElement_au8, CmdPtr->NumOfDataElements_u8, protLayerId);
    }
    else
    {
      /* Invalid command syntax */
      Error = XCP_ERR_CMD_SYNTAX;
    }
  }

  /* Send response */
  Xcp_DownloadRes(Error, protLayerId);
}

/**
****************************************************************************************************
This function sends response of download commands
\param in     : Error        - Errors if any else XCP_NO_ERROR
\param in     : protLayerId  - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_DownloadRes(Xcp_ErrorCode Error, uint8 protLayerId)
{
  /* Check if all OK */
  if (Error == XCP_NO_ERROR)
  {
    /* Send positive response */
    Xcp_SendPosRes(protLayerId);
  }
  else if (Error == XCP_NO_RESPONSE)
  {
    /* Nothing to do. Just waiting for background process to be finished */
  }
  /* Check if Block Download is supported */
  #if (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON)
  else if (Error == XCP_ERR_SEQUENCE)
  {
    /* Command variables */
    /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
    Xcp_ErrResDownloadNext_t* ResPtr = (Xcp_ErrResDownloadNext_t*) (void*) XCP_RES_BUFFER_PTR(protLayerId);

    /* Prepare data for response */
    XCP_RES_BUFFER_LENGTH(protLayerId) = XCP_ERR_SEQ_DOWNLOAD_NEXT_LENGTH;
    ResPtr->PacketId_u8 = XCP_PACKET_ID_ERR;
    ResPtr->ErrCode_u8 = (uint8) Error;
    ResPtr->NumOfDataElements_u8 = Xcp_Cleared[protLayerId].Mem.RemainingSize_u8;

    /* Send response */
    Xcp_SendRes(protLayerId);
  }
  #endif /* #if (XCP_BLOCK_TRANSFER_DOWNLOAD == STD_ON) */
  else
  {
    /* Reset download parameters */
    Xcp_InitDownload(protLayerId);

    /* Send error */
    Xcp_SendErrRes(Error, protLayerId);
  }
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     29.07.2015 BSH4KOR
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
* AR40.14.0.0; 0     02.07.2014 KHS4KOR
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
*   CSCRM00677782	[XCP] XCPonEth - UDP Frame concatenation switch needed
*   CSCRM00675639	[XCP] Test cases for STIM feature
*   CSCRM00680610	[CUBAS][XCP] CDG-SMT identification in BAMF
*   CSCRM00677570	[XCP] Xcp component review for April and May baseline tasks
*   CSCRM00683211	[XCP] Quality Artefacts for new development - Test Plan
*   CSCRM00678753	[XCP] XCP1.0: several different transportlayers must be 
*   supported by validator/generator
*   CSCRM00678378	[XCP] Generate ID: set api shall be changed to fwd api
*   CSCRM00666975	[XCP] All CAL_PAGE fuctionality must be moved to template 
*   function
*   CSCRM00678106	[XCP] PacketType -> PacketId
*   CSCRM00686058	[XCP] Long lock around transmission
*   CSCRM00686166	[XCP] remove MISRA warnings
*   CSCRM00683690	[XCP] [DGS] PD/ED support with one HEX-File - A2L file changes
*   CSCRM00676834	[XCP] Test shall be done according to DGS Test specification.
*   CSCRM00683238	[XCP] Quality Artefacts for new development - RTRT
*   CSCRM00680944	[XCP][DGS] Provide finished timestamp solution
*   CSCRM00688933	[XCP] Requirement Tracablility Matrix and QAC shall be done
*   CSCRM00656391	[XCP] [DGS] PD/ED support with one HEX-File
*   CSCRM00688201	[ComPtc-Xcp] [DGS] Restructuring of BCT configuration - 
*   separation of project specific parameters
*   CSCRM00644553	[XCP] XCPonEth - UDP Frame concatenation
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
* $
*********************************************************************************************************
</BASDKey>*/
