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
* $Namespace_:\Comp\ComM$
* $Class_____:H$
* $Name______:ComM_Priv$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef COMM_PRIV_H
#define COMM_PRIV_H

/**
 * \defgroup COMM_PRIV_H    ComM_Priv - Private Function of ComM.
 * \n
 */

/* Includes */
#include "ComM.h"
#include "Rte_ComM.h"
#include "BswM_ComM.h"
#include "ComM_Cfg_SchM.h"
#include "EcuM.h"

#include "Bfx.h"

#include "Com.h"

#if(COMM_NM_SUPPORT != STD_OFF)
#include "Nm.h"
#endif

#if (COMM_DCM_SUPPORT == STD_ON)
#include "Dcm_Cbk.h"
#endif

/* COMM_DEV_ERROR_DETECT  */
#if (COMM_DEV_ERROR_DETECT==STD_ON)
#include "Det.h"
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

// Interface API IDs for DET interface
/*
 * Instance Id refers to an ID assigned by Autosar to identify every unique instance of one Module/Component, used to indicate
 * that module instance which is reporting the error during the call of Det_ReportError()\n
 */
#define  COMM_INSTANCE_ID                                               ((uint8)0)

#define  COMM_INIT_APIID                                                ((uint8)0x01)

#define  COMM_DEINIT_APIID                                              ((uint8)0x02)

#define  COMM_GET_STATUS_APIID                                          ((uint8)0x03)

#define  COMM_GET_INHIBITION_STATUS_APIID                               ((uint8)0x04)

#define  COMM_REQ_COMMODE_APIID                                         ((uint8)0x05)

#define  COMM_GET_MAX_COMMODE_APIID                                     ((uint8)0x06)

#define  COMM_GET_REQ_COMMODE_APIID                                     ((uint8)0x07)

#define  COMM_GET_CUR_COMMODE_APIID                                     ((uint8)0x08)

#define  COMM_PREVENT_WAKEUP_APIID                                      ((uint8)0x09)

#define  COMM_LIMIT_CHNLTO_NOCOMMODE_APIID                              ((uint8)0x0b)

#define  COMM_LIMIT_ECUTO_NOCOMMODE_APIID                               ((uint8)0x0c)

#define  COMM_READ_INHIBIT_COUNTER_APIID                                ((uint8)0x0d)

#define  COMM_RESET_INHIBIT_COUNTER_APIID                               ((uint8)0x0e)

#define  COMM_SET_ECUGROUPCLASS_APIID                                   ((uint8)0x0f)

#define  COMM_GETVERINFO_APIID                                          ((uint8)0x10)

#define  COMM_MAINFNC_APIID                                             ((uint8)0x60)

#define  COMM_NM_BUS_SLEEPMODE                                          ((uint8)0x1a)

#define  COMM_NM_NETWORKMODE                                            ((uint8)0x18)

#define  COMM_NM_NETWORKSTART_INDICATION                                ((uint8)0x15)

#define  COMM_NM_PREPARE_BUSSLEEPMODE                                   ((uint8)0x19)

#define  COMM_NM_RESTARTINDICATION                                      ((uint8)0x1b)

#define  COMM_DCM_ACTIVEDIAG                                            ((uint8)0x1f)

#define  COMM_DCM_INACTIVEDIAG                                          ((uint8)0x20)

#define  COMM_COMMUNICATION_ALLOWED                                     ((uint8)0x29)

#define  COMM_ECUM_WAKEUP_INDICATION                                    ((uint8)0x2a)

#define  COMM_BUSSM_MODEINDICATION                                      ((uint8)0x33)

#define  COMM_GET_STATE_APIID											((uint8)0x34)

#define COMM_EIRA_CBK_APIID												((uint8)0x35)

#define COMM_ERA_CBK_APIID												((uint8)0x36)

#define COMM_PNC_MAINFNC_APIID                                          ((uint8)0x37)

// Module specific Return values
#define COMM_E_MODE_LIMITATION                  2

#define E_NOT_INITIALIZED                       3

// DET error ID's

#define  COMM_E_NOT_INITED                 ((uint8)(0x1))

#define  COMM_E_WRONG_PARAMETERS           ((uint8)(0x2))

#define  COMM_E_ERROR_IN_PROV_SERVICE      ((uint8)(0x3))

