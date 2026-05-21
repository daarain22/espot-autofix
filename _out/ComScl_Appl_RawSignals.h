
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
#ifndef COMSCL_RAWSIGNALS_H
#define COMSCL_RAWSIGNALS_H

/* PRIVATE_INTERFACES:      */
/* PRIVATE_INTERFACES_END:  */

/* PUBLIC_INTERFACES:       */
#include "rba_Nds_CommonSettings.h"
/* PUBLIC_INTERFACES_END:   */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/* PRIVATE_ELEMENTS:       */
/* PRIVATE_ELEMENTS_END:   */

/* PUBLIC_ELEMENTS:        */

/****************************************************************************/

/* PDU name: ACC_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_ACC_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_ACC_01_BZ_u8;

extern uint8 rba_ComScl_RawSignal_ACC_zul_Regelabw_unten_u8;

extern uint16 rba_ComScl_RawSignal_ACC_Sollbeschleunigung_u16;

extern uint8 rba_ComScl_RawSignal_ACC_zul_Regelabw_oben_u8;

extern uint8 rba_ComScl_RawSignal_ACC_neg_Sollbeschl_Grad_u8;

extern uint8 rba_ComScl_RawSignal_ACC_pos_Sollbeschl_Grad_u8;

extern boolean rba_ComScl_RawSignal_ACC_KD_Fehler_u8;

extern boolean rba_ComScl_RawSignal_ACC_Anhalten_u8;

extern uint8 rba_ComScl_RawSignal_ACC_Dynamik_u8;

extern uint8 rba_ComScl_RawSignal_ACC_Status_ACC_u8;

extern boolean rba_ComScl_RawSignal_ACC_Minimale_Bremsung_u8;

/****************************************************************************/

/* PDU name: Airbag_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_Airbag_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_Airbag_01_BZ_u8;

extern uint8 rba_ComScl_RawSignal_AB_RGS_Anst_u8;

extern boolean rba_ComScl_RawSignal_AB_Front_Crash_u8;

extern boolean rba_ComScl_RawSignal_AB_Heck_Crash_u8;

extern boolean rba_ComScl_RawSignal_AB_SF_Crash_u8;

extern boolean rba_ComScl_RawSignal_AB_SB_Crash_u8;

extern boolean rba_ComScl_RawSignal_AB_Rollover_Crash_u8;

extern uint8 rba_ComScl_RawSignal_AB_Crash_Int_u8;

extern boolean rba_ComScl_RawSignal_AB_Lampe_u8;

extern boolean rba_ComScl_RawSignal_AB_Deaktiviert_u8;

extern boolean rba_ComScl_RawSignal_AB_VB_deaktiviert_u8;

extern boolean rba_ComScl_RawSignal_AB_Systemfehler_u8;

extern boolean rba_ComScl_RawSignal_AB_Diagnose_u8;

extern boolean rba_ComScl_RawSignal_AB_Stellgliedtest_u8;

extern uint8 rba_ComScl_RawSignal_AB_Erh_Auf_VB_u8;

extern boolean rba_ComScl_RawSignal_AB_Gurtwarn_VF_u8;

extern boolean rba_ComScl_RawSignal_AB_Gurtwarn_VB_u8;

extern uint8 rba_ComScl_RawSignal_AB_Anzeige_Fussg_u8;

extern uint8 rba_ComScl_RawSignal_AB_Texte_AKS_u8;

extern boolean rba_ComScl_RawSignal_AB_PAO_Leuchte_Anf_u8;

extern uint8 rba_ComScl_RawSignal_void_Byte_01_u8;

extern uint8 rba_ComScl_RawSignal_void_Byte_02_u8;

extern uint8 rba_ComScl_RawSignal_void_Byte_03_u8;

extern boolean rba_ComScl_RawSignal_AB_KD_Fehler_u8;

/****************************************************************************/

/* PDU name: Airbag_02 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_AB_Belegung_VB_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_FA_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_BF_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_Reihe2_FA_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_Reihe2_MI_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_Reihe2_BF_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_Reihe3_FA_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_Reihe3_MI_u8;

extern uint8 rba_ComScl_RawSignal_AB_Gurtschloss_Reihe3_BF_u8;

extern uint8 rba_ComScl_RawSignal_AB_Sitzpos_Sens_FA_u8;

extern uint8 rba_ComScl_RawSignal_AB_Sitzpos_Sens_BF_u8;

/****************************************************************************/

/* PDU name: Anhaenger_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_AAG_BZ_u8;

extern boolean rba_ComScl_RawSignal_AAG_Bremsl_durch_ECD_u8;

extern boolean rba_ComScl_RawSignal_AAG_Anhaenger_abgesteckt_u8;

extern boolean rba_ComScl_RawSignal_AAG_NSL_aktiv_u8;

extern boolean rba_ComScl_RawSignal_AAG_Anhaenger_erkannt_u8;

extern boolean rba_ComScl_RawSignal_AAG_Blinker_H_aktiv_u8;

extern boolean rba_ComScl_RawSignal_AAG_Blinker_HL_def_u8;

extern boolean rba_ComScl_RawSignal_AAG_Blinker_HR_def_u8;

extern boolean rba_ComScl_RawSignal_AAG_Bremslicht_H_def_u8;

extern boolean rba_ComScl_RawSignal_AAG_Schlusslicht_HL_def_u8;

extern boolean rba_ComScl_RawSignal_AAG_Schlusslicht_HR_def_u8;

extern boolean rba_ComScl_RawSignal_AAG_KD_Fehler_u8;

extern uint8 rba_ComScl_RawSignal_AAG_AVS_Fehler_u8;

extern uint8 rba_ComScl_RawSignal_AAG_AVS_Stati_u8;

/****************************************************************************/

