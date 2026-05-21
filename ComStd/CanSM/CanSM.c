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
* $Class_____:C$
* $Name______:CanSM$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanSM_ComM.h"
#include "CanSM_Cbk.h"
#include "CanSM_Priv.h"
#include "CanIf.h"
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANIF_AR_RELEASE_MINOR_VERSION) || (CANIF_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "CanSM_Cfg_SchM.h"
#if (!defined(SCHM_AR_RELEASE_MAJOR_VERSION) || (SCHM_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SCHM_AR_RELEASE_MINOR_VERSION) || (SCHM_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


#include "BswM_CanSM.h"
#if (!defined(BSWM_AR_RELEASE_MAJOR_VERSION) || (BSWM_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BSWM_AR_RELEASE_MINOR_VERSION) || (BSWM_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#if (CANSM_DEM_BUSOFF_REPORT != STD_OFF)
#include "Dem.h"
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || (DEM_AR_RELEASE_MAJOR_VERSION != CANSM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || (DEM_AR_RELEASE_MINOR_VERSION != CANSM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

/*
 ***************************************************************************************************
 * Global Variables
 ***************************************************************************************************
 */

/* Static Network Configuration */
/* MISRA RULE 43 VIOLATION: Constant expression assigned to enum */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
CONST(CanSM_NetworkConf_t, CANSM_CONST) CanSM_NetworkConf_a[CANSM_NUM_CAN_NETWORKS] = {CANSM_NETWORK_CONF};
#define CANSM_STOP_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"

//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
//extern void CANSM_DCM_EXTERN_DECLARATION;
//CONST(CanSM_CallbackFuncType, CANSM_CONST) CanSM_Callback = { &CANSM_DCMCALLBACK};
//#endif

#if (CANSM_VARIANT_INFO == 1)
/* Static Controller Configuration */
/* It is assumed that Controllers indices are Zero Based*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
/*This shall be enabled only for Pre-Compile OR (Post-build AND Design-1)*/
#define CANSM_START_SEC_CONST_8
#include "CanSM_MemMap.h"
CONST(uint8, CANSM_CONST) CanSM_ControllerConf_a[CANSM_NUM_CAN_CONTROLLERS] = {CANSM_CONTROLLER_CONF};
#define CANSM_STOP_SEC_CONST_8
#include "CanSM_MemMap.h"
#endif

#if (CANSM_VARIANT_INFO == 2)
/* Static Controller Configuration */
/* It is assumed that Controllers indices are Zero Based*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
/*This shall be enabled only for (Post-build AND Design-2)*/
#define CANSM_START_SEC_CONST_8
#include "CanSM_MemMap.h"
CONST(uint8, CANSM_CONST) CanSM_Ctrl2Channel_LUT[CANSM_NUM_CAN_CONTROLLERS][CANSM_NUM_CFGSETS_IN_CANIF] =  {CANSM_CONTROLLER_CONF};
#define CANSM_STOP_SEC_CONST_8
#include "CanSM_MemMap.h"
#endif


/* Current Network Mode State */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(CanSM_NetworkModeStateType, CANSM_VAR) CanSM_currComM_Mode_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/* Current BOR State */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(CanSM_BusOffRecoveryStateType, CANSM_VAR) CanSM_currBOR_State_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/*Busoff counter*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
VAR(uint8, CANSM_VAR) CanSM_BusOff_Cntr_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"

/*Bus-Off State Machine Mode - Enable Recovery or Disable Recovery*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
VAR(uint8, CANSM_VAR) CanSM_stBORMode_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"

/*Timer Configuration*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(CanSM_TimerConfig, CANSM_VAR)  CanSM_TimerConfig_a[CANSM_NUM_CAN_NETWORKS] ;
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/* Mutex Support for CanSM*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
VAR(uint8, CANSM_VAR) CanSM_stMutex_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"

/*Requested ComM Mode */
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(ComM_ModeType, CANSM_VAR)  CanSM_reqComM_Mode_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/* Pending BusOff Recovery ISR*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
VAR(boolean, CANSM_VAR) CanSM_stBusOffISRPend_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/*CanSM initialization indication flag*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
VAR(boolean, CANSM_VAR) CanSM_stInit_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/*To hold the recent baudrate of the network*/
#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_32
#include "CanSM_MemMap.h"
VAR(uint32, CANSM_VAR) CanSM_ChangeBaudRate_Value_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_32
#include "CanSM_MemMap.h"
#endif

/*To keep track of the substates in Prepare to NOCOM (PN not supported)for each network*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(CanSM_NoPN_PreNoCom_Substates, CANSM_VAR) CanSM_NoPN_PreNoCom_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/*To keep track of the substates in Prepare to FULLCOM, for each network*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(CanSM_Pre_FullCom_Substates, CANSM_VAR) CanSM_Pre_FullCom_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/*To keep track of the substates in Change Baudrate, for each network*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(CanSM_ChangeBR_Substates, CANSM_VAR) CanSM_ChangeBR_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/*To keep track of Transceiver mode indication received*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
VAR(boolean, CANSM_VAR) CanSM_Trcv_ModeInd_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/*To keep track of Controller mode indication received*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
VAR(boolean, CANSM_VAR) CanSM_Ctrl_ModeInd_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/*To keep track of No. of E_NOT_OKs received for each network ie T_REPEAT_MAX counter*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
VAR(uint8, CANSM_VAR) CanSM_Num_Unsuccessful_ModeReq_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"

/*To keep track of the status returned by CanSM_CheckBaudrate(), for each network*/
#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
VAR(boolean, CANSM_VAR) CanSM_CheckBR_Status_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
#endif
/* FC_VariationPoint_START */
/*To keep track of the CanSM_ChangeBaudtrans(), for each network*/
#if (CANSM_SET_BAUDRATE_API == STD_ON)
/*To hold the BaudrateConfigID*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_16
#include "CanSM_MemMap.h"
VAR(uint16, CANSM_VAR) CanSM_BaudRateConfigID_Value_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_16
#include "CanSM_MemMap.h"
#endif
/* FC_VariationPoint_END */

/*To keep track if a network has a transceiver configured or not*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"
CONST(boolean, CANSM_CONST) CanSM_Network_TrcvConfigd_a[CANSM_NUM_CAN_NETWORKS] = {CANSM_TRCVID_REFERD};
#define CANSM_STOP_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"

/*To keep track of the networks which support PN*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"
CONST(boolean, CANSM_CONST) CanSM_Network_PN_Supported_a[CANSM_NUM_CAN_NETWORKS] = {CANSM_PN_SUPPORT};
#define CANSM_STOP_SEC_CONST_BOOLEAN
#include "CanSM_MemMap.h"

#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
/*To keep track of the substates in Prepare to NOCOM (with PN support)for each network*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(CanSM_PN_PreNoCom_Substates, CANSM_VAR) CanSM_PN_PreNoCom_Substates_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/*To keep track of indications received during PRE_NOCOM with PN support*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
VAR(boolean, CANSM_VAR) CanSM_PN_Substate_Ind_a[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
#endif


#if (CANSM_VARIANT_INFO == 2)
/*Pointer to the active config set*/
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
P2CONST(CanSM_ConfigType, CANSM_CONST, CANSM_CONST) CanSM_ConfigSetPtr;
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"


/*Flag to keep track of which config set is active in CanIf*/
#define CANSM_START_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
VAR(uint8, CANSM_VAR) CanSM_ActiveCfgSet;
#define CANSM_STOP_SEC_VAR_CLEARED_8
#include "CanSM_MemMap.h"
#endif

/*Array to hold the last value notified to ComM_BusSM_ModeIndication()*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"
VAR(ComM_ModeType, CANSM_VAR) CanSM_BusSMMode_t_a_u8[CANSM_NUM_CAN_NETWORKS];
#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanSM_MemMap.h"

/*Flag to keep track of CanSM module initialisation status*/
/* MISRA RULE 8.5 VIOLATION: This is variable is required for debugging */
#define CANSM_START_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"
VAR(boolean, CANSM_VAR) CanSM_InitStatus_b = FALSE;
#define CANSM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "CanSM_MemMap.h"

/*
 ***************************************************************************************************
 * Static Function Prototype Declarations
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetMutex(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_NO2FULL_COM(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_FULL2SILENT_COM(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_SILENT2FULL_COM(VAR(uint8, AUTOMATIC) Indx_Network);

//static FUNC(void, CANSM_CODE) CanSM_SILENT2NO_COM(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_NetworkModeTrans(VAR(uint8, AUTOMATIC)  Indx_Network,
                                   VAR(ComM_ModeType, AUTOMATIC) ComM_Mode);

static FUNC(void, CANSM_CODE) CanSM_BusOffTransitions(VAR(uint8, AUTOMATIC) Indx_Network);


static FUNC(void, CANSM_CODE) CanSM_NoPN_Prep2NoCom(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_NoPN_StopCtrls(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_NoPN_Sleep2SleepWait(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_NoPN_Normal2NormalWait(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_NoPN_Standby2StandbyWait(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PreFullCom2PreNoCom(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PreFull_Standby2Normal(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PreFull_NormalWait2Stopped(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PreFull_StoppedWait2Started(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PreFull_StartedWait2End(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_NoPN_PreNoCom_Continuous(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PreFullCom_Continuous(VAR(uint8, AUTOMATIC) Indx_Network);
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/* FC_DeviationPoint_START */
#if ((CANSM_CHANGE_BAUDRATE_API == STD_ON) || (CANSM_SET_BAUDRATE_API == STD_ON))
/* FC_DeviationPoint_END */
/* FC_CODE_START */
//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* FC_CODE_END */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_ChangeBR_Continuous(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_ChangeBR2PreNoCom(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_ChangeBR_Stopped2Started(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_ChangeBR_Started2PrepFin(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_ChangeBR_PrepFin2Fin(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_ChangeBaudTrans(VAR(uint8, AUTOMATIC)  Indx_Network);
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif

#if (CANSM_BOR_TXCONFIRMATION != STD_OFF)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(Std_ReturnType, CANSM_CODE) CanSM_CheckTxRxNotification(VAR(uint8, AUTOMATIC) Indx_Network);
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif

#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"

static FUNC(void, CANSM_CODE) CanSM_PN_PreNoCom_Continuous(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_Prep2NoCom(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_ClearWUF2Stopped(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_Stopped2Normal(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_Normal2Standby(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_Standby2Sleep(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_Sleep2WFlagInSleep(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_WFlagInSleep2Finish(VAR(uint8, AUTOMATIC) Indx_Network);

static FUNC(void, CANSM_CODE) CanSM_PN_WFlagNotInSleep2Repeat(VAR(uint8, AUTOMATIC) Indx_Network);

#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif

/*CanSM configuraiton structure*/
#if (CANSM_VARIANT_INFO == 2)
#define CANSM_START_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
const CanSM_ConfigType CanSM_Config[CANSM_NUM_CFGSETS_IN_CANIF] = {CANSM_CONFIG_STRUCT};
#define CANSM_STOP_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
#else
#define CANSM_START_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
const CanSM_ConfigType CanSM_Config = {0};
#define CANSM_STOP_SEC_CONST_UNSPECIFIED
#include "CanSM_MemMap.h"
#endif
/**
 ***************************************************************************************************
 * \moduledescription
 *  Initilaize the CanSM Modules. This Function Initializes all the static variables to default value
 *  It sets the CanIf and CanTrcv to Init values and also sets the CanSM Network Mode State Machine to
 *  OFFLINE. It further send an OFFLINE Bus Indication to the ComM
 *
 * \param   void
 * \arg     -
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_Init(const CanSM_ConfigType* ConfigPtr)
{

	VAR(uint8_least, AUTOMATIC) indx_network;

    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;

    /*BswM to be reported with CANSM_BSWM_NO_COMMUNICATION (common for all networks*/
    stBswM_Mode=CANSM_BSWM_NO_COMMUNICATION;

    //VAR(Std_ReturnType, AUTOMATIC) stVal;
    //stVal = E_OK;

#if (CANSM_VARIANT_INFO == 2)
    /*Store the pointer to active config set*/
    CanSM_ConfigSetPtr = ConfigPtr;

    /*Get the active config set index and store it*/
    CanSM_ActiveCfgSet = CanSM_ConfigSetPtr->ConfigIndex;
    #else
    (void)ConfigPtr;
    #endif

#if (CANSM_VARIANT_INFO == 2)
    for(indx_network =CanSM_ConfigSetPtr->ChnlStartIdx; indx_network < ((CanSM_ConfigSetPtr->ChnlStartIdx) +(CanSM_ConfigSetPtr->NumChannels)) ; indx_network++)
    #else
    for(indx_network =0; indx_network < CANSM_NUM_CAN_NETWORKS ; indx_network++)
    #endif

    {
        /*Initialize the Static Variables*/
        CanSM_currComM_Mode_a[indx_network]     = CANSM_BSM_S_NOT_INITIALIZED;
        CanSM_currBOR_State_a[indx_network]     = CANSM_BOR_IDLE;
        CanSM_BusOff_Cntr_a[indx_network]       = 0;
        CanSM_stBORMode_a[indx_network]         = CANSM_RECOVERY_DISABLED;
        CanSM_stMutex_a[indx_network]           = CANSM_MUTEX_FREE;
        CanSM_reqComM_Mode_a[indx_network]      = COMM_NO_COMMUNICATION ;
        CanSM_stBusOffISRPend_a[indx_network]   = FALSE;
        CanSM_stInit_a[indx_network]            = FALSE;
        CanSM_InitTimer(indx_network);

        #if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
        CanSM_ChangeBaudRate_Value_a[indx_network] =0xFFFFFFFFu;
        CanSM_CheckBR_Status_a[indx_network]=FALSE;
        #endif
        /* FC_VariationPoint_START */
        #if(CANSM_SET_BAUDRATE_API == STD_ON)
        /*Initilalize CanSM_BaudRateConfigID_Value_a[indx_network] with a invalid value*/
        CanSM_BaudRateConfigID_Value_a[indx_network] = 0xFFFFu;
        #endif
        /* FC_VariationPoint_END */
        /*First substate of Prepare to NOCOM*/
        CanSM_NoPN_PreNoCom_Substates_a[indx_network] = CANSM_NO_PN_S_CC_STOPPED;

        /*No substates to be traversed in Prepare to FULLCOM*/
        CanSM_Pre_FullCom_Substates_a[indx_network] = CANSM_PRE_FULLCOM_DEFAULT;

        /*No substates to be traversed in Change Baudrate main state*/
        CanSM_ChangeBR_Substates_a[indx_network]=CANSM_BR_DEFAULT;

        /*Initialise T_REPEAT_MAX counter to 0*/
        CanSM_Num_Unsuccessful_ModeReq_a[indx_network]= 0;

        /*Make CanSM_Trcv_ModeInd_a[] as TRUE, if no transceiver is configured ie if CanSM_Network_TrcvConfigd_a[] is FALSE
         * If transceiver is configured then CanSM_Trcv_ModeInd_a[] is FALSE*/
        if(CanSM_Network_TrcvConfigd_a[indx_network] == FALSE)
        {
            /*Always set to TRUE and shall never be set to FALSE.*/
            CanSM_Trcv_ModeInd_a[indx_network] = TRUE;
        }
        else
        {
            /*Set CanSM_Trcv_ModeInd_a[] to FALSE. It would be set to TRUE in CanSM_TransceiverModeIndication()*/
            CanSM_Trcv_ModeInd_a[indx_network] = FALSE;

            /*When transceiver is configured, also check if PN is supported*/
            if(CanSM_Network_PN_Supported_a[indx_network] == TRUE)
            {
                #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
                /*If yes initialise the PN-mode indication flag to FALSE. This will be set to TRUE
                 * in CanSM_ClearTrcvWufFlagIndication(), CanSM_CheckTransceiverWakeflagIndication()*/
                CanSM_PN_Substate_Ind_a[indx_network] = FALSE;

                /*Initialise CanSM_PN_PreNoCom_Substates_a[] with the first substate of PN_PRE_NOCOM */
                CanSM_PN_PreNoCom_Substates_a[indx_network] = CANSM_PN_S_CLEAR_WUF;
                #endif

                /*Reset the PRE_NOCOM substate to DEFAULT, since it will not be used for this network*/
                CanSM_NoPN_PreNoCom_Substates_a[indx_network] = CANSM_NO_PN_DEFAULT;
            }

            /*else, no need to initialise CanSM_PN_Substate_Ind_a[] since it will be disabled
             * no need to initialise CanSM_NoPN_PreNoCom_Substates_a[] since it will not be used*/

        }

        /*Controller mode indication to FALSE. This would be set to TRUE in CanSM_ControllerModeIndication()*/
        CanSM_Ctrl_ModeInd_a[indx_network] = FALSE;


            /*The present state of the network [during initialisation]*/
            CanSM_currComM_Mode_a[indx_network]       = CANSM_BSM_S_PRE_NOCOM;
            /*Start the PRE_NOCOM or PN_PRE_NOCOM state machine. Call the required function accordingly*/
            /* If the network doesn't support PN, then call CanSM_NoPN_PreNoCom_Continuous()*/
            if(CanSM_Network_PN_Supported_a[indx_network] == FALSE)
            {
                /* FC_VariationPoint_START */
                #if(CANSM_STARTUP_NO_PRENOCOM_CONFIGD != STD_ON)
                /* FC_VariationPoint_END */
                CanSM_NoPN_PreNoCom_Continuous(indx_network);
                /* FC_VariationPoint_START */
                #else
                    {
                    /*No more transitions in PRE_NOCOM*/
                    CanSM_NoPN_PreNoCom_Substates_a[indx_network]=CANSM_NO_PN_DEFAULT;

                     /*Since the next main state possible is FULL_COM, so the sub-state is CANSM_PRE_FULLCOM_S_TRCV_NORMAL*/
                    CanSM_Pre_FullCom_Substates_a[indx_network] = CANSM_PRE_FULLCOM_S_TRCV_NORMAL;

                    /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
                    CanSM_currComM_Mode_a[indx_network]    = CANSM_BSM_S_NOCOM;

                    /*The network is now initialized*/
                    CanSM_stInit_a[indx_network]=TRUE;
                    }
                #endif
                /* FC_VariationPoint_END */
            }
            /* If the network supports PN, then call CanSM_PN_PreNoCom_Continuous()*/
            else
            {
                #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
                CanSM_PN_PreNoCom_Continuous(indx_network);
                #endif
            }

        /*Notify DEM that there is no busoff*/
        #if (CANSM_DEM_BUSOFF_REPORT != STD_OFF)
        if(CanSM_NetworkConf_a[indx_network].busoffErrID != CANSM_DEM_DISABLED)
        {
            Dem_ReportErrorStatus(CanSM_NetworkConf_a[indx_network].busoffErrID,DEM_EVENT_STATUS_PASSED);
        }
        #endif

        /*Notify BswM with CANSM_BSWM_NO_COMMUNICATION*/
        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[indx_network].comM_channelId,stBswM_Mode);

        /*Initialise the CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
        CanSM_BusSMMode_t_a_u8[indx_network] = (ComM_ModeType)CANSM_BSM_S_NOCOM;

    }

    /*CanSM module is now initialised*/
    CanSM_InitStatus_b = TRUE;

}/*CanSM_Init() ends*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This function attempts to to aqquire the Mutex for function execution in pre-emptive environment.
 * If Mutex is available, this Function returns E_OK else it returns E_NOT_OK.
 * This is an Internal Function
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \return  Std_ReturnType
 * \retval  E_OK     - Mutex FREE and accquired
 *          E_NOT_OK - Mutex BUSY
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetMutex(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(Std_ReturnType, AUTOMATIC) stVal;

    /*Initialization of Local Variables*/
    stVal = E_NOT_OK;

    /* Critical section Enter*/
    SchM_Enter_CanSM_GetMutexNoNest();

    /* Check if Mutex is available */
    if(CanSM_stMutex_a[Indx_Network] == CANSM_MUTEX_FREE)
    {
        /* Set Mutex to BUSY */
        CanSM_stMutex_a[Indx_Network] = CANSM_MUTEX_BUSY;

        stVal = E_OK;
    }
    /* Check if Mutex is BUSY */
    else
    {
        /* FC_VariationPoint_START */
        stVal = E_NOT_OK;
        /* FC_VariationPoint_END */
    }

    /* Critical section Exit*/
    SchM_Exit_CanSM_GetMutexNoNest();

    return(stVal);
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 * This function does all the  necessary tasks when there is a Network Mode Transition from NO_COM
 * to FULL_COM. This is an Internal Function
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NO2FULL_COM(VAR(uint8, AUTOMATIC) Indx_Network)
{

    /*These variables are used to hold a local copy of the globals*/
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;
    VAR(CanSM_Pre_FullCom_Substates, AUTOMATIC) FulComSS_Temp;

    VAR(boolean, AUTOMATIC) TrcvModeInd_Temp;
    VAR(boolean, AUTOMATIC) CtrlModeInd_Temp;

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copies*/
    UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

    FulComSS_Temp = CanSM_Pre_FullCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


       /*Proceed if the T_REPEAT_MAX counter has not exceeded the limit...*/
    if(UnsuccessfulCtr_Temp < CANSM_MODEREQ_MAX)
    {

               switch(FulComSS_Temp)
               {

                    case CANSM_PRE_FULLCOM_S_TRCV_NORMAL:
                   {
                       CanSM_PreFullCom_Continuous(Indx_Network);
                   }
                   break;



                   case CANSM_PRE_FULLCOM_S_TRCV_NORMAL_WAIT:
                   {
                       /* Critical section Enter*/
                       SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                       /*Make a local copy of CanSM_Trcv_ModeInd_a[Indx_Network]*/
                       TrcvModeInd_Temp = CanSM_Trcv_ModeInd_a[Indx_Network];

                       /* Critical section Exit*/
                       SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                       /*Wait state is completed only if the indication have been received*/
                       if(TrcvModeInd_Temp==TRUE)
                       {

                              /* Critical section Enter*/
                              SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                        /*Reset the transceiver mode indication flag to FALSE only if transceivers are configured
                         * ie CanSM_Network_TrcvConfigd_a[indx_network] == TRUE*/
                        if(CanSM_Network_TrcvConfigd_a[Indx_Network] == TRUE)
                        {
                            CanSM_Trcv_ModeInd_a[Indx_Network]=FALSE;
                        }


                           /*Set the Timer to Elapsed Mode */
                           CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;


                           /*Go to next sub state*/
                           CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_CC_STOPPED;

                              /* Critical section Exit*/
                              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                           CanSM_PreFullCom_Continuous(Indx_Network);
                       }

                       /*check if timeout has occurred and proceed accordingly*/
                       else
                       {
                              /* Critical section Enter*/
                              SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                           if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                           {
                               /*Set the Timer to Elapsed Mode */
                               CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                               /*Move to previous substate ie S_TRCV_NORMAL*/
                               CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_TRCV_NORMAL;

                           }

                              /* Critical section Exit*/
                              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                       }


                   }
                   break;



                   case CANSM_PRE_FULLCOM_S_CC_STOPPED_WAIT:
                   {
                       /* Critical section Enter*/
                       SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                       /*Make local copy of CanSM_Ctrl_ModeInd_a[Indx_Network]*/
                       CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

                       /* Critical section Exit*/
                       SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                       /* Check whether controller mode indication was received */
                       if(CtrlModeInd_Temp==TRUE)
                       {

                           /*Set the Timer to Elapsed Mode */
                           CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;


                           /* Critical section Enter*/
                           SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                           /*Set Controller mode indication to FALSE */
                           CanSM_Ctrl_ModeInd_a[Indx_Network]=FALSE;

                           /*Go to next sub state*/
                           CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_CC_STARTED;

                              /* Critical section Exit*/
                              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                           CanSM_PreFullCom_Continuous(Indx_Network);
                       }

                       /*check if timeout has occurred and proceed accordingly*/
                       else
                       {
                         /* Critical section Enter*/
                           SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                          if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                           {
                               /*Set the Timer to Elapsed Mode */
                               CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                               /*Move to previous substate ie S_CC_STOPPED*/
                               CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_CC_STOPPED;

                           }

                              /* Critical section Exit*/
                              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                       }

                   }
                   break;



                   case CANSM_PRE_FULLCOM_S_CC_STARTED_WAIT:
                   {
                       /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Make local copy of CanSM_Ctrl_ModeInd_a[Indx_Network]*/
                    CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

                    /* Critical section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                       /* Check whether controller mode indication was received */
                       if(CtrlModeInd_Temp==TRUE)
                       {
                           /*Set the Timer to Elapsed Mode */
                          CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                          /*Set variables so as to indicate the network is in FULLCOM*/
                          CanSM_PreFull_StartedWait2End(Indx_Network);

                       }

                       /*check if timeout has occurred and proceed accordingly*/
                       else
                       {
                              /* Critical section Enter*/
                           SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                          if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                           {
                               /*Set the Timer to Elapsed Mode */
                               CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                               /*Move to previous substate ie S_CC_STARTED*/
                               CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_CC_STARTED;

                           }

                          /* Critical section Exit*/
                          SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                       }

                   }
                   break;



                   case CANSM_PRE_FULLCOM_S_CC_STOPPED:
                   {

                       CanSM_PreFullCom_Continuous(Indx_Network);

                   }
                   break;


                   case CANSM_PRE_FULLCOM_S_CC_STARTED:
                   {

                       CanSM_PreFullCom_Continuous(Indx_Network);
                   }
                   break;

                   default:

                       /*dummy*/

                   break;


               }/*switch ends*/

    }

       /*If T_REPEAT_MAX counter has exceeded the limit, go to NOCOM via PRE_NOCOM*/
       else
       {
        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

           /*Reset the T_REPEAT_MAX counter*/
           CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


           /*Go to PRE_NOCOM since the T_REPEAT_MAX counter has exceeded
            * BswM is reported with CANSM_BSWM_NO_COMMUNICATION inside this function
            * DET is reported inside this function*/
           CanSM_PreFullCom2PreNoCom(Indx_Network);
       }


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 * This function carries out all the  necessary tasks when there is a Network Mode Transition from
 * FULL_COM to SILENT_COM. This is an Internal Function
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_FULL2SILENT_COM(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(uint8_least, AUTOMATIC) idx_cntrl;
    VAR(ComM_ModeType, AUTOMATIC) stCom_Mode;
    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;


    /* The BOR Mode is Disabled first, because if this Function is pre-empted by the CanSM_ControllerBusOff
       the change in the BOR Mode will not allow any Processing in the Function CanSM_ControllerBusOff */


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /* Change the BOR Mode  */
    CanSM_stBORMode_a[Indx_Network] =  (uint8)CANSM_RECOVERY_DISABLED;

    /* Change the BOR State */
    CanSM_currBOR_State_a[Indx_Network] = CANSM_BOR_IDLE;

    /*Reset T_REPEAT_MAX counter*/
    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;


    /*Set the Current Mode of CAN State Machine */
    CanSM_currComM_Mode_a[Indx_Network] = CANSM_BSM_S_SILENTCOM;

    /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_SILENTCOM i.e COMM_SILENT_COMMUNICATION*/
    CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_SILENTCOM;

    /*If PN is supported*/
    if((CanSM_Network_PN_Supported_a[Indx_Network] == TRUE))
    {
        #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
        /*Keep the next possible PN substate in Prepare to NOCOM ready*/
        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;
        #endif
    }
    /*When PN is not supported */
    else
    {
        /*Keep the next possible substate in Prepare to NOCOM ready*/
        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;
    }

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



    /*Notify BswM */
    stBswM_Mode = CANSM_BSWM_SILENT_COMMUNICATION;
    BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);

    /* Loop for All the Controllers in the Network */
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
        idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8 ;idx_cntrl++)
    {
        /* set TX PDU to OFFLINE Mode */
        /* MISRA RULE 86 VIOLATION: Return Value not checked, as this transition is not expected to return E_NOT_OK */
        CanIf_SetPduMode(idx_cntrl,CANIF_SET_TX_OFFLINE);
    }

    /*Notify to ComM about CanSM state Transition*/
    stCom_Mode = COMM_SILENT_COMMUNICATION ;
    ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stCom_Mode);

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 * This function carries out all the  necessary tasks when there is a Network Mode Transition from
 * SILENT_COM to FULL_COM. This is an Internal Function
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_SILENT2FULL_COM(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(ComM_ModeType, AUTOMATIC) stCom_Mode;
    VAR(uint8_least, AUTOMATIC) idx_cntrl;
    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;

    /* Copy the current BswM state*/
    stBswM_Mode=CANSM_BSWM_FULL_COMMUNICATION;
    BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);


    /* Loop for All the Controllers in the Network */
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
        ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8)) ;
        idx_cntrl++)
    {
        /* Set TX PDU Mode to ONLINE */
        CanIf_SetPduMode(idx_cntrl,CANIF_SET_TX_ONLINE);

    }


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Set the Current Mode of CAN State Machine */
    CanSM_currComM_Mode_a[Indx_Network] = CANSM_BSM_S_FULLCOM;

    /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_FULLCOM i.e COMM_FULL_COMMUNICATION*/
    CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_FULLCOM;

    /*** Bus-Off Recovery state Machine Processing ***/

    /* Reset Bus-Off Counter */
    CanSM_BusOff_Cntr_a[Indx_Network] = 0;

    /* Start Timer */
    CanSM_StartTimer(Indx_Network);

    /* Change the BOR State */
    CanSM_currBOR_State_a[Indx_Network] = CANSM_S_BUS_OFF_CHECK;

    /*Change Bus-Off State Machine Mode to Recovery enabled*/
    CanSM_stBORMode_a[Indx_Network] =  (uint8)CANSM_RECOVERY_ENABLED;

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /*Notify to ComM about CanSM state Transition*/
    stCom_Mode = COMM_FULL_COMMUNICATION;
    ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stCom_Mode);


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This function Controls the Network Mode state Machine. Whenever a valid Network Mode Transition
 * is requested, this function Valiadates the request and calls the corresponding function for
 * actual Network Mode Transition.
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \param   ComM_ModeType
 * \arg     ComM_Mode - Communication Mode  from Com Manger.
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NetworkModeTrans(VAR(uint8, AUTOMATIC)  Indx_Network,
                                   VAR(ComM_ModeType, AUTOMATIC) ComM_Mode)
{

    VAR(CanSM_NetworkModeStateType, AUTOMATIC) currComM_Mode;

    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /* Get the Current ComM State*/
    currComM_Mode = CanSM_currComM_Mode_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /*If Current State in NO_COM and Requested state is FULL_COM*/
    if((currComM_Mode == CANSM_BSM_S_PRE_FULLCOM) && (ComM_Mode == COMM_FULL_COMMUNICATION ))
    {
        CanSM_NO2FULL_COM(Indx_Network);
    }
    else if((currComM_Mode == CANSM_BSM_S_FULLCOM) && ((ComM_Mode != COMM_FULL_COMMUNICATION )) )
    {
        /* Function Call for FULL COM to SILENT COM Transition*/
        CanSM_FULL2SILENT_COM(Indx_Network);

    }
    else if((currComM_Mode == CANSM_BSM_S_SILENTCOM) && ((ComM_Mode == COMM_FULL_COMMUNICATION )) )
    {
        /* Function Call for SILENT COM to FULL COM Transition*/
        CanSM_SILENT2FULL_COM(Indx_Network);

    }
    else if((currComM_Mode == CANSM_BSM_S_SILENTCOM) && ((ComM_Mode == COMM_NO_COMMUNICATION )) )
    {

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_PRE_NOCOM;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        /*Notify BswM with CANSM_BSWM_NO_COMMUNICATION*/
        stBswM_Mode=CANSM_BSWM_NO_COMMUNICATION;
        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);


        /*If PN is supported Call PN related function ie CanSM_PN_Prep2NoCom()*/
        if((CanSM_Network_PN_Supported_a[Indx_Network] == TRUE))
        {
            #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
            CanSM_PN_Prep2NoCom(Indx_Network);
            #endif
        }
        /*Else it means that, PN is not supported, hence call No-PN related, ie CanSM_NoPN_Prep2NoCom() */
        else
        {
            CanSM_NoPN_Prep2NoCom(Indx_Network);
        }

    }
    /*This transition is allowed only if CanSM_Num_Unsuccessful_ModeReq_a[]>CANSM_MODEREQ_MAX when the network is in
     * FULL_COM
     * 1) For transition from CANSM_BSM_S_NOT_INITIALIZED to CANSM_BSM_S_NOCOM
     * 2) For transition from CANSM_BSM_S_PRE_FULLCOM to CANSM_BSM_S_NOCOM, when CANSM_MODEREQ_MAX is exceeded in CANSM_BSM_S_PRE_FULLCOM
     * 3) For FULL_COM to NO_COM due to CANSM_MODEREQ_MAX being exceeded
     * 4) For transition from SILENT_COMM to NO_COM*/

    else if ((currComM_Mode==CANSM_BSM_S_PRE_NOCOM)&&(ComM_Mode==COMM_NO_COMMUNICATION))
    {

        /*If PN is supported Call PN related function ie CanSM_PN_Prep2NoCom()*/
        if((CanSM_Network_PN_Supported_a[Indx_Network] == TRUE))
        {
            #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
            CanSM_PN_Prep2NoCom(Indx_Network);
            #endif
        }
        /*Else it means that, PN is not supported, hence call No-PN related, ie CanSM_NoPN_Prep2NoCom()*/
        else
        {
            CanSM_NoPN_Prep2NoCom(Indx_Network);
        }

    }
    else
    {
        /* Not be a Valid Transition*/

    }
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This function Controls the CanController and the Pdu Modes for a network when a change BaudRate is requested.
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */

/* FC_DeviationPoint_START */
#if ((CANSM_CHANGE_BAUDRATE_API == STD_ON) || (CANSM_SET_BAUDRATE_API == STD_ON))
/* FC_DeviationPoint_END */
/* FC_CODE_START */
//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* FC_CODE_END */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_ChangeBaudTrans(VAR(uint8, AUTOMATIC)  Indx_Network)
{
	VAR(uint8_least, AUTOMATIC) idx_cntrl;
    VAR(ComM_ModeType,AUTOMATIC)stComM_Mode;

    VAR(uint8,AUTOMATIC)UnsuccessfulCtr_Temp;
    VAR(CanSM_ChangeBR_Substates,AUTOMATIC)BRChgSS_Temp;
    VAR(boolean, AUTOMATIC) CtrlModeInd_Temp;




    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
    UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /* Critical section Enter*/
    SchM_Enter_CanSM_BaudModesNoNest();

    /*Make local copy of CanSM_ChangeBR_Substates_a[Indx_Network] and use it for switch statement*/
    BRChgSS_Temp = CanSM_ChangeBR_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BaudModesNoNest();

    /* Check If T_REPEAT_MAX counter reaches maximum value */
    if(UnsuccessfulCtr_Temp<CANSM_MODEREQ_MAX)
    {
        switch(BRChgSS_Temp)
        {
            case CANSM_BR_S_CC_STOPPED_WAIT:
            {
                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Make a local copy of */
                CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                /* Check if controller mode indication is TRUE*/
                if(CtrlModeInd_Temp==TRUE)
                {
                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;


                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset the controller mode indication to FALSE*/
                    CanSM_Ctrl_ModeInd_a[Indx_Network]=FALSE;

                     /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
                    CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_NOCOM;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BaudModesNoNest();

                    /*move to next state*/
                    CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_S_CC_STARTED;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BaudModesNoNest();


                    /*Notify ComM*/
                    stComM_Mode=COMM_NO_COMMUNICATION;
                    ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stComM_Mode);


                    /*Call CanIf_ChangeBaudrate() with baudrate = the required baud rate that has been stored now...*/
                    /* Loop for All the Controllers in the Network and request with new baudrate*/
                    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
                   ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
                    idx_cntrl++)
                    {
                    /* FC_VariationPoint_START */
                    #if(CANSM_CHANGE_BAUDRATE_API == STD_ON)
                    /* FC_VariationPoint_END */
                        /*If E_NOT_OK is returned, Do not retry. Proceed further normally*/
                        if(E_NOT_OK==CanIf_ChangeBaudrate(idx_cntrl,CanSM_ChangeBaudRate_Value_a[Indx_Network]))
                        {
                            /*Notify DCM about failure / success*/
                            //CanSM_Callback.CanSM_ChangeBaudCallback(stFuncVal);

                            /*Abort the baudrate change for the network*/
                            break;
                        }
                    /* FC_VariationPoint_START */
                    #endif

                    #if(CANSM_SET_BAUDRATE_API == STD_ON)
                        /*If E_NOT_OK is returned, Do not retry. Proceed further normally*/
                        if(E_NOT_OK==CanIf_SetBaudrate(idx_cntrl, CanSM_BaudRateConfigID_Value_a[Indx_Network]))
                        {
                            /*Abort the baudrate change for the network*/
                            break;
                        }
                    #endif
                    /* FC_VariationPoint_END */
                    }
                    /*Baudrate change ends*/

                    /*Set the controllers to STARTED*/
                    CanSM_ChangeBR_Continuous(Indx_Network);

                }

                /*check if timeout has occurred and proceed accordingly.*/
                else
                {
                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BaudModesNoNest();

                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {

                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;


                        /*Move to previous substate ie S_CC_STOPPED*/
                        CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_S_CC_STOPPED;

                    }

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BaudModesNoNest();

                }


            }
            break;

            case CANSM_BR_S_CC_STARTED_WAIT:
            {

                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Make a local copy of */
                CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                if(CtrlModeInd_Temp==TRUE)
                {

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;


                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset the controller mode indication variable*/
                    CanSM_Ctrl_ModeInd_a[Indx_Network]=FALSE;

                      /*Reset the E_NOT_OK counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BaudModesNoNest();

                    /*No more states in Change Baudrate main state*/
                    CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_DEFAULT;
                    /* FC_VariationPoint_START */
                    #if(CANSM_CHANGE_BAUDRATE_API == STD_ON)
                    /* FC_VariationPoint_END */
                    /*Reset the flag*/
                    CanSM_CheckBR_Status_a[Indx_Network]=FALSE;

                    /*Reset the BaudRate change request*/
                    CanSM_ChangeBaudRate_Value_a[Indx_Network] = 0xFFFFFFFFu;
                    /* FC_VariationPoint_START */
                    #endif

                    #if(CANSM_SET_BAUDRATE_API == STD_ON)

                    /*Reset the BaudRate change request*/
                    CanSM_BaudRateConfigID_Value_a[Indx_Network] = 0xFFFFu;
                    #endif
                    /* FC_VariationPoint_END */
                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BaudModesNoNest();


                    /*BAUDRATE_CHANGE is now over, Go to the recently requested network mode*/
                    CanSM_ChangeBR_PrepFin2Fin(Indx_Network);

                }

                /*check if timeout has occurred and proceed accordingly.*/
                else
                {

                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BaudModesNoNest();

                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {

                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate ie S_CC_STOPPED*/
                        CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_S_CC_STARTED;

                    }

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BaudModesNoNest();

                }


            }
            break;




            case CANSM_BR_S_CC_STOPPED:
            {

                CanSM_ChangeBR_Continuous(Indx_Network);
            }
            break;

            case CANSM_BR_S_CC_STARTED:
            {
                CanSM_ChangeBR_Continuous(Indx_Network);
            }
            break;

            default:
                /*To avoid MISRA warning*/
            break;

        }/*end of switch*/

    }
    else
    {
        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

           /*Reset the T_REPEAT_MAX counter*/
           CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


           /*Go to PRE_NOCOM since T_REPEAT_MAX counter has exceeded.
            * BswM is notified inside this.
            * DET is reported inside this function*/
        CanSM_ChangeBR2PreNoCom(Indx_Network);
    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif


/**
 ***************************************************************************************************
 * \module description
 * This function checks if the given baudrate is configured for all the controllers in the Network.
 * The function returns E_OK if the baud rate is configured for all the CanControllers in the Network.
 * The function returns E_NOT_OK if the baud rate is not configured for any one of the CanControllers
 * in the Network
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \param   uint32
 * \arg     dBaudRate_u32 - BaudRate in bps.
 * \return  Std_ReturnType
 * \retval  E_OK/E_NOT_OK
 *
 ***************************************************************************************************
 */
#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"

FUNC(Std_ReturnType, CANSM_CODE) CanSM_CheckBaudrate(
                                                VAR(uint8, AUTOMATIC) Indx_Network,
                                                CONST(uint32,AUTOMATIC) dBaudRate_u32
                                                )
{

	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    VAR(Std_ReturnType, AUTOMATIC) stFuncVal;

    VAR(boolean, AUTOMATIC) NwInitStatus_Temp;
    VAR(CanSM_NetworkModeStateType, AUTOMATIC) CurrNwMode_Temp;

    stFuncVal = E_NOT_OK;

#if (CANSM_VARIANT_INFO == 2)
    /*Check if the given 'Indx_Network' is NOT relevant for the active config set.
     * Return E_NOT_OK if NOT relevant
     * Proceed normally if relevant*/
    if(!(CanSM_ConfigSetPtr->ChnlStartIdx <= Indx_Network) && (Indx_Network < (CanSM_ConfigSetPtr->ChnlStartIdx + CanSM_ConfigSetPtr->NumChannels)))
    {
       return(stFuncVal);
    }
    #endif


    /*Notify DET if CanSM is not initialized and return E_NOT_OK*/
    CANSM_REPORT_ERROR_NOK((CANSM_INIT != CanSM_InitStatus_b),
                           ((uint8)CANSM_CHECKBAUDRATE_SID),
                           ((uint8)CANSM_E_UNINIT))


    /*Notify DET if Network handle is invalid and return E_NOT_OK */
    CANSM_REPORT_ERROR_NOK(((uint8)Indx_Network >= (uint8)CANSM_NUM_CAN_NETWORKS),
                            ((uint8)CANSM_CHECKBAUDRATE_SID),
                            ((uint8)CANSM_E_INVALID_NETWORK_HANDLE))


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy of CanSM_stInit_a[Indx_Network]*/
    NwInitStatus_Temp = CanSM_stInit_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*Return E_NOT_OK if the network is not initialised*/
    if(CANSM_INIT != NwInitStatus_Temp)
    {
        return(stFuncVal);
    }

    /* Loop for All the Controllers in the Network */
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
        (((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8)) ) ;
        idx_cntrl++)
    {
        /*Check if the baud rate is configured for the particular CanController(Node)
         * Also there must be no pending baudrate change request*/
        if(E_OK == CanIf_CheckBaudrate(idx_cntrl,dBaudRate_u32))
        {
            stFuncVal = E_OK;


        }
        else
        {
            stFuncVal = E_NOT_OK;

            /*Break so that the function returns E_NOT_OK to the caller*/
            break;
        }

    }

    /*Store the baudrate / changes only if NO baudrate change is already in progress*/

    /*If a baudrate change is already in progress, then irrespective of the value of 'stFuncVal',
     * just return the appropriate value without making any changes to CanSM_CheckBR_Status_a[] and  CanSM_ChangeBaudRate_Value_a[]*/

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make a local copy of CanSM_currComM_Mode_a[Indx_Network]*/
    CurrNwMode_Temp = CanSM_currComM_Mode_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    if(CurrNwMode_Temp != CANSM_BSM_S_CHANGE_BAUDRATE)
    {

        /* Critical section Enter*/
        SchM_Enter_CanSM_BaudModesNoNest();

        if(stFuncVal == E_OK)
        {
            /*Allow Baudrate change*/
            CanSM_CheckBR_Status_a[Indx_Network]=TRUE;

            /*Store baudrate value*/
            CanSM_ChangeBaudRate_Value_a[Indx_Network]=dBaudRate_u32;
        }

        else
        {
            /*Reset the flag*/
            CanSM_CheckBR_Status_a[Indx_Network]=FALSE;

            CanSM_ChangeBaudRate_Value_a[Indx_Network]=0xFFFFFFFFu;

        }

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BaudModesNoNest();


    }


    /*return E_OK / E_NOT_OK as appropriate*/
    return (stFuncVal);

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif
/* FC_VariationPoint_START */
/**
 ***************************************************************************************************
 * \module description
 * This service shall start an asynchronous process to change the baud rate for the configured CAN controllers of a certain CAN network when
 * the network is in FULLCOM. The baudrate change is allowed only if the network is in FULLCOM. The
 * function returns E_OK if the baudrate change is possible else returns E_NOT_OK
 * \param   NetworkHandleType
 * \arg     Network - Handle of the addressed CAN network for the baud rate change.
 * \param   uint16
 * \arg     BaudRateConfigID - references a baud rate configuration by ID.
 * \return  Std_ReturnType
 * \retval  E_OK/E_NOT_OK
 *
 ***************************************************************************************************
 */
#if (CANSM_SET_BAUDRATE_API == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(Std_ReturnType, CANSM_CODE) CanSM_SetBaudrate(
                                                    VAR(NetworkHandleType, AUTOMATIC) Network,
                                                    CONST(uint16,AUTOMATIC) BaudRateConfigID
                                                   )
{

    /*Return value*/
    VAR(Std_ReturnType, AUTOMATIC) stFuncVal;

    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;

    VAR(boolean, AUTOMATIC) NwInitStatus_Temp;

    VAR(CanSM_NetworkModeStateType, AUTOMATIC) CurrNwMode_Temp;

    VAR(CanSM_BusOffRecoveryStateType, AUTOMATIC) CurrBORMode_Temp;


    stFuncVal = E_NOT_OK;

#if (CANSM_VARIANT_INFO == 2)

    /*Check if the given 'Indx_Network' is NOT relevant for the active config set.
     * Return E_NOT_OK if NOT relevant
     * Proceed normally if relevant*/
    if(!(CanSM_ConfigSetPtr->ChnlStartIdx <= Network) && (Network < (CanSM_ConfigSetPtr->ChnlStartIdx + CanSM_ConfigSetPtr->NumChannels)))
    {
       return(stFuncVal);
    }
    #endif


    /*Notify DET if CanSM is not initialized and return E_NOT_OK*/
    CANSM_REPORT_ERROR_NOK((CANSM_INIT != CanSM_InitStatus_b),
                           ((uint8)CANSM_SETBAUDRATE_SID),
                           ((uint8)CANSM_E_UNINIT))

    /*Notify DET if Network handle is invalid and return E_NOT_OK*/
    CANSM_REPORT_ERROR_NOK(((uint8)Network >= (uint8)CANSM_NUM_CAN_NETWORKS),
                            ((uint8)CANSM_SETBAUDRATE_SID),
                            ((uint8)CANSM_E_INVALID_NETWORK_HANDLE))


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();


    /*Make local copy of CanSM_stInit_a[Network], CanSM_currComM_Mode_a[Network], CanSM_currBOR_State_a[Network]*/
    NwInitStatus_Temp = CanSM_stInit_a[Network];
    CurrNwMode_Temp = CanSM_currComM_Mode_a[Network];
    CurrBORMode_Temp = CanSM_currBOR_State_a[Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    if(CurrNwMode_Temp != CANSM_BSM_S_CHANGE_BAUDRATE)
        /* Critical section Enter*/
        SchM_Enter_CanSM_BaudModesNoNest();

        /*Make local copy of BaudRateConfigID*/
        CanSM_BaudRateConfigID_Value_a[Network] = BaudRateConfigID;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BaudModesNoNest();

    /*Return E_NOT_OK if the network is not initialised*/
    if(CANSM_INIT != NwInitStatus_Temp)
    {
        return(stFuncVal);
    }



    /*Accept the change only if network is in CANSM_BSM_S_FULLCOM and substate in CANSM_S_NO_BUS_OFF*/
    if((CurrNwMode_Temp==CANSM_BSM_S_FULLCOM) &&
       (CurrBORMode_Temp==CANSM_S_NO_BUS_OFF))
    {

        /*Return E_OK*/
        stFuncVal = E_OK;

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Start the asynchronous process to change the baud rate...*/

        /*Set current network mode to CANSM_BSM_S_CHANGE_BAUDRATE*/
        CanSM_currComM_Mode_a[Network]=CANSM_BSM_S_CHANGE_BAUDRATE;

        /*Disable Bus-off recovery during baudrate change*/
        CanSM_stBORMode_a[Network]=(uint8)CANSM_RECOVERY_DISABLED;

        /*Change the BOR State */
        CanSM_currBOR_State_a[Network] = CANSM_BOR_IDLE;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



        /* Critical section Enter*/
        SchM_Enter_CanSM_BaudModesNoNest();

        /*First substate in Change Baudrate main state*/
        CanSM_ChangeBR_Substates_a[Network]=CANSM_BR_S_CC_STOPPED;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BaudModesNoNest();



        /*Notify BswM about the baudrate change*/
        stBswM_Mode = CANSM_BSWM_CHANGE_BAUDRATE;
        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Network].comM_channelId,stBswM_Mode);

        CanSM_ChangeBR_Continuous(Network);
    }

    return (stFuncVal);

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif
/* FC_VariationPoint_END */

/**
 ***************************************************************************************************
 * \module description
 * This function checks if the given baudrate is configured for all the controllers in the Network and
 * the network is in FULLCOM. The baudrate change is allowed only if the network is in FULLCOM. The
 * function returns E_OK if the baudrate change is possible else returns E_NOT_OK and sets he baudrate
 * = 0xFFFFFFFFu.
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \param   uint32
 * \arg     dBaudRate_u32 - BaudRate in bps.
 * \return  Std_ReturnType
 * \retval  E_OK/E_NOT_OK
 *
 ***************************************************************************************************
 */
#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(Std_ReturnType, CANSM_CODE) CanSM_ChangeBaudrate(
                                                VAR(uint8, AUTOMATIC) Indx_Network,
                                                CONST(uint32,AUTOMATIC) dBaudRate_u32
                                                )
{

    /*Return value*/
    VAR(Std_ReturnType, AUTOMATIC) stFuncVal;
    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;


    VAR(uint32, AUTOMATIC) ReqBaudRateVal_Temp;

    VAR(boolean, AUTOMATIC) CheckBRStatus_Temp;

    VAR(boolean, AUTOMATIC) NwInitStatus_Temp;

    VAR(CanSM_NetworkModeStateType, AUTOMATIC) CurrNwMode_Temp;

    VAR(CanSM_BusOffRecoveryStateType, AUTOMATIC) CurrBORMode_Temp;


    stFuncVal = E_NOT_OK;

#if (CANSM_VARIANT_INFO == 2)

    /*Check if the given 'Indx_Network' is NOT relevant for the active config set.
     * Return E_NOT_OK if NOT relevant
     * Proceed normally if relevant*/
    if(!(CanSM_ConfigSetPtr->ChnlStartIdx <= Indx_Network) && (Indx_Network < (CanSM_ConfigSetPtr->ChnlStartIdx + CanSM_ConfigSetPtr->NumChannels)))
    {
       return(stFuncVal);
    }
    #endif


    /*Notify DET if CanSM is not initialized and return E_NOT_OK*/
    CANSM_REPORT_ERROR_NOK((CANSM_INIT != CanSM_InitStatus_b),
                           ((uint8)CANSM_CHANGEBAUDRATE_SID),
                           ((uint8)CANSM_E_UNINIT))

    /*Notify DET if Network handle is invalid and return E_NOT_OK*/
    CANSM_REPORT_ERROR_NOK(((uint8)Indx_Network >= (uint8)CANSM_NUM_CAN_NETWORKS),
                            ((uint8)CANSM_CHANGEBAUDRATE_SID),
                            ((uint8)CANSM_E_INVALID_NETWORK_HANDLE))


    /* Critical section Enter*/
    SchM_Enter_CanSM_BaudModesNoNest();

    /*Make local copy of CanSM_ChangeBaudRate_Value_a[Indx_Network], CanSM_CheckBR_Status_a[Indx_Network]*/
    ReqBaudRateVal_Temp = CanSM_ChangeBaudRate_Value_a[Indx_Network];
    CheckBRStatus_Temp = CanSM_CheckBR_Status_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BaudModesNoNest();

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();


    /*Make local copy of CanSM_stInit_a[Indx_Network], CanSM_currComM_Mode_a[Indx_Network], CanSM_currBOR_State_a[Indx_Network]*/
    NwInitStatus_Temp = CanSM_stInit_a[Indx_Network];
    CurrNwMode_Temp = CanSM_currComM_Mode_a[Indx_Network];
    CurrBORMode_Temp = CanSM_currBOR_State_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



    /*Notify DET if
     *  - CanSM_CheckBaudrate() was not called before the call of CanSM_ChangeBaudrate() or
     *  - CanSM_CheckBaudrate() returned E_NOT_OK
     *  - Invalid baudrate is requested or baudrate requested is other than the one for which CanSM_CheckBaudrate() returned E_OK*/
    CANSM_REPORT_ERROR_NOK(((ReqBaudRateVal_Temp == 0xFFFFFFFFu) || (CheckBRStatus_Temp==FALSE)||(ReqBaudRateVal_Temp!= dBaudRate_u32)),
                            ((uint8)CANSM_CHANGEBAUDRATE_SID),
                            ((uint8)CANSM_E_PARAM_INVALID_BAUDRATE))



    /*Return E_NOT_OK if the network is not initialised*/
    if(CANSM_INIT != NwInitStatus_Temp)
    {
        return(stFuncVal);
    }



    /*Accept the change only if network is in CANSM_BSM_S_FULLCOM and substate in CANSM_S_NO_BUS_OFF and
     * recent call of CanIf_CheckBaudrate() had returned TRUE*/
    if((CurrNwMode_Temp==CANSM_BSM_S_FULLCOM) &&
       (CurrBORMode_Temp==CANSM_S_NO_BUS_OFF) &&
       (CheckBRStatus_Temp==TRUE) &&
       (ReqBaudRateVal_Temp== dBaudRate_u32)
       )
    {

        /*Return E_OK*/
        stFuncVal = E_OK;

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Start the asynchronous process to change the baud rate...*/

        /*Set current network mode to CANSM_BSM_S_CHANGE_BAUDRATE*/
        CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_CHANGE_BAUDRATE;

        /*Disable Bus-off recovery during baudrate change*/
        CanSM_stBORMode_a[Indx_Network]=(uint8)CANSM_RECOVERY_DISABLED;

        /*Change the BOR State */
        CanSM_currBOR_State_a[Indx_Network] = CANSM_BOR_IDLE;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



        /* Critical section Enter*/
        SchM_Enter_CanSM_BaudModesNoNest();

        /*First substate in Change Baudrate main state*/
        CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_S_CC_STOPPED;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BaudModesNoNest();



        /*Notify BswM about the baudrate change*/
        stBswM_Mode = CANSM_BSWM_CHANGE_BAUDRATE;
        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);

        CanSM_ChangeBR_Continuous(Indx_Network);
    }



    return (stFuncVal);

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif

/**
 ***************************************************************************************************
 * \moduledescription
 * The API is used to Request CanSM to Change the Network Mode States. The CanSM first checks if there
 * is no pending request which is still not processed. If there are none, CanSM stores the Request and the
 * desired ComM mode. The Network Mode State change taskes place in next CanSM_Main_Function call.
 * This is done to ensure data consistency in case of pre-emtive function calls and Bus-Off Callback Functions
 *
 * \param   NetworkHandleType
 * \arg     NetworkIndex - Network Index of CanSM's networks
 * \param   ComM_ModeType
 * \arg     ComM_Mode - Requested Communication state from Com Manger.
 * \return  Std_ReturnType
 * \retval  E_OK     - Request Accepted
 *          E_NOT_OK - Request Denied
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(Std_ReturnType, CANSM_CODE) CanSM_RequestComMode( VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                     VAR(ComM_ModeType, AUTOMATIC) ComM_Mode )
{

    /*To store the return value*/
    VAR(Std_ReturnType, AUTOMATIC) stRet_Val;

    /*Local copy of the CanSM_currComM_Mode_a[]*/
    VAR(CanSM_NetworkModeStateType, AUTOMATIC) CurrNwMode_Temp;

    /*Local copy of CanSM_currBOR_State_a[]*/
    VAR(CanSM_BusOffRecoveryStateType, AUTOMATIC) CurrBORMode_Temp;

    VAR(boolean, AUTOMATIC) NwInitStatus_Temp;

    stRet_Val = E_OK;

#if (CANSM_VARIANT_INFO == 2)

    /*Check if the given 'Indx_Network' is NOT relevant for the active config set.
     * Return E_NOT_OK if NOT relevant
     * Proceed normally if relevant*/
    if(!(CanSM_ConfigSetPtr->ChnlStartIdx <= NetworkHandle) && (NetworkHandle < (CanSM_ConfigSetPtr->ChnlStartIdx + CanSM_ConfigSetPtr->NumChannels)))
    {
       return(E_NOT_OK);
    }
    #endif


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Store the value of current network mode*/
    CurrNwMode_Temp = CanSM_currComM_Mode_a[NetworkHandle];

    /*Store the value of current BOR state of the network*/
    CurrBORMode_Temp = CanSM_currBOR_State_a[NetworkHandle];

    /*Make local copy of network init status*/
    NwInitStatus_Temp = CanSM_stInit_a[NetworkHandle];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



    /* Report DET : Development Error for Invalid  Network Handle */
    CANSM_REPORT_ERROR_NOK(((uint8)NetworkHandle >= (uint8)CANSM_NUM_CAN_NETWORKS),
                                                 (uint8)CANSM_REQUESTCOMMODE_SID,
                                                 (uint8)CANSM_E_INVALID_NETWORK_HANDLE)


    /* Report DET : Development Error Handling for CANSM is Uninitialized */
    CANSM_REPORT_ERROR_NOK((CANSM_INIT != CanSM_InitStatus_b), (uint8)CANSM_REQUESTCOMMODE_SID,
                                                     (uint8)CANSM_E_UNINIT)

    /* Report DET if current network mode is COMM_NO_COMMUNICATION and requested is COMM_SILENT_COMMUNICATION, CANSM402 */
    CANSM_REPORT_ERROR_NOK((((ComM_ModeType)CurrNwMode_Temp==COMM_NO_COMMUNICATION) &&
                             (ComM_Mode==COMM_SILENT_COMMUNICATION)),
                            ((uint8)CANSM_REQUESTCOMMODE_SID),
                            (CANSM_E_INVALID_COMM_REQUEST))

    /*Report DET if network mode is requested during bus off recovery*/
    CANSM_REPORT_ERROR_NOK(((CurrBORMode_Temp==CANSM_S_BUS_OFF_RECOVERY_L1) ||
                            (CurrBORMode_Temp==CANSM_S_BUS_OFF_RECOVERY_L2) ||
                            (CurrBORMode_Temp==CANSM_S_RESTART_CC) ||
                            (CurrBORMode_Temp==CANSM_S_RESTART_CC_WAIT)
                            ),
                            ((uint8)CANSM_REQUESTCOMMODE_SID),
                            (CANSM_E_BUSOFF_RECOVERY_ACTIVE))

    /*Return E_NOT_OK if the network is not initialised*/
    if(CANSM_INIT != NwInitStatus_Temp)
    {
        return(E_NOT_OK);
    }

   /* This complex condition was used to mitigate the problem found during testing
   when the network was in FULLCOM and busoff recovery, and a request to NOCOM was made.
   */
    if((CurrNwMode_Temp==CANSM_BSM_S_FULLCOM)&&
      (ComM_Mode == COMM_NO_COMMUNICATION )&&
      ((CurrBORMode_Temp!=CANSM_S_BUS_OFF_RECOVERY_L1) &&
      (CurrBORMode_Temp!=CANSM_S_BUS_OFF_RECOVERY_L2) &&
      (CurrBORMode_Temp!=CANSM_S_RESTART_CC) &&
      (CurrBORMode_Temp!=CANSM_S_RESTART_CC_WAIT))
     )
    {
        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

       /* No Direct Transition to NO_COM if the current mode is FULL_COM */
        CanSM_reqComM_Mode_a[NetworkHandle] = COMM_SILENT_COMMUNICATION ;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    else if((CurrNwMode_Temp==CANSM_BSM_S_NOCOM) &&
            (ComM_Mode== COMM_FULL_COMMUNICATION)
            )
    {
        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*To pass via the transitional state of prepare to FULL_COM*/
        CanSM_reqComM_Mode_a[NetworkHandle]=COMM_FULL_COMMUNICATION;
        CanSM_currComM_Mode_a[NetworkHandle]=CANSM_BSM_S_PRE_FULLCOM;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    /*Store the request only if it is not in transitional state and also not in bus-off.
     * Again here as well. */
    else if(((CurrNwMode_Temp!=CANSM_BSM_S_PRE_FULLCOM) &&
             (CurrNwMode_Temp!=CANSM_BSM_S_PRE_NOCOM))&&
             ((CurrBORMode_Temp!=CANSM_S_BUS_OFF_RECOVERY_L1) &&
             (CurrBORMode_Temp!=CANSM_S_BUS_OFF_RECOVERY_L2) &&
             (CurrBORMode_Temp!=CANSM_S_RESTART_CC) &&
             (CurrBORMode_Temp!=CANSM_S_RESTART_CC_WAIT))
            )
    {
        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /* Store the desired Request*/
        CanSM_reqComM_Mode_a[NetworkHandle] =  ComM_Mode;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    else
    {
        /*valid transition is not possible. Return E_NOT_OK*/
        stRet_Val = E_NOT_OK;

        /*Notify DET when CanSM is waiting for a mode indication i.e if it is in PRE_NOCOM, PRE_FULLCOM or Bus-off Recovery.
         * DET cannot be reported if in CANSM_BSM_S_CHANGE_BAUDRATE since the recently requested mode must be considered.*/
        CANSM_REPORT_ERROR_NOK((TRUE),
                               ((uint8)CANSM_REQUESTCOMMODE_SID),
                               (CANSM_E_WAIT_MODE_INDICATION))

    }

    return(stRet_Val);

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
/**
 ***************************************************************************************************
 * \moduledescription
 * This functon is either called by the Bus-off Callout function or the Main Function(if Mutex was BUSY)
 * This is an Internal function which inititaes and Controls Bus Off transitions in Bus-Off recovery
 * state Machine.
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_BusOffTransitions(VAR(uint8, AUTOMATIC) Indx_Network)
{
    /* To store current BOR state*/
    VAR(CanSM_BusOffRecoveryStateType, AUTOMATIC) currBORState;
    /* To store Current BswM mode */
    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;
    /* To store current communication mode */
    VAR(ComM_ModeType, AUTOMATIC) stCom_Mode;

    /*Variable to loop through the controllers of the network*/
    VAR(uint8_least, AUTOMATIC)  idx_cntrl;


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /* Get the Current BOR State only after the Mutex is accquired */
    currBORState = CanSM_currBOR_State_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /* Check if current BOR state is BUS_OFF_CHECK OR NO_BUSOFF */
    if((currBORState == CANSM_S_BUS_OFF_CHECK) || (currBORState == CANSM_S_NO_BUS_OFF))
    {
        /*Notify the BswM*/
        stBswM_Mode=CANSM_BSWM_BUS_OFF;
        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);


        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_SILENTCOM i.e COMM_SILENT_COMMUNICATION*/
        CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_SILENTCOM;

         /*Move to substate ie CANSM_S_RESTART_CC*/
        CanSM_currBOR_State_a[Indx_Network]=CANSM_S_RESTART_CC;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        /*Notify ComM about CanSM state changes*/
        stCom_Mode=COMM_SILENT_COMMUNICATION;
        ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId,&stCom_Mode);


        /*Notify DEM when bus-off occurs*/
        #if (CANSM_DEM_BUSOFF_REPORT != STD_OFF)
        if(CanSM_NetworkConf_a[Indx_Network].busoffErrID != CANSM_DEM_DISABLED)
        {
            Dem_ReportErrorStatus(CanSM_NetworkConf_a[Indx_Network].busoffErrID,DEM_EVENT_STATUS_PREFAILED);
        }
        #endif

    }
    /*For busoffs occurring during the recovery, just restart the controller*/
    else
    {
        /*Restart all the controllers for the given network*/
        for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
            ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8)) ;
                            idx_cntrl++)
        {
            CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STARTED);
        }

    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
