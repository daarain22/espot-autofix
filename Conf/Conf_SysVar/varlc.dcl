// <RBHead>
// *************************************************************************
// *                                                                       *
// *                      ROBERT BOSCH GMBH                                *
// *                          STUTTGART                                    *
// *                                                                       *
// *          Alle Rechte vorbehalten - All rights reserved                *
// *                                                                       *
// *************************************************************************  
//
// *************************************************************************
// *    Administrative Information (automatically filled in by [N]estor)   *
// *************************************************************************
// *
// * $Filename__:VARLC.DCL$
// *
// * $Author____:SWP2SI$
// *
// * $Function__:$Repository:$
// * $User______:RAK3COB$
// * $Date______:01.04.2009$
// * $Class_____:DSCR$
// * $Name______:VARLC$
// * $Variant___:4.310$
// * $Revision__:0$
// * $Type______:DCL$
// * $State_____:BUGGY$
// * $generated_:$
// *************************************************************************
// *
// * $FDEF______:$
// *
// *************************************************************************
// * Points to be taken into consideration when/if the C-module is modified:
// *
// * $LinkTo____:$
// *
// *************************************************************************
// * List Of Changes
// *
// * $History___:
// * 
// * 4.310; 0     01.04.2009 RAK3COB
// *   Variantenkodierung Motorsteuergerät
// *   CRQ:283304
// * 
// * 4.300; 3     16.02.2009 RAK3COB
// *   Anpassung der VARLC aufgrund der Einführung Message-Konzept im C7
// * 
// * 4.300; 2     13.02.2009 RAK3COB
// *   Anpassung der VARLC aufgrund der Einführung Message-Konzept im C7
// * 
// * 4.300; 1     12.02.2009 RAK3COB
// *   Anpassung der VARLC aufgrund der Einführung Message-Konzept im C7
// * 
// * 4.300; 0     11.02.2009 RAK3COB
// *   F:Anpassung der VARLC aufgrund der Einführung Message-Konzept im C7
// *   CRQ:276626
// * 
// * 4.290; 1     05.02.2009 PBU2SI
// *   Changed vkSts to vkSTS
// * 
// * 4.290; 0     29.01.2009 PBU2SI
// *     LH Lange Codierung im MSG V1.11, KW48/08
// *     CRQ:270744
// * 
// * 4.280; 0     08.12.2008 RAK3COB
// *   F:Erweiterte Variantencodierung (%LRAEB)
// *   CRQ:271063
// * 
// * 4.270; 1     13.11.2008 KVL2SI
// *         F:LH Lange Codierung im MSG V1.09, KW30/08
// *         CRQ: 259370
// * 
// * 4.270; 0     29.10.2008 KVL2SI
// *       F:LH Lange Codierung im MSG V1.09, KW30/08
// *       CRQ: 259370
// * 
// * $
// *
// *************************************************************************
// </RBHead>;


oeffnePV(,,BisVarKod) 		// oeffne Projektversion teilweise
setzePVAlsMan()
loescheVaE(/)				// alle Varianteneinstellungen loeschen
loescheVKr(/)				// alle Variantenkriterien loeschen
loescheVKg(/)				// alle variantenkodierten Kenngroessen loeschen, 
							// wobei die Kenngroessen selbst erhalten bleiben, 
							// nur die Eigenschaft 'ist variantenkodiert' entfuellt
loescheVKd()				// jetzt gibt es keine Variantenkodierung mehr im Objektspeicher,
							// aber: fuer Variantenkodierung angelegte RAM-Zellen bleiben selbstverstaendlich erhalten

// jetzt wird die Variantenkodierung neu eingelesen

anfuegeVKd( Variantenkodierung )