/* PDU name: BEM_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_BEM_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_BEM_01_BZ_u8;

extern uint8 rba_ComScl_RawSignal_BEM_P_Generator_u8;

extern uint8 rba_ComScl_RawSignal_BEM_n_LLA_u8;

extern uint8 rba_ComScl_RawSignal_BEM_01_Abschaltstufen_u8;

extern boolean rba_ComScl_RawSignal_BEM_Anf_KL_u8;

extern uint8 rba_ComScl_RawSignal_BEM_StartStopp_Info_u8;

/****************************************************************************/

/* PDU name: Charisma_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_CHA_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_CHA_01_BZ_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Systemstatus_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_MO_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_GE_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_ST_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_SCU_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_DR_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_QS_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_AFS_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_RGS_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_EPS_u8;

extern uint8 rba_ComScl_RawSignal_CHA_Ziel_FahrPr_ACC_u8;

/****************************************************************************/

/* PDU name: Diagnose_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_DGN_Verlernzaehler_u8;

extern uint32 rba_ComScl_RawSignal_KBI_Kilometerstand_Diagnose_01_u32;

extern uint8 rba_ComScl_RawSignal_UH_Jahr_u8;

extern uint8 rba_ComScl_RawSignal_UH_Monat_u8;

extern uint8 rba_ComScl_RawSignal_UH_Tag_u8;

extern uint8 rba_ComScl_RawSignal_UH_Stunde_u8;

extern uint8 rba_ComScl_RawSignal_UH_Minute_u8;

extern uint8 rba_ComScl_RawSignal_UH_Sekunde_u8;

extern boolean rba_ComScl_RawSignal_Kombi_02_alt_u8;

extern boolean rba_ComScl_RawSignal_Uhrzeit_01_alt_u8;

/****************************************************************************/

/* PDU name: EPB_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_EPB_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_EPB_01_BZ_u8;

extern boolean rba_ComScl_RawSignal_EPB_QBit_Laengsbeschleunigung_u8;

extern boolean rba_ComScl_RawSignal_EPB_QBit_Pedalweg_Kuppl_u8;

extern boolean rba_ComScl_RawSignal_EPB_BCM2_Motor_Wakeup_u8;

extern boolean rba_ComScl_RawSignal_EPB_Freig_Verzoeg_Anf_u8;

extern uint8 rba_ComScl_RawSignal_EPB_Verzoeg_Anf_u8;

extern uint8 rba_ComScl_RawSignal_EPB_Laengsbeschleunigung_u8;

extern uint8 rba_ComScl_RawSignal_EPB_Pedalweg_Kuppl_u8;

extern boolean rba_ComScl_RawSignal_EPB_Anfahrwunsch_erkannt_u8;

extern uint8 rba_ComScl_RawSignal_EPB_Fehlerstatus_u8;

extern uint8 rba_ComScl_RawSignal_EPB_Schalterposition_u8;

extern boolean rba_ComScl_RawSignal_EPB_QBit_Schalterpos_u8;

extern boolean rba_ComScl_RawSignal_EPB_Konsistenz_ACC_u8;

extern uint8 rba_ComScl_RawSignal_EPB_Spannkraft_u8;

extern uint8 rba_ComScl_RawSignal_EPB_Status_u8;

extern boolean rba_ComScl_RawSignal_EPB_KD_Fehler_u8;

/****************************************************************************/

/* PDU name: ESP_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_ESP_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_ESP_01_BZ_u8;

extern uint16 rba_ComScl_RawSignal_ASR_Moment_langsam_u16;

extern uint16 rba_ComScl_RawSignal_ASR_MSR_Moment_schnell_u16;

extern uint16 rba_ComScl_RawSignal_ESP_v_Signal_u16;

extern boolean rba_ComScl_RawSignal_ASR_Tastung_passiv_u8;

extern boolean rba_ComScl_RawSignal_ESP_Tastung_passiv_u8;

extern boolean rba_ComScl_RawSignal_ESP_Systemstatus_u8;

extern uint8 rba_ComScl_RawSignal_ASR_Schalteingriff_u8;

extern boolean rba_ComScl_RawSignal_OBD_Schlechtweg_u8;

extern boolean rba_ComScl_RawSignal_OBD_QBit_Schlechtweg_u8;

extern boolean rba_ComScl_RawSignal_ESP_QBit_v_Signal_u8;

extern boolean rba_ComScl_RawSignal_ABS_Bremsung_u8;

extern boolean rba_ComScl_RawSignal_ASR_Anf_u8;

extern boolean rba_ComScl_RawSignal_MSR_Anf_u8;

extern boolean rba_ComScl_RawSignal_EBV_Eingriff_u8;

extern boolean rba_ComScl_RawSignal_EDS_Eingriff_u8;

extern boolean rba_ComScl_RawSignal_ESP_Eingriff_u8;

extern boolean rba_ComScl_RawSignal_ESP_ASP_u8;

extern boolean rba_ComScl_RawSignal_ESP_KD_Fehler_u8;

/****************************************************************************/