/**
 ***************************************************************************************************
 * \moduledescription
 * This is a Call-out function from CanIf. CanIf calls this functions whenever there is a Bus-Off
 * notification.
 *
 * \param   NetworkHandleType
 * \arg     NetworkHandle - Cluster Idx
 * \param   ComM_ModeType
 * \arg     ComM_Mode - Pointer to current Communication state from Com Manger.
 * \return  Std_ReturnType
 * \retval  E_OK     - return Success
 *          E_NOT_OK - return Failure
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_ControllerBusOff(VAR(uint8, AUTOMATIC) Controller )
{

    VAR(uint8, AUTOMATIC) indx_Network;
    VAR(uint8, AUTOMATIC) stBORMode;
    VAR(boolean, AUTOMATIC) NwInitStatus_Temp;
    VAR(boolean, AUTOMATIC) BusoffISRPend_Temp;
    VAR(uint8_least, AUTOMATIC)  idx_cntrl;



    /* Report DET : Development Error for Invalid  Controller ID */
    /* Controllers are assumed to have 0 based ID*/
    CANSM_REPORT_ERROR((Controller >= CANSM_NUM_CAN_CONTROLLERS),
                                                 (uint8)CANSM_CONTROLLERBUSOFF_SID,
                                                 (uint8)CANSM_E_PARAM_CONTROLLER)

