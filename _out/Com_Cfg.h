



/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

 
/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: Com / AR40.18.0.2                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.3.0.4                ECU Parameter Definition Version
 *
 
 </VersionHead>*/

#ifndef COM_CFG_H
#define COM_CFG_H

/***********************************************************************/
/*  Name           : COM_VersionInfoType                             */
/*  Description    : Vendor Information                                */
/***********************************************************************/



/*  START: Local #defines  */


#define COM_TX_TIME_BASE         0.01

#define COM_RX_TIME_BASE         0.01

#define COM_GW_TIME_BASE         0.0


#define COM_CONFIGURATION_ID                0

/************************ SIGNAL GROUP switches *************************/
/************************************************************************/
/* SIGNAL GROUP switches */

/* #define COM_TX_SIGNALGROUP */

/* #define COM_RX_SIGNALGROUP */
/************************************************************************/
/************************************************************************/

/************************ UPDATE_BIT switches ***************************/
/************************************************************************/

/* #define COM_RxSigUpdateBit */

/* #define COM_TxSigUpdateBit */

/* #define COM_RxSigGrpUpdateBit */

/* #define COM_TxSigGrpUpdateBit */

#if (defined(COM_RxSigUpdateBit) || defined(COM_TxSigUpdateBit) || defined(COM_RxSigGrpUpdateBit) || defined(COM_TxSigGrpUpdateBit))
#define COM_UPDATEBIT
#endif /* #if (defined(COM_RxSigUpdateBit) || defined(COM_TxUpdateBit) || defined(COM_RxSigGrpUpdateBit) || defined(COM_TxSigGrpUpdateBit)) */
/************************************************************************/
/************************************************************************/

/************************ RX TIME OUT switches **************************/
/************************************************************************/

/* #define COM_RxSigUpdateTimeout */

/* #define COM_RxSigGrpUpdateTimeout */

/* #define  COM_RxUpdateTimeoutNotify */

#define COM_RxIPduTimeout

#define COM_RxIPduTimeoutNotify

/* #define COM_RxTimeoutSignalActionReplace */


/* #define COM_RxTimeoutSignalGrpActionReplace */
/************************************************************************/
/************************************************************************/

/************************ TX TIME OUT switches **************************/
/************************************************************************/

/* #define COM_TxIPduTimeOut */

/* #define COM_TxIPduTimeOutNotify */
/************************************************************************/
/************************************************************************/


/********************* TRANSFER PROPERTY  switches **********************/
/************************************************************************/

/*#define COM_SigTriggeredOnChange*/


/*#define COM_SigGrpTriggeredOnChange*/

/************************************************************************/
/************************************************************************/

/********************* RX NOTIFICATION switches *************************/
/************************************************************************/

/* #define COM_RxSignalNotify */

/* #define COM_RxIPduNotification */

/* #define COM_RxSignalGrpNotify */
/************************************************************************/
/************************************************************************/


/********************* FILTER related switches **************************/
/************************************************************************/

/* #define COM_RxFilters */

/* #define COM_TxFilters */

#if (defined(COM_RxFilters) || defined(COM_TxFilters))
#define COM_FILTERS
#endif

/* #define COM_F_MASKEDNEWEQUALSX */

/* #define COM_F_MASKEDNEWDIFFERSX */

/* #define COM_F_MASKEDNEWDIFFERSOLD */

/* #define COM_F_NEWISWITHIN_POS */

/* #define COM_F_NEWISWITHIN_NEG */

/* #define COM_F_NEWISOUTSIDE_POS */

/* #define COM_F_NEWISOUTSIDE_NEG */

/* #define COM_F_ONEEVERYN */
/************************************************************************/
/************************************************************************/

/*********************** RX INVALID switches ****************************/
/************************************************************************/

/* #define COM_RxSigInvalid */

/* #define COM_RxSigInvalidNotify */

/* #define COM_RxSigGrpInvalid */

/* #define COM_RxSigGrpInvalidNotify */

/* #define COM_RxSigGrpInvalidActionReplace */

/************************************************************************/
/************************************************************************/

/*********************** TX INVALID switches ****************************/
/************************************************************************/
#define COM_TxInvalid

/* #define COM_TxGrpSigInvalid */
/************************************************************************/
/************************************************************************/

/******************* RX IPdu Deferred Processing ************************/
/************************************************************************/
/* #define COM_RxIPduDeferredProcessing */
/* #define COM_RxSignalGrpDeferredProcessing */

/************************************************************************/
/************************************************************************/

/********************* DYNAMIC SIGNAL switches **********************/
/************************************************************************/
/* #define COM_TX_DYNAMIC_SIGNAL_SUPPORT */


/* #define COM_RX_DYNAMIC_SIGNAL_SUPPORT */

/********************* FLOAT64 switches **********************/
/************************************************************************/
/* #define COM_TXGRPSIG_FLOAT64SUPP */

/* #define COM_TXSIG_FLOAT64SUPP */

/* #define COM_RXSIG_FLOAT64SUPP */

/* #define COM_RXGRPSIG_FLOAT64SUPP */
/* #define COM_FLOAT32SUPP */
/* #define COM_GRPSIGFLOAT32SUPP */

/************************** Misc FEATURES *******************************/
/************************************************************************/

/* #define COM_ERRORNOTIFICATION */

/* #define COM_TXDOUBLEBUFFER */

#define COM_RxIPduCallOuts

#define COM_TxIPduCallOuts


/*#define COM_MIXEDPHASESHIFT*/


#define COM_TxIPduNotification

#define COM_CONFIGURATION_USE_DET           STD_OFF
#define COM_VERSION_INFO_API                STD_OFF

#define COM_COMMON_TX_PERIOD                STD_OFF
#define COM_ENABLE_JITTERFLITER                STD_OFF
/* #define COM_ENABLE_READRXIPDULENGTH */

#define     COM_IPDUCONTROL_VIA_CALIBRATION
/* #define COM_TXPDU_TIMEPERIOD_VIA_CALIBRATION */
/* #define COM_RXPDU_TIMEOUT_VIA_CALIBRATION */
/* #define COM_TXPDU_DEFERREDPROCESSING */
#define COM_ARSRVLIB_SUPPORT
#define COM_PROVIDE_IPDU_STATUS

/* #define COM_TXSCHEDULED_DIFF_TIMEBASE */
/* #define COM_MULTICORE_SUPPORT */

/* #define COM_SIGNALGATEWAY */

/* #define COM_SIGNALGROUPGATEWAY */

/* #define COM_TP_IPDUTYPE */

/* #define COM_CANCELTRANSMITSUPPORT */

/************************************************************************/
/************************************************************************/



/*  START: Local #defines  */

#define COM_NUM_RX_SIGNALS        507u
#define COM_NUM_TX_SIGNALS        189u
#define COM_NUM_TX_IPDU         18u
#define COM_NUM_RX_IPDU         31u
#define COM_NUM_TOTAL_IPDU_GRP  24u
#define COM_NUM_ARR_IPDUGRPVECT    3u
#define COM_NUM_GWSRC_SIGNALS  0u
#define COM_NUM_GWSRC_GRPSIGNALS  0u
#define COM_NUM_GWSRC_IPDUS     0u
#define COM_NUM_GRPSIG_NOGW     0u

#ifdef COM_RxIPduDeferredProcessing

    /* Buffer to hold data for deferred signal processing */
    #define COM_MAX_DEFERRED_IPDUBUFF_SIZE  1
#endif /* #ifdef COM_RxIPduDeferredProcessing */



#define COM_UPDATE_MAX      0xFF    /* max ipdu size */

#define COM_MAX_IPDU_SIZE 8 /* in bytes */

#define COM_RXTIMER_MAX            0xFFFFu
/*  END: Local #defines  */

/* Start Type Declarations*/

/* Enum for Com status, Init/uninit */
typedef enum
{
    COM_UNINIT,
    COM_INIT
}Com_StatusType;

/* Filter type */
#if defined(COM_F_MASKEDNEWEQUALSX) || defined(COM_F_MASKEDNEWDIFFERSX)
    typedef struct
    {
        uint32 Mask;
        uint32 X_Val;
    }Com_MaskXType;
#endif
#if defined(COM_F_NEWISWITHIN_POS) || defined(COM_F_NEWISOUTSIDE_POS)
    typedef struct
    {
        uint32 Min;
        uint32 Max;
    }Com_POSMinMaxType;
#endif
#if defined(COM_F_NEWISWITHIN_NEG) || defined(COM_F_NEWISOUTSIDE_NEG)
    typedef struct
    {
        sint32 Min;
        sint32 Max;
    }Com_NEGMinMaxType;
