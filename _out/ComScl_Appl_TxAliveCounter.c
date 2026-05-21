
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
#include "ComScl_Appl_TxAliveCounter.h"
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */
/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/******************************************************************************/
/* Alive counter signals                                                      */
/******************************************************************************/

uint8 g_ComScl_BufferedTxAliveCounter_Motor_01;

uint8 g_ComScl_BufferedTxAliveCounter_Motor_02;

uint8 g_ComScl_BufferedTxAliveCounter_Motor_03;

uint8 g_ComScl_BufferedTxAliveCounter_Motor_05;

uint8 g_ComScl_BufferedTxAliveCounter_Motor_08;

uint8 g_ComScl_BufferedTxAliveCounter_Motor_Code_01;

uint8 g_ComScl_BufferedTxAliveCounter_TSK_01;

uint8 g_ComScl_BufferedTxAliveCounter_TSK_02;

uint8 g_ComScl_BufferedTxAliveCounter_TSK_03;

uint8 g_ComScl_BufferedTxAliveCounter_TSK_04;

/*************************************************/
/* Set all TX alive counters to a specific value */
/*************************************************/
void ComScl_SetTxAliveCounters(uint32 value) {

	g_ComScl_BufferedTxAliveCounter_Motor_01 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_Motor_02 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_Motor_03 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_Motor_05 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_Motor_08 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_Motor_Code_01 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_TSK_01 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_TSK_02 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_TSK_03 = (uint8) value;

	g_ComScl_BufferedTxAliveCounter_TSK_04 = (uint8) value;

}

