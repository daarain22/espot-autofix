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
 * $Generator__: CanNm / AR40.18.0.0                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.3.0.4          	  ECU Parameter Definition Version
 *

 </VersionHead>*/

 /*
 ******************************************************************************
 * Includes
 ******************************************************************************
 */
#include "CanNm_Priv.h"

#if defined(BSWSIM)
//Override the CONST definition -> change it to VAR, for testing purpose
#define CONST(type, memclass) type
#endif

/* Configuration structure of CanNm channels*/
#define CANNM_START_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"
CONST(CanNm_ConfigType, CANNM_CONST) CanNm_ConfigData_cs[CANNM_NUMBER_OF_CHANNELS] =
{
/*CanNmChannelConfig_CY327*/
    {
        320000,   /* Message cycle time         */
        50000, /* Message cycle offset time  */
        960000,  /* Message timeout time       */
        200000,    /* Message reduced time       */
        0,   /* Immediate Nm transmission cycle time         */
        1920000,    /* Network Timeout for NM-Messages       */
        3200000,    /* Timeout for Repeat Message State       */
        1000,    /* Timeout for Remote Sleep Indication       */
        1500000,    /* Timeout for bus calm down phase       */
        0,   /* CanIf transmit PDU Id      */
#if (CANNM_COM_USER_DATA_SUPPORT != STD_OFF)
        0,     /* PduR Handle Id for TxConfirmation   */
#endif
        0,   /* Handle of the ComM channel     */
        8,   /* Pdu Length   */
        CANNM_PDU_BYTE_0,  /* Node Id Position     */
        CANNM_PDU_BYTE_1,  /* Control Bit Vector position      */
        0x0, /* CanNm Node Id              */
        6,  /* User Data Length     */
        0,    /* number of Immediate Nm Pdus     */
#if (CANNM_ERACALC_ENABLED != STD_OFF)
        0,                                    /* Pdu id of ERA referred pdu in Com */
        0,                                        /* channel index of the channel in ERA array */
        FALSE,                /* ERA status for each channel */
#endif
        TRUE,    /* Configure whether channel has to be initialized */
        TRUE,    /* Enable/Disable bus load reduction */
#if (CANNM_PN_ENABLED != STD_OFF)
        FALSE,            /* PN enabled for the channel ? */
        FALSE,        /* Keep awake on any message */
        FALSE,        /* Enable/Disable pn multiple network request handle */
#endif
        FALSE         /* Enables/Disables the handling of the Active Wakeup Bit */
    }
};
#define CANNM_STOP_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"

#if defined(BSWSIM)
/* Change the definition back to CONST */
#define CONST(type, memclass) const type
#endif


/* Data structure to hold RAM variables */
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
VAR(CanNm_RamType, CANNM_VAR) CanNm_RamData_s[CANNM_NUMBER_OF_CHANNELS];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"

#if (CANNM_EIRACALC_ENABLED != STD_OFF)
/* Timer for each PN*/
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
VAR(CanNm_TimerType, CANNM_VAR) CanNm_PNTimer_au32[CANNM_NUMBER_OF_PNS];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
#define CANNM_START_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"
VAR(uint8,CANNM_VAR) CanNM_EIRAGlobalStatus_au8[CANNM_PN_INFOLENGTH];
VAR(uint8,CANNM_VAR) CanNM_EIRACurrentStatus_au8[CANNM_PN_INFOLENGTH];
#define CANNM_STOP_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"
#endif

#if (CANNM_ERACALC_ENABLED != STD_OFF)
/* Timer for each PN across the channels for ERA calculation*/
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
VAR(CanNm_TimerType, CANNM_VAR) CanNm_PNTimer_ERA_au32[CANNM_NUMBER_OF_PNS * CANNM_NUMBER_OF_ERA_CHANNELS];
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
#define CANNM_START_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"
VAR(uint8,CANNM_VAR) CanNM_ERAGlobalStatus_au8[CANNM_ERA_ARRAYSIZE];
VAR(uint8,CANNM_VAR) CanNM_ERACurrentStatus_au8[CANNM_ERA_ARRAYSIZE];
#define CANNM_STOP_SEC_VAR_CLEARED_8
#include "CanNm_MemMap.h"
#endif

/* Pointer to hold global configuration structure , used in the module sources */
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"
P2CONST(CanNm_GlobalConfigType,CANNM_VAR,CANNM_APPL_CONST) CanNm_GlobalConfigData_pcs;
#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "CanNm_MemMap.h"





/* CanNm global configuration structure */
#define CANNM_START_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"
CONST(CanNm_GlobalConfigType, CANNM_CONST) CanNm_GlobalConfigData_cs =
{

    NULL_PTR
#if (CANNM_PN_ENABLED != STD_OFF)
        ,CanNm_PnFilterMask
#endif
#if (CANNM_EIRACALC_ENABLED != STD_OFF)|| (CANNM_ERACALC_ENABLED != STD_OFF)
        ,CanNm_PNInfoTable
        ,0
#endif
};
#define CANNM_STOP_SEC_CONST_UNSPECIFIED
#include "CanNm_MemMap.h"



