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
* $Name______:Xcp_CmdAllocOdt$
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


#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)

/***************************************************************************************************
* Local function declarations
***************************************************************************************************/
#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"
static void Xcp_InitDaqOdt(uint16 daqListNo_u16, uint8 protLayerId);
#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Functions
***************************************************************************************************/

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
This service handles ODT allocation required by the DAQ List.
\param in     : XcpPacket       - received XcpPacket
\param in,out : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_CmdAllocOdt(const PduInfoType* XcpPacket, uint8 protLayerId)
{
  /* Command variables */
  /* MR12 RULE 11.5 VIOLATION: The calling layers ensure 4-Byte-Alignment. This cast allows easier (= safer) access to the data in the buffer */
  const Xcp_CmdAllocOdt_t* const CmdPtr = (const Xcp_CmdAllocOdt_t*) (void*) XcpPacket->SduDataPtr;

  /* Local variables */
  Xcp_ErrorCode Error;
  uint8 ODTCount = CmdPtr->OdtCount_u8;

  /* Check if the previous state is correct */
  if (Xcp_NoInit[protLayerId].DaqConfig.DaqState_en == XCP_DAQ_STATE_ALLOC_DAQ)
  {
    Xcp_NoInit[protLayerId].DaqConfig.DaqState_en = XCP_DAQ_STATE_ALLOC_ODT;
  }

  /* ALLOC_ODT command must be received after an ALLOC_DAQ or an ALLOC_ODT */
  if (Xcp_NoInit[protLayerId].DaqConfig.DaqState_en != XCP_DAQ_STATE_ALLOC_ODT)
  {
    /* Send error response ERR_SEQUENCE. Next possible command for DAQ must be FREE_DAQ. */
    Error = XCP_ERR_SEQUENCE;
  }
  else if(  (ODTCount == 0)
         || (CmdPtr->DaqListNum_u16 >= Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16) /* DAQ list must exist. */
         || (ODTCount > XCP_ODT_COUNT_DAQ) /* ODT_COUNT must be in range 0x00-0xFC */
         || (
#if (XCP_IDFIELD_OTHER_THAN_ABSOLUTE == STD_ON)
              /* If identification field is absolute the total number of ODTs can't be bigger than the 0xFC. */
              (Xcp_NoInit[protLayerId].Session.IdFieldType_en == XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE) &&
#endif
              ((Xcp_NoInit[protLayerId].DaqConfig.OdtCnt_u16 + ODTCount) > XCP_ODT_COUNT_DAQ)
            )
          )
  {
    /* Wrong parameters. Send ERR_OUT_OF_RANGE. */
    Error = XCP_ERR_OUT_OF_RANGE;
  }
  /* Check if ALLOC_ODT was already receive for this DaqList */
  else if (XCP_DAQ_ODTCNT(CmdPtr->DaqListNum_u16, protLayerId) != 0)
  {
    /* Send error response ERR_SEQUENCE. */
    Error = XCP_ERR_SEQUENCE;
  }
  /* If there is not enough memory to allocate this list, send negative response */
  else if (Xcp_DaqRamCheck(0, ODTCount, 0, protLayerId) == FALSE)
  {
    /* Not sufficient memory. Send ERR_MEMORY_OVERFLOW. */
    Error = XCP_ERR_MEMORY_OVERFLOW;
  }
  else
  {
    /* Store data to DaqList */
    XCP_DAQ_ODTFIRST(CmdPtr->DaqListNum_u16, protLayerId) = Xcp_NoInit[protLayerId].DaqConfig.OdtCnt_u16;
    XCP_DAQ_ODTCNT(CmdPtr->DaqListNum_u16, protLayerId) = ODTCount;
    /* Add OdtCount to global OdtCnt */
    Xcp_NoInit[protLayerId].DaqConfig.OdtCnt_u16 += ODTCount;
    /* Initialize Odts for current DaqList */
    Xcp_InitDaqOdt(CmdPtr->DaqListNum_u16, protLayerId);
    /* Prepare positive response. */
    Error = XCP_NO_ERROR;
  }

  if (Error == XCP_NO_ERROR)
  {
    /* Send positive response */
    Xcp_SendPosRes(protLayerId);
  }
  else
  {
    /* Send negative response */
    Xcp_SendErrRes(Error, protLayerId);
  }
}


/***************************************************************************************************
* Local functions
***************************************************************************************************/

/**
****************************************************************************************************
This function initializes the ODT for current DAQ.
\param in     : daqListNo_u16   - absolute DaqList number
\param in     : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
static void Xcp_InitDaqOdt(uint16 daqListNo_u16, uint8 protLayerId)
{
  /* Initialize Odt array with 0 for given DaqList number */
  Xcp_MemSet(&XCP_ODT(XCP_DAQ_ODTFIRST(daqListNo_u16, protLayerId), protLayerId), 0, XCP_DAQ_ODTCNT(daqListNo_u16, protLayerId) * XCP_SIZEOF_ODT);
}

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