#if (CANSM_VARIANT_INFO == 2)
    /*NOTE: This check has been placed after the DET check for 'Controller' to avoid 'Fence-post' errors in CanSM_Ctrl2Channel_LUT[][]*/

    /*Get the channel to which the given 'Controller' is configured to
     * Check if that channel is NOT relevant for the active config set.
     * Return if NOT relevant
     * Proceed normally if relevant*/
    if(CanSM_Ctrl2Channel_LUT[Controller][CanSM_ActiveCfgSet] == 0xFF)
    {
       return;
    }
    #endif

    /* Get the Current Network from the Controller ID*/
#if (CANSM_VARIANT_INFO == 1)
        indx_Network = (uint8)CanSM_ControllerConf_a[Controller];
    #endif
#if (CANSM_VARIANT_INFO == 2)
        indx_Network = CanSM_Ctrl2Channel_LUT[Controller][CanSM_ActiveCfgSet];

        /*Check if the channel index is valid for the active config set
         * If not, return from this function*/
        if(indx_Network == 0xFF)
        {
            return;
        }
    #endif


    /* Report DET : Development Error Handling for CAN SM Uninitialized */
    CANSM_REPORT_ERROR(((boolean)CANSM_INIT != CanSM_InitStatus_b), (uint8)CANSM_CONTROLLERBUSOFF_SID,
                                                     (uint8)CANSM_E_UNINIT)

       /* Set Tx-Pdu Mode to OFFLINE */
    /*This will not be required to be done again in RESTART_CC or RESTART_CC_WAIT*/
    /* Loop for All the Controllers in the Network*/
   for(idx_cntrl = CanSM_NetworkConf_a[indx_Network].cntrl_startidx_u8;
       idx_cntrl <= CanSM_NetworkConf_a[indx_Network].cntrl_endidx_u8 ;idx_cntrl++)
   {

       /* Set PDU Mode to OFFLINE as per SWS */
       CanIf_SetPduMode(idx_cntrl, CANIF_SET_TX_OFFLINE);

   }

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /* Make a Local Copy of BOR Mode*/
    stBORMode = CanSM_stBORMode_a[indx_Network];

    /*Make a local copy of CanSM_stInit_a[indx_Network]*/
    NwInitStatus_Temp = CanSM_stInit_a[indx_Network];

    /*Make a local copy of CanSM_stBusOffISRPend_a[indx_Network]*/
    BusoffISRPend_Temp = CanSM_stBusOffISRPend_a[indx_Network];

    /* Critical Section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



    /*Return if the network is not initialised*/
    if(CANSM_INIT != NwInitStatus_Temp)
    {
        return;
    }


    /* Check if the BOR State Machine is Enabled*/
    if(stBORMode == (uint8)CANSM_RECOVERY_ENABLED)
    {
        if(E_OK == CanSM_GetMutex(indx_Network))
        {
            CanSM_BusOffTransitions(indx_Network);

            /* Critical section Enter*/
            SchM_Enter_CanSM_GetMutexNoNest();

            /* Release the Mutex*/
            CanSM_ReleaseMutex(indx_Network)

            /* Critical section Exit*/
            SchM_Exit_CanSM_GetMutexNoNest();

        /*End : If Mutex is available*/

        }
        else if(BusoffISRPend_Temp == FALSE)
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Set the BOR ISR Pending Request to TRUE - Deffering ISR, if Mutex is Locked*/
            CanSM_stBusOffISRPend_a[indx_Network] = TRUE;

            /* Critical Section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();
        }
        else
        {
         /*Dummy*/
        }
    /*End:Check if the BOR State Machine is Enabled*/
    }
