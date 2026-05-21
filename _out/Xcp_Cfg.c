/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

/*<VersionHead>
****************************************************************************************************
* This Configuration File is generated using versions (automatically filled in) as listed below.
*
* $Generator__: Xcp / AR40.18.0.0                 Module Package Version
* $Editor_____: ECU.WorX_2015.1.1             Tool Version
****************************************************************************************************
</VersionHead>*/

/***************************************************************************************************
* Includes
***************************************************************************************************/
#include "Xcp.h"
#include "Xcp_Priv.h"

/* for ED RAM #define RBA_MEMLAY_EDRAM_START */
#include "rba_Memlay.h"
#ifdef RBA_MEMLAY_EDRAM_START
  #include "rba_Eec.h"
#endif


/***************************************************************************************************
* Variables
***************************************************************************************************/


/************************ START NOINIT DAQRAM 32BIT *********************************/
#define XCP_START_SEC_VAR_DAQRAM_POWER_ON_CLEARED_32
#include "Xcp_MemMap.h"

/* DAQ RAM Production Device */
static uint32 Xcp_PLDaqRam_au32[5500u/4u];

#define XCP_STOP_SEC_VAR_DAQRAM_POWER_ON_CLEARED_32
#include "Xcp_MemMap.h"
/************************ STOP NOINIT DAQRAM 32BIT *********************************/

/********************** START NOINIT DAQRAM ED 32BIT  ******************************/
#ifdef RBA_MEMLAY_EDRAM_START
#define XCP_START_SEC_VAR_DAQRAM_ED_POWER_ON_CLEARED_32
#include "Xcp_MemMap.h"

/* DAQ RAM Emulation Device */
static uint32 Xcp_PLDaqRamEd_au32[20000u/4u];

#define XCP_STOP_SEC_VAR_DAQRAM_ED_POWER_ON_CLEARED_32
#include "Xcp_MemMap.h"
#endif
/*********************** STOP NOINIT DAQRAM ED 32BIT ******************************/


/************************ START CONST UNSPECIFIED ***********************************/
#define XCP_START_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"

const Xcp_PlCfgConst_t Xcp_PlCfgConst =
{
  /* START Xcp_PL_TL_Cfg_t         TlCfg[XCP_TL_IDS] */
  {
    {
      /* XcpTransportLayer_APPL */
      (Std_ReturnType (*) (const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId, Xcp_PduIdType XcpTxPduId))         (&Xcp_CanTransmit),           /**< TL transmit function */
      (void           (*) (uint8 XcpTransportLayerId, uint8 XcpInitStatus))                                               (&Xcp_CanInit),               /**< TL init function */
      (void           (*) (uint8 XcpTransportLayerId))                                                                    (&Xcp_CanConnect),            /**< TL connect function */
      (Std_ReturnType (*) (uint8 XcpTransportLayerId))                                                                    (&Xcp_CanDisconnect),         /**< TL disconnect function */
      (void           (*) (const PduInfoType* XcpCmdPacketPtr, PduInfoType* XcpResPacketPtr, uint8 XcpTransportLayerId))  (&Xcp_CanTransportLayerCmd),  /**< TL Special Commands function */
      (Xcp_PduIdType  (*) (uint8 XcpPacketId, uint16 XcpEventChannelNumber, uint8 XcpTransportLayerId))                   (&Xcp_CanGetTxPduId),         /**< TL function to get the XcpTxPduId of TxPdus */
      8u, /**< TL Max CTO */
      8u, /**< TL Max DTO */
      XCP_TIMESTAMP_TYPE_NO_TIME_STAMP, /**< TL Timestamp Type */
      XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE, /**< TL ID Field Type */
      XCP_DAQ_OVERLOAD_INDICATION_EVENT,  /**< TL Overload Indication */
      5500u,  /**< DAQ PD Memory */
      20000u  /**< DAQ ED Memory */
    },

    {
      /* XcpTransportLayer_PT */
      (Std_ReturnType (*) (const PduInfoType* XcpPacketPtr, uint8 XcpTransportLayerId, Xcp_PduIdType XcpTxPduId))         (&Xcp_CanTransmit),           /**< TL transmit function */
      (void           (*) (uint8 XcpTransportLayerId, uint8 XcpInitStatus))                                               (&Xcp_CanInit),               /**< TL init function */
      (void           (*) (uint8 XcpTransportLayerId))                                                                    (&Xcp_CanConnect),            /**< TL connect function */
      (Std_ReturnType (*) (uint8 XcpTransportLayerId))                                                                    (&Xcp_CanDisconnect),         /**< TL disconnect function */
      (void           (*) (const PduInfoType* XcpCmdPacketPtr, PduInfoType* XcpResPacketPtr, uint8 XcpTransportLayerId))  (&Xcp_CanTransportLayerCmd),  /**< TL Special Commands function */
      (Xcp_PduIdType  (*) (uint8 XcpPacketId, uint16 XcpEventChannelNumber, uint8 XcpTransportLayerId))                   (&Xcp_CanGetTxPduId),         /**< TL function to get the XcpTxPduId of TxPdus */
      8u, /**< TL Max CTO */
      8u, /**< TL Max DTO */
      XCP_TIMESTAMP_TYPE_NO_TIME_STAMP, /**< TL Timestamp Type */
      XCP_IDENTIFICATION_FIELD_TYPE_ABSOLUTE, /**< TL ID Field Type */
      XCP_DAQ_OVERLOAD_INDICATION_EVENT,  /**< TL Overload Indication */
      5500u,  /**< DAQ PD Memory */
      20000u  /**< DAQ ED Memory */
    }
  /* END Xcp_PL_TL_Cfg_t         TlCfg[XCP_TL_IDS] */
  },

  /* START Xcp_DaqRamSection_Cfg_t DaqRamCfg[XCP_MAX_DAQRAMSECTIONS] */
  {
    /* ED RAM */
    {
#ifdef RBA_MEMLAY_EDRAM_START
      /* MR12 RULE 11.3 VIOLATION: Cast from uint32* to uint8* is no problem */
      (uint8*) Xcp_PLDaqRamEd_au32,  /**< Pointer to ED RAM variable */
      20000u,               /**< DaqRamTotalSize_u32 */
      XCP_RAMSECTION_ED     /**< RAM Section */
#else
      (uint8*) NULL_PTR,  /**< no ED RAM available */
      0u,                 /**< DaqRamTotalSize_u32 */
      XCP_RAMSECTION_INVALID     /**< RAM Section */
#endif
    },

    /* PD RAM */
    {
      /* MR12 RULE 11.3 VIOLATION: Cast from uint32* to uint8* is no problem */
      (uint8*) Xcp_PLDaqRam_au32,  /**< Pointer to PD RAM variable */
      5500u,                /**< DaqRamTotalSize_u32 */
      XCP_RAMSECTION_PD     /**< RAM Section */
    }
  /* END Xcp_DaqRamSection_Cfg_t DaqRamCfg[XCP_MAX_DAQRAMSECTIONS] */
  }
};