/* PDU name: ESP_02 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_ESP_02_CHK_u8;

extern uint8 rba_ComScl_RawSignal_ESP_02_BZ_u8;

extern boolean rba_ComScl_RawSignal_ESP_QBit_Gierrate_u8;

extern boolean rba_ComScl_RawSignal_ESP_QBit_Laengsbeschl_u8;

extern boolean rba_ComScl_RawSignal_ESP_QBit_Querb_u8;

extern boolean rba_ComScl_RawSignal_ESP_Stillstandsflag_u8;

extern uint8 rba_ComScl_RawSignal_ESP_Querbeschleunigung_u8;

extern uint16 rba_ComScl_RawSignal_ESP_Laengsbeschl_u16;

extern uint8 rba_ComScl_RawSignal_ESP_Verteil_Wankmom_u8;

extern boolean rba_ComScl_RawSignal_ESP_QBit_Anf_Vert_Wank_u8;

extern uint16 rba_ComScl_RawSignal_ESP_Gierrate_u16;

extern boolean rba_ComScl_RawSignal_ESP_VZ_Gierrate_u8;

extern boolean rba_ComScl_RawSignal_ESP_Notbremsanzeige_u8;

extern uint8 rba_ComScl_RawSignal_void_Byte_11_u8;

/****************************************************************************/

/* PDU name: ESP_03 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_ESP_03_CHK_u8;

extern uint8 rba_ComScl_RawSignal_ESP_03_BZ_u8;

extern boolean rba_ComScl_RawSignal_ESP_VL_FR_u8;

extern boolean rba_ComScl_RawSignal_ESP_VR_FR_u8;

extern boolean rba_ComScl_RawSignal_ESP_HL_FR_u8;

extern boolean rba_ComScl_RawSignal_ESP_HR_FR_u8;

extern uint16 rba_ComScl_RawSignal_ESP_VL_Radgeschw_u16;

extern uint16 rba_ComScl_RawSignal_ESP_VR_Radgeschw_u16;

extern uint16 rba_ComScl_RawSignal_ESP_HL_Radgeschw_u16;

extern uint16 rba_ComScl_RawSignal_ESP_HR_Radgeschw_u16;

/****************************************************************************/

/* PDU name: ESP_05 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_ESP_05_CHK_u8;

extern uint8 rba_ComScl_RawSignal_ESP_05_BZ_u8;

extern boolean rba_ComScl_RawSignal_ESP_QBit_Bremsdruck_u8;

extern boolean rba_ComScl_RawSignal_ESP_QBit_Fahrer_bremst_u8;

extern uint8 rba_ComScl_RawSignal_ESP_Schwelle_Unterdruck_u8;

extern uint16 rba_ComScl_RawSignal_ESP_Bremsdruck_u16;

extern boolean rba_ComScl_RawSignal_ESP_Fahrer_bremst_u8;

extern boolean rba_ComScl_RawSignal_ESP_Verz_TSK_aktiv_u8;

extern boolean rba_ComScl_RawSignal_ESP_Lenkeingriff_ADS_u8;

extern boolean rba_ComScl_RawSignal_ESP_Konsistenz_TSK_u8;

extern boolean rba_ComScl_RawSignal_ESP_Bremsruck_AWV2_u8;

extern boolean rba_ComScl_RawSignal_ESP_Konsistenz_AWV2_u8;

extern boolean rba_ComScl_RawSignal_ECD_Fehler_u8;

extern boolean rba_ComScl_RawSignal_ECD_nicht_verfuegbar_u8;

extern boolean rba_ComScl_RawSignal_ESP_Status_Bremsentemp_u8;

extern boolean rba_ComScl_RawSignal_ESP_Autohold_Standby_u8;

extern boolean rba_ComScl_RawSignal_ESP_HDC_Standby_u8;

extern boolean rba_ComScl_RawSignal_ESP_HBA_aktiv_u8;

extern boolean rba_ComScl_RawSignal_ESP_Prefill_ausgeloest_u8;

extern boolean rba_ComScl_RawSignal_ESP_Rueckwaertsfahrt_erkannt_u8;

extern uint8 rba_ComScl_RawSignal_ESP_StartStopp_Info_u8;

extern boolean rba_ComScl_RawSignal_ESP_Eingr_HL_u8;

extern boolean rba_ComScl_RawSignal_ESP_Eingr_HR_u8;

extern boolean rba_ComScl_RawSignal_ESP_Eingr_VL_u8;

extern boolean rba_ComScl_RawSignal_ESP_Eingr_VR_u8;

extern uint8 rba_ComScl_RawSignal_ESP_BKV_Unterdruck_u8;

extern boolean rba_ComScl_RawSignal_ESP_Autohold_aktiv_u8;

extern boolean rba_ComScl_RawSignal_ESP_FStatus_Anfahrhilfe_u8;

extern boolean rba_ComScl_RawSignal_ESP_Verz_EPB_aktiv_u8;

extern boolean rba_ComScl_RawSignal_ECD_Bremslicht_u8;

extern boolean rba_ComScl_RawSignal_ESP_Verzoeg_EPB_verf_u8;

extern boolean rba_ComScl_RawSignal_ESP_Status_Bremsdruck_u8;

extern uint8 rba_ComScl_RawSignal_ESP_Anforderung_EPB_u8;

/****************************************************************************/

