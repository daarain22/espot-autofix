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
* $Name______:Xcp$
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

#define XCP_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
Xcp_NoInit_t         Xcp_NoInit[XCP_PL_IDS];
Xcp_GlobalNoInit_t   Xcp_GlobalNoInit;
#define XCP_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"

#define XCP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"
Xcp_Cleared_t        Xcp_Cleared[XCP_PL_IDS];
#define XCP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Xcp_MemMap.h"


/***************************************************************************************************
* Functions
***************************************************************************************************/

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Scheduled function of the XCP module
\param in     : none
\return         none
***************************************************************************************************/
void Xcp_MainFunction(void)
{
  /* Local variables */
  uint8 ProtocolLayerId;
  uint8 TransportLayerId;
  boolean connected;

  /* initilization */
  connected = FALSE;

  /* Do for all protocol layers */
  for (ProtocolLayerId = 0; ProtocolLayerId < XCP_PL_IDS; ProtocolLayerId++)
  {
    if ( (Xcp_NoInit[ProtocolLayerId].Session.XcpState_en == XCP_STATE_CONNECTED)
    /*|| (Xcp_NoInit[ProtocolLayerId].Session.XcpState_en == XCP_STATE_RESUME)*/
       )
    {
      connected = TRUE;
#if ( (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM) \
   || ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)) )
      /* Check the cancellation status from SYNCH command and Initialize and cancel the background action */
      if(Xcp_Cleared[ProtocolLayerId].CancelStatus_b == TRUE)
      { /* Cancel requested, so reinitialize the component */
        if (XcpAppl_Init(Xcp_GlobalNoInit.InitStatus_u8, ProtocolLayerId) == E_OK)
        {
          /* Cancellation done */
          Xcp_Cleared[ProtocolLayerId].CancelStatus_b = FALSE;
          /* Send Synch response */
          Xcp_SendErrRes(XCP_ERR_CMD_SYNCH, ProtocolLayerId);
        }
      }
#endif
#if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
      Xcp_BuildChecksumMainFunction(ProtocolLayerId);
#endif
#if((XCP_CALIBRATION_CAL == STD_ON) && (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON))
      /* Download background process */
      Xcp_MemWriteMainFunction(ProtocolLayerId);
#endif
      /* Xcp_TxConfirmation() is expected shortly after call to Xcp_Transmit(). */
      /* If TxConfirmation is lost in lower layer, Wait4TxConfCtr must be reset to prevent endless waiting. */
      SchM_Enter_Xcp_SendingLong();
      SchM_Enter_Xcp_SendingShort();
      if (Xcp_Cleared[ProtocolLayerId].Wait4TxConfCtr_u8 > 0)
      {
        Xcp_Cleared[ProtocolLayerId].Wait4TxConfCtr_u8--;
      }
      SchM_Exit_Xcp_SendingShort();
      SchM_Exit_Xcp_SendingLong();
      /* Retrigger transmit in case previous transmit was E_NOT_OK */
      /* Xcp_RetriggerTransmit(ProtocolLayerId); */
    }

    /* Disconnect the transport layers with active disconnect request. */
    if ((Xcp_NoInit[ProtocolLayerId].Session.DisconnectRequest_b == TRUE) && (XCP_RES_BUFFER_LENGTH(ProtocolLayerId) == 0u))
    {
      /* Call TL disconnect function. */
      TransportLayerId = XCP_ACTIVE_TL_ID(ProtocolLayerId);
      if (TransportLayerId < XCP_TL_IDS)
      {
        if (Xcp_PlCfgConst.TlCfg[TransportLayerId].TLDisconnect_pfct(TransportLayerId) == E_OK)
        {
          /* Set DisconnectRequest to FALSE because transport layer has disconnected successful. */
          Xcp_NoInit[ProtocolLayerId].Session.DisconnectRequest_b = FALSE;
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
          /* remove protocol layer from ram section */
          Xcp_InitDaqConfig(ProtocolLayerId);
#endif
          /* reset connection TL -> PL */
          Xcp_GlobalNoInit.Tl2PlRef_au8[TransportLayerId] = XCP_INVALID_PROTLAYER_ID;
          XCP_ACTIVE_TL_ID(ProtocolLayerId) = 0xFF;
        }
      }
      else /* not a valid TL ID */
      {
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
        /* remove protocol layer from ram section */
        Xcp_InitDaqConfig(ProtocolLayerId);
#endif
        /* Set DisconnectRequest to FALSE to avoid cyclic call of the TL disconnect functions. */
        Xcp_NoInit[ProtocolLayerId].Session.DisconnectRequest_b = FALSE;
        XCP_ACTIVE_TL_ID(ProtocolLayerId) = 0xFF;
      }
    }
  }

  /* execute only, if at least one protocol layer is connected */
  if (connected == TRUE)
  {
#if( (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON) && (XCP_DAQRAM_SHIFTING == STD_ON) )
    /* call function for moving of protocol layer */
    Xcp_DaqRamMainMovePL();
#endif
#if ((XCP_ON_CAN_ENABLED == STD_ON)&&(XCP_CAN_TL_TRANSMIT_BUFFER == STD_ON))
    /* Main function for XcpOnCan buffered transmission */
    Xcp_CanMainFunction();
#endif
#if (XCP_TIMESTAMP == STD_ON)
    /* call timestamp periodically to prevent time jumps if used timestamp counter wraps around */
    (void)XcpAppl_GetTimestamp();
#endif
  }
}

