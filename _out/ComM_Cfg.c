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


/***********************************************************************************/
/*                                        INCLUDES                                 */
/***********************************************************************************/
#include "ComStack_Types.h"
#include "ComM_Cfg.h"
#include "ComM_Priv.h"
#include "Std_Types.h"

#if(COMM_CAN == STD_ON)
#include "CanSM_ComM.h"
#endif
#if(COMM_LIN == STD_ON)
#include "LinSM.h"
#endif
#if(COMM_FLXRY == STD_ON)
#include "FrSM.h"
#endif
#if(COMM_ETH == STD_ON)
#include "EthSM.h"
#endif
/**************************************Start of channel data***************************************/
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

#if (COMM_PNC_ENABLED != STD_OFF)


#endif      // #if (COMM_PNC_ENABLED == STD_ON)
#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
#endif
#if (COMM_INHIBITION_ENABLED)

static CONST(uint8, COMM_CONST) ComM_DirectUsersPerChannel_ComMChannel_PT_CAN[] = {
ComMConf_ComMUser_ComMUser_PT_CAN};


static CONST(uint8, COMM_CONST) ComM_DirectUsersPerChannel_ComMChannel_APPL_CAN[] = {
ComMConf_ComMUser_ComMUser_APPL_CAN};

#endif


static CONST(uint8, COMM_CONST) ComM_AllUsersPerChannel_ComMChannel_PT_CAN[] = {
    ComMConf_ComMUser_ComMUser_PT_CAN    };


static CONST(uint8, COMM_CONST) ComM_AllUsersPerChannel_ComMChannel_APPL_CAN[] = {
    ComMConf_ComMUser_ComMUser_APPL_CAN    };


#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
/**************************************End of channel data**************************************/

/********************************* Start of channel list *******************************************/
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

CONST(ComM_ChannelType,COMM_CONST) ComM_ChanelList[] = {
{
    /* Main function period is 10 */
    /* Channel : ComMChannel_PT_CAN */
#if (COMM_PNC_ENABLED != STD_OFF)
    NULL_PTR,
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
    NULL_PTR,
#endif // ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
#if (COMM_INHIBITION_ENABLED)
    ComM_DirectUsersPerChannel_ComMChannel_PT_CAN,
#endif //#if (COMM_INHIBITION_ENABLED)
    ComM_AllUsersPerChannel_ComMChannel_PT_CAN,
    COMM_BUS_TYPE_CAN,
    FULL,
#if (COMM_PNC_GW_ENABLED != STD_OFF)
    COMM_GATEWAY_TYPE_ACTIVE,
#endif    // #if (COMM_PNC_GW_ENABLED != STD_OFF)
    1000,
    500,
    0,
#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
    0,
#endif //#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
#if (COMM_INHIBITION_ENABLED)
    1,
    0x0,
#endif // #if (COMM_INHIBITION_ENABLED)
    1,
#if (COMM_PNC_ENABLED != STD_OFF)
    FALSE,
#endif // #if (COMM_PNC_ENABLED == STD_ON)
}
,
{
    /* Main function period is 10 */
    /* Channel : ComMChannel_APPL_CAN */
#if (COMM_PNC_ENABLED != STD_OFF)
    NULL_PTR,
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
    NULL_PTR,
#endif // ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
#if (COMM_INHIBITION_ENABLED)
    ComM_DirectUsersPerChannel_ComMChannel_APPL_CAN,
#endif //#if (COMM_INHIBITION_ENABLED)
    ComM_AllUsersPerChannel_ComMChannel_APPL_CAN,
    COMM_BUS_TYPE_CAN,
    NONE,
#if (COMM_PNC_GW_ENABLED != STD_OFF)
    COMM_GATEWAY_TYPE_ACTIVE,
#endif    // #if (COMM_PNC_GW_ENABLED != STD_OFF)
    1000,
    500,
    1,
#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
    0,
#endif //#if ((COMM_INHIBITION_ENABLED) &&(COMM_PNC_ENABLED != STD_OFF))
#if (COMM_INHIBITION_ENABLED)
    1,
    0x0,
#endif // #if (COMM_INHIBITION_ENABLED)
    1,
#if (COMM_PNC_ENABLED != STD_OFF)
    FALSE,
#endif // #if (COMM_PNC_ENABLED == STD_ON)
}
};

#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
/*****************************************End of channel list*******************************************/

/*****************************************Start of user data*******************************************/
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

static CONST(uint8,COMM_CONST) ComM_DirectChannelsPerUser_ComMUser_PT_CAN[] = {
    ComMConf_ComMChannel_ComMChannel_PT_CAN    
};



static CONST(uint8,COMM_CONST) ComM_DirectChannelsPerUser_ComMUser_APPL_CAN[] = {
    ComMConf_ComMChannel_ComMChannel_APPL_CAN    
};


#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

#if(COMM_RTE_SUPPORT != STD_OFF)
#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

FUNC(void, COMM_CODE) ComM_Rte_Switch_UM_CurrentMode(VAR(ComM_UserHandleType, AUTOMATIC) UserId, VAR(uint8, AUTOMATIC) lowestMode)
{
    Std_ReturnType retVal;

    switch (UserId)
    {
	    case 0:
	    {
	        retVal = Rte_Switch_UM_ComMUser_PT_CAN_CurrentMode(lowestMode);
	    }
	    break;
	    case 1:
	    {
	        retVal = Rte_Switch_UM_ComMUser_APPL_CAN_CurrentMode(lowestMode);
	    }
	    break;
	    default:
	    {
	        retVal = E_OK;
	    }
	    break;
    }
    (void)retVal;
}
#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"
#endif