/* PDU name: Einheiten_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_KBI_Einheit_Datum_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Einheit_Druck_u8;

extern boolean rba_ComScl_RawSignal_KBI_Einheit_Streckenanz_u8;

extern boolean rba_ComScl_RawSignal_KBI_MFA_v_Einheit_02_u8;

extern boolean rba_ComScl_RawSignal_KBI_Einheit_Temp_u8;

extern boolean rba_ComScl_RawSignal_KBI_Einheit_Uhrzeit_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Einheit_Verbrauch_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Einheit_Volumen_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Einheit_Sprache_u8;

/****************************************************************************/

/* PDU name: Gateway_05 */
/****************************************************************************/

extern boolean rba_ComScl_RawSignal_BCM1_02_alt_u8;

extern boolean rba_ComScl_RawSignal_Wischer_01_alt_u8;

extern boolean rba_ComScl_RawSignal_Klima_02_alt_u8;

extern boolean rba_ComScl_RawSignal_BCM1_01_alt_u8;

extern boolean rba_ComScl_RawSignal_ESP_07_alt_u8;

extern boolean rba_ComScl_RawSignal_TSG_BT_1_alt_u8;

extern boolean rba_ComScl_RawSignal_TSG_HL_1_alt_u8;

extern boolean rba_ComScl_RawSignal_TSG_HR_1_alt_u8;

extern boolean rba_ComScl_RawSignal_Motor_02_alt_u8;

extern boolean rba_ComScl_RawSignal_Klima_Sensor_02_alt_u8;

extern boolean rba_ComScl_RawSignal_TSG_FT_1_alt_u8;

extern boolean rba_ComScl_RawSignal_Motor_05_alt_u8;

extern boolean rba_ComScl_RawSignal_QSP_01_alt_u8;

extern boolean rba_ComScl_RawSignal_Parkhilfe_01_alt_u8;

extern boolean rba_ComScl_RawSignal_Fahrwerk_02_alt_u8;

extern boolean rba_ComScl_RawSignal_GW_05_va_27_u8;

extern boolean rba_ComScl_RawSignal_BCM1_MH_WIV_Schalter_u8;

extern boolean rba_ComScl_RawSignal_Wischer_vorne_aktiv_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Rueckfahrlicht_Schalter_u8;

extern boolean rba_ComScl_RawSignal_MO_Status_Normalbetrieb_01_u8;

extern boolean rba_ComScl_RawSignal_KL_Zuheizer_Freigabe_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Vorwaertsgang_eingelegt_u8;

extern uint8 rba_ComScl_RawSignal_ESP_Codierung_ADS_u8;

extern uint8 rba_ComScl_RawSignal_QSP_StartStopp_Info_u8;

extern uint8 rba_ComScl_RawSignal_FA_StartStopp_Info_u8;

extern uint8 rba_ComScl_RawSignal_PH_StartStopp_Info_u8;

extern boolean rba_ComScl_RawSignal_KL_Beschlagsgefahr_u8;

extern boolean rba_ComScl_RawSignal_BCM1_GLW_Fernlicht_Anf_u8;

extern boolean rba_ComScl_RawSignal_BCM1_RFahrlicht_Fzg_Anf_u8;

extern boolean rba_ComScl_RawSignal_FT_Tuer_geoeffnet_u8;

extern boolean rba_ComScl_RawSignal_MO_Handshake_STH_u8;

extern boolean rba_ComScl_RawSignal_FT_Sperrklinke_u8;

extern uint8 rba_ComScl_RawSignal_BCM1_OBD_FStatus_ATemp_u8;

extern uint8 rba_ComScl_RawSignal_BCM1_Aussen_Temp_ungef_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Oeldruck_Schalter_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Oeldruck_Schalter_2_u8;

extern boolean rba_ComScl_RawSignal_BT_Tuer_geoeffnet_u8;

extern boolean rba_ComScl_RawSignal_HL_Tuer_geoeffnet_u8;

extern boolean rba_ComScl_RawSignal_HR_Tuer_geoeffnet_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Adaptive_Lichtvert_Anf_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Gleitende_Leuchtw_Anf_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Schalter_StartStopp_u8;

/****************************************************************************/

/* PDU name: Gateway_11 */
/****************************************************************************/

extern boolean rba_ComScl_RawSignal_SMLS_01_alt_u8;

extern boolean rba_ComScl_RawSignal_HUD_01_alt_u8;

extern boolean rba_ComScl_RawSignal_BCM1_01_alt_Gateway_11_u8;

extern boolean rba_ComScl_RawSignal_BCM1_02_alt_Gateway_11_u8;

extern boolean rba_ComScl_RawSignal_BCM2_02_alt_u8;

extern boolean rba_ComScl_RawSignal_HYB_Anf_E_Mode_alt_u8;

extern boolean rba_ComScl_RawSignal_BCM1_04_alt_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_17_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_20_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_21_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_22_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_23_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_24_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_25_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_26_u8;

extern boolean rba_ComScl_RawSignal_GW_11_va_27_u8;

extern boolean rba_ComScl_RawSignal_BH_Blinker_li_u8;

extern boolean rba_ComScl_RawSignal_BH_Blinker_re_u8;

extern boolean rba_ComScl_RawSignal_BM_Autobahn_u8;

extern boolean rba_ComScl_RawSignal_BH_Fernlicht_u8;