/* Configuration variable for Xcp_Init */
const Xcp_ConfigType Xcp_Config = {0u};

#define XCP_STOP_SEC_CONST_UNSPECIFIED
#include "Xcp_MemMap.h"
/************************* STOP CONST UNSPECIFIED ***********************************/

/***************************************************************************************************
* Functions
***************************************************************************************************/
#define XCP_START_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Xcp_EventChannel_seg_sync is to be invoked by the respective OS
task (seg_sync) to enable XCP measurement/stimulation in this task.
\param in : none
\return     none
***************************************************************************************************/
void Xcp_EventChannel_seg_sync(void)
{
  /* event number corresponding to DAQ List dynamically created */
  (void) Xcp_EventChannel(0u);
}
/**
****************************************************************************************************
Xcp_EventChannel_10_ms is to be invoked by the respective OS
task (10_ms) to enable XCP measurement/stimulation in this task.
\param in : none
\return     none
***************************************************************************************************/
void Xcp_EventChannel_10_ms(void)
{
  /* event number corresponding to DAQ List dynamically created */
  (void) Xcp_EventChannel(1u);
}
/**
****************************************************************************************************
Xcp_EventChannel_100_ms is to be invoked by the respective OS
task (100_ms) to enable XCP measurement/stimulation in this task.
\param in : none
\return     none
***************************************************************************************************/
void Xcp_EventChannel_100_ms(void)
{
  /* event number corresponding to DAQ List dynamically created */
  (void) Xcp_EventChannel(2u);
}
  

#define XCP_STOP_SEC_CODE_EVENTCHANNEL
#include "Xcp_MemMap.h"

#define XCP_START_SEC_CODE
#include "Xcp_MemMap.h"

/**
****************************************************************************************************
Xcp_InitRam initializes the DAQ dynamic memory,
so the protocol layers will have access to the memory sections in PD and ED (if available).
\param in : none
\return     none
***************************************************************************************************/
void Xcp_InitRam(void)
{
  /* DAQ RAM Emulation Device */
#ifdef RBA_MEMLAY_EDRAM_START
  if (rba_Eec_EdRamAvailable() != 0u)
  {
    /* overwrite only, when ED RAM is available */
    Xcp_GlobalNoInit.DaqRamSections[0].DaqRamFreeSize_u32  = 20000u;
  }
#endif

  /* DAQ RAM Production Device */
  Xcp_GlobalNoInit.DaqRamSections[XCP_MAX_DAQRAMSECTIONS - 1u].DaqRamFreeSize_u32  = 5500u;
}

#define XCP_STOP_SEC_CODE
#include "Xcp_MemMap.h"