#endif
#ifdef COM_F_ONEEVERYN
    typedef struct
    {
        uint32 Period;
        uint32 Offset;
        uint8  Occurrence;
    }Com_OneEveryNType;
#endif

    typedef uint16 Com_SignalIdType;
#if defined(COM_TX_SIGNALGROUP) || defined(COM_RX_SIGNALGROUP)
    typedef uint16 Com_SignalGroupIdType;
#endif


typedef uint8 Com_IpduIdType;


typedef uint16 Com_IpduGroupIdType;

typedef uint8 Com_IpduGroupVector[COM_NUM_ARR_IPDUGRPVECT];




typedef uint8    Com_GrpSignalIdType;



typedef uint16    Com_NoOfTxGrpSignalType;
    

typedef uint16    Com_NoOfRxGrpSignalType;
    

#ifdef COM_TX_SIGNALGROUP




typedef uint8    Com_TxIntGrpSignalIdType;

#endif

#ifdef COM_RX_SIGNALGROUP

typedef uint8    Com_RxIntGrpSignalIdType; 


#endif






typedef uint8    Com_TxIntSignalIdType;



typedef uint16    Com_RxIntSignalIdType;







#ifdef COM_TX_SIGNALGROUP



 
 typedef uint8 Com_TxIntSignalGroupIdType;
 
#endif

#ifdef COM_RX_SIGNALGROUP 
  
 typedef uint8 Com_RxIntSignalGroupIdType;
 
 

#endif







typedef uint8   Com_BitsizeType;
typedef uint8 Com_BitpositionType;
#if defined(COM_TxFilters) || defined (COM_RxFilters) 
typedef uint8   Com_FilterType;
#endif

typedef uint8 Com_RxGwQueueIndexType;
#if defined(COM_SigTriggeredOnChange) || defined(COM_SigGrpTriggeredOnChange)
typedef uint8   Com_OldValType;
#endif


typedef uint16 Com_SigBuffIndexType;



typedef uint8 Com_RxGrpSigBuffIndexType;


typedef uint8 Com_TxGrpSigBuffIndexType;

/*  END: Type Declaration  */



/* Signal IDs*/
/* Tx Signal ID*/
    #define ComSignal_Motor_08_CHK 0
    #define ComSignal_Motor_08_BZ 1
    #define ComSignal_MO_QBit_Drehzahl_02 2
    #define ComSignal_MO_QBit_Fahrpedalwerte_02 3
    #define ComSignal_MO_Status_Zylabschalt_02 4
    #define ComSignal_MO_Drehzahl_02 5
    #define ComSignal_MO_Fahrpedalrohwert_02 6
    #define ComSignal_MO_Oeldruck 7
    #define ComSignal_MO_Anzeigedrehz 8
    #define ComSignal_MO_Ladedruck 9
    #define ComSignal_MO_KVS 10
    #define ComSignal_MO_KVS_Ueberlauf 11
    #define ComSignal_Motor_05_CHK 12
    #define ComSignal_Motor_05_BZ 13
    #define ComSignal_MO_EKlKomLeiRed 14
    #define ComSignal_MO_Freig_Reku 15
    #define ComSignal_MO_Klima_Eingr 16
    #define ComSignal_MO_Status_Normalbetrieb_02 17
    #define ComSignal_MO_Schaltbeeinfl_Leistungsbegr 18
    #define ComSignal_MO_Schaltbeeinfl_Partikelfilter 19
    #define ComSignal_MO_Prio_MIN_Wunschdrehzahl 20
    #define ComSignal_MO_Freig_Anlass 21
    #define ComSignal_MO_Aussp_Anlass 22
    #define ComSignal_MO_MAX_Wunschdrehzahl 23
    #define ComSignal_MO_Prio_MAX_Wunschdrehzahl 24
    #define ComSignal_MO_Luftpfad_aktiv 25
    #define ComSignal_MO_v_Begrenz_Aktiv 26
    #define ComSignal_MO_v_Begrenz_Aktivierbar 27
    #define ComSignal_MO_Verbot_EKP 28
    #define ComSignal_MO_Anf_Pruefimpuls 29
    #define ComSignal_MO_Anf_KL75 30
    #define ComSignal_MO_Charisma_FahrPr 31
    #define ComSignal_MO_Charisma_Status 32
    #define ComSignal_MO_Charisma_Umschaltung 33
    #define ComSignal_MO_Handshake_STH_Motor_05 34
    #define ComSignal_MO_MIN_Wunschdrehzahl 35
    #define ComSignal_MO_Drehzahlbeeinflussung 36
    #define ComSignal_Motor_01_CHK 37
    #define ComSignal_Motor_01_BZ 38
    #define ComSignal_MO_Mom_o_ex 39
    #define ComSignal_MO_Mom_m_ex 40
    #define ComSignal_MO_Mom_Verlust 41
    #define ComSignal_MO_Mom_Begrenzung 42
    #define ComSignal_MO_Mom_Fahrerwunsch 43
    #define ComSignal_MO_Kickdown 44
    #define ComSignal_MO_KD_Fehler 45
    #define ComSignal_MO_QBit_Ansaugluft_Temp 46
    #define ComSignal_MO_QBit_Oel_Temp 47
    #define ComSignal_MO_QBit_Kuehlmittel_Temp 48
    #define ComSignal_MO_Stellgliedtest_Soundaktuator 49
    #define ComSignal_MO_HYB_Fehler_HV_Netz 50
    #define ComSignal_MO_aktives_Getriebeheizen 51
    #define ComSignal_MO_Absperrventil_oeffnen 52
    #define ComSignal_MO_Ansaugluft_Temp 53
    #define ComSignal_MO_Oel_Temp 54
    #define ComSignal_MO_Kuehlmittel_Temp 55
    #define ComSignal_MO_Hoeheninfo 56
    #define ComSignal_MO_Kennfeldk 57
    #define ComSignal_MO_Versionsinfo 58
    #define ComSignal_MO_Getriebe_kuehlen 59
    #define ComSignal_MO_Mom_Traegheit_02 60
    #define ComSignal_MO_Heizungspumpenansteuerung 61
    #define ComSignal_MO_SpannungsAnf 62
    #define ComSignal_MO_Nachlaufzeit_Heizungspumpe 63
    #define ComSignal_Motor_03_CHK 64
    #define ComSignal_Motor_03_BZ 65
    #define ComSignal_MO_QBit_Fahrpedalwerte_01 66
    #define ComSignal_MO_QBit_Motormomente 67
    #define ComSignal_MO_QBit_Fahrer_bremst 68
    #define ComSignal_MO_QBit_Drehzahl_01 69
    #define ComSignal_MO_Drehzahl_01 70
    #define ComSignal_MO_Moment_im_Leerlauf 71
    #define ComSignal_MO_Interlock 72
    #define ComSignal_MO_BLS 73
    #define ComSignal_MO_Fahrer_bremst 74
    #define ComSignal_MO_Konsistenz_Bremsped 75
    #define ComSignal_MO_Kuppl_schalter 76
    #define ComSignal_MO_Timeout_ESP 77
    #define ComSignal_MO_Motor_laeuft 78
    #define ComSignal_MO_Solldrehz_Leerlauf 79
    #define ComSignal_MO_Fahrpedalrohwert_01 80
    #define ComSignal_MO_erste_Ungenauschwelle 81
    #define ComSignal_MO_QBit_Stressfaktor 82
    #define ComSignal_MO_Stressfaktor 83
    #define ComSignal_TSK_03_CHK 84
    #define ComSignal_TSK_03_BZ 85
    #define ComSignal_FAS_Wunschgeschw 86
    #define ComSignal_FAS_Status_Prim_Anz 87
    #define ComSignal_FAS_Texte_Primaeranz 88
    #define ComSignal_FAS_Status_Anzeige 89
    #define ComSignal_TSK_04_CHK 90
    #define ComSignal_TSK_04_BZ 91
    #define ComSignal_TSK_zul_Regelabw 92
    #define ComSignal_TSK_ax_Getriebe 93
    #define ComSignal_TSK_Wunsch_Uebersetz 94
    #define ComSignal_TSK_Freig_WU 95
    #define ComSignal_TSK_Limiter_aktiv 96
    #define ComSignal_TSK_Status_GRA_ACC_02 97
    #define ComSignal_Motor_02_CHK 98
    #define ComSignal_Motor_02_BZ 99
    #define ComSignal_MO_Mom_ZWR 100
    #define ComSignal_MO_Mom_Soll 101
    #define ComSignal_MO_Mom_Ist 102
    #define ComSignal_MO_Status_Zylabschalt_01 103
    #define ComSignal_MO_Status_Normalbetrieb_01_Motor_02 104
    #define ComSignal_MO_StartStopp_Status 105
    #define ComSignal_MO_StartStopp_Motorstopp 106
    #define ComSignal_MO_StartStopp_Wiederstart 107
    #define ComSignal_MO_Ext_E_Fahrt_aktiv 108
    #define ComSignal_MO_Gangposition 109
    #define ComSignal_MO_Momentenintegral 110
    #define ComSignal_OBD_Eng_Cool_Temp 111
    #define ComSignal_OBD_Minimum_Trip 112
    #define ComSignal_OBD_Driving_Cycle 113
    #define ComSignal_OBD_Warm_Up_Cycle 114
    #define ComSignal_OBD_Normed_Trip 115
    #define ComSignal_OBD_Calc_Load_Val 116
    #define ComSignal_OBD_Abs_Throttle_Pos 117
    #define ComSignal_OBD_Abs_Load_Val 118
    #define ComSignal_OBD_Abs_Pedal_Pos 119
    #define ComSignal_OBD_Kaltstart_Denominator 120
    #define ComSignal_TSK_02_CHK 121
    #define ComSignal_TSK_02_BZ 122
    #define ComSignal_TSK_Anhalten 123
    #define ComSignal_TSK_Status_GRA_ACC_01 124
    #define ComSignal_TSK_Fahrzeugmasse 125
    #define ComSignal_TSK_QBit_Fahrzeugmasse 126
    #define ComSignal_TSK_Radbremsmom 127
    #define ComSignal_TSK_Standby_Anf_ESP 128
    #define ComSignal_TSK_Codierung_ACC 129
    #define ComSignal_TSK_Zwangszusch_ESP 130
    #define ComSignal_TSK_Freig_Verzoeg_Anf 131
    #define ComSignal_TSK_Verzoeg_Anf 132
    #define ComSignal_TSK_01_CHK 133
    #define ComSignal_TSK_01_BZ 134
    #define ComSignal_TSK_QBit_Steigung 135
    #define ComSignal_TSK_Status_AB 136
    #define ComSignal_TSK_Steigung 137
    #define ComSignal_TSK_amax_moeglich 138
    #define ComSignal_TSK_Getriebeinfo 139
    #define ComSignal_Motor_Code_01_CHK 140
    #define ComSignal_Motor_Code_01_BZ 141
    #define ComSignal_MO_Faktor_Momente 142
    #define ComSignal_MO_Hybridfahrzeug 143
    #define ComSignal_MO_Code 144
    #define ComSignal_MO_Getriebe_Code 145
    #define ComSignal_MO_StartStopp_Codiert 146
    #define ComSignal_MO_Anzahl_Zyl 147
    #define ComSignal_MO_Kraftstoffart 148
    #define ComSignal_MO_Hubraum 149
    #define ComSignal_MO_Ansaugsystem 150
    #define ComSignal_MO_Leistung 151
    #define ComSignal_MO_Abgastyp 152
    #define ComSignal_MO_Einspritzart 153
    #define ComSignal_WIV_t_min 154
    #define ComSignal_WIV_t_max 155
    #define ComSignal_WIV_W_min 156
    #define ComSignal_WIV_W_max 157
    #define ComSignal_WIV_Russindex 158
    #define ComSignal_WIV_Verschleissindex 159
    #define ComSignal_NMH_MO_Start_1 160
    #define ComSignal_NMH_MO_Start_2 161
    #define ComSignal_NMH_MO_Normal_Mode_1 162
    #define ComSignal_NMH_MO_Normal_Mode_2 163
    #define ComSignal_NMH_MO_Car_WakeUp 164
    #define ComSignal_NMH_MO_Per_WakeUp 165
    #define ComSignal_NMH_MO_Fkt_WakeUp 166
    #define ComSignal_NMH_MO_NM_aktiv_Klemme_15 167
    #define ComSignal_NMH_MO_NM_aktiv_Diagnose 168
    #define ComSignal_NMH_MO_NM_aktiv_Start 169
    #define ComSignal_NMH_MO_NM_aktiv_EKP_Vorlauf 170
    #define ComSignal_NMH_MO_NM_aktiv_STH_Betrieb 171
    #define ComSignal_NMH_MO_NM_aktiv_HV_Abschaltung 172
    #define ComSignal_NMH_MO_kein_NL 173
    #define ComSignal_NMH_MO_NL_Kuehlerluefter 174
    #define ComSignal_NMH_MO_NL_Diagnose 175
    #define ComSignal_NMH_MO_NL_WFS 176
    #define ComSignal_NMH_MO_NL_EEPROM 177
    #define ComSignal_NMH_MO_NL_Sonstige 178
    #define ComSignal_NMH_MO_Signalfehler 179
    #define ComSignal_NMH_MO_TimeOut_Fehler 180
    #define ComSignal_NMH_MO_CAN_Diag_deaktiv 181
    #define ComSignal_NMH_MO_KompSchutz 182
    #define ComSignal_NMH_MO_Mute_Mode 183
    #define ComSignal_NMH_MO_Transport_Mode 184
    #define ComSignal_NMH_MO_Abschaltstufe_aktiv 185
    #define ComSignal_NMH_MO_Eindraht_Fehler 186
    #define ComSignal_NMH_MO_Lokalaktiv 187
    #define ComSignal_NMH_MO_Subsystemaktiv 188

