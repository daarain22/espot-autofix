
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

#ifndef COMSCL_TXSIGNALCOPY_H
#define COMSCL_TXSIGNALCOPY_H
/* MANDATORY_INTERFACES:      */
#include "rba_Nds_CommonSettings.h"
/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */
/* USED_INTERFACES_END: */

/* PRIVATE_INTERFACES:      */
#include "Com.h"
/* PRIVATE_INTERFACES_END:  */

/* PUBLIC_INTERFACES:       */
/* PUBLIC_INTERFACES_END:   */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/* PRIVATE_ELEMENTS:       */
/* PRIVATE_ELEMENTS_END:   */

/* PUBLIC_ELEMENTS:        */

/***************************************************************************/
/* PDU name: Motor_01 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_KD_Fehler(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_KD_Fehler, &l_Value);
}

static inline void ComScl_SendSig_MO_Kickdown(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Kickdown, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_Begrenzung(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_Begrenzung, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_Fahrerwunsch(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_Fahrerwunsch, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_Verlust(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_Verlust, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_m_ex(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_m_ex, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_o_ex(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_o_ex, &l_Value);
}

static inline void ComScl_SendSig_Motor_01_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_01_BZ, &l_Value);
}

static inline void ComScl_SendSig_Motor_01_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_01_CHK, &l_Value);
}

/***************************************************************************/
/* PDU name: Motor_02 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_Gangposition(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Gangposition, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_Ist(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_Ist, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_Soll(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_Soll, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_ZWR(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_ZWR, &l_Value);
}

static inline void ComScl_SendSig_MO_Momentenintegral(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Momentenintegral, &l_Value);
}

static inline void ComScl_SendSig_MO_Status_Normalbetrieb_01_Motor_02(
		boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Status_Normalbetrieb_01_Motor_02,
			&l_Value);
}

static inline void ComScl_SendSig_MO_Status_Zylabschalt_01(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Status_Zylabschalt_01, &l_Value);
}

static inline void ComScl_SendSig_Motor_02_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_02_BZ, &l_Value);
}

static inline void ComScl_SendSig_Motor_02_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_02_CHK, &l_Value);
}

/***************************************************************************/
/* PDU name: Motor_03 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_BLS(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_BLS, &l_Value);
}

static inline void ComScl_SendSig_MO_Drehzahl_01(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Drehzahl_01, &l_Value);
}

static inline void ComScl_SendSig_MO_Fahrer_bremst(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Fahrer_bremst, &l_Value);
}

static inline void ComScl_SendSig_MO_Fahrpedalrohwert_01(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Fahrpedalrohwert_01, &l_Value);
}

static inline void ComScl_SendSig_MO_Interlock(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Interlock, &l_Value);
}

static inline void ComScl_SendSig_MO_Konsistenz_Bremsped(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Konsistenz_Bremsped, &l_Value);
}

static inline void ComScl_SendSig_MO_Kuppl_schalter(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Kuppl_schalter, &l_Value);
}

static inline void ComScl_SendSig_MO_Moment_im_Leerlauf(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Moment_im_Leerlauf, &l_Value);
}

static inline void ComScl_SendSig_MO_Motor_laeuft(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Motor_laeuft, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Drehzahl_01(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Drehzahl_01, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Fahrer_bremst(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Fahrer_bremst, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Fahrpedalwerte_01(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Fahrpedalwerte_01, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Motormomente(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Motormomente, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Stressfaktor(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Stressfaktor, &l_Value);
}

static inline void ComScl_SendSig_MO_Solldrehz_Leerlauf(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Solldrehz_Leerlauf, &l_Value);
}

static inline void ComScl_SendSig_MO_Stressfaktor(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Stressfaktor, &l_Value);
}

static inline void ComScl_SendSig_MO_Timeout_ESP(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Timeout_ESP, &l_Value);
}

static inline void ComScl_SendSig_MO_erste_Ungenauschwelle(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_erste_Ungenauschwelle, &l_Value);
}

static inline void ComScl_SendSig_Motor_03_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_03_BZ, &l_Value);
}

static inline void ComScl_SendSig_Motor_03_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_03_CHK, &l_Value);
}

/***************************************************************************/
/* PDU name: Motor_04 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_Anzeigedrehz(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Anzeigedrehz, &l_Value);
}

static inline void ComScl_SendSig_MO_KVS(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_KVS, &l_Value);
}

static inline void ComScl_SendSig_MO_KVS_Ueberlauf(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_KVS_Ueberlauf, &l_Value);
}

static inline void ComScl_SendSig_MO_Ladedruck(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Ladedruck, &l_Value);
}

/***************************************************************************/
/* PDU name: Motor_05 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_Anf_KL75(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Anf_KL75, &l_Value);
}

static inline void ComScl_SendSig_MO_Aussp_Anlass(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Aussp_Anlass, &l_Value);
}

static inline void ComScl_SendSig_MO_Charisma_FahrPr(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Charisma_FahrPr, &l_Value);
}

static inline void ComScl_SendSig_MO_Charisma_Status(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Charisma_Status, &l_Value);
}

static inline void ComScl_SendSig_MO_Charisma_Umschaltung(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Charisma_Umschaltung, &l_Value);
}

static inline void ComScl_SendSig_MO_Drehzahlbeeinflussung(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Drehzahlbeeinflussung, &l_Value);
}

static inline void ComScl_SendSig_MO_EKlKomLeiRed(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_EKlKomLeiRed, &l_Value);
}

static inline void ComScl_SendSig_MO_Freig_Anlass(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Freig_Anlass, &l_Value);
}

static inline void ComScl_SendSig_MO_Freig_Reku(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Freig_Reku, &l_Value);
}

static inline void ComScl_SendSig_MO_Handshake_STH_Motor_05(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Handshake_STH_Motor_05, &l_Value);
}

static inline void ComScl_SendSig_MO_Klima_Eingr(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Klima_Eingr, &l_Value);
}

static inline void ComScl_SendSig_MO_Luftpfad_aktiv(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Luftpfad_aktiv, &l_Value);
}

static inline void ComScl_SendSig_MO_MAX_Wunschdrehzahl(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_MAX_Wunschdrehzahl, &l_Value);
}

static inline void ComScl_SendSig_MO_MIN_Wunschdrehzahl(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_MIN_Wunschdrehzahl, &l_Value);
}

static inline void ComScl_SendSig_MO_Prio_MAX_Wunschdrehzahl(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Prio_MAX_Wunschdrehzahl, &l_Value);
}

static inline void ComScl_SendSig_MO_Prio_MIN_Wunschdrehzahl(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Prio_MIN_Wunschdrehzahl, &l_Value);
}

static inline void ComScl_SendSig_MO_Schaltbeeinfl_Leistungsbegr(
		boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Schaltbeeinfl_Leistungsbegr, &l_Value);
}

static inline void ComScl_SendSig_MO_Schaltbeeinfl_Partikelfilter(
		boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Schaltbeeinfl_Partikelfilter, &l_Value);
}

static inline void ComScl_SendSig_MO_Status_Normalbetrieb_02(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Status_Normalbetrieb_02, &l_Value);
}

static inline void ComScl_SendSig_MO_v_Begrenz_Aktiv(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_v_Begrenz_Aktiv, &l_Value);
}

static inline void ComScl_SendSig_MO_v_Begrenz_Aktivierbar(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_v_Begrenz_Aktivierbar, &l_Value);
}

static inline void ComScl_SendSig_Motor_05_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_05_BZ, &l_Value);
}

static inline void ComScl_SendSig_Motor_05_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_05_CHK, &l_Value);
}

/***************************************************************************/
/* PDU name: Motor_06_Multiplexed_IPDU */
/***************************************************************************/

