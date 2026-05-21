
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

#include "CanIf.h"
#include "CanIf_Cfg.h"

#include "ComScl_Appl_Flags.h"
#include "ComScl_Appl_Macros.h"

#include "rba_Nds_CommonSettings.h"

/* Callback for DLC error notification */
CanIf_DlcErrorReturnType ComScl_Appl_DlcErrorNotification(PduIdType CanRxPduId,
		uint8 CanDlc) {
	CanIf_DlcErrorReturnType l_returnValue;
	l_returnValue = CANIF_DLC_OK;

	PARAM_UNUSED (CanDlc)

	switch (CanRxPduId) {

	/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ACC_01_RX: /* ACC_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComACC01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Airbag_01_RX: /* Airbag_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComAIRBG01DLC, DSM_FAULT_PERCENT_100, 0,
				(uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Airbag_02_RX: /* Airbag_02 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComAIRBG02DLC, DSM_FAULT_PERCENT_100, 0,
				(uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Anhaenger_01_RX: /* Anhaenger_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComTRLR01DLC, DSM_FAULT_PERCENT_100, 0,
				(uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_BEM_01_RX: /* BEM_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComBEM01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Charisma_01_RX: /* Charisma_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComCHRSM01DLC, DSM_FAULT_PERCENT_100, 0,
				(uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Diagnose_01_RX: /* Diagnose_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComDIA01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_EPB_01_RX: /* EPB_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComEPB01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_01_RX: /* ESP_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComESP01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_02_RX: /* ESP_02 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComESP02DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_03_RX: /* ESP_03 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComESP03DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_ESP_05_RX: /* ESP_05 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComESP05DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Einheiten_01_RX: /* Einheiten_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComEINH01DLC, DSM_FAULT_PERCENT_100, 0,
				(uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Gateway_05_RX: /* Gateway_05 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComGW05DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Gateway_11_RX: /* Gateway_11 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComGW11DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_01_RX: /* Getriebe_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComGBX01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_02_RX: /* Getriebe_02 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComGBX02DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_03_RX: /* Getriebe_03 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComGBX03DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Getriebe_04_RX: /* Getriebe_04 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComGBX04DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kessy_02_RX: /* Kessy_02 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComKSY02DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Klemmen_Status_01_RX: /* Klemmen_Status_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComSTIGN01DLC, DSM_FAULT_PERCENT_100, 0,
				(uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Klima_01_RX: /* Klima_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComAC01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kombi_01_RX: /* Kombi_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComDSP01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Kombi_02_RX: /* Kombi_02 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComDSP02DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_LS_01_RX: /* LS_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComLS01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LS_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_LWI_01_RX: /* LWI_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComLWI01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_Licht_hinten_01_RX: /* Licht_hinten_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComLH01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_OBD_Tankgeber_01_RX: /* OBD_Tankgeber_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComFLS01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_SCU_01_RX: /* SCU_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComSCU01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}
		/******************************************************************************/
	case CanIfConf_CanIfRxPduCfg_CanIfRxPduCfg_STH_01_RX: /* STH_01 */
	{

		/* Report 'Dlc error' */

		DSM_DebRepCheck(DFC_ComSTH01DLC, DSM_FAULT_PERCENT_100, 0, (uint32) DT);

		/* Set DLC error, DLCErrNoTO and RxOnceUnEval flag for the PDU */
		ComScl_SetBit(g_ComScl_RxPduFlags[RxPduFlagsId_STH_01],
				(C_ComSclFlag_DLC | C_ComSclFlag_RxOnceUnEval
						| C_ComSclFlag_DLCErrNoTO));

		l_returnValue = CANIF_DLC_E_FAILED;
		break;
	}

		/******************************************************************************/
	default: {
		l_returnValue = CANIF_DLC_OK;
		break;
	}
	}

	return l_returnValue;
}

