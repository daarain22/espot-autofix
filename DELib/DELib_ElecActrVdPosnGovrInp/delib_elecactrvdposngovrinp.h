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

#ifndef DELIB_ELECACTRVDPOSGOVRINP_INF_H_
#define DELIB_ELECACTRVDPOSGOVRINP_INF_H_

/*
#include "common.h"
#include "srv_ascetservices.h"
#include "dsm_ascetservices.h"
#include "srvb.h"
#include "srvx.h"
#include "ats.h"
#include "eep.h"
#include "reset.h"
#include "coeng.h"
#include "syc.h"
#include "hesrv.h"
#include "pwm.h"
#include "devlib.h"
#include "dedia.h"
#include "dio.h"
#include "dsm.h"
#include "ddrc_prot.h"
#include "dsmrdy_prot.h"
#include "pmd.h"
#include "delib_elecactr_auto.h"
#include "elecactr.h"
#include "delib_elecactr_dat.h"
#include "delib_elecactrgovrlib_dat.h" */
#if (COL_ELECACTR_FEAT == 1)
/******************************Common message structure for Posgo1 and Posgov2********************/
/********************************All the variables are written only in GovInp and used in Govr***/
typedef struct
{

    SrvX_PWinParam_t PParam; /* P-paramter structure                                       */
    SrvX_IWinParam_t IParam; /* I-parameter structure                                      */
    SrvX_DT1Param_t DParam; /* D-paramter structure                                       */
    //sint16     rActr2msg; --> /*not used */
    sint16 rFrc2msg;
    sint16 rHystmsg; /*message for hysterisis compensation*/
    sint16 rOutDMax; /* Maximum limit of the DT1 governor  */
    sint16 rAct2msg; /*tbc*/
    //sint16     rFrcmsg; /*not used */
    sint16 rPreCtrlVal; /* Pre control value for governor with friction compensation */
    //sint16     drGovActr; /**/
    sint16 rGovMaxmsg;
    sint16 rGovMinmsg;
    uint8 stErr;
    bool dirRlsFunc;/*have to be removed*/
	#if (COL_RLSFUNC_FEAT == 1)
    sint16 rGovActrRls;
    #endif

}ActrLib_VDPOSGOV2_msg;

