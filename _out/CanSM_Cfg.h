
   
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
 * $Generator__: CanSM / AR40.18.0.1;0           Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1             Tool Version
 * $Model______: 2.3.0.4                ECU Parameter Definition Version
 *

 </VersionHead>*/

#ifndef CANSM_CFG_H
#define CANSM_CFG_H
   
   
/*
 ***************************************************************************************************
 * Protected  Includes
 ***************************************************************************************************
 */
   

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Start :All the Defines extracted from the Configuration Files comes here */

    
       
/************* START : GLOBAL CANSM CONFIGURATION ********************/

/*Development Error ON or OFF*/
#define CANSM_DEV_ERROR_DETECT                              (STD_OFF)

/*Version Info API enabled or not*/
#define CANSM_VERSION_INFO_API                              (STD_OFF)

/* Main Function Cycle time in seconds */
#define CANSM_MAINFUNCTION_CYCLE_TIME                   0.01

/*Enable/Disable Baudrate APIs*/
#define CANSM_CHANGE_BAUDRATE_API                        STD_OFF

/*Enable/Disable CanSM_SetBaudrate API*/
#define CANSM_SET_BAUDRATE_API                          STD_OFF

/*CanSMBorTxConfirmation enabled or not  */
#define CANSM_BOR_TXCONFIRMATION                        STD_ON

/*Number of config sets in CanIf*/
#define CANSM_NUM_CFGSETS_IN_CANIF                        1

/*CanSM variant info*/
#define CANSM_VARIANT_INFO                                1
/************* END : GLOBAL CANSM CONFIGURATION ************************/


    

    
/************* START : CanSM CLUSTER CONFIGURATION **********************/

/*Number of CANSM Networks configured*/
#define CANSM_NUM_CAN_NETWORKS    2u


/*Number of CAN Controllers configured*/
#define CANSM_NUM_CAN_CONTROLLERS  2u


/* Maximum number of mode request repetitions */
#define CANSM_MODEREQ_MAX                100u

/* Time for repeat mode change requests in counts*/
#define CANSM_MODEREQ_REPEAT_TIME        10u

    

/*CANSM DEM bus-off Report enabled/disabled*/
#define CANSM_DEM_BUSOFF_REPORT       STD_OFF




/* PN support */
#define CANSM_PN_SUPPORT_CONFIGD             STD_OFF



/* Startup with CANSM_BSM_S_PRE_NOCOM disabled */
#define CANSM_STARTUP_NO_PRENOCOM_CONFIGD           STD_OFF


/*Transceiver configured for a network*/
#define CANSM_TRCVID_REFERD \
TRUE,\
TRUE

/* PN support for a network*/
#define CANSM_PN_SUPPORT \
FALSE,\
FALSE


#define CANSM_NETWORK_CONF \
/*                                               BorTimeL1    BorTimeL2        BorTimeTxEnsured   Trcv_Handle   ControllerStartIndx     ControllerEndIndx   BorCounter_L1_L2            ComMChannelId                  TxConfirmation  */\
{              10u,         50u,         50u,                0,                0,                        0,                            10,                            0                        ,    STD_ON },\
{              10u,         50u,         50u,                1,                1,                        1,                            10,                            1                        ,    STD_ON }






#define CANSM_CONTROLLER_CONF \
/* NetworkIdx */\
0,\
1








/************* END: CanSM CLUSTER CONFIGURATION ***********************/

/* End : All the Defines extracted from the Configuration Files comes here  */

/* CANSM_CFG_H*/
#endif