/***************************************************************************/
/* PDU name: Motor_07 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_Absperrventil_oeffnen(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Absperrventil_oeffnen, &l_Value);
}

static inline void ComScl_SendSig_MO_Ansaugluft_Temp(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Ansaugluft_Temp, &l_Value);
}

static inline void ComScl_SendSig_MO_Getriebe_kuehlen(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Getriebe_kuehlen, &l_Value);
}

static inline void ComScl_SendSig_MO_HYB_Fehler_HV_Netz(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_HYB_Fehler_HV_Netz, &l_Value);
}

static inline void ComScl_SendSig_MO_Heizungspumpenansteuerung(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Heizungspumpenansteuerung, &l_Value);
}

static inline void ComScl_SendSig_MO_Hoeheninfo(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Hoeheninfo, &l_Value);
}

static inline void ComScl_SendSig_MO_Kennfeldk(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Kennfeldk, &l_Value);
}

static inline void ComScl_SendSig_MO_Kuehlmittel_Temp(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Kuehlmittel_Temp, &l_Value);
}

static inline void ComScl_SendSig_MO_Mom_Traegheit_02(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Mom_Traegheit_02, &l_Value);
}

static inline void ComScl_SendSig_MO_Nachlaufzeit_Heizungspumpe(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Nachlaufzeit_Heizungspumpe, &l_Value);
}

static inline void ComScl_SendSig_MO_Oel_Temp(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Oel_Temp, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Ansaugluft_Temp(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Ansaugluft_Temp, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Kuehlmittel_Temp(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Kuehlmittel_Temp, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Oel_Temp(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Oel_Temp, &l_Value);
}

static inline void ComScl_SendSig_MO_SpannungsAnf(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_SpannungsAnf, &l_Value);
}

static inline void ComScl_SendSig_MO_Stellgliedtest_Soundaktuator(
		boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Stellgliedtest_Soundaktuator, &l_Value);
}

static inline void ComScl_SendSig_MO_Versionsinfo(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Versionsinfo, &l_Value);
}

static inline void ComScl_SendSig_MO_aktives_Getriebeheizen(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_aktives_Getriebeheizen, &l_Value);
}

/***************************************************************************/
/* PDU name: Motor_08 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_Drehzahl_02(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Drehzahl_02, &l_Value);
}

static inline void ComScl_SendSig_MO_Fahrpedalrohwert_02(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Fahrpedalrohwert_02, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Drehzahl_02(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Drehzahl_02, &l_Value);
}

static inline void ComScl_SendSig_MO_QBit_Fahrpedalwerte_02(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_QBit_Fahrpedalwerte_02, &l_Value);
}

static inline void ComScl_SendSig_MO_Status_Zylabschalt_02(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Status_Zylabschalt_02, &l_Value);
}

static inline void ComScl_SendSig_Motor_08_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_08_BZ, &l_Value);
}

static inline void ComScl_SendSig_Motor_08_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_08_CHK, &l_Value);
}

/***************************************************************************/
/* PDU name: Motor_09_Multiplexed_IPDU */
/***************************************************************************/

