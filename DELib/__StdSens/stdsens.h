/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _STDSENS_H
#define _STDSENS_H

/* Bit position masks for application constant swtDigSensPlaus_C */
#define DIGSENSPLAUS_IGNORET15STATUS_BP  0    /* 0 d_:TBD:_d e_:T15 status will not be considered for the DIFSENSPLAUS_FEAT:_e */
#define DIGSENSPLAUS_NRMCHECK_BP  		 1    /* 1 d_:TBD:_d e_:Basic digital plausibilisation check:_e */


/* Bit position masks for application constant swtConf_C */
#define SENS_SWTCONF_ADCSENS_BP				0	/* 0  d_:ADC sensor:_d e_:ADC-Sensor:_e */
#define SENS_SWTCONF_CANSENS_BP				1	/* 1  d_:CAN-Sensor:_d e_:CAN sensor:_e */
#define SENS_SWTCONF_PWMSENS_BP				2	/* 2  d_:PWM-Sensor:_d e_:PWM sensor:_e */
#define SENS_SWTCONF_PWM_IN_BP				3	/* 3  d_:Mit dem Tastverhältnis als Rohwert in PWM:_d e_:Using duty cycle as raw value in PWM:_e */
#define SENS_SWTCONF_FM_IN_BP				4	/* 4  d_:Mit dem Zeitraum als Rohwert in PWM:_d e_:Using time period as raw value in PWM:_e */
#define SENS_SWTCONF_GRADIENT_BP			5	/* 5  d_:Berechnung der physischen Wertänderung:_d e_:Calculation of the physical value change:_e */
#define SENS_SWTCONF_PHYSRNGCHK_BP			6	/* 6  d_:Prüfung des physikalischen Bereichs:_d e_:Physical range check:_e */
#define SENS_SWTCONF_DIGIN_BP				7	/* 7  d_:Digitaler Sensor:_d e_:Digital sensor:_e  */
#define SENS_SWTCONF_INVDIGIN_BP			8	/* 8  d_:Inverted Digitale Sensor-Eingang:_d e_:Inverted Digital sensor input  :_e  */
#define SENS_SWTCONF_ENGOFFPLAUSCHK_BP		9	/* 9  d_:Plausibilitätsprüfung bei K15 EIN.:_d e_:Plausibility check at T15 ON:_e  */
#define SENS_SWTCONF_STDSENSPNP_BP			10	/* A  d_:Plug and play active fur Sensor aktive:_d e_:Plug and play for Sensor is active:_e  */
#define SENS_SWTCONF_SENT_BP				11	/* B  d_:SENT-Schnittstelle aktiviert:_d e_:SENT interface activated:_e  */
#define SENS_SWTCONF_PLL_BP					12	/* C  d_:Pulsationskompensation aktiviert:_d e_:Pulsation compensation activated:_e  */
#define SENS_SWTCONF_PLLHEMENA_BP			13	/* D  d_:PLL-Halbmotorbetrieb verfügbar:_d e_:PLL-Half engine mode enabled:_e  */
#define SENS_SWTCONF_FILENA_BP				14	/* E  d_:Filterung ist erlaubt:_d e_:Filtering is enabled:_e  */
#define SENS_SWTCONF_SPDUP_BP				15	/* F  d_:Beschleunigen Sie Funktionalität wird befähigt:_d e_:Speed up functionality is enabled:_e  */
#define SENS_SWTCONF_EEPSIGSEL_BP			16	/* 10 d_:EEP Signalauswahlfunktionalität ist aktiv:_d e_:EEP signal selection functionality is active:_e */
#define SENS_SWTCONF_RELPRES_BP				17	/* 11 d_:Relative Druckschalter-Funktionalität ist aktiv:_d e_:Relative pressure switch functionality is active:_e */
#define SENS_SWTCONF_ADCINDIGOUT_BP			18	/* 12 d_::_d e_:Analog value in Digital form:_e */
#define SENS_SWTCONF_SPDSENS_BP				19	/* 13 d_:Drehzahlsensor:_d e_:Speed Sensor:_e */
#define SENS_SWTCONF_PLAUSSTRTUP_BP			20	/* 14 d_:Statische Plausibilität:_d e_:Static Plausibility:_e */
#define SENS_SWTCONF_DYNPLAUS_BP			21	/* 15 d_:Dynamische Plausibilität:_d e_:Dynamic Plausibility:_e */
#define SENS_SWTCONF_OFSLRN_BP				22	/* 16 d_:Offset -Lernen:_d e_:Offset Learning:_e */
#define SENS_SWTCONF_HSLNMON_BP				23	/* 17 d_:Schlauchleitungsüberwachung :_d e_:Hose Line Monitoring:_e */
#define SENS_SWTCONF_FLOAT_BP				24	/* 18 d_:TBD:_d e_:Float interfaces available:_e */
#define SENS_SWTCONF_DIGSENSPLAUS_BP		25	/* 19 d_:TBD:_d e_:To enable DIGSENSPLAUS_FEAT:_e */
#define SENS_SWTCONF_STDSENSFULLDEACTV_BP	26	/* 1A d_:TBD:_d e_:To enable sensor availability feature:_e */
#define SENS_SWTCONF_PTAFTERFIR_BP			27	/* 1B d_:TBD:_d e_:To enable PT1 filter after FIR filter:_e */
#define SENS_SWTCONF_IVTDESVAL_BP			28	/* 1C d_:invertiert gewünschten Aktorwert(rDesVal(or)100-rDesVal):_d e_:inverted actuator desired value(rDesVal(or)100-rDesVal):_e */
#define SENS_SWTCONF_ENABLE_BP				31	/* 1F d_:Sensor aktiviert:_d e_:Sensor activated:_e */
#endif  /* _STDSENS_H */