/* MISRA RULE 82 VIOLATION: More than one return path required */
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 *  This is the Main Function which is called cyclically by the BSW schedular.
 * The main function does the following
 * 1. It updates the Network Mode State Machine by processing the ComM_Mode request.
 * 2. It updates the Bus-Off Recovery State Transitions
 * 3. It processes the pending Bus-Off ISR, if ISR event occured Mutex was BUSY.
 *
 * \param   void
 * \arg     -
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_MainFunction(void)
{
    VAR(uint8, AUTOMATIC)  stBORMode;
    VAR(uint8_least, AUTOMATIC)  idx_Network;
    VAR(uint8_least, AUTOMATIC)  idx_cntrl;
    VAR(CanSM_BusOffRecoveryStateType, AUTOMATIC) currBORState;
    VAR(ComM_ModeType, AUTOMATIC) reqComM_Mode;
    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;
    VAR(CanSM_NetworkModeStateType, AUTOMATIC) CurNwMode_Temp;
    VAR(uint8, AUTOMATIC) BOCtr_Temp;
    VAR(boolean, AUTOMATIC) CtrlModeInd_Temp;
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;
    VAR(boolean, AUTOMATIC) BusoffISRPend_Temp;

    #if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
    VAR(uint32, AUTOMATIC) ReqBaudRateVal_Temp;
    #endif
    /* FC_VariationPoint_START */
    #if (CANSM_SET_BAUDRATE_API == STD_ON)
    /*Local variable to store the BaudrateConfigId value*/
    VAR(uint16, AUTOMATIC) CanSM_BD_Value_Temp;
    #endif
    /* FC_VariationPoint_END */



    /* Loop for all the Networks */
#if (CANSM_VARIANT_INFO == 2)
    for(idx_Network =CanSM_ConfigSetPtr->ChnlStartIdx; idx_Network < ((CanSM_ConfigSetPtr->ChnlStartIdx) +(CanSM_ConfigSetPtr->NumChannels)) ; idx_Network++)
    #else
    for(idx_Network = 0; idx_Network < CANSM_NUM_CAN_NETWORKS;  idx_Network++ )
    #endif
    {
    /******************* Handle Network Mode State Machine****************************************************/

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /* Store the current ComM mode*/
        reqComM_Mode =  CanSM_reqComM_Mode_a[idx_Network];

        /* Make local copy of CanSM_currComM_Mode_a[idx_Network]*/
        CurNwMode_Temp = CanSM_currComM_Mode_a[idx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        #if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
        /* Critical section Enter*/
        SchM_Enter_CanSM_BaudModesNoNest();

        /*Make local copy of CanSM_ChangeBaudRate_Value_a[idx_Network]*/
        ReqBaudRateVal_Temp = CanSM_ChangeBaudRate_Value_a[idx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BaudModesNoNest();
        #endif
        /* FC_VariationPoint_START */
        #if (CANSM_SET_BAUDRATE_API == STD_ON)
        /* Critical section Enter*/
        SchM_Enter_CanSM_BaudModesNoNest();

        /*Make local copy of CanSM_BaudRateConfigID_Value_a[idx_Network]*/
        CanSM_BD_Value_Temp = CanSM_BaudRateConfigID_Value_a[idx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BaudModesNoNest();
        #endif
        /* FC_VariationPoint_END */


        /* Increment the timer for the network if Running*/
        if(CanSM_TimerConfig_a[idx_Network].stTimer == CANSM_TIMER_RUNNING)
        {
            CanSM_TimerConfig_a[idx_Network].cntTick_u16++;
        }


        /* No Transition required if same ComM mode is requested - Runtime Optimization*/
        if((reqComM_Mode != (ComM_ModeType)CurNwMode_Temp))
        {
            CanSM_NetworkModeTrans(idx_Network,reqComM_Mode);

        }

        /******************* Handle BaudRateChangeRequest****************************************************/
        #if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
        if(ReqBaudRateVal_Temp != 0xFFFFFFFFu)
        {

            CanSM_ChangeBaudTrans(idx_Network);

        }
        #endif
        /* FC_VariationPoint_START */
        #if (CANSM_SET_BAUDRATE_API == STD_ON)
        if(CanSM_BD_Value_Temp != 0xFFFFu)
        {

        CanSM_ChangeBaudTrans(idx_Network);

        }
        #endif
        /* FC_VariationPoint_END */

       /******************* Handle Bus-Off Recover State Machine (BOR) State Machine****************************/

        /* Check if Recovery is Enabled */
        /*Note: Since CanSM_stBORMode_a[] may get updated after CanSM_NetworkModeTrans, the critical section is kept here*/
        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /* Make a Local Copy of BOR Mode*/
        stBORMode = CanSM_stBORMode_a[idx_Network];

        /*Make local copy of CanSM_stBusOffISRPend_a[idx_Network]*/
        BusoffISRPend_Temp = CanSM_stBusOffISRPend_a[idx_Network];

        /* Critical Section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        /* Check if BOR State Machine is enabled */
        if(stBORMode == (uint8)CANSM_RECOVERY_ENABLED)
        {
            if(E_OK == CanSM_GetMutex(idx_Network))
            {

                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /* Get the Current BOR State  only after the Mutex is acquired */
                currBORState = CanSM_currBOR_State_a[idx_Network];

                /*Make local copy of busoff counter, CanSM_BusOff_Cntr_a[idx_Network]*/
                BOCtr_Temp = CanSM_BusOff_Cntr_a[idx_Network];

                /* Critical Section Exit*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



                if((currBORState == CANSM_S_BUS_OFF_CHECK) &&
                #if (CANSM_BOR_TXCONFIRMATION != STD_OFF)
                (
                ((CanSM_NetworkConf_a[idx_Network].borTxConf != STD_OFF)  &&  (E_OK == CanSM_CheckTxRxNotification(idx_Network))) ||
                ((CanSM_NetworkConf_a[idx_Network].borTxConf == STD_OFF)  &&   (CanSM_TimerConfig_a[idx_Network].cntTick_u16 >
                                                           CanSM_NetworkConf_a[idx_Network].borTimeTxEnsured_u16))
                )
                #else
                   (CanSM_TimerConfig_a[idx_Network].cntTick_u16 >
                                            CanSM_NetworkConf_a[idx_Network].borTimeTxEnsured_u16 )
                #endif
                )
                {

                    /* Check if DEM bus-off switch is turned ON or OFF */
                    #if (CANSM_DEM_BUSOFF_REPORT != STD_OFF)
                    if(CanSM_NetworkConf_a[idx_Network].busoffErrID != CANSM_DEM_DISABLED)
                    {
                        /*Report DEM that No Bus Off Event is Present*/
                        Dem_ReportErrorStatus(CanSM_NetworkConf_a[idx_Network].busoffErrID,DEM_EVENT_STATUS_PASSED) ;
                    }
                    #endif

                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /* Update the BOR State */
                    CanSM_currBOR_State_a[idx_Network] = CANSM_S_NO_BUS_OFF;

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[idx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset Bus Counter*/
                    CanSM_BusOff_Cntr_a[idx_Network] = 0;

                    /*Reset the T_REPEAT_MAX counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[idx_Network]=0;

                    /* Critical Section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                }
                /* Check whether current BOR state is CANSM_S_BUS_OFF_RECOVERY_L1 or CANSM_S_BUS_OFF_RECOVERY_L2 */
                else if(currBORState == CANSM_S_BUS_OFF_RECOVERY_L1 ||
                        currBORState == CANSM_S_BUS_OFF_RECOVERY_L2)

                {
                    if((( BOCtr_Temp < CanSM_NetworkConf_a[idx_Network].borCntL1L2_u8)&&(CanSM_TimerConfig_a[idx_Network].cntTick_u16 >CanSM_NetworkConf_a[idx_Network].borTimeL1_u16 ))||
                        ((BOCtr_Temp >= CanSM_NetworkConf_a[idx_Network].borCntL1L2_u8)&&(CanSM_TimerConfig_a[idx_Network].cntTick_u16 >CanSM_NetworkConf_a[idx_Network].borTimeL2_u16)))

                    {

                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[idx_Network].stTimer = CANSM_TIMER_ELAPSED;


                        /* Critical section Enter*/
                        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                        /* Increment Bus Off counter */
                        CanSM_BusOff_Cntr_a[idx_Network]++;

                        /* Critical Section Exit*/
                        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                        /* Set Pdu Mode to ONLINE */
                        /* Loop for All the Controllers in the Network*/
                        for(idx_cntrl = CanSM_NetworkConf_a[idx_Network].cntrl_startidx_u8;
                            idx_cntrl <= CanSM_NetworkConf_a[idx_Network].cntrl_endidx_u8 ;idx_cntrl++)
                        {

                            /* Set PDU Mode to ONLINE as per SWS */
                            CanIf_SetPduMode(idx_cntrl, CANIF_SET_ONLINE);

                        }

                        /*Notify the BswM*/
                        stBswM_Mode=CANSM_BSWM_FULL_COMMUNICATION;
                        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[idx_Network].comM_channelId,stBswM_Mode);

                        /* Critical section Enter*/
                        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                        /*Update CanSM_BusSMMode_t_a_u8[] to     CANSM_BSM_S_FULLCOM i.e COMM_FULL_COMMUNICATION*/
                        CanSM_BusSMMode_t_a_u8[idx_Network] = (ComM_ModeType)CANSM_BSM_S_FULLCOM;

                        /*Update the BOR state*/
                        CanSM_currBOR_State_a[idx_Network] = CANSM_S_BUS_OFF_CHECK;

                        /* Critical Section Exit*/
                        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                        /*Notify to ComM about CanSM state Transition*/
                        reqComM_Mode = COMM_FULL_COMMUNICATION;
                        ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[idx_Network].comM_channelId,&reqComM_Mode);

                        /* Start Delay Timer for Bus-Off Check(Tx-Ensured)*/
                        CanSM_StartTimer(idx_Network);
                    }

                }
                /* Check whether current BOR state is CANSM_S_RESTART_CC_WAIT */
                else if(currBORState==CANSM_S_RESTART_CC_WAIT)
                {
                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Make a local copy of CanSM_Ctrl_ModeInd_a[idx_Network]*/
                    CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[idx_Network];

                    /* Critical Section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                    /* Check whether controller mode indication was received */
                    if(CtrlModeInd_Temp==TRUE)
                    {

                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[idx_Network].stTimer = CANSM_TIMER_ELAPSED;


                        /* Critical section Enter*/
                        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                        /*Set the controller mode indication flag for the network to FALSE*/
                        CanSM_Ctrl_ModeInd_a[idx_Network]=FALSE;

                        if(BOCtr_Temp < CanSM_NetworkConf_a[idx_Network].borCntL1L2_u8)
                        {
                            /*Change the current BOR state to CANSM_S_BUS_OFF_RECOVERY_L1*/
                            CanSM_currBOR_State_a[idx_Network] = CANSM_S_BUS_OFF_RECOVERY_L1;
                        }
                        else
                        {
                            /*Change the current BOR state to CANSM_S_BUS_OFF_RECOVERY_L2*/
                            CanSM_currBOR_State_a[idx_Network] = CANSM_S_BUS_OFF_RECOVERY_L2;
                        }

                        /* Critical Section Exit*/
                        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                        /* Start Timer for the Network [for BORTimeL1 / BORTimeL2]*/
                         CanSM_StartTimer(idx_Network);

                    }

                    /*Check if timeout has occured....*/
                    else
                    {
                        /* Critical section Enter*/
                        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                        if(CanSM_TimerConfig_a[idx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                           {
                               /*Set the Timer to Elapsed Mode */
                               CanSM_TimerConfig_a[idx_Network].stTimer = CANSM_TIMER_ELAPSED;


                               /*Move to previous substate ie CANSM_S_RESTART_CC*/
                               CanSM_currBOR_State_a[idx_Network]=CANSM_S_RESTART_CC;

                           }

                        /* Critical Section Exit*/
                        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                    }

                }
                /* Check whether current BOR state is CANSM_S_RESTART_CC */
                else if(currBORState == CANSM_S_RESTART_CC)
                {

                    st_Ctrl_Status_b=TRUE;
                    /* Restart All the Controllers in the Network after bus-off*/
                    for(idx_cntrl = CanSM_NetworkConf_a[idx_Network].cntrl_startidx_u8;
                    ((idx_cntrl <= CanSM_NetworkConf_a[idx_Network].cntrl_endidx_u8)) ;
                    idx_cntrl++)
                    {
                        if(E_NOT_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STARTED))
                        {
                            /*If E_NOT_OK was returned
                                    *- set st_Ctrl_Status_b to FALSE
                                    *- Increment the T_REPEAT_MAX counter
                                    *- and break*/
                            st_Ctrl_Status_b=FALSE;

                            /* Critical section Enter*/
                            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                            CanSM_Num_Unsuccessful_ModeReq_a[idx_Network]++;

                            /* Critical Section Exit*/
                            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                            break;

                        }


                    }

                    /*If E_OK is returned...*/
                    if(st_Ctrl_Status_b==TRUE)
                    {
                        /* Critical section Enter*/
                        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                        /*Make a local copy of CanSM_Ctrl_ModeInd_a[idx_Network]*/
                        CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[idx_Network];

                        /* Critical Section Exit*/
                        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                           /*Check if in the meantime, controller mode indication was received and update the substate if so*/
                           if(CtrlModeInd_Temp == TRUE)
                           {

                               /* Critical section Enter*/
                               SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                               /*Set the controller mode indication flag for the network to FALSE*/
                               CanSM_Ctrl_ModeInd_a[idx_Network]=FALSE;

                               if(BOCtr_Temp < CanSM_NetworkConf_a[idx_Network].borCntL1L2_u8)
                               {
                                   /*Change the current BOR state to CANSM_S_BUS_OFF_RECOVERY_L1*/
                                   CanSM_currBOR_State_a[idx_Network] = CANSM_S_BUS_OFF_RECOVERY_L1;
                               }
                               else
                               {
                                   /*Change the current BOR state to CANSM_S_BUS_OFF_RECOVERY_L2*/
                                   CanSM_currBOR_State_a[idx_Network] = CANSM_S_BUS_OFF_RECOVERY_L2;
                               }

                               /* Critical Section Exit*/
                               SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                               /* Start Timer for the Network */
                               CanSM_StartTimer(idx_Network);

                           }

                           else
                           {
                               /* Critical section Enter*/
                               SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                               /*This state is common whether mode indication is required or not*/
                               CanSM_currBOR_State_a[idx_Network]= CANSM_S_RESTART_CC_WAIT;

                               /* Critical Section Exit*/
                               SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                               /* Start Timer for the Network */
                               CanSM_StartTimer(idx_Network);

                           }

                    }

                    /*If E_NOT_OK was returned...*/
                    /*Check if T_REPEAT_MAX counter has exceeded the limit and proceed accordingly*/
                    else
                    {
                        /* Critical section Enter*/
                        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                        /*Make local copy of CanSM_Num_Unsuccessful_ModeReq_a[idx_Network]*/
                        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[idx_Network];

                        /* Critical Section Exit*/
                        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
                        {

                            /* Critical section Enter*/
                            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                            /*Change Current mode to PRE_NOCOMM*/
                            CanSM_currComM_Mode_a[idx_Network]=CANSM_BSM_S_PRE_NOCOM;

                            /*Request for NO_COMM*/
                            CanSM_reqComM_Mode_a[idx_Network]=COMM_NO_COMMUNICATION;

                            /*Reset T_REPEAT_MAX counter*/
                            CanSM_Num_Unsuccessful_ModeReq_a[idx_Network]=0;

                            /*If PN is supported*/
                            if((CanSM_Network_PN_Supported_a[idx_Network] == TRUE))
                            {
                                #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
                                /*Keep the next possible PN substate in Prepare to NOCOM ready*/
                                CanSM_PN_PreNoCom_Substates_a[idx_Network]=CANSM_PN_S_CLEAR_WUF;
                                #endif
                            }
                            /*When PN is not supported */
                            else
                            {
                                /*Keep the next possible substate in Prepare to NOCOM ready*/
                                CanSM_NoPN_PreNoCom_Substates_a[idx_Network]=CANSM_NO_PN_S_CC_STOPPED;
                            }

                            /*No more sub-states in BOR*/
                            CanSM_currBOR_State_a[idx_Network]= CANSM_BOR_IDLE;

                            /* Critical Section Exit*/
                            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                            /*Notify BswM with CANSM_BSWM_NO_COMMUNICATION*/
                            stBswM_Mode=CANSM_BSWM_NO_COMMUNICATION;
                            BswM_CanSM_CurrentState(CanSM_NetworkConf_a[idx_Network].comM_channelId,stBswM_Mode);


                            /*Report to DET that T_REPEAT_MAX counter has exceeded CANSM_MODEREQ_MAX*/
                            CANSM_REPORT_ERROR((TRUE),
                                               ((uint8)CANSM_MAINFUNCTION_SID),
                                               (CANSM_E_MODE_REQUEST_TIMEOUT))


                        }
                        else
                        {
                            /*else remain in CANSM_S_RESTART_CC state */

                        }

                    }

                }

                else
                {
                    /* Dummy */
                }

                /* Critical section Enter*/
                SchM_Enter_CanSM_GetMutexNoNest();

                /* Release the Mutex*/
                CanSM_ReleaseMutex(idx_Network)

                /* Critical section Exit*/
                SchM_Exit_CanSM_GetMutexNoNest();

            /*end condition : CanSM_GetMutex */
            }

            /************Check if there is any Pending Bus-Off to be Serviced*******************/
            if(BusoffISRPend_Temp != FALSE)
            {
                /* Function Call for Pending Bus Off */
                CanSM_BusOffTransitions(idx_Network);

                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /* Enable Next Pending ISR*/
                CanSM_stBusOffISRPend_a[idx_Network] = FALSE;

                /* Critical section Exit*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            }

        /*end condition : CANSM_RECOVERY_ENABLED */
        }

        else
        {
            /*dummy*/
        }


    /* end condition : Loop for all the Networks */
    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
/**
 ***************************************************************************************************
 * \moduledescription
 * This service returns the version information of this module.
 *
 *
 * \param   Std_VersionInfoType         *VersionInfo
 * \arg     VersionInfo                 Version Info Pointer
 * \return  None
 *
 ***************************************************************************************************
 */
#if (CANSM_VERSION_INFO_API == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_GetVersionInfo( P2VAR(Std_VersionInfoType, AUTOMATIC, CANSM_APPL_CODE) VersionInfo )
{
    /*Report to DET if NULL pointer is passed, CANSM374*/
    CANSM_REPORT_ERROR((VersionInfo==NULL_PTR),
                       (uint8)CANSM_GETVERSIONINFO_SID,
                       (uint8)CANSM_E_PARAM_POINTER)

    VersionInfo->vendorID = CANSM_VENDOR_ID;
    VersionInfo->moduleID = CANSM_MODULE_ID;
    VersionInfo->sw_major_version = CANSM_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version = CANSM_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version = CANSM_SW_PATCH_VERSION;
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif

/**
 ***************************************************************************************************
 * \moduledescription
 *  This API returns the current Network Communication State
 *
 * \param   NetworkHandleType
 * \arg     NetworkIndex - Network index of the networks in CanSM
 * \param   ComM_ModeType*
 * \arg     ComM_ModePtr - Pointer to current Communication state from Com Manger.
 * \return  Std_ReturnType
 * \retval  E_OK     - return Sucess
 *          E_NOT_OK - return Failure
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetCurrentComMode( VAR(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                                            P2VAR(ComM_ModeType, AUTOMATIC, CANSM_APPL_DATA) ComM_ModePtr )
{
    VAR(Std_ReturnType, AUTOMATIC) retVal;

    VAR(boolean, AUTOMATIC) NwInitStatus_Temp;

    /*Initialise retVal*/
    retVal = E_NOT_OK;

#if (CANSM_VARIANT_INFO == 2)

    /*Check if the given 'Indx_Network' is NOT relevant for the active config set.
     * Return E_NOT_OK if NOT relevant
     * Proceed normally if relevant*/
    if(!(CanSM_ConfigSetPtr->ChnlStartIdx <= NetworkHandle) && (NetworkHandle < (CanSM_ConfigSetPtr->ChnlStartIdx + CanSM_ConfigSetPtr->NumChannels)))
    {
       return(E_NOT_OK);
    }
    #endif

    /* Report DET : Development Error for Invalid  Network Handle and returns E_NOT_OK */
    CANSM_REPORT_ERROR_NOK(((uint8)NetworkHandle >= (uint8)CANSM_NUM_CAN_NETWORKS),
                                                 (uint8)CANSM_GETCURRENTCOMMODE_SID,
                                                 (uint8)CANSM_E_INVALID_NETWORK_HANDLE)


    /* Report DET : Development Error Handling for CANSM is Uninitialized and returns E_NOT_OK*/
    CANSM_REPORT_ERROR_NOK((CANSM_INIT != CanSM_InitStatus_b),
                            (uint8)CANSM_GETCURRENTCOMMODE_SID,
                            (uint8)CANSM_E_UNINIT)

    /* Report DET : Development Error Handling for CANSM un-initialized Pointer access and returns E_NOT_OK*/
    CANSM_REPORT_ERROR_NOK((ComM_ModePtr == NULL_PTR),
                                                 (uint8)CANSM_GETCURRENTCOMMODE_SID,
                                                 (uint8)CANSM_E_PARAM_POINTER)


    /*Enter Critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy of CanSM_stInit_a[NetworkHandle]*/
    NwInitStatus_Temp =  CanSM_stInit_a[NetworkHandle];

    /*Exit Critical section */
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /*Return if the network is not initialised*/
    if(CANSM_INIT != NwInitStatus_Temp)
    {
         return(retVal);
    }

    else
    {
         /*Enter Critical section*/
         SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

         /*Update the current Network Mode status onto ComM_ModePtr*/
         *ComM_ModePtr = CanSM_BusSMMode_t_a_u8[NetworkHandle];
         /*And return E_OK*/
         retVal = E_OK;

         /*Exit Critical section */
         SchM_Exit_CanSM_BOR_Nw_ModesNoNest();
    }

    return(retVal);
/* MISRA RULE 82 VIOLATION: More than one return path required */
}

#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/* FC_VariationPoint_START */
/**
 ***************************************************************************************************
 * \moduledescription
 *  This is not an Autosar Function. This function is Vendor specific
 *
 * \param   uint8
 * \arg     Controller - Controller Idx
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_ControllerErrorPassive(VAR(uint8, AUTOMATIC) Controller)
{
    /*Dummy*/
    (void)Controller;
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
/* FC_VariationPoint_END */




/**
 ***************************************************************************************************
 * \moduledescription
 *  This callback shall notify the CanSM module about a CAN transceiver mode change.
 *
 * \param   uint8
 * \arg     TransceiverId, TransceiverMode
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_TransceiverModeIndication(
                                                VAR(uint8, AUTOMATIC) TransceiverId,
                                                VAR(CanTrcv_TrcvModeType,AUTOMATIC) TransceiverMode
                                                )
{

    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC)  idx_Network;

    /*Counter variable*/
    VAR(boolean, AUTOMATIC)  CanSM_st_TrcvConfigd;

    /*Temporary pointer to CanSM_NetworkConf_a[]*/
    P2CONST(CanSM_NetworkConf_t, AUTOMATIC, CANSM_APPL_DATA) NetworkConf_ps;

    VAR(CanSM_NetworkModeStateType, AUTOMATIC) CurNwMode_Temp;

    /*Initialise the pointer*/
    NetworkConf_ps = CanSM_NetworkConf_a;

    /*Initialise the flag used to keep track if there is TransceiverId is valid one*/
    CanSM_st_TrcvConfigd = FALSE;

	(void)TransceiverMode;

    /*Search the network to which the transceiver belongs to, and update the CanSM_Trcv_ModeInd_a[]*/

    /* Loop through the Networks */
#if (CANSM_VARIANT_INFO == 2)
    /*Loop through only those networks which are relevant for the active config set*/
    for(idx_Network =CanSM_ConfigSetPtr->ChnlStartIdx; idx_Network < ((CanSM_ConfigSetPtr->ChnlStartIdx) +(CanSM_ConfigSetPtr->NumChannels)) ; idx_Network++)
    #else
    for(idx_Network = 0; idx_Network < CANSM_NUM_CAN_NETWORKS;  idx_Network++ )
    #endif


    {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make local copy of CanSM_currComM_Mode_a[idx_Network]*/
        CurNwMode_Temp = CanSM_currComM_Mode_a[idx_Network];

        /*Exit Critical section */
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        /*If the 'TransceiverId' matches the transceiver's id of a network...*/
        if(NetworkConf_ps->trcv_hndle_u8==TransceiverId)
        {

            /*Notify DET if CanSM is not initialized.
             * Cannot be checked for CanSM_stInit_a[] since in case of PRE_NOCOM, the network is
             * still considered to be uninitialised but mode indications are required to proceed*/
            CANSM_REPORT_ERROR((CANSM_BSM_S_NOT_INITIALIZED == CurNwMode_Temp),
                               ((uint8)CANSM_TRCVMODEINDICATION_SID),
                               ((uint8)CANSM_E_UNINIT)
                               )


            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Set CanSM_Trcv_ModeInd_a[] of the network to TRUE */
            CanSM_Trcv_ModeInd_a[idx_Network]=TRUE;

            /*Exit Critical section */
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            CanSM_st_TrcvConfigd = TRUE;
            break;
        }

        else
        {
            /*check with the next network*/
            NetworkConf_ps++;
        }

    }

    /*If the TransceiverId was not configured for any of the networks, then report to DET*/
    if(CanSM_st_TrcvConfigd == FALSE)
    {
        /* Notify DET for Invalid Transceiver ID.
         * Condition is TRUE, since the validity for the TransceiverId is checked in the preceding 'for' loop */

        CANSM_REPORT_ERROR((TRUE),
                           (uint8)CANSM_TRCVMODEINDICATION_SID,
                           (uint8)CANSM_E_PARAM_TRANSCEIVER
                           )

    }
    /*else do nothing*/


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 *  This static function is use whenever NO_COMM is requested.
 *  This prepares the network to NO_COMM.
 *
 * \param   uint8
 * \arg     Network Index
 * \return  void
 * \retval  -
 * \changed CanSM_NoPN_PreNoCom_Substates_a[], CanSM_Ctrl_ModeInd_a[]
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NoPN_Prep2NoCom(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(ComM_ModeType, AUTOMATIC) stComM_Mode;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    VAR(CanSM_NoPN_PreNoCom_Substates, AUTOMATIC) NoPnSS_Temp;

    VAR(boolean, AUTOMATIC) CtrlModeInd_Temp;
    VAR(boolean, AUTOMATIC) TrcvModeInd_Temp;


    /*Index variable*/
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    /*Enter Critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
    UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

    /*Make a local copy of CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]*/
    NoPnSS_Temp = CanSM_NoPN_PreNoCom_Substates_a[Indx_Network];

    /*Exit Critical section */
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /*If T_REPEAT_MAX counter has not exceeded...*/
    if(UnsuccessfulCtr_Temp < CANSM_MODEREQ_MAX)
    {

        switch(NoPnSS_Temp)
        {
            case CANSM_NO_PN_S_CC_STOPPED_WAIT:
            {

                /*Enter Critical section*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Make a local copy of CanSM_Ctrl_ModeInd_a[Indx_Network]*/
                CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

                /*Exit Critical section */
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                /*Check if a controller indication was received...*/
                if(CtrlModeInd_Temp==TRUE)
                {

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;


                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset the controller mode indication flag for the network*/
                    CanSM_Ctrl_ModeInd_a[Indx_Network]=FALSE;

                    /*move to next state*/
                    CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_SLEEP;

                    /*Reset the T_REPEAT_MAX counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical section */
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                    /*Requesting for the next state*/
                    CanSM_NoPN_PreNoCom_Continuous(Indx_Network);

                }

                /*Check if timeout has occurred and proceed accordingly.*/
                else
                {
                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate ie S_CC_STOPPED*/
                        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

                    }

                    /*Exit Critical section */
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }

            }
            break;



            case CANSM_NO_PN_S_CC_SLEEP_WAIT:
            {


                /*Enter Critical section*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Make a local copy of CanSM_Ctrl_ModeInd_a[Indx_Network]*/
                CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

                /*Exit Critical section */
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                /*Check if a controller indication was received...*/
                if(CtrlModeInd_Temp==TRUE)
                {

                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset the controller mode indication flag for the network*/
                    CanSM_Ctrl_ModeInd_a[Indx_Network]=FALSE;

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*move to next state*/
                    CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_TRCV_NORMAL;

                    /*Reset the T_REPEAT_MAX counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical section */
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                    /*Requesting for next state*/
                    CanSM_NoPN_PreNoCom_Continuous(Indx_Network);


                }

                /*check if timeout has occurred and proceed accordingly.*/
                else
                {
                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate ie S_CC_SLEEP*/
                        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_SLEEP;


                    }

                    /*Exit Critical section */
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                }

            }
            break;



            case CANSM_NO_PN_S_TRCV_NORMAL_WAIT:
            {

                /*Enter Critical section*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Make a local copy of CanSM_Trcv_ModeInd_a[Indx_Network]*/
                TrcvModeInd_Temp = CanSM_Trcv_ModeInd_a[Indx_Network];

                /*Exit Critical section */
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                /*Check if a transceiver indication was received...*/
                if(TrcvModeInd_Temp==TRUE)
                {

                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset the transceiver mode indication flag to FALSE only if transceivers are configured ie
                     * CanSM_Network_TrcvConfigd_a[indx_network] == TRUE*/
                    if(CanSM_Network_TrcvConfigd_a[Indx_Network] == TRUE)
                    {
                        CanSM_Trcv_ModeInd_a[Indx_Network]=FALSE;
                    }


                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*move to next state*/
                    CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_TRCV_STANDBY;

                    /*Reset the T_REPEAT_MAX counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical section */
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                    /*Requesting for next state*/
                    CanSM_NoPN_PreNoCom_Continuous(Indx_Network);


                }

                /*check if timeout has occurred and proceed accordingly.*/
                else
                {

                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate ie S_TRCV_NORMAL*/
                        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_TRCV_NORMAL;


                    }

                    /*Exit Critical section */
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }

            }
            break;




            case CANSM_NO_PN_S_TRCV_STANDBY_WAIT:
            {

                /*Enter Critical section*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Make a local copy of CanSM_Trcv_ModeInd_a[Indx_Network]*/
                TrcvModeInd_Temp = CanSM_Trcv_ModeInd_a[Indx_Network];

                /*Exit Critical section */
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                /*Check if a transceiver indication was received...*/
                if(TrcvModeInd_Temp==TRUE)
                {

                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset the transceiver mode indication flag to FALSE only if transceivers are configured ie
                     * CanSM_Network_TrcvConfigd_a[indx_network] == TRUE*/
                    if(CanSM_Network_TrcvConfigd_a[Indx_Network] == TRUE)
                    {
                        CanSM_Trcv_ModeInd_a[Indx_Network]=FALSE;
                    }


                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset the E_NOT_OK counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

                     /*all Prepare to CANSM_BSM_S_NOCOM substates completed*/
                    CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_NOCOM;

                    /*No more transitions in PRE_NOCOM*/
                    CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_DEFAULT;

                    /*Since the next main state possible is FULL_COM, so the sub-state is CANSM_PRE_FULLCOM_S_TRCV_NORMAL*/
                    CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_TRCV_NORMAL;

                     /*The network is now initialized*/
                    CanSM_stInit_a[Indx_Network]=TRUE;

                    /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
                    CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_NOCOM;

                    /* Critical section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();




                    /* Loop for All the Controllers in the Network and RX PDU Mode to OFFLINE*/
                    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
                       ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
                        idx_cntrl++)
                    {
                        /* set PDU to OFFLINE Mode */
                        CanIf_SetPduMode(idx_cntrl,CANIF_SET_OFFLINE);

                    }

                    /*Give Indication to ComM*/
                    stComM_Mode=COMM_NO_COMMUNICATION;
                    ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stComM_Mode);



                }

                /*check if timeout has occurred and proceed accordingly.*/
                else
                {
                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate ie S_TRCV_STANDBY*/
                        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_TRCV_STANDBY;

                    }

                    /* Critical section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }

            }
            break;



            case CANSM_NO_PN_S_CC_STOPPED:
            {

                CanSM_NoPN_PreNoCom_Continuous(Indx_Network);

            }
            break;




            case CANSM_NO_PN_S_CC_SLEEP:
            {

/*                if(CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]>=CANSM_MODEREQ_MAX)
                {
                    start over again
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;
                    CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

                }
                else
                {
                    Requesting for the next state
                    CanSM_NoPN_PreNoCom_Continuous(Indx_Network);
                }*/

                /*Fall through*/

            }




            case CANSM_NO_PN_S_TRCV_NORMAL:
            {

/*                if(CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]>=CANSM_MODEREQ_MAX)
                {
                    start over again
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;
                    CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

                }
                else
                {
                    Requesting for next state
                    CanSM_NoPN_PreNoCom_Continuous(Indx_Network);
                }*/

                /*Fall through*/

            }




            case CANSM_NO_PN_S_TRCV_STANDBY:
            {

                /*Enter Critical section*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
                UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

                /* Critical section Exit*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
                {
                    /*Enter Critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*start over again*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;
                    CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

                    /* Critical section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }
                else
                {
                    /*Requesting for next state */
                    CanSM_NoPN_PreNoCom_Continuous(Indx_Network);
                }

            }
            break;


            default:

                /*do nothing*/

            break;

        }/*switch ends*/

    }
    else
    {

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Start prepare to NOCOM again*/
        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

        /*Reset the T_REPEAT_MAX counter*/
        CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        /*Report to DET that T_REPEAT_MAX counter has exceeded CANSM_MODEREQ_MAX*/
        CANSM_REPORT_ERROR((TRUE),
                           ((uint8)CANSM_MAINFUNCTION_SID),
                           (CANSM_E_MODE_REQUEST_TIMEOUT))

    }/*else(near switch) ends*/


}/*CanSM_NoPN_Prep2NoCom() ends*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *  This static function is used to set the controllers in the network to STOPPED mode.
 *  This is called in CanSM_Init() and also in CanSM_MainFunction().
 *
 * \param   uint8
 * \arg     Network Index
 * \return  void
 * \retval  -
 * \changed CanSM_Num_Unsuccessful_ModeReq_a[], CanSM_NoPN_PreNoCom_Substates_a[], CanSM_SS_Trans_Allowed_a[]
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NoPN_StopCtrls(VAR(uint8, AUTOMATIC) Indx_Network)
{

	VAR(uint8_least, AUTOMATIC) idx_cntrl;
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;


    st_Ctrl_Status_b=TRUE;

    /* Loop for All the Controllers in the Network and Set them to STOPPED Mode*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
       ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
        idx_cntrl++)
    {

        /*If E_NOT_OK is returned for any of the controller, increment the T_REPEAT_MAX counter and break*/
           if(E_NOT_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STOPPED))
        {

              st_Ctrl_Status_b=FALSE;

            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

              CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


              break;

        }

    }

    /*If all controllers have returned E_OK*/
    if(st_Ctrl_Status_b==TRUE)
    {

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if in the meantime, controller mode indication was received and update the substate if so*/
        if(CanSM_Ctrl_ModeInd_a[Indx_Network] == TRUE)
        {
            /*Reset the controller mode indication flag to FALSE*/
            CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;

            /*Make direct transition to CANSM_NO_PN_S_CC_SLEEP*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]= CANSM_NO_PN_S_CC_SLEEP;

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

        }

        /*If no mode indication was received...*/
        else
        {

            /*This state is common whether mode indication is required or not*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]= CANSM_NO_PN_S_CC_STOPPED_WAIT;

            /*Start the Wait state Timer for CANSM_NO_PN_S_CC_STOPPED_WAIT substate */
            CanSM_StartTimer(Indx_Network);

        }
        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    else
    {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        if(UnsuccessfulCtr_Temp >=CANSM_MODEREQ_MAX)
        {

            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of NO PN PRE_NOCOM ready*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)

        }
        else
        {
            /*else remain in CANSM_NO_PN_S_CC_STOPPED state */
        }

    }

}/* CanSM_NoPN_StopCtrls() ends*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *  This static function is used to transit the network in PRE_NOCOM, from S_CC_STOPPED_WAIT to S_CC_SLEEP_WAIT.
 *  But if the request to SLEEP returns E_NOT_OK, then no sub-state change is made.
 *   *
 * \param   uint8
 * \arg     Network Index
 * \return  void
 * \retval  -
 * \changed CanSM_Num_Unsuccessful_ModeReq_a[], CanSM_NoPN_PreNoCom_Substates_a[], CanSM_SS_Trans_Allowed_a[]
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NoPN_Sleep2SleepWait(VAR(uint8, AUTOMATIC) Indx_Network)
{
	VAR(uint8_least, AUTOMATIC) idx_cntrl;
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    st_Ctrl_Status_b=TRUE;


    /* Loop for All the Controllers in the Network and Set them to SLEEP Mode*/

       for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
          ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
       idx_cntrl++)
       {
         /*If any controller returns E_NOT_OK, then increment T_REPEAT_MAX counter and break*/
           if(!(E_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_SLEEP)))
        {

               st_Ctrl_Status_b=FALSE;

               CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

               break;

        }

    }

       /*If all controllers have returned E_OK...*/
       if(st_Ctrl_Status_b==TRUE)
    {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if in the meantime, controller mode indication was received and update the substate if so*/
        if(CanSM_Ctrl_ModeInd_a[Indx_Network] == TRUE)
        {
            /*Reset the controller mode indication flag to FALSE*/
            CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;

            /*Make direct transition to CANSM_NO_PN_S_TRCV_NORMAL*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]= CANSM_NO_PN_S_TRCV_NORMAL;

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

        }

        /*If no mode indication was received...*/
        else
        {
            /*This state is common whether mode indication is required or not
             * over-writing the previous sub-state*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]= CANSM_NO_PN_S_CC_SLEEP_WAIT;

            /*Start the Wait state Timer*/
            CanSM_StartTimer(Indx_Network);

        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

       /*Stay in the same sub-state*/
       else
       {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        if(UnsuccessfulCtr_Temp >=CANSM_MODEREQ_MAX)
        {
            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of NO PN PRE_NOCOM ready*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)

        }
        else
        {
            /*remain in CANSM_NO_PN_S_CC_SLEEP*/
        }

       }

}/*CanSM_NoPN_Sleep2SleepWait() ends*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *  This static function is used to transit the network in PRE_NOCOM, from S_CC_SLEEP_WAIT to S_TRCV_NORMAL_WAIT.
 *  But if the request to NORMAL returns E_NOT_OK, then no sub-state change is made.
 *   *
 * \param   uint8
 * \arg     Network Index
 * \return  void
 * \retval  -
 * \changed CanSM_Num_Unsuccessful_ModeReq_a[], CanSM_NoPN_PreNoCom_Substates_a[], CanSM_SS_Trans_Allowed_a[]
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NoPN_Normal2NormalWait(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /* Set the transceiver of the network to NORMAL Mode*/
       if(E_OK == CanIf_SetTrcvMode(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8,CANTRCV_TRCVMODE_NORMAL))
    {

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

           /*Check if in the meantime, transceiver mode indication was received and update the substate if so*/
           if(CanSM_Trcv_ModeInd_a[Indx_Network] == TRUE)
           {

            /*Reset the transceiver mode indication flag to FALSE only if transceiver is configured for the network ie
             * CanSM_Network_TrcvConfigd_a[indx_network] == TRUE*/
            if(CanSM_Network_TrcvConfigd_a[Indx_Network] == TRUE)
            {
                CanSM_Trcv_ModeInd_a[Indx_Network]=FALSE;
            }

               /*Make direct transition to CANSM_NO_PN_S_TRCV_STANDBY*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]= CANSM_NO_PN_S_TRCV_STANDBY;

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

           }

           else
           {
               /*Over write the existing sub state*/
               CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]= CANSM_NO_PN_S_TRCV_NORMAL_WAIT;

               /*Start the Wait state Timer*/
               CanSM_StartTimer(Indx_Network);
           }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    /*If it returns E_NOT_OK, stay in the same sub-state. Increment error count of the network*/
    else
    {

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        if(UnsuccessfulCtr_Temp >=CANSM_MODEREQ_MAX)
        {
            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the nest substate of NO PN PRE_NOCOM substate*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)

        }
        else
        {
            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Increment the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*remain in CANSM_NO_PN_S_TRCV_NORMAL*/
        }


    }

}/*CanSM_NoPN_Normal2NormalWait() ends*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *  This static function is used to transit the network in PRE_NOCOM, from S_TRCV_NORMAL_WAIT to S_TRCV_STANDBY_WAIT.
 *  But if the request to STANDBY returns E_NOT_OK, then no sub-state change is made.
 *   *
 * \param   uint8
 * \arg     Network Index
 * \return  void
 * \retval  -
 * \changed CanSM_Num_Unsuccessful_ModeReq_a[], CanSM_NoPN_PreNoCom_Substates_a[], CanSM_SS_Trans_Allowed_a[]
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NoPN_Standby2StandbyWait(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(ComM_ModeType, AUTOMATIC)  stComM_Mode;

    VAR(uint8_least, AUTOMATIC)  idx_cntrl;

    VAR(boolean, AUTOMATIC) TrcvModeInd_Temp;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /* Set the transceiver of the network to STANDBY Mode*/

    if(E_OK == CanIf_SetTrcvMode(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8,CANTRCV_TRCVMODE_STANDBY))
    {

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /* Make a local copy of CanSM_Trcv_ModeInd_a[Indx_Network]*/
        TrcvModeInd_Temp = CanSM_Trcv_ModeInd_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        /*Check if in the meantime, transceiver mode indication was received.
            * If so, then all the substates of PRE_NOCOM are now completed*/
           if(TrcvModeInd_Temp == TRUE)
           {

            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

               /*Reset the transceiver mode indication flag to FALSE only if transceiver is configured for the network ie
             * CanSM_Network_TrcvConfigd_a[indx_network] == TRUE*/
            if(CanSM_Network_TrcvConfigd_a[Indx_Network] == TRUE)
            {
                CanSM_Trcv_ModeInd_a[Indx_Network]=FALSE;
            }

            /*Set the Timer to Elapsed Mode */
            CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

            /*Reset the E_NOT_OK counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

             /*all Prepare to NOCOM substates completed*/
            CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_NOCOM;

            /*No more transitions in PRE_NOCOM*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_DEFAULT;

            /*Since the next main state possible is FULL_COM, so the sub-state is CANSM_PRE_FULLCOM_S_TRCV_NORMAL*/
            CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_TRCV_NORMAL;

             /*The network is now initialized*/
            CanSM_stInit_a[Indx_Network]=TRUE;

            /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
            CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_NOCOM;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /* Loop for All the Controllers in the Network and RX PDU Mode to OFFLINE*/
            for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
               ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
                idx_cntrl++)
            {
                /* set PDU to OFFLINE Mode - As per cansm314, missed in cansm403 sws*/
                CanIf_SetPduMode(idx_cntrl,CANIF_SET_OFFLINE);

            }


            /*Give Indication to ComM*/
            stComM_Mode=COMM_NO_COMMUNICATION;
			if(CanSM_InitStatus_b == TRUE)
			{
			ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stComM_Mode);
			}

           }

           else
           {
               /*Enter Critical section*/
               SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

               /*Over write the existing sub state*/
               CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]= CANSM_NO_PN_S_TRCV_STANDBY_WAIT;

               /*Start the Wait state Timer*/
               CanSM_StartTimer(Indx_Network);

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();
           }

    }

    /*If it returns E_NOT_OK, stay in the same sub-state. Increment error count of the network*/
    else
    {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        if(UnsuccessfulCtr_Temp >=CANSM_MODEREQ_MAX)
        {
            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of NO PN PRE_NOCOM ready*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)

        }
        else
        {
            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Increment the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*remain in CANSM_NO_PN_S_TRCV_STANDBY*/
        }



    }


}/*CanSM_NoPN_Standby2StandbyWait() ends*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *  This static function is used when T_REPEAT_MAX counter has exceeded. This sets the variables of the network
 *  for Prepare to FULLCOM -> Prepare to NOCOM transition
 *   *
 * \param   uint8
 * \arg     Indx_Network
 * \return  void
 * \retval  -
 * \changed -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PreFullCom2PreNoCom(VAR(uint8, AUTOMATIC) Indx_Network)
{

    /*Temporary variable to hold the status for BswM()*/
    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;

    /*Enter Critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Request for NO_COMM*/
    CanSM_reqComM_Mode_a[Indx_Network]=COMM_NO_COMMUNICATION;

    /*Change Current mode to CANSM_BSM_S_PRE_NOCOM */
    CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_PRE_NOCOM;

    /*Reset T_REPEAT_MAX counter*/
    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

    /*First sub-state of PRE_NO_COM*/
    /*If PN is supported*/
    if((CanSM_Network_PN_Supported_a[Indx_Network] == TRUE))
    {
        #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
        /*Keep the next possible PN substate in Prepare to NOCOM ready*/
        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;
        #endif
    }
    /*When PN is not supported */
    else
    {
        /*Keep the next possible substate in Prepare to NOCOM ready*/
        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;
    }

    /*No more not using FULL_COM*/
    CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_DEFAULT;

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /*Notify BswM with CANSM_BSWM_NO_COMMUNICATION*/
    stBswM_Mode=CANSM_BSWM_NO_COMMUNICATION;
    BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);

    /*Report to DET that T_REPEAT_MAX counter has exceeded CANSM_MODEREQ_MAX*/
    CANSM_REPORT_ERROR((TRUE),
                       ((uint8)CANSM_MAINFUNCTION_SID),
                       (CANSM_E_MODE_REQUEST_TIMEOUT))

}/*CanSM_PreFullCom2PreNoCom() ends*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 * This functon is an internal non-Autosar function to check if a TxConfirmation is received for any of the controllers
 * in the network.This function calls CanIf_GetTxConfirmationState(ControllerId) to check if a TxConfirmation was
 * received for the Controller.
 *
 * \param   uint8
 * \arg     Indx_Network - index of the Network Configuration structure
 * \return  Std_ReturnType
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#if (CANSM_BOR_TXCONFIRMATION != STD_OFF)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(Std_ReturnType, CANSM_CODE) CanSM_CheckTxRxNotification(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(Std_ReturnType, AUTOMATIC) retVal;

    VAR(uint8_least, AUTOMATIC)  idx_cntrl;

    /*Initialise the local variable as E_NOT_OK*/
    retVal = E_NOT_OK;

    /* Loop for All the Controllers in the Network*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
                            idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8 ;idx_cntrl++)
    {
        /*Check if a TxConfirmation was received for the Controller*/
        if(CANIF_TX_RX_NOTIFICATION == CanIf_GetTxConfirmationState(idx_cntrl))
        {
            /*Update the return value as E_OK*/
            retVal = E_OK;

            break;
        }
    }

    return(retVal);

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/**
 ***************************************************************************************************
 * \moduledescription
 * This call back function is an Autosar function called by CanIf to indicate the mode change
 * of the controller.
 *
 * \param   uint8, CanIf_ControllerModeType
 * \arg     ControllerId - The controller whose mode has changed
 *          ControllerMode - changed mode
 * \return  Std_ReturnType
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_ControllerModeIndication(
                                                VAR(uint8, AUTOMATIC) ControllerId,
                                                VAR(CanIf_ControllerModeType,AUTOMATIC) ControllerMode
                                                )

{

    /*temporary variable to hold the network index for the given controller*/
    VAR(uint8, AUTOMATIC)  idx_Network;

    VAR(CanSM_NetworkModeStateType, AUTOMATIC) CurNwMode_Temp;


    /* Notify DET for Invalid Controller ID */
    CANSM_REPORT_ERROR((ControllerId >= CANSM_NUM_CAN_CONTROLLERS),
                       (uint8)CANSM_CTRLMODEINDICATION_SID,
                       (uint8)CANSM_E_PARAM_CONTROLLER)


	(void)ControllerMode;


    /*If the given controller id is valid, find the associated network...*/
    if(ControllerId < CANSM_NUM_CAN_CONTROLLERS)
    {
#if (CANSM_VARIANT_INFO == 2)
        /*NOTE: This check has been placed after the DET check for 'ControllerId' to avoid 'Fence-post' errors in CanSM_Ctrl2Channel_LUT[][]*/

        /*Get the channel to which the given 'Controller' is configured to
         * Check if that channel is NOT relevant for the active config set.
         * Return if NOT relevant
         * Proceed normally if relevant*/
        if(CanSM_Ctrl2Channel_LUT[ControllerId][CanSM_ActiveCfgSet] == 0xFF)
        {
           return;
        }
        #endif


        /*Get the network Id*/
#if (CANSM_VARIANT_INFO == 1)
        idx_Network = CanSM_ControllerConf_a[ControllerId];
        #endif
#if (CANSM_VARIANT_INFO == 2)
        idx_Network = CanSM_Ctrl2Channel_LUT[ControllerId][CanSM_ActiveCfgSet];

        /*Check if the channel index is valid for the active config set
         * If not, return from this function*/
        if(idx_Network == 0xFF)
        {
            return;
        }
        #endif

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make local copy of CanSM_currComM_Mode_a[idx_Network]*/
        CurNwMode_Temp = CanSM_currComM_Mode_a[idx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        /*Notify DET if CanSM is not initialized.
         * Cannot be checked for CanSM_stInit_a[] since in case of PRE_NOCOM, the network is
         * still considered to be uninitialised and CanSM_stInit_a[] would still be FALSE
         * but mode indications are required to proceed. So if CanSM_stInit_a[] is considered, then this DET is
         * called and the network cannot proceed through PRE_NOCOM*/
        CANSM_REPORT_ERROR((CANSM_BSM_S_NOT_INITIALIZED == CurNwMode_Temp ),
                           ((uint8)CANSM_CTRLMODEINDICATION_SID),
                           ((uint8)CANSM_E_UNINIT)
                          )

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Set CanSM_Ctrl_ModeInd_a[] of the network to TRUE*/
        CanSM_Ctrl_ModeInd_a[idx_Network]=TRUE;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    }
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function of CanSM. This is called within CanSM_PreFullCom_Continuous() and
 * it executes the substate transition CANSM_NO_PN_S_TRCV_STANDBY / CANSM_PN_S_TRCV_STANDBY -> CANSM_PRE_FULLCOM_S_TRCV_NORMAL
 * in case of Trcv configured. If transceivers are not configured CANSM_NO_PN_S_TRCV_STANDBY / CANSM_PN_S_TRCV_STANDBY ->
 * CANSM_PRE_FULLCOM_S_CC_STOPPED
 *
 * \param   uint8
 * \arg     Indx_Network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PreFull_Standby2Normal(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    if(E_OK == CanIf_SetTrcvMode(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8,CANTRCV_TRCVMODE_NORMAL))
    {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if in the meantime, transceiver mode indication was received and update the substate if so*/
        if(CanSM_Trcv_ModeInd_a[Indx_Network] == TRUE)
        {

            /*Reset the transceiver mode indication flag to FALSE only if transceiver is configured for the network ie
             * CanSM_Network_TrcvConfigd_a[indx_network] == TRUE*/
            if(CanSM_Network_TrcvConfigd_a[Indx_Network] == TRUE)
            {
                CanSM_Trcv_ModeInd_a[Indx_Network]=FALSE;
            }

            /*Make direct transition to CANSM_PRE_FULLCOM_S_CC_STOPPED*/
            CanSM_Pre_FullCom_Substates_a[Indx_Network]= CANSM_PRE_FULLCOM_S_CC_STOPPED;

        }
        else
        {

                /*Move to next substate*/
                CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_TRCV_NORMAL_WAIT;

                /*Start the Wait state Timer*/
                CanSM_StartTimer(Indx_Network);

        }
        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    else
    {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {

            /*Go to PRE_NOCOM since the T_REPEAT_MAX counter has exceeded
             * BswM is reported with CANSM_BSWM_NO_COMMUNICATION inside this function
             * DET is reported inside this function*/
            CanSM_PreFullCom2PreNoCom(Indx_Network);

        }

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Increment the T_REPEAT_MAX counter if E_NOT_OK is returned*/
        CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function of CanSM. This is called within CanSM_PreFullCom_Continuous() and
 * it executes the substate transition CANSM_PRE_FULLCOM_S_TRCV_NORMAL -> CANSM_PRE_FULLCOM_S_CC_STOPPED
 *
 * \param   uint8
 * \arg     Indx_Network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PreFull_NormalWait2Stopped(VAR(uint8, AUTOMATIC) Indx_Network)
{

    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    /*Temporary variable to hold the return status of CanIf_SetControllerMode()*/
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /*Initialise it to TRUE*/
    st_Ctrl_Status_b = TRUE;

    /*Request for the next state*/
    /* Loop for All the Controllers in the Network*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
            ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8)) ;
            idx_cntrl++)
    {
        if(E_NOT_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STOPPED))
        {

            /*If E_NOT_OK was returned
             *- set st_Ctrl_Status_b to FALSE
             *- Increment the T_REPEAT_MAX counter
             *- and break*/
            st_Ctrl_Status_b=FALSE;

            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            break;
        }

    }

    if(st_Ctrl_Status_b==TRUE)
    {
        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if in the meantime, controller mode indication was received and update the substate if so*/
        if(CanSM_Ctrl_ModeInd_a[Indx_Network] == TRUE)
        {
            /*Reset the controller mode inidcation flag to FALSE*/
            CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;

            /*Make direct transition to CANSM_PRE_FULLCOM_S_CC_STARTED*/
            CanSM_Pre_FullCom_Substates_a[Indx_Network]= CANSM_PRE_FULLCOM_S_CC_STARTED;

        }

        else
        {
                /*This state is common whether mode indication is required or not*/
                CanSM_Pre_FullCom_Substates_a[Indx_Network]= CANSM_PRE_FULLCOM_S_CC_STOPPED_WAIT;

                /*Start the Wait state Timer*/
                CanSM_StartTimer(Indx_Network);

        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    }

    else
    {

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {

            /*Go to PRE_NOCOM since the T_REPEAT_MAX counter has exceeded
             * BswM is reported with CANSM_BSWM_NO_COMMUNICATION inside this function
             * DET is reported inside this function*/
            CanSM_PreFullCom2PreNoCom(Indx_Network);

        }
        else
        {
            /*remain in CANSM_PRE_FULLCOM_S_CC_STOPPED*/
        }


    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function of CanSM. This is called within CanSM_PreFullCom_Continuous() and
 * it executes the substate transition CANSM_PRE_FULLCOM_S_CC_STOPPED -> CANSM_PRE_FULLCOM_S_CC_STARTED
 *
 * \param   uint8
 * \arg     Indx_Network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PreFull_StoppedWait2Started(VAR(uint8, AUTOMATIC) Indx_Network)
{

    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    /*Temporary variable to hold the return status of CanIf_SetControllerMode()*/
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /*Initialise it to TRUE*/
    st_Ctrl_Status_b = TRUE;

    /*Request for the next state*/
    /* Loop for All the Controllers in the Network*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
        ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8)) ;
        idx_cntrl++)
    {
        if(E_NOT_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STARTED))
        {

            /*If E_NOT_OK was returned
             *- set st_Ctrl_Status_b to FALSE
             *- Increment the T_REPEAT_MAX counter
             *- and break*/
            st_Ctrl_Status_b=FALSE;

            /*Enter Critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            break;

        }

    }

    if(st_Ctrl_Status_b==TRUE)
    {
        /*Check if in the meantime, controller mode indication was received and update the substate if so*/
        if(CanSM_Ctrl_ModeInd_a[Indx_Network] == TRUE)
        {

            CanSM_PreFull_StartedWait2End(Indx_Network);

        }

        else
        {
                /*This state is common whether mode indication is required or not*/
                CanSM_Pre_FullCom_Substates_a[Indx_Network]= CANSM_PRE_FULLCOM_S_CC_STARTED_WAIT;

                /*Start the Wait state Timer*/
                CanSM_StartTimer(Indx_Network);

        }

    }

    else
    {

        /*Enter Critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make a local copy of */
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {

            /*Go to PRE_NOCOM since the T_REPEAT_MAX counter has exceeded
             * BswM is reported with CANSM_BSWM_NO_COMMUNICATION inside this function
             * DET is reported inside this function*/
            CanSM_PreFullCom2PreNoCom(Indx_Network);

        }
        else
        {
            /*else remain in CANSM_PRE_FULLCOM_S_CC_STARTED state */
        }

    }


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function of CanSM. This is called within CanSM_NO2FULL_COM() and CanSM_PreFull_StoppedWait2Started().
 * It executes the end of PRE_FULLCOM transition.
 *
 * \param   uint8
 * \arg     Indx_Network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PreFull_StartedWait2End(VAR(uint8, AUTOMATIC) Indx_Network)
{


    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    /*Temporary variable to hold the return status of CanIf_SetControllerMode()*/
    VAR(CanSM_BswMCurrentStateType, AUTOMATIC) stBswM_Mode;

    VAR(ComM_ModeType, AUTOMATIC) reqComM_Mode;


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Set to FALSE only if mode indications is required*/
    CanSM_Ctrl_ModeInd_a[Indx_Network]=FALSE;

    /*Prepare to FULL COMM ended*/
    CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_DEFAULT;

    /*Current mode is FULL_COM*/
    CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_FULLCOM;

    /*Reset T_REPEAT_MAX counter*/
    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

    /*** Bus-Off Recovery state Machine Processing ***/

    /* Reset Bus-Off Counter */
    CanSM_BusOff_Cntr_a[Indx_Network] = 0;

    /* Start bus off Timer */
    CanSM_StartTimer(Indx_Network);

    /* Change the BOR State */
    CanSM_currBOR_State_a[Indx_Network] = CANSM_S_BUS_OFF_CHECK;

    /* Change the Bus-Off Recovery Mode to Recovery enabled */
    CanSM_stBORMode_a[Indx_Network] =  (uint8)CANSM_RECOVERY_ENABLED;

    /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_FULLCOM i.e COMM_FULL_COMMUNICATION*/
    CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_FULLCOM;

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



    /*Notify the BswM*/
    stBswM_Mode=CANSM_BSWM_FULL_COMMUNICATION;
    BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);


    /* Set PDU mode of All the Controllers in the Network to ONLINE
     * i.e start reception and transmission*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
            ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8)) ;
            idx_cntrl++)
    {

        CanIf_SetPduMode(idx_cntrl,CANIF_SET_ONLINE);

    }



    /*Notify to ComM about CanSM state Transition*/
    reqComM_Mode = COMM_FULL_COMMUNICATION;
    ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId,&reqComM_Mode);

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function called whenever PRE_NOCOM state is being executed. It executes all the
 * non-WAIT substates of PRE_NOCOM. If mode indications are received synchronously and continuously,
 * the substates are also executed continuously. If WAIT substates are reached, then it will be taken care
 * in CanSM_MainFunction(). This is to optimize the PRE_NOCOM sequence.
 *
 * \param   void, CanSM_NoPN_PreNoCom_Continuous
 * \arg     Indx_Network - The Id of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_NoPN_PreNoCom_Continuous(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(CanSM_NoPN_PreNoCom_Substates, AUTOMATIC) NoPnSS_Temp;

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]*/
    NoPnSS_Temp = CanSM_NoPN_PreNoCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /*The first substate of PRE_NOCOM- CANSM_NO_PN_S_CC_STOPPED*/
    if(NoPnSS_Temp == CANSM_NO_PN_S_CC_STOPPED)
    {
        /*CanSM_NoPN_PreNoCom_Substates_a[] is updated here...*/
        CanSM_NoPN_StopCtrls(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_NO_PN_S_CC_SLEEP / CANSM_NO_PN_S_CC_STOPPED_WAIT*/
    }

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]*/
    NoPnSS_Temp = CanSM_NoPN_PreNoCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*mode indication for CANSM_NO_PN_S_CC_STOPPED received, hence current substate - CANSM_NO_PN_S_CC_SLEEP*/
    if(NoPnSS_Temp == CANSM_NO_PN_S_CC_SLEEP)
    {
        /*CanSM_NoPN_PreNoCom_Substates_a[] is updated here...*/
        CanSM_NoPN_Sleep2SleepWait(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_NO_PN_S_TRCV_NORMAL / CANSM_NO_PN_S_CC_SLEEP_WAIT*/
    }

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]*/
    NoPnSS_Temp = CanSM_NoPN_PreNoCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*mode indication for CANSM_NO_PN_S_CC_SLEEP received, hence current substate - CANSM_NO_PN_S_TRCV_NORMAL*/
    if(NoPnSS_Temp == CANSM_NO_PN_S_TRCV_NORMAL)
    {
        /*CanSM_NoPN_PreNoCom_Substates_a[] is updated here...*/
        CanSM_NoPN_Normal2NormalWait(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_NO_PN_S_TRCV_STANDBY / CANSM_NO_PN_S_TRCV_NORMAL_WAIT*/
    }

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]*/
    NoPnSS_Temp = CanSM_NoPN_PreNoCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*mode indication for CANSM_NO_PN_S_TRCV_NORMAL received, hence current substate - CANSM_NO_PN_S_TRCV_STANDBY*/
    if(NoPnSS_Temp == CANSM_NO_PN_S_TRCV_STANDBY)
    {
        /*CanSM_NoPN_PreNoCom_Substates_a[] is updated here...*/
        CanSM_NoPN_Standby2StandbyWait(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_NO_PN_DEFAULT / CANSM_NO_PN_S_TRCV_STANDBY_WAIT */
    }


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function called whenever PRE_FULLCOM state is being executed. It executes all the
 * non-WAIT substates of PRE_FULLCOM. If mode indications are received synchronously and continuously,
 * the substates are also executed continuously. If WAIT substates are reached, then it will be taken care
 * in CanSM_MainFunction(). This is to optimize the PRE_FULLCOM sequence.
 *
 * \param   void, CanSM_PreFullCom_Continuous
 * \arg     Indx_Network - The Id of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PreFullCom_Continuous(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(CanSM_Pre_FullCom_Substates, AUTOMATIC) PreFullSS_Temp;

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy CanSM_Pre_FullCom_Substates_a[Indx_Network]*/
    PreFullSS_Temp = CanSM_Pre_FullCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*The first substate of PRE_FULLCOM- CANSM_PRE_FULLCOM_S_TRCV_NORMAL*/
    if(PreFullSS_Temp == CANSM_PRE_FULLCOM_S_TRCV_NORMAL)
    {
        /*CanSM_Pre_FullCom_Substates_a[] is updated here...*/
        CanSM_PreFull_Standby2Normal(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_PRE_FULLCOM_S_CC_STOPPED / CANSM_PRE_FULLCOM_S_TRCV_NORMAL_WAIT*/
    }

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy CanSM_Pre_FullCom_Substates_a[Indx_Network]*/
    PreFullSS_Temp = CanSM_Pre_FullCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*mode indication for CANSM_PRE_FULLCOM_S_TRCV_NORMAL received, hence current substate - CANSM_PRE_FULLCOM_S_CC_STOPPED*/
    if(PreFullSS_Temp == CANSM_PRE_FULLCOM_S_CC_STOPPED)
    {
        /*CanSM_Pre_FullCom_Substates_a[] is updated here...*/
        CanSM_PreFull_NormalWait2Stopped(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_PRE_FULLCOM_S_CC_STARTED / CANSM_PRE_FULLCOM_S_CC_STOPPED_WAIT*/

    }

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make local copy CanSM_Pre_FullCom_Substates_a[Indx_Network]*/
    PreFullSS_Temp = CanSM_Pre_FullCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*mode indication for CANSM_PRE_FULLCOM_S_CC_STOPPED received, hence current substate - CANSM_PRE_FULLCOM_S_CC_STARTED*/
    if(PreFullSS_Temp == CANSM_PRE_FULLCOM_S_CC_STARTED)
    {
        /*CanSM_Pre_FullCom_Substates_a[] is updated here...*/
        CanSM_PreFull_StoppedWait2Started(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_PRE_FULLCOM_DEFAULT / CANSM_PRE_FULLCOM_S_CC_STARTED_WAIT*/

    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function called whenever CHANGE_BAUDRATE state is being executed. It executes all the
 * non-WAIT substates of CHANGE_BAUDRATE. If mode indications are received synchronously and continuously,
 * the substates are also executed continuously. If WAIT substates are reached, then it will be taken care
 * in CanSM_MainFunction(). This is to optimize the CHANGE_BAUDRATE sequence.
 *
 * \param   void, CanSM_ChangeBR_Continuous
 * \arg     Indx_Network - The Id of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
/* FC_DeviationPoint_START */
#if ((CANSM_CHANGE_BAUDRATE_API == STD_ON) || (CANSM_SET_BAUDRATE_API == STD_ON))
/* FC_DeviationPoint_END */
/* FC_CODE_START */
//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* FC_CODE_END */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_ChangeBR_Continuous(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(CanSM_ChangeBR_Substates, AUTOMATIC) ChgBR_SS_Temp;

    /* Critical section Enter*/
    SchM_Enter_CanSM_BaudModesNoNest();

    /*Make local copy CanSM_ChangeBR_Substates_a[Indx_Network]*/
    ChgBR_SS_Temp = CanSM_ChangeBR_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BaudModesNoNest();

    /*The first substate of CHANGE_BAUDRATE- CANSM_BR_S_CC_STOPPED*/
    if(ChgBR_SS_Temp == CANSM_BR_S_CC_STOPPED)
    {
        /*CanSM_ChangeBR_Substates_a[] is updated here...*/
        CanSM_ChangeBR_Stopped2Started(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_BR_S_CC_STARTED / CANSM_BR_S_CC_STOPPED_WAIT*/
    }

    /* Critical section Enter*/
    SchM_Enter_CanSM_BaudModesNoNest();

    /*Make local copy CanSM_ChangeBR_Substates_a[Indx_Network]*/
    ChgBR_SS_Temp = CanSM_ChangeBR_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BaudModesNoNest();

    /*mode indication for CANSM_BR_S_CC_STOPPED received, hence current substate - CANSM_BR_S_CC_STARTED*/
    if(ChgBR_SS_Temp == CANSM_BR_S_CC_STARTED)
    {
        /*CanSM_ChangeBR_Substates_a[] is updated here...*/
        CanSM_ChangeBR_Started2PrepFin(Indx_Network);
        /*Depending on the mode indication received / not received, the next substate can be CANSM_BR_DEFAULT / CANSM_BR_S_CC_STARTED_WAIT*/
    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function called whenever CHANGE_BAUDRATE state is being executed and the T_REPEAT_MAX counter
 * has exceeded. It prepares the network to goto NO_COM via PRE_NOCOM
 * network to
 * \param   void, CanSM_ChangeBR2PreNoCom
 * \arg     Indx_Network - The Id of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
/* FC_DeviationPoint_START */
#if ((CANSM_CHANGE_BAUDRATE_API == STD_ON) || (CANSM_SET_BAUDRATE_API == STD_ON))
/* FC_DeviationPoint_END */
/* FC_CODE_START */
//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* FC_CODE_END */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_ChangeBR2PreNoCom(VAR(uint8, AUTOMATIC) Indx_Network)
{
    /*Go to NOCOM via PRE_NOCOM...*/

    VAR(CanSM_BswMCurrentStateType, AUTOMATIC)stBswM_Mode;

    /* Critical section Enter*/
    SchM_Enter_CanSM_BaudModesNoNest();

    /*No more substates in Change Baudrate main state*/
    CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_DEFAULT;
    /* FC_VariationPoint_START */
    #if(CANSM_CHANGE_BAUDRATE_API == STD_ON)
    /* FC_VariationPoint_END */
    /*Reset the BaudRate change request*/
    CanSM_ChangeBaudRate_Value_a[Indx_Network] = 0xFFFFFFFFu;
    /* FC_VariationPoint_START */
    #endif
    #if(CANSM_SET_BAUDRATE_API == STD_ON)

    /*Reset the BaudRate change request*/
    CanSM_BaudRateConfigID_Value_a[Indx_Network] = 0xFFFFu;
    #endif
    /* FC_VariationPoint_END */
    /* Critical section Exit*/
    SchM_Exit_CanSM_BaudModesNoNest();


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Reset T_REPEAT_MAX counter*/
    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

    /*If PN is supported*/
    if((CanSM_Network_PN_Supported_a[Indx_Network] == TRUE))
    {
        #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
        /*Keep the next possible PN substate in Prepare to NOCOM ready*/
        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;
        #endif
    }
    /*When PN is not supported */
    else
    {
        /*Keep the next possible substate in Prepare to NOCOM ready*/
        CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;
    }

    /*Set current network mode to PRE_NOCOM*/
    CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_PRE_NOCOM;

    /*Requested network mode to NOCOM*/
    CanSM_reqComM_Mode_a[Indx_Network]=(ComM_ModeType)CANSM_BSM_S_NOCOM;

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*Notify BswM with CANSM_BSWM_NO_COMMUNICATION*/
    stBswM_Mode=CANSM_BSWM_NO_COMMUNICATION;
    BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);


    /*Report DET since T_REPEAT_MAX counter had exceeded*/
    CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function called whenever CHANGE_BAUDRATE state is being executed and the it
 * executes the STOPPED substate.
 * network to
 * \param   void, CanSM_ChangeBR_Stopped2Started
 * \arg     Indx_Network - The Id of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
/* FC_DeviationPoint_START */
#if ((CANSM_CHANGE_BAUDRATE_API == STD_ON) || (CANSM_SET_BAUDRATE_API == STD_ON))
/* FC_DeviationPoint_END */
/* FC_CODE_START */
//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* FC_CODE_END */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_ChangeBR_Stopped2Started(VAR(uint8, AUTOMATIC) Indx_Network)
{

    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    /*Temporary variable to indicate E_OK status of CanIf_SetControllerMode()*/
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;

    /*Temporary variable to indicate E_OK status of CanIf_SetControllerMode()*/
    VAR(ComM_ModeType, AUTOMATIC) stComM_Mode;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    VAR(boolean, AUTOMATIC) CtrlModeInd_Temp;

    /*Initialise st_Ctrl_Status_b*/
    st_Ctrl_Status_b = TRUE;


    /* Loop for All the Controllers in the Network and Set them to STOPPED Mode*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
       ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
        idx_cntrl++)
    {


           if(E_NOT_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STOPPED))
        {

              st_Ctrl_Status_b=FALSE;

              /* Critical section Enter*/
              SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

              CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

              /*Exit Critical Section*/
              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

              break;

        }

    }

    if(st_Ctrl_Status_b==TRUE)
    {

          /* Critical section Enter*/
          SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make a local copy of CanSM_Ctrl_ModeInd_a[Indx_Network]*/
        CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

          /*Exit Critical Section*/
          SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        /*Check if in the meantime, controller mode indication was received and update the substate if so*/
        if(CtrlModeInd_Temp == TRUE)
        {
              /* Critical section Enter*/
              SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the controller mode indication flag to FALSE*/
            CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;


            /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
            CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_NOCOM;

              /*Exit Critical Section*/
              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*Perform Baudrate change here...*/

            /*Notify ComM*/
            stComM_Mode=COMM_NO_COMMUNICATION;
            ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stComM_Mode);


            /*Call CanIf_ChangeBaudrate() with baudrate = the required baud rate that has been stored now...*/
            /* Loop for All the Controllers in the Network and request with new baudrate*/
            for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
           ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
            idx_cntrl++)
            {
            /* FC_VariationPoint_START */
            #if(CANSM_CHANGE_BAUDRATE_API == STD_ON)
            /* FC_VariationPoint_END */
                /*If E_NOT_OK is returned, Do not retry. Proceed further normally*/
                if(E_NOT_OK==CanIf_ChangeBaudrate(idx_cntrl,CanSM_ChangeBaudRate_Value_a[Indx_Network]))
                {
                    /*Notify DCM about failure / success*/
                    //CanSM_Callback.CanSM_ChangeBaudCallback(stFuncVal);

                    /*Abort the baudrate change for the network*/
                    break;
                }
            /* FC_VariationPoint_START */
            #endif

            #if (CANSM_SET_BAUDRATE_API == STD_ON)
                /*If E_NOT_OK is returned, Do not retry. Proceed further normally*/
                if(E_NOT_OK==CanIf_SetBaudrate(idx_cntrl,CanSM_BaudRateConfigID_Value_a[Indx_Network]))
                {
                    /*Abort the baudrate change for the network*/
                    break;
                }
            #endif
            /* FC_VariationPoint_END */
            }
            /*Baudrate change ends*/

            /* Critical section Enter*/
            SchM_Enter_CanSM_BaudModesNoNest();

            /*Make direct transition to CANSM_BR_S_CC_STARTED*/
            CanSM_ChangeBR_Substates_a[Indx_Network]= CANSM_BR_S_CC_STARTED;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BaudModesNoNest();

        }

        /*If mode indication was not received...*/
        else
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BaudModesNoNest();

            /*This state is common whether mode indication is required or not*/
            CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_S_CC_STOPPED_WAIT;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BaudModesNoNest();


               /*Start the delay timer for the network*/
               CanSM_StartTimer(Indx_Network);
        }


    }

    else
    {
          /* Critical section Enter*/
          SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Make a local copy CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]*/
        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

          /*Exit Critical Section*/
          SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /*Go to PRE_NOCOM since the T_REPEAT_MAX counter is exceeded
             * BswM is notified with CANSM_BSWM_NO_COMMUNICATION inside this function
             * DET is reported inside this function*/
            CanSM_ChangeBR2PreNoCom(Indx_Network);
        }
        else
        {
            /*else remain in CANSM_BR_S_CC_STOPPED state */
        }


    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function called during CHANGE_BAUDRATE state and executes the STARTED substate
 * \param   void, CanSM_ChangeBR_Started2PrepFin
 * \arg     Indx_Network - The Id of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
/* FC_DeviationPoint_START */
#if ((CANSM_CHANGE_BAUDRATE_API == STD_ON) || (CANSM_SET_BAUDRATE_API == STD_ON))
/* FC_DeviationPoint_END */
/* FC_CODE_START */
//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* FC_CODE_END */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_ChangeBR_Started2PrepFin(VAR(uint8, AUTOMATIC) Indx_Network)
{
    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    /*Temporary variable to indicate E_OK status of CanIf_SetControllerMode()*/
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;

    VAR(boolean, AUTOMATIC) CtrlModeInd_Temp;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;


    /*Initialise st_Ctrl_Status_b*/
    st_Ctrl_Status_b = TRUE;


    /* Loop for All the Controllers in the Network and Set them to STARTED Mode*/

       for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
          ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
       idx_cntrl++)
       {
         if(!(E_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STARTED)))
        {
            st_Ctrl_Status_b=FALSE;

              /* Critical section Enter*/
              SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

              /*Exit Critical Section*/
              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            break;

        }

    }


       if(st_Ctrl_Status_b==TRUE)
    {
          /* Critical section Enter*/
          SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

          /*Make a local copy of CanSM_Ctrl_ModeInd_a[Indx_Network]*/
          CtrlModeInd_Temp = CanSM_Ctrl_ModeInd_a[Indx_Network];

          /*Exit Critical Section*/
          SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


           /*Check if in the meantime, controller mode indication was received and update the substate if so*/
        if(CtrlModeInd_Temp == TRUE)
        {

              /* Critical section Enter*/
              SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the controller mode indication variable*/
            CanSM_Ctrl_ModeInd_a[Indx_Network]=FALSE;

            /*Reset the E_NOT_OK counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

              /*Exit Critical Section*/
              SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /* Critical section Enter*/
            SchM_Enter_CanSM_BaudModesNoNest();

            /*No more states in Change Baudrate main state*/
            CanSM_ChangeBR_Substates_a[Indx_Network]=CANSM_BR_DEFAULT;
            /* FC_VariationPoint_START */
            #if(CANSM_CHANGE_BAUDRATE_API == STD_ON)
            /* FC_VariationPoint_END */
            /*Reset the flag*/
            CanSM_CheckBR_Status_a[Indx_Network]=FALSE;

            /*Reset the BaudRate change request*/
            CanSM_ChangeBaudRate_Value_a[Indx_Network] = 0xFFFFFFFFu;
            /* FC_VariationPoint_START */
            #endif

            #if(CANSM_SET_BAUDRATE_API == STD_ON)

            /*Reset the BaudRate change request*/
            CanSM_BaudRateConfigID_Value_a[Indx_Network] = 0xFFFFu;
            #endif
            /* FC_VariationPoint_END */
            /* Critical section Exit*/
            SchM_Exit_CanSM_BaudModesNoNest();


            /*BAUDRATE_CHANGE is now over, Go to the recently requested network mode*/
            CanSM_ChangeBR_PrepFin2Fin(Indx_Network);

        }

        /*if no mode indication was received...*/
        else
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BaudModesNoNest();

            /* over-writing the previous sub-state*/
            CanSM_ChangeBR_Substates_a[Indx_Network]= CANSM_BR_S_CC_STARTED_WAIT;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BaudModesNoNest();


            /*Start the delay timer for the network*/
            CanSM_StartTimer(Indx_Network);
        }


    }
       else
       {
          /* Critical section Enter*/
          SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

          UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

          /*Exit Critical Section*/
          SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

           if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /*Go to PRE_NOCOM since the T_REPEAT_MAX counter has exceeded
             * BswM is notified with CANSM_BSWM_NO_COMMUNICATION
             * DET is reported inside this function*/
            CanSM_ChangeBR2PreNoCom(Indx_Network);
        }
        else
        {
            /*else remain in CANSM_BR_S_CC_STARTED state */
        }

       }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function called at the end of CHANGE_BAUDRATE state and performs the necessary
 * steps to put the network in the recently requested mode ie CHANGE_BR-> FULLCOM / SILENTCOM / NOCOM
 * \param   void, CanSM_ChangeBR_PrepFin2Fin
 * \arg     Indx_Network - The Id of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
/* FC_DeviationPoint_START */
#if ((CANSM_CHANGE_BAUDRATE_API == STD_ON) || (CANSM_SET_BAUDRATE_API == STD_ON))
/* FC_DeviationPoint_END */
/* FC_CODE_START */
//#if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
/* FC_CODE_END */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_ChangeBR_PrepFin2Fin(VAR(uint8, AUTOMATIC) Indx_Network)
{

    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    VAR(CanSM_BswMCurrentStateType, AUTOMATIC)stBswM_Mode;

    VAR(ComM_ModeType, AUTOMATIC)reqComM_Mode;

    VAR(ComM_ModeType, AUTOMATIC)ReqComMode_Temp;


    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make a local copy of CanSM_reqComM_Mode_a[Indx_Network]*/
    ReqComMode_Temp = CanSM_reqComM_Mode_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /*Jump to required network mode*/

    /*If the recently requested network mode was FULLCOM or no request was made...*/
    if(ReqComMode_Temp==COMM_FULL_COMMUNICATION)
    {

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Change the current network mode back to FULLCOM*/
        CanSM_currComM_Mode_a[Indx_Network] = CANSM_BSM_S_FULLCOM;

        /*Change the BOR State */
        CanSM_currBOR_State_a[Indx_Network] = CANSM_S_BUS_OFF_CHECK;

        /* Enable the BOR Mode  */
        CanSM_stBORMode_a[Indx_Network] = (uint8)CANSM_RECOVERY_ENABLED;

        /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_FULLCOM i.e COMM_FULL_COMMUNICATION*/
        CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_FULLCOM;

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        /*Notify the BswM*/
        stBswM_Mode=CANSM_BSWM_FULL_COMMUNICATION;
        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);

        /* Set PDU mode of All the Controllers in the Network to ONLINE
         * i.e start reception and transmission*/
        for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
           ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8)) ;
            idx_cntrl++)
         {

            CanIf_SetPduMode(idx_cntrl,CANIF_SET_ONLINE);

         }

        /*Notify to ComM about CanSM state Transition*/
        reqComM_Mode = COMM_FULL_COMMUNICATION;
        ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId,&reqComM_Mode);

        /* Start bus off Timer for TxEnsured*/
        CanSM_StartTimer(Indx_Network);

    }

    /*If the recently requested network mode was NOCOM...*/
    else if(ReqComMode_Temp==COMM_NO_COMMUNICATION)
    {

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Change the current network mode to PRE_NO_COM, since NOCOM is via PRE_NO_COM*/
        CanSM_currComM_Mode_a[Indx_Network] = CANSM_BSM_S_PRE_NOCOM;

        /*First substate of PRE_NO_COM*/
        /*If PN is supported*/
        if((CanSM_Network_PN_Supported_a[Indx_Network] == TRUE))
        {
            #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
            /*Keep the next possible PN substate in Prepare to NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;
            #endif
        }
        /*When PN is not supported */
        else
        {
            /*Keep the next possible substate in Prepare to NOCOM ready*/
            CanSM_NoPN_PreNoCom_Substates_a[Indx_Network]=CANSM_NO_PN_S_CC_STOPPED;
        }

        /*Exit Critical Section*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        /*Notify the BswM*/
        stBswM_Mode=CANSM_BSWM_NO_COMMUNICATION;
        BswM_CanSM_CurrentState(CanSM_NetworkConf_a[Indx_Network].comM_channelId,stBswM_Mode);

    }

    /*If the recently requested network mode was SILENTCOM...*/
    else if(ReqComMode_Temp==COMM_SILENT_COMMUNICATION)
    {
        /*Change the network mode to SILENTCOM*/
        CanSM_FULL2SILENT_COM(Indx_Network);
    }

    else
    {
        /*Dummy*/
    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/**
 ***************************************************************************************************
 * \moduledescription
 * This is a callback function called by CanIf to indicate that the WUF has been cleared.
 * \param   void, CanSM_ClearTrcvWufFlagIndication
 * \arg     Transceiver - The transceiver of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_ClearTrcvWufFlagIndication(VAR(uint8, AUTOMATIC) Transceiver)
{

    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC)  idx_Network;

    /*Temporary pointer to CanSM_NetworkConf_a[]*/
    P2CONST(CanSM_NetworkConf_t, AUTOMATIC, CANSM_APPL_DATA) NetworkConf_ps;

    /*Counter variable*/
    VAR(boolean, AUTOMATIC)  CanSM_st_TrcvConfigd;

    /*Initialise the pointer*/
    NetworkConf_ps = CanSM_NetworkConf_a;

    /*Initialise the flag used to keep track if there is TransceiverId is valid one*/
    CanSM_st_TrcvConfigd = FALSE;

    /* Loop through the Networks to find the corresponding network for the 'Transceiver' */
#if (CANSM_VARIANT_INFO == 2)
    /*Loop through only those networks which are relevant for the active config set*/
    for(idx_Network =CanSM_ConfigSetPtr->ChnlStartIdx; idx_Network < ((CanSM_ConfigSetPtr->ChnlStartIdx) +(CanSM_ConfigSetPtr->NumChannels)) ; idx_Network++)
    #else
    for(idx_Network = 0; idx_Network < CANSM_NUM_CAN_NETWORKS;  idx_Network++ )
    #endif

    {
        /*If the 'TransceiverId' matches the transceiver's id of a network...*/
        if(NetworkConf_ps->trcv_hndle_u8 == Transceiver)
        {

            /*Notify DET if CanSM is not initialized.
             * Cannot be checked for CanSM_stInit_a[] since in case of PRE_NOCOM, the network is
             * still considered to be uninitialised but mode indications are required to proceed*/
            CANSM_REPORT_ERROR((CANSM_BSM_S_NOT_INITIALIZED == CanSM_currComM_Mode_a[idx_Network]),
                               ((uint8)CANSM_CLEARTRCVWUFFLAGIND_SID),
                               ((uint8)CANSM_E_UNINIT)
                               )

            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Set the PN indication flag for the network */
            CanSM_PN_Substate_Ind_a[idx_Network] = TRUE;

            /*Exit Critical Section*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            CanSM_st_TrcvConfigd = TRUE;
            break;
        }
        else
        {
            /*check with the next network*/
            NetworkConf_ps++;
        }

    }

    if(CanSM_st_TrcvConfigd == FALSE)
    {
        /*Report to DET if 'Transceiver' was invalid*/
        CANSM_REPORT_ERROR((TRUE),(CANSM_CLEARTRCVWUFFLAGIND_SID),(CANSM_E_PARAM_TRANSCEIVER))

    }
    /*else do nothing*/

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/**
 ***************************************************************************************************
 * \moduledescription
 * This is a callback function called by CanIf to indicate CanSM about wakuep flag.
 * \param   void, CanSM_CheckTransceiverWakeFlagIndication
 * \arg     Transceiver - The transceiver of the network
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_CheckTransceiverWakeFlagIndication(VAR(uint8, AUTOMATIC) Transceiver)
{
    /*Counter variable*/
	VAR(uint8_least, AUTOMATIC)  idx_Network;

    /*Temporary pointer to CanSM_NetworkConf_a[]*/
    P2CONST(CanSM_NetworkConf_t, AUTOMATIC, CANSM_APPL_DATA) NetworkConf_ps;

    /*Counter variable*/
    VAR(boolean, AUTOMATIC)  CanSM_st_TrcvConfigd;

    /*Initialise the pointer*/
    NetworkConf_ps = CanSM_NetworkConf_a;

    /*Initialise the flag used to keep track if there is TransceiverId is valid one*/
    CanSM_st_TrcvConfigd = FALSE;

    /* Loop through the Networks to find the corresponding network for the 'Transceiver' */
#if (CANSM_VARIANT_INFO == 2)
    /*Loop through only those networks which are relevant for the active config set*/
    for(idx_Network =CanSM_ConfigSetPtr->ChnlStartIdx; idx_Network < ((CanSM_ConfigSetPtr->ChnlStartIdx) +(CanSM_ConfigSetPtr->NumChannels)) ; idx_Network++)
    #else
    for(idx_Network = 0; idx_Network < CANSM_NUM_CAN_NETWORKS;  idx_Network++ )
    #endif

    {
        /*If the 'TransceiverId' matches the transceiver's id of a network...*/
        if(NetworkConf_ps->trcv_hndle_u8 == Transceiver)
        {

            /*Notify DET if CanSM is not initialized.
             * Cannot be checked for CanSM_stInit_a[] since in case of PRE_NOCOM, the network is
             * still considered to be uninitialised but mode indications are required to proceed*/
            CANSM_REPORT_ERROR((CANSM_BSM_S_NOT_INITIALIZED == CanSM_currComM_Mode_a[idx_Network]),
                               ((uint8)CANSM_CHECKTRCVWAKEFLAGIND_SID),
                               ((uint8)CANSM_E_UNINIT)
                               )

            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Set the PN indication flag for the network */
            CanSM_PN_Substate_Ind_a[idx_Network] = TRUE;

            /*Exit Critical Section*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            CanSM_st_TrcvConfigd = TRUE;
            break;
        }
        else
        {
            /*check with the next network*/
            NetworkConf_ps++;
        }

    }

    if(CanSM_st_TrcvConfigd == FALSE)
    {
        /*Report to DET if 'Transceiver' was invalid*/
        CANSM_REPORT_ERROR((TRUE),(CANSM_CHECKTRCVWAKEFLAGIND_SID),(CANSM_E_PARAM_TRANSCEIVER))

    }
    /*else do nothing*/

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/**
 ***************************************************************************************************
 * \moduledescription
 * This is a static function which executes all the substates of PN_PRE_NOCOM. This has to be called
 * in CanSM_MainFunction(), so that appropriate substates are executed in each call.
 * \param   void, CanSM_PN_Prep2NoCom
 * \arg     Indx_Network - network index
 * \return  void
 * \retval  -
 *
 *
 ***************************************************************************************************
 */
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_Prep2NoCom(VAR(uint8, AUTOMATIC) Indx_Network)
{
	VAR(uint8_least, AUTOMATIC) idx_cntrl;
    VAR(ComM_ModeType,AUTOMATIC)stComM_Mode;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;
    VAR(CanSM_PN_PreNoCom_Substates, AUTOMATIC) PnSS_Temp;
    VAR(boolean, AUTOMATIC) PnModeInd_Temp;
    VAR(boolean, AUTOMATIC) CtrlModeInd_Temp;
    VAR(boolean, AUTOMATIC) TrcvModeInd_Temp;

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /*Make a local copy of CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] and CanSM_PN_PreNoCom_Substates_a[Indx_Network]*/
    UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];
    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /*Exit Critical Section*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /*Proceed further only if the T_REPEAT_MAX has not exceeded*/
    if(UnsuccessfulCtr_Temp < CANSM_MODEREQ_MAX)
    {
        switch(PnSS_Temp)
        {
            case CANSM_PN_S_CLEAR_WUF_WAIT:
            {
                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                PnModeInd_Temp = CanSM_PN_Substate_Ind_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                /*Check if the PN-mode indication was received...*/
                if(PnModeInd_Temp == TRUE)
                {

                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset the flag*/
                    CanSM_PN_Substate_Ind_a[Indx_Network] = FALSE;

                    /*Proceed to next substate, CANSM_PN_S_CC_STOPPED*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CC_STOPPED;

                    /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                    /* Execute the next substate */
                    CanSM_PN_PreNoCom_Continuous(Indx_Network);

                }

                /*If PN-mode indication was not received...*/
                else
                {
                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Check if timeout has occurred and proceed accordingly*/
                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate, CANSM_PN_S_CLEAR_WUF*/
                        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

                    }

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                }
            }
            break;


            case CANSM_PN_S_CC_STOPPED_WAIT:
            {
                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                CtrlModeInd_Temp =  CanSM_Ctrl_ModeInd_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                /*Check if the controller-mode indication was received...*/
                if(CtrlModeInd_Temp == TRUE)
                {

                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset the flag*/
                    CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;

                    /*Proceed to next substate, CANSM_PN_S_TRCV_NORMAL*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_TRCV_NORMAL;

                    /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


                    /* Execute the next substate */
                    CanSM_PN_PreNoCom_Continuous(Indx_Network);

                }

                /*If controller-mode indication was not received...*/
                else
                {
                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Check if timeout has occurred and proceed accordingly*/
                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate, CANSM_PN_S_CC_STOPPED*/
                        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CC_STOPPED;

                    }

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }
            }
            break;


            case CANSM_PN_S_TRCV_NORMAL_WAIT:
            {
                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                TrcvModeInd_Temp = CanSM_Trcv_ModeInd_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                /*Check if the transceiver-mode indication was received...*/
                if(TrcvModeInd_Temp == TRUE)
                {

                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset the flag*/
                    CanSM_Trcv_ModeInd_a[Indx_Network] = FALSE;

                    /*Proceed to next substate, CANSM_PN_S_TRCV_STANDBY*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_TRCV_STANDBY;

                    /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                    /* Execute the next substate */
                    CanSM_PN_PreNoCom_Continuous(Indx_Network);

                }

                /*If transceiver-mode indication was not received...*/
                else
                {
                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Check if timeout has occurred and proceed accordingly*/
                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate, CANSM_PN_S_TRCV_NORMAL*/
                        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_TRCV_NORMAL;

                    }

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }
            }
            break;


            case CANSM_PN_S_TRCV_STANDBY_WAIT:
            {
                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                TrcvModeInd_Temp = CanSM_Trcv_ModeInd_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                /*Check if the transceiver-mode indication was received...*/
                if(TrcvModeInd_Temp == TRUE)
                {

                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset the flag*/
                    CanSM_Trcv_ModeInd_a[Indx_Network] = FALSE;

                    /*Proceed to next substate, CANSM_PN_S_CC_SLEEP*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CC_SLEEP;

                    /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                    /* Execute the next substate */
                    CanSM_PN_PreNoCom_Continuous(Indx_Network);

                }

                /*If transceiver-mode indication was not received...*/
                else
                {
                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Check if timeout has occurred and proceed accordingly*/
                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate, CANSM_PN_S_TRCV_STANDBY*/
                        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_TRCV_STANDBY;

                    }

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }
            }
            break;

            /*This substate is a bit different wrt to other wait states*/
            case CANSM_PN_S_CC_SLEEP_WAIT:
            {
                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                CtrlModeInd_Temp =  CanSM_Ctrl_ModeInd_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                /*Check if the controller-mode indication was received...*/
                if(CtrlModeInd_Temp == TRUE)
                {

                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset the flag*/
                    CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;

                    /*Proceed to next substate, CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP;

                    /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                    /* Execute the next substate */
                    CanSM_PN_PreNoCom_Continuous(Indx_Network);

                }

                /*If controller-mode indication was not received...*/
                else
                {
                    /* Critical section Enter*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Check if timeout has occurred and proceed accordingly*/
                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to NEXT substate, CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP*/
                        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP;

                    }

                    /*Exit Critical Section*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }
            }
            break;


            case CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP_WAIT:
            {
                /* Critical section Enter*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                PnModeInd_Temp = CanSM_PN_Substate_Ind_a[Indx_Network];

                /*Exit Critical Section*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                /*Check if the PN-mode indication was received...*/
                if(PnModeInd_Temp == TRUE)
                {

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Enter critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset T_REPEAT_MAX counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;


                    /*Reset all the mode indication flags*/
                    CanSM_PN_Substate_Ind_a[Indx_Network] = FALSE;
                    CanSM_Ctrl_ModeInd_a[Indx_Network]      = FALSE;
                    CanSM_Trcv_ModeInd_a[Indx_Network]      = FALSE;


                    /*All PN_PRE_NOCOM substates are now completed*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_DEFAULT;

                     /*Network is now in NO_COMM*/
                    CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_NOCOM;

                    /*Since the next main state possible is FULL_COM, so the sub-state is CANSM_PRE_FULLCOM_S_TRCV_NORMAL*/
                    CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_TRCV_NORMAL;

                     /*The network is now initialized*/
                    CanSM_stInit_a[Indx_Network]=TRUE;

                    /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
                    CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_NOCOM;

                    /* Critical section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



                    /******************************************************************************************/
                    /*Missed in SWS, added piece of code below is by taking hints from PRE_NOCOM state machine*/
                    /******************************************************************************************/

                    /* Loop for All the Controllers in the Network and RX PDU Mode to OFFLINE*/
                    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
                       ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
                        idx_cntrl++)
                    {
                        /* set PDU to OFFLINE Mode - As per cansm314, missed in cansm403 sws*/
                        CanIf_SetPduMode(idx_cntrl,CANIF_SET_OFFLINE);

                    }

                    /*Give Indication to ComM*/
                    stComM_Mode=COMM_NO_COMMUNICATION;
                    ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stComM_Mode);


                }

                /*If PN-mode indication was not received...*/
                else
                {
                    /*Enter critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Check if timeout has occurred and proceed accordingly*/
                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate, CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP*/
                        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP;

                    }

                    /* Critical section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                }
            }
            break;

            case CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP_WAIT:
            {
                /*Enter critical section*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                /*Check if the PN-mode indication was received...*/
                if(CanSM_PN_Substate_Ind_a[Indx_Network] == TRUE)
                {

                    /*Set the Timer to Elapsed Mode */
                    CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                    /*Reset all mode indication flags*/
                    CanSM_PN_Substate_Ind_a[Indx_Network] = FALSE;
                    CanSM_Ctrl_ModeInd_a[Indx_Network]      = FALSE;
                    CanSM_Trcv_ModeInd_a[Indx_Network]      = FALSE;

                    /*Restart the state machine. Go back to the first substate, CANSM_PN_S_CLEAR_WUF*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CLEAR_WUF;

                    /*Reset T_REPEAT_MAX counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

                     /*The network is NOT yet initialized*/


                }

                /*If PN-mode indication was not received...*/
                else
                {
                    /*Check if timeout has occurred and proceed accordingly*/
                    if(CanSM_TimerConfig_a[Indx_Network].cntTick_u16 >= CANSM_MODEREQ_REPEAT_TIME)
                    {
                        /*Set the Timer to Elapsed Mode */
                        CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

                        /*Move to previous substate, CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP*/
                        CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP;

                    }

                }

                /* Critical section Exit*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();
            }
            break;

            case CANSM_PN_S_CLEAR_WUF:
            {
                CanSM_PN_PreNoCom_Continuous(Indx_Network);
            }
            break;

            case CANSM_PN_S_CC_STOPPED:
            {
                    /* Fall through */

            }

            case CANSM_PN_S_TRCV_NORMAL:
            {
                /* Fall through */

            }

            case CANSM_PN_S_TRCV_STANDBY:
            {
                /* Fall through */
            }


            case CANSM_PN_S_CC_SLEEP:
            {
                /* Fall through */
            }


            case CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP:
            {
                /* Fall through */
            }

            case CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP:
            {
                /*Enter critical section*/
                SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

                /* Critical section Exit*/
                SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
                {
                    /*Enter critical section*/
                    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

                    /*Reset the T_REPEAT_MAX counter*/
                    CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

                    /*Keep the next substate of PN PRE_NOCOM ready*/
                    CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

                    /* Critical section Exit*/
                    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

                    /*Report DET about exceeding of T_REPEAT_MAX counter*/
                    CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)

                }
                else
                {
                    CanSM_PN_PreNoCom_Continuous(Indx_Network);
                }

            }
            break;


            default:
                break;

        }/*end of switch*/

    }/*end of if()*/

    /*If T_REPEAT_MAX is exceeded, restart the PRE_NOCOM process and report to DET*/
    else
    {
        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Reset T_REPEAT_MAX counter for the network*/
        CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

        /*Set the PRE_NOCOM substate*/
        CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CLEAR_WUF;

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        /*Report to DET that T_REPEAT_MAX counter has exceeded CANSM_MODEREQ_MAX*/
        CANSM_REPORT_ERROR((TRUE),
                           ((uint8)CANSM_MAINFUNCTION_SID),
                           (CANSM_E_MODE_REQUEST_TIMEOUT))
    }

}/*CanSM_PN_Prep2NoCom()*/
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/***************************************************************************************************
* \moduledescription
 * This is a static function called whenever PN_PRE_NOCOM state is being executed. It executes all the
 * non-WAIT substates of PN_PRE_NOCOM. If mode indications are received synchronously and continuously,
 * the substates are also executed continuously. If WAIT substates are reached, then it will be taken care
 * in CanSM_MainFunction(). This is to optimize the PN_PRE_NOCOM sequence.
* \param   void, CanSM_PN_PreNoCom_Continuous
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_PreNoCom_Continuous(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(CanSM_PN_PreNoCom_Substates, AUTOMATIC) PnSS_Temp;

    /*Enter critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


    /* Check if PN_PreNoCom Substate is equal to PN_S_CLEAR_WUF */
    if(PnSS_Temp == CANSM_PN_S_CLEAR_WUF)
    {
        /* Clear WUF flag */
        CanSM_PN_ClearWUF2Stopped(Indx_Network);
    }

    /*Enter critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /* Check if PN_PreNoCom Substate is equal to PN_S_CC_STOPPED */
    if(PnSS_Temp == CANSM_PN_S_CC_STOPPED)
    {
        /* Transition from CANSM_PN_S_CLEAR_WUF-> CANSM_PN_S_CLEAR_WUF_WAIT or
        CANSM_PN_S_CLEAR_WUF-> CANSM_PN_S_CC_STOPPED */
        CanSM_PN_Stopped2Normal(Indx_Network);
    }

    /*Enter critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /* Check if PN_PreNoCom Substate is equal to PN_S_TRCV_NORMAL */
    if(PnSS_Temp == CANSM_PN_S_TRCV_NORMAL)
    {
        /* Transition from CANSM_PN_S_TRCV_NORMAL-> CANSM_PN_S_TRCV_STANDBY
        or CANSM_PN_S_TRCV_NORMAL-> CANSM_PN_S_TRCV_NORMAL_WAIT in PN_PRE_NOCOM */
        CanSM_PN_Normal2Standby(Indx_Network);
    }

    /*Enter critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /* Check if PN_PreNoCom Substate is equal to PN_S_TRCV_STANDBY */
    if(PnSS_Temp == CANSM_PN_S_TRCV_STANDBY)
    {
        /* Transition from CANSM_PN_S_TRCV_STANDBY-> CANSM_PN_S_CC_SLEEP
        or CANSM_PN_S_TRCV_STANDBY-> CANSM_PN_S_TRCV_STANDBY_WAIT in PN_PRE_NOCOM */
        CanSM_PN_Standby2Sleep(Indx_Network);
    }

    /*Enter critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /* Check if PN_PreNoCom Substate is equal to PN_S_CC_SLEEP */
    if(PnSS_Temp == CANSM_PN_S_CC_SLEEP)
    {
        /* Transition from CANSM_PN_S_CC_SLEEP-> CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP or
        CANSM_PN_S_CC_SLEEP-> CANSM_PN_S_CC_SLEEP_WAIT in PN_PRE_NOCOM */
        CanSM_PN_Sleep2WFlagInSleep(Indx_Network);
    }

    /*Enter critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /* Check if PN_PreNoCom Substate is equal to PN_S_CHECK_WFLAG_IN_CC_SLEEP */
    if(PnSS_Temp == CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP)
    {
        /* Transition from CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP-> CANSM_PN_DEFAULT or
        CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP-> CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP_WAIT
        in PN_PRE_NOCOM */
        CanSM_PN_WFlagInSleep2Finish(Indx_Network);
    }

    /*Enter critical section*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    PnSS_Temp = CanSM_PN_PreNoCom_Substates_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    /* Check if PN_PreNoCom Substate is equal to PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP */
    if(PnSS_Temp == CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP)
    {
        /* Transition from CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP-> CANSM_PN_S_CLEAR_WUF
        or CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP-> CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_
        SLEEP_WAIT in PN_PRE_NOCOM */
        CanSM_PN_WFlagNotInSleep2Repeat(Indx_Network);
    }


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/***************************************************************************************************
* \moduledescription
 * This is a static function called to clear the WUF flag in PN_PRE_NOCOM.
 * This performs transition from CANSM_PN_S_CLEAR_WUF-> CANSM_PN_S_CLEAR_WUF_WAIT or
 * CANSM_PN_S_CLEAR_WUF-> CANSM_PN_S_CC_STOPPED. This must be called in CanSM_Init()
 * and also in CanSM_MainFunction() under CanSM_PN_PreNoCom_Continuous()
* \param   void, CanSM_PN_ClearWUF2Stopped
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_ClearWUF2Stopped(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /*Call CanIf_ClearTrcvWufFlag()*/
    if(E_OK == CanIf_ClearTrcvWufFlag(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8))
    {
        /*If E_OK is returned...*/

        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if PN-indication was received in the meantime... */
        if(CanSM_PN_Substate_Ind_a[Indx_Network] == TRUE)
        {
            /*Reset the PN-indication */
            CanSM_PN_Substate_Ind_a[Indx_Network] = FALSE;

            /*Direct transition to next substate ie CANSM_PN_S_CC_STOPPED*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CC_STOPPED;

            /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

        }

        /*if no PN-indication was received...*/
        else
        {
            /*Go to wait state ie CANSM_PN_S_CLEAR_WUF_WAIT*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CLEAR_WUF_WAIT;

            /*Start wait-state timer for CANSM_PN_S_CLEAR_WUF_WAIT*/
            CanSM_StartTimer(Indx_Network);

        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    else
    {
        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp >=CANSM_MODEREQ_MAX)
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of PN PRE_NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)
        }

        else
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Increment the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*And remain in CANSM_PN_S_CLEAR_WUF*/
        }

    }




}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/***************************************************************************************************
* \moduledescription
 * This is a static function called to set the controllers to STOPPED.
 * It performs the transition from CANSM_PN_S_CC_STOPPED-> CANSM_PN_S_TRCV_NORMAL or
 * CANSM_PN_S_CC_STOPPED-> CANSM_PN_S_CC_STOPPED_WAIT in PN_PRE_NOCOM.
 * This is called in CanSM_MainFunction() under CanSM_PN_PreNoCom_Continuous()
* \param   void, CanSM_PN_Stopped2Normal
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_Stopped2Normal(VAR(uint8, AUTOMATIC) Indx_Network)
{

	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    /*Return value of CanIf_SetControllerMode()*/
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    st_Ctrl_Status_b=TRUE;

    /* Loop for All the Controllers in the Network and Set them to STOPPED Mode*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
       ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
        idx_cntrl++)
    {

        /*If E_NOT_OK is returned for any of the controller, increment the T_REPEAT_MAX counter and break*/
           if(E_NOT_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_STOPPED))
        {

              st_Ctrl_Status_b = FALSE;

            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

              CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


              break;

        }

    }

    /*If E_OK was returned for all controllers...*/
    if(st_Ctrl_Status_b == TRUE)
    {
        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if controller mode indication for the was received in the meantime*/
        if(CanSM_Ctrl_ModeInd_a[Indx_Network] == TRUE)
        {
            /*Reset the flag*/
            CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;

            /*Direct transition to CANSM_PN_S_TRCV_NORMAL*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_TRCV_NORMAL;

            /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

        }

        /*If mode indication was not received... */
        else
        {
            /*Go to CANSM_PN_S_CC_STOPPED_WAIT*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CC_STOPPED_WAIT;

            /*Start the wait-state timer for the network*/
            CanSM_StartTimer(Indx_Network);
        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    else
    {
        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of PN PRE_NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)
        }

        /*else remain in CANSM_PN_S_CC_STOPPED*/
    }


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/***************************************************************************************************
* \moduledescription
 * This is a static function called to set the trasnceiver to NORMAL.
 * It performs the transition from CANSM_PN_S_TRCV_NORMAL-> CANSM_PN_S_TRCV_STANDBY or
 * CANSM_PN_S_TRCV_NORMAL-> CANSM_PN_S_TRCV_NORMAL_WAIT in PN_PRE_NOCOM.
 * This is called in CanSM_MainFunction() under CanSM_PN_PreNoCom_Continuous()
* \param   void, CanSM_PN_Normal2Standby
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_Normal2Standby(VAR(uint8, AUTOMATIC) Indx_Network)
{

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /*Set the transceiver to NORMAL*/
    if(E_OK == CanIf_SetTrcvMode(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8, CANTRCV_TRCVMODE_NORMAL))
    {
        /*If E_OK is returned...*/

        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if transceiver mode indication was received in the meantime*/
        if(CanSM_Trcv_ModeInd_a[Indx_Network] == TRUE)
        {
            /*Reset the flag*/
            CanSM_Trcv_ModeInd_a[Indx_Network] = FALSE;

            /*Direct transition to next substate CANSM_PN_S_TRCV_STANDBY*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_TRCV_STANDBY;

            /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;
        }

        /*If mode indication was not received...,*/
        else
        {
            /*Go to wait state, CANSM_PN_S_TRCV_NORMAL_WAIT*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_TRCV_NORMAL_WAIT;

            /*Start wait state timer*/
            CanSM_StartTimer(Indx_Network);
        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    /*If E_NOT_OK was returned...*/
    else
    {
        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of PN PRE_NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)
        }

        else
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Increment the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*And remain in CANSM_PN_S_TRCV_NORMAL*/
        }

    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/***************************************************************************************************
* \moduledescription
 * This is a static function called to set the transceiver to STANDBY.
 * It performs the transition from CANSM_PN_S_TRCV_STANDBY-> CANSM_PN_S_CC_SLEEP or
 * CANSM_PN_S_TRCV_STANDBY-> CANSM_PN_S_TRCV_STANDBY_WAIT in PN_PRE_NOCOM.
 * This is called in CanSM_MainFunction() under CanSM_PN_PreNoCom_Continuous()
* \param   void, CanSM_PN_Standby2Sleep
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_Standby2Sleep(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /*Set the transceiver to STANDBY*/
    if(E_OK == CanIf_SetTrcvMode(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8, CANTRCV_TRCVMODE_STANDBY))
    {
        /*If E_OK is returned...*/

        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if transceiver mode indication was received in the meantime*/
        if(CanSM_Trcv_ModeInd_a[Indx_Network] == TRUE)
        {
            /*Reset the flag*/
            CanSM_Trcv_ModeInd_a[Indx_Network] = FALSE;

            /*Direct transition to next substate CANSM_PN_S_CC_SLEEP*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CC_SLEEP;

            /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;
        }

        /*If mode indication was not received...,*/
        else
        {
            /*Go to wait state, CANSM_PN_S_TRCV_STANDBY_WAIT*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_TRCV_STANDBY_WAIT;

            /*Start wait state timer*/
            CanSM_StartTimer(Indx_Network);
        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    /*If E_NOT_OK was returned...*/
    else
    {
        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of PN PRE_NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)
        }

        else
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Increment the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*And remain in CANSM_PN_S_TRCV_STANDBY*/
        }

    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif




/***************************************************************************************************
* \moduledescription
 * This is a static function called to set the controllers to SLEEP.
 * It performs the transition from CANSM_PN_S_CC_SLEEP-> CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP or
 * CANSM_PN_S_CC_SLEEP-> CANSM_PN_S_CC_SLEEP_WAIT in PN_PRE_NOCOM.
 * This is called in CanSM_MainFunction() under CanSM_PN_PreNoCom_Continuous()
* \param   void, CanSM_PN_Sleep2WFlagInSleep
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_Sleep2WFlagInSleep(VAR(uint8, AUTOMATIC) Indx_Network)
{
	VAR(uint8_least, AUTOMATIC) idx_cntrl;

    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;


    /*Return value of CanIf_SetControllerMode()*/
    VAR(boolean, AUTOMATIC) st_Ctrl_Status_b;

    st_Ctrl_Status_b=TRUE;

    /* Loop for All the Controllers in the Network and Set them to SLEEP Mode*/
    for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
       ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
        idx_cntrl++)
    {

        /*If E_NOT_OK is returned for any of the controller, increment the T_REPEAT_MAX counter and break*/
           if(E_NOT_OK == CanIf_SetControllerMode(idx_cntrl,CANIF_CS_SLEEP))
        {

              st_Ctrl_Status_b = FALSE;

            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

              CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

              break;

        }

    }

    /*If E_OK was returned for all controllers...*/
    if(st_Ctrl_Status_b == TRUE)
    {

        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if controller mode indication for the was received in the meantime*/
        if(CanSM_Ctrl_ModeInd_a[Indx_Network] == TRUE)
        {
            /*Reset the flag*/
            CanSM_Ctrl_ModeInd_a[Indx_Network] = FALSE;

            /*Direct transition to CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP;

            /*Reset the T_REPEAT_MAX counter on successful transition to next substate*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

        }

        /*If mode indication was not received... */
        else
        {
            /*Go to CANSM_PN_S_CC_SLEEP_WAIT*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CC_SLEEP_WAIT;

            /*Start the wait-state timer for the network*/
            CanSM_StartTimer(Indx_Network);
        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    else
    {

        /*Enter critical section*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /*Enter critical section*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of PN PRE_NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)
        }

        /*else remain in CANSM_PN_S_CC_SLEEP*/
    }



}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif





/***************************************************************************************************
* \moduledescription
 * This is a static function called to check if the WUF flag was set by calling CanIf_CheckTrcvWakeFlag().
 * It performs the transition from CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP-> CANSM_PN_DEFAULT or
 * CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP-> CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP_WAIT in PN_PRE_NOCOM.
 * This is called in CanSM_MainFunction() under CanSM_PN_PreNoCom_Continuous()
* \param   void, CanSM_PN_WFlagInSleep2Finish
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_WFlagInSleep2Finish(VAR(uint8, AUTOMATIC) Indx_Network)
{

	VAR(uint8_least, AUTOMATIC) idx_cntrl;
    VAR(ComM_ModeType,AUTOMATIC)stComM_Mode;
    VAR(boolean, AUTOMATIC) PnModeInd_Temp;
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;


    /*Call CanIf_CheckTrcvWakeFlag() for the network*/
    if(E_OK == CanIf_CheckTrcvWakeFlag(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8))
    {
        /*If E_OK was returned...*/

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        PnModeInd_Temp = CanSM_PN_Substate_Ind_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        /*Check if in the meantime PN-mode indication was received*/
        /* PN Wakeup Received via Trcv, CanSM sets CanSM_PN_Substate_Ind_a[]*/
        if(PnModeInd_Temp == TRUE)
        {
            /*The network is now initialised*/

            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the flag*/
            CanSM_PN_Substate_Ind_a[Indx_Network] = FALSE;

            /*Set the Timer to Elapsed Mode */
            CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

            /*Reset the E_NOT_OK counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

             /*The network is now in NO_COMM*/
            CanSM_currComM_Mode_a[Indx_Network]=CANSM_BSM_S_NOCOM;

            /*No more PN_PRE_NOCOM substates to be traversed*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_DEFAULT;

            /*Since the next main state possible is FULL_COM, so the sub-state is CANSM_PRE_FULLCOM_S_TRCV_NORMAL*/
            CanSM_Pre_FullCom_Substates_a[Indx_Network]=CANSM_PRE_FULLCOM_S_TRCV_NORMAL;

             /*The network is now initialized*/
            CanSM_stInit_a[Indx_Network]=TRUE;

            /*Update CanSM_BusSMMode_t_a_u8[] to CANSM_BSM_S_NOCOM i.e COMM_NO_COMMUNICATION*/
            CanSM_BusSMMode_t_a_u8[Indx_Network] = (ComM_ModeType)CANSM_BSM_S_NOCOM;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();



            /* Loop for All the Controllers in the Network and RX PDU Mode to OFFLINE*/
            for(idx_cntrl = CanSM_NetworkConf_a[Indx_Network].cntrl_startidx_u8;
               ((idx_cntrl <= CanSM_NetworkConf_a[Indx_Network].cntrl_endidx_u8));
                idx_cntrl++)
            {
                /* set PDU to OFFLINE Mode - As per cansm314, missed in cansm403 sws*/
                CanIf_SetPduMode(idx_cntrl,CANIF_SET_OFFLINE);

            }

            /*Give Indication to ComM*/
            stComM_Mode=COMM_NO_COMMUNICATION;
			if(CanSM_InitStatus_b == TRUE)
			{
			ComM_BusSM_ModeIndication(CanSM_NetworkConf_a[Indx_Network].comM_channelId, &stComM_Mode);
			}

        }

        /*If PN_mode indication was not received...*/
        else
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Go to wait state, ie CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP_WAIT*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP_WAIT;

            /*Start the wait state timer*/
            CanSM_StartTimer(Indx_Network);

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        }

    }

    /*If E_NOT_OK was returned...*/
    else
    {

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();


        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of PN PRE_NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)
        }

        else
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Increment the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*And remain in CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP*/
        }

    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/***************************************************************************************************
* \moduledescription
 * This is a static function called to restart the PN_PRE_NOCOM process.
 * It performs the transition from CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP-> CANSM_PN_S_CLEAR_WUF or
 * CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP-> CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP_WAIT in PN_PRE_NOCOM.
 * This is called in CanSM_MainFunction() under CanSM_PN_PreNoCom_Continuous()
* \param   void, CanSM_PN_WFlagNotInSleep2Repeat
* \arg     Indx_Network - network index
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
static FUNC(void, CANSM_CODE) CanSM_PN_WFlagNotInSleep2Repeat(VAR(uint8, AUTOMATIC) Indx_Network)
{
    VAR(uint8, AUTOMATIC) UnsuccessfulCtr_Temp;

    /*Call CanIf_CheckTrcvWakeFlag() for the network*/
    if(E_OK == CanIf_CheckTrcvWakeFlag(CanSM_NetworkConf_a[Indx_Network].trcv_hndle_u8))
    {
        /*If E_OK was returned...*/

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        /*Check if in the meantime PN-mode indication was received*/
        if(CanSM_PN_Substate_Ind_a[Indx_Network] == TRUE)
        {

            /*Reset the mode indication flags*/
            CanSM_PN_Substate_Ind_a[Indx_Network] = FALSE;
            CanSM_Ctrl_ModeInd_a[Indx_Network]       =    FALSE;
            CanSM_Trcv_ModeInd_a[Indx_Network]       =    FALSE;


            /*Set the Timer to Elapsed Mode */
            CanSM_TimerConfig_a[Indx_Network].stTimer = CANSM_TIMER_ELAPSED;

            /*Reset the E_NOT_OK counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

             /*The network is still in PN_PRE_NOCOM*/

            /*Since the network cannot go to FULLCOM yet, no need to update the next substate of PRE_FULLCOM*/

             /*The network is not yet initialized*/

            /*Reset T_REPEAT_MAX counter for the network*/
            //CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network] = 0;

            /*Set the PRE_NOCOM substate*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CLEAR_WUF;

        }

        /*If PN_mode indication was not received...*/
        else
        {
            /*Go to wait state, ie CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP_WAIT*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network] = CANSM_PN_S_CHECK_WFLAG_IN_NOT_CC_SLEEP_WAIT;

            /*Start the wait state timer*/
            CanSM_StartTimer(Indx_Network);

        }

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    }

    /*If E_NOT_OK was returned...*/
    else
    {

        /* Critical section Enter*/
        SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

        UnsuccessfulCtr_Temp = CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network];

        /* Critical section Exit*/
        SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

        if(UnsuccessfulCtr_Temp>=CANSM_MODEREQ_MAX)
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Reset the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]=0;

            /*Keep the next substate of PN PRE_NOCOM ready*/
            CanSM_PN_PreNoCom_Substates_a[Indx_Network]=CANSM_PN_S_CLEAR_WUF;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*Report DET about exceeding of T_REPEAT_MAX counter*/
            CANSM_REPORT_ERROR(TRUE, CANSM_MAINFUNCTION_SID, CANSM_E_MODE_REQUEST_TIMEOUT)
        }

        else
        {
            /* Critical section Enter*/
            SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

            /*Increment the T_REPEAT_MAX counter*/
            CanSM_Num_Unsuccessful_ModeReq_a[Indx_Network]++;

            /* Critical section Exit*/
            SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

            /*And remain in CANSM_PN_S_CHECK_WFLAG_IN_CC_SLEEP*/
        }

    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif



/***************************************************************************************************
* \moduledescription
* This callback function indicates that the transceiver is running in PN communication mode.
* This calls CanNm_ConfirmPnAvailability() to indicate to CanNm. This needs to include
* CanNm_ConfirmPnAvailability.h file.
* \param   void, CanSM_ConfirmPnAvailability
* \arg     TransceiverId - Id of the transceiver
* \return  void
* \retval  -
*
*
***************************************************************************************************
*/
#if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_ConfirmPnAvailability(VAR(uint8, AUTOMATIC) TransceiverId)
{

       /*Counter variable*/
	VAR(uint8_least, AUTOMATIC)  idx_Network;

    /*Temporary variable to hold TRUE if the TransceiverId is valid*/
    VAR(boolean, AUTOMATIC) CanSM_st_TrcvConfigd;

    /*Parametre to be passed to CanNm_ConfirmPnAvailability()*/
    VAR(NetworkHandleType, AUTOMATIC) CanSM_st_NetworkHandle;

    /*Temporary pointer to CanSM_NetworkConf_a[]*/
    P2CONST(CanSM_NetworkConf_t, AUTOMATIC, CANSM_APPL_DATA) NetworkConf_ps;

    /*Initialise the pointer*/
    NetworkConf_ps = CanSM_NetworkConf_a;

    /*Initialise to FALSE*/
    CanSM_st_TrcvConfigd = FALSE;


    /*Search the network to which the transceiver belongs to, and update the CanSM_Trcv_ModeInd_a[]*/

    /* Loop through the Networks */
#if (CANSM_VARIANT_INFO == 2)
    /*Loop through only those networks which are relevant for the active config set*/
    for(idx_Network =CanSM_ConfigSetPtr->ChnlStartIdx; idx_Network < ((CanSM_ConfigSetPtr->ChnlStartIdx) +(CanSM_ConfigSetPtr->NumChannels)) ; idx_Network++)
    #else
    for(idx_Network = 0; idx_Network < CANSM_NUM_CAN_NETWORKS;  idx_Network++ )
    #endif

    {
        /*If the 'TransceiverId' matches the transceiver's id of a network...*/
        if(NetworkConf_ps->trcv_hndle_u8==TransceiverId)
        {

            /*Notify DET if CanSM is not initialized.
             * Cannot be checked for CanSM_stInit_a[] since in case of PRE_NOCOM, the network is
             * still considered to be uninitialised but mode indications are required to proceed*/
            CANSM_REPORT_ERROR((CANSM_BSM_S_NOT_INITIALIZED == CanSM_currComM_Mode_a[idx_Network]),
                               ((uint8)CANSM_CONFIRMPNAVAILABILITY),
                               ((uint8)CANSM_E_UNINIT)
                               )

            CanSM_st_TrcvConfigd = TRUE;

            /*Get the network handle*/
            CanSM_st_NetworkHandle = NetworkConf_ps->comM_channelId;

            /*Inform CanNm about PN availability*/
            /*Typecast CanSM_st_NetworkHandle to (const NetworkHandleType) before passing it to CanNm_ConfirmPnAvailability()*/
            CanNm_ConfirmPnAvailability((const NetworkHandleType)CanSM_st_NetworkHandle);

            break;
        }

        else
        {
            /*check with the next network*/
            NetworkConf_ps++;
        }

    }

    if(CanSM_st_TrcvConfigd == FALSE)
    {
        /*Report to DET for invalid transceiver Id*/
        CANSM_REPORT_ERROR((TRUE),(uint8)CANSM_CONFIRMPNAVAILABILITY, (uint8)CANSM_E_PARAM_TRANSCEIVER)

    }

}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif


/**
 ***************************************************************************************************
 * \moduledescription
 *  This is a Autosar function. This is not yet supported / implemented
 *   *
 * \param   voidNetworkHandleType
 * \arg     NetworkHandle
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_TxTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle)
{
    (void)NetworkHandle;
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *  De-initialise the RAM contents of all the Channels of the given configset to default value.
 *  Before the call of this function, the corresponding CanSM channels must have been set to NO_COMMUNICATION.
 *  This API is required when Post-build configuration is enabled in CanIf.
 *  This shall be called by the integration code.
 *   *
 * \param   CanSM_ConfigType*
 * \arg     ConfigPtr - pointer to the active configset
 * \return  void
 * \retval  -
 *
 ***************************************************************************************************
 */
#if (CANSM_VARIANT_INFO ==2)
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(void, CANSM_CODE) CanSM_DeInit(const CanSM_ConfigType* ConfigPtr)
{
	VAR(uint8_least, AUTOMATIC) indx_network;

#if (CANSM_VARIANT_INFO == 2)
    /*Store the pointer to active config set*/
    CanSM_ConfigSetPtr = ConfigPtr;

    /*Get the active config set index and store it*/
    CanSM_ActiveCfgSet = CanSM_ConfigSetPtr->ConfigIndex;
    #else
    (void)ConfigPtr;
    #endif

#if (CANSM_VARIANT_INFO == 2)
    for(indx_network =CanSM_ConfigSetPtr->ChnlStartIdx; indx_network < ((CanSM_ConfigSetPtr->ChnlStartIdx) +(CanSM_ConfigSetPtr->NumChannels)) ; indx_network++)
    #else
    for(indx_network =0; indx_network < CANSM_NUM_CAN_NETWORKS ; indx_network++)
    #endif

    {
        /*-------------------------------------------------------------*/
        /*Reset the Static Variables*/
        /*-------------------------------------------------------------*/

        CanSM_stInit_a[indx_network]            = FALSE;
        CanSM_currComM_Mode_a[indx_network]     = CANSM_BSM_S_PRE_NOCOM;
        CanSM_currBOR_State_a[indx_network]     = CANSM_BOR_IDLE;
        CanSM_BusOff_Cntr_a[indx_network]       = 0;
        CanSM_stBORMode_a[indx_network]         = CANSM_RECOVERY_DISABLED;
        CanSM_stMutex_a[indx_network]           = CANSM_MUTEX_FREE;
        CanSM_reqComM_Mode_a[indx_network]      = COMM_NO_COMMUNICATION ;
        CanSM_stBusOffISRPend_a[indx_network]   = FALSE;
        CanSM_InitTimer(indx_network);

        #if (CANSM_CHANGE_BAUDRATE_API == STD_ON)
        CanSM_ChangeBaudRate_Value_a[indx_network] =0xFFFFFFFFu;
        CanSM_CheckBR_Status_a[indx_network]=FALSE;
        #endif
        /* FC_VariationPoint_START */
        #if(CANSM_SET_BAUDRATE_API == STD_ON)
        /*Reset CanSM_BaudRateConfigID_Value_a[indx_network] to default value*/
        CanSM_BaudRateConfigID_Value_a[indx_network] = 0xFFFFu;
        #endif
        /* FC_VariationPoint_END */
        /*First substate of Prepare to NOCOM*/
        CanSM_NoPN_PreNoCom_Substates_a[indx_network] = CANSM_NO_PN_S_CC_STOPPED;

        /*No substates to be traversed in Prepare to FULLCOM*/
        CanSM_Pre_FullCom_Substates_a[indx_network] = CANSM_PRE_FULLCOM_DEFAULT;

        /*No substates to be traversed in Change Baudrate main state*/
        CanSM_ChangeBR_Substates_a[indx_network]=CANSM_BR_DEFAULT;

        /*Initialise T_REPEAT_MAX counter to 0*/
        CanSM_Num_Unsuccessful_ModeReq_a[indx_network]= 0;

        /*Controller mode indication to FALSE. This would be set to TRUE in CanSM_ControllerModeIndication()*/
          CanSM_Ctrl_ModeInd_a[indx_network] = FALSE;

        /*Make CanSM_Trcv_ModeInd_a[] as TRUE, if no transceiver is configured ie if CanSM_Network_TrcvConfigd_a[] is FALSE
         * If transceiver is configured then CanSM_Trcv_ModeInd_a[] is FALSE*/
        if(CanSM_Network_TrcvConfigd_a[indx_network] == FALSE)
        {
            /*Always set to TRUE and shall never be set to FALSE.*/
            CanSM_Trcv_ModeInd_a[indx_network] = TRUE;
        }
        else
        {
            /*Set CanSM_Trcv_ModeInd_a[] to FALSE. It would be set to TRUE in CanSM_TransceiverModeIndication()*/
            CanSM_Trcv_ModeInd_a[indx_network] = FALSE;

            /*When transceiver is configured, also check if PN is supported*/
            if(CanSM_Network_PN_Supported_a[indx_network] == TRUE)
            {
                #if(CANSM_PN_SUPPORT_CONFIGD == STD_ON)
                /*If yes initialise the PN-mode indication flag to FALSE. This will be set to TRUE
                 * in CanSM_ClearTrcvWufFlagIndication(), CanSM_CheckTransceiverWakeflagIndication()*/
                CanSM_PN_Substate_Ind_a[indx_network] = FALSE;

                /*Initialise CanSM_PN_PreNoCom_Substates_a[] with the first substate of PN_PRE_NOCOM */
                CanSM_PN_PreNoCom_Substates_a[indx_network] = CANSM_PN_S_CLEAR_WUF;
                #endif

                /*Reset the PRE_NOCOM substate to DEFAULT, since it will not be used for this network*/
                CanSM_NoPN_PreNoCom_Substates_a[indx_network] = CANSM_NO_PN_DEFAULT;
            }

            /*else, no need to initialise CanSM_PN_Substate_Ind_a[] since it will be disabled
             * no need to initialise CanSM_PN_PreNoCom_Substates_a[] since it will not be used*/

        }

    }/*for loop for 'indx_network' ends*/


}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"
#endif

