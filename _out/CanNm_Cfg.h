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




#ifndef CANNM_CFG_H
#define CANNM_CFG_H
/**
 *******************************************************************************
 * \module description
 *                      Can NM configuration header file. This file is generated
                         by CUBEC
 *
 *                      This is included by the cannm.h file. So, all the
                        parameters are exported.
 * \scope
 *******************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 ******************************************************************************
 * Defines
 ******************************************************************************
 */

/* Enable/disable the development error detection */
#define CANNM_DEV_ERROR_DETECT              STD_OFF

/* Enable/disable the function CanNm_GetVersionInfo */
#define CANNM_VERSION_INFO_API              STD_OFF

/* Enable/disable the user data support */
#define CANNM_USER_DATA_ENABLED             STD_ON

/* Enable/disable the COM user data support */
#define CANNM_COM_USER_DATA_SUPPORT         STD_OFF

/* Enable/disable the NM Coordination Sync Feature */
#define CANNM_COORD_SYNC_SUPPORT           STD_OFF

/* Enable support of Remote Sleep Indication */
#define CANNM_REMOTE_SLEEP_IND_ENABLED      STD_ON

/* Enable support of Bus Synchronization */
#define CANNM_BUS_SYNCHRONIZATION_ENABLED   STD_OFF

/* Enable/disable the node detection functionality */
#define CANNM_NODE_DETECTION_ENABLED        STD_ON

/* Enable/disable the bus load reduction mechanism */
#define CANNM_BUS_LOAD_REDUCTION_ENABLED    STD_ON

/* Enable support of source Node Identifier */
#define CANNM_NODE_ID_ENABLED               STD_ON

/* Enable support of Immediate Restart in PrepareBusSleep */
#define CANNM_IMMEDIATE_RESTART_ENABLED     STD_ON

/* Enable/disable the passive mode */
#define CANNM_PASSIVE_MODE_ENABLED          STD_OFF

/* Enable support of indication of received PDUs          */
#define CANNM_PDU_RX_INDICATION_ENABLED     STD_OFF

/* Enable support of indication of state changes */
#define CANNM_STATE_CHANGE_IND_ENABLED      STD_ON

/* Enable support of ISO i-14229 Communication Control service */
#define CANNM_COM_CONTROL_ENABLED           STD_ON

/* Enable/disable the immediate transmit confirmation */
#define CANNM_IMMEDIATE_TXCONF_ENABLED      STD_OFF

/* Enable/disable the notification that a RepeatMessageRequest bit has been received */
#define CANNM_REPEAT_MSG_IND_ENABLED        STD_OFF

/* Enable/disable Partial Networking extensions */
#define CANNM_PN_ENABLED                    STD_OFF

/* Enable/disable EIRA calculation */
#define CANNM_EIRACALC_ENABLED                    STD_OFF

/* Enable/disable ERA calculation */
#define CANNM_ERACALC_ENABLED                    STD_OFF

/* Defines the number of CanNm channels */
#define CANNM_NUMBER_OF_CHANNELS            1

/* Length, in bytes, of the Pn Information in User Data */
#define CANNM_PN_INFOLENGTH                    0

/* Number of PN's relevent: Useful for EIRA and ERA calculation */
#define CANNM_NUMBER_OF_PNS                    0

/* Offset of the PN request information in the NM message */
#define CANNM_PN_INFO_OFFSET                    0

#if (CANNM_EIRACALC_ENABLED != STD_OFF)
#define CANNM_PNEIRA_RXPDU_ID                    0
#endif

#if (CANNM_ERACALC_ENABLED != STD_OFF)
/* Number of CanNm channels with ERA enabled */
#define CANNM_NUMBER_OF_ERA_CHANNELS            0

/* Size of the ERA array */
#define CANNM_ERA_ARRAYSIZE                        (CANNM_PN_INFOLENGTH * CANNM_NUMBER_OF_ERA_CHANNELS)
#endif

/* Macro used by EcuM to initialize CanNm module */
#define CanNm_Config CanNm_ConfigData_cs


/* Macros to hold DEM Event Parameter Ids  */

#define CANNM_NETWORK_TIMEOUT                  STD_OFF

#define CANNM_INIT_FAILED                    STD_OFF

#define CANNM_CANIF_TRANSMIT_ERROR          STD_OFF

/* Macros for Symbolic Name Reference */


/* Defines the scheduling raster in micro-seconds for all channels*/
#define CANNM_MAINFUNCTION_PERIOD       10000


/* Size of the Mapping Table based on the maximum value of ChannelID refered by CanNm in ComM */
#define CANNM_MAPPING_TABLE_SIZE            (1)


/* Macro which receives ComM Network Handle and returns the matching CanNm Network Handle */
#define CANNM_GET_HANDLE(nmChannelHandle)     (nmChannelHandle) 
/*
 *******************************************************************************
 * Type definitions
 *******************************************************************************
 */

/*
 *******************************************************************************
 * Extern declarations
 *******************************************************************************
 */

/*
 *******************************************************************************
 * Prototypes
 *******************************************************************************
 */


#endif /* CANNM_CFG_H */

