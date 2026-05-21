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
//! \file Gpt.h
//! \brief Public interface of the AUTOSAR GPT driver
//!
//! \par Module Description
//! T he GPT driver is part of the microcontroller abstraction layer (MCAL).
//!It initializes and controls the internal General Purpose Timer(s) (GPT) of
//!the microcontroller. The GPT driver provides services and configuration
//!parameters for:
//!    Starting and stopping hardware timers
//!    Getting timer values
//!    Controlling time triggered interrupt notifications
//!    Controlling time triggered wakeup interrupts, if supported by hardware
//-----------------------------------------------------------------------------

#ifndef GPT_H
#define GPT_H

#include "Std_Types.h"
#include "Gpt_Types.h"
#include "Gpt_Cfg.h"
#include "Gpt_Gtm_Notify.h"

#define GPT_VENDOR_ID                     (6)     //!< AUTOSAR vendor ID
#define GPT_MODULE_ID                     (100)   //!< AUTOSAR module ID

#define GPT_AR_RELEASE_MAJOR_VERSION      (4)     //!< AUTOSAR major version
#define GPT_AR_RELEASE_MINOR_VERSION      (0)     //!< AUTOSAR minor version
#define GPT_AR_RELEASE_REVISION_VERSION   (2)     //!< AUTOSAR revision version

#define GPT_SW_MAJOR_VERSION              (4)     //!< Software major version
#define GPT_SW_MINOR_VERSION              (22)     //!< Software minor version
#define GPT_SW_PATCH_VERSION              (0)     //!< Software patch version

#define GPT_E_PARAM_CONFIG                  ((uint8) 0x10)
#define GPT_E_UNINIT                        ((uint8) 0x11)
#define GPT_E_PARAM_CHANNEL                 ((uint8) 0x12)
#define GPT_E_ALREADY_INITIALIZED           ((uint8) 0x14)
#define GPT_E_PARAM_POINTER                 ((uint8) 0x15)
#define GPT_E_PARAM_VALUE                   ((uint8) 0x16)
#define GPT_E_PARAM_NOTIFICATION_NULL_PTR   ((uint8) 0x17)
#define GPT_E_BUSY                          ((uint8) 0x18)

#define GPT_PRV_APIID_GETVERSIONINFO        ((uint8) 0x00)  //!< ARREF: GPT279
// brief Service/API ID for Gpt_Init
#define GPT_PRV_APIID_INIT                  ((uint8) 0x01)  //!< ARREF: GPT280
// brief Service/API ID for Gpt_DeInit
#define GPT_PRV_APIID_DEINIT                ((uint8) 0x02)  //!< ARREF: GPT281
// brief Service/API ID for Gpt_GetTimeElapsed
#define GPT_PRV_APIID_GETTIMEELAPSED        ((uint8) 0x03)  //!< ARREF: GPT282
// brief Service/API ID for  Gpt_GetTimeRemaining
#define GPT_PRV_APIID_GETTIMEREMAINING      ((uint8) 0x04)  //!< ARREF: GPT283
// brief Service/API ID for Gpt_StartTimer
#define GPT_PRV_APIID_STARTTIMER            ((uint8) 0x05)  //!< ARREF: GPT284
// brief Service/API ID for Gpt_StopTimer
#define GPT_PRV_APIID_STOPTIMER             ((uint8) 0x06)  //!< ARREF: GPT285
// brief Service/API ID for Gpt_EnableNotification
#define GPT_PRV_APIID_ENABLENOTIFICATION    ((uint8) 0x07)  //!< ARREF: GPT286
// brief Service/API ID for Gpt_DisableNotification
#define GPT_PRV_APIID_DISABLENOTIFICATION   ((uint8) 0x08)  //!< ARREF: GPT287
// brief Service/API ID for Gpt_SetMode
#define GPT_PRV_APIID_SETMODE               ((uint8) 0x09)  //!< ARREF: GPT288
// brief Service/API ID for Gpt_DisableWakeup
#define GPT_PRV_APIID_DISABLEWAKEUP         ((uint8) 0x0a)  //!< ARREF: GPT289
// brief Service/API ID for Gpt_EnableWakeup
#define GPT_PRV_APIID_ENABLEWAKEUP          ((uint8) 0x0b)  //!< ARREF: GPT290
// brief Service/API ID for Gpt_CheckWakeup
#define GPT_PRV_APIID_CHECKWAKEUP           ((uint8) 0x0c)  //!< ARREF: GPT328


#define GPT_START_SEC_VAR_CLEARED_UNSPECIFIED
#include GPT_CFG_MEMMAP_H

extern Gpt_Driver_RunTime_Data gpt_DriverRun_TimeData_st;
#if (GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS > 0)
extern Gpt_Channel_RunTime_Data gpt_ChannelRun_TimeData_st[GPT_CFG_NUMBER_OF_LOGIC_GPT_CHANNELS];
#endif
extern const Gpt_ConfigType* gpt_UsedConfig_pcst;

#define GPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include GPT_CFG_MEMMAP_H

#define GPT_START_SEC_CODE
#include GPT_CFG_MEMMAP_H

extern void Gpt_GetVersionInfo( Std_VersionInfoType * VersionInfoPtr );
extern void Gpt_Init( const Gpt_ConfigType* ConfigPtr_pcst );
extern void Gpt_DeInit( void );
extern Gpt_ValueType Gpt_GetTimeElapsed( Gpt_ChannelType Channel);
extern Gpt_ValueType Gpt_GetTimeRemaining( Gpt_ChannelType Channel);
extern void Gpt_StartTimer( Gpt_ChannelType Channel, Gpt_ValueType Value );
extern void Gpt_StopTimer( Gpt_ChannelType Channel );
extern void Gpt_EnableNotification( Gpt_ChannelType Channel );
extern void Gpt_DisableNotification( Gpt_ChannelType Channel );
extern void Gpt_SetMode( Gpt_ModeType Mode );
extern void Gpt_DisableWakeup( Gpt_ChannelType Channel );
extern void Gpt_EnableWakeup( Gpt_ChannelType Channel );
extern Gpt_ValueType Gpt_Rb_Us2Ticks(uint32 const us_cu32, uint8 const Channel);
extern uint32 Gpt_Rb_Ticks2Us(Gpt_ValueType const Ticks_cu16, uint8 const Channel);

#define GPT_STOP_SEC_CODE
#include GPT_CFG_MEMMAP_H

/*extern void Gpt_CheckWakeup( EcuM_WakeupSourceType WakeupSource ); */

#define GPT_VAR_UNUSED(var) if(var) {}

#endif /* GPT_H */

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