/* Rx Signal ID*/
    #define ComSignal_ESP_05_CHK 0
    #define ComSignal_ESP_05_BZ 1
    #define ComSignal_ESP_QBit_Bremsdruck 2
    #define ComSignal_ESP_QBit_Fahrer_bremst 3
    #define ComSignal_ESP_Schwelle_Unterdruck 4
    #define ComSignal_ESP_Bremsdruck 5
    #define ComSignal_ESP_Fahrer_bremst 6
    #define ComSignal_ESP_Verz_TSK_aktiv 7
    #define ComSignal_ESP_Lenkeingriff_ADS 8
    #define ComSignal_ESP_Konsistenz_TSK 9
    #define ComSignal_ESP_Bremsruck_AWV2 10
    #define ComSignal_ESP_Konsistenz_AWV2 11
    #define ComSignal_ECD_Fehler 12
    #define ComSignal_ECD_nicht_verfuegbar 13
    #define ComSignal_ESP_Status_Bremsentemp 14
    #define ComSignal_ESP_Autohold_Standby 15
    #define ComSignal_ESP_HDC_Standby 16
    #define ComSignal_ESP_HBA_aktiv 17
    #define ComSignal_ESP_Prefill_ausgeloest 18
    #define ComSignal_ESP_Rueckwaertsfahrt_erkannt 19
    #define ComSignal_ESP_StartStopp_Info 20
    #define ComSignal_ESP_Eingr_HL 21
    #define ComSignal_ESP_Eingr_HR 22
    #define ComSignal_ESP_Eingr_VL 23
    #define ComSignal_ESP_Eingr_VR 24
    #define ComSignal_ESP_BKV_Unterdruck 25
    #define ComSignal_ESP_Autohold_aktiv 26
    #define ComSignal_ESP_FStatus_Anfahrhilfe 27
    #define ComSignal_ESP_Verz_EPB_aktiv 28
    #define ComSignal_ECD_Bremslicht 29
    #define ComSignal_ESP_Verzoeg_EPB_verf 30
    #define ComSignal_ESP_Status_Bremsdruck 31
    #define ComSignal_ESP_Anforderung_EPB 32
    #define ComSignal_LWI_01_CHK 33
    #define ComSignal_LWI_01_BZ 34
    #define ComSignal_LWI_Sensorstatus 35
    #define ComSignal_LWI_QBit_Sub_Daten 36
    #define ComSignal_LWI_QBit_Lenkradwinkel 37
    #define ComSignal_LWI_Lenkradwinkel 38
    #define ComSignal_LWI_VZ_Lenkradwinkel 39
    #define ComSignal_LWI_VZ_Lenkradw_Geschw 40
    #define ComSignal_LWI_Lenkradw_Geschw 41
    #define ComSignal_LWI_Sub_Daten 42
    #define ComSignal_LWI_01_CRC 43
    #define ComSignal_EPB_01_CHK 44
    #define ComSignal_EPB_01_BZ 45
    #define ComSignal_EPB_QBit_Laengsbeschleunigung 46
    #define ComSignal_EPB_QBit_Pedalweg_Kuppl 47
    #define ComSignal_EPB_BCM2_Motor_Wakeup 48
    #define ComSignal_EPB_Freig_Verzoeg_Anf 49
    #define ComSignal_EPB_Verzoeg_Anf 50
    #define ComSignal_EPB_Laengsbeschleunigung 51
    #define ComSignal_EPB_Pedalweg_Kuppl 52
    #define ComSignal_EPB_Anfahrwunsch_erkannt 53
    #define ComSignal_EPB_Fehlerstatus 54
    #define ComSignal_EPB_Schalterposition 55
    #define ComSignal_EPB_QBit_Schalterpos 56
    #define ComSignal_EPB_Konsistenz_ACC 57
    #define ComSignal_EPB_Spannkraft 58
    #define ComSignal_EPB_Status 59
    #define ComSignal_EPB_KD_Fehler 60
    #define ComSignal_SCU_01_CHK 61
    #define ComSignal_SCU_01_BZ 62
    #define ComSignal_SCU_Ue_Winkel_ADS 63
    #define ComSignal_SCU_VZ_Ue_Winkel_ADS 64
    #define ComSignal_SCU_Soll_Ue_Winkel 65
    #define ComSignal_SCU_max_Gradient 66
    #define ComSignal_SCU_VZ_Soll_Ue_Winkel 67
    #define ComSignal_SCU_Status 68
    #define ComSignal_SCU_KD_Fehler 69
    #define ComSignal_SCU_01_CRC 70
    #define ComSignal_STH_Funk_ein 71
    #define ComSignal_STH_Funk_aus 72
    #define ComSignal_STH_Zusatzheizung 73
    #define ComSignal_STH_LED 74
    #define ComSignal_STH_Pumpe_ein 75
    #define ComSignal_STH_Geblaese 76
    #define ComSignal_STH_EKP_Anst 77
    #define ComSignal_STH_Start_folgt 78
    #define ComSignal_STH_Ventiloeffnungszeit 79
    #define ComSignal_STH_Waermeeintrag 80
    #define ComSignal_STH_KVS 81
    #define ComSignal_STH_Fehlerstatus 82
    #define ComSignal_STH_Heizleistung 83
    #define ComSignal_STH_Wassertemp 84
    #define ComSignal_STH_Motorvorwaermung 85
    #define ComSignal_STH_Servicemode 86
    #define ComSignal_STH_war_aktiv 87
    #define ComSignal_STH_KVS_Ueberlauf 88
    #define ComSignal_STH_KD_Fehler 89
    #define ComSignal_AB_Belegung_VB 90
    #define ComSignal_AB_Gurtschloss_FA 91
    #define ComSignal_AB_Gurtschloss_BF 92
    #define ComSignal_AB_Gurtschloss_Reihe2_FA 93
    #define ComSignal_AB_Gurtschloss_Reihe2_MI 94
    #define ComSignal_AB_Gurtschloss_Reihe2_BF 95
    #define ComSignal_AB_Gurtschloss_Reihe3_FA 96
    #define ComSignal_AB_Gurtschloss_Reihe3_MI 97
    #define ComSignal_AB_Gurtschloss_Reihe3_BF 98
    #define ComSignal_AB_Sitzpos_Sens_FA 99
    #define ComSignal_AB_Sitzpos_Sens_BF 100
    #define ComSignal_Klemmen_Status_01_CHK 101
    #define ComSignal_Klemmen_Status_01_BZ 102
    #define ComSignal_ZAS_Kl_S 103
    #define ComSignal_ZAS_Kl_15 104
    #define ComSignal_ZAS_Kl_X 105
    #define ComSignal_ZAS_Kl_50 106
    #define ComSignal_BCM1_02_alt 107
    #define ComSignal_Wischer_01_alt 108
    #define ComSignal_Klima_02_alt 109
    #define ComSignal_BCM1_01_alt 110
    #define ComSignal_ESP_07_alt 111
    #define ComSignal_TSG_BT_1_alt 112
    #define ComSignal_TSG_HL_1_alt 113
    #define ComSignal_TSG_HR_1_alt 114
    #define ComSignal_Motor_02_alt 115
    #define ComSignal_Klima_Sensor_02_alt 116
    #define ComSignal_TSG_FT_1_alt 117
    #define ComSignal_Motor_05_alt 118
    #define ComSignal_QSP_01_alt 119
    #define ComSignal_Parkhilfe_01_alt 120
    #define ComSignal_Fahrwerk_02_alt 121
    #define ComSignal_GW_05_va_27 122
    #define ComSignal_BCM1_MH_WIV_Schalter 123
    #define ComSignal_Wischer_vorne_aktiv 124
    #define ComSignal_BCM1_Rueckfahrlicht_Schalter 125
    #define ComSignal_MO_Status_Normalbetrieb_01 126
    #define ComSignal_KL_Zuheizer_Freigabe 127
    #define ComSignal_BCM1_Vorwaertsgang_eingelegt 128
    #define ComSignal_ESP_Codierung_ADS 129
    #define ComSignal_QSP_StartStopp_Info 130
    #define ComSignal_FA_StartStopp_Info 131
    #define ComSignal_PH_StartStopp_Info 132
    #define ComSignal_KL_Beschlagsgefahr 133
    #define ComSignal_BCM1_GLW_Fernlicht_Anf 134
    #define ComSignal_BCM1_RFahrlicht_Fzg_Anf 135
    #define ComSignal_FT_Tuer_geoeffnet 136
    #define ComSignal_MO_Handshake_STH 137
    #define ComSignal_FT_Sperrklinke 138
    #define ComSignal_BCM1_OBD_FStatus_ATemp 139
    #define ComSignal_BCM1_Aussen_Temp_ungef 140
    #define ComSignal_BCM1_Oeldruck_Schalter 141
    #define ComSignal_BCM1_Oeldruck_Schalter_2 142
    #define ComSignal_BT_Tuer_geoeffnet 143
    #define ComSignal_HL_Tuer_geoeffnet 144
    #define ComSignal_HR_Tuer_geoeffnet 145
    #define ComSignal_BCM1_Adaptive_Lichtvert_Anf 146
    #define ComSignal_BCM1_Gleitende_Leuchtw_Anf 147
    #define ComSignal_BCM1_Schalter_StartStopp 148
    #define ComSignal_KBI_Einheit_Datum 149
    #define ComSignal_KBI_Einheit_Druck 150
    #define ComSignal_KBI_Einheit_Streckenanz 151
    #define ComSignal_KBI_MFA_v_Einheit_02 152
    #define ComSignal_KBI_Einheit_Temp 153
    #define ComSignal_KBI_Einheit_Uhrzeit 154
    #define ComSignal_KBI_Einheit_Verbrauch 155
    #define ComSignal_KBI_Einheit_Volumen 156
    #define ComSignal_KBI_Einheit_Sprache 157
    #define ComSignal_SMLS_01_alt 158
    #define ComSignal_HUD_01_alt 159
    #define ComSignal_BCM1_01_alt_Gateway_11 160
    #define ComSignal_BCM1_02_alt_Gateway_11 161
    #define ComSignal_BCM2_02_alt 162
    #define ComSignal_HYB_Anf_E_Mode_alt 163
    #define ComSignal_BCM1_04_alt 164
    #define ComSignal_GW_11_va_17 165
    #define ComSignal_GW_11_va_20 166
    #define ComSignal_GW_11_va_21 167
    #define ComSignal_GW_11_va_22 168
    #define ComSignal_GW_11_va_23 169
    #define ComSignal_GW_11_va_24 170
    #define ComSignal_GW_11_va_25 171
    #define ComSignal_GW_11_va_26 172
    #define ComSignal_GW_11_va_27 173
    #define ComSignal_BH_Blinker_li 174
    #define ComSignal_BH_Blinker_re 175
    #define ComSignal_BM_Autobahn 176
    #define ComSignal_BH_Fernlicht 177
    #define ComSignal_BH_Lichthupe 178
    #define ComSignal_BCM1_MH_Schalter 179
    #define ComSignal_HYB_Anf_E_Mode 180
    #define ComSignal_HUD_NV_in_Anzeige 181
    #define ComSignal_BCM1_Touristen_Licht_Anf 182
    #define ComSignal_LV_Abblendlicht_li_def 183
    #define ComSignal_LV_Abblendlicht_re_def 184
    #define ComSignal_LV_Abblendlicht_Anzeige 185
    #define ComSignal_LV_AFL_aktiv_Anzeige 186
    #define ComSignal_BCM1_Licht_Dunkelheit_aktiv 187
    #define ComSignal_LV_Nebelschlusslicht_Anzeige 188
    #define ComSignal_BCM1_Linksverkehr 189
    #define ComSignal_BCM2_P_verriegelt 190
    #define ComSignal_BCM1_LDS_Stellung 191
    #define ComSignal_BCM1_Allwetterlicht_Anf 192
    #define ComSignal_GE_Index_Fahrwid 193
    #define ComSignal_GE_Heizwunsch 194
    #define ComSignal_GE_OBD_Status 195
    #define ComSignal_GE_LFR_Adaption 196
    #define ComSignal_GE_OBD_AbsperrVent 197
    #define ComSignal_GE_Grenzkriechmoment 198
    #define ComSignal_GE_Charisma_FahrPr 199
    #define ComSignal_GE_Charisma_Status 200
    #define ComSignal_GE_Charisma_Umschaltung 201
    #define ComSignal_GE_Verlustmoment 202
    #define ComSignal_GE_amax_moeglich 203
    #define ComSignal_GE_Sumpftemperatur 204
    #define ComSignal_Airbag_01_CHK 205
    #define ComSignal_Airbag_01_BZ 206
    #define ComSignal_AB_RGS_Anst 207
    #define ComSignal_AB_Front_Crash 208
    #define ComSignal_AB_Heck_Crash 209
    #define ComSignal_AB_SF_Crash 210
    #define ComSignal_AB_SB_Crash 211
    #define ComSignal_AB_Rollover_Crash 212
    #define ComSignal_AB_Crash_Int 213
    #define ComSignal_AB_Lampe 214
    #define ComSignal_AB_Deaktiviert 215
    #define ComSignal_AB_VB_deaktiviert 216
    #define ComSignal_AB_Systemfehler 217
    #define ComSignal_AB_Diagnose 218
    #define ComSignal_AB_Stellgliedtest 219
    #define ComSignal_AB_Erh_Auf_VB 220
    #define ComSignal_AB_Gurtwarn_VF 221
    #define ComSignal_AB_Gurtwarn_VB 222
    #define ComSignal_AB_Anzeige_Fussg 223
    #define ComSignal_AB_Texte_AKS 224
    #define ComSignal_AB_PAO_Leuchte_Anf 225
    #define ComSignal_void_Byte_01 226
    #define ComSignal_void_Byte_02 227
    #define ComSignal_void_Byte_03 228
    #define ComSignal_AB_KD_Fehler 229
    #define ComSignal_Getriebe_02_CHK 230
    #define ComSignal_Getriebe_02_BZ 231
    #define ComSignal_GE_Synchro_Wunschdrehz 232
    #define ComSignal_GE_Synchro_Zeit 233
    #define ComSignal_GE_Mom_Begr_Gradient 234
    #define ComSignal_GE_Anheb_Solldrehz_Leerlauf 235
    #define ComSignal_GE_Vorsteuermoment 236
    #define ComSignal_GE_Drehzahlmesser_Daempfung 237
    #define ComSignal_GE_Schubabschalt_Unt 238
    #define ComSignal_GE_Freigabe_Synchro 239
    #define ComSignal_GE_HYB_DZ_Eingriff 240
    #define ComSignal_LS_01_CHK 241
    #define ComSignal_LS_01_BZ 242
    #define ComSignal_LS_Hauptschalter 243
    #define ComSignal_LS_Abbrechen 244
    #define ComSignal_LS_Typ_Hauptschalter 245
    #define ComSignal_LS_Limiter 246
    #define ComSignal_LS_Tip_Setzen 247
    #define ComSignal_LS_Tip_Hoch 248
    #define ComSignal_LS_Tip_Runter 249
    #define ComSignal_LS_Tip_Wiederaufnahme 250
    #define ComSignal_LS_Verstellung_Zeitluecke 251
    #define ComSignal_MFL_Tip_Down 252
    #define ComSignal_MFL_Tip_Up 253
    #define ComSignal_LS_Tiptronic_Fehler 254
    #define ComSignal_LS_Fehler 255
    #define ComSignal_LS_Codierung 256
    #define ComSignal_LS_Tip_Stufe_2 257
    #define ComSignal_LS_GRA_ACC_2stufig 258
    #define ComSignal_MFL_M_Taste 259
    #define ComSignal_Getriebe_01_CHK 260
    #define ComSignal_Getriebe_01_BZ 261
    #define ComSignal_GE_Schaltvorgang 262
    #define ComSignal_GE_Status_Kupplung 263
    #define ComSignal_GE_Verbot_Ausblendung 264
    #define ComSignal_GE_MMom_Soll 265
    #define ComSignal_GE_MMom_Status 266
    #define ComSignal_GE_Freig_Mmom_Soll 267
    #define ComSignal_GE_Status_Schaltablauf 268
    #define ComSignal_GE_MMom_Vorhalt 269
    #define ComSignal_GE_Freig_MMom_Vorhalt 270
    #define ComSignal_GE_KD_Fehler 271
    #define ComSignal_ACC_01_CHK 272
    #define ComSignal_ACC_01_BZ 273
    #define ComSignal_ACC_zul_Regelabw_unten 274
    #define ComSignal_ACC_Sollbeschleunigung 275
    #define ComSignal_ACC_zul_Regelabw_oben 276
    #define ComSignal_ACC_neg_Sollbeschl_Grad 277
    #define ComSignal_ACC_pos_Sollbeschl_Grad 278
    #define ComSignal_ACC_KD_Fehler 279
    #define ComSignal_ACC_Anhalten 280
    #define ComSignal_ACC_Dynamik 281
    #define ComSignal_ACC_Status_ACC 282
    #define ComSignal_ACC_Minimale_Bremsung 283
    #define ComSignal_KL_Drehz_Anh 284
    #define ComSignal_KL_Vorwarn_Komp_ein 285
    #define ComSignal_KL_Handshake_BEM 286
    #define ComSignal_KL_Komp_Moment_alt 287
    #define ComSignal_KL_Vorwarn_HHS_ein 288
    #define ComSignal_KL_Vorwarn_HFS_ein 289
    #define ComSignal_KL_Vorwarn_Zuheizer_ein 290
    #define ComSignal_KL_KD_Fehler 291
    #define ComSignal_KL_Comp_rev_rq 292
    #define ComSignal_KL_Last_Kompr 293
    #define ComSignal_KL_Leistung_Hzg_Soll 294
    #define ComSignal_KL_Anf_KL 295
    #define ComSignal_KL_4_Zonen 296
    #define ComSignal_KL_AC_Schalter 297
    #define ComSignal_KL_Zustand 298
    #define ComSignal_KL_Thermomanagement 299
    #define ComSignal_KL_Comp_enable 300
    #define ComSignal_KL_StartStopp_Info 301
    #define ComSignal_KL_el_Zuheizer_Stufe 302
    #define ComSignal_KL_Diag_Absperrvent 303
    #define ComSignal_Licht_hinten_01_BZ 304
    #define ComSignal_BCM2_Bremsl_durch_ECD 305
    #define ComSignal_LH_Aussenlicht_def 306
    #define ComSignal_LH_Standlicht_H_aktiv 307
    #define ComSignal_LH_Parklicht_HL_aktiv 308
    #define ComSignal_LH_Parklicht_HR_aktiv 309
    #define ComSignal_LH_Bremslicht_H_aktiv 310
    #define ComSignal_LH_Nebelschluss_aktiv 311
    #define ComSignal_LH_Rueckfahrlicht_aktiv 312
    #define ComSignal_LH_Blinker_HL_akt 313
    #define ComSignal_LH_Blinker_HR_akt 314
    #define ComSignal_LH_Blinker_li_def 315
    #define ComSignal_LH_Bremsl_li_def 316
    #define ComSignal_LH_Schlusslicht_li_def 317
    #define ComSignal_LH_Rueckf_li_def 318
    #define ComSignal_LH_Nebel_li_def 319
    #define ComSignal_LH_Schluss_Brems_li_def 320
    #define ComSignal_LH_Schluss_Nebel_li_def 321
    #define ComSignal_LH_SL_BRL_BLK_li_def 322
    #define ComSignal_LH_Brems_Blk_li_def 323
    #define ComSignal_LH_Blinker_re_def 324
    #define ComSignal_LH_Bremsl_re_def 325
    #define ComSignal_LH_Schlusslicht_re_def 326
    #define ComSignal_LH_Rueckf_re_def 327
    #define ComSignal_LH_Nebel_re_def 328
    #define ComSignal_LH_Schluss_Brems_re_def 329
    #define ComSignal_LH_Schluss_Nebel_re_def 330
    #define ComSignal_LH_SL_BRL_BLK_re_def 331
    #define ComSignal_LH_Brems_Blk_re_def 332
    #define ComSignal_LH_Kennzl_def 333
    #define ComSignal_LH_3_Bremsl_def 334
    #define ComSignal_LH_Nebel_mi_def 335
    #define ComSignal_LH_Rueckf_mi_def 336
    #define ComSignal_LH_Bremsl_li_ges_def 337
    #define ComSignal_LH_Bremsl_re_ges_def 338
    #define ComSignal_KY_Funkschl_Nr 339
    #define ComSignal_KY_ID_Geb_autorisiert 340
    #define ComSignal_KY_ID_Geb_steckt 341
    #define ComSignal_KY_FFB_Frequenz 342
    #define ComSignal_KY_HF_Aktiv 343
    #define ComSignal_KY_LF_Aktiv 344
    #define ComSignal_KY_ELV_verr 345
    #define ComSignal_KY_ELV_entr 346
    #define ComSignal_KY_ELV_enable_Anforderung 347
    #define ComSignal_KY_Valet_Parking 348
    #define ComSignal_KY_Keyless_Verbau 349
    #define ComSignal_KY_FBS_Fahrer_Hinweise 350
    #define ComSignal_FBS_Warn_Lenkung_def 351
    #define ComSignal_FBS_Warn_LenkVerriegelung_def 352
    #define ComSignal_FBS_Warn_Schluessel_Batt 353
    #define ComSignal_FBS_Prio_Warn_04 354
    #define ComSignal_FBS_Prio_Warn_05 355
    #define ComSignal_KY_KYL_Fahrer_Hinweise 356
    #define ComSignal_KYL_Warn_kein_Schluessel 357
    #define ComSignal_KYL_Warn_Kessy_defekt 358
    #define ComSignal_KY_KYL_Prio_Warn_03 359
    #define ComSignal_KY_KYL_Prio_Warn_04 360
    #define ComSignal_KY_KYL_Prio_Warn_05 361
    #define ComSignal_KY_Schluessel_Soll 362
    #define ComSignal_KY_Schluessel_Ist 363
    #define ComSignal_KY_WFS_Safe 364
    #define ComSignal_KY_WFS_LZ 365
    #define ComSignal_KY_StartStopp_Info 366
    #define ComSignal_FBS_KD_Fehler 367
    #define ComSignal_BEM_01_CHK 368
    #define ComSignal_BEM_01_BZ 369
    #define ComSignal_BEM_P_Generator 370
    #define ComSignal_BEM_n_LLA 371
    #define ComSignal_BEM_01_Abschaltstufen 372
    #define ComSignal_BEM_Anf_KL 373
    #define ComSignal_BEM_StartStopp_Info 374
    #define ComSignal_KBI_ABS_Lampe 375
    #define ComSignal_KBI_ESP_Lampe 376
    #define ComSignal_KBI_BKL_Lampe 377
    #define ComSignal_KBI_Airbag_Lampe 378
    #define ComSignal_KBI_SILA_gueltig 379
    #define ComSignal_KBI_Lenkung_Lampe 380
    #define ComSignal_KBI_Vorglueh_System_Lampe 381
    #define ComSignal_KBI_NV_in_Anzeige 382
    #define ComSignal_KBI_Tankwarnung 383
    #define ComSignal_KBI_MFA_v_Einheit_01 384
    #define ComSignal_KBI_im_Stellgliedtest 385
    #define ComSignal_KBI_Anzeigefehler_LDW 386
    #define ComSignal_KBI_Variante_USA 387
    #define ComSignal_KBI_Oeldruckwarnung 388
    #define ComSignal_KBI_Handbremse 389
    #define ComSignal_KBI_V_Digital 390
    #define ComSignal_KBI_PLA_in_Anzeige 391
    #define ComSignal_KBI_Anzeigefehler_NV 392
    #define ComSignal_KBI_angez_Geschw 393
    #define ComSignal_KBI_Einheit_Tacho 394
    #define ComSignal_KBI_Konsistenz_ACC 395
    #define ComSignal_KBI_Fehler_Anzeige_ACC 396
    #define ComSignal_KBI_Anzeigefehler_SWA 397
    #define ComSignal_KBI_KD_Fehler 398
    #define ComSignal_KBI_Kilometerstand 399
    #define ComSignal_KBI_Standzeit 400
    #define ComSignal_KBI_Reset_Standzeit 401
    #define ComSignal_KBI_Inhalt_Tank 402
    #define ComSignal_KBI_FStatus_Tank 403
    #define ComSignal_KBI_QBit_Aussen_Temp_gef 404
    #define ComSignal_KBI_Aussen_Temp_gef 405
    #define ComSignal_DGN_Verlernzaehler 406
    #define ComSignal_KBI_Kilometerstand_Diagnose_01 407
    #define ComSignal_UH_Jahr 408
    #define ComSignal_UH_Monat 409
    #define ComSignal_UH_Tag 410
    #define ComSignal_UH_Stunde 411
    #define ComSignal_UH_Minute 412
    #define ComSignal_UH_Sekunde 413
    #define ComSignal_Kombi_02_alt 414
    #define ComSignal_Uhrzeit_01_alt 415
    #define ComSignal_Getriebe_03_CHK 416
    #define ComSignal_Getriebe_03_BZ 417
    #define ComSignal_GE_Freig_Langfr_Schutzmom 418
    #define ComSignal_GE_Uefkt 419
    #define ComSignal_GE_Zielgang 420
    #define ComSignal_GE_StartStopp_Info 421
    #define ComSignal_GE_Langfr_Schutzmom 422
    #define ComSignal_GE_reserv_Waehlhebel 423
    #define ComSignal_GE_Waehlhebel 424
    #define ComSignal_GE_Eingangsdrehz 425
    #define ComSignal_GE_Notlauf 426
    #define ComSignal_GE_Codierung_MSG 427
    #define ComSignal_ESP_02_CHK 428
    #define ComSignal_ESP_02_BZ 429
    #define ComSignal_ESP_QBit_Gierrate 430
    #define ComSignal_ESP_QBit_Laengsbeschl 431
    #define ComSignal_ESP_QBit_Querb 432
    #define ComSignal_ESP_Stillstandsflag 433
    #define ComSignal_ESP_Querbeschleunigung 434
    #define ComSignal_ESP_Laengsbeschl 435
    #define ComSignal_ESP_Verteil_Wankmom 436
    #define ComSignal_ESP_QBit_Anf_Vert_Wank 437
    #define ComSignal_ESP_Gierrate 438
    #define ComSignal_ESP_VZ_Gierrate 439
    #define ComSignal_ESP_Notbremsanzeige 440
    #define ComSignal_void_Byte_11 441
    #define ComSignal_AAG_BZ 442
    #define ComSignal_AAG_Bremsl_durch_ECD 443
    #define ComSignal_AAG_Anhaenger_abgesteckt 444
    #define ComSignal_AAG_NSL_aktiv 445
    #define ComSignal_AAG_Anhaenger_erkannt 446
    #define ComSignal_AAG_Blinker_H_aktiv 447
    #define ComSignal_AAG_Blinker_HL_def 448
    #define ComSignal_AAG_Blinker_HR_def 449
    #define ComSignal_AAG_Bremslicht_H_def 450
    #define ComSignal_AAG_Schlusslicht_HL_def 451
    #define ComSignal_AAG_Schlusslicht_HR_def 452
    #define ComSignal_AAG_KD_Fehler 453
    #define ComSignal_AAG_AVS_Fehler 454
    #define ComSignal_AAG_AVS_Stati 455
    #define ComSignal_ESP_03_CHK 456
    #define ComSignal_ESP_03_BZ 457
    #define ComSignal_ESP_VL_FR 458
    #define ComSignal_ESP_VR_FR 459
    #define ComSignal_ESP_HL_FR 460
    #define ComSignal_ESP_HR_FR 461
    #define ComSignal_ESP_VL_Radgeschw 462
    #define ComSignal_ESP_VR_Radgeschw 463
    #define ComSignal_ESP_HL_Radgeschw 464
    #define ComSignal_ESP_HR_Radgeschw 465
    #define ComSignal_OBD_TG_F_Status_1 466
    #define ComSignal_OBD_TG_F_Status_2 467
    #define ComSignal_OBD_TG_F_Status_3 468
    #define ComSignal_OBD_TG_F_Status_4 469
    #define ComSignal_OBD_TG_Sens_Rohwert_1 470
    #define ComSignal_OBD_TG_Sens_Rohwert_2 471
    #define ComSignal_OBD_TG_Sens_Rohwert_3 472
    #define ComSignal_OBD_TG_Sens_Rohwert_4 473
    #define ComSignal_ESP_01_CHK 474
    #define ComSignal_ESP_01_BZ 475
    #define ComSignal_ASR_Moment_langsam 476
    #define ComSignal_ASR_MSR_Moment_schnell 477
    #define ComSignal_ESP_v_Signal 478
    #define ComSignal_ASR_Tastung_passiv 479
    #define ComSignal_ESP_Tastung_passiv 480
    #define ComSignal_ESP_Systemstatus 481
    #define ComSignal_ASR_Schalteingriff 482
    #define ComSignal_OBD_Schlechtweg 483
    #define ComSignal_OBD_QBit_Schlechtweg 484
    #define ComSignal_ESP_QBit_v_Signal 485
    #define ComSignal_ABS_Bremsung 486
    #define ComSignal_ASR_Anf 487
    #define ComSignal_MSR_Anf 488
    #define ComSignal_EBV_Eingriff 489
    #define ComSignal_EDS_Eingriff 490
    #define ComSignal_ESP_Eingriff 491
    #define ComSignal_ESP_ASP 492
    #define ComSignal_ESP_KD_Fehler 493
    #define ComSignal_CHA_01_CHK 494
    #define ComSignal_CHA_01_BZ 495
    #define ComSignal_CHA_Systemstatus 496
    #define ComSignal_CHA_Ziel_FahrPr_MO 497
    #define ComSignal_CHA_Ziel_FahrPr_GE 498
    #define ComSignal_CHA_Ziel_FahrPr_ST 499
    #define ComSignal_CHA_Ziel_FahrPr_SCU 500
    #define ComSignal_CHA_Ziel_FahrPr_DR 501
    #define ComSignal_CHA_Ziel_FahrPr_QS 502
    #define ComSignal_CHA_Ziel_FahrPr_AFS 503
    #define ComSignal_CHA_Ziel_FahrPr_RGS 504
    #define ComSignal_CHA_Ziel_FahrPr_EPS 505
    #define ComSignal_CHA_Ziel_FahrPr_ACC 506





