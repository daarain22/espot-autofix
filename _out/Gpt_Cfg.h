/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
 </RBHead>*/

//-----------------------------------------------------------------------------
//! \file Gpt_Cfg.h
//! \brief The AUTOSAR GPT driver configuration.
//!
//-----------------------------------------------------------------------------

#ifndef GPT_CFG_H
#define GPT_CFG_H

#include "Gpt_Types.h"
#include "rba_Gtm.h"

// Name of the file containing the memory mapping for this module
#define GPT_CFG_MEMMAP_H "Gpt_Cfg_MemMap.h"

#define GPT_VENDOR_ID_CFG_H           //(6)      //!< AUTOSAR vendor ID

#define GPT_AR_RELEASE_MAJOR_VERSION_CFG_H      (4)   //!< AUTOSAR major version
#define GPT_AR_RELEASE_MINOR_VERSION_CFG_H      (0)   //!< AUTOSAR minor version
#define GPT_AR_RELEASE_REVISION_VERSION_CFG_H   (2)   //!< AUTOSAR revision version

#define GPT_SW_MAJOR_VERSION_CFG_H   (1)      //!< Software major version
#define GPT_SW_MINOR_VERSION_CFG_H   (0)      //!< Software minor version
#define GPT_SW_PATCH_VERSION_CFG_H   (0)      //!< Software patch version
#define GPT_CFG_PRECOMPILE_SUPPORT   (STD_OFF) //!< GPT driver variant switch

#define GPT_CFG_CHECK_AUTOSAR_VERSION   (STD_ON) //!< GPT driver AR interface check
#define GPT_CFG_INDEX                           ((uint8) 0)

#define GPT_CFG_DEINIT_API                       (STD_OFF)
#define GPT_CFG_NOTIFICATION_API                 (STD_OFF)
#define GPT_CFG_TIME_ELAPSED_API                 (STD_OFF)
#define GPT_CFG_TIME_REMAINING_API               (STD_OFF)
#define GPT_CFG_VERSION_INFO_API                 (STD_OFF)
#define GPT_CFG_WAKEUP_FUNC_API                  (STD_OFF)

#define GPT_CFG_DEV_ERROR_DETECT                 (STD_OFF)
#define GPT_CFG_REPORT_WAKEUP_SOURCE             (STD_OFF)
#define GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS     0




typedef struct
{
  // ----------------------
  // Mandatory parameters:
  // ----------------------

 #if (GPT_CFG_NOTIFICATION_API == STD_ON)

  const Gpt_ChannelNotification_tpfct Gpt_ChannelNotification_cpfct;
#endif /* GPT_CFG_NOTIFICATION_API */


  //! \brief Channel Id of the GPT channel. This value will be assigned to the
  //! symbolic name derived of the GptChannelConfiguration container short name.
  const uint32                      Gpt_ChannelID;

  //! \brief Specifies whether the respective channel in the configuration set
  //!        is actually used or not \n
  //! TRUE: Configured channel is used/active in the configuration set \n
  //! FALSE:  Configured channel is unused/inactive in the configuration set
  const boolean                     Gpt_Cfg_ChannelIsUsed_b;

  //! \brief Index of channel within timer unit Gpt array
  const Gpt_ChannelModeType         Gpt_ChannelMode_en;

  const Gpt_ChannelTickFreq         Gpt_channelTickFreq_uo;

  const GptChannelTickValueMax      Gpt_channelTickValueMax_cu32;

  const boolean                     GptEnableWakeup;

} Gpt_Prv_ChannelConfig_tst;

typedef union
{
    // first element used as dummy write target for rba_Gtm_xxx id in Cfg, sizeof enum = uint32
    uint32             Gpt_Cfg_WriteId_u32;
    rba_Gtm_TomId_ten  Gpt_Prv_TomId_en;     // Tom signal name
    rba_Gtm_AtomId_ten Gpt_Prv_AtomId_en;    // Atom signal name
} Gpt_Prv_GtmChanId_tun;

//! \brief Microcontroller specific channel properties \n
typedef struct
{
    // Specifies whether the respective channel in the configuration set
    // is actually used or not
    // TRUE: Configured channel is used/active in the configuration set
    // FALSE:  Configured channel is unused/inactive in the configuration set
    const boolean Gpt_Prv_GtmChannelIsUsed_b;

    // Channel id used in timer peripheral GTM, Tom_ten or Atom_ten
    // Possible values rba_Gtm_<signal name>:
    const Gpt_Prv_GtmChanId_tun   Gpt_Prv_GtmChanId_cu8;

    // Gtm timer module type
    const Gtm_Timer_Module_Type Gpt_Gtm_Timer_Module_Type_en;

    // Gtm timer module
    const Gtm_Timer_Module Gpt_Gtm_Timer_Module_en;

    // Gtm timer channel
    const Gtm_Timer_Channel Gpt_Gtm_Timer_Channel_en;


} Gpt_Prv_GtmChannelConfig_tst;


typedef struct
{
  //! \brief Number of configured channels
  Gpt_ChannelType Gpt_Cfg_NumberOfChannels_uo;

  //! \brief General properties of the configured channels
  const Gpt_Prv_ChannelConfig_tst* const Gpt_Cfg_Channels_cpcst;

  //! \brief General properties of the configured GTM channels
  const Gpt_Prv_GtmChannelConfig_tst* const Gpt_Cfg_GtmChannels_cpcst;

} Gpt_ConfigType;


#if (GPT_CFG_PRECOMPILE_SUPPORT == STD_ON)
    // Pre-compile time GPT configuration set structure
    extern const Gpt_ConfigType Gpt_Cfg_ConfigInit_cst;
#endif




#endif /* GPT_CFG_H */


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
