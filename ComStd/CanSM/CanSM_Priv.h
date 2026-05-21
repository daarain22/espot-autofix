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
* $Namespace_:\Comp\CanSM$
* $Class_____:H$
* $Name______:CanSM_Priv$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
#ifndef  CANSM_PRIV_H
#define  CANSM_PRIV_H

 /**
 * \defgroup CANSM_PRIV_H    CanSM_Priv - Private Function of CanSM.
 * \n
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanSM.h"

#if(CANSM_DEV_ERROR_DETECT != STD_OFF)
#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 * @ingroup CANSM_PRIV_H
 *
 * Indicates busoff recovery process is allowed
 */
#define CANSM_RECOVERY_ENABLED   1u

/**
 * @ingroup CANSM_PRIV_H
 *
 * Indicates busoff recovery process is not allowed
 */
#define CANSM_RECOVERY_DISABLED  2u

/**
 * @ingroup CANSM_PRIV_H
 *
 * CanSM Exclusive area
 */
#define CANSM_RESOURCE 0x01

/**
 * @ingroup CANSM_PRIV_H
 *
 *  Mutex Macro
 */
#define CANSM_MUTEX_FREE  1u
/**
 * @ingroup CANSM_PRIV_H
 *
 * Mutex Macro
 */
#define CANSM_MUTEX_BUSY  2u

/**
 * @ingroup CANSM_PRIV_H
 *
 * Network index error
 */
#define CANSM_NETWORKIDX_ERROR  255u

/**
 * @ingroup CANSM_PRIV_H
 *
 * Dem error definition for invalid DemeventParameterRef
 */
#define CANSM_DEM_DISABLED  0xffff


/* Check whether given condition is satisfied, call Det_ReportError() */
#if CANSM_DEV_ERROR_DETECT != STD_OFF
     /**
       * @ingroup CANSM_PRIV_H
       *
       * Macro For functions with return type as 'void'
       */
    #define CANSM_REPORT_ERROR(CONDITION, API, ERROR)                                                       \
                                   if(CONDITION)                                                                \
                                   {                                                                            \
                                        Det_ReportError((CANSM_MODULE_ID), (0u), (API), (ERROR));\
                                        return;                                                                 \
                                   }


     /**
       * @ingroup CANSM_PRIV_H
       *
       * Macro For functions with return type as 'Std_ReturnType'
       */
    #define CANSM_REPORT_ERROR_NOK(CONDITION, API, ERROR)                                                   \
                                   if(CONDITION)                                                                \
                                   {                                                                            \
                                        Det_ReportError((CANSM_MODULE_ID), (0u), (API), (ERROR));\
                                        return E_NOT_OK;                                                        \
                                   }



#else
    #define CANSM_REPORT_ERROR(CONDITION, API, ERROR)

    #define CANSM_REPORT_ERROR_NOK(CONDITION, API, ERROR)

#endif

/**
 * @ingroup CANSM_PRIV_H
 *
 * Value to indicate CanSM network's initialization
 */
#define CANSM_INIT  TRUE

/**
 * @ingroup CANSM_PRIV_H
 *  Macro for Releasing Mutex
 *   No Interrupt Protection required for Releasing the Mutex beacuse the Thread(Process) has already
 *  accquired the Mutex
 */
#define CanSM_ReleaseMutex(Indx_Network)         \
        /* Set Mutex to FREE */                   \
        CanSM_stMutex_a[Indx_Network] = CANSM_MUTEX_FREE;  \


/*********************Timer Related Macros*********************************************************/

/**
 * @ingroup CANSM_PRIV_H
 *
 * Init Timer Macro for all Networks
 */
#define CanSM_InitTimer(Indx_Network)                                                                      \
do                                                                                                         \
{                                                                                                          \
    /* Initilaize the Timer Count */                                                                      \
    CanSM_TimerConfig_a[Indx_Network].cntTick_u16 = 0;               \
    /* Set the State to INIT Mode */                                                                       \
    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_INIT;     \
}while(0)


/**
 * @ingroup CANSM_PRIV_H
 *
 * Start Timer Macro for all Networks
 */