typedef struct
{
    DELib_ElecActr_PosGovCal_t const *posGovCal;
    DELib_ElecActr_PosGovPar1Cal_t const *PosGovPar1Cal;
    DELib_ElecActr_PosGovPar2Cal_t const *PosGovPar2Cal;
#if(COL_HBR_FEAT)
    DELib_ElecActr_HbrCal_t const *HbrCal;
    DiaActr_ElecHBrdgDiagSigClass_t *Hbrg;
#endif
    DELib_ElecActr_SensCal_t const *sensCal;

#if (COL_RLSFUNC_FEAT == 1)
    DELib_ElecActr_RlsFuncCal_t const *RlsFuncCal;
    const sint16 *rMaxMoveRls_CUR;
#endif
#if (COL_LRNFRCENA_FEAT == 1)
    DELib_ElecActr_LrnFrcCal_t const *LrnFrcCal;
    const sint16 *facLrnFrcDiff_CUR;
    const sint16 *rFrc_MAP;
    const sint16 *facLrnFrcCorr_MAP;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    DELib_ElecActr_TempModelCal_t const *TempModelCal;
#endif
#if ((COL_PREDESVALRMP_FEAT) == 1)
    DELib_ElecActr_DesValRmpPreCal_t const *DesValRmpPreCal;
#endif
#if(COL_HYSTCOMP_FEAT == 1)
    DELIB_HYSTCOMP2_IMPL *HystComp2stat;
    DELIB_HYSTCOMP2MSG_IMPL Hystcomp2msg;
#endif
    DSM_FIdType govOn;
    DSM_FIdType cldstrt;
    DSM_FIdType frzVal;
    DSM_FIdType rplVal;
    DSM_FIdType FIdActrOff;
    DSM_FIdType sspMon;
    DSM_DFCType srcMin;
    DSM_DFCType srcMax;
    DSM_DFCType jamVlvOpn;
    DSM_DFCType jamVlvClsd;
	DSM_FIdType FId_RelFuncActv;
#if(COL_PDSBCCOMP_FEAT == 1)
	DSM_FIdType FId_pDsbcInvld;
#endif
    DSM_DSQType sens;
    uint32 stMon;
    uint32 *stMon2msg;
    uint16 *stIniImsg;
    uint32 stMon3msg;
    uint32 CJ230MSLOC;
    uint32 CJ945MSLOC;
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
	#if (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint32 *stMSErr;
	#endif // COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint64 *dHtArmtrIntState;
#endif
    const sint16 *iEff_CUR;
    const sint16 *rFrc_CUR;
    const sint16 *rGovMax_MAP;
    const sint16 *rGovActrRlsMax_CUR;
#if (COL_HYSTCOMP_FEAT == 1)
    const sint16 *rFrcSmlSig_CUR;
#endif
    const sint16 *Kp_MAP;
    const sint16 *Ki_MAP;
    const sint16 *Kd_MAP;
	const sint16 *Kp_CUR;
    const sint16 *Ki_CUR;
    const sint16 *Kd_CUR;
    const sint16 *facFrcCorr_MAP;
    //const sint16 *facKp_CUR;
#if(COL_PDSBCCOMP_FEAT == 1)
    const sint16 *facKp2_CUR;
#endif
   	const sint16 *facKpUp_CUR;
	const sint16 *facKpDwn_CUR;
	const sint16 *facKiUp_CUR;
	const sint16 *facKiDwn_CUR;
	const sint16 *facKdUp_CUR;
	const sint16 *facKdDwn_CUR;
    const sint16 *rGovDvtLimI_CUR;
	sint16 *rGovIn;
	sint16 *rCurIn;
    sint16 pDsbcmsg;
#if(COL_PDSBCCOMP_FEAT == 1)
    sint16 dpDsbcmsg;
#endif
    sint16 *rActmsg;
    sint16 *rActrmsg;
    sint16 *rGovDvtmsg;
    sint16 *rHWE;
    sint16 *rActInvmsg;
    sint16 *drActmsg;
    sint16 rDesVal;
    sint16 uRawmsg;
    sint16 rSensmsg;
    sint16 *rGovDesVal;
    sint16 *rGovDesValInv;
    sint16 BattU_facCor_loc;
    sint16 rGovMaxmsg;
    sint16 rGovMinmsg;
    sint16 xVal;
    sint16 rActrLimMsg;

    sint16 *rDesValFlt;
    sint16 *rActsignmsg;

#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint16 uBattU;
    sint16 dHtArmtrHsng;
    sint16 tEnvT;

    sint16 *tArmtr;
    sint16 tArmtrInit;
    const sint16 *tiBckEMFConst_CUR;
    const sint16 *gArmtr_CUR;
	const sint16 *rGovMaxLrn_CUR;
	const sint16 *rGovMinLrn_CUR;
	const sint16 *trqActrThresMax_CUR;
	const sint16 *trqActrThresMin_CUR;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT == 1) || (COL_PDSBCCOMP_FEAT == 1))
	const sint16 *rGovMaxMechBnd_CUR;
	const sint16 *rGovMinMechBnd_CUR;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT == 1) && (COL_PDSBCCOMP_FEAT == 1))
	const sint16 *rGovMaxMechBnd_MAP;
	const sint16 *rGovMinMechBnd_MAP;
#endif
#if(COL_ETCACTRTST_FEAT == 1)
    uint16 stTst;
#endif
#if(COL_ETCACTROFSLRN_FEAT == 1)
    uint8 stTstrOfsLrn;
#endif
    sint16 rOutI;
    sint16 rGovActrmsg;
    sint16 *facCorFltmsg;
    sint16 *rEMFComp;
    sint16 rOutDRaw;
	sint16 rActOld;
    const sint16 *rPreCtl_MAP;
#if(COL_PDSBCCOMP_FEAT == 1)
    const sint16 *facPreCtl_CUR;
#endif

    const sint16 *rPreCtl2_MAP;

    uint8 lrn_o_p_Ats;
    uint8 stExtDemmsg; /* External demand to switch to new Governor thresholds */
    uint8 o_p_Ats;
    uint8 stADCFIDErr;
    uint8 CoEng_st_loc;
    uint8 dtyCyc_o_p_Ats;
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    uint8 *stSensmsg;
#endif
#if ((COL_PREDESVALRMP_FEAT) == 1)
    uint16 *stRmpCondSet;
    uint16 *stRmpCondRst;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    bool stTempModActv;
#endif
#if (COL_DELIB_ELECACTR_PWMIN_FEAT == 1 || COL_DELIB_ELECACTR_FMIN_FEAT == 1)
    DELib_PWMFMIn_msg PWMFMInmsg;
    DELib_PWMIn_msg PWMInmsg;
    DELib_FMIn_msg FMInmsg;
#endif
    const sint16 *trqMot_CUR;
    const sint16 *facGear_CUR;
    sint16 *trqActrmsg;
    sint16 duRawmsg;
    uint32 stMonExt;
	uint32 stMonVdSens;
	sint16			*drGovDvtmsg;
	sint16 			*drDesVal;
	sint16			*drDesValFlt;
	const sint16 *tiDesValGovFlt_MAP;

	#if(COL_ACTRTEMPMODELAVL_FEAT ==1)
	bool *stHysArmtrTemp;
	#endif
	uint8 *stVltgReqmsg;

    uint8       T15_st_loc;
    DSM_FIdType FidEngTempDef;
	DELib_ElecActr_RmpEngOffCal_t const *RmpEngOffCal;

    #if (DELIB_RQONE00425596_SC == 1)
	 bool flgEnaReiniRmpEngOff_C;
    #endif

}ActrLib_VDPOSGOV_msg;