/**
****************************************************************************************************
Disconnect XCP protocol layer
\param in     : protLayerId     - Protocol Layer Id
\return         none
***************************************************************************************************/
void Xcp_Disconnect(uint8 protLayerId)
{
  /* Protect write access to SESSION_STATUS */
  SchM_Enter_Xcp_SessionStatusAccessNoNest();
  /* reset session status */
  XCP_SESSION_STATUS(protLayerId) = 0x00;
  SchM_Exit_Xcp_SessionStatusAccessNoNest();

  /* Disconnect Protocol layer */
  Xcp_NoInit[protLayerId].Session.XcpState_en = XCP_STATE_DISCONNECTED;
  /* clear response buffer */
  XCP_RES_BUFFER_LENGTH(protLayerId) = 0;
  /* clear event buffer */
  XCP_EV_BUFFER_LENGTH(protLayerId)  = 0;
  /* reset transmission pending flag */
  Xcp_Cleared[protLayerId].TxPending_b = FALSE;
#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)
  /* mark DAQ configuration to be stopped */
  Xcp_GlobalNoInit.DaqConfigStopped_b = TRUE;
  #if (XCP_DAQRAM_SHIFTING == STD_ON)
  Xcp_DaqRamResetShift(protLayerId);
  #endif
  /* reset daq command sequence */
  Xcp_NoInit[protLayerId].DaqConfig.DaqState_en = XCP_DAQ_STATE_NO_DAQ;
#endif
#if ( (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM) \
   || ((XCP_CALIBRATION_CAL == STD_ON) && (XCP_UPLOAD_DOWNLOAD_MEMORY_ACCESS_BY_APPL == STD_ON)) )
  /* Set the status of background cancellation to FALSE */
  Xcp_Cleared[protLayerId].CancelStatus_b = FALSE;
  /* Call application function to initialize and cancel background request */
  (void)XcpAppl_Init(Xcp_GlobalNoInit.InitStatus_u8, protLayerId);
#endif
  /* Call command initialization functions */
  Xcp_InitUpload(protLayerId);
#if(XCP_CALIBRATION_CAL == STD_ON)
  Xcp_InitDownload(protLayerId);
#endif
#if (XCP_CHECKSUM_TYPE != XCP_CHECKSUM_TYPE_NO_CHECKSUM)
  Xcp_InitChecksum(protLayerId);