/* Group Signal Ids */


/* Tx GroupSignal ID*/
#ifdef COM_TX_SIGNALGROUP

#endif
#ifdef COM_RX_SIGNALGROUP
/* Rx GroupSignal ID*/

#endif



/* START: Signal Group Ids */

/* Tx SignalGroup ID*/

/* Rx SignalGroup ID*/






/* END: Signal Group Ids   */

/* START: IPDU Ids */
/* Tx IPdus */
        #define ComConf_ComIPdu_Motor_08_TX 0
        #define ComConf_ComIPdu_Motor_04_TX 1
        #define ComConf_ComIPdu_Motor_05_TX 2
        #define ComConf_ComIPdu_Motor_01_TX 3
        #define ComConf_ComIPdu_Motor_07_TX 4
        #define ComConf_ComIPdu_Motor_03_TX 5
        #define ComConf_ComIPdu_TSK_03_TX 6
        #define ComConf_ComIPdu_TSK_04_TX 7
        #define ComConf_ComIPdu_Motor_02_TX 8
        #define ComConf_ComIPdu_OBD_01_TX 9
        #define ComConf_ComIPdu_TSK_02_TX 10
        #define ComConf_ComIPdu_TSK_01_TX 11
        #define ComConf_ComIPdu_Motor_Code_01_TX 12
        #define ComConf_ComIPdu_WIV_01_TX 13
        #define ComConf_ComIPdu_NMH_Motor 14
        #define ComConf_ComIPdu_Motor_09_Multiplexed_IPDU_TX 15
        #define ComConf_ComIPdu_Motor_06_Multiplexed_IPDU_TX 16
        #define ComConf_ComIPdu_WBA_01_Multiplexed_IPDU_TX 17
    /* Rx IPdus */
        #define ComConf_ComIPdu_NMH_Rx_frames 0
        #define ComConf_ComIPdu_ESP_05_RX 1
        #define ComConf_ComIPdu_LWI_01_RX 2
        #define ComConf_ComIPdu_EPB_01_RX 3
        #define ComConf_ComIPdu_SCU_01_RX 4
        #define ComConf_ComIPdu_STH_01_RX 5
        #define ComConf_ComIPdu_Airbag_02_RX 6
        #define ComConf_ComIPdu_Klemmen_Status_01_RX 7
        #define ComConf_ComIPdu_Gateway_05_RX 8
        #define ComConf_ComIPdu_Einheiten_01_RX 9
        #define ComConf_ComIPdu_Gateway_11_RX 10
        #define ComConf_ComIPdu_Getriebe_04_RX 11
        #define ComConf_ComIPdu_Airbag_01_RX 12
        #define ComConf_ComIPdu_Getriebe_02_RX 13
        #define ComConf_ComIPdu_LS_01_RX 14
        #define ComConf_ComIPdu_Getriebe_01_RX 15
        #define ComConf_ComIPdu_ACC_01_RX 16
        #define ComConf_ComIPdu_Klima_01_RX 17
        #define ComConf_ComIPdu_Licht_hinten_01_RX 18
        #define ComConf_ComIPdu_Kessy_02_RX 19
        #define ComConf_ComIPdu_BEM_01_RX 20
        #define ComConf_ComIPdu_Kombi_01_RX 21
        #define ComConf_ComIPdu_Kombi_02_RX 22
        #define ComConf_ComIPdu_Diagnose_01_RX 23
        #define ComConf_ComIPdu_Getriebe_03_RX 24
        #define ComConf_ComIPdu_ESP_02_RX 25
        #define ComConf_ComIPdu_Anhaenger_01_RX 26
        #define ComConf_ComIPdu_ESP_03_RX 27
        #define ComConf_ComIPdu_OBD_Tankgeber_01_RX 28
        #define ComConf_ComIPdu_ESP_01_RX 29
        #define ComConf_ComIPdu_Charisma_01_RX 30
