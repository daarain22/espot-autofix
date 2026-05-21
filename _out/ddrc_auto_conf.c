/*********************************************************************************************
 *   This is an automatically generated file! D o  n o t   e d i t ! 
 *   
 *   The file is created by the DSM scripts based on the information given by the
 *   MSR modul definition files.
 *  
 *********************************************************************************************/
/* border numbers for predebouncing */
#include "common.h"
#include "dem_cfg_deb.h" /* interaction with dem debouncer configuration */ 
#include "ddrc_inf.h"

__PRAGMA_USE__dsm__1_5ms__constant__x16__START
/* end marker (excluded) of DFCs using debounce method "Time in row" */
const uint16 DSM_ctCfgPreDebTiMax = 145 ;
/* end marker (excluded) of DFCs using debounce method "Event in row" */
const uint16 DSM_ctCfgPreDebEvntMax = 172 ;
/* end marker (excluded) of DFCs using debounce method "Time up/down" */
const uint16 DSM_ctCfgPreDebTiUDMax = 230;
/* end marker (excluded) of DFCs using debounce method "Event up/down" */
const uint16 DSM_ctCfgPreDebEvntUDMax = 250;
/* end marker (excluded) of DFCs using debounce method "Time up/down small" */
const uint16 DSM_ctCfgPreDebTiUDSmMax = 294;
/* end marker (excluded) of DFCs using debounce method "Event up/down small" */
const uint16 DSM_ctCfgPreDebEvntUDSmMax = 295;
/* end marker (excluded) of DFCs using debounce method "Time in row small" */
const uint16 DSM_ctCfgPreDebTiSmMax = 350;
/* end marker (excluded) of DFCs using debounce method "Event in row small" */
const uint16 DSM_ctCfgPreDebEvntSmMax = 354;
/* end marker (excluded) of DFCs using debounce method "No debounce" */
const uint16 DSM_ctCfgPreDebNoDebMax = 405;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR Time" */
const uint16 DSM_ctCfgPreDebArTimeMax = 405;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR Counter" */
const uint16 DSM_ctCfgPreDebArCounterMax = 413;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR CounterBasedClass" */
const uint16 DSM_ctCfgPreDebArCtrBaseClassMax = 413;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR MonInternal" */
const uint16 DSM_ctCfgPreDebArMonInternalMax = 416;
/* end marker (excluded) of DFCs with native interface */
const uint16 DSM_ctCfgPreDebNativeMax = 635;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

/* Ram Array for 32 bit Debouncings  (one element more than necessary to save runtime)*/
__PRAGMA_USE__dsm__1_5ms__RAM__arr32__START
uint32  DSM_ctPreDeb[251];
__PRAGMA_USE__dsm__1_5ms__RAM__arr32__END

/* Ram Array for 16 bit (small) Debouncings */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16 DSM_ctPreDebSm[105];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END