#define CanSM_StartTimer(Indx_Network)                                                                     \
do                                                                                                        \
{                                                                                                          \
    /* Initilaize the Timer Count */                                                                      \
    CanSM_TimerConfig_a[Indx_Network].cntTick_u16 = 0;               \
    /* Set the State to RUNNING Mode */                                                                    \
    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_RUNNING;  \
}while(0)



/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/**
 * @ingroup CANSM_PRIV_H
 * Timer State Types\n
 * typedef enum CanSM_TimerStateType_Enum
 *  {\n
 *   CANSM_TIMER_INIT        = 1,\n
 *   CANSM_TIMER_RUNNING     = 2,\n
 *   CANSM_TIMER_ELAPSED     = 3,\n
 *   CANSM_TIMER_CANCELLED   = 4\n
   }CanSM_TimerStateType;
 */
typedef enum CanSM_TimerStateType_Enum
{
    CANSM_TIMER_INIT        = 1,
    CANSM_TIMER_RUNNING     = 2,
    CANSM_TIMER_ELAPSED     = 3,
    CANSM_TIMER_CANCELLED   = 4

}CanSM_TimerStateType;

/**
 * @ingroup CANSM_PRIV_H
 * CanSM Timer Configuration Structure\n
 *  typedef struct
 *  {
 *   VAR(uint16, TYPEDEF)                 cntTick_u16;        Current Timer Tick Value
 *   VAR(CanSM_TimerStateType, TYPEDEF)   stTimer;             State of the Timer
 *  }CanSM_TimerConfig;
 */
typedef struct
{
    VAR(uint16, TYPEDEF)                 cntTick_u16;
    VAR(CanSM_TimerStateType, TYPEDEF)   stTimer;

}CanSM_TimerConfig;

/**
 * @ingroup CANSM_PRIV_H
 * CanSM Network Configuration Structure\n
 *  typedef struct
 *  {\n
 *    #if (CANSM_DEM_BUSOFF_REPORT != STD_OFF)\n
 *    VAR(Dem_EventIdType, TYPEDEF)                 busoffErrID;         Dem EventID for a bus-off for a network handle\n                                                          shall report a failed production error state to the DEM\n
 *    #endif\n
 *    VAR(uint16, TYPEDEF)                 borTimeL1_u16;       Count Value for Bus-Off Recovery time in Level 1\n
 *    VAR(uint16, TYPEDEF)                 borTimeL2_u16;       Count Value for Bus-Off Recovery time in Level 2\n
 *    VAR(uint16, TYPEDEF)                 borTimeTxEnsured_u16;Value in Counts for No Bus Off Event Check \n
 *    VAR(uint8, TYPEDEF)                 trcv_hndle_u8;        CAN Tranceiver Handle \n
 *    VAR(uint8, TYPEDEF)                 cntrl_startidx_u8;    Start Index of the Controllers\n
 *    VAR(uint8, TYPEDEF)                 cntrl_endidx_u8;      End Index of the controllers\n
 *    VAR(uint8, TYPEDEF)                 borCntL1L2_u8;       Count Value at which bus-off recovery state machine\n
 *                                                               switches from level 1 to level 2\n
 *    VAR(NetworkHandleType, TYPEDEF)    comM_channelId;             Network Handle\n
 *    #if (CANSM_BOR_TXCONFIRMATION != STD_OFF)\n
 *    VAR(boolean, TYPEDEF)               borTxConf;\n
 *    #endif\n
} CanSM_NetworkConf_t;

 */
