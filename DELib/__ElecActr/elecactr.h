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

#ifndef ELECACTR_H_
#define ELECACTR_H_

#include "common.h"

#define POS_DIR               1     /* Positive direction                  */
#define NEG_DIR              -1     /* Negative direction                  */
#define PRC_200              (PRC_100+PRC_100)   /* For PRC_200*/
#define MAX_PRECTLIN          3

#define ACTR_GOVIN_ARRAYSIZE		  	3  	/* 	Total size of the array   */
#define ACTR_GOVIN_RDESVAL		  		0	/*	rDesVal is selected as input	*/
#define ACTR_GOVIN_RGOVDESVAL	  		1	/*	rGovDesVal is selected as input	*/
#define ACTR_GOVIN_RACT			  		2	/*	rAct is selected as input	*/
/***************************************************************************************************************/
/********************** Half of the maximum number of DFCs for diagnostic ground keying ************************/
#define ACTR_DIAGGRDKEY_NUMERRMAX     5
/***************************************************************************************************************/


/***************************************************************************************************************/
/********************************************** ACTR_ClnVrfyCal.swtLrnSuc_C *****************************************************/
/*******************************Implemented for VdSens Process*******************************/
/***************************************************************************************************************/
#define ACTR_LRNOPNSUC_BP              0   /* 0 d_:Offene Position wird während der durch LNGIDL ausgelöste Wisch- und Verify Funktion erfolgreich gelernt.:_d e_:Open position is learnt successfully during the clean verify function triggered via LNGIDL:_e */
#define ACTR_LRNCLSDSUC_BP             1   /* 1 d_:Geschlossene Position wird während der durch LNGIDL ausgelöste Wisch- und Verify Funktion erfolgreich gelernt:_d e_:Closed position is learnt successfully during the clean verify function triggered via LNGIDL:_e */

/***************************************************************************************************************/
/****************************************** ActrElec_swtConf_C *************************************************/
/*****************************Bit position masks for application constant swtConf_C*****************************/
/***************************************************************************************************************/
/* <TABLE> */
#define ACTR_SWTCONF_HYSTCOMP_BP               0   /* 0  e_:Hystersis Compensation activated:_e d_:Hysteresis Compensation aktiviert:_d*/
#define ACTR_SWTCONF_ADCSENSCAL_BP             1   /* 1  e_:Position feedback via ADC activated:_e d_:Lagerückmeldung via ADC aktiviert:_d */
#define ACTR_SWTCONF_CJ945_BP                  2   /* 2  e_:Actuation via PWM power stage (CJ945) activated:_e d_:Ansteuerung via PWM Endstufe (CJ945) aktiviert:_d */
#define ACTR_SWTCONF_DIAGGRDKEY_BP             3   /* 3  e_:Diagnostic ground keying activated:_e d_:Massetaktungsdiagnose aktiviert:_d */
#define ACTR_SWTCONF_SENTCAL_BP                4   /* 4  e_:Position feedback via SENT interface activated:_e d_:Lagerückmeldung via SENT-Schnittstelle aktiviert:_d */
#define ACTR_SWTCONF_DIGCAL_BP                 5   /* 5  e_:Digital status line diagnosis activated:_e d_:Digitale Statusleitungsdiagnose aktiviert:_d */
#define ACTR_SWTCONF_HBR_BP                  6   /* 6  e_:Actuation via H bridge power stage (CJ230) activated:_e d_:Ansteuerung via H-Brückenendstufe (CJ230) aktiviert:_d */
#define ACTR_SWTCONF_POSGOVPARACUR_BP          7   /* 7  e_:Position governor parameter curves activated:_e d_:Reglerparameter Kennlinien aktiviert:_d */
#define ACTR_SWTCONF_INII_BP                   8   /* 8  e_:I-governor is initialized before leaving mechanical endstops:_e d_:I-Regler wird bei Sprung aus dem Anschlag initialisiert:_d */
#define ACTR_SWTCONF_COLDSTRTRAMPON_BP         9   /* 9  e_:A frozen actuator will be ramped to the actual commanded value after melting - activated:_e d_:Ein eingefrorenes Ventil wird nach dem auftauen auf den Sollwert gerampt aktiviert:_d */
#define ACTR_SWTCONF_POSGOV_BP                10   /* A  e_:Position governor activated:_e d_:Lageregler aktiviert:_d */
#define ACTR_SWTCONF_RLSFUNCINTEGRATOR        11   /* B  e_:Integrator activated for release function (instead of 100% hit):_e d_:Integrator für Losreißfunktion aktiviert (anstelle eines 100% Hits):_d */
#define ACTR_SWTCONF_COMBINEDACTUATOR         12   /* C  e_:Combined actuator active (EGR combined with EGR-cooler-bypass-valve:_e d_:Kombiaktuator aktiviert (Abgasrückführventil kombiniert mit Abgaskühlerbypassventil):_d */
#define ACTR_SWTCONF_POSGOVPAR1CAL            13   /* D  e_:1. set of position governor parameters activated:_e d_:1. Reglerparametersatz aktiviert:_d */
#define ACTR_SWTCONF_POSGOVPAR2CAL            14   /* E  e_:2. set of position governor parameters activated:_e d_:2. Reglerparametersatz aktiviert:_d */
#define ACTR_SWTCONF_RLSFUNCACTV              15   /* F  e_:Release function activated:_e d_:Losreissfunktion aktiv:_d */
#define ACTR_SWTCONF_PWMIN_BP                 16   /* 10 e_:PWM Position feedback activated:_e d_:PWM Lagerückmeldung aktiviert:_d */
#define ACTR_SWTCONF_RESETJAMVLV              17   /* 11 e_:Reset of DFC_JamVlv possible:_e d_:Rücksetzen des DFC_JamVlv möglich:_d */
#define ACTR_SWTCONF_INIIMECHBNDSUSPECT_BP    18   /* 12 e_:extended I-Ini function active:_e d_:erweiterte I-Ini Funktion aktiv:_d */
#define ACTR_SWTCONF_STLNALVTSTSKIP_BP        19   /* 13 e_:Status line alive test skipped:_e d_:Status Line Diagnose überspringen:_d */
#define ACTR_SWTCONF_STLNACTRDFLVL_BP         20   /* 14 e_:Status line diagnosis actuator fault level:_e d_:Status Line Fehler Level:_d */
#define ACTR_SWTCONF_CLSD_AT_ZERO_PRC         21   /* 15 e_:Actuator is closed at 0%:_e d_:Steller ist geschlossen bei 0%:_d        */
#define ACTR_SWTCONF_MULTIHYSTERESE           22   /* 16 e_:Multihysteresis active:_e d_:Multihysterese aktiviert:_d */
#define ACTR_SWTCONF_EMPTY_23				  23   /* 17 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF_DISBLMONTILFRSTLRN_BP    24   /* 18 e_:Disable governor monitoring until successful first learning of both end stops:_e d_:Sperrung der Reglerüberwachung bis erste erfolgreiches Lernen der beiden Endschläge:_d */
#define ACTR_SWTCONF_GOVMONENBLRNG_BP         25   /* 19 e_:Enable Governor Monitoring only when the desired value is within the operation range:_e d_:Freigabe der Reglerüberwachung, wenn der Sollwert innerhalb des Betriebsbereichs ist:_d */
#define ACTR_SWTCONF_ACTRTEMPMODEL_BP         26   /* 1A e_:Actuator temperature model available :_e d_:Gehaeusetemperaturmodell aktiviert:_d */
#define ACTR_SWTCONF_RLSFUNCMOVEBACKFIRST_BP  27   /* 1B e_:Start Release function with backward move:_e d_:Losreissfunktion startet mit ausholen.:_d */
#define ACTR_SWTCONF_DESVALOSCI_BP            28   /* 1C e_:oscillations during the stationary operating point:_e d_:Schwingungen während des stationären Betriebspunktes:_d */
#define ACTR_SWTCONF_CLNVRFY_BP               29   /* 1D e_:Clean and Verify function activated:_e d_:Wisch und Verify funktion aktiviert:_d */
#define ACTR_SWTCONF_GOVDVTMON_BP             30   /* 1E e_:Governor deviation monitoring activated:_e d_:Ueberwachung der Regelabweichung aktiviert:_d */
#define ACTR_SWTCONF_ENABLE_31                31   /* 1F e_:Aktuator activated:_e d_:Aktuator aktiviert:_d */
/* </TABLE> */
/***************************************************************************/