#define COMM_E_CNTR_UNDERFLW				((uint8)0x04)

// Macro for Active diagnosis
#define COMM_ACTIVE_DIAGNOSTICS                    ((boolean)1)

// Macro for Inactive diagnosis
#define COMM_INACTIVE_DIAGNOSTICS                  ((boolean)0)

/* Macro Functions */
 /* Violation of MISRA Rule 19.7 Reason: To improve runtime  */

// Macro to set limit to no com in ComM_InhibitionStatusType
#define  COMM_SET_LIMIT_TO_NO_COM(Reg)          Bfx_Prv_SetBit_u8u8_Inl(&Reg, 0x01)

// Macro to set prevent wake up in ComM_InhibitionStatusType
#define  COMM_SET_PREVENT_WAKEUP(Reg)           Bfx_Prv_SetBit_u8u8_Inl(&Reg, 0x00)

// Macro to clear limit to no com in ComM_InhibitionStatusType
#define  COMM_CLR_LIMIT_TO_NO_COM(Reg)          Bfx_Prv_ClrBit_u8u8_Inl(&Reg, 0x01)

// Macro to clear prevent wake up in ComM_InhibitionStatusType
#define  COMM_CLR_PREVENT_WAKEUP(Reg)           Bfx_Prv_ClrBit_u8u8_Inl(&Reg, 0x00)

// Macro to get limit to no com in ComM_InhibitionStatusType
#define  COMM_GET_LIMIT_TO_NO_COM(Reg)          Bfx_Prv_GetBit_u8u8_u8_Inl(Reg,0x01)

//Macro to get prevent wake up in ComM_InhibitionStatusType
#define  COMM_GET_PREVENT_WAKEUP(Reg)           Bfx_Prv_GetBit_u8u8_u8_Inl(Reg,0x00)

//Macro to set bit
#define  COMM_SET_BIT(Reg,Position)             Bfx_Prv_SetBit_u8u8_Inl(&Reg,Position)
/* Constants */

#ifndef  C_ZERO
#define  C_ZERO  ((uint8)0x00)
#endif

#ifndef  C_ONE
#define  C_ONE   ((uint8)0x01)
#endif

// Mask for WakeUp inhibition
#define COMM_WAKEUP_INHIBITION  ((uint8)0x01)

// Mask for Limit to no com
#define COMM_LIMIT_TO_NOCOM  ((uint8)0x02)

// Macro for ComSignal invalid value
#define COMM_COMSIGNAL_INVALID_ID	((uint16)0xFFFF)

// Macro for max value of u16 variable
#define COMM_MAX_U16  ((uint16)0xFFFF)

// boolean variable to check Diagnostic type of channel

typedef boolean ComM_DiagnosticType;

// to differentiate between inhibitions
typedef enum
{
  COMM_PREVENTWAKEUP = 0,
  COMM_LIMITTONOCOM
}ComM_InhibitionType;

/* Global structure to store variables at ComM level */
typedef struct
{
    VAR(ComM_InitStatusType,COMM_VAR) ComM_InitStatus;
#if(COMM_INHIBITION_ENABLED)
    VAR(uint16,COMM_VAR) ComM_InhibitCounter_u16;
    VAR(ComM_InhibitionStatusType,COMM_VAR) ComM_EcuGroupClassification_u8;
#endif      // #if(COMM_INHIBITION_ENABLED)
#if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
    VAR(boolean,COMM_VAR) ComM_LimitECUToNoCom_b;
#endif      // #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
}ComM_GlobalVarType;


