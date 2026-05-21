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
* $Name______:Xcp_CmdClearDaqList$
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


#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
/***************************************************************************************************
* Functions
***************************************************************************************************/

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This service handles to clear the DAQ List configuration. 
\param in     : XcpPacket       - received XcpPacket
\param in     : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_CmdClearDaqList(const PduInfoType* XcpPacket, uint8 protLayerId)
{

  XCP_PARAM_UNUSED(XcpPacket);
  /* Static DAQ is not supported and Xcp slave always sends error code with XCP_ERR_OUT_OF_RANGE */
  Xcp_SendErrRes(XCP_ERR_OUT_OF_RANGE, protLayerId);

}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

#endif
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
* AR40.11.0.0; 1     25.03.2014 BSH4KOR
*   CSCRM00636466	[XCP] Bugfix-request for 2014-02
*   CSCRM00645902	[XCP] Bugfix-request for 2014-02: Harware Testing
*   CSCRM00643570	[XCP] Bugfix-request for 2014-02 : Cubec compatibility check
*   CSCRM00643019	[XCP] Bugfix-request for 2014-02 - additional validation check
* 
* AR40.11.0.0; 0     07.02.2014 KHS4KOR
*   CSCRM00602306	[XCP] ParamDef-Configuration rework - ParamDef
*   CSCRM00605025	[XCP] Script file shall be modified.
*   CSCRM00611592	[XCP] A2L-file for XCP V1.1 and XCP V1.0 along with XCP1.2
*   CSCRM00611950	[XCP] DGS integration code must not be active for non DGS 
*   product lines
*   CSCRM00599221	[XCP] Protocol Layer Rework - global variables
*   CSCRM00617277	[XCP] XcpOnCan Transport Layer Transmit - Packet buffering
*   CSCRM00614081	[XCP] MDG1C: XCP: BCT generates to many entries in 
*   Xcp_PduTxConfigTable_as in case of Can-PBS usage
*   CSCRM00617302	[XCP] Redesign separation protocol layer <-> transport layer
*   CSCRM00609284	[XCP] Xcp script file changes for PL and TL.
*   CSCRM00611554	[XCP] Validation checks for XCP V1.1 and XCP V1.0
*   CSCRM00600056	[XCP] A2L-File XCP1.2 generation without Xcp_Export.xml
*   CSCRM00602307	[XCP] ParamDef-Configuration rework - validator
*   CSCRM00611538	[XCP] Generate ID and BAMF rework
*   CSCRM00599222	[XCP] Protocol Layer Rework - Queue
* 
* AR40.9.0.0; 1     28.08.2013 KHS4KOR
*   CSCRM00559337	[XCP] Static DAQ lists shall not be supported
*   CSCRM00559823	[XCP] COMM_MODE_BASIC shall not be configured directly in BCT
*   CSCRM00563700	[XCP] Replace BCT parameter "Resource" with separated feature 
*   settings
* 
* AR40.9.0.0; 0     02.08.2013 BIJ4KOR
*   CSCRM00555224:[XCP4.0][DGS] Introduce CalWup feature
*   CSCRM00553251:[XCP4.0] Introduction of MemMap concept - Step 1
*   CSCRM00553252:[XCP4.0] Introduction of MemMap concept - Step 2
*   CSCRM00553253:[XCP4.0] Introduction of MemMap concept - Step 3
* 
* AR40.7.0.0; 0     05.03.2013 RV82SI
*   Change length parameter size and pointer casting to avoid 
*   copy problems in big endian models
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
