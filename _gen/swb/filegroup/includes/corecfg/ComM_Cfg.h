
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
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * Generator__: ComM / AR40.18.0.1                Module Package Version
 * Editor_____: ECU.WorX_2015.1.1                Tool Version
 * Model______: 2.3.0.4             ECU Parameter Definition Version
 *
 </VersionHead>*/



#ifndef  COMM_CFG_H_
#define  COMM_CFG_H_


/***********************************************************************************/
/*                                        INCLUDES                                 */
/***********************************************************************************/
#include "ComM_Types.h"
#include "Rte_ComM_Type.h"



/***********************************************************************************/
/*                                        DEFINES                                  */
/***********************************************************************************/

#define COMM_CAN                STD_ON
#define COMM_LIN                STD_OFF
#define COMM_FLXRY              STD_OFF
#define COMM_ETH                STD_OFF

#define COMM_NO_OF_USERS        2
#define COMM_NO_OF_CHANNELS     2

#define COMM_DEV_ERROR_DETECT               STD_ON
#define COMM_SYNCHRONOUS_WAKE_UP            STD_ON
#define COMM_VERSION_INFO_API               STD_ON

/* Configure Nm Support */
#define COMM_NM_SUPPORT                     STD_ON

/* Configure DCM support */
#define COMM_DCM_SUPPORT                    STD_ON

/* Configure RTE support */
#define COMM_RTE_SUPPORT                    STD_OFF

/* PNC SUPPORT */
#define COMM_PNC_ENABLED        STD_OFF

/* PNC ERA SUPPORT */
#define COMM_PNC_GW_ENABLED     STD_OFF

/* LIMIT TO NOCOM SUPPORT */
#define COMM_LIMIT_TO_NOCOM_ENABLED    STD_OFF
/* PREVENT WAKEUP SUPPORT */
#define COMM_PREVENT_WAKEUP_ENABLED      STD_OFF
/* Common inhibition switch */
#define COMM_INHIBITION_ENABLED     ((COMM_PREVENT_WAKEUP_ENABLED != STD_OFF) || (COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF))
#define COMM_MAX_NO_OF_PNCS                 (48)

#define COMM_NO_OF_PNCS         (0)

#define COMM_NO_OF_CH_WITH_PNC     (0)
#define COMM_NO_OF_BUSTYPECH_WITH_PNC      (0)



/*************************************************************************************/
/*                              Channel Symbolic Names                               */
/*************************************************************************************/

#define         ComMConf_ComMChannel_ComMChannel_PT_CAN       ((NetworkHandleType)0)

#define         ComMConf_ComMChannel_ComMChannel_APPL_CAN       ((NetworkHandleType)1)


/*************************************************************************************/
/*                              User Symbolic Names                               */
/*************************************************************************************/

#define     ComMConf_ComMUser_ComMUser_PT_CAN        (0)

#define     ComMConf_ComMUser_ComMUser_APPL_CAN        (1)


/*************************************************************************************/
/*                              Pnc Symbolic Names                                   */
/*************************************************************************************/






typedef struct
{
     P2FUNC(Std_ReturnType, COMM_APPL_CODE, BusSm_RequestComMode)(NetworkHandleType, ComM_ModeType);
     P2FUNC(Std_ReturnType, COMM_APPL_CODE, BusSm_GetCurrentComMode)(NetworkHandleType,
                    P2VAR(ComM_ModeType, AUTOMATIC, COMM_APPL_DATA) ComM_ModePtr);
}ComM_BusSmApiType;


/****************************************Users structure type**************************/
typedef struct
{
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) DirectChannels_p;
#if (COMM_PNC_ENABLED != STD_OFF)
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) Pncs_p;
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
    uint8 NumDirectChannels_u8;
    uint8 NumAllChannels_u8;
#if (COMM_PNC_ENABLED != STD_OFF)
    uint8 NumPnc_u8;
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
}ComM_UsersType;


/****************************************Channels structure type**************************/
typedef struct ComM_ChannelTypeStruct
{
#if (COMM_PNC_ENABLED != STD_OFF)
    P2CONST(uint16,COMM_CONST,COMM_APPL_CONST) TxSigIdList_p;
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) Pncs_p;
#endif
#if (COMM_INHIBITION_ENABLED)
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) DirectUsers_p;
#endif
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) AllUsers_p;
    ComM_BusType BusType_e;
    ComM_NMVariantType ComMNmVariant_e;
#if (COMM_PNC_GW_ENABLED != STD_OFF)
    ComM_PncGatewayType PncGwType;
#endif    // #if (COMM_PNC_GW_ENABLED != STD_OFF)
    uint32 NmLightTimeout_u32;
    uint16 TMinFullComModeDuration_u16;
    NetworkHandleType BusSMChannelId_u8;
#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
    uint8 numPncs_u8;
#endif //#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
#if (COMM_INHIBITION_ENABLED)
    uint8 numDirectUsers_u8;
    uint8 InhibitionInitValue_u8;
#endif // #if (COMM_INHIBITION_ENABLED)
    uint8 numAllUsers_u8;
#if(COMM_PNC_ENABLED != STD_OFF)
    boolean PncNmRequest;
#endif // #if (COMM_PNC_ENABLED == STD_ON)
}ComM_ChannelType;

/****************************************Pncs structure type**************************/
typedef struct ComM_PncStructType
{
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) Channels; /* Channels Per PNC */
#if(COMM_INHIBITION_ENABLED)
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) Users_p; /* Users per PNC */
#endif // #if (COMM_INHIBITION_ENABLED)
    uint16 PrepareSleepTimer;
#if(COMM_INHIBITION_ENABLED)
    uint8 NumUsers_u8;
#endif //#if(COMM_INHIBITION_ENABLED)
    uint8 NumChannels;
}ComM_PncConfigStruct_t;

#if (COMM_RTE_SUPPORT != STD_OFF)
extern FUNC(void, COMM_CODE) ComM_Rte_Switch_UM_CurrentMode(VAR(ComM_UserHandleType, AUTOMATIC) UserId, VAR(uint8, AUTOMATIC) lowestMode);
#endif




/*************************************** *Extern Definitions **************************/
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
extern CONST(ComM_ChannelType,COMM_CONST) ComM_ChanelList[];
extern CONST(ComM_UsersType,COMM_CONST) ComM_UserList[];
extern CONST(ComM_BusSmApiType, COMM_CONST) ComM_BusSmApi[];
#if (COMM_PNC_ENABLED != STD_OFF)
extern CONST(ComM_PncConfigStruct_t,COMM_CONST) ComM_PncList[];
extern CONST(uint16, COMM_CONST) ComM_ERA_RxSig[][COMM_NO_OF_PNCS];
extern CONST(uint16, COMM_CONST) ComM_EIRA_RxSig[][COMM_NO_OF_PNCS];
#endif
#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
#define COMM_START_SEC_CONST_8
#include "ComM_Cfg_MemMap.h"
#if (COMM_INHIBITION_ENABLED)
extern CONST(ComM_InhibitionStatusType, COMM_CONST) ComM_EcuGroupClassification_Init;
#endif
#define COMM_STOP_SEC_CONST_8
#include "ComM_Cfg_MemMap.h"


#endif  // #ifndef  COMM_CFG_H_