/*
ComM_ChannelVarType
typedef struct
	{
	VAR(ComM_StateType,AUTOMATIC) ChannelState_e;		Holds the current state of the channel
	VAR(uint32,AUTOMATIC) LightTimeoutCtr_u32;			Holds Light time out counter value
    VAR(uint16,AUTOMATIC) MinFullComTimeoutCtr_u16;		Holds minimum full com duration counter value
	VAR(ComM_ModeType,AUTOMATIC) ChannelMode_u8;		Holds the current mode of the channel
	VAR(ComM_ModeType,AUTOMATIC) BusSmMode_u8;			Holds the current mode of BusSM
    VAR(uint8,AUTOMATIC) UserRequestCtr_u8;				Holds the count of full com requests of users assigned to this channel
    VAR(uint8,AUTOMATIC) PassiveRequestState_u8;		Holds the passive request state of channel
    VAR(uint8,AUTOMATIC) PncRequestCtr_u8;				Holds the count of PNC's in requested state that are assigned to this channel
    VAR(ComM_InhibitionStatusType,AUTOMATIC) InhibitionReqStatus_u8; Holds the current inhibition status of the channel
    VAR(ComM_DiagnosticType,AUTOMATIC) DiagnosticRequestState_b;	Indicates if DCM request is present or not
    VAR(boolean,AUTOMATIC) BusSmRequestedModeAchieved_b;		Indicates if BusSm is in the same mode as requested mode by ComM
    VAR(boolean,AUTOMATIC) CommunicationAllowed_b;		Holds the value of Communication allowed for the particular channel
    VAR(boolean,AUTOMATIC) NmBusSleepIndicationStatus_b;		Indicates if Bus sleep is indicated by Nm
    VAR(boolean,AUTOMATIC) NmPrepareBusSleepIndicationStatus_b;	Indicates if prepare bus sleep is indicated by Nm
    VAR(boolean,AUTOMATIC) NmNetworkModeStatus_b;		Indicates if Network mode is indicated by Nm
    VAR(boolean,AUTOMATIC) NmNetworkRequestStatus_b;	Indicates if Network request has to be called
   } ComM_ChannelVarType;
 */
typedef struct
   {
	VAR(ComM_StateType,AUTOMATIC) ChannelState_e;
	VAR(uint32,AUTOMATIC) LightTimeoutCtr_u32;
    VAR(uint16,AUTOMATIC) MinFullComTimeoutCtr_u16;
	VAR(ComM_ModeType,AUTOMATIC) ChannelMode_u8;
	VAR(ComM_ModeType,AUTOMATIC) BusSmMode_u8;
    VAR(uint8,AUTOMATIC) UserRequestCtr_u8;
    VAR(uint8,AUTOMATIC) PassiveRequestState_u8;
    VAR(uint8,AUTOMATIC) PncRequestCtr_u8;
    VAR(ComM_InhibitionStatusType,AUTOMATIC) InhibitionReqStatus_u8;
    VAR(boolean,AUTOMATIC) NmNetworkRequestStatus_b;
    VAR(ComM_DiagnosticType,AUTOMATIC) DiagnosticRequestState_b;
    VAR(boolean,AUTOMATIC) CommunicationAllowed_b;
    VAR(boolean,AUTOMATIC) NmBusSleepIndicationStatus_b;
    VAR(boolean,AUTOMATIC) NmPrepareBusSleepIndicationStatus_b;
    VAR(boolean,AUTOMATIC) NmNetworkModeStatus_b;
   } ComM_ChannelVarType;


/*
ComM_UserVarType
 * Structure to hold all user related information
 * typedef struct
    {
     VAR(uint16, AUTOMATIC) WakeUpInhibitionCtr_u16;  Holds the wake up inhibition count of inhibited direct channels and PNC's of this user
     VAR(uint16, AUTOMATIC) LimitToNoComCtr_u16;  Holds the limit to no com count of inhibited direct channels and PNC's of this user
     VAR(ComM_ModeType,AUTOMATIC) RequestedUserMode_t; Holds the latest requested mode of the user
	 VAR(ComM_ModeType,AUTOMATIC) IndicatedUserMode_t; Holds the latest indicated user mode to RTE
     VAR(uint8, AUTOMATIC) numChannelsInFullCom_u8; Holds the count of all channels(direct and through PNC) in Full com mode
     VAR(uint8, AUTOMATIC) numChannelsInSilentCom_u8; Holds the count of all channels(direct and through PNC) in silent com mode
     VAR(uint8, AUTOMATIC) numChannelsInNoCom_u8;  Holds the count of all channels(direct and through PNC) in No com mode
    }ComM_UserVarType;
 */