/***************************************************************************************************************/
/****************************************** ActrElec_swtConf2_C ************************************************/
/*****************************Bit position masks for application constant swtConf2_C****************************/
/***************************************************************************************************************/
/* <TABLE> */
#define ACTR_SWTCONF2_FMIN_BP                 0    /* 0  e_:FMIn activated:_e d_:FMIn aktiviert:_d*/
#define ACTR_SWTCONF2_TSTROFSLRNACTV_BP       1    /* 1  e_:ETC triggered offset learning available:_e d_:Vom ETC abhängiger Test des Offset-Learning :_d */
#define ACTR_SWTCONF2_TSTENABLE_BP            2    /* 2  e_:ETC triggered Powerstage test and Actuator test available:_e d_:Vom ETC abhängiger Steller- und Endstufen-Test:_d */
#define ACTR_SWTCONF2_HYSTCOMP2_BP            3    /* 3  e_:Hystersis compensation by Precontrol value:_e d_:Hysteresekompensation durch Vorsteuerwert:_d */
#define ACTR_SWTCONF2_PLL                     4    /* 4  e_:Pulsation compensation activated:_e d_:Pulsationskompensation aktiviert:_d */
#define ACTR_SWTCONF2_RLSACTVDURINGSHOFF_BP   5    /* 5  e_:Release possibility if jammed valve detected during soft shutoff:_e d_:Freigabemöglichkeit, falls während der sanften Abschaltung ein verklemmtes Ventil erkannt wird:_d */
#define ACTR_SWTCONF2_OBDAECDTIMER_BP         6    /* 6  e_:AECD Timer activated for OBD:_e d_:AECD für OBD aktivierter(angesteuerter) Taktgeber_d */
#define ACTR_SWTCONF2_OBDRHU_BP               7    /* 7  e_:Rapid Heat up strategy activated for OBD:_e d_:Schnelle Hitze bis für OBD aktivierte(angesteuerte) Strategie:_d */
#define ACTR_SWTCONF2_PLLHEMENA_BP            8    /* 8  e_:PLL-Half engine mode enabled:_e d_:PLL-Halbmotorbetrieb verfügbar:_d */
#define ACTR_SWTCONF2_PDSBCCOMP_BP            9    /* 9  e_:Disturbance pressure compensation:_e d_:Stördruck-Kompensation:_d */
#define ACTR_SWTCONF2_STSP_ACTR_STATE         10   /* A  e_:State of actuator during start stop:_e d_:Zustand des Stellers während Start/Stopp:_d */
#define ACTR_SWTCONF2_CLDSTRT_BP              11   /* B  e_:Caltstart aktiv:_d e_:Coldstart active:_e */
#define ACTR_SWTCONF2_CLTHLNGIDL_BP           12   /* C  e_:Consider the state of clutch to detect long idle state :_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_EMPTY_13                13   /* D  e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_FILENA_BP               14   /* E  e_:Filtering is enabled:_e d_:Filterung ist erlaubt:_d */
#define ACTR_SWTCONF2_BATCORRDIS_BP           15   /* F  e_:Battery Correction Disable:_e d_:Batteriekorrektur gesperrt:_d */
#define ACTR_SWTCONF2_PTAFTERFIR_BP           16   /* 10 e_:PT1 After FIR Filter:_e d_:PT1 Filter nach FIR Filter:_d */
#define ACTR_SWTCONF2_AVRGSPDFLTSIZ_BP        17   /* 11 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_ATSRLS_BP               18   /* 12 e_:ATS Freigabe aktive:_e d_:ATS Release active:_d */
#define ACTR_SWTCONF2_MSERRCOM_BP             19   /* 13 e_:Communication of diagnosis error information between Master and Slave ECU:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_LNRGOVRLMT_BP           20   /* 14 e_:Linear Governor limitation :_e d_:Linear Gouverneur Einschränkung Eigenschaft:_d  */
#define ACTR_SWTCONF2_EXTDDRIFTDIAG_BP        21   /* 15 e_:Diagnosis of drift in the offset learned values :_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_PRECTLVALFRZ_BP         22   /* 13 e_:Hysteresis compensation pre control value holding:_e d_:Halten des Vorsteuerungswertes der Hysteresiskompensation:_d */
#define ACTR_SWTCONF2_PREDESVALRMP_BP         23   /* 17 e_:Predesval Ramp:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_LRNFRCENA_BP            24   /* 18 e_:Self learning friction compensation:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_AVRGUNFILTARYSIZE_BP    25   /* 19 e_:Average Unfiltered Array Size:_e d_:Durchschnittliche Ungefiltert Array-Größe:_d */
#define ACTR_SWTCONF2_EMPTY_26                26   /* 1A e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_EMPTY_27                27   /* 1B e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_EMPTY_28                28   /* 1C e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_EMPTY_29                29   /* 1D e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_EMPTY_30                30   /* 1E e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTCONF2_EMPTY_31                31   /* 1F e_:Bit unused:_e d_:Bit unbenutzt:_d */