/***************************************************************************/
/* PDU name: Motor_Code_01 */
/***************************************************************************/

static inline void ComScl_SendSig_MO_Abgastyp(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Abgastyp, &l_Value);
}

static inline void ComScl_SendSig_MO_Ansaugsystem(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Ansaugsystem, &l_Value);
}

static inline void ComScl_SendSig_MO_Anzahl_Zyl(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Anzahl_Zyl, &l_Value);
}

static inline void ComScl_SendSig_MO_Code(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Code, &l_Value);
}

static inline void ComScl_SendSig_MO_Einspritzart(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Einspritzart, &l_Value);
}

static inline void ComScl_SendSig_MO_Faktor_Momente(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Faktor_Momente, &l_Value);
}

static inline void ComScl_SendSig_MO_Getriebe_Code(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Getriebe_Code, &l_Value);
}

static inline void ComScl_SendSig_MO_Hubraum(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Hubraum, &l_Value);
}

static inline void ComScl_SendSig_MO_Hybridfahrzeug(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Hybridfahrzeug, &l_Value);
}

static inline void ComScl_SendSig_MO_Kraftstoffart(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Kraftstoffart, &l_Value);
}

static inline void ComScl_SendSig_MO_Leistung(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_MO_Leistung, &l_Value);
}

static inline void ComScl_SendSig_Motor_Code_01_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_Code_01_BZ, &l_Value);
}

static inline void ComScl_SendSig_Motor_Code_01_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_Motor_Code_01_CHK, &l_Value);
}

/***************************************************************************/
/* PDU name: OBD_01 */
/***************************************************************************/

static inline void ComScl_SendSig_OBD_Abs_Throttle_Pos(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_OBD_Abs_Throttle_Pos, &l_Value);
}

static inline void ComScl_SendSig_OBD_Driving_Cycle(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_OBD_Driving_Cycle, &l_Value);
}

static inline void ComScl_SendSig_OBD_Eng_Cool_Temp(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_OBD_Eng_Cool_Temp, &l_Value);
}

static inline void ComScl_SendSig_OBD_Minimum_Trip(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_OBD_Minimum_Trip, &l_Value);
}

static inline void ComScl_SendSig_OBD_Normed_Trip(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_OBD_Normed_Trip, &l_Value);
}

static inline void ComScl_SendSig_OBD_Warm_Up_Cycle(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_OBD_Warm_Up_Cycle, &l_Value);
}

/***************************************************************************/
/* PDU name: TSK_01 */
/***************************************************************************/

static inline void ComScl_SendSig_TSK_01_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_01_BZ, &l_Value);
}

static inline void ComScl_SendSig_TSK_01_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_01_CHK, &l_Value);
}

static inline void ComScl_SendSig_TSK_Getriebeinfo(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Getriebeinfo, &l_Value);
}

static inline void ComScl_SendSig_TSK_QBit_Steigung(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_QBit_Steigung, &l_Value);
}

static inline void ComScl_SendSig_TSK_Status_AB(uint32 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Status_AB, &l_Value);
}

static inline void ComScl_SendSig_TSK_Steigung(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Steigung, &l_Value);
}