typedef struct
{
#if (CANSM_DEM_BUSOFF_REPORT != STD_OFF)
        VAR(Dem_EventIdType, TYPEDEF)                 busoffErrID;
#endif
    VAR(uint16, TYPEDEF)                 borTimeL1_u16;
    VAR(uint16, TYPEDEF)                 borTimeL2_u16;
    VAR(uint16, TYPEDEF)                 borTimeTxEnsured_u16;
    VAR(uint8, TYPEDEF)                 trcv_hndle_u8;
    VAR(uint8, TYPEDEF)                 cntrl_startidx_u8;
    VAR(uint8, TYPEDEF)                 cntrl_endidx_u8;
    VAR(uint8, TYPEDEF)                 borCntL1L2_u8;
    VAR(NetworkHandleType, TYPEDEF)    comM_channelId;
#if (CANSM_BOR_TXCONFIRMATION != STD_OFF)
    VAR(boolean, TYPEDEF)               borTxConf;
#endif

} CanSM_NetworkConf_t;

/**
 * @ingroup CANSM_PRIV_H
 * typedef struct
 *  {
 *   P2FUNC(void, TYPEDEF, CanSM_ChangeBaudCallback) (VAR(Std_ReturnType,AUTOMATIC));                       Pointer to function
 *  }CanSM_CallbackFuncType;
 */
typedef struct
{
    P2FUNC(void, TYPEDEF, CanSM_ChangeBaudCallback) (VAR(Std_ReturnType,AUTOMATIC));
}CanSM_CallbackFuncType;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/**
 * @ingroup CANSM_PRIV_H
 *
 * CanSM networks' configurations
 */
#define CANSM_START_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
extern CONST(CanSM_NetworkConf_t, CANSM_CONST) CanSM_NetworkConf_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"

#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)

/**
 * @ingroup CANSM_PRIV_H
 *
 * Callback from CanSM
 */
/* commented since this is not supported currently
#define CANSM_START_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
extern CONST(CanSM_CallbackFuncType, CANSM_CONST) CanSM_Callback;
#define CANSM_STOP_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
*/

/**
 * @ingroup CANSM_PRIV_H
 *
 * Requested baudrate value
 */
#define CANSM_START_SEC_VAR_CLEARED_32
#include "CanSM_MemMap.h"
extern VAR(uint32, CANSM_VAR) CanSM_ChangeBaudRate_Value_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_32
#include "CanSM_MemMap.h"
/**
 * @ingroup CANSM_PRIV_H
 *
 * Return value from CanSM_CheckBaudrate()
 */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
extern VAR(boolean, CANSM_VAR) CanSM_CheckBR_Status_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
#endif

/* FC_VariationPoint_START */
#if (CANSM_SET_BAUDRATE_API == STD_ON)
/**
 * @ingroup CANSM_PRIV_H
 *
 * Requested baudrateConfigId value
 */
#define CANSM_START_SEC_VAR_CLEARED_16
#include "CanSM_MemMap.h"
extern VAR(uint16, CANSM_VAR) CanSM_BaudRateConfigID_Value_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_16
#include "CanSM_MemMap.h"
#endif
/* FC_VariationPoint_END */

/**
 * @ingroup CANSM_PRIV_H
 *
 * Change-baudrate substates
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(CanSM_ChangeBR_Substates, CANSM_VAR) CanSM_ChangeBR_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * Static Controller Configuration
 */
#define CANSM_START_SEC_CONST_8
#include "CanSM_MemMap.h"
extern CONST(uint8, CANSM_CONST) CanSM_ControllerConf_a[CANSM_NUM_CAN_CONTROLLERS];
#define CANSM_STOP_SEC_CONST_8
#include "CanSM_MemMap.h"
/**
 * @ingroup CANSM_PRIV_H
 *
 * Current network communication mode
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(CanSM_NetworkModeStateType, CANSM_VAR) CanSM_currComM_Mode_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * Cuurent busoff recovery substate
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(CanSM_BusOffRecoveryStateType, CANSM_VAR) CanSM_currBOR_State_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
/**
 * @ingroup CANSM_PRIV_H
 *
 * Network busoff counter value
 */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
extern VAR(uint8, CANSM_VAR) CanSM_BusOff_Cntr_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
/**
 * @ingroup CANSM_PRIV_H
 *
 * Bus-Off State Machine Mode - Enable Recovery or Disable Recovery
 */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
extern VAR(uint8, CANSM_VAR) CanSM_stBORMode_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * Network timer Configuration
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(CanSM_TimerConfig, CANSM_VAR)  CanSM_TimerConfig_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * Mutex Support for CanSM
 */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