typedef struct
    {
     VAR(uint16, AUTOMATIC) WakeUpInhibitionCtr_u16;
     VAR(uint16, AUTOMATIC) LimitToNoComCtr_u16;
     VAR(ComM_ModeType,AUTOMATIC) RequestedUserMode_t;
     VAR(ComM_ModeType,AUTOMATIC) IndicatedUserMode_t;
	 VAR(uint8, AUTOMATIC) numChannelsInFullCom_u8;
     VAR(uint8, AUTOMATIC) numChannelsInSilentCom_u8;
     VAR(uint8, AUTOMATIC) numChannelsInNoCom_u8;
    }ComM_UserVarType;


/*
ComM_PncRamStructType
   typedef struct
   {
   	VAR(ComM_PncModeType,AUTOMATIC) PncState_e;		Holds the current PNC state
   	VAR(uint16,AUTOMATIC) PrepareSleepTimer_u16;	Holds prepare sleep timer value
   	VAR(uint8,AUTOMATIC) UserRequestCnt_u8;			Holds the count of full com requests of users assigned to this PNC
   	VAR(uint8,AUTOMATIC) EIRACnt_u8;				Holds EIRA count of all channels of this PNC
   	VAR(uint16, AUTOMATIC) LimitToNoComCtr_u16;     Holds the count of limit to no com inhibited channels of this PNC
   	VAR(uint16, AUTOMATIC) WakeUpInhibitionCtr_u16; Holds the count of wake up inhibited channels of this PNC
   	VAR(uint8,AUTOMATIC) ERACnt_u8;					Holds ERA count of all channels of this PNC
   	VAR(uint8,AUTOMATIC) ActiveERACnt_u8;			Holds the count of all Active channels of this PNC
	VAR(uint8,AUTOMATIC) ActiveERACntOld_u8;		Holds the old value of ActiveERACnt_u8
   	VAR(boolean,AUTOMATIC) WakeUpStatus_b;			Indicates if Wakeup is indicated on this channel
   }ComM_PncRamStructType;
*/

typedef struct
{
	VAR(ComM_PncModeType,AUTOMATIC) PncState_e;
	VAR(uint16,AUTOMATIC) PrepareSleepTimer_u16;
	VAR(uint8,AUTOMATIC) UserRequestCnt_u8;
	VAR(uint8,AUTOMATIC) EIRACnt_u8;
    #if(COMM_INHIBITION_ENABLED)
	VAR(uint16, AUTOMATIC) LimitToNoComCtr_u16;
	VAR(uint16, AUTOMATIC) WakeUpInhibitionCtr_u16;
    #endif
	#if(COMM_PNC_GW_ENABLED != STD_OFF)
	VAR(uint8,AUTOMATIC) ERACnt_u8;
	VAR(uint8,AUTOMATIC) ActiveERACnt_u8;
	VAR(boolean,AUTOMATIC) ActiveERAStateOld_b;
	#endif
	#if (COMM_SYNCHRONOUS_WAKE_UP == STD_ON)
	VAR(boolean,AUTOMATIC) WakeUpStatus_b;
	#endif
}ComM_PncRamStructType;


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* RAM Variables */

/**
 * @ingroup COMM_PRIV_H
 *
 * Macro for COMM_START_SEC_VAR_NOINIT_UNSPECIFIED
 */

#define COMM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

/* extern variable declaration */

// global structure
extern VAR(ComM_GlobalVarType,COMM_VAR) ComM_GlobalStruct;

// Channel RAM structure
extern VAR(ComM_ChannelVarType,COMM_VAR) ComM_ChannelStruct[];

// User RAM structure
extern VAR(ComM_UserVarType,COMM_VAR) ComM_UserStruct[];
#if (COMM_PNC_ENABLED != STD_OFF)

extern VAR(ComM_PncRamStructType,COMM_VAR) ComM_PncRamStruct[];

extern VAR(boolean,COMM_VAR) ComM_EIRA_RxSigVal[][COMM_NO_OF_PNCS];

#if (COMM_PNC_GW_ENABLED == STD_ON)

extern VAR(boolean,COMM_VAR) ComM_ERA_RxSigVal[][COMM_NO_OF_PNCS];

#endif      // #if (COMM_PNC_GW_ENABLED == STD_ON)
#endif      // #if (COMM_PNC_ENABLED != STD_OFF)

#define COMM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"


// Extern declarations for local functions

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

