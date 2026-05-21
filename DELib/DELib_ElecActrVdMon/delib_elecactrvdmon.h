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

#ifndef DELIB_ELECACTRVDMON_H_
#define DELIB_ELECACTRVDMON_H_


#if (COL_ELECACTR_FEAT == 1)



#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
typedef struct
{
    sint16  tArmtrOff_s16;
    sint16  tHsngOff_s16;
} DELib_TempModelEEP_t;
#endif




typedef struct
{
#if (COL_GOVDVTMONCAL_FEAT == 1)
    DELib_ElecActr_GovDvtMonCal_t const *govDvtMonCal;
#endif
    DELib_ElecActr_PosGovCal_t const *posGovCal;
    DELib_ElecActr_SensCal_t const *sensCal;
#if ((COL_DIGCAL_FEAT) == 1)
    DELib_ElecActr_DigCal_t const *digCal;
#endif
#if(COL_HBR_FEAT)
    DELib_ElecActr_HbrCal_t const *Hbrcal;
    DiaActr_ElecHBrdgDiagSigPrmClass_t const *HbrDiacal;
    Hbr_Signal_t sig_O_P_HBR;
	DSM_FIdType FIdPsDiag;
	uint8 T15_st_loc;
	uint8 stActvn;
	uint8 stDeactvn;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    DELib_ElecActr_TempModelCal_t const *TempModelCal;
	DSM_DFCType TempMdlEEPErr;
    DSM_FIdType FidTempMdlEEPErr;
	uint8 *stEepWr;
#endif
#if(COL_CJ945CAL_FEAT)
    Pwmout_signal_t sig_O_P_CJ945;
	DiaActr_DiagSigClass_t	*psDiag;
	DiaActr_SigPrmClass_t const *pwmPsDiagCal; /* paramater for psdiag functions */
	uint32 *stErrInfo;
#endif
    DSM_FIdType sspMon;
#if (COL_GOVDVTMONCAL_FEAT == 1)
    DSM_FIdType govOn;
#endif
    DSM_FIdType frzVal;
#if (COL_GOVDVTMONCAL_FEAT == 1)
    DSM_FIdType govOnCld;
    DSM_FIdType cldstrt;
	#if (RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
	DSM_FIdType FId_GovDvtActv;
	DSM_FIdType FId_JamVlvActv;
	DSM_DFCType DFC_govDvtMinRHU1;
	DSM_DFCType DFC_govDvtMaxRHU1;
	#endif
#endif
    DSM_FIdType QlyReduced;
    DSM_FIdType QlyInvalid;
    DSM_FIdType FidCtrlErr;
    DSM_DFCType physSrcMin;
    DSM_DFCType physSrcMax;
    DSM_DFCType stLnNpl;
    DSM_DFCType stLnSig;
    DSM_DFCType hBrgOpnLd;
    DSM_DFCType hBrgOvrCurr;
    DSM_DFCType hBrgTempOvrCurr;
    DSM_DFCType hBrgOvrTemp;
    DSM_DFCType hBrgUndrVltg;
    DSM_DFCType hBrgShCirOvrLd;
    DSM_DFCType hBrgShCirBatt1;
    DSM_DFCType hBrgShCirBatt2;
    DSM_DFCType hBrgShCirGnd1;
    DSM_DFCType hBrgShCirGnd2;
    DSM_DFCType scb;
    DSM_DFCType scg;
    DSM_DFCType ol;
    DSM_DFCType ovrTemp;
    DSM_DFCType govDvtMin;
    DSM_DFCType govDvtMax;
    DSM_DFCType jamVlvOpn;
    DSM_DFCType jamVlvClsd;
    DSM_DFCType GovDvtCld;
    DSM_DFCType CurrLim;
    #if ((COL_DIGCAL_FEAT) == 1)
    DSM_DFCType stLnGovDvt;
    #endif	
    DSM_FIdType PsErr;
    DSM_DSQType actr;
    DSM_FIdType FIdTmpErrCnt;
    DSM_DFCType FailSafeActv;
    DSM_DFCType DfcTmpErr;
    DSM_FIdType FIdActrOff;
    DSM_FIdType FIdMon;
    uint32 *stMonmsg;
    uint32 *stMonmsgExt;
    uint32 stMon2msg;
    uint32 stMon3msg;
	uint32 stMonmsgVdSens;
#if (COL_GOVDVTMONCAL_FEAT == 1)
    uint32 CoEng_tiNormal_loc;
#endif
#if ((COL_DELIB_ELECACTR_DIAGGRNDKEYCAL_FEAT) != 0)
    DELib_DGK_Msg_t               DGKDiagmsg;
    DELIB_DIAGGRDKEY_IMPL           *DGKSelf;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    const sint16 *coefHtTransfEnvHsng_MAP;
    const sint16 *coefHtTransfAirHsng_CUR;
    const sint16 *coefHtTransfClntHsng_CUR;
    const sint16 *rGovMaxTemp_CUR;
    const sint16 *facPresDsbcLim_CUR;
    const sint16 *facClgEngEnv_CUR;
    const sint16 *facCapHtHsng_CUR;
#endif
#if (COL_GOVDVTMONCAL_FEAT == 1 || COL_ELECACTRCLDSTRT_FEAT == 1)
    const sint16 *tEngCld_CUR;
#endif
#if (COL_GOVDVTMONCAL_FEAT == 1)
    const sint16 *tiAftStrtRed_CUR;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint64 *dHtArmtrIntState;
    sint16 *tArmtrInit;
    sint16 *tHsngInit;
#endif
#if ((COL_DIGCAL_FEAT) == 1)
    uint8 *cntrStLnGovDvt;
#endif
    sint16 uBattU;
    sint16 *rPsDia;
    sint16 rPs;
    uint8 *rGovDvtNrm;
    sint16 rDesVal;
#if (COL_GOVDVTMONCAL_FEAT == 1)
    sint16 *rDesValFltMon;
#endif
    sint16 *rNrm;
    sint16 uRaw;
#if (COL_GOVDVTMONCAL_FEAT == 1)
    sint16 rGovDvt;
    sint16 *rGovDvtFlt;
    sint16 rGovDesVal;
    sint16 rGovDesLimMin;
    sint16 rGovDesLimMax;
    sint16 rActSign;
#endif
    sint16 rSens;
    sint16 EnvT_t_loc;
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint16 tArmtr;
    sint16 *tHsng;
    sint16 vVehV;
    sint16 rPsFan;
    sint16 mAFSAirPerCyl;
    sint16 *dHtArmtrHsng;
    sint16 *rGovMaxTemp;
    sint16 *rGovMinTemp;
    sint16 pDsbc;
    sint16 *tEngOff;
    sint16 tEngDaEng;
    sint16 tCEngDsT;
#endif
    sint16 rAct;
    sint16 *rActTstmsg;
    const sint16 *rActTst_CUR;
    sint32 GlbDa_lTotDst;
#if(COL_ETCACTROFSLRN_FEAT == 1)
    uint16 stTstrOfsLrn;
#endif

#if(COL_ETCACTRTST_FEAT == 1)
    uint16 stTst;
    uint8 *stMonRlsEnvCond;
#endif
    uint16 SyC_tiFrst10ms_loc;
    uint16 DevLib_stPwrStgEnaCond_loc;
    uint8 *rActNrm;
    uint8 *rCmdNrm;
    uint8 *stOpnLdDia;
    uint8 o_p_Ats;
    uint8 lrn_o_p_Ats;
    uint8 stADCFIDErr;
    uint8 *stmsg;
    uint8 *stLnActr;
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    uint8 *stActrmsg;
	#if(COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint32 *stMSErr;
	#endif // COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1
#endif
    uint8 cntActrDst;
    uint8 stSycSub;
    uint8 dtyCyc_o_p_Ats;
    uint8 *stCtrl;
#if(COL_GOVDVTMONCAL_FEAT == 1)
	uint8 stObd;
    uint8 *stDFCGovDvtMinErrFlg;
    uint8 *stDFCGovDvtMaxErrFlg;
	#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
	uint8 *stGovDvtMin1;
    uint8 *stGovDvtMax1;
	const sint16 *rDvtMaxMIL_CUR;
    const sint16 *rDvtMinMIL_CUR;
	const sint16 *tiDebGovDvtMILDef_MAP;
	#endif
	uint8 *stGovDvtMin2;
    uint8 *stGovDvtMax2;	
    const sint16 *rDvtMax_CUR;
    const sint16 *rDvtMin_CUR;
    const sint16 *tiDebGovDvtDef_MAP;
    sint16 rActMsg;
#endif
#if (COL_ELECACTRCLDSTRT_FEAT == 1)	
	const sint16 			  *tiAftStrtElec_CUR;
	DELib_CldStrt_t			  const *CldStrtCal;
#endif	
#if (COL_ELECACTRATSRLS_FEAT == 1)	
	DELib_ATSCal_t    		  const *ATSCal;
	DELib_ATSParam_Struct 	  ATSParam;
	#endif
	DELib_CldStrtParam_Struct CldStrtParam;
	DSM_DSQType               dsqactr;
	#if (COL_ELECACTRATSRLS_FEAT == 1)	
#if(TECU_TMSGFMT_SC == 2)
	sint16 				*TECU_t_loc;
	uint8 				numECUTSel_C;
#else
	sint16 				TECU_t_loc;
#endif
#endif
#if DELIB_DBG_SC > 0
    uint16 swtEepDbg_C;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    bool *stTempModActv;
#endif
}ActrLib_VDMON_msg;

