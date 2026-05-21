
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
 * $Generator__: AR40_COMMON.18.0.1;0		Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1	Tool Version
 * $Model______: 2.0.2.1					ECU Parameter Definition Version
 *
 </VersionHead>*/


#ifndef  CAN_CFG_H
#define  CAN_CFG_H

/**************************************************************************/
/*                            Include Section                             */
/**************************************************************************/

/*
 **************************************************************************
 * Defines
 **************************************************************************
 */
#define CAN_TC29X_DEV4_B_STEP					1
/* Select the controller */
#define	CAN_CPUTYPE		CAN_TC29X_DEV4_B_STEP

/* Type of Can_HwHandleType, uint8 / uint16 */
#define CAN_HW_HANDLE_TYPE 			 uint16


/* Size of CanId */
typedef uint16 Can_IdType;
typedef uint16 Can_AcceptanceMask;



/* Value for Polling */
#define CAN_AR_POLLING					(0UL)
/* Value for Interrupt */
#define CAN_AR_INTERRUPT				(1UL)
/* Value for WakeUp OFF */
#define WAKEUP_OFF						(2UL)
/* CAN Standard Identifier(11 bits) */
#define CAN_STD							(0U)
/* CAN Extended Identifier(29 bits) */
#define CAN_XTD							(1U)

/* CC Specific: Enable the development error detection and notification mechanism always for DNCSIM */
/* Enable/Disable the development error detection and notification mechanism */
#ifndef CAN_DEV_ERROR_DETECT
#define CAN_DEV_ERROR_DETECT			STD_ON
#endif

/* Enable/Disable the use of Extended CAN identifiers */
#define CAN_EXTENDED_ID					STD_OFF

/* Enable/Disable Version Info Api */
#define CAN_VERSION_INFO_API			STD_ON

/* define Can_EnableControllerInterrupts() and Can_DisableControllerInterrupts() functions */
#define CAN_USE_CTRL_INTERRUPTS			STD_ON

/* This parameter defines whether Can Lite configuration is required(TRUE) or not(FALSE). */
/* By setting this to true, a non AUTOSAR CAN driver is enabled. This new driver has reduced code size. */
#define CANDRV_LITE_CONFIGURATION		STD_OFF

/* Enable/Disable the Diagnostics Event Manager error notification mechanism */
#define CAN_DPRAM_CHECK					STD_OFF

/*Maximum nodes present among different configurations*/
#define CAN_MAX_NODES                   2

/*Maximum handles among different configurations*/
#define CAN_MAX_HANDLES                 60

/*Maximum Tx Handles among different configurations*/
#define CAN_MAX_TX_HANDLES              22

/*Maximum Rx Handles among different configurations*/
#define CAN_MAX_RX_HANDLES              38



/* Number of handles configured on a particular node */
#define CAN_NUM_HANDLES_Can_PT_CAN_0			58
#define CAN_NUM_HANDLES_Can_APPL_CAN_0			2


/* Select POLLING/INTERRUPT mode for Transmit monitoring */
#define CAN_TX_PROCESSING				CAN_AR_POLLING

/* Select POLLING/INTERRUPT mode for Reception monitoring */
#define CAN_RX_PROCESSING				CAN_AR_POLLING

/* Set POLLING mode for BusOff monitoring */
#define CAN_BUSOFF_PROCESSING			CAN_AR_POLLING

/* Enable/Disable Error Passive monitoring */
#define CAN_ERRORPASSIVE_SUPPORT		STD_OFF


#define CAN_NUM_HANDLES_0               60

#define CAN_NUM_NODES_0                 2

#define CAN_NUMBAUDRATE_CONFIG_0        2


#define CAN_SET_BAUDRATE_API            STD_OFF

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*Can_RegType typedefined as uint32 since the register size being accessed are of 32 bits size registers*/
typedef uint32 Can_RegType;

/* Reference to the DEM event mapped using CAN_E_TIME_OUT */
#ifndef CAN_E_TIME_OUT
#define CAN_E_TIME_OUT          DemConf_DemEventParameter_CAN_E_TIMEOUT
#endif /* CAN_E_TIME_OUT */

/* Generate FDR register value */
#define CAN_FDR_STEP							0x3FEUL

/* Generate Divider mode for FDR register */
#define CAN_FDR_DM								0x1UL

/* Select the Can clock
0x0 No clock supplied
0x1 fCLC
0x2 Oscillator Clock
0x4 E-Ray PLL clock
*/
#define CAN_CLK									0x4UL