// Internal function to keep track of all channel states of a user
extern FUNC(void, COMM_CODE) ComM_LUpdateChannelModes(NetworkHandleType Channel,
                                ComM_ModeType PreviousMode, ComM_ModeType CurrentMode);

// Internal function to translate inhibition request on a channel to linked PNC's and Users
extern FUNC(void, COMM_CODE) ComM_LTranslateInhibitionStatus(NetworkHandleType Channel,
                                            ComM_InhibitionType InhibitionType, boolean Status);

// Interface function between PNC state machine and channel state machine
extern FUNC(void,COMM_CODE) ComM_LPncToChannelInterface(uint8 PncIndex,ComM_PncModeType PncState,ComM_PncModeType PncPreviousState);


// PNC main function to handle PNC state machine
extern FUNC( void, COMM_CODE) ComM_LPncMainFunction (VAR(NetworkHandleType,AUTOMATIC) PncIndex);

extern FUNC(void,COMM_CODE) ComM_EIRA_CallBack(uint8 PnBusId);

extern FUNC(void,COMM_CODE) ComM_ERA_CallBack(uint8 PnBusId,ComM_PncGatewayType channelGwType);

// Channel main function
extern FUNC(void,COMM_CODE) ComM_LChannelMainFunction (VAR(NetworkHandleType,AUTOMATIC) ChannelIndex);

// Internal function to evaluate the least BusSm mode of a User
extern FUNC(ComM_ModeType, COMM_CODE) ComM_LgetLeastBusSmMode(ComM_UserHandleType UserIndex);

// Internal function to notify RTE if the least BusSm mode of a user changes
extern FUNC( void, COMM_CODE) ComM_LRteNotifyLowestComMode (ComM_UserHandleType UserIndex);

// Internal function to notify the channel mode change to DCM and BswM
extern FUNC(void, COMM_CODE) ComM_LNotifyChannelMode(VAR(NetworkHandleType,AUTOMATIC) ChannelIndex);


#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#endif /*COMM_PRIV_H*/

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.18.0.0; 1     28.07.2015 BSH4KOR
*   CSCRM00782239	[ComStd][ComM]Coding Guideline cleanup
*   CSCRM00881938	[ComStd][ComM]BASDKey updates in ComStd Modules
*   CSCRM00882013	[CUBAS] [ComStd, AR4.0][ComM] Removal of PARAM_UNUSED macros
*   CSCRM00893937	[ComStd] Rename Warning message according name change in 
*   BCT-Version
*   CSCRM00894654	[ComM 4.0] ComM and Com compatibility
*   CSCRM00770429	[ComM 40] : a readable software version number to be provided 
*   in all import header files.
*   CSCRM00902183	[ComStd] Update latest available SysDescImporter scripts in 
*   AR40.18.0.0 major release
*   CSCRM00938201	[CUBAS] [ComStd, AR4.0] activities to make a full incremental 
*   build behaviour possible with BCT processing
*   CSCRM00958601	[ComM 40] Solve compiler warnings
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201;CSCRM00958601
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 1     16.06.2015 BSH4KOR
*   CSCRM00783223	[ComM 40] All RTE related features are to be implemented
*   CSCRM00878615	[ComStd][ComM]Provide Common development ComStack Modules 
*   Catering for COMASSO & CUBAS for bosch Internal Product Lines
*   CSCRM00874884	[ComStd]BSW_CodingGuideline_V1-8.pdf for:Rule OAW_MWE_001: 
*   Project global settings
*   CSCRM00880573	[ComStd AR40]Introduce most current Cucel & Srv Libs in 
*   development project
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00783223;CSCRM00878615;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00824220;CSCRM00788949;CSCRM00835835;CSCRM00797954;CSCRM00823949;CSCRM0
*   0774569;CSCRM00797886;CSCRM00813329;CSCRM00793370
* 
* AR40.16.2.0; 0     13.03.2015 BSH4KOR
*   CSCRM00707991	[ComM 4.0] Pnc issue
*   CSCRM00754309	[ComM 4.0] PN Statemachine redesign
*   CSCRM00788987	[ComStd] [ComM] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00782942	[COM - COMM 40] serialization after preperae action
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765626	[ComM 40] : ComM redesign review points
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
* 
* AR40.15.2.0; 0     02.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:ComM_Priv$
**********************************************************************************************************************
</BASDKey>*/