/*****************************************Start of user list*******************************************/
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

CONST(ComM_UsersType,COMM_CONST) ComM_UserList[] =
{
{
    ComM_DirectChannelsPerUser_ComMUser_PT_CAN,
#if (COMM_PNC_ENABLED != STD_OFF)
    NULL_PTR,
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
    1,
    1,
#if (COMM_PNC_ENABLED != STD_OFF)
    0
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
}
,
{
    ComM_DirectChannelsPerUser_ComMUser_APPL_CAN,
#if (COMM_PNC_ENABLED != STD_OFF)
    NULL_PTR,
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
    1,
    1,
#if (COMM_PNC_ENABLED != STD_OFF)
    0
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
}
};

#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
/*****************************************End of user list*******************************************/


#if (COMM_PNC_ENABLED == STD_ON)

/*****************************************Start of pnc data*******************************************/
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"


#if(COMM_INHIBITION_ENABLED)

#endif

#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
/*****************************************End of pnc data*******************************************/
/*****************************************Start of pnc list*******************************************/
#if (COMM_PNC_ENABLED != STD_OFF)
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
CONST(ComM_PncConfigStruct_t,COMM_CONST) ComM_PncList[] =
{
};
#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
#endif // #if (COMM_PNC_ENABLED != STD_OFF)
/*****************************************End of pnc list*******************************************/

#endif // #if (COMM_PNC_ENABLED == STD_ON)


/**********************************Declaration and definition of dummy api's****************************/
#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"
static FUNC(Std_ReturnType, COMM_CODE) ComM_Dummy_RequestComMode
                                                (
                                                VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                                VAR(ComM_ModeType, AUTOMATIC) ComM_Mode
                                                );

static FUNC(Std_ReturnType,COMM_CODE) ComM_Dummy_GetCurrentComMode
                                                (
                                                VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                                P2VAR(ComM_ModeType, AUTOMATIC, COMM_APPL_DATA) ComM_ModePtr
                                                );


static FUNC(Std_ReturnType, COMM_CODE) ComM_Dummy_RequestComMode
                                                (
                                                VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                                VAR(ComM_ModeType, AUTOMATIC) ComM_Mode
                                                )
{
    (void) NetworkHandle;
    (void) ComM_Mode;
    return E_OK;
}

static FUNC(Std_ReturnType,COMM_CODE) ComM_Dummy_GetCurrentComMode
                                                (
                                                VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                                P2VAR(ComM_ModeType, AUTOMATIC, COMM_APPL_DATA) ComM_ModePtr
                                                )
{
    *ComM_ModePtr = ComM_ChannelStruct[NetworkHandle].ChannelMode_u8;
    return E_OK;
}
#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
CONST(ComM_BusSmApiType, COMM_CONST) ComM_BusSmApi[] =
{
    /* MISRA RULE 16.4 VIOLATION:Different <Bus>SM's use different parameters. Hence it is not possible to
    solve this warning */
    {
        // COMM_BUS_TYPE_CAN
        &CanSM_RequestComMode,
        &CanSM_GetCurrentComMode
    }
    ,
    {
        // COMM_BUS_TYPE_ETH
        &ComM_Dummy_RequestComMode,
        &ComM_Dummy_GetCurrentComMode
    }
    ,
    {
        // COMM_BUS_TYPE_FR
        &ComM_Dummy_RequestComMode,
        &ComM_Dummy_GetCurrentComMode
    }
    ,
    {
        // COMM_BUS_TYPE_INTERNAL
        &ComM_Dummy_RequestComMode,
        &ComM_Dummy_GetCurrentComMode
    }
    ,
    {
        // COMM_BUS_TYPE_LIN
        &ComM_Dummy_RequestComMode,
        &ComM_Dummy_GetCurrentComMode
    }
};
#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"


#if (COMM_PNC_GW_ENABLED == STD_ON)
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
CONST(uint16, COMM_CONST) ComM_ERA_RxSig[COMM_NO_OF_CH_WITH_PNC][COMM_NO_OF_PNCS] =
{
};

#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
#endif // #if (COMM_PNC_GW_ENABLED == STD_ON)

#if (COMM_PNC_ENABLED == STD_ON)
#define COMM_START_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
CONST(uint16, COMM_CONST) ComM_EIRA_RxSig[COMM_NO_OF_BUSTYPECH_WITH_PNC][COMM_NO_OF_PNCS] =
{

};

#define COMM_STOP_SEC_CONST_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"
#endif // #if (COMM_PNC_ENABLED == STD_ON)

#if ((COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)||(COMM_PREVENT_WAKEUP_ENABLED != STD_OFF))
#define COMM_START_SEC_CONST_8
#include "ComM_Cfg_MemMap.h"
CONST(ComM_InhibitionStatusType, COMM_CONST) ComM_EcuGroupClassification_Init = 0x00;
#define COMM_STOP_SEC_CONST_8
#include "ComM_Cfg_MemMap.h"
#endif // #if (COMM_MODE_LIMITATION != STD_OFF)||(COMM_WAKEUP_INHIBITION != STD_OFF)