/**
 ***************************************************************************************************
 * \moduledescription
 *  This API provides the current BusOff-state of a given CanController .
 *  DET will be reported if the parameters passed are invalid .
  * \param   Std_ReturnRType, CanSM_GetBusoff_Substate
 * \arg      ControllerId - Id of the controller
 * \arg      BORStatePtr - Data pointer to store the BusoffStatus
 * \return  Std_ReturnRType
 * \retval  -
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetBusoff_Substate(uint8 ControllerId, CanSM_BusOffRecoveryStateType* BORStatePtr)
{
    VAR(uint8, AUTOMATIC) Network_Index;
    VAR(Std_ReturnType, AUTOMATIC) stVal;

    /*Initialization of Local Variables*/
    stVal = E_NOT_OK;

    /* Report DET : Development Error Handling for CANSM is Uninitialized */
        CANSM_REPORT_ERROR_NOK((CANSM_INIT != CanSM_InitStatus_b),
                                (uint8)CANSM_GETBUSOFFSUBSTATE_SID,
                                (uint8)CANSM_E_UNINIT)

    /* Report DET : Development Error for Invalid  Controller ID */
    /* Controllers are assumed to have 0 based ID*/
    CANSM_REPORT_ERROR_NOK((ControllerId >= CANSM_NUM_CAN_CONTROLLERS),
                       (uint8)CANSM_GETBUSOFFSUBSTATE_SID,
                       (uint8)CANSM_E_PARAM_CONTROLLER)

    /* Report DET : Development Error for Invalid data pointer */
    CANSM_REPORT_ERROR_NOK((BORStatePtr == NULL_PTR),
                       (uint8)CANSM_GETBUSOFFSUBSTATE_SID,
                       (uint8)CANSM_E_PARAM_POINTER)

