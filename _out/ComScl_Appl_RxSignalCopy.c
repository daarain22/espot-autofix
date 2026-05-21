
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
#include "ComScl_Appl_RawSignals.h"
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */
#include "Com.h"

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/******************************************************************************/
/******************************************************************************/
/******************************************************************************/

void ComScl_Appl_Rx_Proc_10ms_RxCpy(void) {

	uint32 l_TransferData_Producer;

	/*-----------------------------------------------------------------------*/
	/* PDU name: ACC_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ACC_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_ACC_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_ACC_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_ACC_01_BZ,
					(void*) (&rba_ComScl_RawSignal_ACC_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_ACC_01_CHK,
					(void*) (&rba_ComScl_RawSignal_ACC_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_ACC_Anhalten,
					(void*) (&rba_ComScl_RawSignal_ACC_Anhalten_u8));

			Com_ReceiveSignal(ComSignal_ACC_Dynamik,
					(void*) (&rba_ComScl_RawSignal_ACC_Dynamik_u8));

			Com_ReceiveSignal(ComSignal_ACC_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_ACC_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_ACC_Minimale_Bremsung,
					(void*) (&rba_ComScl_RawSignal_ACC_Minimale_Bremsung_u8));

			Com_ReceiveSignal(ComSignal_ACC_Sollbeschleunigung,
					(void*) (&rba_ComScl_RawSignal_ACC_Sollbeschleunigung_u16));

			Com_ReceiveSignal(ComSignal_ACC_Status_ACC,
					(void*) (&rba_ComScl_RawSignal_ACC_Status_ACC_u8));

			Com_ReceiveSignal(ComSignal_ACC_neg_Sollbeschl_Grad,
					(void*) (&rba_ComScl_RawSignal_ACC_neg_Sollbeschl_Grad_u8));

			Com_ReceiveSignal(ComSignal_ACC_pos_Sollbeschl_Grad,
					(void*) (&rba_ComScl_RawSignal_ACC_pos_Sollbeschl_Grad_u8));

			Com_ReceiveSignal(ComSignal_ACC_zul_Regelabw_oben,
					(void*) (&rba_ComScl_RawSignal_ACC_zul_Regelabw_oben_u8));

			Com_ReceiveSignal(ComSignal_ACC_zul_Regelabw_unten,
					(void*) (&rba_ComScl_RawSignal_ACC_zul_Regelabw_unten_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_ACC_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_ACC_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_ACC_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_ACC_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Airbag_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Airbag_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Airbag_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Airbag_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_AB_Anzeige_Fussg,
					(void*) (&rba_ComScl_RawSignal_AB_Anzeige_Fussg_u8));

			Com_ReceiveSignal(ComSignal_AB_Crash_Int,
					(void*) (&rba_ComScl_RawSignal_AB_Crash_Int_u8));

			Com_ReceiveSignal(ComSignal_AB_Deaktiviert,
					(void*) (&rba_ComScl_RawSignal_AB_Deaktiviert_u8));

			Com_ReceiveSignal(ComSignal_AB_Diagnose,
					(void*) (&rba_ComScl_RawSignal_AB_Diagnose_u8));

			Com_ReceiveSignal(ComSignal_AB_Erh_Auf_VB,
					(void*) (&rba_ComScl_RawSignal_AB_Erh_Auf_VB_u8));

			Com_ReceiveSignal(ComSignal_AB_Front_Crash,
					(void*) (&rba_ComScl_RawSignal_AB_Front_Crash_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtwarn_VB,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtwarn_VB_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtwarn_VF,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtwarn_VF_u8));

			Com_ReceiveSignal(ComSignal_AB_Heck_Crash,
					(void*) (&rba_ComScl_RawSignal_AB_Heck_Crash_u8));

			Com_ReceiveSignal(ComSignal_AB_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_AB_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_AB_Lampe,
					(void*) (&rba_ComScl_RawSignal_AB_Lampe_u8));

			Com_ReceiveSignal(ComSignal_AB_PAO_Leuchte_Anf,
					(void*) (&rba_ComScl_RawSignal_AB_PAO_Leuchte_Anf_u8));

			Com_ReceiveSignal(ComSignal_AB_RGS_Anst,
					(void*) (&rba_ComScl_RawSignal_AB_RGS_Anst_u8));

			Com_ReceiveSignal(ComSignal_AB_Rollover_Crash,
					(void*) (&rba_ComScl_RawSignal_AB_Rollover_Crash_u8));

			Com_ReceiveSignal(ComSignal_AB_SB_Crash,
					(void*) (&rba_ComScl_RawSignal_AB_SB_Crash_u8));

			Com_ReceiveSignal(ComSignal_AB_SF_Crash,
					(void*) (&rba_ComScl_RawSignal_AB_SF_Crash_u8));

			Com_ReceiveSignal(ComSignal_AB_Stellgliedtest,
					(void*) (&rba_ComScl_RawSignal_AB_Stellgliedtest_u8));

			Com_ReceiveSignal(ComSignal_AB_Systemfehler,
					(void*) (&rba_ComScl_RawSignal_AB_Systemfehler_u8));

			Com_ReceiveSignal(ComSignal_AB_Texte_AKS,
					(void*) (&rba_ComScl_RawSignal_AB_Texte_AKS_u8));

			Com_ReceiveSignal(ComSignal_AB_VB_deaktiviert,
					(void*) (&rba_ComScl_RawSignal_AB_VB_deaktiviert_u8));

			Com_ReceiveSignal(ComSignal_Airbag_01_BZ,
					(void*) (&rba_ComScl_RawSignal_Airbag_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_Airbag_01_CHK,
					(void*) (&rba_ComScl_RawSignal_Airbag_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_void_Byte_01,
					(void*) (&rba_ComScl_RawSignal_void_Byte_01_u8));

			Com_ReceiveSignal(ComSignal_void_Byte_02,
					(void*) (&rba_ComScl_RawSignal_void_Byte_02_u8));

			Com_ReceiveSignal(ComSignal_void_Byte_03,
					(void*) (&rba_ComScl_RawSignal_void_Byte_03_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Airbag_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Airbag_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Airbag_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Airbag_02 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Airbag_02];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Airbag_02]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Airbag_02];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_AB_Belegung_VB,
					(void*) (&rba_ComScl_RawSignal_AB_Belegung_VB_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_BF,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_BF_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_FA,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_FA_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_Reihe2_BF,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_Reihe2_BF_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_Reihe2_FA,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_Reihe2_FA_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_Reihe2_MI,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_Reihe2_MI_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_Reihe3_BF,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_Reihe3_BF_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_Reihe3_FA,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_Reihe3_FA_u8));

			Com_ReceiveSignal(ComSignal_AB_Gurtschloss_Reihe3_MI,
					(void*) (&rba_ComScl_RawSignal_AB_Gurtschloss_Reihe3_MI_u8));

			Com_ReceiveSignal(ComSignal_AB_Sitzpos_Sens_BF,
					(void*) (&rba_ComScl_RawSignal_AB_Sitzpos_Sens_BF_u8));

			Com_ReceiveSignal(ComSignal_AB_Sitzpos_Sens_FA,
					(void*) (&rba_ComScl_RawSignal_AB_Sitzpos_Sens_FA_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Airbag_02])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Airbag_02] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Airbag_02] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Airbag_02;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Anhaenger_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Anhaenger_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Anhaenger_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Anhaenger_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_AAG_AVS_Fehler,
					(void*) (&rba_ComScl_RawSignal_AAG_AVS_Fehler_u8));

			Com_ReceiveSignal(ComSignal_AAG_AVS_Stati,
					(void*) (&rba_ComScl_RawSignal_AAG_AVS_Stati_u8));

			Com_ReceiveSignal(ComSignal_AAG_Anhaenger_abgesteckt,
					(void*) (&rba_ComScl_RawSignal_AAG_Anhaenger_abgesteckt_u8));

			Com_ReceiveSignal(ComSignal_AAG_Anhaenger_erkannt,
					(void*) (&rba_ComScl_RawSignal_AAG_Anhaenger_erkannt_u8));

			Com_ReceiveSignal(ComSignal_AAG_BZ,
					(void*) (&rba_ComScl_RawSignal_AAG_BZ_u8));

			Com_ReceiveSignal(ComSignal_AAG_Blinker_HL_def,
					(void*) (&rba_ComScl_RawSignal_AAG_Blinker_HL_def_u8));

			Com_ReceiveSignal(ComSignal_AAG_Blinker_HR_def,
					(void*) (&rba_ComScl_RawSignal_AAG_Blinker_HR_def_u8));

			Com_ReceiveSignal(ComSignal_AAG_Blinker_H_aktiv,
					(void*) (&rba_ComScl_RawSignal_AAG_Blinker_H_aktiv_u8));

			Com_ReceiveSignal(ComSignal_AAG_Bremsl_durch_ECD,
					(void*) (&rba_ComScl_RawSignal_AAG_Bremsl_durch_ECD_u8));

			Com_ReceiveSignal(ComSignal_AAG_Bremslicht_H_def,
					(void*) (&rba_ComScl_RawSignal_AAG_Bremslicht_H_def_u8));

			Com_ReceiveSignal(ComSignal_AAG_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_AAG_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_AAG_NSL_aktiv,
					(void*) (&rba_ComScl_RawSignal_AAG_NSL_aktiv_u8));

			Com_ReceiveSignal(ComSignal_AAG_Schlusslicht_HL_def,
					(void*) (&rba_ComScl_RawSignal_AAG_Schlusslicht_HL_def_u8));

			Com_ReceiveSignal(ComSignal_AAG_Schlusslicht_HR_def,
					(void*) (&rba_ComScl_RawSignal_AAG_Schlusslicht_HR_def_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Anhaenger_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Anhaenger_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Anhaenger_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Anhaenger_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: BEM_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_BEM_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_BEM_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_BEM_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_BEM_01_Abschaltstufen,
					(void*) (&rba_ComScl_RawSignal_BEM_01_Abschaltstufen_u8));

			Com_ReceiveSignal(ComSignal_BEM_01_BZ,
					(void*) (&rba_ComScl_RawSignal_BEM_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_BEM_01_CHK,
					(void*) (&rba_ComScl_RawSignal_BEM_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_BEM_Anf_KL,
					(void*) (&rba_ComScl_RawSignal_BEM_Anf_KL_u8));

			Com_ReceiveSignal(ComSignal_BEM_P_Generator,
					(void*) (&rba_ComScl_RawSignal_BEM_P_Generator_u8));

			Com_ReceiveSignal(ComSignal_BEM_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_BEM_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_BEM_n_LLA,
					(void*) (&rba_ComScl_RawSignal_BEM_n_LLA_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_BEM_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_BEM_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_BEM_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_BEM_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Charisma_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Charisma_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Charisma_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Charisma_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_CHA_01_BZ,
					(void*) (&rba_ComScl_RawSignal_CHA_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_CHA_01_CHK,
					(void*) (&rba_ComScl_RawSignal_CHA_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_CHA_Systemstatus,
					(void*) (&rba_ComScl_RawSignal_CHA_Systemstatus_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_ACC,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_ACC_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_AFS,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_AFS_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_DR,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_DR_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_EPS,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_EPS_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_GE,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_GE_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_MO,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_MO_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_QS,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_QS_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_RGS,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_RGS_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_SCU,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_SCU_u8));

			Com_ReceiveSignal(ComSignal_CHA_Ziel_FahrPr_ST,
					(void*) (&rba_ComScl_RawSignal_CHA_Ziel_FahrPr_ST_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Charisma_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Charisma_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Charisma_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Charisma_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Diagnose_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Diagnose_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Diagnose_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Diagnose_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_DGN_Verlernzaehler,
					(void*) (&rba_ComScl_RawSignal_DGN_Verlernzaehler_u8));

			Com_ReceiveSignal(ComSignal_KBI_Kilometerstand_Diagnose_01,
					(void*) (&rba_ComScl_RawSignal_KBI_Kilometerstand_Diagnose_01_u32));

			Com_ReceiveSignal(ComSignal_Kombi_02_alt,
					(void*) (&rba_ComScl_RawSignal_Kombi_02_alt_u8));

			Com_ReceiveSignal(ComSignal_UH_Jahr,
					(void*) (&rba_ComScl_RawSignal_UH_Jahr_u8));

			Com_ReceiveSignal(ComSignal_UH_Minute,
					(void*) (&rba_ComScl_RawSignal_UH_Minute_u8));

			Com_ReceiveSignal(ComSignal_UH_Monat,
					(void*) (&rba_ComScl_RawSignal_UH_Monat_u8));

			Com_ReceiveSignal(ComSignal_UH_Sekunde,
					(void*) (&rba_ComScl_RawSignal_UH_Sekunde_u8));

			Com_ReceiveSignal(ComSignal_UH_Stunde,
					(void*) (&rba_ComScl_RawSignal_UH_Stunde_u8));

			Com_ReceiveSignal(ComSignal_UH_Tag,
					(void*) (&rba_ComScl_RawSignal_UH_Tag_u8));

			Com_ReceiveSignal(ComSignal_Uhrzeit_01_alt,
					(void*) (&rba_ComScl_RawSignal_Uhrzeit_01_alt_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Diagnose_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Diagnose_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Diagnose_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Diagnose_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: EPB_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_EPB_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_EPB_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_EPB_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_EPB_01_BZ,
					(void*) (&rba_ComScl_RawSignal_EPB_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_EPB_01_CHK,
					(void*) (&rba_ComScl_RawSignal_EPB_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_EPB_Anfahrwunsch_erkannt,
					(void*) (&rba_ComScl_RawSignal_EPB_Anfahrwunsch_erkannt_u8));

			Com_ReceiveSignal(ComSignal_EPB_BCM2_Motor_Wakeup,
					(void*) (&rba_ComScl_RawSignal_EPB_BCM2_Motor_Wakeup_u8));

			Com_ReceiveSignal(ComSignal_EPB_Fehlerstatus,
					(void*) (&rba_ComScl_RawSignal_EPB_Fehlerstatus_u8));

			Com_ReceiveSignal(ComSignal_EPB_Freig_Verzoeg_Anf,
					(void*) (&rba_ComScl_RawSignal_EPB_Freig_Verzoeg_Anf_u8));

			Com_ReceiveSignal(ComSignal_EPB_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_EPB_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_EPB_Konsistenz_ACC,
					(void*) (&rba_ComScl_RawSignal_EPB_Konsistenz_ACC_u8));

			Com_ReceiveSignal(ComSignal_EPB_Laengsbeschleunigung,
					(void*) (&rba_ComScl_RawSignal_EPB_Laengsbeschleunigung_u8));

			Com_ReceiveSignal(ComSignal_EPB_Pedalweg_Kuppl,
					(void*) (&rba_ComScl_RawSignal_EPB_Pedalweg_Kuppl_u8));

			Com_ReceiveSignal(ComSignal_EPB_QBit_Laengsbeschleunigung,
					(void*) (&rba_ComScl_RawSignal_EPB_QBit_Laengsbeschleunigung_u8));

			Com_ReceiveSignal(ComSignal_EPB_QBit_Pedalweg_Kuppl,
					(void*) (&rba_ComScl_RawSignal_EPB_QBit_Pedalweg_Kuppl_u8));

			Com_ReceiveSignal(ComSignal_EPB_QBit_Schalterpos,
					(void*) (&rba_ComScl_RawSignal_EPB_QBit_Schalterpos_u8));

			Com_ReceiveSignal(ComSignal_EPB_Schalterposition,
					(void*) (&rba_ComScl_RawSignal_EPB_Schalterposition_u8));

			Com_ReceiveSignal(ComSignal_EPB_Spannkraft,
					(void*) (&rba_ComScl_RawSignal_EPB_Spannkraft_u8));

			Com_ReceiveSignal(ComSignal_EPB_Status,
					(void*) (&rba_ComScl_RawSignal_EPB_Status_u8));

			Com_ReceiveSignal(ComSignal_EPB_Verzoeg_Anf,
					(void*) (&rba_ComScl_RawSignal_EPB_Verzoeg_Anf_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_EPB_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_EPB_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_EPB_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_EPB_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: ESP_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_ESP_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_ESP_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_ABS_Bremsung,
					(void*) (&rba_ComScl_RawSignal_ABS_Bremsung_u8));

			Com_ReceiveSignal(ComSignal_ASR_Anf,
					(void*) (&rba_ComScl_RawSignal_ASR_Anf_u8));

			Com_ReceiveSignal(ComSignal_ASR_MSR_Moment_schnell,
					(void*) (&rba_ComScl_RawSignal_ASR_MSR_Moment_schnell_u16));

			Com_ReceiveSignal(ComSignal_ASR_Moment_langsam,
					(void*) (&rba_ComScl_RawSignal_ASR_Moment_langsam_u16));

			Com_ReceiveSignal(ComSignal_ASR_Schalteingriff,
					(void*) (&rba_ComScl_RawSignal_ASR_Schalteingriff_u8));

			Com_ReceiveSignal(ComSignal_ASR_Tastung_passiv,
					(void*) (&rba_ComScl_RawSignal_ASR_Tastung_passiv_u8));

			Com_ReceiveSignal(ComSignal_EBV_Eingriff,
					(void*) (&rba_ComScl_RawSignal_EBV_Eingriff_u8));

			Com_ReceiveSignal(ComSignal_EDS_Eingriff,
					(void*) (&rba_ComScl_RawSignal_EDS_Eingriff_u8));

			Com_ReceiveSignal(ComSignal_ESP_01_BZ,
					(void*) (&rba_ComScl_RawSignal_ESP_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_ESP_01_CHK,
					(void*) (&rba_ComScl_RawSignal_ESP_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_ESP_ASP,
					(void*) (&rba_ComScl_RawSignal_ESP_ASP_u8));

			Com_ReceiveSignal(ComSignal_ESP_Eingriff,
					(void*) (&rba_ComScl_RawSignal_ESP_Eingriff_u8));

			Com_ReceiveSignal(ComSignal_ESP_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_ESP_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_ESP_QBit_v_Signal,
					(void*) (&rba_ComScl_RawSignal_ESP_QBit_v_Signal_u8));

			Com_ReceiveSignal(ComSignal_ESP_Systemstatus,
					(void*) (&rba_ComScl_RawSignal_ESP_Systemstatus_u8));

			Com_ReceiveSignal(ComSignal_ESP_Tastung_passiv,
					(void*) (&rba_ComScl_RawSignal_ESP_Tastung_passiv_u8));

			Com_ReceiveSignal(ComSignal_ESP_v_Signal,
					(void*) (&rba_ComScl_RawSignal_ESP_v_Signal_u16));

			Com_ReceiveSignal(ComSignal_MSR_Anf,
					(void*) (&rba_ComScl_RawSignal_MSR_Anf_u8));

			Com_ReceiveSignal(ComSignal_OBD_QBit_Schlechtweg,
					(void*) (&rba_ComScl_RawSignal_OBD_QBit_Schlechtweg_u8));

			Com_ReceiveSignal(ComSignal_OBD_Schlechtweg,
					(void*) (&rba_ComScl_RawSignal_OBD_Schlechtweg_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_ESP_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_ESP_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_ESP_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_ESP_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: ESP_02 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_02];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_ESP_02]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_ESP_02];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_ESP_02_BZ,
					(void*) (&rba_ComScl_RawSignal_ESP_02_BZ_u8));

			Com_ReceiveSignal(ComSignal_ESP_02_CHK,
					(void*) (&rba_ComScl_RawSignal_ESP_02_CHK_u8));

			Com_ReceiveSignal(ComSignal_ESP_Gierrate,
					(void*) (&rba_ComScl_RawSignal_ESP_Gierrate_u16));

			Com_ReceiveSignal(ComSignal_ESP_Laengsbeschl,
					(void*) (&rba_ComScl_RawSignal_ESP_Laengsbeschl_u16));

			Com_ReceiveSignal(ComSignal_ESP_Notbremsanzeige,
					(void*) (&rba_ComScl_RawSignal_ESP_Notbremsanzeige_u8));

			Com_ReceiveSignal(ComSignal_ESP_QBit_Anf_Vert_Wank,
					(void*) (&rba_ComScl_RawSignal_ESP_QBit_Anf_Vert_Wank_u8));

			Com_ReceiveSignal(ComSignal_ESP_QBit_Gierrate,
					(void*) (&rba_ComScl_RawSignal_ESP_QBit_Gierrate_u8));

			Com_ReceiveSignal(ComSignal_ESP_QBit_Laengsbeschl,
					(void*) (&rba_ComScl_RawSignal_ESP_QBit_Laengsbeschl_u8));

			Com_ReceiveSignal(ComSignal_ESP_QBit_Querb,
					(void*) (&rba_ComScl_RawSignal_ESP_QBit_Querb_u8));

			Com_ReceiveSignal(ComSignal_ESP_Querbeschleunigung,
					(void*) (&rba_ComScl_RawSignal_ESP_Querbeschleunigung_u8));

			Com_ReceiveSignal(ComSignal_ESP_Stillstandsflag,
					(void*) (&rba_ComScl_RawSignal_ESP_Stillstandsflag_u8));

			Com_ReceiveSignal(ComSignal_ESP_VZ_Gierrate,
					(void*) (&rba_ComScl_RawSignal_ESP_VZ_Gierrate_u8));

			Com_ReceiveSignal(ComSignal_ESP_Verteil_Wankmom,
					(void*) (&rba_ComScl_RawSignal_ESP_Verteil_Wankmom_u8));

			Com_ReceiveSignal(ComSignal_void_Byte_11,
					(void*) (&rba_ComScl_RawSignal_void_Byte_11_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_ESP_02])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_ESP_02] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_ESP_02] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_ESP_02;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: ESP_03 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_03];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_ESP_03]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_ESP_03];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_ESP_03_BZ,
					(void*) (&rba_ComScl_RawSignal_ESP_03_BZ_u8));

			Com_ReceiveSignal(ComSignal_ESP_03_CHK,
					(void*) (&rba_ComScl_RawSignal_ESP_03_CHK_u8));

			Com_ReceiveSignal(ComSignal_ESP_HL_FR,
					(void*) (&rba_ComScl_RawSignal_ESP_HL_FR_u8));

			Com_ReceiveSignal(ComSignal_ESP_HL_Radgeschw,
					(void*) (&rba_ComScl_RawSignal_ESP_HL_Radgeschw_u16));

			Com_ReceiveSignal(ComSignal_ESP_HR_FR,
					(void*) (&rba_ComScl_RawSignal_ESP_HR_FR_u8));

			Com_ReceiveSignal(ComSignal_ESP_HR_Radgeschw,
					(void*) (&rba_ComScl_RawSignal_ESP_HR_Radgeschw_u16));

			Com_ReceiveSignal(ComSignal_ESP_VL_FR,
					(void*) (&rba_ComScl_RawSignal_ESP_VL_FR_u8));

			Com_ReceiveSignal(ComSignal_ESP_VL_Radgeschw,
					(void*) (&rba_ComScl_RawSignal_ESP_VL_Radgeschw_u16));

			Com_ReceiveSignal(ComSignal_ESP_VR_FR,
					(void*) (&rba_ComScl_RawSignal_ESP_VR_FR_u8));

			Com_ReceiveSignal(ComSignal_ESP_VR_Radgeschw,
					(void*) (&rba_ComScl_RawSignal_ESP_VR_Radgeschw_u16));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_ESP_03])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_ESP_03] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_ESP_03] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_ESP_03;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: ESP_05 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_ESP_05];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_ESP_05]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_ESP_05];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_ECD_Bremslicht,
					(void*) (&rba_ComScl_RawSignal_ECD_Bremslicht_u8));

			Com_ReceiveSignal(ComSignal_ECD_Fehler,
					(void*) (&rba_ComScl_RawSignal_ECD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_ECD_nicht_verfuegbar,
					(void*) (&rba_ComScl_RawSignal_ECD_nicht_verfuegbar_u8));

			Com_ReceiveSignal(ComSignal_ESP_05_BZ,
					(void*) (&rba_ComScl_RawSignal_ESP_05_BZ_u8));

			Com_ReceiveSignal(ComSignal_ESP_05_CHK,
					(void*) (&rba_ComScl_RawSignal_ESP_05_CHK_u8));

			Com_ReceiveSignal(ComSignal_ESP_Anforderung_EPB,
					(void*) (&rba_ComScl_RawSignal_ESP_Anforderung_EPB_u8));

			Com_ReceiveSignal(ComSignal_ESP_Autohold_Standby,
					(void*) (&rba_ComScl_RawSignal_ESP_Autohold_Standby_u8));

			Com_ReceiveSignal(ComSignal_ESP_Autohold_aktiv,
					(void*) (&rba_ComScl_RawSignal_ESP_Autohold_aktiv_u8));

			Com_ReceiveSignal(ComSignal_ESP_BKV_Unterdruck,
					(void*) (&rba_ComScl_RawSignal_ESP_BKV_Unterdruck_u8));

			Com_ReceiveSignal(ComSignal_ESP_Bremsdruck,
					(void*) (&rba_ComScl_RawSignal_ESP_Bremsdruck_u16));

			Com_ReceiveSignal(ComSignal_ESP_Bremsruck_AWV2,
					(void*) (&rba_ComScl_RawSignal_ESP_Bremsruck_AWV2_u8));

			Com_ReceiveSignal(ComSignal_ESP_Eingr_HL,
					(void*) (&rba_ComScl_RawSignal_ESP_Eingr_HL_u8));

			Com_ReceiveSignal(ComSignal_ESP_Eingr_HR,
					(void*) (&rba_ComScl_RawSignal_ESP_Eingr_HR_u8));

			Com_ReceiveSignal(ComSignal_ESP_Eingr_VL,
					(void*) (&rba_ComScl_RawSignal_ESP_Eingr_VL_u8));

			Com_ReceiveSignal(ComSignal_ESP_Eingr_VR,
					(void*) (&rba_ComScl_RawSignal_ESP_Eingr_VR_u8));

			Com_ReceiveSignal(ComSignal_ESP_FStatus_Anfahrhilfe,
					(void*) (&rba_ComScl_RawSignal_ESP_FStatus_Anfahrhilfe_u8));

			Com_ReceiveSignal(ComSignal_ESP_Fahrer_bremst,
					(void*) (&rba_ComScl_RawSignal_ESP_Fahrer_bremst_u8));

			Com_ReceiveSignal(ComSignal_ESP_HBA_aktiv,
					(void*) (&rba_ComScl_RawSignal_ESP_HBA_aktiv_u8));

			Com_ReceiveSignal(ComSignal_ESP_HDC_Standby,
					(void*) (&rba_ComScl_RawSignal_ESP_HDC_Standby_u8));

			Com_ReceiveSignal(ComSignal_ESP_Konsistenz_AWV2,
					(void*) (&rba_ComScl_RawSignal_ESP_Konsistenz_AWV2_u8));

			Com_ReceiveSignal(ComSignal_ESP_Konsistenz_TSK,
					(void*) (&rba_ComScl_RawSignal_ESP_Konsistenz_TSK_u8));

			Com_ReceiveSignal(ComSignal_ESP_Lenkeingriff_ADS,
					(void*) (&rba_ComScl_RawSignal_ESP_Lenkeingriff_ADS_u8));

			Com_ReceiveSignal(ComSignal_ESP_Prefill_ausgeloest,
					(void*) (&rba_ComScl_RawSignal_ESP_Prefill_ausgeloest_u8));

			Com_ReceiveSignal(ComSignal_ESP_QBit_Bremsdruck,
					(void*) (&rba_ComScl_RawSignal_ESP_QBit_Bremsdruck_u8));

			Com_ReceiveSignal(ComSignal_ESP_QBit_Fahrer_bremst,
					(void*) (&rba_ComScl_RawSignal_ESP_QBit_Fahrer_bremst_u8));

			Com_ReceiveSignal(ComSignal_ESP_Rueckwaertsfahrt_erkannt,
					(void*) (&rba_ComScl_RawSignal_ESP_Rueckwaertsfahrt_erkannt_u8));

			Com_ReceiveSignal(ComSignal_ESP_Schwelle_Unterdruck,
					(void*) (&rba_ComScl_RawSignal_ESP_Schwelle_Unterdruck_u8));

			Com_ReceiveSignal(ComSignal_ESP_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_ESP_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_ESP_Status_Bremsdruck,
					(void*) (&rba_ComScl_RawSignal_ESP_Status_Bremsdruck_u8));

			Com_ReceiveSignal(ComSignal_ESP_Status_Bremsentemp,
					(void*) (&rba_ComScl_RawSignal_ESP_Status_Bremsentemp_u8));

			Com_ReceiveSignal(ComSignal_ESP_Verz_EPB_aktiv,
					(void*) (&rba_ComScl_RawSignal_ESP_Verz_EPB_aktiv_u8));

			Com_ReceiveSignal(ComSignal_ESP_Verz_TSK_aktiv,
					(void*) (&rba_ComScl_RawSignal_ESP_Verz_TSK_aktiv_u8));

			Com_ReceiveSignal(ComSignal_ESP_Verzoeg_EPB_verf,
					(void*) (&rba_ComScl_RawSignal_ESP_Verzoeg_EPB_verf_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_ESP_05])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_ESP_05] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_ESP_05] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_ESP_05;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Einheiten_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Einheiten_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Einheiten_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Einheiten_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Datum,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Datum_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Druck,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Druck_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Sprache,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Sprache_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Streckenanz,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Streckenanz_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Temp,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Temp_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Uhrzeit,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Uhrzeit_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Verbrauch,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Verbrauch_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Volumen,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Volumen_u8));

			Com_ReceiveSignal(ComSignal_KBI_MFA_v_Einheit_02,
					(void*) (&rba_ComScl_RawSignal_KBI_MFA_v_Einheit_02_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Einheiten_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Einheiten_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Einheiten_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Einheiten_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Gateway_05 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Gateway_05];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Gateway_05]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Gateway_05];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_BCM1_01_alt,
					(void*) (&rba_ComScl_RawSignal_BCM1_01_alt_u8));

			Com_ReceiveSignal(ComSignal_BCM1_02_alt,
					(void*) (&rba_ComScl_RawSignal_BCM1_02_alt_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Adaptive_Lichtvert_Anf,
					(void*) (&rba_ComScl_RawSignal_BCM1_Adaptive_Lichtvert_Anf_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Aussen_Temp_ungef,
					(void*) (&rba_ComScl_RawSignal_BCM1_Aussen_Temp_ungef_u8));

			Com_ReceiveSignal(ComSignal_BCM1_GLW_Fernlicht_Anf,
					(void*) (&rba_ComScl_RawSignal_BCM1_GLW_Fernlicht_Anf_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Gleitende_Leuchtw_Anf,
					(void*) (&rba_ComScl_RawSignal_BCM1_Gleitende_Leuchtw_Anf_u8));

			Com_ReceiveSignal(ComSignal_BCM1_MH_WIV_Schalter,
					(void*) (&rba_ComScl_RawSignal_BCM1_MH_WIV_Schalter_u8));

			Com_ReceiveSignal(ComSignal_BCM1_OBD_FStatus_ATemp,
					(void*) (&rba_ComScl_RawSignal_BCM1_OBD_FStatus_ATemp_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Oeldruck_Schalter,
					(void*) (&rba_ComScl_RawSignal_BCM1_Oeldruck_Schalter_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Oeldruck_Schalter_2,
					(void*) (&rba_ComScl_RawSignal_BCM1_Oeldruck_Schalter_2_u8));

			Com_ReceiveSignal(ComSignal_BCM1_RFahrlicht_Fzg_Anf,
					(void*) (&rba_ComScl_RawSignal_BCM1_RFahrlicht_Fzg_Anf_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Rueckfahrlicht_Schalter,
					(void*) (&rba_ComScl_RawSignal_BCM1_Rueckfahrlicht_Schalter_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Schalter_StartStopp,
					(void*) (&rba_ComScl_RawSignal_BCM1_Schalter_StartStopp_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Vorwaertsgang_eingelegt,
					(void*) (&rba_ComScl_RawSignal_BCM1_Vorwaertsgang_eingelegt_u8));

			Com_ReceiveSignal(ComSignal_BT_Tuer_geoeffnet,
					(void*) (&rba_ComScl_RawSignal_BT_Tuer_geoeffnet_u8));

			Com_ReceiveSignal(ComSignal_ESP_07_alt,
					(void*) (&rba_ComScl_RawSignal_ESP_07_alt_u8));

			Com_ReceiveSignal(ComSignal_ESP_Codierung_ADS,
					(void*) (&rba_ComScl_RawSignal_ESP_Codierung_ADS_u8));

			Com_ReceiveSignal(ComSignal_FA_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_FA_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_FT_Sperrklinke,
					(void*) (&rba_ComScl_RawSignal_FT_Sperrklinke_u8));

			Com_ReceiveSignal(ComSignal_FT_Tuer_geoeffnet,
					(void*) (&rba_ComScl_RawSignal_FT_Tuer_geoeffnet_u8));

			Com_ReceiveSignal(ComSignal_Fahrwerk_02_alt,
					(void*) (&rba_ComScl_RawSignal_Fahrwerk_02_alt_u8));

			Com_ReceiveSignal(ComSignal_GW_05_va_27,
					(void*) (&rba_ComScl_RawSignal_GW_05_va_27_u8));

			Com_ReceiveSignal(ComSignal_HL_Tuer_geoeffnet,
					(void*) (&rba_ComScl_RawSignal_HL_Tuer_geoeffnet_u8));

			Com_ReceiveSignal(ComSignal_HR_Tuer_geoeffnet,
					(void*) (&rba_ComScl_RawSignal_HR_Tuer_geoeffnet_u8));

			Com_ReceiveSignal(ComSignal_KL_Beschlagsgefahr,
					(void*) (&rba_ComScl_RawSignal_KL_Beschlagsgefahr_u8));

			Com_ReceiveSignal(ComSignal_KL_Zuheizer_Freigabe,
					(void*) (&rba_ComScl_RawSignal_KL_Zuheizer_Freigabe_u8));

			Com_ReceiveSignal(ComSignal_Klima_02_alt,
					(void*) (&rba_ComScl_RawSignal_Klima_02_alt_u8));

			Com_ReceiveSignal(ComSignal_Klima_Sensor_02_alt,
					(void*) (&rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8));

			Com_ReceiveSignal(ComSignal_MO_Handshake_STH,
					(void*) (&rba_ComScl_RawSignal_MO_Handshake_STH_u8));

			Com_ReceiveSignal(ComSignal_MO_Status_Normalbetrieb_01,
					(void*) (&rba_ComScl_RawSignal_MO_Status_Normalbetrieb_01_u8));

			Com_ReceiveSignal(ComSignal_Motor_02_alt,
					(void*) (&rba_ComScl_RawSignal_Motor_02_alt_u8));

			Com_ReceiveSignal(ComSignal_Motor_05_alt,
					(void*) (&rba_ComScl_RawSignal_Motor_05_alt_u8));

			Com_ReceiveSignal(ComSignal_PH_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_PH_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_Parkhilfe_01_alt,
					(void*) (&rba_ComScl_RawSignal_Parkhilfe_01_alt_u8));

			Com_ReceiveSignal(ComSignal_QSP_01_alt,
					(void*) (&rba_ComScl_RawSignal_QSP_01_alt_u8));

			Com_ReceiveSignal(ComSignal_QSP_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_QSP_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_TSG_BT_1_alt,
					(void*) (&rba_ComScl_RawSignal_TSG_BT_1_alt_u8));

			Com_ReceiveSignal(ComSignal_TSG_FT_1_alt,
					(void*) (&rba_ComScl_RawSignal_TSG_FT_1_alt_u8));

			Com_ReceiveSignal(ComSignal_TSG_HL_1_alt,
					(void*) (&rba_ComScl_RawSignal_TSG_HL_1_alt_u8));

			Com_ReceiveSignal(ComSignal_TSG_HR_1_alt,
					(void*) (&rba_ComScl_RawSignal_TSG_HR_1_alt_u8));

			Com_ReceiveSignal(ComSignal_Wischer_01_alt,
					(void*) (&rba_ComScl_RawSignal_Wischer_01_alt_u8));

			Com_ReceiveSignal(ComSignal_Wischer_vorne_aktiv,
					(void*) (&rba_ComScl_RawSignal_Wischer_vorne_aktiv_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Gateway_05])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_05] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Gateway_05] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Gateway_05;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Gateway_11 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Gateway_11];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Gateway_11]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Gateway_11];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_BCM1_01_alt_Gateway_11,
					(void*) (&rba_ComScl_RawSignal_BCM1_01_alt_Gateway_11_u8));

			Com_ReceiveSignal(ComSignal_BCM1_02_alt_Gateway_11,
					(void*) (&rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8));

			Com_ReceiveSignal(ComSignal_BCM1_04_alt,
					(void*) (&rba_ComScl_RawSignal_BCM1_04_alt_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Allwetterlicht_Anf,
					(void*) (&rba_ComScl_RawSignal_BCM1_Allwetterlicht_Anf_u8));

			Com_ReceiveSignal(ComSignal_BCM1_LDS_Stellung,
					(void*) (&rba_ComScl_RawSignal_BCM1_LDS_Stellung_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Licht_Dunkelheit_aktiv,
					(void*) (&rba_ComScl_RawSignal_BCM1_Licht_Dunkelheit_aktiv_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Linksverkehr,
					(void*) (&rba_ComScl_RawSignal_BCM1_Linksverkehr_u8));

			Com_ReceiveSignal(ComSignal_BCM1_MH_Schalter,
					(void*) (&rba_ComScl_RawSignal_BCM1_MH_Schalter_u8));

			Com_ReceiveSignal(ComSignal_BCM1_Touristen_Licht_Anf,
					(void*) (&rba_ComScl_RawSignal_BCM1_Touristen_Licht_Anf_u8));

			Com_ReceiveSignal(ComSignal_BCM2_02_alt,
					(void*) (&rba_ComScl_RawSignal_BCM2_02_alt_u8));

			Com_ReceiveSignal(ComSignal_BCM2_P_verriegelt,
					(void*) (&rba_ComScl_RawSignal_BCM2_P_verriegelt_u8));

			Com_ReceiveSignal(ComSignal_BH_Blinker_li,
					(void*) (&rba_ComScl_RawSignal_BH_Blinker_li_u8));

			Com_ReceiveSignal(ComSignal_BH_Blinker_re,
					(void*) (&rba_ComScl_RawSignal_BH_Blinker_re_u8));

			Com_ReceiveSignal(ComSignal_BH_Fernlicht,
					(void*) (&rba_ComScl_RawSignal_BH_Fernlicht_u8));

			Com_ReceiveSignal(ComSignal_BH_Lichthupe,
					(void*) (&rba_ComScl_RawSignal_BH_Lichthupe_u8));

			Com_ReceiveSignal(ComSignal_BM_Autobahn,
					(void*) (&rba_ComScl_RawSignal_BM_Autobahn_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_17,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_17_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_20,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_20_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_21,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_21_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_22,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_22_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_23,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_23_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_24,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_24_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_25,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_25_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_26,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_26_u8));

			Com_ReceiveSignal(ComSignal_GW_11_va_27,
					(void*) (&rba_ComScl_RawSignal_GW_11_va_27_u8));

			Com_ReceiveSignal(ComSignal_HUD_01_alt,
					(void*) (&rba_ComScl_RawSignal_HUD_01_alt_u8));

			Com_ReceiveSignal(ComSignal_HUD_NV_in_Anzeige,
					(void*) (&rba_ComScl_RawSignal_HUD_NV_in_Anzeige_u8));

			Com_ReceiveSignal(ComSignal_HYB_Anf_E_Mode,
					(void*) (&rba_ComScl_RawSignal_HYB_Anf_E_Mode_u8));

			Com_ReceiveSignal(ComSignal_HYB_Anf_E_Mode_alt,
					(void*) (&rba_ComScl_RawSignal_HYB_Anf_E_Mode_alt_u8));

			Com_ReceiveSignal(ComSignal_LV_AFL_aktiv_Anzeige,
					(void*) (&rba_ComScl_RawSignal_LV_AFL_aktiv_Anzeige_u8));

			Com_ReceiveSignal(ComSignal_LV_Abblendlicht_Anzeige,
					(void*) (&rba_ComScl_RawSignal_LV_Abblendlicht_Anzeige_u8));

			Com_ReceiveSignal(ComSignal_LV_Abblendlicht_li_def,
					(void*) (&rba_ComScl_RawSignal_LV_Abblendlicht_li_def_u8));

			Com_ReceiveSignal(ComSignal_LV_Abblendlicht_re_def,
					(void*) (&rba_ComScl_RawSignal_LV_Abblendlicht_re_def_u8));

			Com_ReceiveSignal(ComSignal_LV_Nebelschlusslicht_Anzeige,
					(void*) (&rba_ComScl_RawSignal_LV_Nebelschlusslicht_Anzeige_u8));

			Com_ReceiveSignal(ComSignal_SMLS_01_alt,
					(void*) (&rba_ComScl_RawSignal_SMLS_01_alt_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Gateway_11])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Gateway_11] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Gateway_11] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Gateway_11;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Getriebe_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Getriebe_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Getriebe_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_GE_Freig_MMom_Vorhalt,
					(void*) (&rba_ComScl_RawSignal_GE_Freig_MMom_Vorhalt_u8));

			Com_ReceiveSignal(ComSignal_GE_Freig_Mmom_Soll,
					(void*) (&rba_ComScl_RawSignal_GE_Freig_Mmom_Soll_u8));

			Com_ReceiveSignal(ComSignal_GE_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_GE_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_GE_MMom_Soll,
					(void*) (&rba_ComScl_RawSignal_GE_MMom_Soll_u16));

			Com_ReceiveSignal(ComSignal_GE_MMom_Status,
					(void*) (&rba_ComScl_RawSignal_GE_MMom_Status_u8));

			Com_ReceiveSignal(ComSignal_GE_MMom_Vorhalt,
					(void*) (&rba_ComScl_RawSignal_GE_MMom_Vorhalt_u16));

			Com_ReceiveSignal(ComSignal_GE_Schaltvorgang,
					(void*) (&rba_ComScl_RawSignal_GE_Schaltvorgang_u8));

			Com_ReceiveSignal(ComSignal_GE_Status_Kupplung,
					(void*) (&rba_ComScl_RawSignal_GE_Status_Kupplung_u8));

			Com_ReceiveSignal(ComSignal_GE_Status_Schaltablauf,
					(void*) (&rba_ComScl_RawSignal_GE_Status_Schaltablauf_u8));

			Com_ReceiveSignal(ComSignal_GE_Verbot_Ausblendung,
					(void*) (&rba_ComScl_RawSignal_GE_Verbot_Ausblendung_u8));

			Com_ReceiveSignal(ComSignal_Getriebe_01_BZ,
					(void*) (&rba_ComScl_RawSignal_Getriebe_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_Getriebe_01_CHK,
					(void*) (&rba_ComScl_RawSignal_Getriebe_01_CHK_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Getriebe_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Getriebe_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Getriebe_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Getriebe_02 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_02];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Getriebe_02]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Getriebe_02];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_GE_Anheb_Solldrehz_Leerlauf,
					(void*) (&rba_ComScl_RawSignal_GE_Anheb_Solldrehz_Leerlauf_u8));

			Com_ReceiveSignal(ComSignal_GE_Drehzahlmesser_Daempfung,
					(void*) (&rba_ComScl_RawSignal_GE_Drehzahlmesser_Daempfung_u8));

			Com_ReceiveSignal(ComSignal_GE_Freigabe_Synchro,
					(void*) (&rba_ComScl_RawSignal_GE_Freigabe_Synchro_u8));

			Com_ReceiveSignal(ComSignal_GE_HYB_DZ_Eingriff,
					(void*) (&rba_ComScl_RawSignal_GE_HYB_DZ_Eingriff_u8));

			Com_ReceiveSignal(ComSignal_GE_Mom_Begr_Gradient,
					(void*) (&rba_ComScl_RawSignal_GE_Mom_Begr_Gradient_u8));

			Com_ReceiveSignal(ComSignal_GE_Schubabschalt_Unt,
					(void*) (&rba_ComScl_RawSignal_GE_Schubabschalt_Unt_u8));

			Com_ReceiveSignal(ComSignal_GE_Synchro_Wunschdrehz,
					(void*) (&rba_ComScl_RawSignal_GE_Synchro_Wunschdrehz_u16));

			Com_ReceiveSignal(ComSignal_GE_Synchro_Zeit,
					(void*) (&rba_ComScl_RawSignal_GE_Synchro_Zeit_u8));

			Com_ReceiveSignal(ComSignal_GE_Vorsteuermoment,
					(void*) (&rba_ComScl_RawSignal_GE_Vorsteuermoment_u16));

			Com_ReceiveSignal(ComSignal_Getriebe_02_BZ,
					(void*) (&rba_ComScl_RawSignal_Getriebe_02_BZ_u8));

			Com_ReceiveSignal(ComSignal_Getriebe_02_CHK,
					(void*) (&rba_ComScl_RawSignal_Getriebe_02_CHK_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Getriebe_02])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_02] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Getriebe_02] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Getriebe_02;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Getriebe_03 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_03];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Getriebe_03]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Getriebe_03];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_GE_Codierung_MSG,
					(void*) (&rba_ComScl_RawSignal_GE_Codierung_MSG_u8));

			Com_ReceiveSignal(ComSignal_GE_Eingangsdrehz,
					(void*) (&rba_ComScl_RawSignal_GE_Eingangsdrehz_u16));

			Com_ReceiveSignal(ComSignal_GE_Freig_Langfr_Schutzmom,
					(void*) (&rba_ComScl_RawSignal_GE_Freig_Langfr_Schutzmom_u8));

			Com_ReceiveSignal(ComSignal_GE_Langfr_Schutzmom,
					(void*) (&rba_ComScl_RawSignal_GE_Langfr_Schutzmom_u16));

			Com_ReceiveSignal(ComSignal_GE_Notlauf,
					(void*) (&rba_ComScl_RawSignal_GE_Notlauf_u8));

			Com_ReceiveSignal(ComSignal_GE_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_GE_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_GE_Uefkt,
					(void*) (&rba_ComScl_RawSignal_GE_Uefkt_u16));

			Com_ReceiveSignal(ComSignal_GE_Waehlhebel,
					(void*) (&rba_ComScl_RawSignal_GE_Waehlhebel_u8));

			Com_ReceiveSignal(ComSignal_GE_Zielgang,
					(void*) (&rba_ComScl_RawSignal_GE_Zielgang_u8));

			Com_ReceiveSignal(ComSignal_GE_reserv_Waehlhebel,
					(void*) (&rba_ComScl_RawSignal_GE_reserv_Waehlhebel_u8));

			Com_ReceiveSignal(ComSignal_Getriebe_03_BZ,
					(void*) (&rba_ComScl_RawSignal_Getriebe_03_BZ_u8));

			Com_ReceiveSignal(ComSignal_Getriebe_03_CHK,
					(void*) (&rba_ComScl_RawSignal_Getriebe_03_CHK_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Getriebe_03])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_03] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Getriebe_03] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Getriebe_03;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Getriebe_04 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Getriebe_04];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Getriebe_04]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Getriebe_04];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_GE_Charisma_FahrPr,
					(void*) (&rba_ComScl_RawSignal_GE_Charisma_FahrPr_u8));

			Com_ReceiveSignal(ComSignal_GE_Charisma_Status,
					(void*) (&rba_ComScl_RawSignal_GE_Charisma_Status_u8));

			Com_ReceiveSignal(ComSignal_GE_Charisma_Umschaltung,
					(void*) (&rba_ComScl_RawSignal_GE_Charisma_Umschaltung_u8));

			Com_ReceiveSignal(ComSignal_GE_Grenzkriechmoment,
					(void*) (&rba_ComScl_RawSignal_GE_Grenzkriechmoment_u8));

			Com_ReceiveSignal(ComSignal_GE_Heizwunsch,
					(void*) (&rba_ComScl_RawSignal_GE_Heizwunsch_u8));

			Com_ReceiveSignal(ComSignal_GE_Index_Fahrwid,
					(void*) (&rba_ComScl_RawSignal_GE_Index_Fahrwid_u8));

			Com_ReceiveSignal(ComSignal_GE_LFR_Adaption,
					(void*) (&rba_ComScl_RawSignal_GE_LFR_Adaption_u8));

			Com_ReceiveSignal(ComSignal_GE_OBD_AbsperrVent,
					(void*) (&rba_ComScl_RawSignal_GE_OBD_AbsperrVent_u8));

			Com_ReceiveSignal(ComSignal_GE_OBD_Status,
					(void*) (&rba_ComScl_RawSignal_GE_OBD_Status_u8));

			Com_ReceiveSignal(ComSignal_GE_Sumpftemperatur,
					(void*) (&rba_ComScl_RawSignal_GE_Sumpftemperatur_u8));

			Com_ReceiveSignal(ComSignal_GE_Verlustmoment,
					(void*) (&rba_ComScl_RawSignal_GE_Verlustmoment_u8));

			Com_ReceiveSignal(ComSignal_GE_amax_moeglich,
					(void*) (&rba_ComScl_RawSignal_GE_amax_moeglich_u16));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Getriebe_04])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Getriebe_04] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Getriebe_04] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Getriebe_04;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Kessy_02 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Kessy_02];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Kessy_02]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Kessy_02];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_FBS_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_FBS_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_FBS_Prio_Warn_04,
					(void*) (&rba_ComScl_RawSignal_FBS_Prio_Warn_04_u8));

			Com_ReceiveSignal(ComSignal_FBS_Prio_Warn_05,
					(void*) (&rba_ComScl_RawSignal_FBS_Prio_Warn_05_u8));

			Com_ReceiveSignal(ComSignal_FBS_Warn_LenkVerriegelung_def,
					(void*) (&rba_ComScl_RawSignal_FBS_Warn_LenkVerriegelung_def_u8));

			Com_ReceiveSignal(ComSignal_FBS_Warn_Lenkung_def,
					(void*) (&rba_ComScl_RawSignal_FBS_Warn_Lenkung_def_u8));

			Com_ReceiveSignal(ComSignal_FBS_Warn_Schluessel_Batt,
					(void*) (&rba_ComScl_RawSignal_FBS_Warn_Schluessel_Batt_u8));

			Com_ReceiveSignal(ComSignal_KYL_Warn_Kessy_defekt,
					(void*) (&rba_ComScl_RawSignal_KYL_Warn_Kessy_defekt_u8));

			Com_ReceiveSignal(ComSignal_KYL_Warn_kein_Schluessel,
					(void*) (&rba_ComScl_RawSignal_KYL_Warn_kein_Schluessel_u8));

			Com_ReceiveSignal(ComSignal_KY_ELV_enable_Anforderung,
					(void*) (&rba_ComScl_RawSignal_KY_ELV_enable_Anforderung_u8));

			Com_ReceiveSignal(ComSignal_KY_ELV_entr,
					(void*) (&rba_ComScl_RawSignal_KY_ELV_entr_u8));

			Com_ReceiveSignal(ComSignal_KY_ELV_verr,
					(void*) (&rba_ComScl_RawSignal_KY_ELV_verr_u8));

			Com_ReceiveSignal(ComSignal_KY_FBS_Fahrer_Hinweise,
					(void*) (&rba_ComScl_RawSignal_KY_FBS_Fahrer_Hinweise_u8));

			Com_ReceiveSignal(ComSignal_KY_FFB_Frequenz,
					(void*) (&rba_ComScl_RawSignal_KY_FFB_Frequenz_u8));

			Com_ReceiveSignal(ComSignal_KY_Funkschl_Nr,
					(void*) (&rba_ComScl_RawSignal_KY_Funkschl_Nr_u8));

			Com_ReceiveSignal(ComSignal_KY_HF_Aktiv,
					(void*) (&rba_ComScl_RawSignal_KY_HF_Aktiv_u8));

			Com_ReceiveSignal(ComSignal_KY_ID_Geb_autorisiert,
					(void*) (&rba_ComScl_RawSignal_KY_ID_Geb_autorisiert_u8));

			Com_ReceiveSignal(ComSignal_KY_ID_Geb_steckt,
					(void*) (&rba_ComScl_RawSignal_KY_ID_Geb_steckt_u8));

			Com_ReceiveSignal(ComSignal_KY_KYL_Fahrer_Hinweise,
					(void*) (&rba_ComScl_RawSignal_KY_KYL_Fahrer_Hinweise_u8));

			Com_ReceiveSignal(ComSignal_KY_KYL_Prio_Warn_03,
					(void*) (&rba_ComScl_RawSignal_KY_KYL_Prio_Warn_03_u8));

			Com_ReceiveSignal(ComSignal_KY_KYL_Prio_Warn_04,
					(void*) (&rba_ComScl_RawSignal_KY_KYL_Prio_Warn_04_u8));

			Com_ReceiveSignal(ComSignal_KY_KYL_Prio_Warn_05,
					(void*) (&rba_ComScl_RawSignal_KY_KYL_Prio_Warn_05_u8));

			Com_ReceiveSignal(ComSignal_KY_Keyless_Verbau,
					(void*) (&rba_ComScl_RawSignal_KY_Keyless_Verbau_u8));

			Com_ReceiveSignal(ComSignal_KY_LF_Aktiv,
					(void*) (&rba_ComScl_RawSignal_KY_LF_Aktiv_u8));

			Com_ReceiveSignal(ComSignal_KY_Schluessel_Ist,
					(void*) (&rba_ComScl_RawSignal_KY_Schluessel_Ist_u8));

			Com_ReceiveSignal(ComSignal_KY_Schluessel_Soll,
					(void*) (&rba_ComScl_RawSignal_KY_Schluessel_Soll_u8));

			Com_ReceiveSignal(ComSignal_KY_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_KY_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_KY_Valet_Parking,
					(void*) (&rba_ComScl_RawSignal_KY_Valet_Parking_u8));

			Com_ReceiveSignal(ComSignal_KY_WFS_LZ,
					(void*) (&rba_ComScl_RawSignal_KY_WFS_LZ_u8));

			Com_ReceiveSignal(ComSignal_KY_WFS_Safe,
					(void*) (&rba_ComScl_RawSignal_KY_WFS_Safe_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Kessy_02])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Kessy_02] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Kessy_02] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Kessy_02;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Klemmen_Status_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Klemmen_Status_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Klemmen_Status_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Klemmen_Status_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_Klemmen_Status_01_BZ,
					(void*) (&rba_ComScl_RawSignal_Klemmen_Status_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_Klemmen_Status_01_CHK,
					(void*) (&rba_ComScl_RawSignal_Klemmen_Status_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_ZAS_Kl_15,
					(void*) (&rba_ComScl_RawSignal_ZAS_Kl_15_u8));

			Com_ReceiveSignal(ComSignal_ZAS_Kl_50,
					(void*) (&rba_ComScl_RawSignal_ZAS_Kl_50_u8));

			Com_ReceiveSignal(ComSignal_ZAS_Kl_S,
					(void*) (&rba_ComScl_RawSignal_ZAS_Kl_S_u8));

			Com_ReceiveSignal(ComSignal_ZAS_Kl_X,
					(void*) (&rba_ComScl_RawSignal_ZAS_Kl_X_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Klemmen_Status_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Klemmen_Status_01] =
					(uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Klemmen_Status_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Klemmen_Status_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Klima_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Klima_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Klima_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Klima_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_KL_4_Zonen,
					(void*) (&rba_ComScl_RawSignal_KL_4_Zonen_u8));

			Com_ReceiveSignal(ComSignal_KL_AC_Schalter,
					(void*) (&rba_ComScl_RawSignal_KL_AC_Schalter_u8));

			Com_ReceiveSignal(ComSignal_KL_Anf_KL,
					(void*) (&rba_ComScl_RawSignal_KL_Anf_KL_u8));

			Com_ReceiveSignal(ComSignal_KL_Comp_enable,
					(void*) (&rba_ComScl_RawSignal_KL_Comp_enable_u8));

			Com_ReceiveSignal(ComSignal_KL_Comp_rev_rq,
					(void*) (&rba_ComScl_RawSignal_KL_Comp_rev_rq_u8));

			Com_ReceiveSignal(ComSignal_KL_Diag_Absperrvent,
					(void*) (&rba_ComScl_RawSignal_KL_Diag_Absperrvent_u8));

			Com_ReceiveSignal(ComSignal_KL_Drehz_Anh,
					(void*) (&rba_ComScl_RawSignal_KL_Drehz_Anh_u8));

			Com_ReceiveSignal(ComSignal_KL_Handshake_BEM,
					(void*) (&rba_ComScl_RawSignal_KL_Handshake_BEM_u8));

			Com_ReceiveSignal(ComSignal_KL_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_KL_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_KL_Komp_Moment_alt,
					(void*) (&rba_ComScl_RawSignal_KL_Komp_Moment_alt_u8));

			Com_ReceiveSignal(ComSignal_KL_Last_Kompr,
					(void*) (&rba_ComScl_RawSignal_KL_Last_Kompr_u8));

			Com_ReceiveSignal(ComSignal_KL_Leistung_Hzg_Soll,
					(void*) (&rba_ComScl_RawSignal_KL_Leistung_Hzg_Soll_u8));

			Com_ReceiveSignal(ComSignal_KL_StartStopp_Info,
					(void*) (&rba_ComScl_RawSignal_KL_StartStopp_Info_u8));

			Com_ReceiveSignal(ComSignal_KL_Thermomanagement,
					(void*) (&rba_ComScl_RawSignal_KL_Thermomanagement_u8));

			Com_ReceiveSignal(ComSignal_KL_Vorwarn_HFS_ein,
					(void*) (&rba_ComScl_RawSignal_KL_Vorwarn_HFS_ein_u8));

			Com_ReceiveSignal(ComSignal_KL_Vorwarn_HHS_ein,
					(void*) (&rba_ComScl_RawSignal_KL_Vorwarn_HHS_ein_u8));

			Com_ReceiveSignal(ComSignal_KL_Vorwarn_Komp_ein,
					(void*) (&rba_ComScl_RawSignal_KL_Vorwarn_Komp_ein_u8));

			Com_ReceiveSignal(ComSignal_KL_Vorwarn_Zuheizer_ein,
					(void*) (&rba_ComScl_RawSignal_KL_Vorwarn_Zuheizer_ein_u8));

			Com_ReceiveSignal(ComSignal_KL_Zustand,
					(void*) (&rba_ComScl_RawSignal_KL_Zustand_u8));

			Com_ReceiveSignal(ComSignal_KL_el_Zuheizer_Stufe,
					(void*) (&rba_ComScl_RawSignal_KL_el_Zuheizer_Stufe_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Klima_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Klima_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Klima_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Klima_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Kombi_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Kombi_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Kombi_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Kombi_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_KBI_ABS_Lampe,
					(void*) (&rba_ComScl_RawSignal_KBI_ABS_Lampe_u8));

			Com_ReceiveSignal(ComSignal_KBI_Airbag_Lampe,
					(void*) (&rba_ComScl_RawSignal_KBI_Airbag_Lampe_u8));

			Com_ReceiveSignal(ComSignal_KBI_Anzeigefehler_LDW,
					(void*) (&rba_ComScl_RawSignal_KBI_Anzeigefehler_LDW_u8));

			Com_ReceiveSignal(ComSignal_KBI_Anzeigefehler_NV,
					(void*) (&rba_ComScl_RawSignal_KBI_Anzeigefehler_NV_u8));

			Com_ReceiveSignal(ComSignal_KBI_Anzeigefehler_SWA,
					(void*) (&rba_ComScl_RawSignal_KBI_Anzeigefehler_SWA_u8));

			Com_ReceiveSignal(ComSignal_KBI_BKL_Lampe,
					(void*) (&rba_ComScl_RawSignal_KBI_BKL_Lampe_u8));

			Com_ReceiveSignal(ComSignal_KBI_ESP_Lampe,
					(void*) (&rba_ComScl_RawSignal_KBI_ESP_Lampe_u8));

			Com_ReceiveSignal(ComSignal_KBI_Einheit_Tacho,
					(void*) (&rba_ComScl_RawSignal_KBI_Einheit_Tacho_u8));

			Com_ReceiveSignal(ComSignal_KBI_Fehler_Anzeige_ACC,
					(void*) (&rba_ComScl_RawSignal_KBI_Fehler_Anzeige_ACC_u8));

			Com_ReceiveSignal(ComSignal_KBI_Handbremse,
					(void*) (&rba_ComScl_RawSignal_KBI_Handbremse_u8));

			Com_ReceiveSignal(ComSignal_KBI_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_KBI_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_KBI_Konsistenz_ACC,
					(void*) (&rba_ComScl_RawSignal_KBI_Konsistenz_ACC_u8));

			Com_ReceiveSignal(ComSignal_KBI_Lenkung_Lampe,
					(void*) (&rba_ComScl_RawSignal_KBI_Lenkung_Lampe_u8));

			Com_ReceiveSignal(ComSignal_KBI_MFA_v_Einheit_01,
					(void*) (&rba_ComScl_RawSignal_KBI_MFA_v_Einheit_01_u8));

			Com_ReceiveSignal(ComSignal_KBI_NV_in_Anzeige,
					(void*) (&rba_ComScl_RawSignal_KBI_NV_in_Anzeige_u8));

			Com_ReceiveSignal(ComSignal_KBI_Oeldruckwarnung,
					(void*) (&rba_ComScl_RawSignal_KBI_Oeldruckwarnung_u8));

			Com_ReceiveSignal(ComSignal_KBI_PLA_in_Anzeige,
					(void*) (&rba_ComScl_RawSignal_KBI_PLA_in_Anzeige_u8));

			Com_ReceiveSignal(ComSignal_KBI_SILA_gueltig,
					(void*) (&rba_ComScl_RawSignal_KBI_SILA_gueltig_u8));

			Com_ReceiveSignal(ComSignal_KBI_Tankwarnung,
					(void*) (&rba_ComScl_RawSignal_KBI_Tankwarnung_u8));

			Com_ReceiveSignal(ComSignal_KBI_V_Digital,
					(void*) (&rba_ComScl_RawSignal_KBI_V_Digital_u16));

			Com_ReceiveSignal(ComSignal_KBI_Variante_USA,
					(void*) (&rba_ComScl_RawSignal_KBI_Variante_USA_u8));

			Com_ReceiveSignal(ComSignal_KBI_Vorglueh_System_Lampe,
					(void*) (&rba_ComScl_RawSignal_KBI_Vorglueh_System_Lampe_u8));

			Com_ReceiveSignal(ComSignal_KBI_angez_Geschw,
					(void*) (&rba_ComScl_RawSignal_KBI_angez_Geschw_u16));

			Com_ReceiveSignal(ComSignal_KBI_im_Stellgliedtest,
					(void*) (&rba_ComScl_RawSignal_KBI_im_Stellgliedtest_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Kombi_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Kombi_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Kombi_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Kombi_02 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_Kombi_02];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Kombi_02]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Kombi_02];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_KBI_Aussen_Temp_gef,
					(void*) (&rba_ComScl_RawSignal_KBI_Aussen_Temp_gef_u8));

			Com_ReceiveSignal(ComSignal_KBI_FStatus_Tank,
					(void*) (&rba_ComScl_RawSignal_KBI_FStatus_Tank_u8));

			Com_ReceiveSignal(ComSignal_KBI_Inhalt_Tank,
					(void*) (&rba_ComScl_RawSignal_KBI_Inhalt_Tank_u8));

			Com_ReceiveSignal(ComSignal_KBI_Kilometerstand,
					(void*) (&rba_ComScl_RawSignal_KBI_Kilometerstand_u32));

			Com_ReceiveSignal(ComSignal_KBI_QBit_Aussen_Temp_gef,
					(void*) (&rba_ComScl_RawSignal_KBI_QBit_Aussen_Temp_gef_u8));

			Com_ReceiveSignal(ComSignal_KBI_Reset_Standzeit,
					(void*) (&rba_ComScl_RawSignal_KBI_Reset_Standzeit_u8));

			Com_ReceiveSignal(ComSignal_KBI_Standzeit,
					(void*) (&rba_ComScl_RawSignal_KBI_Standzeit_u16));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Kombi_02])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Kombi_02] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Kombi_02] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Kombi_02;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: LS_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_LS_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_LS_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_LS_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_LS_01_BZ,
					(void*) (&rba_ComScl_RawSignal_LS_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_LS_01_CHK,
					(void*) (&rba_ComScl_RawSignal_LS_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_LS_Abbrechen,
					(void*) (&rba_ComScl_RawSignal_LS_Abbrechen_u8));

			Com_ReceiveSignal(ComSignal_LS_Codierung,
					(void*) (&rba_ComScl_RawSignal_LS_Codierung_u8));

			Com_ReceiveSignal(ComSignal_LS_Fehler,
					(void*) (&rba_ComScl_RawSignal_LS_Fehler_u8));

			Com_ReceiveSignal(ComSignal_LS_GRA_ACC_2stufig,
					(void*) (&rba_ComScl_RawSignal_LS_GRA_ACC_2stufig_u8));

			Com_ReceiveSignal(ComSignal_LS_Hauptschalter,
					(void*) (&rba_ComScl_RawSignal_LS_Hauptschalter_u8));

			Com_ReceiveSignal(ComSignal_LS_Limiter,
					(void*) (&rba_ComScl_RawSignal_LS_Limiter_u8));

			Com_ReceiveSignal(ComSignal_LS_Tip_Hoch,
					(void*) (&rba_ComScl_RawSignal_LS_Tip_Hoch_u8));

			Com_ReceiveSignal(ComSignal_LS_Tip_Runter,
					(void*) (&rba_ComScl_RawSignal_LS_Tip_Runter_u8));

			Com_ReceiveSignal(ComSignal_LS_Tip_Setzen,
					(void*) (&rba_ComScl_RawSignal_LS_Tip_Setzen_u8));

			Com_ReceiveSignal(ComSignal_LS_Tip_Stufe_2,
					(void*) (&rba_ComScl_RawSignal_LS_Tip_Stufe_2_u8));

			Com_ReceiveSignal(ComSignal_LS_Tip_Wiederaufnahme,
					(void*) (&rba_ComScl_RawSignal_LS_Tip_Wiederaufnahme_u8));

			Com_ReceiveSignal(ComSignal_LS_Tiptronic_Fehler,
					(void*) (&rba_ComScl_RawSignal_LS_Tiptronic_Fehler_u8));

			Com_ReceiveSignal(ComSignal_LS_Typ_Hauptschalter,
					(void*) (&rba_ComScl_RawSignal_LS_Typ_Hauptschalter_u8));

			Com_ReceiveSignal(ComSignal_LS_Verstellung_Zeitluecke,
					(void*) (&rba_ComScl_RawSignal_LS_Verstellung_Zeitluecke_u8));

			Com_ReceiveSignal(ComSignal_MFL_M_Taste,
					(void*) (&rba_ComScl_RawSignal_MFL_M_Taste_u8));

			Com_ReceiveSignal(ComSignal_MFL_Tip_Down,
					(void*) (&rba_ComScl_RawSignal_MFL_Tip_Down_u8));

			Com_ReceiveSignal(ComSignal_MFL_Tip_Up,
					(void*) (&rba_ComScl_RawSignal_MFL_Tip_Up_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_LS_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_LS_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_LS_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_LS_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_LS_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: LWI_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_LWI_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_LWI_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_LWI_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_LWI_01_BZ,
					(void*) (&rba_ComScl_RawSignal_LWI_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_LWI_01_CHK,
					(void*) (&rba_ComScl_RawSignal_LWI_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_LWI_01_CRC,
					(void*) (&rba_ComScl_RawSignal_LWI_01_CRC_u8));

			Com_ReceiveSignal(ComSignal_LWI_Lenkradw_Geschw,
					(void*) (&rba_ComScl_RawSignal_LWI_Lenkradw_Geschw_u16));

			Com_ReceiveSignal(ComSignal_LWI_Lenkradwinkel,
					(void*) (&rba_ComScl_RawSignal_LWI_Lenkradwinkel_u16));

			Com_ReceiveSignal(ComSignal_LWI_QBit_Lenkradwinkel,
					(void*) (&rba_ComScl_RawSignal_LWI_QBit_Lenkradwinkel_u8));

			Com_ReceiveSignal(ComSignal_LWI_QBit_Sub_Daten,
					(void*) (&rba_ComScl_RawSignal_LWI_QBit_Sub_Daten_u8));

			Com_ReceiveSignal(ComSignal_LWI_Sensorstatus,
					(void*) (&rba_ComScl_RawSignal_LWI_Sensorstatus_u8));

			Com_ReceiveSignal(ComSignal_LWI_Sub_Daten,
					(void*) (&rba_ComScl_RawSignal_LWI_Sub_Daten_u16));

			Com_ReceiveSignal(ComSignal_LWI_VZ_Lenkradw_Geschw,
					(void*) (&rba_ComScl_RawSignal_LWI_VZ_Lenkradw_Geschw_u8));

			Com_ReceiveSignal(ComSignal_LWI_VZ_Lenkradwinkel,
					(void*) (&rba_ComScl_RawSignal_LWI_VZ_Lenkradwinkel_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_LWI_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_LWI_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_LWI_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_LWI_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: Licht_hinten_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_Licht_hinten_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_Licht_hinten_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_Licht_hinten_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_BCM2_Bremsl_durch_ECD,
					(void*) (&rba_ComScl_RawSignal_BCM2_Bremsl_durch_ECD_u8));

			Com_ReceiveSignal(ComSignal_LH_3_Bremsl_def,
					(void*) (&rba_ComScl_RawSignal_LH_3_Bremsl_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Aussenlicht_def,
					(void*) (&rba_ComScl_RawSignal_LH_Aussenlicht_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Blinker_HL_akt,
					(void*) (&rba_ComScl_RawSignal_LH_Blinker_HL_akt_u8));

			Com_ReceiveSignal(ComSignal_LH_Blinker_HR_akt,
					(void*) (&rba_ComScl_RawSignal_LH_Blinker_HR_akt_u8));

			Com_ReceiveSignal(ComSignal_LH_Blinker_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Blinker_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Blinker_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Blinker_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Brems_Blk_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Brems_Blk_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Brems_Blk_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Brems_Blk_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Bremsl_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Bremsl_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Bremsl_li_ges_def,
					(void*) (&rba_ComScl_RawSignal_LH_Bremsl_li_ges_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Bremsl_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Bremsl_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Bremsl_re_ges_def,
					(void*) (&rba_ComScl_RawSignal_LH_Bremsl_re_ges_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Bremslicht_H_aktiv,
					(void*) (&rba_ComScl_RawSignal_LH_Bremslicht_H_aktiv_u8));

			Com_ReceiveSignal(ComSignal_LH_Kennzl_def,
					(void*) (&rba_ComScl_RawSignal_LH_Kennzl_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Nebel_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Nebel_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Nebel_mi_def,
					(void*) (&rba_ComScl_RawSignal_LH_Nebel_mi_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Nebel_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Nebel_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Nebelschluss_aktiv,
					(void*) (&rba_ComScl_RawSignal_LH_Nebelschluss_aktiv_u8));

			Com_ReceiveSignal(ComSignal_LH_Parklicht_HL_aktiv,
					(void*) (&rba_ComScl_RawSignal_LH_Parklicht_HL_aktiv_u8));

			Com_ReceiveSignal(ComSignal_LH_Parklicht_HR_aktiv,
					(void*) (&rba_ComScl_RawSignal_LH_Parklicht_HR_aktiv_u8));

			Com_ReceiveSignal(ComSignal_LH_Rueckf_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Rueckf_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Rueckf_mi_def,
					(void*) (&rba_ComScl_RawSignal_LH_Rueckf_mi_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Rueckf_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Rueckf_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Rueckfahrlicht_aktiv,
					(void*) (&rba_ComScl_RawSignal_LH_Rueckfahrlicht_aktiv_u8));

			Com_ReceiveSignal(ComSignal_LH_SL_BRL_BLK_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_SL_BRL_BLK_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_SL_BRL_BLK_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_SL_BRL_BLK_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Schluss_Brems_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Schluss_Brems_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Schluss_Brems_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Schluss_Brems_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Schluss_Nebel_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Schluss_Nebel_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Schluss_Nebel_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Schluss_Nebel_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Schlusslicht_li_def,
					(void*) (&rba_ComScl_RawSignal_LH_Schlusslicht_li_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Schlusslicht_re_def,
					(void*) (&rba_ComScl_RawSignal_LH_Schlusslicht_re_def_u8));

			Com_ReceiveSignal(ComSignal_LH_Standlicht_H_aktiv,
					(void*) (&rba_ComScl_RawSignal_LH_Standlicht_H_aktiv_u8));

			Com_ReceiveSignal(ComSignal_Licht_hinten_01_BZ,
					(void*) (&rba_ComScl_RawSignal_Licht_hinten_01_BZ_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_Licht_hinten_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_Licht_hinten_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_Licht_hinten_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_Licht_hinten_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: OBD_Tankgeber_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer =
			g_TransferData_Producer[RxPduFlagsId_OBD_Tankgeber_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_OBD_Tankgeber_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_OBD_Tankgeber_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_OBD_TG_F_Status_1,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_F_Status_1_u8));

			Com_ReceiveSignal(ComSignal_OBD_TG_F_Status_2,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_F_Status_2_u8));

			Com_ReceiveSignal(ComSignal_OBD_TG_F_Status_3,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_F_Status_3_u8));

			Com_ReceiveSignal(ComSignal_OBD_TG_F_Status_4,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_F_Status_4_u8));

			Com_ReceiveSignal(ComSignal_OBD_TG_Sens_Rohwert_1,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_1_u16));

			Com_ReceiveSignal(ComSignal_OBD_TG_Sens_Rohwert_2,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_2_u16));

			Com_ReceiveSignal(ComSignal_OBD_TG_Sens_Rohwert_3,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_3_u16));

			Com_ReceiveSignal(ComSignal_OBD_TG_Sens_Rohwert_4,
					(void*) (&rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_4_u16));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_OBD_Tankgeber_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_OBD_Tankgeber_01] =
					(uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_OBD_Tankgeber_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_OBD_Tankgeber_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: SCU_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_SCU_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_SCU_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_SCU_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_SCU_01_BZ,
					(void*) (&rba_ComScl_RawSignal_SCU_01_BZ_u8));

			Com_ReceiveSignal(ComSignal_SCU_01_CHK,
					(void*) (&rba_ComScl_RawSignal_SCU_01_CHK_u8));

			Com_ReceiveSignal(ComSignal_SCU_01_CRC,
					(void*) (&rba_ComScl_RawSignal_SCU_01_CRC_u8));

			Com_ReceiveSignal(ComSignal_SCU_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_SCU_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_SCU_Soll_Ue_Winkel,
					(void*) (&rba_ComScl_RawSignal_SCU_Soll_Ue_Winkel_u16));

			Com_ReceiveSignal(ComSignal_SCU_Status,
					(void*) (&rba_ComScl_RawSignal_SCU_Status_u8));

			Com_ReceiveSignal(ComSignal_SCU_Ue_Winkel_ADS,
					(void*) (&rba_ComScl_RawSignal_SCU_Ue_Winkel_ADS_u16));

			Com_ReceiveSignal(ComSignal_SCU_VZ_Soll_Ue_Winkel,
					(void*) (&rba_ComScl_RawSignal_SCU_VZ_Soll_Ue_Winkel_u8));

			Com_ReceiveSignal(ComSignal_SCU_VZ_Ue_Winkel_ADS,
					(void*) (&rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8));

			Com_ReceiveSignal(ComSignal_SCU_max_Gradient,
					(void*) (&rba_ComScl_RawSignal_SCU_max_Gradient_u16));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_SCU_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_SCU_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_SCU_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_SCU_01;
	}

	/*-----------------------------------------------------------------------*/
	/* PDU name: STH_01 */
	/*-----------------------------------------------------------------------*/
	/* Get producer data */
	l_TransferData_Producer = g_TransferData_Producer[RxPduFlagsId_STH_01];
	/* New PDU due to different data? */
	if (l_TransferData_Producer
			!= g_TransferData_Consumer[RxPduFlagsId_STH_01]) {
		uint32 l_RxCounter = 0;

		/* Following code block needs to be processed atomic to ensure consistency */
		do {
			/* Update producer data */
			l_TransferData_Producer =
					g_TransferData_Producer[RxPduFlagsId_STH_01];
			/* Copy COM signals to state messages */

			Com_ReceiveSignal(ComSignal_STH_EKP_Anst,
					(void*) (&rba_ComScl_RawSignal_STH_EKP_Anst_u8));

			Com_ReceiveSignal(ComSignal_STH_Fehlerstatus,
					(void*) (&rba_ComScl_RawSignal_STH_Fehlerstatus_u8));

			Com_ReceiveSignal(ComSignal_STH_Funk_aus,
					(void*) (&rba_ComScl_RawSignal_STH_Funk_aus_u8));

			Com_ReceiveSignal(ComSignal_STH_Funk_ein,
					(void*) (&rba_ComScl_RawSignal_STH_Funk_ein_u8));

			Com_ReceiveSignal(ComSignal_STH_Geblaese,
					(void*) (&rba_ComScl_RawSignal_STH_Geblaese_u8));

			Com_ReceiveSignal(ComSignal_STH_Heizleistung,
					(void*) (&rba_ComScl_RawSignal_STH_Heizleistung_u8));

			Com_ReceiveSignal(ComSignal_STH_KD_Fehler,
					(void*) (&rba_ComScl_RawSignal_STH_KD_Fehler_u8));

			Com_ReceiveSignal(ComSignal_STH_KVS,
					(void*) (&rba_ComScl_RawSignal_STH_KVS_u16));

			Com_ReceiveSignal(ComSignal_STH_KVS_Ueberlauf,
					(void*) (&rba_ComScl_RawSignal_STH_KVS_Ueberlauf_u8));

			Com_ReceiveSignal(ComSignal_STH_LED,
					(void*) (&rba_ComScl_RawSignal_STH_LED_u8));

			Com_ReceiveSignal(ComSignal_STH_Motorvorwaermung,
					(void*) (&rba_ComScl_RawSignal_STH_Motorvorwaermung_u8));

			Com_ReceiveSignal(ComSignal_STH_Pumpe_ein,
					(void*) (&rba_ComScl_RawSignal_STH_Pumpe_ein_u8));

			Com_ReceiveSignal(ComSignal_STH_Servicemode,
					(void*) (&rba_ComScl_RawSignal_STH_Servicemode_u8));

			Com_ReceiveSignal(ComSignal_STH_Start_folgt,
					(void*) (&rba_ComScl_RawSignal_STH_Start_folgt_u8));

			Com_ReceiveSignal(ComSignal_STH_Ventiloeffnungszeit,
					(void*) (&rba_ComScl_RawSignal_STH_Ventiloeffnungszeit_u8));

			Com_ReceiveSignal(ComSignal_STH_Waermeeintrag,
					(void*) (&rba_ComScl_RawSignal_STH_Waermeeintrag_u8));

			Com_ReceiveSignal(ComSignal_STH_Wassertemp,
					(void*) (&rba_ComScl_RawSignal_STH_Wassertemp_u8));

			Com_ReceiveSignal(ComSignal_STH_Zusatzheizung,
					(void*) (&rba_ComScl_RawSignal_STH_Zusatzheizung_u8));

			Com_ReceiveSignal(ComSignal_STH_war_aktiv,
					(void*) (&rba_ComScl_RawSignal_STH_war_aktiv_u8));

			l_RxCounter++;
		} while ((l_TransferData_Producer
				!= g_TransferData_Producer[RxPduFlagsId_STH_01])
				&& (l_RxCounter < 2));
		/* Update PDU flags */{
			uint32 l_Flags; /* Init local flags variable */
			l_Flags = g_ComScl_RxPduFlags[RxPduFlagsId_STH_01]; /* Reset flags: Timeout, DLC, CHK, AC, Indication */
			ComScl_ResBit(l_Flags,
					(C_ComSclFlag_TO | C_ComSclFlag_DLC | C_ComSclFlag_CHK
							| C_ComSclFlag_AC | C_ComSclFlag_Indication)); /* No data corruption? */
			if ((l_TransferData_Producer
					& (C_ComSclFlag_TransferCHK | C_ComSclFlag_TransferAC))
					== 0) { /* Set Indication and RxOnceEval flag for use in SCL */
				ComScl_SetBit(l_Flags,
						(C_ComSclFlag_Indication | C_ComSclFlag_RxOnceEval));
			} /* Transfer error flags and set RxOnceUnEval flag */
			ComScl_SetBit(l_Flags,
					((l_TransferData_Producer
							& (C_ComSclFlag_TransferCHK
									| C_ComSclFlag_TransferAC
									| C_ComSclFlag_TransferDLC))
							| C_ComSclFlag_RxOnceUnEval)); /* Write PDU flags */
			g_ComScl_RxPduFlags[RxPduFlagsId_STH_01] = (uint8) l_Flags;
		}
		/* Save transfer data */
		g_TransferData_Consumer[RxPduFlagsId_STH_01] =
				(uint8) l_TransferData_Producer;
	} else {
		/* Reset RxIndication flag for use in SCL */
		ComScl_ResRxPduIndication_STH_01;
	}

}

