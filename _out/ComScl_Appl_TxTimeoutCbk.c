
/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */
/*<VersionHead>
 * This File is generated using BCT Tool (automatically filled in) as listed below.
 *
 * $Generator__: rba_ComScl / AR40.16.0.0 	Module Package Version
 * $Editor_____: Editor version can not be generated! 		Tool Version
 * $Model______: 1.0.0.0 					ECU Parameter Definition Version
 *
 </VersionHead>*/
/* MANDATORY_INTERFACES:      */
#include "rba_Nds_CommonSettings.h"
#include "ComScl_Appl_Macros.h"
#include "ComScl_Appl_Flags.h"
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */
#include "Com.h"
/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */
/******************************************************************************/
/* Deadline callback: Motor_01 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_01(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_01;

}
/******************************************************************************/
/* Deadline callback: Motor_02 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_02(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_02;

}
/******************************************************************************/
/* Deadline callback: Motor_03 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_03(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_03;

}
/******************************************************************************/
/* Deadline callback: Motor_04 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_04(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_04;

}
/******************************************************************************/
/* Deadline callback: Motor_05 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_05(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_05;

}
/******************************************************************************/
/* Deadline callback: Motor_06_Multiplexed_IPDU */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_06_Multiplexed_IPDU(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_06_Multiplexed_IPDU;

}
/******************************************************************************/
/* Deadline callback: Motor_07 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_07(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_07;

}
/******************************************************************************/
/* Deadline callback: Motor_08 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_08(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_08;

}
/******************************************************************************/
/* Deadline callback: Motor_09_Multiplexed_IPDU */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_09_Multiplexed_IPDU(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_09_Multiplexed_IPDU;

}
/******************************************************************************/
/* Deadline callback: Motor_Code_01 */
/******************************************************************************/
void Com_TxTimeoutCbk_Motor_Code_01(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_Motor_Code_01;

}
/******************************************************************************/
/* Deadline callback: OBD_01 */
/******************************************************************************/
void Com_TxTimeoutCbk_OBD_01(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_OBD_01;

}
/******************************************************************************/
/* Deadline callback: TSK_01 */
/******************************************************************************/
void Com_TxTimeoutCbk_TSK_01(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_TSK_01;

}
/******************************************************************************/
/* Deadline callback: TSK_02 */
/******************************************************************************/
void Com_TxTimeoutCbk_TSK_02(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_TSK_02;

}
/******************************************************************************/
/* Deadline callback: TSK_03 */
/******************************************************************************/
void Com_TxTimeoutCbk_TSK_03(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_TSK_03;

}
/******************************************************************************/
/* Deadline callback: TSK_04 */
/******************************************************************************/
void Com_TxTimeoutCbk_TSK_04(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_TSK_04;

}
/******************************************************************************/
/* Deadline callback: WBA_01_Multiplexed_IPDU */
/******************************************************************************/
void Com_TxTimeoutCbk_WBA_01_Multiplexed_IPDU(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_WBA_01_Multiplexed_IPDU;

}
/******************************************************************************/
/* Deadline callback: WIV_01 */
/******************************************************************************/
void Com_TxTimeoutCbk_WIV_01(void) {
	/* Set timeout flag */
	ComScl_SetTxPduTimeoutError_WIV_01;

}