extern boolean rba_ComScl_RawSignal_BH_Lichthupe_u8;

extern boolean rba_ComScl_RawSignal_BCM1_MH_Schalter_u8;

extern boolean rba_ComScl_RawSignal_HYB_Anf_E_Mode_u8;

extern boolean rba_ComScl_RawSignal_HUD_NV_in_Anzeige_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Touristen_Licht_Anf_u8;

extern boolean rba_ComScl_RawSignal_LV_Abblendlicht_li_def_u8;

extern boolean rba_ComScl_RawSignal_LV_Abblendlicht_re_def_u8;

extern boolean rba_ComScl_RawSignal_LV_Abblendlicht_Anzeige_u8;

extern boolean rba_ComScl_RawSignal_LV_AFL_aktiv_Anzeige_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Licht_Dunkelheit_aktiv_u8;

extern boolean rba_ComScl_RawSignal_LV_Nebelschlusslicht_Anzeige_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Linksverkehr_u8;

extern boolean rba_ComScl_RawSignal_BCM2_P_verriegelt_u8;

extern uint8 rba_ComScl_RawSignal_BCM1_LDS_Stellung_u8;

extern boolean rba_ComScl_RawSignal_BCM1_Allwetterlicht_Anf_u8;

/****************************************************************************/

/* PDU name: Getriebe_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_Getriebe_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_Getriebe_01_BZ_u8;

extern boolean rba_ComScl_RawSignal_GE_Schaltvorgang_u8;

extern uint8 rba_ComScl_RawSignal_GE_Status_Kupplung_u8;

extern boolean rba_ComScl_RawSignal_GE_Verbot_Ausblendung_u8;

extern uint16 rba_ComScl_RawSignal_GE_MMom_Soll_u16;

extern uint8 rba_ComScl_RawSignal_GE_MMom_Status_u8;

extern boolean rba_ComScl_RawSignal_GE_Freig_Mmom_Soll_u8;

extern uint8 rba_ComScl_RawSignal_GE_Status_Schaltablauf_u8;

extern uint16 rba_ComScl_RawSignal_GE_MMom_Vorhalt_u16;

extern boolean rba_ComScl_RawSignal_GE_Freig_MMom_Vorhalt_u8;

extern boolean rba_ComScl_RawSignal_GE_KD_Fehler_u8;

/****************************************************************************/

/* PDU name: Getriebe_02 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_Getriebe_02_CHK_u8;

extern uint8 rba_ComScl_RawSignal_Getriebe_02_BZ_u8;

extern uint16 rba_ComScl_RawSignal_GE_Synchro_Wunschdrehz_u16;

extern uint8 rba_ComScl_RawSignal_GE_Synchro_Zeit_u8;

extern uint8 rba_ComScl_RawSignal_GE_Mom_Begr_Gradient_u8;

extern uint8 rba_ComScl_RawSignal_GE_Anheb_Solldrehz_Leerlauf_u8;

extern uint16 rba_ComScl_RawSignal_GE_Vorsteuermoment_u16;

extern boolean rba_ComScl_RawSignal_GE_Drehzahlmesser_Daempfung_u8;

extern boolean rba_ComScl_RawSignal_GE_Schubabschalt_Unt_u8;

extern boolean rba_ComScl_RawSignal_GE_Freigabe_Synchro_u8;

extern uint8 rba_ComScl_RawSignal_GE_HYB_DZ_Eingriff_u8;

/****************************************************************************/

/* PDU name: Getriebe_03 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_Getriebe_03_CHK_u8;

extern uint8 rba_ComScl_RawSignal_Getriebe_03_BZ_u8;

extern boolean rba_ComScl_RawSignal_GE_Freig_Langfr_Schutzmom_u8;

extern uint16 rba_ComScl_RawSignal_GE_Uefkt_u16;

extern uint8 rba_ComScl_RawSignal_GE_Zielgang_u8;

extern uint8 rba_ComScl_RawSignal_GE_StartStopp_Info_u8;

extern uint16 rba_ComScl_RawSignal_GE_Langfr_Schutzmom_u16;

extern boolean rba_ComScl_RawSignal_GE_reserv_Waehlhebel_u8;

extern uint8 rba_ComScl_RawSignal_GE_Waehlhebel_u8;

extern uint16 rba_ComScl_RawSignal_GE_Eingangsdrehz_u16;

extern boolean rba_ComScl_RawSignal_GE_Notlauf_u8;

extern boolean rba_ComScl_RawSignal_GE_Codierung_MSG_u8;

/****************************************************************************/

/* PDU name: Getriebe_04 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_GE_Index_Fahrwid_u8;

extern uint8 rba_ComScl_RawSignal_GE_Heizwunsch_u8;

extern boolean rba_ComScl_RawSignal_GE_OBD_Status_u8;

extern boolean rba_ComScl_RawSignal_GE_LFR_Adaption_u8;

extern uint8 rba_ComScl_RawSignal_GE_OBD_AbsperrVent_u8;

extern uint8 rba_ComScl_RawSignal_GE_Grenzkriechmoment_u8;

extern uint8 rba_ComScl_RawSignal_GE_Charisma_FahrPr_u8;

extern uint8 rba_ComScl_RawSignal_GE_Charisma_Status_u8;

extern uint8 rba_ComScl_RawSignal_GE_Charisma_Umschaltung_u8;

extern uint8 rba_ComScl_RawSignal_GE_Verlustmoment_u8;

extern uint16 rba_ComScl_RawSignal_GE_amax_moeglich_u16;

extern uint8 rba_ComScl_RawSignal_GE_Sumpftemperatur_u8;

/****************************************************************************/

