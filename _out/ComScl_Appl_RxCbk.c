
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
/* Alive counter signals                                                      */
/******************************************************************************/

uint8 g_ComScl_BufferedRxAliveCounter_ACC_01;

uint8 g_ComScl_BufferedRxAliveCounter_Airbag_01;

uint8 g_ComScl_BufferedRxAliveCounter_Anhaenger_01;

uint8 g_ComScl_BufferedRxAliveCounter_BEM_01;

uint8 g_ComScl_BufferedRxAliveCounter_Charisma_01;

uint8 g_ComScl_BufferedRxAliveCounter_EPB_01;

uint8 g_ComScl_BufferedRxAliveCounter_ESP_01;

uint8 g_ComScl_BufferedRxAliveCounter_ESP_02;

uint8 g_ComScl_BufferedRxAliveCounter_ESP_03;

uint8 g_ComScl_BufferedRxAliveCounter_ESP_05;

uint8 g_ComScl_BufferedRxAliveCounter_Getriebe_01;

uint8 g_ComScl_BufferedRxAliveCounter_Getriebe_02;

uint8 g_ComScl_BufferedRxAliveCounter_Getriebe_03;

uint8 g_ComScl_BufferedRxAliveCounter_Klemmen_Status_01;

uint8 g_ComScl_BufferedRxAliveCounter_LS_01;

uint8 g_ComScl_BufferedRxAliveCounter_LWI_01;

uint8 g_ComScl_BufferedRxAliveCounter_Licht_hinten_01;

uint8 g_ComScl_BufferedRxAliveCounter_SCU_01;

/****************************************************************************/
/* Rx callback: ACC_01 */
/****************************************************************************/
boolean Com_RxCbk_ACC_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ACC_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - ACC_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComACC01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComACC01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - ACC_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_ACC_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_ACC_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComACC01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComACC01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComACC01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_ACC_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Airbag_01 */
/****************************************************************************/
boolean Com_RxCbk_Airbag_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Airbag_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - Airbag_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComAIRBG01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComAIRBG01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - Airbag_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_Airbag_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Airbag_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComAIRBG01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComAIRBG01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComAIRBG01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Airbag_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Airbag_02 */
/****************************************************************************/
boolean Com_RxCbk_Airbag_02(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Airbag_02];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComAIRBG02DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Airbag_02] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Anhaenger_01 */
/****************************************************************************/
boolean Com_RxCbk_Anhaenger_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Anhaenger_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Alive counter evaluation - AAG_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_Anhaenger_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 4,
				(boolean) TRUE, 3);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Anhaenger_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComTRLR01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComTRLR01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComTRLR01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Anhaenger_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: BEM_01 */
/****************************************************************************/
boolean Com_RxCbk_BEM_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_BEM_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - BEM_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				4);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 4, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComBEM01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComBEM01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - BEM_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_BEM_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 4);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_BEM_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComBEM01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComBEM01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComBEM01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_BEM_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Charisma_01 */
/****************************************************************************/
boolean Com_RxCbk_Charisma_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Charisma_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - CHA_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComCHRSM01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComCHRSM01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - CHA_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_Charisma_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Charisma_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComCHRSM01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComCHRSM01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComCHRSM01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Charisma_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Diagnose_01 */
/****************************************************************************/
boolean Com_RxCbk_Diagnose_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Diagnose_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComDIA01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Diagnose_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: EPB_01 */
/****************************************************************************/
boolean Com_RxCbk_EPB_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_EPB_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - EPB_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComEPB01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComEPB01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - EPB_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_EPB_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_EPB_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComEPB01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComEPB01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComEPB01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_EPB_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: ESP_01 */
/****************************************************************************/
boolean Com_RxCbk_ESP_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - ESP_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComESP01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComESP01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - ESP_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_ESP_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_ESP_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComESP01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComESP01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComESP01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_ESP_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: ESP_02 */
/****************************************************************************/
boolean Com_RxCbk_ESP_02(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_02];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - ESP_02_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComESP02CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComESP02CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - ESP_02_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_ESP_02;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_ESP_02)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComESP02CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComESP02CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComESP02DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_ESP_02] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: ESP_03 */
/****************************************************************************/
boolean Com_RxCbk_ESP_03(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_03];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - ESP_03_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComESP03CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComESP03CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - ESP_03_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_ESP_03;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_ESP_03)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComESP03CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComESP03CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComESP03DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_ESP_03] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: ESP_05 */
/****************************************************************************/
boolean Com_RxCbk_ESP_05(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_05];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - ESP_05_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComESP05CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComESP05CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - ESP_05_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_ESP_05;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_ESP_05)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComESP05CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComESP05CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComESP05DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_ESP_05] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Einheiten_01 */
/****************************************************************************/
boolean Com_RxCbk_Einheiten_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Einheiten_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComEINH01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Einheiten_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Gateway_05 */
/****************************************************************************/
boolean Com_RxCbk_Gateway_05(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Gateway_05];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComGW05DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Gateway_05] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Gateway_11 */
/****************************************************************************/
boolean Com_RxCbk_Gateway_11(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Gateway_11];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComGW11DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Gateway_11] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Getriebe_01 */
/****************************************************************************/
boolean Com_RxCbk_Getriebe_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - Getriebe_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComGBX01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComGBX01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - Getriebe_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_Getriebe_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Getriebe_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComGBX01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComGBX01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComGBX01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Getriebe_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Getriebe_02 */
/****************************************************************************/
boolean Com_RxCbk_Getriebe_02(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_02];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - Getriebe_02_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComGBX02CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComGBX02CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - Getriebe_02_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_Getriebe_02;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Getriebe_02)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComGBX02CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComGBX02CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComGBX02DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Getriebe_02] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Getriebe_03 */
/****************************************************************************/
boolean Com_RxCbk_Getriebe_03(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_03];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - Getriebe_03_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComGBX03CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComGBX03CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - Getriebe_03_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_Getriebe_03;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Getriebe_03)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComGBX03CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComGBX03CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComGBX03DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Getriebe_03] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Getriebe_04 */
/****************************************************************************/
boolean Com_RxCbk_Getriebe_04(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_04];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComGBX04DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Getriebe_04] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Kessy_02 */
/****************************************************************************/
boolean Com_RxCbk_Kessy_02(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Kessy_02];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComKSY02DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Kessy_02] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Klemmen_Status_01 */
/****************************************************************************/
boolean Com_RxCbk_Klemmen_Status_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Klemmen_Status_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - Klemmen_Status_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				4);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 4, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComSTIGN01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComSTIGN01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - Klemmen_Status_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld =
				g_ComScl_BufferedRxAliveCounter_Klemmen_Status_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 4);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Klemmen_Status_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComSTIGN01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComSTIGN01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComSTIGN01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Klemmen_Status_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Klima_01 */
