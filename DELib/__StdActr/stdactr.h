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

#ifndef _STDACTR_H
#define _STDACTR_H


/******************************** Bit position masks for application constant swtConf_C ********************************/
/*<TABLE>*/
#define DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP                0   /* 0 d_:Auswahl PwrStg Digital:_d e_:Select PwrStg Digital :_e*/
#define DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP                1   /* 1 d_:Auswahl PwrStg PWM:_d e_:Select PwrStg PWM:_e */
#define DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP               2   /* 2 d_:Auswahl Diagnosisfadeout Funktion:_d e_:Select Diagnosisfadeout function:_e */
#define DELIB_STDACTR_SWTCONF_DIGINCAL_BP                 3   /* 3 d_:Auswahl digitaler Sensor:_d e_:Select digital sensor:_e */
#define DELIB_STDACTR_SWTCONF_DIGINCAL2_BP                4   /* 4 d_:Auswahl digitaler Sensor 2:_d e_:Select digital sensor 2:_e */
#define DELIB_STDACTR_SWTCONF_INVDIGIN_BP                 5   /* 5 d_:Invertierung Sensorsignal:_d e_:Invertation of sensor signal:_e*/
#define DELIB_STDACTR_SWTCONF_INVDIGIN2_BP                6   /* 6 d_:Invertierung Sensorsignal 2:_d e_:Invertation of sensor signal 2:_e */
#define DELIB_STDACTR_SWTCONF_ENDSTOPSENS_BP              7   /* 7 d_:Auswahl Endlageanschlag:_d e_:Select sensor stop:_e */
#define DELIB_STDACTR_SWTCONF_ENDSTOPSENS2_BP             8   /* 8 d_:Auswahl Endlageanschlag 2:_d e_:Select sensor stop 2:_e */
#define DELIB_STDACTR_SWTCONF_FULLDEACTV_BP               9   /* 9 d_:Auswahl vollständige Deaktivierung über Kodierung :_d e_:Select full deactivation by coding information:_e */
#define DELIB_STDACTR_SWTCONF_OLDEACTV_BP                10   /* A d_:Auswahl Deaktivierung der OL-Erkennung über Kodierung:_d e_:Select deactivation of OL-detection by coding information:_e */
#define DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP              11   /* B d_:Auswahl Aktivierung Massetastung-Diagnose:_d e_:Select activation of diagnostic ground keying diagnosis:_e */
#define DELIB_STDACTR_SWTCONF_DTYLIMON_BP                12   /* C d_:Aktivierung Diagnose Tastverhaeltnis limitierung:_d e_:Activation dutycycle limitation during diagnosis:_e */
#define DELIB_STDACTR_SWTCONF_ATSNOPRIO_BP               13   /* D d_:Auswahl Reaktivierung von powerstage zu verhindern, wenn ATS aktiv ist:_d e_:Select to prevent reactivation of powerstage when ATS is active:_e */
#define DELIB_STDACTR_SWTCONF_TSTIMPLDEACTV_BP           14   /* E d_:testimpuls deaktiviert:_d e_:Test impulse deactive:_e */
#define DELIB_STDACTR_SWTCONF_PNPACTV_BP                 15   /* F d_:Plug and play aktiv:_d e_:Plug and play active:_e */
#define DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP               16   /* 10 d_:Auswahl PowerStage H-Bridge:_d e_:Select PowerStage H-Bridge:_e */
#define DELIB_STDACTR_SWTCONF_SWSHARING_BP               17   /* 12 d_:Software-Sharing innerhalb von DELib freigeben:_d e_:Enable software sharing within DELib:_e */
#define DELIB_STDACTR_SWTCONF_PLAUSIBILITY_BP            18   /* 11 d_:Auswahl PLAUSIBILITÄT:_d e_:select Plausibility:_e */
#define DELIB_STDACTR_SWTCONF_DITHER_BP                  19   /* 13 d_:Dithering aktiv:_d e_:Dithering active:_e */
#define DELIB_STDACTR_SWTCONF_MINRUN_BP                  20   /* 14 d_:Minimale Laufzeit aktiv:_d e_:Minimum runtime active:_e */
#define DELIB_STDACTR_SWTCONF_OBDRHUSTD_BP               21   /* 15 d_:Aktivieren RHU Mode in StdActr:_d e_:Enable RHU Mode in StdActr */
#define DELIB_STDACTR_SWTCONF_CLDSTRT_BP                 22   /* 16 d_:Caltstart aktiv:_d e_:Coldstart active:_e */
#define DELIB_STDACTR_SWTCONF_ATSRLS_BP                  23   /* 17 d_:ATS Freigabe aktive:_d e_:ATS Release active:_e */
#define DELIB_STDACTR_SWTCONF_DIAGCURR_BP                24   /* 18 d_:To control diagnostic current which is applicable only to CJ950:_d e_:Symptomatischen Strom zu kontrollieren, der nur auf CJ950 anwendbar ist:_e */
#define DELIB_STDACTR_COORDISBL_BP                       25   /* 19 d_:Machen Sie Koordinator von DELIB unfähig:_d e_:Coordinator of the Stdactr Disabled:_e */
#define DELIB_STDACTR_VDDISBL_BP                         26   /* 1A d_:Machen Sie den Virtuellen Treiber von DELIB unfähig:_d e_:Virtual driver of StdActr Disabled:_e */
#define DELIB_STDACTR_MSERRCOM_BP                        29   /* 1D d_:Master slave communication enabled:_d e_:Master slave kommunikation aktivier:_e */
#define DELIB_STDACTR_SWTCONF_EXTFRQDMD_BP               28   /* 1C d_:Externe Frequenzanforderung:_d e_:External frequency demand:_e */
#define DELIB_STDACTR_SWTCONF_PNPSCGDIS_BP               29   /* 1D d_:Bit unbenutzt:_d e_:SCG Disable when PNP is active:_e */
#define DELIB_STDACTR_SWTCONF_ACTRACTVFIRSTENGSTRT_BP    30   /* 1E d_:Aktor aktiv nach dem ersten Motorstart:_d e_:Actuator active after first engine start:_e */
#define DELIB_STDACTR_SWTCONF_ENABLE_31                  31   /* 1F d_:Aktuator aktiviert:_d e_:Actuator activated:_e */

