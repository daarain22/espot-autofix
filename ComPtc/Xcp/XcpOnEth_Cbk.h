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
* $Class_____:H$
* $Name______:XcpOnEth_Cbk$
* $Variant___:AR40.17.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _XCPONETH_CBK_H
#define _XCPONETH_CBK_H

/***************************************************************************************************
* Includes
***************************************************************************************************/


/***************************************************************************************************
* Defines/Macros
***************************************************************************************************/


/***************************************************************************************************
* Type definitions
***************************************************************************************************/


/***************************************************************************************************
* Variables
***************************************************************************************************/


/***************************************************************************************************
* Function prototypes
***************************************************************************************************/
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function is called by the lower layers when an AUTOSAR XCP PDU has been received
\param  in    : XcpRxPduId    - PduId that has been received
\param  in    : XcpRxPduPtr   - Pointer to received Pdu
\return         none
***************************************************************************************************/
extern void Xcp_SoAdIfRxIndication(PduIdType XcpRxPduId, const PduInfoType* XcpRxPduPtr);

/**
****************************************************************************************************
This function is called by the lower layers when SoConMode changes
\param  in    : SoConId       - Id of the socket connection
\param  in    : Mode          - new socket connection mode
\return         none
***************************************************************************************************/
extern void Xcp_SoConModeChg(SoAd_SoConIdType SoConId, SoAd_SoConModeType Mode);

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CODE_FAST
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This function is called by the lower layers when an AUTOSAR XCP PDU has been transmitted
\param  in    : XcpTxPduId    - PduId that has been transmitted
\return         none
***************************************************************************************************/
extern void Xcp_SoAdIfTxConfirmation(PduIdType XcpTxPduId);

#define XCP_STOP_SEC_CODE_FAST
#include "Xcp_MemMap.h"


#endif   /* #ifndef _XCPONETH_CBK_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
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
* AR40.11.0.0; 1     06.03.2014 BSH4KOR
*   CSCRM00623005	[XCP] Additional validation checks
*   CSCRM00628618	[XCP] Change generated function names to Eth and Fr
*   CSCRM00624230	[XCP] Command GET_COMM_MODE_INFO
*   CSCRM00611051	[XCP] Command SHORT_DOWNLOAD
*   CSCRM00611047	[XCP] Event (EV): EV_DAQ_OVERLOAD
*   CSCRM00625147	[XCP] Name change: Xcp_DaqProc -> Xcp_EventChannel
*   CSCRM00621084	[XCP] Necessary updates for A2L file generation
*   CSCRM00630986	[XCP] XcpProductLine Changes
*   CSCRM00628642	[XCP] Rework CalPage functions that Application has no access 
*   to internal variables
*   CSCRM00617345	[XCP] Rework Checksum functions
*   CSCRM00629272	[XCP] Rework Commands - Part 1
*   CSCRM00617919	[XCP] Rework Commands - Part 1
*   CSCRM00623049	[XCP] Rework of header include concept
*   CSCRM00617321	[XCP] Rework Seed & Key functions
*   CSCRM00611049	[XCP] Support all IDENTIFICATION_FIELD types
*   CSCRM00611052	[XCP] Support ODT_ENTRY size more than 4 bytes
*   CSCRM00634526	[XCP] TLCommand: PL function to forward command to TL
*   CSCRM00629273	[XCP] Transport Layer Buffering - CAN
*   CSCRM00629275	[XCP] Transport Layer Buffering - PL
*   CSCRM00633667	[XCP] XCP RAM resource calculation - correct values + 
*   evaluation
*   CSCRM00629281	[XCP] XcpOnCan - Only One TxPdu optimization.
*   CSCRM00629282	[XCP] XcpOnCan - Only One TxPdu optimization.
*   CSCRM00617315	[XCP] XCPonCAN - TL commands
*   CSCRM00628609	[XCP] XCPonCAN - TL commands
* 
* AR40.11.0.0; 0     07.02.2014 KHS4KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:XcpOnEth_Cbk$
**********************************************************************************************************************
</BASDKey>*/
