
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
/* Transmit Pdu Callbacks                                                     */
/******************************************************************************/

/******************************************************************************/
/* Tx callback: Motor_01 */
/******************************************************************************/
boolean Com_TxCbk_Motor_01(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_Motor_01);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_02 */
/******************************************************************************/
boolean Com_TxCbk_Motor_02(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_Motor_02);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_03 */
/******************************************************************************/
boolean Com_TxCbk_Motor_03(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_Motor_03);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_04 */
/******************************************************************************/
boolean Com_TxCbk_Motor_04(PduIdType ComPduId, uint8* PduPtr) {

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_05 */
/******************************************************************************/
boolean Com_TxCbk_Motor_05(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_Motor_05);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_06_Multiplexed_IPDU */
/******************************************************************************/
boolean Com_TxCbk_Motor_06_Multiplexed_IPDU(PduIdType ComPduId, uint8* PduPtr) {

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_07 */
/******************************************************************************/
boolean Com_TxCbk_Motor_07(PduIdType ComPduId, uint8* PduPtr) {

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_08 */
/******************************************************************************/
boolean Com_TxCbk_Motor_08(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_Motor_08);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_09_Multiplexed_IPDU */
/******************************************************************************/
boolean Com_TxCbk_Motor_09_Multiplexed_IPDU(PduIdType ComPduId, uint8* PduPtr) {

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: Motor_Code_01 */
/******************************************************************************/
boolean Com_TxCbk_Motor_Code_01(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_Motor_Code_01);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: OBD_01 */
/******************************************************************************/
boolean Com_TxCbk_OBD_01(PduIdType ComPduId, uint8* PduPtr) {

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: TSK_01 */
/******************************************************************************/
boolean Com_TxCbk_TSK_01(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_TSK_01);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: TSK_02 */
/******************************************************************************/
boolean Com_TxCbk_TSK_02(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_TSK_02);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: TSK_03 */
/******************************************************************************/
boolean Com_TxCbk_TSK_03(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_TSK_03);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: TSK_04 */
/******************************************************************************/
boolean Com_TxCbk_TSK_04(PduIdType ComPduId, uint8* PduPtr) {

	{

		uint8 l_AliveCounter = 0;
		/* Generate alive counter */
		l_AliveCounter = rba_ComScl_GenAc_EA888_UB(
				&g_ComScl_BufferedTxAliveCounter_TSK_04);

		/* Write alive counter into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_AliveCounter, 8, 4,
				(boolean) TRUE, 8);

	}

	{

		uint8 l_Checksum = 0;

		/* Generate checksum */
		l_Checksum = rba_ComScl_GenChk_EA888_UB(PduPtr, 8, 0, 8);
		/* Write checksum into PDU buffer */
		rba_ComScl_EncodeSignalUB_V(PduPtr, l_Checksum, 0, 8, (boolean) TRUE,
				8);

	}

	PARAM_UNUSED(ComPduId);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: WBA_01_Multiplexed_IPDU */
/******************************************************************************/
boolean Com_TxCbk_WBA_01_Multiplexed_IPDU(PduIdType ComPduId, uint8* PduPtr) {

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	return TRUE;
}
/******************************************************************************/
/* Tx callback: WIV_01 */
/******************************************************************************/
boolean Com_TxCbk_WIV_01(PduIdType ComPduId, uint8* PduPtr) {

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	return TRUE;
}