#if (CANSM_VARIANT_INFO == 2)
    /*NOTE: This check has been placed after the DET check for 'ControllerId' to avoid 'Fence-post' errors in CanSM_Ctrl2Channel_LUT[][]*/

    /*Get the channel to which the given 'ControllerId' is configured to
     * Check if that channel is NOT relevant for the active config set.
     * Return if NOT relevant
     * Proceed normally if relevant*/
    if(CanSM_Ctrl2Channel_LUT[ControllerId][CanSM_ActiveCfgSet] == 0xFF)
    {
       return(stVal);
    }
    #endif

    /* Get the Current Network from the Controller ID*/
#if (CANSM_VARIANT_INFO == 1)
    Network_Index = (uint8)CanSM_ControllerConf_a[ControllerId];
    #endif

#if (CANSM_VARIANT_INFO == 2)
    Network_Index = CanSM_Ctrl2Channel_LUT[ControllerId][CanSM_ActiveCfgSet];

    /*Check if the channel index is valid for the active config set
     * If not, return from this function*/
    if(Network_Index == 0xFF)
    {
        return(stVal);
    }
#endif

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    /* Get the Current BOR State  only after the Mutex is acquired */
    *BORStatePtr = CanSM_currBOR_State_a[Network_Index];
    stVal = E_OK;
    /* Critical Section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    return(stVal);
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/**
 ***************************************************************************************************
 * \moduledescription
 *  This API provides the current Network Mode Substate of the given CAN Network.
 *  DET will be reported if the parameters passed are invalid .
 * \arg      Indx_Network - Network Handle ID
 * \arg      NetworkMode_SubstatePtr - Data pointer to store the Current Network Mode Substate
 * \return   Std_ReturnType
 *
 ***************************************************************************************************
 */
#define CANSM_START_SEC_CODE
#include "CanSM_MemMap.h"
FUNC(Std_ReturnType, CANSM_CODE) CanSM_GetNetworkMode_Substate(
                                 VAR(uint8, AUTOMATIC) Indx_Network,
                                 P2VAR(CanSM_NetworkModeStateType, AUTOMATIC, CANSM_APPL_DATA) NetworkMode_SubstatePtr
                                 )
{
    VAR(Std_ReturnType, AUTOMATIC) stVal;

    stVal = E_NOT_OK;

    /* Report DET : Development Error Handling for CANSM is Uninitialized */
    CANSM_REPORT_ERROR_NOK((CANSM_INIT != CanSM_InitStatus_b),
                           ((uint8)CANSM_GETNETWORKMODESUBSTATE_SID),
                           ((uint8)CANSM_E_UNINIT))

    /* Report DET : Development Error for Invalid Network Handle */
    CANSM_REPORT_ERROR_NOK(((uint8)Indx_Network >= (uint8)CANSM_NUM_CAN_NETWORKS),
                           ((uint8)CANSM_GETNETWORKMODESUBSTATE_SID),
                           ((uint8)CANSM_E_INVALID_NETWORK_HANDLE))

    /* Report DET : Development Error for Invalid data pointer */
    CANSM_REPORT_ERROR_NOK((NetworkMode_SubstatePtr == NULL_PTR),
                           ((uint8)CANSM_GETNETWORKMODESUBSTATE_SID),
                           ((uint8)CANSM_E_PARAM_POINTER))

    /* Critical section Enter*/
    SchM_Enter_CanSM_BOR_Nw_ModesNoNest();

    *NetworkMode_SubstatePtr = CanSM_currComM_Mode_a[Indx_Network];

    /* Critical section Exit*/
    SchM_Exit_CanSM_BOR_Nw_ModesNoNest();

    stVal = E_OK;

    return (stVal);
}
#define CANSM_STOP_SEC_CODE
#include "CanSM_MemMap.h"


/* FC_VariationPoint_START */
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     19.08.2015 BSH4KOR
*   CSCRM00965901	[ComStd] [CanSM18.0.1] Provide Substate Informations
* 
* AR40.18.0.0; 1     10.07.2015 BSH4KOR
*   CSCRM00784040;CSCRM00893937;CSCRM00894636;CSCRM00934604;CSCRM00723824;CSCRM0
*   0892708;CSCRM00902183;CSCRM00910862;CSCRM00938201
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
* AR40.17.0.0; 0     01.04.2015 BSH4KOR
*   CSCRM00614659;CSCRM00797164;CSCRM00823542;CSCRM00782091;CSCRM00824660
* 
* AR40.16.2.0; 0     12.03.2015 BSH4KOR
*   CSCRM00788996	[ComStd][CanIf] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00766604	[ComStd4.0_CanIf_CanSm]: Fix all the BCT errors & warnings in 
*   Problems Log for ComSrv modules
*   CSCRM00766043	[CanSM4.0] Incorrect Dem event callback function forwarded to 
*   Dem from CanSM
*   CSCRM00759289	[ComStd][CanSm]: Data output declaration in BAMF
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
*   CSCRM00763481	[ComStd][CanSm] Update doors specifications for Aspice 
*   compliant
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
* $
*********************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