extern VAR(uint8, CANSM_VAR) CanSM_stMutex_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * Requested ComM Mode
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(ComM_ModeType, CANSM_VAR)  CanSM_reqComM_Mode_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * Pending BusOff Recovery ISR
 */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
extern VAR(boolean, CANSM_VAR) CanSM_stBusOffISRPend_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * CanSM initialization indication flag
 */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
extern VAR(boolean, CANSM_VAR) CanSM_stInit_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of the substates in Prepare to NOCOM (PN not supported)for each networ
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(CanSM_NoPN_PreNoCom_Substates, CANSM_VAR) CanSM_NoPN_PreNoCom_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of the substates in Prepare to FULLCOM, for each network
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(CanSM_Pre_FullCom_Substates, CANSM_VAR) CanSM_Pre_FullCom_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of Transceiver mode indication received
 */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
extern VAR(boolean, CANSM_VAR) CanSM_Trcv_ModeInd_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of Controller mode indication received
 */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
extern VAR(boolean, CANSM_VAR) CanSM_Ctrl_ModeInd_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of No. of E_NOT_OKs received for each network ie T_REPEAT_MAX counter
 */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
extern VAR(uint8, CANSM_VAR) CanSM_Num_Unsuccessful_ModeReq_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track if a network has a transceiver configured or not
 */
#define CANSM_START_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"
extern CONST(boolean, CANSM_VAR) CanSM_Network_TrcvConfigd_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of the networks which support PN
 */
#define CANSM_START_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"
extern CONST(boolean, CANSM_CONST) CanSM_Network_PN_Supported_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"

#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of the substates in Prepare to NOCOM (with PN support)for each network
 */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(CanSM_PN_PreNoCom_Substates, CANSM_VAR) CanSM_PN_PreNoCom_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/**
 * @ingroup CANSM_PRIV_H
 *
 * To keep track of indications received during PRE_NOCOM with PN support
 */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
extern VAR(boolean, CANSM_VAR) CanSM_PN_Substate_Ind_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
#endif

#if (CANSM_VARIANT_INFO == 2)
/*Pointer to the active config set*/
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern P2CONST(CanSM_ConfigType, CANSM_CONST, CANSM_CONST) CanSM_ConfigSetPtr;
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"


/*Flag to keep track of which config set is active in CanIf*/
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
extern VAR(uint8, CANSM_VAR) CanSM_ActiveCfgSet;
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
#endif

/*Array to hold the last value notified to ComM_BusSM_ModeIndication()*/
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
extern VAR(ComM_ModeType, CANSM_VAR) CanSM_BusSMMode_t_a_u8[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/*Flag to keep track of CanSM module initialisation status*/
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
extern VAR(boolean, CANSM_VAR) CanSM_InitStatus_b;
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/*#ifndef  CANSM_PRIV_H*/
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784040;CSCRM00893937;CSCRM00894636;CSCRM00934604;CSCRM00723824;CSCRM0
*   0892708;CSCRM00902183;CSCRM00910862;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00797122;CSCRM00878628;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 1     03.06.2015 BSH4KOR
*   CSCRM00874858;CSCRM00797149
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788996	[ComStd][CanIf] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00670224	[ComStd][CanSM][AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration ans measurement data in A2L
*   CSCRM00669713	[CUBAS][CanSM] CDG-SMT identification in BAMF
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00581170	[CanSM AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.9.0.0; 0     28.08.2013 KHS4KOR
*   CSCRM00556302 [CanSM AR40]Problems with CanSM_GetCurrentComMode()
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00506380 [CanSM4.0]Support of BswM
*   CSCRM00505900 [CanSM4.0]Implementation of left out DET checks
*   CSCRM00492399 [ComStd AR40]Update OAW scripts due to discontinuation of 
*   CUBEC compatiblity support
*   CSCRM00510601 [CanSMAR40] All SchM_xxx files should have a possibility to 
*   distinguish between different resources
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:CanSM_Priv$
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