/* END: IPDU Ids   */

/* START: IPDU Group Ids   */
/* IPduGroup ID*/
    #define ComIPduGroup_ENTERTAINMENTBETRIEB_ON_CAN_FA_TX 0
    #define ComIPduGroup_ENTERTAINMENTBETRIEB_ON_CAN_FA_RX 1
    #define ComIPduGroup_LADEN_ON_CAN_FA_TX 2
    #define ComIPduGroup_LADEN_ON_CAN_FA_RX 3
    #define ComIPduGroup_KOM_FAHRBEREITSCHAFT_BEENDEN_ON_CAN_FA_TX 4
    #define ComIPduGroup_KOM_FAHRBEREITSCHAFT_BEENDEN_ON_CAN_FA_RX 5
    #define ComIPduGroup_KOM_WOHNEN_ON_CAN_FA_TX 6
    #define ComIPduGroup_KOM_WOHNEN_ON_CAN_FA_RX 7
    #define ComIPduGroup_KOM_STANDFUNKTIONEN_KUNDE_NICHT_IM_FZG_ON_CAN_FA_TX 8
    #define ComIPduGroup_KOM_STANDFUNKTIONEN_KUNDE_NICHT_IM_FZG_ON_CAN_FA_RX 9
    #define ComIPduGroup_ASSISTENZ_PARKEN_HIGH_ON_CAN_FA_TX 10
    #define ComIPduGroup_ASSISTENZ_PARKEN_HIGH_ON_CAN_FA_RX 11
    #define ComIPduGroup_KOM_PARKEN_BN_IO_ON_CAN_FA_TX 12
    #define ComIPduGroup_KOM_PARKEN_BN_IO_ON_CAN_FA_RX 13
    #define ComIPduGroup_KOM_PRUEFEN_ANALYSE_DIAGNOSE_ON_CAN_FA_TX 14
    #define ComIPduGroup_KOM_PRUEFEN_ANALYSE_DIAGNOSE_ON_CAN_FA_RX 15
    #define ComIPduGroup_KOM_FAHRBEREITSCHAFT_HERSTELLEN_ON_CAN_FA_TX 16
    #define ComIPduGroup_KOM_FAHRBEREITSCHAFT_HERSTELLEN_ON_CAN_FA_RX 17
    #define ComIPduGroup_KOM_PARKEN_BN_NIO_ON_CAN_FA_TX 18
    #define ComIPduGroup_KOM_PARKEN_BN_NIO_ON_CAN_FA_RX 19
    #define ComIPduGroup_KOM_FAHREN_ON_CAN_FA_TX 20
    #define ComIPduGroup_KOM_FAHREN_ON_CAN_FA_RX 21
    #define ComIPduGroup_Default_CanChannel_RX 22
    #define ComIPduGroup_Default_CanChannel_TX 23