/*</TABLE>*/

/******************************** Bit position masks for application constant swtConf2_C ********************************/
#define DELIB_STDACTR_SWTCONF2_DIGINSENS1EXT_BP      0   /* 0 d_:Auswahl PwrStg Digital:_d e_:First Digital input from external source :_e*/
#define DELIB_STDACTR_SWTCONF2_DIGINSENS2EXT_BP      1   /* 1 d_:Auswahl PwrStg PWM:_d e_:Second Digital input from external source:_e */
/******************************** Bit position masks for application constant swtConf2_C ********************************/

#define NUM_STDACTR_PWRSTGERR_DIAG			4 /* Number of power stage errors that is handled */

#define ACTR_COENG_READY_BP                0   /* 0 e_:perform power stage diagnosis routine during ready state for digital actuators:_e d_::_d */
#define ACTR_COENG_CRANKING_BP             1   /* 1 e_:perform power stage diagnosis routine during cranking state for digital actuators:_e d_::_d */
#define ACTR_COENG_STOPPING_BP             2   /* 2 e_:perform power stage diagnosis routine during stopping state for digital actuators:_e d_::_d */
#define ACTR_COENG_FINISH_BP               3   /* 3 e_:perform power stage diagnosis routine during finish state for digital actuators:_e d_::_d */
#define ACTR_EMPTY4_BP        			   4   /* 4 e_::_e d_::_d */
#define ACTR_EMPTY5_BP                     5   /* 5 e_::_e d_::_d                                    */
#define ACTR_EMPTY6_BP                     6   /* 6 e_::_e d_::_d */
#define ACTR_EMPTY7_BP                     7   /* 7 e_::_e d_::_d */
/*******************************************/
//Plausibilty feature #defines for PrfXXX_stPlaus
/**********************************************************/

#define CTRLDEMIN_BP 0
#define CTRLDEMAX_BP 1
#endif //Stdactr_H

/******************************** Bit positions for bit-coded Message CoEng_st in StdActr Coordinator ********************************/
/*<TABLE>*/
#define ACTR_COORD_COENG_STANDBY_BP			0    /* 0 e_:Engine in COENG_STANDBY state :_e d_:Motor im Zustand COENG_STANDBY:_d */
#define ACTR_COORD_COENG_READY_BP			1    /* 1 e_:Engine in COENG_READY state :_e d_:Motor im Zustand COENG_READY:_d */
#define ACTR_COORD_COENG_CRANKING_BP		2    /* 2 e_:Engine in COENG_CRANKING state :_e d_:Motor im Zustand COENG_CRANKING:_d */
#define ACTR_COORD_COENG_RUNNING_BP			3 	 /* 3 e_:Engine in COENG_RUNNING state :_e d_:Motor im Zustand COENG_RUNNING:_d */
#define ACTR_COORD_COENG_STOPPING_BP		4    /* 4 e_:Engine in COENG_STOPPING state :_e d_:Motor im Zustand COENG_STOPPING:_d */
#define ACTR_COORD_COENG_FINISH_BP			5    /* 5 e_:Engine in COENG_FINISH state :_e d_:Motor im Zustand COENG_FINISH:_d */
#define ACTR_COORD_COENG_STANDBYBOOT_BP		6    /* 6 e_:Engine in COENG_STANDBYBOOT state :_e d_:Motor im Zustand COENG_STANDBYBOOT:_d */

/*</TABLE>*/