/* PDU name: Kessy_02 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_KY_Funkschl_Nr_u8;

extern boolean rba_ComScl_RawSignal_KY_ID_Geb_autorisiert_u8;

extern boolean rba_ComScl_RawSignal_KY_ID_Geb_steckt_u8;

extern uint8 rba_ComScl_RawSignal_KY_FFB_Frequenz_u8;

extern boolean rba_ComScl_RawSignal_KY_HF_Aktiv_u8;

extern boolean rba_ComScl_RawSignal_KY_LF_Aktiv_u8;

extern boolean rba_ComScl_RawSignal_KY_ELV_verr_u8;

extern boolean rba_ComScl_RawSignal_KY_ELV_entr_u8;

extern boolean rba_ComScl_RawSignal_KY_ELV_enable_Anforderung_u8;

extern boolean rba_ComScl_RawSignal_KY_Valet_Parking_u8;

extern boolean rba_ComScl_RawSignal_KY_Keyless_Verbau_u8;

extern uint8 rba_ComScl_RawSignal_KY_FBS_Fahrer_Hinweise_u8;

extern boolean rba_ComScl_RawSignal_FBS_Warn_Lenkung_def_u8;

extern boolean rba_ComScl_RawSignal_FBS_Warn_LenkVerriegelung_def_u8;

extern boolean rba_ComScl_RawSignal_FBS_Warn_Schluessel_Batt_u8;

extern boolean rba_ComScl_RawSignal_FBS_Prio_Warn_04_u8;

extern boolean rba_ComScl_RawSignal_FBS_Prio_Warn_05_u8;

extern uint8 rba_ComScl_RawSignal_KY_KYL_Fahrer_Hinweise_u8;

extern boolean rba_ComScl_RawSignal_KYL_Warn_kein_Schluessel_u8;

extern boolean rba_ComScl_RawSignal_KYL_Warn_Kessy_defekt_u8;

extern boolean rba_ComScl_RawSignal_KY_KYL_Prio_Warn_03_u8;

extern boolean rba_ComScl_RawSignal_KY_KYL_Prio_Warn_04_u8;

extern boolean rba_ComScl_RawSignal_KY_KYL_Prio_Warn_05_u8;

extern uint8 rba_ComScl_RawSignal_KY_Schluessel_Soll_u8;

extern uint8 rba_ComScl_RawSignal_KY_Schluessel_Ist_u8;

extern boolean rba_ComScl_RawSignal_KY_WFS_Safe_u8;

extern uint8 rba_ComScl_RawSignal_KY_WFS_LZ_u8;

extern uint8 rba_ComScl_RawSignal_KY_StartStopp_Info_u8;

extern boolean rba_ComScl_RawSignal_FBS_KD_Fehler_u8;

/****************************************************************************/

/* PDU name: Klemmen_Status_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_Klemmen_Status_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_Klemmen_Status_01_BZ_u8;

extern boolean rba_ComScl_RawSignal_ZAS_Kl_S_u8;

extern boolean rba_ComScl_RawSignal_ZAS_Kl_15_u8;

extern boolean rba_ComScl_RawSignal_ZAS_Kl_X_u8;

extern boolean rba_ComScl_RawSignal_ZAS_Kl_50_u8;

/****************************************************************************/

/* PDU name: Klima_01 */
/****************************************************************************/

extern boolean rba_ComScl_RawSignal_KL_Drehz_Anh_u8;

extern boolean rba_ComScl_RawSignal_KL_Vorwarn_Komp_ein_u8;

extern boolean rba_ComScl_RawSignal_KL_Handshake_BEM_u8;

extern boolean rba_ComScl_RawSignal_KL_Komp_Moment_alt_u8;

extern boolean rba_ComScl_RawSignal_KL_Vorwarn_HHS_ein_u8;

extern boolean rba_ComScl_RawSignal_KL_Vorwarn_HFS_ein_u8;

extern boolean rba_ComScl_RawSignal_KL_Vorwarn_Zuheizer_ein_u8;

extern boolean rba_ComScl_RawSignal_KL_KD_Fehler_u8;

extern uint8 rba_ComScl_RawSignal_KL_Comp_rev_rq_u8;

extern uint8 rba_ComScl_RawSignal_KL_Last_Kompr_u8;

extern uint8 rba_ComScl_RawSignal_KL_Leistung_Hzg_Soll_u8;

extern uint8 rba_ComScl_RawSignal_KL_Anf_KL_u8;

extern boolean rba_ComScl_RawSignal_KL_4_Zonen_u8;

extern boolean rba_ComScl_RawSignal_KL_AC_Schalter_u8;

extern boolean rba_ComScl_RawSignal_KL_Zustand_u8;

extern uint8 rba_ComScl_RawSignal_KL_Thermomanagement_u8;

extern boolean rba_ComScl_RawSignal_KL_Comp_enable_u8;

extern uint8 rba_ComScl_RawSignal_KL_StartStopp_Info_u8;

extern uint8 rba_ComScl_RawSignal_KL_el_Zuheizer_Stufe_u8;

extern uint8 rba_ComScl_RawSignal_KL_Diag_Absperrvent_u8;