typedef struct
{
#if (COL_GOVDVTMONCAL_FEAT == 1)
    SrvX_DebounceState_t stGovDvtMin;
    SrvX_DebounceState_t stGovDvtMax;
	#if (COL_OBD_RHU_FEAT == 1)
	SrvX_DebounceState_t stGovDvtMinMIL;
    SrvX_DebounceState_t stGovDvtMaxMIL;
	#endif //COL_OBD_RHU_FEAT == 1
    sint32 tmrDebJamVlv;
#endif
    SrvX_DebounceState_t stGovDvtRngReac; /*Debounce parameter to check if target position is reached*/
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint64 tHsngIntState;
    SrvB_SWTmrS32 tmrstEngTempGrad;
    SrvB_SWTmrS16 tmrstTempModActv;
	sint16 Engtemp_phyval;
#endif
#if ((COL_DIGCAL_FEAT) == 1)
    SrvB_SWTmrS16 tmrStLn;
#endif
    SrvB_SWTmrS16 tmrTempErrOk;
    SrvB_SWTmrS16 tmrOpnLd;
#if(COL_HBR_FEAT == 1)
    DiaActr_ElecHBrdgDiagSigClass_t *HbrgSig;
#endif

#if (COL_GOVDVTMONCAL_FEAT == 1)
    sint16 rGovDvtZeroCrossOld;
    sint32 rDesValFltMonPT1;
#endif
    uint8 ctTempErr;
    uint8 stInitRun;
    uint8 stSyCSubOld;
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint16 tEngGradOld;
    sint16 tEngTempGrad;
    sint16 tDiffEng;
#endif

    uint8 stCycPsDiagTrigOld;
    uint8 stPermActOld;

    bool stFailSafe;
}ActrLib_VDMON_stat;

typedef struct
{
    uint16 stCJ230_mp;
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint32 dHtHsngEnv_mp;
    sint16 facClgEngEnvCrvIn_mp;
    sint16 tEngTempGrad_mp;
    sint16 tEngTempGradAbs_mp;
	sint32	dHtEnvSys_mp;
	sint32	dHtEngDaFld_mp;
	sint32	dHtExhFld_mp;
	sint32	dHtAirSys_mp;
	sint32	dHtCEngFan_mp;
	sint32	dHtHsng_mp;
#endif
    uint8 stOLXPostDrv_mp;
#if (COL_GOVDVTMONCAL_FEAT == 1)
    sint16 tColdStrt_mp;
#endif
    #if ((COL_DIGCAL_FEAT) == 1)
    sint16 tmrStLn_mp;
	#endif
}ActrLib_VDMON_mp;

#endif //colelecactr


#endif /* DELIB_ELECACTRVDMON_H_ */