#endif
#if(XCP_SEED_AND_KEY == STD_ON)
  Xcp_InitSeedKey(protLayerId);
#endif
}

/**
****************************************************************************************************
This function will return the actual status of XCP:\n
- connected if any protocol layer is connected \n
- daq state \n
- stim state
\param in     : none
\return         Xcp_GetState_t: \n
                - XcpState_en: XCP_STATE_DISCONNECTED or XCP_STATE_CONNECTED \n
                - DaqState_u8: \n
                0x01 XCP_STATE_DAQ_HAS_STOPPED: daq config has been stopped / changed since last call \n
                - StimState_u8: \n
                0x01 XCP_STATE_DAQ_HAS_STOPPED: daq config has been stopped / changed since last call \n
                0x02 XCP_STATE_ALL_STIM_DATA_RECEIVED: all stim daq lists have a complete data set \n
                - reserved_u8: for future use, no viable output
***************************************************************************************************/
Xcp_GetState_t Xcp_GetState(void)
{
  /* Local variables */
  Xcp_GetState_t retVal;
  uint16 stimCtr;
  uint8_least  protLayerId;


  /* initialization */
  retVal.XcpState_en  = XCP_STATE_DISCONNECTED;
  retVal.DaqState_u8  = 0;
  retVal.StimState_u8 = XCP_STATE_ALL_STIM_DATA_RECEIVED;
  retVal.reserved_u8  = 0;

  stimCtr = 0;

  /* loop through all protocol layers */
  for (protLayerId = 0; protLayerId < XCP_PL_IDS; protLayerId++)
  {
    if ( (Xcp_NoInit[protLayerId].Session.XcpState_en != XCP_STATE_DISCONNECTED)
      && (Xcp_NoInit[protLayerId].Session.XcpState_en != XCP_STATE_DISABLED)
       )
    {
      /* at least one protocol layer is connected */
      retVal.XcpState_en = Xcp_NoInit[protLayerId].Session.XcpState_en;
      break;
    }
  }

#if (XCP_SYNCHRONOUS_DATA_STIMULATION_STIM == STD_ON)
  {
    Xcp_DaqList_t* daqListPtr;
    uint16_least  daqNum;

    while ((protLayerId < XCP_PL_IDS) && ((retVal.StimState_u8 & XCP_STATE_ALL_STIM_DATA_RECEIVED) == XCP_STATE_ALL_STIM_DATA_RECEIVED) )
    {
      daqNum = 0;
      /* loop through all daq lists */
      while ( daqNum < Xcp_NoInit[protLayerId].DaqConfig.DaqListCnt_u16 )
      {
        daqListPtr = &(Xcp_NoInit[protLayerId].DaqConfig.DaqList_p[daqNum]);

        /* is daq direction STIM */
        if ( (daqListPtr->Mode_u8 & XCP_DAQLISTMODE_DIRECTION_STIM) != 0u)
        {
          /* increment Stim Counter */
          stimCtr++;

          if( (daqListPtr->BufferInfo.Status_u8 & XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE) == XCP_STATUSBIT_STIM_ERR_NO_DATA_AVAILABLE )
          {
            /* this stim has never received a complete dataset */
            retVal.StimState_u8 = (retVal.StimState_u8 & (uint8)(~XCP_STATE_ALL_STIM_DATA_RECEIVED));
            break /* from daq loop */;
          }
        }
        /* next daq loop */
        daqNum++;
      }
      /* next protocol layer loop */
      protLayerId++;
    }
  }
#endif /* XCP_SYNCHRONOUS_DATA_STIMULATION_STIM */

#if (XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON)

  /* check whether DAQ configuration changed / stopped */
  if (Xcp_GlobalNoInit.DaqConfigStopped_b == TRUE)
  {
    /* reset global flag */
    Xcp_GlobalNoInit.DaqConfigStopped_b = FALSE;
    /* set status bits */
    retVal.DaqState_u8  = retVal.DaqState_u8  | XCP_STATE_DAQ_HAS_STOPPED;
    retVal.StimState_u8 = retVal.StimState_u8 | XCP_STATE_DAQ_HAS_STOPPED;
  }
#endif /* XCP_SYNCHRONOUS_DATA_ACQUISITION_DAQ == STD_ON */

  if (stimCtr == 0)
  {
    /* reset XCP_STATE_ALL_STIM_DATA_RECEIVED, because no STIM was found */
    retVal.StimState_u8 = 0;
  }

  return retVal;
}

