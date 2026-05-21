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
* $Name______:Xcp_Receive$
* $Variant___:AR40.17.2.0$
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
* Local function declarations
***************************************************************************************************/
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

static void Xcp_ConnectProtocolLayer(const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId);


/***************************************************************************************************
* Functions
***************************************************************************************************/
/**
****************************************************************************************************
This function processes the received XcpPacket and forwards it to a protcol layer
\param in     : XcpPacketPtr - pointer to data and length of received packet
\param in     : XcpTransportLayerId - id of transport layer which received data
\return         none
***************************************************************************************************/
void Xcp_Receive(const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId)
{
  /* Local variables */
  uint8 protLayerId;
  uint8 Pid_u8;

  XCP_DET_REPORT_ERROR((XcpTransportLayerId >= XCP_TL_IDS), XCP_RECEIVE_SID, XCP_E_INVALID_TRANSPORT_LAYER_ID);
  XCP_DET_REPORT_ERROR((XcpPacketPtr->SduDataPtr == NULL_PTR), XCP_RECEIVE_SID, XCP_E_NULL_POINTER);

  /* check: XCP enabled */
  if ((Xcp_GlobalNoInit.EnabledResources_u8 != 0))
  {
    protLayerId = Xcp_GlobalNoInit.Tl2PlRef_au8[XcpTransportLayerId];
    Pid_u8 = XcpPacketPtr->SduDataPtr[0];

    /* check whether transport layer is already connected to a protocol layer / slave instance */
    if (protLayerId != XCP_INVALID_PROTLAYER_ID)
    {
      XCP_DET_REPORT_ERROR((protLayerId >= XCP_PL_IDS), XCP_RECEIVE_SID, XCP_E_INVALID_PROTOCOL_LAYER_ID);
      XCP_DET_REPORT_ERROR((XCP_ACTIVE_TL_ID(protLayerId) != XcpTransportLayerId), XCP_RECEIVE_SID, XCP_E_INVALID_PROTOCOL_LAYER_ID);

      if(Pid_u8 >= XCP_PACKET_ID_CMD_MIN)
      {
        /* process the command */
        Xcp_ReceiveCommand(XcpPacketPtr, protLayerId);
      }
      else /* Frametype is a stim request */
      {
#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
        /* forward data to stim */
        Xcp_ReceiveStim(XcpPacketPtr, protLayerId);
#else
        XCP_DET_REPORT_ERROR_NO_RET(XCP_RECEIVE_SID, XCP_E_RX_STIM_DISABLED);
#endif
      }
    }
    /* not yet connected to protocol layer / slave instance */
    else if (  (Pid_u8 == 0xFF) /* connect command ?*/
            && (XcpPacketPtr->SduLength >= XCP_CMD_CONNECT_LENGTH) /* packet has the min length */
#if (XCP_CONNECT_TRANSPORT_LAYER_CALLOUT == STD_ON)
            && (XcpAppl_ConnectTransportLayer(XcpTransportLayerId) == E_OK) /* allowed to connect this TransportLayer */
#endif
            )
    {
      /* look for free protocol layer */
      Xcp_ConnectProtocolLayer(XcpPacketPtr, XcpTransportLayerId);
    }
    else
    {
      /* not yet connected, but not correct connect command */
      XCP_DET_REPORT_ERROR_NO_RET(XCP_RECEIVE_SID, XCP_E_CONNECT_FAILED);

      /* disconnect this Transport Layer */
      (void) Xcp_PlCfgConst.TlCfg[XcpTransportLayerId].TLDisconnect_pfct(XcpTransportLayerId);
    }
  }
  else /* no resources enabled */
  {
    /* do not process anything, XCP disabled */
    XCP_DET_REPORT_ERROR_NO_RET(XCP_RECEIVE_SID, XCP_E_RESOURCE_DISABLED);

    /* disconnect this Transport Layer */
    Xcp_GlobalNoInit.Tl2PlRef_au8[XcpTransportLayerId] = XCP_INVALID_PROTLAYER_ID;
    (void) Xcp_PlCfgConst.TlCfg[XcpTransportLayerId].TLDisconnect_pfct(XcpTransportLayerId);
  }
}


/***************************************************************************************************
* Local functions
***************************************************************************************************/
/**
****************************************************************************************************
This function looks for a free protocol layer and calls the connect command
\param in     : XcpPacketPtr - pointer to data and length of received packet
\param in     : XcpTransportLayerId - id of transport layer which received data
\return         none
***************************************************************************************************/
static void Xcp_ConnectProtocolLayer(const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId)
{
  /* local variables */
  uint8 protLayerId;

  /* Lock to make sure, other transportlayers do not connect at same time */
  SchM_Enter_Xcp_DaqRam();

  /* look for free protocol layer */
  for (protLayerId = 0; protLayerId < XCP_PL_IDS; protLayerId++)
  {
    if (  (XCP_ACTIVE_TL_ID(protLayerId) == 0xFF) /* free */
       || (XCP_ACTIVE_TL_ID(protLayerId) == XcpTransportLayerId) /* already connected to this TL */
       )
    {
      /* protocol layer found */
      /* save transport layer id in protocol layer */
      XCP_ACTIVE_TL_ID(protLayerId) = XcpTransportLayerId;
      /* save protocol layer id in lookup table */
      Xcp_GlobalNoInit.Tl2PlRef_au8[XcpTransportLayerId] = protLayerId;
      /* protocol layer is reserved, release lock now */
      SchM_Exit_Xcp_DaqRam();
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
      Xcp_InitDaqConfig(protLayerId);
#endif
      Xcp_NoInit[protLayerId].Session.DisconnectRequest_b = FALSE;
      /* save TransportLayerId and transport layer specific parameters */
      Xcp_NoInit[protLayerId].Session.MaxCto_u8 = Xcp_PlCfgConst.TlCfg[XcpTransportLayerId].MaxCto_u8;
      Xcp_NoInit[protLayerId].Session.MaxDto_u16 = Xcp_PlCfgConst.TlCfg[XcpTransportLayerId].MaxDto_u16;
      Xcp_NoInit[protLayerId].Session.MaxDto4Aligned_u16 = XCP_4BYTE_ALIGN(Xcp_NoInit[protLayerId].Session.MaxDto_u16);
#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
      Xcp_NoInit[protLayerId].Session.IdFieldType_en = Xcp_PlCfgConst.TlCfg[XcpTransportLayerId].IdFieldType_en;
#endif
      /* Call connect function */
      Xcp_CmdConnect(XcpPacketPtr, protLayerId);
      break;
    }
  }

  /* if end of for loop is reached without break */
  if (protLayerId >= XCP_PL_IDS)
  {
    /* no available protocol layer found */
    SchM_Exit_Xcp_DaqRam();
    XCP_DET_REPORT_ERROR_NO_RET(XCP_RECEIVE_SID, XCP_E_ALREADY_CONNECTED);
  }
}


#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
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
* $
*********************************************************************************************************
</BASDKey>*/