/****************************************************************************/
boolean Com_RxCbk_Klima_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Klima_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComAC01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Klima_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Kombi_01 */
/****************************************************************************/
boolean Com_RxCbk_Kombi_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Kombi_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComDSP01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Kombi_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Kombi_02 */
/****************************************************************************/
boolean Com_RxCbk_Kombi_02(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Kombi_02];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComDSP02DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Kombi_02] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: LS_01 */
/****************************************************************************/
boolean Com_RxCbk_LS_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_LS_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - LS_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				4);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 4, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComLS01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComLS01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - LS_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_LS_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 4);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_LS_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComLS01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComLS01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComLS01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_LS_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: LWI_01 */
/****************************************************************************/
boolean Com_RxCbk_LWI_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_LWI_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - LWI_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComLWI01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComLWI01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - LWI_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_LWI_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_LWI_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComLWI01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComLWI01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComLWI01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_LWI_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: Licht_hinten_01 */
/****************************************************************************/
boolean Com_RxCbk_Licht_hinten_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Licht_hinten_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Alive counter evaluation - Licht_hinten_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld =
				g_ComScl_BufferedRxAliveCounter_Licht_hinten_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_Licht_hinten_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComLH01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComLH01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComLH01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_Licht_hinten_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: OBD_Tankgeber_01 */
/****************************************************************************/
boolean Com_RxCbk_OBD_Tankgeber_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_OBD_Tankgeber_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComFLS01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_OBD_Tankgeber_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: SCU_01 */
/****************************************************************************/
boolean Com_RxCbk_SCU_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Initialize with TRUE -> no error per default */
	boolean l_IsPduValid_B = (boolean) TRUE;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_SCU_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	/* Checksum evaluation - SCU_01_CHK */
	{
		uint8 l_Checksum = 0;
		l_Checksum = rba_ComScl_DecodeSignal_UB(PduPtr, 0, 8, (boolean) TRUE,
				8);

		if (rba_ComScl_EvalChk_EA888_B(PduPtr, 8, 0, 8, &l_Checksum)) {
			/* Report 'no checksum error' */

			DSM_DebRepCheck(DFC_ComSCU01CS, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set checksum error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferCHK);
			/* Report 'checksum error' */

			DSM_DebRepCheck(DFC_ComSCU01CS, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;
		}
	}

	/* Alive counter evaluation - SCU_01_BZ*/
	if (l_IsPduValid_B) {
		uint8 l_AliveCounter = 0;
		uint8 l_AliveCounterOld = g_ComScl_BufferedRxAliveCounter_SCU_01;
		l_AliveCounter = rba_ComScl_DecodeSignal_UB(PduPtr, 8, 4,
				(boolean) TRUE, 8);

		if (rba_ComScl_EvalAc_EA888_B(l_AliveCounter,
				&g_ComScl_BufferedRxAliveCounter_SCU_01)) {
			/* Report 'no alive counter error' */

			DSM_DebRepCheck(DFC_ComSCU01CNT, DSM_FAULT_PERCENT_00, 0,
					(uint32) DT);
		} else {
			/* Set Alive Counter error flag */
			ComScl_SetBit(l_TransferData_Producer, C_ComSclFlag_TransferAC);

			/* Report 'alive counter error' */

			DSM_DebRepCheck(DFC_ComSCU01CNT, DSM_FAULT_PERCENT_100, 0,
					(uint32) DT);
			/* Invalidate PDU */
			l_IsPduValid_B = (boolean) FALSE;

		}
	}

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComSCU01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_SCU_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

/****************************************************************************/
/* Rx callback: STH_01 */
/****************************************************************************/
boolean Com_RxCbk_STH_01(PduIdType ComPduId, const uint8* PduPtr) {
	uint32 l_TransferData_Producer;

	/* Get transfer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_STH_01];
	/* Increment PDU RX counter */
	l_TransferData_Producer += C_ComSclVal_TransferCounterInc;
	/* Clear error flags */
	ComScl_ResBit(l_TransferData_Producer, C_ComSclMask_TransferFlags);

	PARAM_UNUSED(ComPduId);

	PARAM_UNUSED(PduPtr);

	/* Report 'no DLC error' */

	DSM_DebRepCheck(DFC_ComSTH01DLC, DSM_FAULT_PERCENT_00, 0, (uint32) DT);

	/* Update transfer data */
	g_TransferData_Producer[RxPduFlagsId_STH_01] =
			(uint8) l_TransferData_Producer;

	return TRUE;

}