/****************************************************************************/

/* PDU name: Kombi_01 */
/****************************************************************************/

extern boolean rba_ComScl_RawSignal_KBI_ABS_Lampe_u8;

extern boolean rba_ComScl_RawSignal_KBI_ESP_Lampe_u8;

extern boolean rba_ComScl_RawSignal_KBI_BKL_Lampe_u8;

extern boolean rba_ComScl_RawSignal_KBI_Airbag_Lampe_u8;

extern boolean rba_ComScl_RawSignal_KBI_SILA_gueltig_u8;

extern boolean rba_ComScl_RawSignal_KBI_Lenkung_Lampe_u8;

extern boolean rba_ComScl_RawSignal_KBI_Vorglueh_System_Lampe_u8;

extern boolean rba_ComScl_RawSignal_KBI_NV_in_Anzeige_u8;

extern boolean rba_ComScl_RawSignal_KBI_Tankwarnung_u8;

extern boolean rba_ComScl_RawSignal_KBI_MFA_v_Einheit_01_u8;

extern boolean rba_ComScl_RawSignal_KBI_im_Stellgliedtest_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Anzeigefehler_LDW_u8;

extern boolean rba_ComScl_RawSignal_KBI_Variante_USA_u8;

extern boolean rba_ComScl_RawSignal_KBI_Oeldruckwarnung_u8;

extern boolean rba_ComScl_RawSignal_KBI_Handbremse_u8;

extern uint16 rba_ComScl_RawSignal_KBI_V_Digital_u16;

extern boolean rba_ComScl_RawSignal_KBI_PLA_in_Anzeige_u8;

extern boolean rba_ComScl_RawSignal_KBI_Anzeigefehler_NV_u8;

extern uint16 rba_ComScl_RawSignal_KBI_angez_Geschw_u16;

extern boolean rba_ComScl_RawSignal_KBI_Einheit_Tacho_u8;

extern boolean rba_ComScl_RawSignal_KBI_Konsistenz_ACC_u8;

extern boolean rba_ComScl_RawSignal_KBI_Fehler_Anzeige_ACC_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Anzeigefehler_SWA_u8;

extern boolean rba_ComScl_RawSignal_KBI_KD_Fehler_u8;

/****************************************************************************/

/* PDU name: Kombi_02 */
/****************************************************************************/

extern uint32 rba_ComScl_RawSignal_KBI_Kilometerstand_u32;

extern uint16 rba_ComScl_RawSignal_KBI_Standzeit_u16;

extern boolean rba_ComScl_RawSignal_KBI_Reset_Standzeit_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Inhalt_Tank_u8;

extern boolean rba_ComScl_RawSignal_KBI_FStatus_Tank_u8;

extern boolean rba_ComScl_RawSignal_KBI_QBit_Aussen_Temp_gef_u8;

extern uint8 rba_ComScl_RawSignal_KBI_Aussen_Temp_gef_u8;

/****************************************************************************/

/* PDU name: LS_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_LS_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_LS_01_BZ_u8;

extern boolean rba_ComScl_RawSignal_LS_Hauptschalter_u8;

extern boolean rba_ComScl_RawSignal_LS_Abbrechen_u8;

extern boolean rba_ComScl_RawSignal_LS_Typ_Hauptschalter_u8;

extern boolean rba_ComScl_RawSignal_LS_Limiter_u8;

extern boolean rba_ComScl_RawSignal_LS_Tip_Setzen_u8;

extern boolean rba_ComScl_RawSignal_LS_Tip_Hoch_u8;

extern boolean rba_ComScl_RawSignal_LS_Tip_Runter_u8;

extern boolean rba_ComScl_RawSignal_LS_Tip_Wiederaufnahme_u8;

extern uint8 rba_ComScl_RawSignal_LS_Verstellung_Zeitluecke_u8;

extern boolean rba_ComScl_RawSignal_MFL_Tip_Down_u8;

extern boolean rba_ComScl_RawSignal_MFL_Tip_Up_u8;

extern boolean rba_ComScl_RawSignal_LS_Tiptronic_Fehler_u8;

extern boolean rba_ComScl_RawSignal_LS_Fehler_u8;

extern uint8 rba_ComScl_RawSignal_LS_Codierung_u8;

extern boolean rba_ComScl_RawSignal_LS_Tip_Stufe_2_u8;

extern boolean rba_ComScl_RawSignal_LS_GRA_ACC_2stufig_u8;

extern boolean rba_ComScl_RawSignal_MFL_M_Taste_u8;

/****************************************************************************/

/* PDU name: LWI_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_LWI_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_LWI_01_BZ_u8;

extern boolean rba_ComScl_RawSignal_LWI_Sensorstatus_u8;

extern boolean rba_ComScl_RawSignal_LWI_QBit_Sub_Daten_u8;

extern boolean rba_ComScl_RawSignal_LWI_QBit_Lenkradwinkel_u8;

extern uint16 rba_ComScl_RawSignal_LWI_Lenkradwinkel_u16;

extern boolean rba_ComScl_RawSignal_LWI_VZ_Lenkradwinkel_u8;

extern boolean rba_ComScl_RawSignal_LWI_VZ_Lenkradw_Geschw_u8;

extern uint16 rba_ComScl_RawSignal_LWI_Lenkradw_Geschw_u16;

extern uint16 rba_ComScl_RawSignal_LWI_Sub_Daten_u16;

extern uint8 rba_ComScl_RawSignal_LWI_01_CRC_u8;

/****************************************************************************/

