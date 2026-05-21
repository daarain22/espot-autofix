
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
#ifndef COMSCL_TXALIVECOUNTER_H
#define COMSCL_TXALIVECOUNTER_H
/* MANDATORY_INTERFACES:      */
#include "rba_Nds_CommonSettings.h"
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */
/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/*************************************************/
/* TX alive counter buffers                      */
/*************************************************/

extern uint8 g_ComScl_BufferedTxAliveCounter_Motor_01;

extern uint8 g_ComScl_BufferedTxAliveCounter_Motor_02;

extern uint8 g_ComScl_BufferedTxAliveCounter_Motor_03;

extern uint8 g_ComScl_BufferedTxAliveCounter_Motor_05;

extern uint8 g_ComScl_BufferedTxAliveCounter_Motor_08;

extern uint8 g_ComScl_BufferedTxAliveCounter_Motor_Code_01;

extern uint8 g_ComScl_BufferedTxAliveCounter_TSK_01;

extern uint8 g_ComScl_BufferedTxAliveCounter_TSK_02;

extern uint8 g_ComScl_BufferedTxAliveCounter_TSK_03;

extern uint8 g_ComScl_BufferedTxAliveCounter_TSK_04;

/* Set Transmit AliveCounter for Motor_01 */
static inline uint8 ComScl_GetTxAliveCounter_Motor_01(void) {
	return g_ComScl_BufferedTxAliveCounter_Motor_01;
}
/* Get Transmit AliveCounter of Motor_01 */
static inline void ComScl_SetTxAliveCounter_Motor_01(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_Motor_01 = value;
}

/* Set Transmit AliveCounter for Motor_02 */
static inline uint8 ComScl_GetTxAliveCounter_Motor_02(void) {
	return g_ComScl_BufferedTxAliveCounter_Motor_02;
}
/* Get Transmit AliveCounter of Motor_02 */
static inline void ComScl_SetTxAliveCounter_Motor_02(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_Motor_02 = value;
}

/* Set Transmit AliveCounter for Motor_03 */
static inline uint8 ComScl_GetTxAliveCounter_Motor_03(void) {
	return g_ComScl_BufferedTxAliveCounter_Motor_03;
}
/* Get Transmit AliveCounter of Motor_03 */
static inline void ComScl_SetTxAliveCounter_Motor_03(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_Motor_03 = value;
}

/* Set Transmit AliveCounter for Motor_05 */
static inline uint8 ComScl_GetTxAliveCounter_Motor_05(void) {
	return g_ComScl_BufferedTxAliveCounter_Motor_05;
}
/* Get Transmit AliveCounter of Motor_05 */
static inline void ComScl_SetTxAliveCounter_Motor_05(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_Motor_05 = value;
}

/* Set Transmit AliveCounter for Motor_08 */
static inline uint8 ComScl_GetTxAliveCounter_Motor_08(void) {
	return g_ComScl_BufferedTxAliveCounter_Motor_08;
}
/* Get Transmit AliveCounter of Motor_08 */
static inline void ComScl_SetTxAliveCounter_Motor_08(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_Motor_08 = value;
}

/* Set Transmit AliveCounter for Motor_Code_01 */
static inline uint8 ComScl_GetTxAliveCounter_Motor_Code_01(void) {
	return g_ComScl_BufferedTxAliveCounter_Motor_Code_01;
}
/* Get Transmit AliveCounter of Motor_Code_01 */
static inline void ComScl_SetTxAliveCounter_Motor_Code_01(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_Motor_Code_01 = value;
}

/* Set Transmit AliveCounter for TSK_01 */
static inline uint8 ComScl_GetTxAliveCounter_TSK_01(void) {
	return g_ComScl_BufferedTxAliveCounter_TSK_01;
}
/* Get Transmit AliveCounter of TSK_01 */
static inline void ComScl_SetTxAliveCounter_TSK_01(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_TSK_01 = value;
}

/* Set Transmit AliveCounter for TSK_02 */
static inline uint8 ComScl_GetTxAliveCounter_TSK_02(void) {
	return g_ComScl_BufferedTxAliveCounter_TSK_02;
}
/* Get Transmit AliveCounter of TSK_02 */
static inline void ComScl_SetTxAliveCounter_TSK_02(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_TSK_02 = value;
}

/* Set Transmit AliveCounter for TSK_03 */
static inline uint8 ComScl_GetTxAliveCounter_TSK_03(void) {
	return g_ComScl_BufferedTxAliveCounter_TSK_03;
}
/* Get Transmit AliveCounter of TSK_03 */
static inline void ComScl_SetTxAliveCounter_TSK_03(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_TSK_03 = value;
}

/* Set Transmit AliveCounter for TSK_04 */
static inline uint8 ComScl_GetTxAliveCounter_TSK_04(void) {
	return g_ComScl_BufferedTxAliveCounter_TSK_04;
}
/* Get Transmit AliveCounter of TSK_04 */
static inline void ComScl_SetTxAliveCounter_TSK_04(uint8 value) {
	g_ComScl_BufferedTxAliveCounter_TSK_04 = value;
}

/* Prototype to set all TX alive counters to a specific value */
void ComScl_SetTxAliveCounters(uint32 value);
#endif