typedef struct
{
    uint32 Com_Num_Signals;
    uint32 Com_Num_SignalGrp;
    uint32 Com_Num_GrpSignals;
    uint32 Com_Num_Tx_Ipdu;
    uint32 Com_Num_Rx_Ipdu;
    uint32 Com_Num_FirstLevel_Ipdu_Grp;
    uint32 Com_Num_Total_Ipdu_Grp;
}Com_ConfigType;



/* START: I-PDU Buffers */
/* ComIPdu*/
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_08_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_04_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_05_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_01_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_07_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_03_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_TSK_03_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_TSK_04_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_02_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_OBD_01_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_TSK_02_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_TSK_01_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_Code_01_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_WIV_01_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_NMH_Motor[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_09_Multiplexed_IPDU_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_Motor_06_Multiplexed_IPDU_TX[8];
    

    
        extern VAR(uint8,COM_VAR) Com_IpduBuf_WBA_01_Multiplexed_IPDU_TX[4];
    

#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
     

#ifdef COM_TXDOUBLEBUFFER
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_08_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_04_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_05_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_01_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_07_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_03_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_TSK_03_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_TSK_04_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_02_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_OBD_01_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_TSK_02_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_TSK_01_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_Code_01_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_WIV_01_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_NMH_Motor[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_09_Multiplexed_IPDU_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Motor_06_Multiplexed_IPDU_TX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_WBA_01_Multiplexed_IPDU_TX[4] ;
    

#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
#endif

/* LocalBuffer for Rx Ipdus */
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_NMH_Rx_frames[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_ESP_05_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_LWI_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_EPB_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_SCU_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_STH_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Airbag_02_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Klemmen_Status_01_RX[4] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Gateway_05_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Einheiten_01_RX[3] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Gateway_11_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Getriebe_04_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Airbag_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Getriebe_02_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_LS_01_RX[4] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Getriebe_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_ACC_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Klima_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Licht_hinten_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Kessy_02_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_BEM_01_RX[4] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Kombi_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Kombi_02_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Diagnose_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Getriebe_03_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_ESP_02_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Anhaenger_01_RX[3] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_ESP_03_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_OBD_Tankgeber_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_ESP_01_RX[8] ;
    

    
        extern VAR(uint8,COM_VAR) Com_LocalBuf_Charisma_01_RX[8] ;
    

#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
/* END: I-PDU Buffers */
/* Filter type */
#if defined (COM_F_MASKEDNEWEQUALSX) || defined(COM_F_MASKEDNEWDIFFERSX)
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern  CONST(Com_MaskXType ,COM_CONST) Com_MaskX[1];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"

#endif

#ifdef COM_F_MASKEDNEWDIFFERSOLD

#define COM_START_SEC_CONST_32
#include "Com_MemMap.h"
extern CONST(uint32 ,COM_CONST)  Com_Mask[1];
#define COM_STOP_SEC_CONST_32
#include "Com_MemMap.h"
#define COM_START_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
extern VAR(uint32,COM_VAR)  Com_F_OldVal[1];
#define COM_STOP_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"

#endif

#if defined(COM_SigTriggeredOnChange) || defined(COM_SigGrpTriggeredOnChange)
#define COM_START_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
extern VAR(uint32,COM_VAR) Com_OldValTrigOnChng[1];
#define COM_STOP_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"


#endif

#if defined(COM_F_NEWISWITHIN_POS) || defined(COM_F_NEWISOUTSIDE_POS)
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_POSMinMaxType ,COM_CONST) Com_POSMinMax[1];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"

#endif

#if defined(COM_F_NEWISWITHIN_NEG) || defined(COM_F_NEWISOUTSIDE_NEG)
#define COM_START_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"
extern CONST(Com_NEGMinMaxType ,COM_CONST) Com_NEGMinMax[1];
#define COM_STOP_SEC_CONST_UNSPECIFIED
#include "Com_MemMap.h"

#endif

#ifdef COM_F_ONEEVERYN
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(Com_OneEveryNType,COM_VAR) Com_OneEveryN[1];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"

#endif

#define Com_getfloat64InitValue(val) 0


/*Start: Signal Buffer -----> uint8/sint8/boolean/uint8[n]*/
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"

extern VAR(uint8,COM_VAR) Com_SigType_u8[472];

#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
/*End: Signal Buffer -----> uint8/sint8/boolean/uint8[n]*/

/*Start: Signal Buffer -----> uint16/sint16*/
#define COM_START_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"

extern VAR(uint16,COM_VAR) Com_SigType_u16[33];

#define COM_STOP_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
/*End: Signal Buffer -----> uint16/sint16*/

/*Start: Signal Buffer -----> uint32/sint32*/
#define COM_START_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"

extern VAR(uint32,COM_VAR) Com_SigType_u32[2];

#define COM_STOP_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
/*End: Signal Buffer -----> uint32/sint32*/

#ifdef COM_RXSIG_FLOAT64SUPP
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(float64,COM_VAR) Com_SigType_f64[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
#endif /* #ifdef COM_RXSIG_FLOAT64SUPP */


#ifdef COM_RX_SIGNALGROUP


/*Start: Rx Group Signal Buffer -----> uint8/sint8/boolean/uint8[n]*/
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
extern VAR(uint8,COM_VAR) Com_RxGrpSigType_u8[];
#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
/*End: Rx Group Signal Buffer -----> uint8/sint8/boolean/uint8[n]*/

/*Start: Rx Group Signal Buffer -----> uint16/sint16*/
#define COM_START_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
extern VAR(uint16,COM_VAR) Com_RxGrpSigType_u16[];
#define COM_STOP_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
/*End:Rx Group Signal Buffer -----> uint16/sint16*/

/*Start: Rx Group Signal Buffer -----> uint32/sint32*/
#define COM_START_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
extern VAR(uint32,COM_VAR) Com_RxGrpSigType_u32[];
#define COM_STOP_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
/*End: Rx Group Signal Buffer -----> uint32/sint32*/

#ifdef COM_RXGRPSIG_FLOAT64SUPP
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(float64,COM_VAR) Com_RxGrpSigType_f64[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
#endif /* #ifdef COM_RXGRPSIG_FLOAT64SUPP */


/*Start:Rx Group Signal second Buffer -----> uint8/sint8/boolean/uint8[n]*/
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
extern VAR(uint8,COM_VAR) Com_SecondRxGrpSigType_u8[];
#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
/*End: Rx Group Signal second Signal Buffer -----> uint8/sint8/boolean/uint8[n]*/

/*Start: Rx Group Signal second Signal Buffer -----> uint16/sint16*/
#define COM_START_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
extern VAR(uint16,COM_VAR) Com_SecondRxGrpSigType_u16[];
#define COM_STOP_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
/*End: Rx Group Signal second Signal Buffer -----> uint16/sint16*/

/*Start: Rx Group Signal second Signal Buffer -----> uint32/sint32*/
#define COM_START_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
extern VAR(uint32,COM_VAR) Com_SecondRxGrpSigType_u32[];
#define COM_STOP_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
/*End: Rx Group Signal second Signal Buffer -----> uint32/sint32*/

#ifdef COM_RXGRPSIG_FLOAT64SUPP
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(float64,COM_VAR) Com_SecondRxGrpSigType_f64[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
#endif /* #ifdef COM_RXGRPSIG_FLOAT64SUPP */
#endif /* #ifdef COM_RX_SIGNALGROUP*/

#ifdef COM_TX_SIGNALGROUP

/*Start: Tx group Signal Buffer -----> uint8/sint8/boolean/uint8[n]*/
#define COM_START_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
extern VAR(uint8,COM_VAR) Com_TxGrpSigType_u8[];
#define COM_STOP_SEC_VAR_CLEARED_8
#include "Com_MemMap.h"
/*End: Tx group Signal Buffer -----> uint8/sint8/boolean/uint8[n]*/

/*Start: Tx group Signal Buffer -----> uint16/sint16*/
#define COM_START_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
extern VAR(uint16,COM_VAR) Com_TxGrpSigType_u16[];
#define COM_STOP_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
/*End: Tx group  Signal Buffer -----> uint16/sint16*/

/*Start: Tx group Signal Buffer -----> uint32/sint32*/
#define COM_START_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
extern VAR(uint32,COM_VAR) Com_TxGrpSigType_u32[];
#define COM_STOP_SEC_VAR_CLEARED_32
#include "Com_MemMap.h"
/*End: Tx group Signal Buffer -----> uint32/sint32*/

#ifdef COM_TXGRPSIG_FLOAT64SUPP
/*Start: Tx group Signal Buffer -----> float64 */
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
extern VAR(float64,COM_VAR) Com_TxGrpSigType_f64[];
#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Com_MemMap.h"
/*End: Tx group Signal Buffer -----> float64 */
#endif /* #ifdef COM_TXGRPSIG_FLOAT64SUPP */
#endif /* #ifdef COM_TX_SIGNALGROUP */
#endif   /* COM_CFG_H */