/**
****************************************************************************************************
This service enables or disables XCP resources
\param in     : Xcp_CtlMode_u8  - Control mode to enable or to disable the below resource \n
                0 -------------- calibration/paging activated (1) or not (0) -> XCP_RESOURCE_CALPAG \n
                1 -------------- reserved \n
                2 -------------- DAQ lists activated (1) or not (0)          -> XCP_RESOURCE_DAQ \n
                3 -------------- stimulation activated (1) or not (0)        -> XCP_RESOURCE_STIM \n
                4 -------------- Flash programming activated (1) or not (0)  -> XCP_RESOURCE_PGM \n
                5 -------------- reserved \n
                6 -------------- reserved \n
                7--------------- reserved
\return         none
***************************************************************************************************/
void Xcp_SetControlMode(uint8 Xcp_CtlMode_u8)
{
  uint8 ProtocolLayerId;
  uint8 Resources;

  /* filter available resources */
  Resources = Xcp_CtlMode_u8 & XCP_RESOURCE_ENABLED;

  if (Resources == 0)
  {
    /* disconnect all protocol layers */
    for (ProtocolLayerId = 0; ProtocolLayerId < XCP_PL_IDS; ProtocolLayerId++)
    {
      if (Xcp_NoInit[ProtocolLayerId].Session.XcpState_en != XCP_STATE_DISCONNECTED)
      {
        Xcp_Disconnect(ProtocolLayerId);
        /* Set disconnect request to disconnect the transport layer. */
        Xcp_NoInit[ProtocolLayerId].Session.DisconnectRequest_b = TRUE;
      }
      else
      {
        Xcp_Disconnect(ProtocolLayerId);
        /* no transport layer to disconnect */
      }
      /* disable protocol layer */
      Xcp_NoInit[ProtocolLayerId].Session.XcpState_en = XCP_STATE_DISABLED;
    }
  }
  else /* Resources are to  be enabled */
  {
    /* is XCP in state XCP_STATE_DISABLED now ? */
    if (Xcp_GlobalNoInit.EnabledResources_u8 == 0)
    {
      for (ProtocolLayerId = 0; ProtocolLayerId < XCP_PL_IDS; ProtocolLayerId++)
      {
        /* set protocol layers to disconnected */
        Xcp_NoInit[ProtocolLayerId].Session.XcpState_en = XCP_STATE_DISCONNECTED;
      }
    }
  }

  /* Set global ControlMode */
  Xcp_GlobalNoInit.EnabledResources_u8 = Resources;
}

/**
****************************************************************************************************
This service returns the actual control mode or enabled resource from Xcp
\param in     : none
\return         Returns enabled resource from Xcp \n
                EnabledResources_u8: Enabled resources from below resources \n
                0 -------------- calibration/paging activated (1) or not (0) -> XCP_RESOURCE_CALPAG \n
                1 -------------- reserved \n
                2 -------------- DAQ lists activated (1) or not (0)          -> XCP_RESOURCE_DAQ \n
                3 -------------- stimulation activated (1) or not (0)        -> XCP_RESOURCE_STIM \n
                4 -------------- Flash programming activated (1) or not (0)  -> XCP_RESOURCE_PGM \n
                5 -------------- reserved \n
                6 -------------- reserved \n
                7--------------- reserved
***************************************************************************************************/
uint8 Xcp_GetControlMode(void)
{
  return(Xcp_GlobalNoInit.EnabledResources_u8);
}