typedef struct
{
    DevLib_TransStageState TransStageState;
    SrvX_DT1State_t DStateEMFComp;
#if (COL_RLSFUNC_FEAT == 1)
    SrvB_SWTmr100msU8_t tmrRlsWait;
#endif
    SrvB_SWTmr10msU8_t tmrSettle;
    SrvX_StateDT1Typ2_t DParamHystComp2;
    sint32  drDesValFltPT1;
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint32 tArmtrPT1State;
#endif
    sint32 facCorFltState;
    sint32 rDesValFltState;
    sint32 iEffPT1State;
    sint32 IStateFrc;
    sint32 rRmpDesVal;
    sint32 tmrDebOpn;
    sint32 tmrDebClsd;
    sint32 tmrDebShoff;
    sint32 tmrGovMaxInitI;
    uint16 tmrDflDtyCyc;
    sint32 rDesValGovFltPT1;
	sint32 rPreGovDesVal;
#if(COL_LRNFRCENA_FEAT == 1)
    sint32 rLrnFrcIntegOld;
    sint32 iFltdGovDevState;
    sint16 cntLrnFrc;
    bool stFltdGovDvtOld;
    bool stOscDetOld;
    bool stLrnFrcLimUpper;
    bool stLrnFrcLimLower;
#endif
    sint16 rGovDesValOld;
    sint16 rGovDesValOld2;
    sint16 rDesValOld;
	sint16 rPreGovDesValOld;
    sint16  rDesValFltOld;

#if (COL_RLSFUNC_FEAT == 1)
	sint32 tmrRls;
    sint16 rActStuck;
    sint16 rGovDvtRlsOld;
    sint16 rGovActrRls;
    uint8 numRlsTryAbsDrvCyc;
    uint8 numRlsTryAbs;
    uint8 numRlsTry;
    sint8 fac_dir;
	bool signal;
#endif

#if(COL_PREDESVALRMP_FEAT == 1)
    sint32 rPreGovRmpState;
    sint32 rDesValtmpOld;
    sint16 RmpDirPre;
    bool stRmpPreFF;
    bool stRmpPreFFOld;
    #endif
    uint8 cntLimI;
    uint8 cntOsc;
    uint8 numNoMove;
    bool stOscHyst;
    bool StRSCls;
    bool StRSOpn;
    bool stCldRmp;
    bool stMaxDesReachedOld;
    bool stMinDesReachedOld;
    bool  stHysDesVal;
    bool  stHysGovDvt;
    bool  stEngTemp;
	bool StGovDvtOld;
	bool stiEff;
    bool CoorIniDne;

}ActrLib_VDPOSGOV_stat;

typedef struct
{
    sint16 rLrnFrcAbs_mp;
    sint16 rFltdGovDesVal_mp;
    sint16 rLrnFrcTot_mp;
    sint16 iEffFlt_mp;
    sint16 rRmpDesVal_mp;
    sint16 pDsbc_mp;
    sint16 rAbsActr_mp;
    sint16 rLrnFrc_mp;
    sint16 rPreCtl2MapIn_mp;
    sint16 tArmtrFlt_mp;
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint16 uEffVltg_mp;
    sint16 dHtArmtr_mp;
#endif

    sint16 rPreCtlVal_mp;
    sint16 rPreCtl2HystIn_mp;
    sint16 rPreCtl2CurIn_mp;
#if (COL_RLSFUNC_FEAT == 1)
    sint16 rActStuck_mp;
	uint8 stVltgInctReqInhbmsg_mp;
#endif
    DELIB_HYSTCOMP2MP_IMPL Hystcomp2mp;
    uint8 numRlsTryAbs_mp;
    uint8 numRlsTry_mp;

    sint16 trqMot_mp;
    sint16 facGear_mp;
	sint16 facKp_mp;
	sint16 facKi_mp;
	sint16 facKd_mp;
	sint32 tiDesValGovFlt_mp;
	sint16 rDesValDvt_mp;
#if(COL_PREDESVALRMP_FEAT == 1)
	sint16 rPreGovDesVal_mp;
	sint16 rDesValtmp_mp;
	bool stRmpPreFFRstHi_mp;
	bool stRmpPreFFRstLo_mp;
#endif
}ActrLib_VDPOSGOV_mp;

#endif
#endif /* DELIB_ELECACTRVDPOSGOVRINP_INF_H_ */