// Definition of variant criterias (no blanks an special signs!)
anfuegeVKr(	Marke, "Audi, VW_Seat_Skoda", vkMarke )
anfuegeVKr(	Marke2, "VW_Skoda, Audi_Seat", vkMarke2 )
anfuegeVKr(	STS,     "noSTS, withSTS", vkSTS )
anfuegeVKr(	FzgTyp, "Lim_Avant_Coupe_Offroad, Cabrio", vkFzgTyp )
anfuegeVKr(	FzgTyp2, "Lim_Avant_Coupe, Cabrio, Offroad", vkFzgTyp2 )
anfuegeVKr(	FzgTyp3, "Lim_Avant_Coupe_Cabrio, Offroad", vkFzgTyp3 )
anfuegeVKr(	FzgTyp4, "Lim_Coupe_Cabrio_Offroad, Avant", vkFzgTyp4 )
anfuegeVKr(	FzgTyp5, "Lim_Coupe_Offroad, Avant, Cabrio", vkFzgTyp5 )
anfuegeVKr(	AbsMkt, "RdW_NAR_SAfr_Mex_Bra, GUS_China", vkAbsMkt )
anfuegeVKr(	AbsMkt2, "RdW_SAfr_Mexi_GUS_China, Brasilien, NordAmerika", vkAbsMkt2 )
anfuegeVKr(	Abgas, "EU2_EU3_EU4_EU4JAPAN_TLEV_LEV_ULEV_SULEV_EU5_EU6, EU2_BRASILIEN", vkAbgVar )
anfuegeVKr(	Abgas2, "EU2_EU2_BRASILIEN, EU3_EU4_EU4JAPAN_EU5_EU6, TLEV_LEV_ULEV_SULEV", vkAbgVar2 )
anfuegeVKr(	DaDrKr, "DD_nicht_kritisch, DD_kritisch", vkDaDrKr )
anfuegeVKr(	KraQual, "unspezifiziert_Niederoktan, Kraftstoffzusatz", vkKraQual )
anfuegeVKr(	GetrArt1, "HS, DK, STA_ASG, CVT", vkGeArt1 )
anfuegeVKr(	GetrArt2, "HS, STA_ASG_DK, CVT",  vkGeArt2 )
anfuegeVKr(	GetrArt3, "HS, STA_ASG_DK_CVT",   vkGeArt3 )
anfuegeVKr(	GetrArt4, "HS_STA_ASG_DK, CVT",   vkGeArt4 )
anfuegeVKr(	GetrArt5, "HS, STA_ASG, DK_CVT",   vkGeArt5 )
anfuegeVKr(	GetrArt6, "HS, STA, ASG_DK, CVT",   vkGeArt6 )
anfuegeVKr(	GetrArt7, "HS_STA_ASG, DK, CVT",   vkGeArt7 )
anfuegeVKr(	GetrArt8, "HS_ASG_DK_CVT, STA",   vkGeArt8 )
anfuegeVKr(	PedCh, "HS, STA_ASG_DK, CVT",  vkPedCh )
anfuegeVKr(	FrQtro, "Front, Quattro", vkFrQtro )
anfuegeVKr(	Klima, "ohneKlima, mitKlima", vkKlima )
anfuegeVKr(	ADR, "ohneADR, mitADR", vkADR )
anfuegeVKr(	ASRESP, "ohneASRESP, mitASRESP", vkAsrEsp )
anfuegeVKr(	ElZWP, "keineZWP, eineZWP, zweiZWP", vkElZWP )
anfuegeVKr(	QSP, "noQSP, withQSP", vkQsp )
anfuegeVKr(	VehPark, "noVehpark, withVehpark", vkVehPark )
// End of definition variant criterias

//------------------------------------------------------------------------------
//
// Definition of variant coded characteristics

// %ACCI_FrcRoad
anfuegeVKg( ACCI_facCwVal_C,               "GetrArt1, FrQtro, FzgTyp3")
anfuegeVKg( ACCI_frStrtFrc_CUR,            "GetrArt1, FrQtro, FzgTyp3")
anfuegeVKg( ACCI_mRelVeh_C,                "GetrArt1, FrQtro, FzgTyp3")
anfuegeVKg( ACCI_mVehRef_C,                "GetrArt1, FrQtro, FzgTyp3")
anfuegeVKg( ACCI_mVehTare_C,               "GetrArt1, FrQtro, FzgTyp3")

// %ACCI_GOV
anfuegeVKg( ACCI_aDesLimPos_CUR,           "GetrArt1")
anfuegeVKg( ACCI_IKiPos_MAP,               "GetrArt3")
anfuegeVKg( ACCI_PKpPos_MAP,               "GetrArt3")
anfuegeVKg( ACCI_tiAccFlt_MAP,             "GetrArt1")

// %ACComp_Demand
anfuegeVKg( ACComp_swtCalc_C,              "Klima")
anfuegeVKg( ACComp_swtLdCAN_C,             "Klima")

// %AccPed_DoCoordOut
anfuegeVKg( AccPed_facDesDyn_MAP,          "GetrArt2")

// %AccPed_DrvDemDes
anfuegeVKg( AccPed_trqEngRev_MAP,          "GetrArt4")            // ueberwachungsrelevant, zur Zeit aber nicht so umsetzbar

// %AccPed_DrvDemDes
anfuegeVKg( AccPed_stMapVSel_CUR,          "GetrArt2")
anfuegeVKg( AccPed_trqClthPrtLim_MAP,      "GetrArt3")

// %ACSwt_VD
anfuegeVKg( AirC_swtClimatronic_C,         "Klima")