/* </TABLE> */
/***************************************************************************/


/* Bit position masks for shut off condition stPosGovShoff */
#define ACTR_POSGOVPAR2_RACT_BP         0   /*                                  */
#define ACTR_POSGOVPAR2_RDESVAL_BP      1   /*                                  */
#define ACTR_POSGOVPAR2_DRACT_BP        2   /*                                  */
#define ACTR_POSGOVPAR2_RGOVDVT_BP      3   /*                                  */
#define ACTR_POSGOVPAR2_NOMOV_BP        4   /*                                  */
#define ACTR_POSGOVPAR2_RDESVAL2_BP     5   /*                                  */
#define ACTR_POSGOVPAR2_EMPTY_6         6   /*                                  */
#define ACTR_POSGOVPAR2_EMPTY_7         7   /*                                  */
#define ACTR_POSGOVPAR2_RACT_NO_BP      8   /*                                  */
#define ACTR_POSGOVPAR2_RDESVAL_NO_BP   9   /*                                  */
#define ACTR_POSGOVPAR2_DRACT_NO_BP    10   /*                                  */
#define ACTR_POSGOVPAR2_RGOVDVT_NO_BP  11   /*                                  */
#define ACTR_POSGOVPAR2_NOMOV_NO_BP    12   /*                                  */
#define ACTR_POSGOVPAR2_RDESVAL2_NO_BP 13   /*                                  */
#define ACTR_POSGOVPAR2_EMPTY_14       14   /*                                  */
#define ACTR_POSGOVPAR2_EMPTY_15       15   /*                                  */

/* Bit position for application constant swtNrmInv_C */
#define ACTR_CMDNRM_INV_BP 0
#define ACTR_ACTNRM_INV_BP 1
#define ACTR_NRM_INV_BP    2
#define SWTNRM_EMPTY_3     3   /*                                  */
#define SWTNRM_EMPTY_4     4   /*                                  */
#define SWTNRM_EMPTY_5     5   /*                                  */
#define SWTNRM_EMPTY_6     6   /*                                  */
#define SWTNRM_EMPTY_7     7   /*                                  */

/* Bit position for EEP_MODULE_STACTR_U8 -> Actuator Status in EEPROM */
#define ACTR_STACTR_CLSDPOSVAL     	   0   /* ECU is new and no offset is learned for close position */
#define ACTR_STACTR_OPNPOSVAL          1   /* ECU is new and no offset is learned for open position  */
#define ACTR_STACTR_NOISERNGTSTDONE_BP 2   /* ECU is new and no Noise Range Check is done */
#define ACTR_STACTR_EMPTY_3            3   /*                                  */
#define ACTR_STACTR_EMPTY_4            4   /*                                  */
#define ACTR_STACTR_EMPTY_5            5   /*                                  */
#define ACTR_STACTR_EMPTY_6            6   /*                                  */
#define ACTR_STACTR_EMPTY_7            7   /*                                  */