/**
****************************************************************************************************
This service returns the connected transport layer id to a given protocol layer
\param in     : ProtocolLayerId - Protocol layer Id \n
\return         Connected transport layer id
***************************************************************************************************/
uint8 Xcp_GetConnectedTransportLayerId(uint8 ProtocolLayerId)
{
  return(Xcp_NoInit[ProtocolLayerId].Session.ConnectedTlId_u8);
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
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
* AR40.16.1.0; 0     30.01.2015 BSH4KOR
*   CSCRM00666518	[XCP] Review findings shall be fixed
*   CSCRM00771787	[XCP] Change global variable suffixes
*   CSCRM00776838	[XCP] Change global variable suffixes - Testing
*   CSCRM00778319	[XCP][DGS] DAQ config change from pointer based to offset 
*   based
* 
* AR40.16.0.0; 1     13.01.2015 BSH4KOR
*   CSCRM00730288	[XCP] XCPonFlexRay - Release artifacts Unit Testing Part 1
*   CSCRM00759210	[XCP] XCPonFlexRay - Release artifacts Unit Testing Part2
*   CSCRM00768133	[XCP] Release artifacts - SIM Test case updation and RTMG
*   CSCRM00768140	[XCP] Release artifacts - Hardware Testing
*   CSCRM00759215	[XCP] XCPonFlexRay - Release artifacts for Detailed design
*   CSCRM00768139	[XCP] Release artifacts - RTRT
*   CSCRM00730655	[XCP] review, test, testplan - Rework aspect files for CAN and
*    SoAd
*   CSCRM00758483	[XCP] XCPonCAN: TxPdu shall support RES_ERR_EV_SERV_DAQ
*   CSCRM00736157	[ComPtc-Xcp][DGS] Dynamical Memory Management ED/PD
*   CSCRM00754497	[XCP] Length check before use of Xcp_MemCopy
*   CSCRM00762644	[ComPtc-Xcp][DGS] Disable STIM and CAL
*   CSCRM00754086	[ComPtc-Xcp][DGS] XCP WriteProtection setting validation in 
*   BCT run
*   CSCRM00754088	[XCP] AEEE support for XcpTimestampUnit and 
*   Xcp_Cfg_Bswmd.arxml
*   CSCRM00770030	[XCP] Use information from BusSM
*   CSCRM00760033	[XCP] Rework DAQ Commands task
*   CSCRM00723536	[ComPtc-Xcp][DGS] Master-Slave for XCP1.2
*   CSCRM00709751	[ComPtc-Xcp][DGS] Use of "Complex Driver" for Can-Transmit 
*   used in XCP
*   CSCRM00756496	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx
*   CSCRM00760035	[XCP] Rework DAQ Commands review and test task
*   CSCRM00757284	[XCP] Rework aspect file SoAd_Xcp_Aspects.ext
*   CSCRM00763296	[XCP] Command: GET_DAQ_LIST_MODE task
*   CSCRM00763297	[XCP] Command: GET_DAQ_LIST_MODE review and test task
*   CSCRM00740692	[ComPtc-Xcp][DGS] Test, Review Dynamical Memory Management 
*   ED/PD
*   CSCRM00739188	[XCP] A2L file support for extended CAN-ID
*   CSCRM00756497	[ComPtc-Xcp][DGS] ERR_DAQ_CONFIG on START_STOP_xxx - review 
*   and test task
*   CSCRM00765489	[XCP] test and review: Check SetMTA is sent before MTA is used
*   CSCRM00755778	[XCP] Tests for WRITE_DAQ_MULTIPLE
*   CSCRM00710151	[ComPtc-Xcp][DGS]Review: Use of "Complex Driver" for 
*   Can-Transmit used in XCP
*   CSCRM00730648	[XCP] Release notes must contain visible changes for 
*   integrator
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
* $
*********************************************************************************************************
</BASDKey>*/