/* Table which delivers for each DFC the number of the application parameter set */
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
const uint16 DSM_PreDebCalRef_CSTR [] = 
{
   0, /* the first element is only a dummy because DFC = 0 does not exist */
   88 /* assigned check DFC_ACCIBrkErr */, 
   89 /* assigned check DFC_ACCIBrkNPL */, 
   99 /* assigned check DFC_ACCIDevBrkMxNeg */, 
   90 /* assigned check DFC_ACCIDevBrkMxPos */, 
   91 /* assigned check DFC_ACCIIrvShOffDoorErr */, 
   92 /* assigned check DFC_ACCIIrvShOffMaxErr */, 
   93 /* assigned check DFC_ACCIIrvShOffSigErr */, 
   94 /* assigned check DFC_ACCISensErr */, 
   95 /* assigned check DFC_ACCIWrongCoded */, 
   96 /* assigned check DFC_ACCIWrongCodedSIG */, 
   97 /* assigned check DFC_ACCIaDesMax */, 
   97 /* assigned check DFC_ACCIaDesMin */, 
   98 /* assigned check DFC_ACCIaDesSig */, 
   103 /* assigned check DFC_BrkESP */, 
   104 /* assigned check DFC_BrkQBitDrvBrk */, 
   102 /* assigned check DFC_BrkSig */, 
   105 /* assigned check DFC_ComAC01DLC */, 
   106 /* assigned check DFC_ComACC01CNT */, 
   107 /* assigned check DFC_ComACC01CS */, 
   108 /* assigned check DFC_ComACC01DLC */, 
   109 /* assigned check DFC_ComAIRBG01CNT */, 
   110 /* assigned check DFC_ComAIRBG01CS */, 
   111 /* assigned check DFC_ComAIRBG01DLC */, 
   112 /* assigned check DFC_ComAIRBG02DLC */, 
   113 /* assigned check DFC_ComBEM01CNT */, 
   114 /* assigned check DFC_ComBEM01CS */, 
   115 /* assigned check DFC_ComBEM01DLC */, 
   116 /* assigned check DFC_ComCHRSM01CNT */, 
   117 /* assigned check DFC_ComCHRSM01CS */, 
   118 /* assigned check DFC_ComCHRSM01DLC */, 
   119 /* assigned check DFC_ComDIA01DLC */, 
   120 /* assigned check DFC_ComDSP01DLC */, 
   121 /* assigned check DFC_ComDSP02DLC */, 
   122 /* assigned check DFC_ComEINH01DLC */, 
   123 /* assigned check DFC_ComEPB01CNT */, 
   124 /* assigned check DFC_ComEPB01CS */, 
   125 /* assigned check DFC_ComEPB01DLC */, 
   126 /* assigned check DFC_ComESP01CNT */, 
   127 /* assigned check DFC_ComESP01CS */, 
   128 /* assigned check DFC_ComESP01DLC */, 
   129 /* assigned check DFC_ComESP02CNT */, 
   130 /* assigned check DFC_ComESP02CS */, 
   131 /* assigned check DFC_ComESP02DLC */, 
   132 /* assigned check DFC_ComESP03CNT */, 
   133 /* assigned check DFC_ComESP03CS */, 
   134 /* assigned check DFC_ComESP03DLC */, 
   135 /* assigned check DFC_ComESP05CNT */, 
   136 /* assigned check DFC_ComESP05CS */, 
   137 /* assigned check DFC_ComESP05DLC */, 
   138 /* assigned check DFC_ComFLS01DLC */, 
   139 /* assigned check DFC_ComGBX01CNT */, 
   140 /* assigned check DFC_ComGBX01CS */, 
   141 /* assigned check DFC_ComGBX01DLC */, 
   142 /* assigned check DFC_ComGBX02CNT */, 
   143 /* assigned check DFC_ComGBX02CS */, 
   144 /* assigned check DFC_ComGBX02DLC */, 
   145 /* assigned check DFC_ComGBX03CNT */, 
   146 /* assigned check DFC_ComGBX03CS */, 
   147 /* assigned check DFC_ComGBX03DLC */, 
   148 /* assigned check DFC_ComGBX04DLC */, 
   149 /* assigned check DFC_ComGW05DLC */, 
   150 /* assigned check DFC_ComGW11DLC */, 
   151 /* assigned check DFC_ComKSY02DLC */, 
   152 /* assigned check DFC_ComLH01CNT */, 
   153 /* assigned check DFC_ComLH01DLC */, 
   154 /* assigned check DFC_ComLS01CNT */, 
   155 /* assigned check DFC_ComLS01CS */, 
   156 /* assigned check DFC_ComLS01DLC */, 
   157 /* assigned check DFC_ComLWI01CNT */, 
   158 /* assigned check DFC_ComLWI01CS */, 
   159 /* assigned check DFC_ComLWI01DLC */, 
   160 /* assigned check DFC_ComSCU01CNT */, 
   161 /* assigned check DFC_ComSCU01CS */, 
   162 /* assigned check DFC_ComSCU01DLC */, 
   163 /* assigned check DFC_ComSTH01DLC */, 
   164 /* assigned check DFC_ComSTIGN01CNT */, 
   165 /* assigned check DFC_ComSTIGN01CS */, 
   166 /* assigned check DFC_ComSTIGN01DLC */, 
   167 /* assigned check DFC_ComTRLR01CNT */, 
   168 /* assigned check DFC_ComTRLR01DLC */, 
   169 /* assigned check DFC_CrCtlDsplHighLine */, 
   172 /* assigned check DFC_CrCtlPAAGTrlrDef */, 
   173 /* assigned check DFC_CrCtlPACCFrmErr */, 
   174 /* assigned check DFC_CrCtlPBrkSwtErr */, 
   175 /* assigned check DFC_CrCtlPBrkTemp */, 
   176 /* assigned check DFC_CrCtlPECDAAG */, 
   177 /* assigned check DFC_CrCtlPECDErr */, 
   178 /* assigned check DFC_CrCtlPECDILM */, 
   179 /* assigned check DFC_CrCtlPECDNoAvl */, 
   180 /* assigned check DFC_CrCtlPESPErr */, 
   181 /* assigned check DFC_CrCtlPStopLDef */, 
   170 /* assigned check DFC_CrCtlvDsplErrPat */, 
   171 /* assigned check DFC_CrCtlvDsplNotPlaus */, 
   182 /* assigned check DFC_EEMAltPwrSig */, 
   183 /* assigned check DFC_EnvTInac */, 
   184 /* assigned check DFC_EnvTSCB */, 
   185 /* assigned check DFC_EnvTSCG */, 
   186 /* assigned check DFC_EnvTSig */, 
   187 /* assigned check DFC_EscPEleclErr */, 
   188 /* assigned check DFC_EscPPPlaus */, 
   189 /* assigned check DFC_EscPSwtPlaus */, 
   190 /* assigned check DFC_GEVlvPhaPsOpenLoadIntkB1 */, 
   191 /* assigned check DFC_GEVlvPhaPsShoToBattIntkB1 */, 
   192 /* assigned check DFC_GEVlvPhaPsShoToGndIntkB1 */, 
   193 /* assigned check DFC_GbxNPosFrqErr */, 
   194 /* assigned check DFC_GbxNPosPlausActv */, 
   195 /* assigned check DFC_GbxNPosPlausAg */, 
   196 /* assigned check DFC_GbxNPosPlausVltg */, 
   197 /* assigned check DFC_LLimSTSReq */, 
   198 /* assigned check DFC_OilCmbdSen_SnsrCAN */, 
   199 /* assigned check DFC_OilCmbdSen_SnsrRat */, 
   200 /* assigned check DFC_OilCmbdSen_SnsrScb */, 
   201 /* assigned check DFC_OilCmbdSen_SnsrScg */, 
   202 /* assigned check DFC_OilCmbdSen_SnsrTiLvl */, 
   203 /* assigned check DFC_OilCmbdSen_SnsrTiLvlSRC */, 
   204 /* assigned check DFC_OilCmbdSen_SnsrTiT */, 
   205 /* assigned check DFC_OilCmbdSen_SnsrTiTSRC */, 
   206 /* assigned check DFC_PEnvSigRngMax */, 
   206 /* assigned check DFC_PEnvSigRngMin */, 
   207 /* assigned check DFC_PSPOL */, 
   208 /* assigned check DFC_PSPOvrTemp */, 
   209 /* assigned check DFC_PSPSCB */, 
   210 /* assigned check DFC_PSPSCG */, 
   211 /* assigned check DFC_PTGbxTraMax */, 
   212 /* assigned check DFC_PTGbxTraMin */, 
   217 /* assigned check DFC_StmFault */, 
   213 /* assigned check DFC_StrtCtOffPth */, 
   214 /* assigned check DFC_StrtCtOffPth2 */, 
   215 /* assigned check DFC_StrtCtlErr */, 
   216 /* assigned check DFC_StrtFault */, 
   218 /* assigned check DFC_StrtOL */, 
   219 /* assigned check DFC_StrtOL2 */, 
   220 /* assigned check DFC_StrtSCB */, 
   221 /* assigned check DFC_StrtSCB2 */, 
   222 /* assigned check DFC_StrtSCG */, 
   223 /* assigned check DFC_StrtSCG2 */, 
   224 /* assigned check DFC_T50OL */, 
   100 /* assigned check DFC_UBmax */, 
   101 /* assigned check DFC_UBmin */, 
   225 /* assigned check DFC_VMSICANTOut */, 
   226 /* assigned check DFC_VMSIDCSFuncNpl */, 
   227 /* assigned check DFC_VMSIDCSPhysNpl */, 
   228 /* assigned check DFC_VehVPlaus */, 
   229 /* assigned check DFC_VehVSens */, 
   231 /* assigned check DFC_BrkMax */, 
   230 /* assigned check DFC_BrkNpl */, 
   232 /* assigned check DFC_IgnClPs_BenchErr */, 
   232 /* assigned check DFC_IgnClPs_BenchErr */, 
   233 /* assigned check DFC_IgnClPs_DevIdentErr */, 
   234 /* assigned check DFC_IgnClPs_DevSpiErr */, 
   235 /* assigned check DFC_IgnClPs_LineOl */, 
   235 /* assigned check DFC_IgnClPs_LineOl */, 
   235 /* assigned check DFC_IgnClPs_LineOl */, 
   235 /* assigned check DFC_IgnClPs_LineOl */, 
   236 /* assigned check DFC_IgnClPs_LineScb */, 
   236 /* assigned check DFC_IgnClPs_LineScb */, 
   236 /* assigned check DFC_IgnClPs_LineScb */, 
   236 /* assigned check DFC_IgnClPs_LineScb */, 
   237 /* assigned check DFC_IgnClPs_LineScg */, 
   237 /* assigned check DFC_IgnClPs_LineScg */, 
   237 /* assigned check DFC_IgnClPs_LineScg */, 
   237 /* assigned check DFC_IgnClPs_LineScg */, 
   238 /* assigned check DFC_T50RetOL */, 
   239 /* assigned check DFC_T50RetSCB */, 
   240 /* assigned check DFC_T50SCB */, 
   241 /* assigned check DFC_UEGOASICS1B1 */, 
   242 /* assigned check DFC_UEGOOLIPES1B1 */, 
   243 /* assigned check DFC_UEGOSCBS1B1 */, 
   244 /* assigned check DFC_UEGOSCGS1B1 */, 
   245 /* assigned check DFC_UEGOSPIS1B1 */, 
   246 /* assigned check DFC_UEGOSnsrS1B1 */, 
   7 /* assigned check DFC_AirCCmprOL */, 
   8 /* assigned check DFC_AirCCmprOvrTemp */, 
   9 /* assigned check DFC_AirCCmprRedTrqOL */, 
   10 /* assigned check DFC_AirCCmprRedTrqOvrTemp */, 
   11 /* assigned check DFC_AirCCmprRedTrqSCB */, 
   12 /* assigned check DFC_AirCCmprRedTrqSCG */, 
   13 /* assigned check DFC_AirCCmprSCB */, 
   14 /* assigned check DFC_AirCCmprSCG */, 
   15 /* assigned check DFC_AltIODef */, 
   16 /* assigned check DFC_AltIOOL */, 
   17 /* assigned check DFC_AltIOOvrTemp */, 
   18 /* assigned check DFC_AltIOSCB */, 
   19 /* assigned check DFC_AltIOSCG */, 
   20 /* assigned check DFC_BattUSRCMax */, 
   21 /* assigned check DFC_BattUSRCMin */, 
   22 /* assigned check DFC_BrkESPSysErr */, 
   23 /* assigned check DFC_DevLibBattUHi */, 
   24 /* assigned check DFC_DevLibBattULo */, 
   25 /* assigned check DFC_EMDmpOL */, 
   25 /* assigned check DFC_EMDmpOL */, 
   25 /* assigned check DFC_EMDmpOL */, 
   25 /* assigned check DFC_EMDmpOL */, 
   26 /* assigned check DFC_EMDmpOT */, 
   26 /* assigned check DFC_EMDmpOT */, 
   26 /* assigned check DFC_EMDmpOT */, 
   26 /* assigned check DFC_EMDmpOT */, 
   27 /* assigned check DFC_EMDmpSCB */, 
   27 /* assigned check DFC_EMDmpSCB */, 
   27 /* assigned check DFC_EMDmpSCB */, 
   27 /* assigned check DFC_EMDmpSCB */, 
   28 /* assigned check DFC_EMDmpSCG */, 
   28 /* assigned check DFC_EMDmpSCG */, 
   28 /* assigned check DFC_EMDmpSCG */, 
   28 /* assigned check DFC_EMDmpSCG */, 
   29 /* assigned check DFC_FanPWMOL */, 
   30 /* assigned check DFC_FanPWMOvrTemp */, 
   31 /* assigned check DFC_FanPWMSCB */, 
   32 /* assigned check DFC_FanPWMSCG */, 
   33 /* assigned check DFC_SCtPmp2OL */, 
   34 /* assigned check DFC_SCtPmp2OvrTemp */, 
   35 /* assigned check DFC_SCtPmp2SCB */, 
   0 /* assigned check DFC_SRCHighAPP1 */, 
   0 /* assigned check DFC_SRCHighAPP2 */, 
   1 /* assigned check DFC_SRCLowAPP1 */, 
   1 /* assigned check DFC_SRCLowAPP2 */, 
   2 /* assigned check DFC_SentCntrErrAPP1 */, 
   2 /* assigned check DFC_SentCntrErrAPP2 */, 
   3 /* assigned check DFC_SentCrcErrAPP1 */, 
   3 /* assigned check DFC_SentCrcErrAPP2 */, 
   4 /* assigned check DFC_SentInvErrAPP1 */, 
   4 /* assigned check DFC_SentInvErrAPP2 */, 
   5 /* assigned check DFC_SentSigErrAPP1 */, 
   5 /* assigned check DFC_SentSigErrAPP2 */, 
   6 /* assigned check DFC_SentSigRcvErrAPP1 */, 
   6 /* assigned check DFC_SentSigRcvErrAPP2 */, 
   36 /* assigned check DFC_T50SCBNoCAN */, 
   37 /* assigned check DFC_VehVInit1 */, 
   38 /* assigned check DFC_VehVInit2 */, 
   39 /* assigned check DFC_InjVlv_DI_NoLd */, 
   39 /* assigned check DFC_InjVlv_DI_NoLd */, 
   39 /* assigned check DFC_InjVlv_DI_NoLd */, 
   39 /* assigned check DFC_InjVlv_DI_NoLd */, 
   40 /* assigned check DFC_InjVlv_DI_ScBnk */, 
   40 /* assigned check DFC_InjVlv_DI_ScBnk */, 
   40 /* assigned check DFC_InjVlv_DI_ScBnk */, 
   40 /* assigned check DFC_InjVlv_DI_ScBnk */, 
   41 /* assigned check DFC_InjVlv_DI_ScCyl */, 
   41 /* assigned check DFC_InjVlv_DI_ScCyl */, 
   41 /* assigned check DFC_InjVlv_DI_ScCyl */, 
   41 /* assigned check DFC_InjVlv_DI_ScCyl */, 
   42 /* assigned check DFC_InjVlv_DI_ScHsLs */, 
   42 /* assigned check DFC_InjVlv_DI_ScHsLs */, 
   42 /* assigned check DFC_InjVlv_DI_ScHsLs */, 
   42 /* assigned check DFC_InjVlv_DI_ScHsLs */, 
   43 /* assigned check DFC_MfPsDiaOpenLoad1 */, 
   44 /* assigned check DFC_MfPsDiaScHiS1 */, 
   45 /* assigned check DFC_MfPsDiaScHiSLowS1 */, 
   46 /* assigned check DFC_MfPsDiaScLowS1 */, 
   47 /* assigned check DFC_APPKD */, 
   49 /* assigned check DFC_AirCClntPPerSRCMax */, 
   50 /* assigned check DFC_AirCClntPPerSRCMin */, 
   51 /* assigned check DFC_AirCClntPdcycSRCMax */, 
   52 /* assigned check DFC_AirCClntPdcycSRCMin */, 
   53 /* assigned check DFC_AirCSwtNpl */, 
   54 /* assigned check DFC_AirCSwtSig */, 
   57 /* assigned check DFC_BrkBstPCANSigErr */, 
   59 /* assigned check DFC_BrkBstPImpsErr */, 
   58 /* assigned check DFC_BrkBstPSRCMax */, 
   58 /* assigned check DFC_BrkBstPSRCMin */, 
   60 /* assigned check DFC_BrkBstPSnsrMax */, 
   61 /* assigned check DFC_BrkBstPSnsrMin */, 
   62 /* assigned check DFC_BrkSRCMax */, 
   63 /* assigned check DFC_BrkSRCMin */, 
   66 /* assigned check DFC_ClthEPBNpl */, 
   64 /* assigned check DFC_ClthEPBSensErr */, 
   65 /* assigned check DFC_ClthErr */, 
   67 /* assigned check DFC_ClthSig */, 
   68 /* assigned check DFC_CrCMnSwtPlaus */, 
   69 /* assigned check DFC_CrCPanPlaus */, 
   70 /* assigned check DFC_CrCPanSig */, 
   71 /* assigned check DFC_HLSDemOvhtEngLim */, 
   73 /* assigned check DFC_OilPCtlOL */, 
   74 /* assigned check DFC_OilPCtlOT */, 
   75 /* assigned check DFC_OilPCtlSCB */, 
   76 /* assigned check DFC_OilPCtlSCG */, 
   55 /* assigned check DFC_PIntkVUsRawSigRngHi */, 
   56 /* assigned check DFC_PIntkVUsRawSigRngLo */, 
   55 /* assigned check DFC_PIntkVUsSRCMax */, 
   56 /* assigned check DFC_PIntkVUsSRCMin */, 
   55 /* assigned check DFC_PIntkVUsSigErr */, 
   77 /* assigned check DFC_SCtPmp2SCG */, 
   72 /* assigned check DFC_SigLAS */, 
   78 /* assigned check DFC_SigTAS */, 
   48 /* assigned check DFC_SyncAPP */, 
   79 /* assigned check DFC_VehVComAcc */, 
   80 /* assigned check DFC_VehVLowVltg1 */, 
   81 /* assigned check DFC_VehVLowVltg2 */, 
   82 /* assigned check DFC_VehVMax */, 
   83 /* assigned check DFC_VehVRng1 */, 
   84 /* assigned check DFC_VehVRng2 */, 
   85 /* assigned check DFC_VehVSig1 */, 
   86 /* assigned check DFC_VehVSig2 */, 
   87 /* assigned check DFC_GbxNPosPlausPull */, 
   247 /* assigned check DFC_AirCClgDemSig */, 
   248 /* assigned check DFC_AirCVentLdSig */, 
   249 /* assigned check DFC_BrkWhlIncErr */, 
   250 /* assigned check DFC_BrkWhlSensErr */, 
   251 /* assigned check DFC_BusDiagBusOffNodeA */, 
   253 /* assigned check DFC_ClthPNSigLoc */, 
   252 /* assigned check DFC_ClthPNSigNpl */, 
   254 /* assigned check DFC_ComAC08FWKRtdTO */, 
   255 /* assigned check DFC_ComACSensTO */, 
   256 /* assigned check DFC_ComBCM102TO */, 
   257 /* assigned check DFC_ComDIA01TO */, 
   258 /* assigned check DFC_ComESP07TO */, 
   259 /* assigned check DFC_ComFA02TO */, 
   260 /* assigned check DFC_ComHoodOpnNpl */, 
   261 /* assigned check DFC_ComILMF1TO */, 
   262 /* assigned check DFC_ComLSMTO */, 
   263 /* assigned check DFC_ComLght1BCM101TO */, 
   264 /* assigned check DFC_ComNoComCANA */, 
   265 /* assigned check DFC_ComNoComCANB */, 
   266 /* assigned check DFC_ComNoComCANC */, 
   267 /* assigned check DFC_ComNoComCAND */, 
   268 /* assigned check DFC_ComPRKA01TO */, 
   269 /* assigned check DFC_ComQSP01TO */, 
   270 /* assigned check DFC_ComSCU01TO */, 
   271 /* assigned check DFC_ComTSGBT1TO */, 
   272 /* assigned check DFC_ComTSGFT1TO */, 
   273 /* assigned check DFC_ComTSGHL1TO */, 
   274 /* assigned check DFC_ComTSGHR1TO */, 
   275 /* assigned check DFC_DfftlTrqLimDesSig */, 
   281 /* assigned check DFC_GbxGearLvr */, 
   282 /* assigned check DFC_GbxLimp */, 
   276 /* assigned check DFC_GbxNPosPlausHi */, 
   277 /* assigned check DFC_GbxNPosPlausLo */, 
   278 /* assigned check DFC_GbxNPosPlausOvrRun */, 
   279 /* assigned check DFC_GbxNPosSRCMax */, 
   280 /* assigned check DFC_GbxNPosSRCMin */, 
   283 /* assigned check DFC_GbxNTrbn */, 
   284 /* assigned check DFC_GbxPTTraTypePlaus */, 
   285 /* assigned check DFC_GbxTrqRatSig */, 
   286 /* assigned check DFC_PEnvCcMax */, 
   286 /* assigned check DFC_PEnvCcMin */, 
   286 /* assigned check DFC_PEnvRngChkMax */, 
   286 /* assigned check DFC_PEnvRngChkMin */, 
   286 /* assigned check DFC_PEnvSnsrPlaus */, 
   287 /* assigned check DFC_StbIntvDCSNpl */, 
   288 /* assigned check DFC_StbIntvTCSNpl */, 
   289 /* assigned check DFC_StrgSensPerm */, 
   290 /* assigned check DFC_StrgSensTmp */, 
   291 /* assigned check DFC_StrgWhl */, 
   292 /* assigned check DFC_StrgWhlADS */, 
   294 /* assigned check DFC_UEGOHeatrPsS1B1Max */, 
   295 /* assigned check DFC_UEGOHeatrPsS1B1Min */, 
   293 /* assigned check DFC_UEGOHeatrPsS1B1Sig */, 
   296 /* assigned check DFC_VehVWhlLoVltg */, 
   297 /* assigned check DFC_VehVWhlSig */, 
   298 /* assigned check DFC_KnDetSens1PortAMax */, 
   298 /* assigned check DFC_KnDetSens1PortAMin */, 
   298 /* assigned check DFC_KnDetSens1PortBMax */, 
   298 /* assigned check DFC_KnDetSens1PortBMin */, 
};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END