#define RBA_CAN_MCAN_SUPPORT                    1

#define RBA_CAN_MCANR_SUPPORT                   2

#define RBA_CAN_MCAN                            RBA_CAN_MCAN_SUPPORT



#define RBA_MCAN_NUM_MAXBUFFERS                 60


#define RBA_CAN_FDCAN                           STD_OFF

/* Enable/Disable BaudRate change during run time*/
#define CAN_CHANGE_BAUDRATE_API         STD_OFF

/* Wakeup monitoring is not supported */
#define CAN_WAKEUP_PROCESSING            WAKEUP_OFF

/* Can Calibration support*/
#define CAN_CALIBRATION			STD_ON

/* Can Node Calibration for Can Frames support*/
#define CAN_NODE_CALIBRATION         STD_OFF

/*INTERRUPT mode used for any Transmit monitoring */
#define CAN_TX_INTERRUPT               STD_ON

/*INTERRUPT mode used for any Reception monitoring */
#define CAN_RX_INTERRUPT               STD_ON


#define CanConfigSet  Can_DriverConfiguration_acst[0]



#define Can_Config CanConfigSet





/* Can Hardware handles */
typedef enum
{
	NMH_Motor,
	CanHwObject_Motor_Code_01_TX_0,
	CanHwObject_Motor_08_TX_1,
	CanHwObject_Motor_04_TX_2,
	CanHwObject_Motor_05_TX_3,
	CanHwObject_WIV_01_TX_4,
	CanHwObject_Motor_01_TX_5,
	CanHwObject_Motor_07_TX_6,
	CanHwObject_Motor_03_TX_7,
	CanHwObject_TSK_03_TX_8,
	CanHwObject_TSK_04_TX_9,
	CanHwObject_Motor_09_TX_10,
	CanHwObject_Motor_06_TX_11,
	CanHwObject_Motor_02_TX_12,
	CanHwObject_WBA_01_TX_13,
	CanHwObject_OBD_01_TX_14,
	CanHwObject_TSK_02_TX_15,
	CanHwObject_TSK_01_TX_16,
	OBD_ON_CAN_Tx_0x7E8,
	UDS_ON_CAN_Tx_0x612,
	XcpTx_Var_APPL,
	XcpTx_Var_PT,
	NMH_Rx_frames,
	CanHwObject_ESP_05_RX_0,
	CanHwObject_LWI_01_RX_1,
	CanHwObject_EPB_01_RX_2,
	CanHwObject_SCU_01_RX_3,
	CanHwObject_STH_01_RX_4,
	CanHwObject_Airbag_02_RX_5,
	CanHwObject_Klemmen_Status_01_RX_6,
	CanHwObject_Gateway_05_RX_7,
	CanHwObject_Einheiten_01_RX_8,
	CanHwObject_Gateway_11_RX_9,
	CanHwObject_Getriebe_04_RX_10,
	CanHwObject_Airbag_01_RX_11,
	CanHwObject_Getriebe_02_RX_12,
	CanHwObject_LS_01_RX_13,
	CanHwObject_Getriebe_01_RX_14,
	CanHwObject_ACC_01_RX_15,
	CanHwObject_Klima_01_RX_16,
	CanHwObject_Licht_hinten_01_RX_17,
	CanHwObject_Kessy_02_RX_18,
	CanHwObject_BEM_01_RX_19,
	CanHwObject_Kombi_01_RX_20,
	CanHwObject_Kombi_02_RX_21,
	CanHwObject_Diagnose_01_RX_22,
	CanHwObject_Getriebe_03_RX_23,
	CanHwObject_ESP_02_RX_24,
	CanHwObject_Anhaenger_01_RX_25,
	CanHwObject_ESP_03_RX_26,
	CanHwObject_OBD_Tankgeber_01_RX_27,
	CanHwObject_ESP_01_RX_28,
	CanHwObject_Charisma_01_RX_29,
	OBD_ON_CAN_Rx_0x7DF,
	OBD_ON_CAN_Rx_0x7E0,
	UDS_ON_CAN_Rx_0x6F1,
	UDS_ON_CAN_Rx_0x6F4,
	UDS_ON_CAN_Rx_0x441,
	XcpRx_Cmd_APPL,
	XcpRx_Cmd_PT
}Can_HardwareHndleType_ten_0;



/* Can Nodes */
typedef enum
{
		Can_PT_CAN_0=0 ,
		Can_APPL_CAN_0=1 
}Can_NodeType_ten_0;


#endif