/* Bit position for status of limitation and initialisation for I controller */
#define ACTR_STACTR_RGOVACTRLIM     		0   /* I Limitation due to PID Governor output limitation */
#define ACTR_STACTR_HLDCURLIM      			1   /* I Limitation due to Holding Current Limitation  */
#define ACTR_STACTR_PWRSAVINGLIM        	2   /* I Limitation for Power saving at steady state */
#define ACTR_STACTR_CTRLRNGLIM       		3   /* I Limitation in Control Range */
#define ACTR_STACTR_DIRCHGINI        		8   /* I Initialisation due to direction change */
#define ACTR_STACTR_MECLENDSTOPINI        	9   /* I Initialisation when moving away from mechanical end stops */
#define ACTR_STACTR_MECLENDSTOPSPCLINI		10   /* I Initialisation when moving away from mechanical end stops special */
#define ACTR_STACTR_RLSFUNCINI        		11   /* I Initialisation by release function when governor deviation sign changes */
#define ACTR_STACTR_GOVSWTOFFINI			12	/* I Initialisation when Governor is switched off */
#define ACTR_STACTR_DESVALGRADHI			13	/* I Initialisation when desired value gradient is high */
#define	ACTR_TIDISPLAY_ARRAY_SIZE			16	/* Array size of governor limitation and initialisation display array size */
/**************************************************************************************************/
/**************************************  Actr_stClnVerifyReq  *************************************/
/**********  Bit position for the status of C&V Activation Requests stClnVerifyReq  ***************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_STCLNVERIFY_SHOFFDNE_BP       0   /* 0 e_:C&amp;V trigger based on finished engine Shutoff:_e d_:C&amp;V trigger bei Mototstopp:_d */
#define ACTR_STCLNVERIFY_COENGRDY_BP       1   /* 1 e_:C&amp;V trigger when engine in READY state:_e d_:C&amp;V trigger bei CoEng_st == READY:_d */
#define ACTR_STCLNVERIFY_CRANKING_BP       2   /* 2 e_:C&amp;V trigger when engine in CRANKING state:_e d_:C&amp;V trigger bei CoEng_st == CRANKING:_d */
#define ACTR_STCLNVERIFY_CLSDPOSVAL_BP     3   /* 3 e_:C&amp;V trigger when ECU is new and no offset is learned for CLOSE position:_e d_:C&amp;V trigger wenn kein Lernwert fuer CLOSE gelernt:_d */
#define ACTR_STCLNVERIFY_OPNPOSVAL_BP      4   /* 4 e_:C&amp;V trigger when ECU is new and no offset is learned for OPEN  position:_e d_:C&amp;V trigger wenn kein Lernwert fuer OPEN gelernt:_d */
#define ACTR_STCLNVERIFY_OVRRUN_BP         5   /* 5 e_:C&amp;V trigger during overrun by DSCHED:_e d_:C&amp;V trigger im Schub:_d                                    */
#define ACTR_STCLNVERIFY_STARTSTOP_BP      6   /* 6 e_:C&amp;V trigger during stop phase of Start-Stop:_e d_:C&amp;V trigger waehrend Stop Phase bei Start-Stop:_d */
#define ACTR_STCLNVERIFY_SPRGBRK_BP        7   /* 7 e_:spring break detection active:_e d_:Federbrucherkennung aktiviert:_d */
#define ACTR_STCLNVERIFY_LNGIDL_BP         8   /* 8 e_:C&amp;V trigger when long idle is active:_e d_:C&amp;V trigger bei lang andauernden Leerlauf:_d */
#define ACTR_STCLNVERIFY_DIAGTST_BP        9   /* 9 e_:C&amp;V trigger through diagnostic tester:_e d_:Trigger durch Diagnosetester:_d */
#define ACTR_STCLNVERIFY_EMPTY_10         10   /* A e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_STCLNVERIFY_EMPTY_11         11   /* B e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_STCLNVERIFY_EMPTY_12         12   /* C e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_STCLNVERIFY_EMPTY_13         13   /* D e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_STCLNVERIFY_EMPTY_14         14   /* E e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_STCLNVERIFY_STEXTDEM_BP      15   /* F e_:External C&amp;V trigger:_e d_:Externer C&amp;V Trigger:_d */
/* </TABLE> */
/**************************************************************************************************/
/**************************************************************************************************/
#define DELIB_ELECACTR_STEEPWR_TEMPMODELEEP_BP            			0   /* 0 e_:Status of Eep Write Process of the EEP block TEMPMODELEEP:_e d_:Status Eep Schreibvorgang des EEP Block TEMPMODELEEP:_d */
#define DELIB_ELECACTR_STEEPWR_ENGTEMP_BP                 			1   /* 1 e_:Status of Eep Write Process of the Engine Temperature:_e d_:Status Eep Schreibprozess der Motortemperatur:_d */
#define DELIB_ELECACTR_STEEPWR_EMPTY_2                              2   /* 2 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define DELIB_ELECACTR_STEEPWR_TEMPMODELVALCHG_BP         			3   /* 3 e_:Bit position to indicate the change in engine, armature and housing temperature:_e d_:Bit-Position, um die Änderung der Motor, Anker und Gehäusetemperatur zeigen:_d */
#define DELIB_ELECACTR_STEEPWR_EMPTY_4  			       			4   /* 4 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define DELIB_ELECACTR_STEEPWR_EMPTY_5				          		5   /* 5 e_:Bit unused:_e d_:Bit unbenutzt:_d*/                           
#define DELIB_ELECACTR_STEEPWR_TEMPMDLEEPERRSET_BP        			6   /* 6 e_:Bit position to set DFC_PrfXXXTempMdlEEPErrBXXX:_e d_:Bit-Position zu setzen DFC_PrfXXXTempMdlEEPErrBXXX:_d */ 
#define DELIB_ELECACTR_STEEPWR_EMPTY_7				                7   /* 7 e_:Bit unused:_e d_:Bit unbenutzt:_d */ 
/**************************************  ActrElec_ClnVrfyRlsCndTst  *************************************/
/**********  Bit position for the status of C&V release conditions of tester ClnVrfyRlsCndTst    ***************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_CVRLSCNDTST_STSTOP_BP         0   /* 0 e_:engine is stopped due to Start/Stop:_e d_:C & V Funktion ist deaktiviert, wenn der Motor gestoppt ist wegen Start / Stop:_d */
#define ACTR_CVRLSCNDTST_BATTVOLT_BP       1   /* 1 e_: operational battery voltage not reached:_e d_:operativen Batteriespannung nicht erreicht:_d */
#define ACTR_CVRLSCNDTST_ENGTEMPTHR_BP     2   /* 2 e_:engine temperature is outside necessary thresholds:_e d_:Motortemperatur außerhalb erforderlichen Schwellenwerte:_d */
#define ACTR_CVRLSCNDTST_ENGTEMP_BP        3   /* 3 e_:operational engine temperature is not reached:_e d_:betriebsfähige Maschine wird nicht erreicht:_d */
#define ACTR_CVRLSCNDTST_EXHTEMP_BP        4   /* 4 e_:operational exhaust gas temperature is not reached:_e d_:operativen Abgas wird nicht erreicht:_d                                    */
#define ACTR_CVRLSCNDTST_AIRTEMP_BP        5   /* 5 e_:operational environmental temperature is not reached:_e d_:betrieblichen Umweltschutzes wird nicht erreicht:_d */
#define ACTR_CVRLSCNDTST_INIEND_BP         6   /* 6 e_:duty cycle intialization is not completed:_e d_:Einschaltdauer Initialisierung nicht abgeschlossen:_d */
#define ACTR_CVRLSCNDTST_EPMENG_BP         7   /* 7 e_:engine speed is not equal to zero:_e d_:Motor Geschwindigkeit ist nicht gleich Null:_d */
#define ACTR_CVRLSCNDTST_BATTTHR_BP        8   /* 8 e_:battery voltage is less than/equal to threshold:_e d_:Batteriespannung kleiner / gleich dem Schwellwert:_d */
#define ACTR_CVRLSCNDTST_COEOM_BP          9   /* 9 e_:operating mode check :_e d_:Betriebsart Check:_d */
#define ACTR_CVRLSCNDTST_OFSLRNAVL_BP          10   /* A e_:offset learning possible condition for Clean and Verify Release by tester:_e d_:Offset Lernen möglich für „Clean and Verify“-Freigabe durch Tester:_d */
#define ACTR_CVRLSCNDTST_NOISERNGTSTDONE_BP    11   /* B e_:No Noise Range Check for Clean and Verify Release by tester:_e d_:Keine Rauschbereichsprüfung für „Clean and Verify“-Freigabe durch Tester:_d */
#define ACTR_CVRLSCNDTST_FIDCLNVRFY_BP         12   /* C e_:FId check for Clean and Verify Release:_e d_:FId check für “Clean and Verify”-Freigabe:_d */
#define ACTR_CVRLSCNDTST_EMPTY_13         13   /* D e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_CVRLSCNDTST_EMPTY_14         14   /* E e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_CVRLSCNDTST_EMPTY_15         15   /* F e_:Bit unused:_e d_:Bit unbenutzt:_d */

/* </TABLE> */

/***************************************************************************************************************/

/**************************************************************************************************/
/**************************************  Actr_stActvn  *************************************/
/**********  Bit position for the status of actor activation ***************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_ACTVN_RPM_BP             0   /* 0 e_:Actor activation by calibrateable RPM threshold:_e d_:Stelleraktivierung bei Erreichen einer applizierbaren Drehzahlschwelle:_d */
#define ACTR_ACTVN_T15_BP             1   /* 1 e_:Actor activation by T15:_e d_:Stelleraktivierung durch Klemme 15:_d */
#define ACTR_STEXTDEM__EMPTY_2        2   /* 2 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_3        3   /* 3 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_4        4   /* 4 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_5        5   /* 5 e_::_e d_::_d                                    */
#define ACTR_STEXTDEM__EMPTY_6        6   /* 6 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_7        7   /* 7 e_::_e d_::_d */

/* </TABLE> */

/***************************************************************************************************************/