#if ((DSM_CONF_DEB_MUL_DRIVING_CYCLES > 0) && (DDRC_CT_MULCYCL_DEB_TOT > 0))
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__START
/* Table maps from dfc to optional envram ddrc counter,
 * table returns index in DSM_ctPreDebEnvram[] / DSM_ctPreDebSmEnvram[] or DSM_NO_MULCYCLE_DEB */
const uint16 DSM_idxDebEnvram [] = 
{
     DSM_NO_MULCYCLE_DEB, /* DFC_Unused */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIBrkErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIBrkNPL */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIDevBrkMxNeg */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIDevBrkMxPos */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIIrvShOffDoorErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIIrvShOffMaxErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIIrvShOffSigErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCISensErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIWrongCoded */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIWrongCodedSIG */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIaDesMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIaDesMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCIaDesSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkESP */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkQBitDrvBrk */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComAC01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComACC01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComACC01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComACC01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComAIRBG01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComAIRBG01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComAIRBG01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComAIRBG02DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComBEM01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComBEM01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComBEM01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComCHRSM01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComCHRSM01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComCHRSM01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComDIA01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComDSP01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComDSP02DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComEINH01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComEPB01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComEPB01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComEPB01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP02CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP02CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP02DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP03CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP03CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP03DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP05CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP05CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP05DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComFLS01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX02CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX02CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX02DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX03CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX03CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX03DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGBX04DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGW05DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComGW11DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComKSY02DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLH01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLH01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLS01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLS01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLS01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLWI01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLWI01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLWI01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSCU01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSCU01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSCU01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSTH01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSTIGN01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSTIGN01CS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSTIGN01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTRLR01CNT */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTRLR01DLC */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlDsplHighLine */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPAAGTrlrDef */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPACCFrmErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPBrkSwtErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPBrkTemp */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPECDAAG */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPECDErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPECDILM */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPECDNoAvl */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPESPErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlPStopLDef */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlvDsplErrPat */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCtlvDsplNotPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_EEMAltPwrSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTInac */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_EscPEleclErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_EscPPPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_EscPSwtPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_GEVlvPhaPsOpenLoadIntkB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_GEVlvPhaPsShoToBattIntkB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_GEVlvPhaPsShoToGndIntkB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosFrqErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosPlausActv */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosPlausAg */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosPlausVltg */
     DSM_NO_MULCYCLE_DEB, /* DFC_LLimSTSReq */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrCAN */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrRat */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrScb */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrScg */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrTiLvl */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrTiLvlSRC */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrTiT */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_SnsrTiTSRC */
     DSM_NO_MULCYCLE_DEB, /* DFC_PEnvSigRngMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PEnvSigRngMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPOvrTemp */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_PTGbxTraMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PTGbxTraMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_StmFault */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtCtOffPth */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtCtOffPth2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtCtlErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtFault */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtOL2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtSCB2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrtSCG2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_T50OL */
     DSM_NO_MULCYCLE_DEB, /* DFC_UBmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_UBmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_VMSICANTOut */
     DSM_NO_MULCYCLE_DEB, /* DFC_VMSIDCSFuncNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_VMSIDCSPhysNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVSens */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_BenchErr_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_BenchErr_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_DevIdentErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_DevSpiErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineOl_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineOl_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineOl_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineOl_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScb_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScb_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScb_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScb_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScg_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScg_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScg_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_IgnClPs_LineScg_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_T50RetOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_T50RetSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_T50SCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOASICS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOOLIPES1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOSCBS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOSCGS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOSPIS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOSnsrS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprOvrTemp */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprRedTrqOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprRedTrqOvrTemp */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprRedTrqSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprRedTrqSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCCmprSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_AltIODef */
     DSM_NO_MULCYCLE_DEB, /* DFC_AltIOOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_AltIOOvrTemp */
     DSM_NO_MULCYCLE_DEB, /* DFC_AltIOSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_AltIOSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_BattUSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_BattUSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkESPSysErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_DevLibBattUHi */
     DSM_NO_MULCYCLE_DEB, /* DFC_DevLibBattULo */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOL_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOL_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOL_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOL_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOT_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOT_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOT_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpOT_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCB_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCB_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCB_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCB_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCG_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCG_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCG_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EMDmpSCG_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_FanPWMOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_FanPWMOvrTemp */
     DSM_NO_MULCYCLE_DEB, /* DFC_FanPWMSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_FanPWMSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_SCtPmp2OL */
     DSM_NO_MULCYCLE_DEB, /* DFC_SCtPmp2OvrTemp */
     DSM_NO_MULCYCLE_DEB, /* DFC_SCtPmp2SCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_SRCHighAPP1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SRCHighAPP2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SRCLowAPP1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SRCLowAPP2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentCntrErrAPP1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentCntrErrAPP2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentCrcErrAPP1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentCrcErrAPP2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentInvErrAPP1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentInvErrAPP2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentSigErrAPP1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentSigErrAPP2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentSigRcvErrAPP1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_SentSigRcvErrAPP2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_T50SCBNoCAN */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVInit1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVInit2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_NoLd_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_NoLd_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_NoLd_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_NoLd_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScBnk_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScBnk_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScBnk_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScBnk_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScCyl_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScCyl_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScCyl_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScCyl_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScHsLs_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScHsLs_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScHsLs_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_InjVlv_DI_ScHsLs_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MfPsDiaOpenLoad1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MfPsDiaScHiS1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MfPsDiaScHiSLowS1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MfPsDiaScLowS1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_APPKD */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCClntPPerSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCClntPPerSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCClntPdcycSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCClntPdcycSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCSwtNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCSwtSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkBstPCANSigErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkBstPImpsErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkBstPSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkBstPSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkBstPSnsrMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkBstPSnsrMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthEPBNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthEPBSensErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCMnSwtPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCPanPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_CrCPanSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_HLSDemOvhtEngLim */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPCtlOL */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPCtlOT */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPCtlSCB */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPCtlSCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_PIntkVUsRawSigRngHi */
     DSM_NO_MULCYCLE_DEB, /* DFC_PIntkVUsRawSigRngLo */
     DSM_NO_MULCYCLE_DEB, /* DFC_PIntkVUsSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PIntkVUsSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_PIntkVUsSigErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_SCtPmp2SCG */
     DSM_NO_MULCYCLE_DEB, /* DFC_SigLAS */
     DSM_NO_MULCYCLE_DEB, /* DFC_SigTAS */
     DSM_NO_MULCYCLE_DEB, /* DFC_SyncAPP */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVComAcc */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVLowVltg1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVLowVltg2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVRng1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVRng2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVSig1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVSig2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosPlausPull */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCClgDemSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirCVentLdSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkWhlIncErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_BrkWhlSensErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_BusDiagBusOffNodeA */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthPNSigLoc */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthPNSigNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComAC08FWKRtdTO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComACSensTO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComBCM102TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComDIA01TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComESP07TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComFA02TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComHoodOpnNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComILMF1TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLSMTO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComLght1BCM101TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComNoComCANA */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComNoComCANB */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComNoComCANC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComNoComCAND */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComPRKA01TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComQSP01TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComSCU01TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTSGBT1TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTSGFT1TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTSGHL1TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTSGHR1TO */
     DSM_NO_MULCYCLE_DEB, /* DFC_DfftlTrqLimDesSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxGearLvr */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxLimp */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosPlausHi */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosPlausLo */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosPlausOvrRun */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNPosSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxNTrbn */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxPTTraTypePlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_GbxTrqRatSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_PEnvCcMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PEnvCcMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_PEnvRngChkMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PEnvRngChkMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_PEnvSnsrPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_StbIntvDCSNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_StbIntvTCSNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrgSensPerm */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrgSensTmp */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrgWhl */
     DSM_NO_MULCYCLE_DEB, /* DFC_StrgWhlADS */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOHeatrPsS1B1Max */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOHeatrPsS1B1Min */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOHeatrPsS1B1Sig */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVWhlLoVltg */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVWhlSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_KnDetSens1PortAMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_KnDetSens1PortAMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_KnDetSens1PortBMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_KnDetSens1PortBMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCINotPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_ACCISigErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_APPDiaDrft */
     DSM_NO_MULCYCLE_DEB, /* DFC_Airbg */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirbgCrCtlDisbl */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirbgFCO */
     DSM_NO_MULCYCLE_DEB, /* DFC_AirbgWrngCod */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthNplClsd */
     DSM_NO_MULCYCLE_DEB, /* DFC_ClthNplOpn */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutAC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutACC */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutAIRBG */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutAWD */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutBEM */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutBMS */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutBRK */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutCCTL */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutCCU */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutDSP */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutEPB */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutESCU */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutGBX */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutGW */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutIGN */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutLVL */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutNOX1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutNOX2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutPWR */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutRES19 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutRES23 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutSCU */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutTRBCH1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ComTOutTRBCH2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_LLRHmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LLRHmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_LLRHnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_LLRKHmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LLRKHmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_LLRKHnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_4 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_5 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_6 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PSPErr_7 */
     DSM_NO_MULCYCLE_DEB, /* DFC_PTGbxTraNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_UegoDummy */
     DSM_NO_MULCYCLE_DEB, /* DFC_CAN_E_TIMEOUT */
     DSM_NO_MULCYCLE_DEB, /* DFC_COMM_E_NET_START_IND_CHANNEL_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_COMM_E_NET_START_IND_CHANNEL_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_COMM_E_NET_START_IND_CHANNEL_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_RBA_IOEXTLIB_KEEPALIVE_DRV */
     DSM_NO_MULCYCLE_DEB, /* DFC_RBA_IOEXTLIB_KEEPALIVE_INI */
     DSM_NO_MULCYCLE_DEB, /* DFC_rba_IoSigRtc_StopCounter */
     DSM_NO_MULCYCLE_DEB, /* DFC_rba_MultiStackTrace_Threshold */
     DSM_NO_MULCYCLE_DEB, /* DFC_BSWM_E_INTRPTQUEUE_FULL */
     DSM_NO_MULCYCLE_DEB, /* DFC_rba_MRly_Diag_Stk_Event */
     DSM_NO_MULCYCLE_DEB, /* DFC_rba_SyC_IrrSwOffTrigEngRun_Event */
     DSM_NO_MULCYCLE_DEB, /* DFC_BasSvrAppl_CodNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_BattUPwrFail */
     DSM_NO_MULCYCLE_DEB, /* DFC_CEngDsTColdStrtMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_CEngDsTColdStrtMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_CEngDsTPlausLSC */
     DSM_NO_MULCYCLE_DEB, /* DFC_CEngDsTPlausSTC */
     DSM_NO_MULCYCLE_DEB, /* DFC_CEngDsTSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_CEngDsTSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_CEngDsTSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_CoVehProdMode */
     DSM_NO_MULCYCLE_DEB, /* DFC_CoVehRollrMode */
     DSM_NO_MULCYCLE_DEB, /* DFC_CoVehTransptMode */
     DSM_NO_MULCYCLE_DEB, /* DFC_CtT */
     DSM_NO_MULCYCLE_DEB, /* DFC_DKRSA */
     DSM_NO_MULCYCLE_DEB, /* DFC_DKVSmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_DKnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVRmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVRmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVRnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVRsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVSsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSKVnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSLmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_DSUmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_Dummy */
     DSM_NO_MULCYCLE_DEB, /* DFC_EGFEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_EGFEmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_EGSDUS2B1RtlPT1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_EGSDUS2B1TarLean */
     DSM_NO_MULCYCLE_DEB, /* DFC_EGSDUS2B1TarRich */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETAKHLmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETAKHTmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSEmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSFmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSFmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSFsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSNPWmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSNPWmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSNPWsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSPLnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_ETHSTPLnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTDef */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTMBCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTMBCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTPRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_EnvTPRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_EpmCaSI1ErrSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_EpmCaSI1NoSigMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_EpmCaSI1NoSigMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_EpmCaSI1OfsErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_EpmCrSDGI */
     DSM_NO_MULCYCLE_DEB, /* DFC_EpmCrSErrSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_EpmCrSNoSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_FAPAFG */
     DSM_NO_MULCYCLE_DEB, /* DFC_FRAmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_FRAmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_FTDLAmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_FTDLAmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_GEVlvLockPinDiagIntkB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_GEVlvPhaCsersIntkB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_GEVlvPhaSlowIntkB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_GEVlvPhaTargIntkB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_HDRKHmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HDRKHmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_HDRPLmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HDRPLmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_HDRmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HDRmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1ElecMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1ElecMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1ElecNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1ElecSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1HtgNpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1HtrPsMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1HtrPsMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1HtrPsSig */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1TarLean */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEGOS2B1TarRich */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEV00max */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEV01max */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEV02max */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEV03max */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEVE0max */
     DSM_NO_MULCYCLE_DEB, /* DFC_HEVE1max */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFM1Emax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFM1Emin */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFM1Esig */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFMEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFMRmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFMRmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFMRnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFMRsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFMVmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_HFMmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_IntkAirTIntkMnfldHSCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_IntkAirTIntkMnfldImps */
     DSM_NO_MULCYCLE_DEB, /* DFC_IntkAirTIntkMnfldPRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_IntkAirTIntkMnfldPRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_IntkAirTIntkMnfldSRCMax */
     DSM_NO_MULCYCLE_DEB, /* DFC_IntkAirTIntkMnfldSRCMin */
     DSM_NO_MULCYCLE_DEB, /* DFC_KS1max */
     DSM_NO_MULCYCLE_DEB, /* DFC_KS1min */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKEmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKEsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKOmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKOnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKOsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKPmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKPmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_LBKnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_LDRRmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LDRRmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_LMmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_LSVVnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_LamDynDiagS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MD */
     DSM_NO_MULCYCLE_DEB, /* DFC_MDBmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_MDCyl_0 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MDCyl_1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MDCyl_2 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MDCyl_3 */
     DSM_NO_MULCYCLE_DEB, /* DFC_MDFC */
     DSM_NO_MULCYCLE_DEB, /* DFC_MTREmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_MTREmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_MTREsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_MfPsOpenLoad */
     DSM_NO_MULCYCLE_DEB, /* DFC_MfPsShCirBattLowSide */
     DSM_NO_MULCYCLE_DEB, /* DFC_MfPsShCirGndLowSide */
     DSM_NO_MULCYCLE_DEB, /* DFC_MoCComErrCnt */
     DSM_NO_MULCYCLE_DEB, /* DFC_MoCComSPI */
     DSM_NO_MULCYCLE_DEB, /* DFC_NWSEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_NWSmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ORAmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_ORAmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_LvlSnsrInin */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_LvlSnsrNoVal */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_TSnsrInin */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilCmbdSen_TSnsrNoVal */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPSwtHPErr */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPSwtHPNoPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPSwtHPNotReq */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPSwtLPErrNoPress */
     DSM_NO_MULCYCLE_DEB, /* DFC_OilPSwtLPNoPlaus */
     DSM_NO_MULCYCLE_DEB, /* DFC_PLLSUmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PLLSUmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_PLLSUnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_PLLSUsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_PUmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVD1max */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVDEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVDEmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVDRmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVDRmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVDRnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVDRsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_PVDmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_STHDRmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_TANKLnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_TESmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_TESmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_TEVEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_TEVEmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_TEVEsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_TMmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_TWCDPriCatB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvClsdPosnFirstOffsLrnImpoB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvClsdPosnOffsLrnImpoB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvClsdPosnOffsLrnMaxB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvClsdPosnOffsLrnMinB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvCtrlDeB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvDycB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvIceDetdClsdDirB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvIceDetdOpenDirB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvLimpAirPosnMaxAbsltDriftB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvLimpAirPosnMaxB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvLimpAirPosnMaxRelDriftB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvLimpAirPosnMinB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvOpenLoadB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvOpenSprgB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvOpenSprgSprdB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvOverTB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvRetSprgB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvRetSprgSprdB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvSens1MaxB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvSens1NplB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvSens2MaxB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvSens2MinB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvSens2NplB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvShoCircB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrVlvSpiErrB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_ThrvlvSens1MinB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChCtrlDeB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChDycB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChOpenLoadB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChOverTB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChPrmntFirstOffsLrnMaxB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChPrmntFirstOffsLrnMinB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChPrmntOffsLrnMaxB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChPrmntOffsLrnMinB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChSens1MaxB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChSens1MinB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChShoCircB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_TrbChSpiErrB1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOHeatrCtlS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UEGOSnsrMntdS1B1 */
     DSM_NO_MULCYCLE_DEB, /* DFC_UVSEmax */
     DSM_NO_MULCYCLE_DEB, /* DFC_UVSEmin */
     DSM_NO_MULCYCLE_DEB, /* DFC_UVSEsig */
     DSM_NO_MULCYCLE_DEB, /* DFC_VARnpl */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVInit */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVLowVltg */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVRng */
     DSM_NO_MULCYCLE_DEB, /* DFC_VehVSig */
};
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__END
#endif

