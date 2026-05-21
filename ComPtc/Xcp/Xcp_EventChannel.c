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
* $Name______:Xcp_EventChannel$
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

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function looks for daq lists in all protocol layers, that are configured for this eventchannel.\n
Depending on the direction of the DAQ, it will call Xcp_DaqEvent or Xcp_StimEvent, collecting the
status bits to return them to the caller
\param in     : XcpEventChannelNumber_u16    - eventchannel number to process
\return         Xcp_EventChannelStatus_t: \n
                status_u8: status bits for daq: \n
                -0x01: XCP_STATUSBIT_DAQ_STARTED: set, when DAQ is being processed \n
                -0x02: XCP_STATUSBIT_DAQ_ERR_OVERLOAD: set, when an overload occurs \n
                -0x10: XCP_STATUSBIT_STIM_STARTED: set, when STIM is being processed \n
                -0x20: XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE: set, when STIM does not have a complete set of data \n
                numOfReceivedStimdata_u8: counter, how many complete sets of STIM data have been received. \n
                  lowest counter will be taken, when there are several DAQ lists in this eventchannel
***************************************************************************************************/
/* HIS METRIC LEVEL VIOLATION IN Xcp_EventChannel: Function contains several necessary if statements. HIS metric compliance would decrease readability and maintainability. */
Xcp_EventChannelStatus_t Xcp_EventChannel(uint16 XcpEventChannelNumber_u16)
{
  /* Local variables */
  Xcp_DaqList_t* daqListPtr;
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  Xcp_EventChannelStatus_t StimEventChannelStatus;
#endif
  Xcp_EventChannelStatus_t retStatus;
  uint16 daqListNo;
  uint8  protLayerId;

  /* Initialization */
  retStatus.status_u8 = 0;
  retStatus.reserved_u16 = 0;
  retStatus.numOfReceivedStimdata_u8 = 0xFFu;

  for (protLayerId = 0; protLayerId < XCP_PL_IDS; protLayerId++)
  {
    /* check if global DAQ running */
    if ((XCP_SESSION_STATUS(protLayerId) & XCP_DAQ_RUNNING) == XCP_DAQ_RUNNING)
    {

      for (daqListNo = 0; daqListNo < (Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16); daqListNo++)
      {
        daqListPtr = &(XCP_DAQ(daqListNo, protLayerId));
        /** Start of DAQ Runtime measurement **/
        /* check if right DaqList and if DAQ running */
        if ( (daqListPtr->EventChannelNum_u16 == XcpEventChannelNumber_u16)
          && ((daqListPtr->Mode_u8 & XCP_DAQLISTMODE_RUNNING) == XCP_DAQLISTMODE_RUNNING)
           )
        {
          /* found EventChannel for processing */
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
          if (((daqListPtr->Mode_u8) & XCP_DAQLISTMODE_DIRECTION_STIM) == 0u)
          {
#endif
            /* process Daq event, collect status bits */
            retStatus.status_u8 |= Xcp_DaqEvent(daqListNo, protLayerId);
        /** End of DAQ Runtime measurement **/
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
          }
          else /* STIM */
          {
            StimEventChannelStatus = Xcp_StimEvent(daqListNo, protLayerId);
            /* collect status bits and call STIM event*/
            retStatus.status_u8 |= StimEventChannelStatus.status_u8;

            /* save the minimum of the received STIM data for returning to caller */
            retStatus.numOfReceivedStimdata_u8 = XCP_MIN(retStatus.numOfReceivedStimdata_u8, StimEventChannelStatus.numOfReceivedStimdata_u8);
          }
#endif
          /* only one Daq per protocol layer and EventChannel */
          break;
        }
      } /* end of for each Daq loop */

    } /*end of if ( (XCP_SESSION_STATUS(protLayerId) & XCP_DAQ_RUNNING) == XCP_DAQ_RUNNING )*/
  } /* end of for each protocol layer loop */

  if (retStatus.numOfReceivedStimdata_u8 == 0xFFu)
  {
    /* value is unchanged, set to zero */
    retStatus.numOfReceivedStimdata_u8 = 0;
  }
  return retStatus;
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define XCP_STOP_SEC_CODE_EVENTCHANNEL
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
* AR40.14.2.0; 0     15.09.2014 BSH4KOR
*   CSCRM00701273	[XCP] Access Protection (3) - add additional features
*   CSCRM00697131	[XCP] Validation check modification
*   CSCRM00701275	[Xcp][DGS] Use of "Complex Driver" for Can-Transmit used in 
*   XCP - PROTOTYPE -> not part of official CUBAS baseline
*   CSCRM00711252	[XCP] Rework SHORT_DOWNLOAD Command - Review
*   CSCRM00673748	[XCP] XCPonEth - Basic Feature TCP
*   CSCRM00708826	[XCP] XCPonEth - TCP review task
*   CSCRM00707653	[XCP] RxIndication with const pointer according to AR 4.1.3
*   CSCRM00701931	[ComPtc-Xcp][DGS] Disable STIM in series
*   CSCRM00701232	[ComPtc-Xcp][DGS] XCP ReadProtection setting validation in BCT
*    run
*   CSCRM00709667	[XCP] Review July baseline
*   CSCRM00701932	[ComPtc-Xcp][DGS] Review: Disable STIM in series
*   CSCRM00698380	[XCP] Compiler error if DAQ is turned off
*   CSCRM00664691	[XCP] Functions returning TRUE and FALSE should have 
*   Std_ReturnType or boolean
*   CSCRM00696249	[XCP] Rework SHORT_DOWNLOAD Command
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00692152	[XCP] Suffix "u" to be added in enumerator - review finding
*   CSCRM00696196	[XCP] Configuration variable for Xcp_Init shall be generated -
*    Part 1
*   CSCRM00692149	[XCP] Code coverage by enabling XcpOnEth.c file through 
*   workaround
*   CSCRM00694273	[XCP] Restructuring of BCT configuration -  Review
*   CSCRM00694769	[XCP] Review of XcpOnEth.c file for the uncovered code through
*    RTRT
*   CSCRM00694274	[XCP] Restructuring of BCT configuration - Test Plan
*   CSCRM00673731	[XCP] Command Free Daq shall work when DAQ is still running
*   CSCRM00691207	[XCP] Restructure XCPonCAN config
* 
* $
*********************************************************************************************************
</BASDKey>*/