/**************************************************************************************************/
/**************************************  Actr_stDeactvn  *************************************/
/**********  Bit position for the status of actor deactivation ***************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_DEACTVN_SHOFFCTRLDNE_BP  0   /* 0 e_:Actor deactivation at zero RPM:_e d_:Stellerdeaktivierung bei Erreichen Drehzahl Null:_d */
#define ACTR_DEACTVN_SPST_BP          1   /* 1 e_:Actor deactivation in eco stop:_e d_:Stelleraktivierung bei Eco Stop:_d */
#define ACTR_STEXTDEM__EMPTY_2        2   /* 2 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_3        3   /* 3 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_4        4   /* 4 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_5        5   /* 5 e_::_e d_::_d                                    */
#define ACTR_STEXTDEM__EMPTY_6        6   /* 6 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_7        7   /* 7 e_::_e d_::_d */

/* </TABLE> */

/**************************************************************************************************/
/**************************************************************************************************/
/**************************************  ActrElec_ClnVrfyCal.swtPermActDeactvn_C  *************************************/
/**********  Bit position for the deactivation of influence of permanent active state on C&V request   ***************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_CVPERMACTDEACTVN_CRK_BP       0   /* 0 e_:Deactivation of influence of permanent active state on C&V request by Cranking:_e d_:Deaktivierung des Einflusses auf C&V Anforderung während Motorstart:_d */
#define ACTR_CVPERMACTDEACTVN_CLSD_BP      1   /* 1 e_:Deactivation of influence of permanent active state on C&V request by no offset being learned for CLOSE position:_e d_:Deaktivierung des Einflusses auf C&V Anforderung wenn kein Lernwert fuer CLOSE gelernt:_d */
#define ACTR_CVPERMACTDEACTVN_OPN_BP       2   /* 2 e_:Deactivation of influence of permanent active state on C&V request by no offset being learned for OPEN position:_e d_:Deaktivierung des Einflusses auf C&V Anforderung wenn kein Lernwert fuer OPEN gelernt:_d */
#define ACTR_CVPERMACTDEACTVN_EMPTY_3      3   /* 3 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_CVPERMACTDEACTVN_EMPTY_4      4   /* 4 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_CVPERMACTDEACTVN_EMPTY_5      5   /* 5 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_CVPERMACTDEACTVN_EMPTY_6      6   /* 6 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_CVPERMACTDEACTVN_EMPTY_7      7   /* 7 e_:Bit unused:_e d_:Bit unbenutzt:_d */


/* </TABLE> */

/**************************************************************************************************/


/**************************************************************************************************/
/*****************************************  Actr_swtLrn_C  ****************************************/
/**********************  Bit position for the calibration parameter swtLrn_C  *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_SWTLRN_LRNCLSDCOND_BP         0   /* 0 e_:Learning of closed stop possible only via basic setting:_e d_:geschlossenen Anschlag Lernen, nur via Grundeinstellung möglich:_d */
#define ACTR_SWTLRN_LRNCLSD_BP             1   /* 1 e_:Learning of closed stop always possible:_e d_:geschlossenen Anschlag Lernen immer moeglich:_d */
#define ACTR_SWTLRN_LRNOPNCOND_BP          2   /* 2 e_:Learning of open stop possible only via basic setting:_e d_:offenen Anschlag Lernen, nur via Grundeinstellung möglich:_d */
#define ACTR_SWTLRN_LRNOPN_BP              3   /* 3 e_:Learning of open stop always possible:_e d_:offenen Anschlag Lernen immer moeglich:_d */
#define ACTR_SWTLRN_ATSACTV_BP             4   /* 4 e_:When learning occurs via an actuator test, all environmental conditions will be suppressed:_e d_:Beim Lernen via Stellgliedtest werden alle Umweltbedingungen ausgeblendet:_d */
#define ACTR_SWTLRN_FRSTLRN_BP             5   /* 5 e_:Trigger offset learning for new actuator:_e d_:Trigger zum Offset Lernen eines neuen Stellers:_d */
#define ACTR_SWTLRN_DLTEEP_BP              6   /* 6 e_:Deleting learned values in EEP:_e d_:Lernwerte löschen:_d */
#define ACTR_SWTLRN_SENSCURCLSD_BP         7   /* 7 e_:Learned values at CLOSED end stop will be taken to calculate the sensor surve:_e d_:Die gelernten Werte CLOSED am mechanischen Anschlag werden zur Berechnung der Sensorkennlinie herangezogen:_d */
#define ACTR_SWTLRN_SENSCUROPN_BP          8   /* 8 e_:Learned values at OPEN end stop will be taken to calculate the sensor curve:_e d_:Die gelernten Werte OPEN am mechanischen Anschlag werden zur Berechnung der Sensorkennlinie herangezogen:_d */
#define ACTR_SWTLRN_LRNVALFILT_BP          9   /* 9 e_:Filtering of lerned value:_e d_::_d */
#define ACTR_SWTLRN_EMPTY_10              10   /* A e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTLRN_EMPTY_11              11   /* B e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTLRN_EMPTY_12              12   /* C e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTLRN_EMPTY_13              13   /* D e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTLRN_EMPTY_14              14   /* E e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define ACTR_SWTLRN_EMPTY_15              15   /* F e_:Bit unused:_e d_:Bit unbenutzt:_d */
/* </TABLE> */
/**************************************************************************************************/
/***************************************************************************************************************/
/****************************************** DELib_stOpModeMaskExtRHU_C *************************************************/
/*****************************Bit position masks for application constant DELib_stOpModeMaskExtRHU_C*****************************/
/***************************************************************************************************************/
#define ACTR_EGSYS_BCH_BP                       0   /* 0 e_:EGSys_bCH indicates if the catalyst heating is active or not:_e d_:geschlossenen Anschlag Lernen, nur via Grundeinstellung möglich:_d */
#define ACTR_CSERS_STRLSMONRHU_BP               1   /* 1 e_:CSERS_stRlsMonRHU indicates if the Release condition for the monitoring of the cold start heating measures is active or not:_e d_:geschlossenen Anschlag Lernen immer moeglich:_d */
#define BIT_UNUSED_2                        2   /* 2 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define BIT_UNUSED_3                        3   /* 3 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define BIT_UNUSED_4                        4   /* 4 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define BIT_UNUSED_5                        5   /* 5 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define BIT_UNUSED_6                        6   /* 6 e_:Bit unused:_e d_:Bit unbenutzt:_d */
#define BIT_UNUSED_7                        7   /* 7 e_:Bit unused:_e d_:Bit unbenutzt:_d */