#if (DDRC_CT_ARTIME_DEB > 0)&& (0)
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
/* Table maps from dfc with ArTime debouncing to corresponding parameter set. */
const uint16 DSM_idxParamSetArTime [] = 
{
};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END
#endif

#if (DDRC_CT_ARCOUNTER_DEB > 0)&& (0)
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
/* Table maps from dfc with ArCounter debouncing to corresponding parameter set. */
const uint16 DSM_idxParamSetArCounter [] = 
{
    DEM_DEBPARAM_IDX_CAN_E_TIMEOUT,
    DEM_DEBPARAM_IDX_COMM_E_NET_START_IND_CHANNEL_0,
    DEM_DEBPARAM_IDX_COMM_E_NET_START_IND_CHANNEL_1,
    DEM_DEBPARAM_IDX_COMM_E_NET_START_IND_CHANNEL_2,
    DEM_DEBPARAM_IDX_RBA_IOEXTLIB_KEEPALIVE_DRV,
    DEM_DEBPARAM_IDX_RBA_IOEXTLIB_KEEPALIVE_INI,
    DEM_DEBPARAM_IDX_RBA_IOSIGRTC_STOPCOUNTER,
    DEM_DEBPARAM_IDX_RBA_MULTISTACKTRACE_THRESHOLD,
};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END
#endif