// %ASDrf_Filter
anfuegeVKg( ASDrf_facTrqInrBs_C,           "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqOfsLimFlt_C,          "GetrArt2, FrQtro")

// %ASDrf_IARls
anfuegeVKg( ASDrf_trqDiffIARlsNeg_CUR,     "GetrArt6")
anfuegeVKg( ASDrf_trqDiffIARlsPos_CUR,     "GetrArt6")

// %ASDrf_Lead
anfuegeVKg( ASDrf_bTiLead_C,               "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefAGripPosAbv_GCUR,    "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefAGripPosBlw_GCUR,    "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripPosAbv_GMAP,    "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripPosBlw_GMAP,    "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_dtrqRmpNeg_GMAP,         "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facRmpPos_GCUR,          "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facRmpPos_GMAP,          "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtRmpNeg_C,         "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtRmpPos_C,         "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtStrtNeg_C,        "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtStrtRmpNeg_C,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtTrqOfsLeadNeg_C,  "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtTrqOfsLeadPos_C,  "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtTrqThresLeadPos_C,"GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facStrtRmpNeg_GMAP,      "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facTiNegLead_GCUR,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facTrqIniNeg_GCUR,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facTrqIniNeg_GMAP,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_KdFltSetGripPosAbv_GCUR, "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_tiFltSetGripPosAbv_GMAP, "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_tiFltSetGripPosBlw_GMAP, "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_tiFltSetPosFCO_GCUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_tiNegLead_GMAP,          "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLeadPrfm_C,           "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLosOfsLeadSlipOpn_GMAP,"GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLosOfsNegLead_GCUR,   "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLosOfsPosLead_GMAP,   "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqThresNegLead_C,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqThresPosLead_GMAP,    "GetrArt2, FrQtro")

// %ASDrf_MinMax
anfuegeVKg( ASDrf_trqLimAbv_C,             "GetrArt2")
anfuegeVKg( ASDrf_trqLimBlw_C,             "GetrArt2")

// %ASDrf_SelPar
anfuegeVKg( ASDrf_Cfg_CW,                  "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_Cfg2_CW,                 "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefAGripNeg_CUR,        "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefAGripPosAbv_CUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefAGripPosBlw_CUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripNeg_CUR,        "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripNeg_GMAP,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripPosAbv_GCUR,    "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripPosAbv_MAP,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripPosBlw_CUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_CoefBGripPosBlw_GCUR,    "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facCoefAPosAbv_GCUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facCoefBNeg_GCUR,        "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facCoefBPos_GMAP,        "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facCoefBPosAbv_GMAP,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facCoefBPosBlw_GMAP,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facDesDyn_DST,           "GetrArt2, FrQtro")	// Achtung Gruppenstuetzstelle!! Alle referenzierenden Gruppenkennlinien /-kennfelder muessen genauso variantenkodiert sein
anfuegeVKg( ASDrf_facSprtCoefBNeg_C,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtCoefBPos_C,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtTiNeg_C,          "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facSprtTiPos_C,          "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facTiGripPos_GMAP,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facTiNeg_GCUR,           "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facTiPosAbv_GMAP,        "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_facTiPosBlw_GMAP,        "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_KdFltSetGripNeg_CUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_KdFltSetGripPosAbv_Cur,  "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_nThresNCmp_GMAP,     	   "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_rTrq_DST,                "GetrArt2, FrQtro")	// Achtung Gruppenstuetzstelle!! Alle referenzierenden Gruppenkennlinien /-kennfelder muessen genauso variantenkodiert sein
anfuegeVKg( ASDrf_tiFltSetGripNeg_MAP,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_tiFltSetGripPos_GCUR,    "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_tiFltSetGripPosAbv_MAP,  "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_tiFltSetNegFCO_GCUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqClthBs_DST,           "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLosOfsNegSet_C,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLosOfsPosSet_C,       "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLosOfsPosSet_CUR,     "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqLosOfsSlipOpnPos_GCUR,"GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqThresDP1_C,           "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_trqThresDP2_C,           "GetrArt2, FrQtro")
anfuegeVKg( ASDrf_vDONeg_C,                "GetrArt2")
anfuegeVKg( ASDrf_vDOPos_C,                "GetrArt2")



// %BasSvrAppl_Actr
anfuegeVKg( BasSvrAppl_Actr_AvlVar_CA,     "GetrArt2, ElZWP")

// %BBKH
anfuegeVKg( KLFANFKH,                      "GetrArt3")
anfuegeVKg( KLFTMSKHLL,                    "GetrArt3")
anfuegeVKg( KLFTMSTKH,                     "GetrArt3")

// %BBSAFG
anfuegeVKg( CWNWEGTR,                      "GetrArt2")
anfuegeVKg( DNSAH,                         "GetrArt2")
anfuegeVKg( DNSAL,                         "GetrArt2")
anfuegeVKg( DNSALH,                        "GetrArt2")
anfuegeVKg( DNSLL,                         "GetrArt2")
anfuegeVKg( KFNWEGM,                       "GetrArt2")
anfuegeVKg( KFTVSAGNG,                     "GetrArt2")
anfuegeVKg( KLDNVSA,                       "GetrArt3")
anfuegeVKg( NGDNSA,                        "GetrArt3")
anfuegeVKg( NGDNSAL,                       "GetrArt3")
anfuegeVKg( NWEGTRM,                       "GetrArt2")
anfuegeVKg( NWEMIN,                        "GetrArt2, FzgTyp5")
anfuegeVKg( NWENG,                         "GetrArt3")
anfuegeVKg( NWENGFS,                       "GetrArt4")

// %BBZMS
anfuegeVKg( NZMSE,                         "GetrArt2")
anfuegeVKg( NZMSMN,                        "GetrArt2")
anfuegeVKg( NZMSMX,                        "GetrArt2")

// %BDEMEN
anfuegeVKg( KFMIMNHKSN,                     "GetrArt6")

// %BGKSE, %MDARE, %MDARNS
anfuegeVKg( CWBGKSE,                       "GetrArt3")
anfuegeVKg( CWKSEAG,                       "GetrArt6")
anfuegeVKg( CWMDARE,                       "GetrArt2, FrQtro")
anfuegeVKg( GVDNSKL,                       "GetrArt2")
anfuegeVKg( GVMTKL,                        "GetrArt3")
anfuegeVKg( GVVFZGKL,                      "GetrArt3")
anfuegeVKg( NARMNKL,                       "GetrArt2, FrQtro")  // referenziert STUEVGES
anfuegeVKg( NARMNLLKL,                     "GetrArt2, FrQtro")  // referenziert STUEVGES
anfuegeVKg( NARMXKL,                       "GetrArt2, FrQtro")  // referenziert STUEVGES
anfuegeVKg( NARMXLLKL,                     "GetrArt2, FrQtro")  // referenziert STUEVGES
anfuegeVKg( SARDYNDPKF,                    "GetrArt2, FrQtro")
anfuegeVKg( SARDYNKF,                      "GetrArt2, FrQtro")
anfuegeVKg( SARSTATKF,                     "GetrArt3")
anfuegeVKg( STUEVGES,                      "GetrArt2, FrQtro")  // Achtung Gruppenstuetzstelle!! Alle referenzierenden Gruppenkennlinien /-kennfelder muessen genauso variantenkodiert sein
anfuegeVKg( TARNSKL,                       "GetrArt2, FrQtro")  // referenziert STUEVGES
anfuegeVKg( TMAR,                          "GetrArt2, FrQtro")
anfuegeVKg( TVARSDYN,                      "GetrArt2")
anfuegeVKg( VARDYNKF,                      "GetrArt2, FrQtro")
anfuegeVKg( VARSTATKL,                     "GetrArt2, FrQtro")  // referenziert STUEVGES

// %BGMSDKS
anfuegeVKg( DRLFRMNTST,                    "GetrArt3")
anfuegeVKg( DRLFRMXTST,                    "GetrArt3")
anfuegeVKg( REIRLRLSZU,                    "GetrArt3")
anfuegeVKg( TEIRLRLSN,                     "GetrArt1")
anfuegeVKg( TEIRLRLSOL,                    "GetrArt3")
anfuegeVKg( TEIRLRLSZN,                    "GetrArt1")

// %BGTPABG
anfuegeVKg( KFWMABG,                       "GetrArt2")
anfuegeVKg( KFWMFK,                        "GetrArt2")
anfuegeVKg( KFWMKAT,                       "GetrArt2")
anfuegeVKg( KLWMKKHFSO,                    "GetrArt2")
anfuegeVKg( KLWMKKHHSO,                    "GetrArt2")
anfuegeVKg( KLWMKKHVSO,                    "GetrArt2")

// %CAN
anfuegeVKg( Com_swtClthDisbl_C,            "GetrArt3")

// %Clth_DD_autostart
anfuegeVKg( Clth_swtAutoGbx_C,             "GetrArt4")

// %Clth_VD
anfuegeVKg( Clth_swtSig_C,                 "GetrArt2")

// %COMCIL_CO
anfuegeVKg( Com_stFrmRxEna_CA,             "GetrArt3, Klima")
anfuegeVKg( Com_stFrmRxEna2_CA,            "GetrArt3, Klima")
anfuegeVKg( Com_stFrmTxEna_CA,             "GetrArt3")
anfuegeVKg( Com_stFrmTxEna2_CA,            "GetrArt3")

// %CoME_DemCoord
anfuegeVKg( CoME_nEngOfs_C,                "GetrArt3")

// %COMCIL2ME
anfuegeVKg( CWCOMCILME,                    "GetrArt7")

// %Conv_LdData
anfuegeVKg( Conv_rAPPDOMax_C,              "GetrArt4")
anfuegeVKg( Conv_swttrqLdMaxLim_C,         "GetrArt4")
anfuegeVKg( Conv_tiDwnRglPT1_GCUR,         "GetrArt4")
anfuegeVKg( Conv_tiRevLvrOff_GCUR,         "GetrArt4")
anfuegeVKg( Conv_tiRevLvrOn_GCUR,          "GetrArt4")
anfuegeVKg( Conv_tiTempDepLvrOff_GCUR,     "GetrArt4")
anfuegeVKg( Conv_tiTempDepLvrOn_GCUR,      "GetrArt4")
anfuegeVKg( Conv_tiTrqResvDly_C,           "GetrArt4")
anfuegeVKg( Conv_tiTrqResvPT1_C,           "GetrArt4")
anfuegeVKg( Conv_tiUpRglPT1_GCUR,          "GetrArt4")
anfuegeVKg( Conv_trqClthClsdDrv_CUR,       "GetrArt4")
anfuegeVKg( Conv_trqLdMaxLim_MAP,          "GetrArt4")
anfuegeVKg( Conv_trqLdReplCan_C,           "GetrArt4")
anfuegeVKg( Conv_trqResvTempDep_GCUR,      "GetrArt4")
anfuegeVKg( Conv_vConvLosMin_MAP,          "GetrArt4")
anfuegeVKg( Conv_vDOMax_C,                 "GetrArt4")
anfuegeVKg( Conv_vFrzEnaMax_C,             "GetrArt4")

// %CoPT_TrqDesCoord
anfuegeVKg( CoPT_swtSlpLimEna_C,           "GetrArt2")

// %CoVMD
anfuegeVKg( AccPed_stGearSel_CUR,          "GetrArt3")

// %CrCtl_Gov
anfuegeVKg( CrCtl_aDemUnlim_MAP,           "GetrArt1")
anfuegeVKg( CrCtl_aDemUnLimOvR_MAP,        "GetrArt1")
anfuegeVKg( CrCtl_aLimHigh_CUR,            "GetrArt1")
anfuegeVKg( CrCtl_facPhiRoadAcc_CUR,       "GetrArt1")
anfuegeVKg( CrCtl_facVsetPointCorr_CUR,    "GetrArt3")
anfuegeVKg( CrCtl_nShutOffMax_C,           "GetrArt3")
anfuegeVKg( CrCtl_stShutOffMaskRev_C,      "GetrArt3")
anfuegeVKg( CrCtl_tiPT1aDem_C,             "GetrArt1")

// %CTT_MON
anfuegeVKg( CtT_dmThresHi_MAP,             "GetrArt3,FrQtro")
anfuegeVKg( CtT_dmThresLo_MAP,             "GetrArt3,FrQtro")
anfuegeVKg( CtT_mAirMassVal_MAP,           "GetrArt3,FrQtro")
anfuegeVKg( CtT_tEngThresHi_CUR,           "FrQtro")
anfuegeVKg( CtT_tMinThres_CUR,             "FrQtro")

// %DDYLSU
anfuegeVKg( NMOTDYNU,                      "GetrArt2")
anfuegeVKg( RLDYNOW,                       "GetrArt2")
anfuegeVKg( RLDYNUW,                       "GetrArt2")

// %DDYLSUDE
anfuegeVKg( NMDELSUMN,                     "GetrArt2")

// %DKATSP
anfuegeVKg( KFOSCKTD,                      "GetrArt5")
anfuegeVKg( MLKTDMNO,                      "GetrArt5")
anfuegeVKg( Cat1,	                   "GetrArt2")

// %DKATSPEB
anfuegeVKg( MLKTDMNU,                      "GetrArt5")
anfuegeVKg( MLKTDMXO,                      "GetrArt5")
anfuegeVKg( MLKTDMXU,                      "GetrArt5")
anfuegeVKg( NKTDMN,                        "GetrArt2")
anfuegeVKg( NKTDMX,                        "GetrArt2")
anfuegeVKg( TKKTDMNO,                      "GetrArt5")
anfuegeVKg( TKKTDMNU,                      "GetrArt5")
anfuegeVKg( TKKTDMXO,                      "GetrArt5")
anfuegeVKg( TKKTDMXU,                      "GetrArt5")

// %DLDP
anfuegeVKg( CWBAESEL,                      "GetrArt3")
anfuegeVKg( FPUPT,                         "GetrArt3")
anfuegeVKg( TVLDPT,                        "GetrArt3")

// %DLSAHK
anfuegeVKg( TTLASH,                        "GetrArt3")

// %DMDADAP
anfuegeVKg( NMFSRMX,                       "GetrArt4")
anfuegeVKg( SMI04ADUW,                     "GetrArt6")
anfuegeVKg( SNM02ADUW,                     "GetrArt6")
anfuegeVKg( SNM12ADUW,                     "GetrArt6")

// %DMDDLU
anfuegeVKg( DLURMI,                        "GetrArt6")
anfuegeVKg( KFDLUR,                        "GetrArt6")
anfuegeVKg( KFDLUR1,                       "GetrArt7")
anfuegeVKg( KFDLUR2,                       "GetrArt7")
anfuegeVKg( SPANXSMAX,                     "GetrArt6")

// %DMDLU
anfuegeVKg( KFAMAL,                        "GetrArt6")
anfuegeVKg( KFAMAL1,                       "GetrArt7")
anfuegeVKg( KFAMAL2,                       "GetrArt7")
anfuegeVKg( KFLURB,                        "GetrArt6")
anfuegeVKg( KFLURB1,                       "GetrArt7")
anfuegeVKg( KFLURB2,                       "GetrArt7")
anfuegeVKg( KFLURM,                        "GetrArt6")
anfuegeVKg( KFLURM1,                       "GetrArt7")
anfuegeVKg( LURBMI,                        "GetrArt6")
anfuegeVKg( LURBMIKH,                      "GetrArt6")
anfuegeVKg( LURBMIKO,                      "GetrArt6")
anfuegeVKg( LURKHE,                        "GetrArt6")
anfuegeVKg( LURMINKHE,                     "GetrArt6")
anfuegeVKg( LURST,                         "GetrArt6")

// %DMDLUA
anfuegeVKg( KFLUAR,                        "GetrArt6")
anfuegeVKg( KFLUAR1,                       "GetrArt7")
anfuegeVKg( KFLUAR2,                       "GetrArt7")
anfuegeVKg( KFLUARMN,                      "GetrArt6")
anfuegeVKg( LUARMI,                        "GetrArt6")
anfuegeVKg( NSTDMD,                        "GetrArt6")

// %DMDMIL
anfuegeVKg( AHEAGWSK,                      "GetrArt2")

// %DMDSTP
anfuegeVKg( CWSTPCNF,                      "GetrArt3")
anfuegeVKg( KLMISALULL,                    "GetrArt6")
anfuegeVKg( MISALUN,                       "GetrArt6")

// %EMCtl_ValCalc
anfuegeVKg( EMCtl_swtEngMntCtl_C,          "GetrArt2, FzgTyp2")

// %EMDmp_DD
anfuegeVKg( EMDmp_stPsDiaDisbl_CA,         "GetrArt2, FzgTyp2")
anfuegeVKg( EMDmp_stPwrStgDis_CA,          "GetrArt2, FzgTyp2")
anfuegeVKg( EMDmp_swtVal_C,                "GetrArt2, FzgTyp2")

// %EngECU_Eng100ms
anfuegeVKg( Com_dGbxCod_C,                 "GetrArt2")

// %ESGRU
anfuegeVKg( FRKAP,                         "AbsMkt2, KraQual, DaDrKr")

// %ESNSWL
anfuegeVKg( FNSSM,                         "GetrArt2, DaDrKr")
anfuegeVKg( FNSSMHSP,                      "GetrArt2, DaDrKr")
anfuegeVKg( FZANSSA1,                      "GetrArt2, DaDrKr")
anfuegeVKg( FZANSSA2,                      "GetrArt2, DaDrKr")
anfuegeVKg( FZANSSM1,                      "GetrArt2, DaDrKr")
anfuegeVKg( FZANSSM2,                      "GetrArt2, DaDrKr")
anfuegeVKg( FZANSSM3,                      "GetrArt2, DaDrKr")
IF ( (I(SY_MDI) == 1))
anfuegeVKg( KFFNSSMHSP,                    "GetrArt2, DaDrKr")
ENDIF
IF ( (I(SY_MDI) == 1))
anfuegeVKg( KFFWL,                         "DaDrKr")
ENDIF
anfuegeVKg( KFFWLHDE,                      "GetrArt2, DaDrKr")
IF ( (I(SY_MDI) == 1))
anfuegeVKg( KFFWLHSP,                      "DaDrKr")
ENDIF
IF ( (I(SY_MDI) == 1))
anfuegeVKg( KFFWLRL,                       "GetrArt2")
ENDIF
anfuegeVKg( KFFWLRLHDE,                    "GetrArt2, DaDrKr")
IF ( (I(SY_MDI) == 1))
anfuegeVKg( KFFWLRLHP,                     "GetrArt2")
ENDIF
IF ( (I(SY_MDI) == 1))
anfuegeVKg( KFWWLML,                       "GetrArt2")
ENDIF
anfuegeVKg( KFWWLMLHDE,                    "GetrArt2, DaDrKr")
anfuegeVKg( SZANSSM1,                      "GetrArt2, DaDrKr")
anfuegeVKg( SZANSSM2,                      "GetrArt2, DaDrKr")

// %ESSTT
anfuegeVKg( KFKSTT,                        "GetrArt2, DaDrKr")
anfuegeVKg( KFKSTTHDR,                     "GetrArt2, DaDrKr")
anfuegeVKg( KFKSTTHP2,                     "GetrArt2, DaDrKr")
anfuegeVKg( KFKSTTM,                       "GetrArt2, DaDrKr")
anfuegeVKg( KFKSTTMHDR,                    "GetrArt2, DaDrKr")
anfuegeVKg( KFKSTTSHX,                     "GetrArt2, DaDrKr")
anfuegeVKg( KFWKSTTHDR,                    "GetrArt2, DaDrKr")
anfuegeVKg( KFWKSTTHP2,                    "GetrArt2, DaDrKr")
anfuegeVKg( KFWKSTTSHX,                    "GetrArt2, DaDrKr")
anfuegeVKg( KFWSTTMHDR,                    "GetrArt2, DaDrKr")

// %FanCtl
anfuegeVKg( FanCtl_rACClgDemDfl_C,         "Klima")
anfuegeVKg( FanCtl_rClgDemACMax_C,         "GetrArt3, Klima")
anfuegeVKg( FanCtl_swtCfg_C,               "GetrArt3, Klima")
anfuegeVKg( FanCtl_swtCfg2_C,              "GetrArt3")

// %FrmAppl_Std_Eng
anfuegeVKg( Com_stTSKGbx_C,                "GetrArt2")

// %GbxECU_Intv
anfuegeVKg( Com_swtTIIRlsCond_C,           "GetrArt2")

// %GGTFM
anfuegeVKg( MLUBKLHV,                      "GetrArt3")

// %GlbDa_SetData
anfuegeVKg( GlbDa_lWhlCirc_C,              "FzgTyp3")

// %HLSDem_NMaxPTCoord
anfuegeVKg( HLSDem_nMaxVErr_C,             "FrQtro, FzgTyp3")
anfuegeVKg( HLSDem_nMaxVErr_CUR,           "FzgTyp3")

// %KONCW
anfuegeVKg( CDDPL,                         "Marke2")
anfuegeVKg( CWKMMILSCT,                    "Abgas2")
anfuegeVKg( CWKONFZ1,                      "GetrArt6")
anfuegeVKg( CWSCTMDE,                      "Abgas2")

// %LBKSOL
anfuegeVKg( KLGRDPSDLG,                    "GetrArt2")

// %LDRLMX
anfuegeVKg( LDORXNHDR,                     "KraQual")

// %LIGov_Governor
anfuegeVKg( LIGov_facPreCtlRmpDwn_C,       "GetrArt1")
anfuegeVKg( LIGov_facPreCtlRmpGrip_C,      "GetrArt1")
anfuegeVKg( LIGov_facPreCtlRmpNoGrip_C,    "GetrArt1")
anfuegeVKg( LIGov_trqMinRmpDwn_C,          "GetrArt1")
anfuegeVKg( LIGov_trqMinRmpUp_C,           "GetrArt1")

// %LIGov_Governor, %LIGov_SelPar
anfuegeVKg( LIGov_Gov_CW,             	   "GetrArt3")
anfuegeVKg( LIGov_Ki_C,                    "GetrArt3")
anfuegeVKg( LIGov_KiCldGear_C,             "GetrArt3")
anfuegeVKg( LIGov_KiGear1_C,               "GetrArt3")
anfuegeVKg( LIGov_KiGear2_C,               "GetrArt3")
anfuegeVKg( LIGov_KiNeg_CUR,               "GetrArt3")
anfuegeVKg( LIGov_KiNegCldGear_C,          "GetrArt3")
anfuegeVKg( LIGov_KiNegGear1_C,            "GetrArt3")
anfuegeVKg( LIGov_KiNegGear2_C,            "GetrArt3")
anfuegeVKg( LIGov_KiPos_CUR,               "GetrArt3")
anfuegeVKg( LIGov_KiPosCldGear_C,          "GetrArt3")
anfuegeVKg( LIGov_KiPosGear1_CUR,          "GetrArt3")
anfuegeVKg( LIGov_KiPosGear2_CUR,          "GetrArt3")
anfuegeVKg( LIGov_Kp_C,                    "GetrArt3")
anfuegeVKg( LIGov_KpCldGear_C,             "GetrArt3")
anfuegeVKg( LIGov_KpExtTrqDem_CUR,         "GetrArt3")
anfuegeVKg( LIGov_KpGear1_C,               "GetrArt3")
anfuegeVKg( LIGov_KpGear2_C,               "GetrArt3")
anfuegeVKg( LIGov_KpNeg_CUR,               "GetrArt3")
anfuegeVKg( LIGov_KpNegCldGear_C,          "GetrArt3")
anfuegeVKg( LIGov_KpNegGear1_CUR,          "GetrArt3")
anfuegeVKg( LIGov_KpNegGear2_CUR,          "GetrArt3")
anfuegeVKg( LIGov_KpNegUbr_C,              "GetrArt3")
anfuegeVKg( LIGov_KpPos_CUR,               "GetrArt3")
anfuegeVKg( LIGov_KpPosCldGear_C,          "GetrArt3")
anfuegeVKg( LIGov_KpPosGear1_C,            "GetrArt3")
anfuegeVKg( LIGov_KpPosGear2_C,            "GetrArt3")
anfuegeVKg( LIGov_KpPosUbr_C,              "GetrArt3")
anfuegeVKg( LIGov_KpUbr_C,                 "GetrArt3")
anfuegeVKg( LIGov_nKiNeg_C,                "GetrArt3")
anfuegeVKg( LIGov_nKiPos_C,                "GetrArt3")
anfuegeVKg( LIGov_nKpNeg_C,                "GetrArt3")
anfuegeVKg( LIGov_nKpPos_C,                "GetrArt3")
anfuegeVKg( LIGov_nSetPStat_C,             "GetrArt3")
anfuegeVKg( LIGov_SelPar_CW,               "GetrArt3")
anfuegeVKg( LIGov_trqI3_MAP,               "GetrArt2")
anfuegeVKg( LIGov_trqI4_MAP,               "GetrArt2")
anfuegeVKg( LIGov_trqI5_MAP,               "GetrArt2")
anfuegeVKg( LIGov_trqI6_MAP,               "GetrArt2")
anfuegeVKg( LIGov_trqMax_C,                "GetrArt3")
anfuegeVKg( LIGov_trqMaxLo_C,              "GetrArt3")
anfuegeVKg( LIGov_trqOfsHi_C,              "GetrArt3")
anfuegeVKg( LIGov_trqOfsPtd_CUR,           "GetrArt3")
anfuegeVKg( LIGov_trqP5_MAP,               "GetrArt2")
anfuegeVKg( LIGov_trqP6_MAP,               "GetrArt2")
anfuegeVKg( LIGov_trqP7_MAP,               "GetrArt2")
anfuegeVKg( LIGov_trqPLead5_MAP,           "GetrArt2")
anfuegeVKg( LIGov_trqPLead6_MAP,           "GetrArt2")
anfuegeVKg( LIGov_trqPLead7_MAP,           "GetrArt2")
anfuegeVKg( LIGov_vGrip_C,                 "GetrArt3")

// %LLRMR
anfuegeVKg( CWKUPPL,                       "GetrArt3")
anfuegeVKg( KFMRES,                        "GetrArt3")
anfuegeVKg( KFMRESK,                       "GetrArt3")
anfuegeVKg( KFMRESNL,                      "GetrArt3")

// %LLRNSTAT
anfuegeVKg( CNFLLRNS,                      "GetrArt3")
anfuegeVKg( NFSMIN,                        "GetrArt2, FzgTyp2")
anfuegeVKg( NLLMIN,                        "GetrArt2, FzgTyp2")

// %LRA
anfuegeVKg( INITFRA,                       "AbsMkt")
anfuegeVKg( INITORA,                       "AbsMkt")

// %LRAEB

anfuegeVKg( KLFRAMIH,		           "GetrArt1")
anfuegeVKg( KLFRAMIL,		           "GetrArt1")
anfuegeVKg( KLORAMIH,		           "GetrArt1")
anfuegeVKg( KLORAMIL,		           "GetrArt1")
anfuegeVKg( KLTMRAA,		           "GetrArt1")
anfuegeVKg( MLO1,                          "GetrArt1")
anfuegeVKg( MLO2,                          "GetrArt1")
anfuegeVKg( MLU1,                          "GetrArt1")
anfuegeVKg( MLU2,                          "GetrArt1")
anfuegeVKg( NO1,                           "GetrArt1")
anfuegeVKg( NO2,                           "GetrArt1")
anfuegeVKg( NU1,                           "GetrArt1")
anfuegeVKg( NU2,                           "GetrArt1")
anfuegeVKg( RLO1,                          "GetrArt1")
anfuegeVKg( RLO2,                          "GetrArt1")
anfuegeVKg( RLU1,                          "GetrArt1")
anfuegeVKg( RLU2,                          "GetrArt1")
anfuegeVKg( STFRA06N,		           "GetrArt1")
anfuegeVKg( STORA06N,		           "GetrArt1")
anfuegeVKg( TMRAA,   		           "GetrArt1")

// %MDANF
anfuegeVKg( VFZANMX,                       "GetrArt3")

// %MDBGRFZG
anfuegeVKg( CoVeh_vMax_C,                  "GetrArt3")

// %MDVERMOT
anfuegeVKg( DMDNSM,                        "GetrArt2")
anfuegeVKg( DMDSTHZG,                      "GetrArt2")

// %MSUDKSOM
anfuegeVKg( KLMSUDKKH,                     "GetrArt2")
anfuegeVKg( KLMSUDKSH,                     "GetrArt2")
anfuegeVKg( KLMSUDKTM,                     "GetrArt2")
anfuegeVKg( KLWMSABST,                     "GetrArt3")

// %NMAXMD
anfuegeVKg( KFNMAXKI,                      "GetrArt4")
anfuegeVKg( KFNMAXKP,                      "GetrArt4")
anfuegeVKg( KLTNMXPR,                      "GetrArt4")

// %NMAXS
anfuegeVKg( NMAXDV,                        "FrQtro")
anfuegeVKg( NMAXDVG,                       "FrQtro")

// %NSAC
anfuegeVKg( NFSAC,                         "GetrArt2, FzgTyp2")
anfuegeVKg( NSAC,                          "GetrArt2, FzgTyp2")

// %NSKO
anfuegeVKg( NFSKO,                         "GetrArt2, FzgTyp2")
anfuegeVKg( NSKO,                          "GetrArt2, FzgTyp2")

// %PT_TrqRat
anfuegeVKg( PT_swtDetTypeCAN_C,            "GetrArt3")

// %PthSet_OvrRun
anfuegeVKg( PthSet_stOvrRun_CW,            "GetrArt2")

// %PthSet_trqDist
anfuegeVKg( PthSet_dtrqIALckRmp_C,         "GetrArt6")

// %RngMod_trqMinCmb
anfuegeVKg( RngMod_trqInrMinIncr_MAP,      "GetrArt3")

// %SCTPMP
anfuegeVKg( SWaPmp_stPs2DiaDisbl_C,        "ElZWP")
anfuegeVKg( SWaPmp_stPsDiaDisbl_C,         "ElZWP")

// %SpdGov_TrqCalc
anfuegeVKg( SpdGov_facCompRmp_C,           "GetrArt1")
anfuegeVKg( SpdGov_facCompRmpDwn_C,        "GetrArt1")
anfuegeVKg( SpdGov_facCompRmpGrip_C,       "GetrArt1")
anfuegeVKg( SpdGov_facCompRmpNoGrip_C,     "GetrArt1")

// %SSTDMD
anfuegeVKg( CWMIDMD,                       "GetrArt6")

// %Tra
anfuegeVKg( Tra_stTraType_C,               "GetrArt1")
anfuegeVKg( Tra_swtDemType_C,              "GetrArt6")

// %Tra_GearInfo
anfuegeVKg( Conv_rTrq_C,                   "GetrArt3")
anfuegeVKg( Diff_rTrqDfftl_C,              "GetrArt3")
anfuegeVKg( PT_rTraGear1_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraGear2_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraGear3_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraGear4_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraGear5_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraGear6_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraGear7_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraGearR_C,                "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( PT_rTraLoRng_C,                "GetrArt3")
anfuegeVKg( PT_rTrqDfl_C,                  "GetrArt3")
anfuegeVKg( Tra_bCanLevPos_C,              "GetrArt4")
anfuegeVKg( Tra_bCanRTra_C,                "GetrArt2")
anfuegeVKg( Tra_rVn1H_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn1L_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn2H_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn2L_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn3H_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn3L_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn4H_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn4L_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn5H_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn5L_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn6H_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVn6L_C,                   "GetrArt3, FrQtro, FzgTyp3")
anfuegeVKg( Tra_rVnRH_C,                   "GetrArt3")
anfuegeVKg( Tra_rVnRL_C,                   "GetrArt3")
anfuegeVKg( Tra_swtLevPosSlct_CA,          "GetrArt4")

// %Tra_Prt
anfuegeVKg( Tra_swtTrqPrtInCAN_C,          "GetrArt3")
anfuegeVKg( Tra_tiCANErrHld_C,             "GetrArt6")
anfuegeVKg( Tra_trqCANErrMax_C,            "GetrArt6")
anfuegeVKg( Tra_trqCANErrMax_MAP,          "GetrArt6")
anfuegeVKg( Tra_trqMaxGear1_CUR,           "GetrArt3,FrQtro")

// %VMSI_PlausTrqIntv
anfuegeVKg( VMSI_swtSlipCtl_C,             "ASRESP")

// %ZWMIN
anfuegeVKg( KFZWMNGS,                      "GetrArt4")
anfuegeVKg( KLFZWMNKH,                     "GetrArt2")
anfuegeVKg( KLFZWMNST,                     "GetrArt2")

// End of definition variant coded characteristics
//
// -------------------------------------------------------------------------
// -------------------------------------------------------------------------
// definition of supervision relevant data (Ueberwachungsrelevante Kenngroessen)
// is done in varuw.dcm (see %VARLCUW 1.20)

ausfuehre(.\Conf\Conf_SysVar\varlcuw.dcl)

// End of Variant Coding
// *************************************************************************
// return to OSp and close the actual PV
//Ci    vater()
//Ci    schliessePV(MED17)
