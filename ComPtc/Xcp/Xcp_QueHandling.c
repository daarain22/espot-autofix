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
* $Name______:Xcp_QueHandling$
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
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
/**
****************************************************************************************************
Function creates queue for the requested size
\param in     : DaqListPtr - daqlist pointer
\param in     : Size_u16  - queue size
\return         none
***************************************************************************************************/
void Xcp_CreateQue(Xcp_DaqList_t* DaqListPtr, uint16 Size_u16)
{
  /* initialize first ODT to read */
  DaqListPtr->DaqListQuePos.ReadNextOdt_u16 = DaqListPtr->OdtFirst_u16;
  /* Assign the size of the que */
  DaqListPtr->DaqListQuePos.QueSize_u16 = Size_u16;

}


/**
****************************************************************************************************
Function initializes queue of given daq list, resetting all values for queue and stim buffers
\param in : daqListNo_u16 - daq list number
\param in : protLayerId   - protocol layer id
\return     none
***************************************************************************************************/
void Xcp_InitDaqQueue(uint16 daqListNo_u16, uint8 protLayerId)
{
  /* local variables */
  Xcp_DaqList_t* daqListPtr;

  daqListPtr = &(XCP_DAQ(daqListNo_u16, protLayerId));
  /* initialize the ReadPos and WritePos */
  daqListPtr->DaqListQuePos.ReadPos_u16  = 0;
  daqListPtr->DaqListQuePos.WritePos_u16 = 0;
  daqListPtr->DaqListQuePos.ReadNextOdt_u16 = daqListPtr->OdtFirst_u16;

  #if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  /* enter lock to change buffers */
  SchM_Enter_Xcp_BufferAccessActiveNoNest();
  daqListPtr->BufferInfo.BufferNumReadActive_u8  = 0xFFu;
  daqListPtr->BufferInfo.BufferNumReadNext_u8    = 0xFFu;
  daqListPtr->BufferInfo.BufferNumWriteActive_u8 = 0xFFu;
  daqListPtr->BufferInfo.OdtReceiveCtr_u8        = 0x0u;
  daqListPtr->BufferInfo.CntStimReceived_u8      = 0x0u;
  /* set bit, that no complete data set has been received */
  daqListPtr->BufferInfo.Status_u8 = (daqListPtr->BufferInfo.Status_u8 | XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE);
  /* exit lock around buffer access */
  SchM_Exit_Xcp_BufferAccessActiveNoNest();
  #endif
}


#endif /* (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON) */

/**
****************************************************************************************************
Function clears all queues and response buffers of given protocol layer
\param in : protLayerId - protocol layer id
\return     none
***************************************************************************************************/
void Xcp_QueClearAll(uint8 protLayerId)
{
  /* set spin lock to avoid problems by queue processing */
  SchM_Enter_Xcp_SendingLong();
  SchM_Enter_Xcp_SendingShort();

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  {
    /* Local variables */
    uint16 daqListNo_u16;

    /* empty DAQ queues */
    for (daqListNo_u16=0; daqListNo_u16 < (Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16); daqListNo_u16++)
    {
      Xcp_InitDaqQueue(daqListNo_u16, protLayerId);
    }
  }
#endif
  /* clear response buffer */
  XCP_RES_BUFFER_LENGTH(protLayerId) = 0;
  /* clear event buffer */
  XCP_EV_BUFFER_LENGTH(protLayerId)  = 0;

  /* reset transmission pending flag */
  Xcp_Cleared[protLayerId].TxPending_b = FALSE;

  /* release lock */
  SchM_Exit_Xcp_SendingShort();
  SchM_Exit_Xcp_SendingLong();
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)

#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Function increments index of the next available available queue
\param in     : DaqListPtr - daqlist pointer
\return         none
***************************************************************************************************/
void Xcp_QueReadNext(Xcp_DaqList_t* DaqListPtr)
{
  /* local variables */
  Xcp_Que_t* DaqListQuePos;

  /* fetch QueuePos pointer for faster access */
  DaqListQuePos = &(DaqListPtr->DaqListQuePos);

  /* Check if was the end of the que */
  if (DaqListQuePos->ReadPos_u16 == (DaqListQuePos->QueSize_u16 - 1))
  {
    /* end of the Queue is reached */
    DaqListQuePos->ReadPos_u16 = 0;
  }
  else
  {
    /* increment index to the next available buffer */
    DaqListQuePos->ReadPos_u16++;
  }

  /* check if last ODT */
  if ( DaqListQuePos->ReadNextOdt_u16 == ((DaqListPtr->OdtFirst_u16 + DaqListPtr->OdtCnt_u8) - 1) )
  {
    /* reset to first ODT */
    DaqListQuePos->ReadNextOdt_u16 = DaqListPtr->OdtFirst_u16;
  }
  else
  {
    /* increment to next ODT */
    DaqListQuePos->ReadNextOdt_u16++;
  }
}

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function set back the given daq queue, e.g. in case of an unsuccessful transmit
\param in : DaqListPtr - daqlist pointer
\return     none
***************************************************************************************************/
void Xcp_QueSetBack(Xcp_DaqList_t* DaqListPtr)
{
  /* local variables */
  Xcp_Que_t* DaqListQuePos;

  /* fetch QueuePos pointer for faster access */
  DaqListQuePos = &(DaqListPtr->DaqListQuePos);

  /* Check if it was the beginning of the que */
  if (DaqListQuePos->ReadPos_u16 != 0)
  {
    /* decrement index to the latest buffer */
    DaqListQuePos->ReadPos_u16--;
  }
  else
  {
    /* set to the end of queue */
    DaqListQuePos->ReadPos_u16 = DaqListQuePos->QueSize_u16 - 1;
  }

  /* check if first ODT */
  if ( DaqListQuePos->ReadNextOdt_u16 == DaqListPtr->OdtFirst_u16 )
  {
    /* reset to last ODT */
    DaqListQuePos->ReadNextOdt_u16 = (DaqListPtr->OdtFirst_u16 + DaqListPtr->OdtCnt_u8) - 1;
  }
  else
  {
    /* decrement to previous ODT */
    DaqListQuePos->ReadNextOdt_u16--;
  }
}

#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

#endif /* (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON) */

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
* AR40.12.0.0; 0     29.05.2014 BSH4KOR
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