/* PDU name: Licht_hinten_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_Licht_hinten_01_BZ_u8;

extern boolean rba_ComScl_RawSignal_BCM2_Bremsl_durch_ECD_u8;

extern boolean rba_ComScl_RawSignal_LH_Aussenlicht_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Standlicht_H_aktiv_u8;

extern boolean rba_ComScl_RawSignal_LH_Parklicht_HL_aktiv_u8;

extern boolean rba_ComScl_RawSignal_LH_Parklicht_HR_aktiv_u8;

extern boolean rba_ComScl_RawSignal_LH_Bremslicht_H_aktiv_u8;

extern boolean rba_ComScl_RawSignal_LH_Nebelschluss_aktiv_u8;

extern boolean rba_ComScl_RawSignal_LH_Rueckfahrlicht_aktiv_u8;

extern boolean rba_ComScl_RawSignal_LH_Blinker_HL_akt_u8;

extern boolean rba_ComScl_RawSignal_LH_Blinker_HR_akt_u8;

extern boolean rba_ComScl_RawSignal_LH_Blinker_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Bremsl_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Schlusslicht_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Rueckf_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Nebel_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Schluss_Brems_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Schluss_Nebel_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_SL_BRL_BLK_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Brems_Blk_li_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Blinker_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Bremsl_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Schlusslicht_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Rueckf_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Nebel_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Schluss_Brems_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Schluss_Nebel_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_SL_BRL_BLK_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Brems_Blk_re_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Kennzl_def_u8;

extern boolean rba_ComScl_RawSignal_LH_3_Bremsl_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Nebel_mi_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Rueckf_mi_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Bremsl_li_ges_def_u8;

extern boolean rba_ComScl_RawSignal_LH_Bremsl_re_ges_def_u8;

/****************************************************************************/

/* PDU name: OBD_Tankgeber_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_OBD_TG_F_Status_1_u8;

extern uint8 rba_ComScl_RawSignal_OBD_TG_F_Status_2_u8;

extern uint8 rba_ComScl_RawSignal_OBD_TG_F_Status_3_u8;

extern uint8 rba_ComScl_RawSignal_OBD_TG_F_Status_4_u8;

extern uint16 rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_1_u16;

extern uint16 rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_2_u16;

extern uint16 rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_3_u16;

extern uint16 rba_ComScl_RawSignal_OBD_TG_Sens_Rohwert_4_u16;

/****************************************************************************/

/* PDU name: SCU_01 */
/****************************************************************************/

extern uint8 rba_ComScl_RawSignal_SCU_01_CHK_u8;

extern uint8 rba_ComScl_RawSignal_SCU_01_BZ_u8;

extern uint16 rba_ComScl_RawSignal_SCU_Ue_Winkel_ADS_u16;

extern boolean rba_ComScl_RawSignal_SCU_VZ_Ue_Winkel_ADS_u8;

extern uint16 rba_ComScl_RawSignal_SCU_Soll_Ue_Winkel_u16;

extern uint16 rba_ComScl_RawSignal_SCU_max_Gradient_u16;

extern boolean rba_ComScl_RawSignal_SCU_VZ_Soll_Ue_Winkel_u8;

extern uint8 rba_ComScl_RawSignal_SCU_Status_u8;

extern boolean rba_ComScl_RawSignal_SCU_KD_Fehler_u8;

extern uint8 rba_ComScl_RawSignal_SCU_01_CRC_u8;

/****************************************************************************/

/* PDU name: STH_01 */
/****************************************************************************/

extern boolean rba_ComScl_RawSignal_STH_Funk_ein_u8;

extern boolean rba_ComScl_RawSignal_STH_Funk_aus_u8;

extern boolean rba_ComScl_RawSignal_STH_Zusatzheizung_u8;

extern boolean rba_ComScl_RawSignal_STH_LED_u8;

extern boolean rba_ComScl_RawSignal_STH_Pumpe_ein_u8;

extern boolean rba_ComScl_RawSignal_STH_Geblaese_u8;

extern boolean rba_ComScl_RawSignal_STH_EKP_Anst_u8;

extern boolean rba_ComScl_RawSignal_STH_Start_folgt_u8;

extern uint8 rba_ComScl_RawSignal_STH_Ventiloeffnungszeit_u8;

extern uint8 rba_ComScl_RawSignal_STH_Waermeeintrag_u8;

extern uint16 rba_ComScl_RawSignal_STH_KVS_u16;

extern uint8 rba_ComScl_RawSignal_STH_Fehlerstatus_u8;

extern uint8 rba_ComScl_RawSignal_STH_Heizleistung_u8;

extern uint8 rba_ComScl_RawSignal_STH_Wassertemp_u8;

extern boolean rba_ComScl_RawSignal_STH_Motorvorwaermung_u8;

extern boolean rba_ComScl_RawSignal_STH_Servicemode_u8;

extern boolean rba_ComScl_RawSignal_STH_war_aktiv_u8;

extern boolean rba_ComScl_RawSignal_STH_KVS_Ueberlauf_u8;

extern boolean rba_ComScl_RawSignal_STH_KD_Fehler_u8;

/* PUBLIC_ELEMENTS_END:    */

#endif /* End of multiple include protection */