/**************************************************************************************************/
/*****************************************  Actr_stOfsLrnEnvCond  & Actr _TstrOfsLrnAbrt ****************************************/
/**********************  Bit position for the environmentatl condition stOfsLrnEnvCond   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_OFSLRN_BRKPRSD_BP                 0    /* 0 e_:Brake not pressed :_e d_:Bremse nicht gedrückt :_d */
#define ACTR_OFSLRN_ENVPRES_LOW_BP             1    /* 1 e_:Environmental pressure not low:_e d_:Umgebungsdruck nicht niedrig:_d */
#define ACTR_OFSLRN_ENGONTIME_SHO_BP           2    /* 2 e_:Engine ontime not short:_e d_:Motorbetriebszeit nicht kurz:_d */
#define ACTR_OFSLRN_AIRTEMP_OUTSIDERNG_BP      3    /* 3 e_:Airtemperature not outside desired range:_e d_:Lufttemperatur nicht außerhalb des gewünschten Bereichs:_d */
#define ACTR_OFSLRN_EXHTEMP_OUTSIDERNG_BP      4    /* 4 e_:Exhaust temperature not outside desired range:_e d_:Abgastemperatur nicht außerhalb des gewünschten Bereichs:_d */
#define ACTR_OFSLRN_ENGTEMP_OUTSIDERNG_BP      5    /* 5 e_:Engine temperature not outside desired range:_e d_:Motortemperatur nicht außerhalb des gewünschten Bereichs:_d */
#define ACTR_OFSLRN_BATTVOLT_OUTSIDERNG_BP     6    /* 6 e_:Battery voltage not outside desired range:_e d_::Batteriespannung nicht außerhalb des gewünschten Bereichs_d */
#define ACTR_OFSLRN_INJQTY_HI_BP               7    /* 7 e_:Injection quantity not high:_e d_:Einspritzmenge nicht hoch:_d */
#define ACTR_OFSLRN_PDSB_HI_BP                 8    /* 8 e_:Pressure disturbance not high:_e d_:Druckschwankung nicht hoch:_d */
#define ACTR_OFSLRN_ENGSPDHI_BP                9    /* 9 e_:Engine speed not above threshold:_e d_:Motordrehzahl nicht über der Schwelle:_d */
#define ACTR_OFSLRN_TIBEFOFSLRN_BP             10   /* A e_:Time to wait for mechanical relaxation of valves before starting Offset Learning is elapsed.*/
#define ACTR_OFSLRN_FIDRLS_BP                  11
#define ACTR_NOISERNGCHKDNE_BP				   12   /* C e_:Noise Range Check Done:_e d_:Lärmbereich prüfen Geschehen:_d */
/* </TABLE> */
/**************************************************************************************************/
/**************************************************************************************************/
/***************************************** Actr_stTst  ****************************************/
/**********************  Bit position for test state stTst   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_TSTACTV_BP        0     /* 0 e_:ETC test is active:_e d_::_d */
#define ACTR_TST_ENV_BP        1     /* 1 e_:Environmental conditions for the test is satisfied:_e d_::_d */
#define ACTR_PSTSTACTV_BP      2     /* 2 e_:Power stage test is under way:_e d_::_d */
#define ACTR_PSOLACTV_BP       3     /* 3 e_:Open load diagnosis test is active:_e d_::_d */
#define ACTR_ACTRTSTACTV_BP    4     /* 4 e_:Actuator test is active:_e d_::_d */
#define ACTR_SPRGBRKST_BP      5     /* 5 e_:spring break test is active:_e d_::_d */
#define ACTR_RSTLRN_BP         6     /* 6 e_:Brake pressed or not:_e d_::_d */
#define ACTR_TSTCMPL_BP        7     /* 7 e_:ETC test is successfully completed:_e d_::_d */
#define ACTR_TSTABRT_BP        8     /* 8 e_:ETC test is aborted due to faulty environmental conditions:_e d_::_d */
/* </TABLE> */
/**************************************************************************************************/


/**************************************************************************************************/
/*****************************************  Actr_stTstrOfsLrn  ****************************************/
/**********************  Bit position for the environmentatl condition stTstrOfsLrn   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_ETCOFSLRNABRT_BP        0   /* 0 e_:ETC Offset learing test is aborted due to environmental condtions:_e d_::_d */
#define ACTR_ETCOFSLRNACTV_BP        1   /* 1 e_:ETC Offset learing test is active:_e d_::_d */
#define ACTR_ETCOFSLRNCMPL_BP        2   /* 2 e_:ETC Offset learing test is completed:_e d_::_d */
#define ACTR_ETCOFSLRNENV_BP         3   /* 3 e_:Environmental condtions for ETC test is satisfied:_e d_::_d */
#define ACTR_ETCRESETLRN_BP          4   /* 4 e_:ETC Offset learing test is active:_e d_::_d */
/* </TABLE> */
/**************************************************************************************************/

/**************************************************************************************************/
/*****************************************  ActrElec_RmpEngOffCal.stRmpEngOff_C  ****************************************/
/***************************************  Bit position for the Engine Off Ramp   ******************************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_ENGOFFRAMPACTVALWAYS_BP        0   /* 0 e_:Engine Off ramp will be always active irrespective of T15_st:_e d_::_d */
/* </TABLE> */
/**************************************************************************************************/

/**************************************************************************************************/
/*****************************************  Actr_stRmpCondSet  ****************************************/
/**********************  Bit position for the Condition for Entry of Ramp Function   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_STRMPCONDSET_SET_BP            0   /* 0 e_:Entry condition for the Ramp Function is active:_e d_::_d */
#define ACTR_STRMPCONDSET_CLEANVERIFY_BP    1   /* 1 e_:Entry condition for Ramp Function during clean and verify is active:_e d_::_d */
#define ACTR_STRMPCONDSET_SOFTSHUTOFF_BP    2   /* 2 e_:Entry condition for Ramp function during soft shut off is active:_e d_::_d */
/**************************************************************************************************/

/**************************************************************************************************/
/****  Value of Actr_stActvn for Enabling Ol diagnosis   ******************************************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_STACTVN            2   /* e_:Value of Actr_stActvn for Enabling Ol diagnosis:_e d_:Wert der Actr_stActvn für das Aktivieren von Ol Diagnose:_d */
/**************************************************************************************************/

/**************************************************************************************************/
/*****************************************  Actr_stRmpCondRst  ****************************************/
/**********************  Bit position for the Condition for Exit of Ramp Function   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_STRMPCONDRST_RESET_BP          0   /* 0 e_:Exit condition for the Ramp condition is active:_e d_::_d */
#define ACTR_STRMPCONDRST_CLEANVERIFY_BP    1   /* 1 e_:Exit condition for Ramp Function during clean and verify is active:_e d_::_d */
#define ACTR_STRMPCONDRST_SOFTSHUTOFF_BP    2   /* 2 e_:Exit condition for Ramp function during soft shut off is active:_e d_::_d *//* </TABLE> */
/**************************************************************************************************/