#if (DDRC_CT_ARCTRBASECLASS_DEB > 0)&& (0)
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
/* Table maps from dfc with ArCtrBaseClass debouncing to corresponding parameter set. */
const uint16 DSM_idxParamSetArCtrBaseClass [] = 
{
};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END
#endif

#if (DDRC_CT_ARCTRBASECLASS_DEB > 0)
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
/* Table maps from dfc with ArCtrBaseClass debouncing to the corresponding calibration class */
const uint16 DSM_idxCalibArCtrBaseClass [] = 
{
};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END
#endif

#if (DDRC_CT_ARMONINTERNAL_DEB > 0)&& (0)
__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
/* Table maps from dfc with ArMonInternal debouncing to corresponding parameter set. */
const uint16 DSM_idxParamSetArMonInternal [] = 
{
    DEM_DEBPARAM_IDX_BSWM_E_INTRPTQUEUE_FULL,
    DEM_DEBPARAM_IDX_RBA_MRLY_DIAG_STK_EVENT,
    DEM_DEBPARAM_IDX_RBA_SYC_IRRSWOFFTRIGENGRUN_EVENT,
};
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END
#endif

#if (DDRC_CT_ARMONINTERNAL_DEB > 0)
/* Table maps from dfc with ArMonInternal debouncing to FdcCallback */
Std_ReturnType(*const DDRC_GetFdcArMonIntEvtFunc[])(sint8* faultDetCtr) = 
{
NULL_PTR, /* FdcCallback of  DFC_BSWM_E_INTRPTQUEUE_FULL */ 
NULL_PTR, /* FdcCallback of  DFC_rba_MRly_Diag_Stk_Event */ 
NULL_PTR, /* FdcCallback of  DFC_rba_SyC_IrrSwOffTrigEngRun_Event */ 
};
#endif