static inline void ComScl_SendSig_TSK_amax_moeglich(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_amax_moeglich, &l_Value);
}

/***************************************************************************/
/* PDU name: TSK_02 */
/***************************************************************************/

static inline void ComScl_SendSig_TSK_02_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_02_BZ, &l_Value);
}

static inline void ComScl_SendSig_TSK_02_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_02_CHK, &l_Value);
}

static inline void ComScl_SendSig_TSK_Anhalten(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Anhalten, &l_Value);
}

static inline void ComScl_SendSig_TSK_Codierung_ACC(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Codierung_ACC, &l_Value);
}

static inline void ComScl_SendSig_TSK_Fahrzeugmasse(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Fahrzeugmasse, &l_Value);
}

static inline void ComScl_SendSig_TSK_Freig_Verzoeg_Anf(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Freig_Verzoeg_Anf, &l_Value);
}

static inline void ComScl_SendSig_TSK_QBit_Fahrzeugmasse(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_QBit_Fahrzeugmasse, &l_Value);
}

static inline void ComScl_SendSig_TSK_Radbremsmom(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Radbremsmom, &l_Value);
}

static inline void ComScl_SendSig_TSK_Standby_Anf_ESP(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Standby_Anf_ESP, &l_Value);
}

static inline void ComScl_SendSig_TSK_Status_GRA_ACC_01(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Status_GRA_ACC_01, &l_Value);
}

static inline void ComScl_SendSig_TSK_Verzoeg_Anf(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Verzoeg_Anf, &l_Value);
}

static inline void ComScl_SendSig_TSK_Zwangszusch_ESP(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Zwangszusch_ESP, &l_Value);
}

/***************************************************************************/
/* PDU name: TSK_03 */
/***************************************************************************/

static inline void ComScl_SendSig_FAS_Status_Anzeige(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_FAS_Status_Anzeige, &l_Value);
}

static inline void ComScl_SendSig_FAS_Status_Prim_Anz(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_FAS_Status_Prim_Anz, &l_Value);
}

static inline void ComScl_SendSig_FAS_Texte_Primaeranz(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_FAS_Texte_Primaeranz, &l_Value);
}

static inline void ComScl_SendSig_FAS_Wunschgeschw(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_FAS_Wunschgeschw, &l_Value);
}

static inline void ComScl_SendSig_TSK_03_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_03_BZ, &l_Value);
}

static inline void ComScl_SendSig_TSK_03_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_03_CHK, &l_Value);
}

/***************************************************************************/
/* PDU name: TSK_04 */
/***************************************************************************/

static inline void ComScl_SendSig_TSK_04_BZ(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_04_BZ, &l_Value);
}

static inline void ComScl_SendSig_TSK_04_CHK(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_04_CHK, &l_Value);
}

static inline void ComScl_SendSig_TSK_Freig_WU(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Freig_WU, &l_Value);
}

static inline void ComScl_SendSig_TSK_Limiter_aktiv(boolean l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Limiter_aktiv, &l_Value);
}

static inline void ComScl_SendSig_TSK_Status_GRA_ACC_02(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Status_GRA_ACC_02, &l_Value);
}

static inline void ComScl_SendSig_TSK_Wunsch_Uebersetz(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_Wunsch_Uebersetz, &l_Value);
}

static inline void ComScl_SendSig_TSK_ax_Getriebe(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_ax_Getriebe, &l_Value);
}

static inline void ComScl_SendSig_TSK_zul_Regelabw(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_TSK_zul_Regelabw, &l_Value);
}

/***************************************************************************/
/* PDU name: WBA_01_Multiplexed_IPDU */
/***************************************************************************/

/***************************************************************************/
/* PDU name: WIV_01 */
/***************************************************************************/

static inline void ComScl_SendSig_WIV_Russindex(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_WIV_Russindex, &l_Value);
}

static inline void ComScl_SendSig_WIV_Verschleissindex(uint16 l_Value) {
	(void) Com_SendSignal(ComSignal_WIV_Verschleissindex, &l_Value);
}

static inline void ComScl_SendSig_WIV_W_max(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_WIV_W_max, &l_Value);
}

static inline void ComScl_SendSig_WIV_W_min(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_WIV_W_min, &l_Value);
}

static inline void ComScl_SendSig_WIV_t_max(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_WIV_t_max, &l_Value);
}

static inline void ComScl_SendSig_WIV_t_min(uint8 l_Value) {
	(void) Com_SendSignal(ComSignal_WIV_t_min, &l_Value);
}

/* PUBLIC_ELEMENTS_END:    */

/* FORWARDED_ELEMENTS:     */
/* FORWARDED_ELEMENTS_END: */

#endif /* End of multiple include protection */