/**************************************************************************************************/
/***************************************** Actr_TstrOfsLrnAbrt ****************************************/
/**********************  Bit position for abrtreason TstrOfsLrnAbrt  *********************/
/**************************************************************************************************/
#define ACTR_OFSLRN_T15_BP       10
#define ACTR_OFSLRN_SYS_ERR_BP   11
/**************************************************************************************************/


/**************************************************************************************************/
/***************************************** Actr_swtSrvTstconf_C & Actr_tstAbrtRsn   ****************************************/
/**********************  Bit position for the environmentatl condition swtSrvTstConf_C   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define BRK_PRSD_BP                     0     /* 0 e_:Brake pressed or not:_e d_::_d */
#define ACTR_ENVPRES_LOW_BP             1     /* 1 e_:Environmental condtion to be configured for low pressure :_e d_::_d */
#define ACTR_ENGONTIME_SHO_BP           2     /* 2 e_:Environmental condtion to be configured for Engine on time :_e d_::_d */
#define ACTR_AIRTEMP_OUTSIDERNG_BP      3     /* 3e_:Environmental condtion to be configured for Air temperature :_e d_::_d */
#define ACTR_EXHTEMP_OUTSIDERNG_BP      4     /* 4 e_:Environmental condtion to be configured for Exhaust temperature :_e d_::_d */
#define ACTR_ENGTEMPOUTSIDERNG_BP       5     /* 5 e_:Environmental condtion to be configured for Engine temperature :_e d_::_d */
#define ACTR_BATTVOLT_OUTSIDERNG_BP     6     /* 6 e_:Environmental condtion to be configured for Battery voltage :_e d_::_d */
#define ACTR_INJQTY_HI_BP               7     /* 7 e_:Environmental condtion to be configured for injection quantity:_e d_::_d */
#define ACTR_PDSB_HI_BP                 8     /* 8 e_:Environmental condtion to be configured for pressure disturbance :_e d_::_d */
#define ACTR_ENGSPD_HI_BP               9     /* 9 e_:Environmental condtion to be configured for engine speed :_e d_::_d */
#define ACTR_MONDISBLFRSTLRN_ACTV_BP    16    /* 10 e_:Environmental condtion to be configured for first offset learning :_e d_::_d */
/* </TABLE> */
/**************************************************************************************************/


/**************************************************************************************************/
/*****************************************   tstAbrtRsn  ****************************************/
/**************************************************************************************************/
/**************************************************************************************************/
#define ACTR_TST_T15_BP                 23    /* 10 e_:Environmental condtion to be configured for first offset learning :_e d_::_d */
#define ACTR_TST_ENGSPDHI_BP            24    /* 10 e_:Environmental condtion to be configured for first offset learning :_e d_::_d */
/**************************************************************************************************/





/**************************************************************************************************/
/***************************************** Actr_stTstRet  ****************************************/
/**********************  Bit position for the test result _stTstRet   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_RES_POS0_BP      0    /* 0 e_:Test result based on first functional grouping of DFC's:_e d_::_d */
#define ACTR_RES_POS1_BP      1    /* 1 e_:Test result based on second functional grouping of DFC's:_e d_::_d */
#define ACTR_RES_POS2_BP      2    /* 2 e_:Test result based on third functional grouping of DFC's:_e d_::_d */
#define ACTR_RES_POS3_BP      3    /* 3 e_:Test result based on fourth functional grouping of DFC's:_e d_::_d */
#define ACTR_RES_POS7_BP      7    /* 7 e_:Result of all the tested flags of DFC's used for ETC test:_e d_::_d */
/* </TABLE> */
/**************************************************************************************************/

/**************************************************************************************************/
/**************************** Actr_HbrCal.swtOlDiagMask_C  ****************************************/
/****************************  Calibration bit mask to enable OL diagnosis   *********************/
/**************************************************************************************************/
/* <TABLE> */
#define ENAOLDIAG_TEMPGOVOFF_BP          0    /* 0 e_:Enable Open Load Diagnosis during Temporary Governor OFF:_e d_:Freigabe der Lastabfalldiagnose beim temporären Regler AUS:_d */
#define ENAOLDIAG_STOPPHASE_STSP_BP      1    /* 1 e_:Enable Open Load Diagnosis during Stop Phase of StartStop function:_e d_:Freigabe der Lastabfalldiagnose bei der Stopp-Phase der StartStopp Funktion:_d */
#define ENAOLDIAG_ACTRDEACTV_BP          2    /* 1 e_:Enable Open Load Diagnosis when actuator is deactived:_e d_:Befähigen Sie Offene Lastdiagnose, wenn Auslöser deactived ist:_d */
/* </TABLE> */

/**************************************************************************************************/

/**************************************************************************************************/
/*****************************************  Actr_stOfsLrnRet  ****************************************/
/**********************  Bit position for the environmentatl condition stOfsLrnRet   *********************/
/**************************************************************************************************/
#define ACTR_OFSLRNRES_POS0_BP      0   /* 0 e_:Test result based on offset learning of DFC's:_e d_::_d */
#define ACTR_OFSLRNRES_POS7_BP      7   /* 7 e_:Result of all the tested flags of DFC's used for ETC offset learning test:_e d_::_d */

/**************************************************************************************************/
/*****************************************  Number of power stage errors that can be handled  ****************************************/
#define NUM_ELECPWM_PWRSTGERR_DIAG			4	/* Number of power stage errors that can be handled */

/**************************************************************************************************/
/*********************** DELIB Debug BP for Eep, PrfXXX_swtEepDbg_C  ******************************/
#define DELIB_EEPDBG_READTEMPMOD_BP     0 /* 0 Read error emulation for Temperature model*/
#define DELIB_EEPDBG_READTENGOFF_BP     1 /* 1 Read error emulation for tEngOff*/
#define DELIB_EEPDBG_READACTR_BP        2 /* 2 Read error emulation for PrfXXX*/
#define DELIB_EEPDBG_READDESVALCNT_BP   3 /* 3 Read error emulation for DesValCnt*/

/* Bit positions for collected fault message */
enum stMSErrBitPos{ ACTR_DFC_JAMVLVOPN_BP,
                    ACTR_DFC_JAMVLVCLS_BP,
                    ACTR_DFC_GOVDVTMIN_BP,
                    ACTR_DFC_GOVDVTMAX_BP,
                    ACTR_DFC_CURRLIM_BP,
                    ACTR_DFC_GOVDVTCLD_BP,
                    ACTR_DFC_PHYSRCMIN_BP,
                    ACTR_DFC_PHYSRCMAX_BP,
                    ACTR_DFC_SRCMIN_BP,
                    ACTR_DFC_SRCMAX_BP,
                    ACTR_DFC_SPRGBRK_BP,
                    ACTR_DFC_HBGOPNLD_BP,
                    ACTR_DFC_HBGOVRTMP_BP,
                    ACTR_DFC_HBGOVRCURR_BP,
                    ACTR_DFC_HBGTMPOVRCURR_BP,
                    ACTR_DFC_HBGUNDVTG_BP,
                    ACTR_DFC_HBGSCOVRLD_BP,
                    ACTR_DFC_HBGSCBATT1_BP,
                    ACTR_DFC_HBGSCBATT2_BP,
                    ACTR_DFC_HBGSCGND1_BP,
                    ACTR_DFC_HBGSCGND2_BP,
                    ACTR_DFC_SCB_BP,
                    ACTR_DFC_SCG_BP,
                    ACTR_DFC_OL_BP,
                    ACTR_DFC_OVRTMP_BP,
                    ACTR_DFC_DRFTCLD_BP,
                    ACTR_DFC_DRFTOPN_BP,
                    ACTR_DFC_DRFTRNG_BP,
                    ACTR_DFC_STLNSIG_BP,
                    ACTR_DFC_STLNNPL_BP,
                    ACTR_DFC_TMPERR_BP,
                    ACTR_DFC_PWMINSRC_BP,
                    ACTR_DFC_PWMINSCB_BP,
                    ACTR_DFC_PWMINSCG_BP,
                    ACTR_DFC_PWMINERR1_BP,
                    ACTR_DFC_PWMINERR2_BP,
                    ACTR_DFC_PWMINERR3_BP,
                    ACTR_DFC_PWMINERR4_BP,
                    ACTR_DFC_PWMINERR5_BP,
                    ACTR_DFC_PWMINERR6_BP,
                    ACTR_DFC_PWMINERR7_BP,
                    ACTR_DFC_PWMINERR8_BP,
                    ACTR_DFC_PWMINERR9_BP,
                    ACTR_DFC_PWMINERR10_BP,
                    ACTR_DFC_FMINSRC_BP,
                    ACTR_DFC_FMINERR1_BP,
                    ACTR_DFC_FMINERR2_BP,
                    ACTR_DFC_FMINERR3_BP,
                    ACTR_DFC_FMINERR4_BP,
                    ACTR_DFC_FMINERR5_BP,
                    ACTR_DFC_FMINERR6_BP,
                    ACTR_DFC_FMINERR7_BP,
                    ACTR_DFC_FMINERR8_BP,
                    ACTR_DFC_FMINERR9_BP,
                    ACTR_DFC_FMINERR10_BP,
                    ACTR_DFC_DIAGGRDKEY1_BP,
                    ACTR_DFC_DIAGGRDKEY2_BP,
					ACTR_DFC_DIAGGRDKEY3_BP,
					ACTR_DFC_DIAGGRDKEY4_BP,
					ACTR_DFC_DIAGGRDKEY5_BP,
					ACTR_DFC_DIAGGRDKEY6_BP,
					ACTR_DFC_DIAGGRDKEY7_BP,
					ACTR_DFC_DIAGGRDKEY8_BP,
					ACTR_DFC_DIAGGRDKEY9_BP,
					ACTR_DFC_DIAGGRDKEY10_BP,
					ACTR_DFC_DIAGGRDKEY11_BP,
					ACTR_DFC_DIAGGRDKEY12_BP,
					ACTR_DFC_FAILSAFEACTV_BP,
					ACTR_DFC_POSNSENSERR_BP,
					ACTR_DFC_PWMINTIPERDOUTDRNG_BP,
					ACTR_DFC_DIAGGRDKEYERR_BP,
					ACTR_DFC_SENTTYP_BP,
					ACTR_DFC_GOVDVTMINRHU1_BP,
					ACTR_DFC_GOVDVTMINRHU2_BP,
					ACTR_DFC_GOVDVTMAXRHU1_BP,
					ACTR_DFC_GOVDVTMAXRHU2_BP,
					ACTR_DFC_STLNSIGRHU_BP,
					ACTR_DFC_JAMVLVRHU2OPNON_BP,
					ACTR_DFC_JAMVLVRHU1OPNON_BP,
					ACTR_DFC_JAMVLVRHU2CLSDON_BP,
					ACTR_DFC_JAMVLVRHU1CLSDON_BP,
					ACTR_DFC_SENTCOM_BP,
					ACTR_DFC_SENTDATA_BP,
					ACTR_DFC_SENTFASTCH1SNSR_BP,
					ACTR_DFC_LONTIMEDRFTCLSD_BP,
					ACTR_DFC_LONTIMEDRFTOPN_BP,
					ACTR_DFC_SHRTTIMEDRFTCLSD_BP,
					ACTR_DFC_SHRTTIMEDRFTOPN_BP,
					ACTR_DFC_STLNGOVDVT_BP,
					ACTR_DFC_NUMDFC};

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
 /* WORKAROUND FOR MASTER/SLAVE -> ECBVlv and ECBVlvTwin uses the same ECU pins */
 #define ECBVlvTwin_O_D_MSLOC             ECBVlv_O_D_MSLOC
 #define ECBVlvTwin_O_D                   ECBVlv_O_D
 #define DIO_SET_ECBVlvTwin_O_D(val)      DIO_SET_ECBVlv_O_D(val)
 #define DIO_GETERRORINFO_ECBVlvTwin_O_D  DIO_GETERRORINFO_ECBVlv_O_D
 #define DIO_CLEARERR_ECBVlvTwin_O_D      D DIO_CLEARERR_ECBVlv_O_D
 #define DIO_TSTIMP_ECBVlvTwin_O_D        DIO_TSTIMP_ECBVlv_O_D
 #define DIO_GETFID_ECBVlvTwin_O_D        DIO_GETFID_ECBVlv_O_D
#endif


/* EEPROM data type -> Must be equal to Eep_module_t in eep_auto_conf.h */
typedef struct
{
    uint32  numReaMechBnd_u32;
    uint32  numRlsAtmpt_u32;
    sint16  uRelPosClsd_s16;
    sint16  uRelPosOpn_s16;
    sint16  uRelPosOpnLrnFst_s16;
    sint16  uRelPosClsdLrnFst_s16;
    uint8   stActr_u8;
    uint8   ctrActrDst_u8;
}DELib_Eep_t;



#endif /* ELECACTR_H_ */
