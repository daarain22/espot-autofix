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

#ifndef DELIB_ELECACTRCOORR_H_
#define DELIB_ELECACTRCOORR_H_

#if(CMBTYP_SY == CMBTYP_GS)
#include "epm.h"
#endif

#if (COL_ELECACTR_FEAT == 1)
#include "delib_glbdef_dat.h"
#include "delib_glbdef.h"


typedef struct
{
#if (COL_CLNVRFY_FEAT == 1)
    DELib_ElecActr_ClnVrfyCal_t const *ClnVrfyCal;
#if(DELIB_RQONE00458807_SC == 1)
	uint8 numClnVerifyMin_C;
	sint16 nEngClnVrfyMax_C;
	sint16 nEngClnVrfyMin_C;
	sint16 stClnVrfyOfsLrnEval_C;
#endif
#if(CMBTYP_SY == CMBTYP_DS)
    uint32 CoEOM_stOpModeAct_loc;
#endif
	sint16 EnvP_p_loc;	
	uint8 stClth;
    DSM_FIdType fid_clnvrfy;
#endif
#if (COL_MULHYSAVL_FEAT == 1)
    DELib_ElecActr_MulHysCal_t const *MulHysCal;
#endif
#if ((COL_DESVALOSCI_FEAT) == 1)
    DELib_ElecActr_DesValOsciCal_t const *DesValOsciCal;
    DSM_FIdType fid_coord1;
    uint8 PthSet_stOvrRun_loc;
#endif

    DSM_FIdType coord;
    DSM_FIdType FailSafeActvFId;
    DSM_FIdType govOn;
    DSM_FIdType fid_ini;
    #if (COL_CLNVRFY_FEAT == 1)
    DSM_DFCType SprgBrk;
    #endif
    const sint16 *rDesActr_CUR;
    const sint16 *rDesActrATS_CUR;
    const sint16 *rDesActrLrnATS_CUR;
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
	DELib_ElecActr_NoiseCal_t const *NoiseCal;
	uint8 _numArrySize;
	DELIB_GLBDEF_FIRREAD_T_IMPL *NoiseRngTestRead;
	DELIB_GLBDEF_FIR_T_IMPL *NoiseRngTestCalc;
	sint16 *uRawUnFilAry;
	sint16 *uRawAryNoiseRngTestTmp;
	sint32 *uRawUnfltdVari;
	uint8 *stNoiseTstRslt;
	DSM_DFCType PosnSensErr;
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
#if(COL_MULHYSAVL_FEAT == 1)
    const sint16 *rDesActrHyst_CUR;
    sint16 const *rDesActrHyst2CUR_CA;
#endif
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint32 *stMSErr;
#endif
    DELib_ElecActr_SensCal_t const *sensCal;
#if ((COL_POSGOVCAL_FEAT == 1) && (COL_ADCSENSCAL_FEAT == 1 || COL_SENTCAL_FEAT == 1 || COL_DELIB_ELECACTR_PWMIN_FEAT >= 1))
    DELib_ElecActr_PosGovCal_t const *PosGovCal;
#endif	
    real32 *rTransfCur;
    uint32 stMonmsg;
    uint32 stMon2msg;
	uint32 stMonVdSens;
    uint32 *stMon3msg;
    sint16 rAct;
    sint16 *rDesVal;
#if ((COL_POSGOVCAL_FEAT == 1) && (COL_ADCSENSCAL_FEAT == 1 || COL_SENTCAL_FEAT == 1 || COL_DELIB_ELECACTR_PWMIN_FEAT >= 1))
    sint16 *rDesValMin;
    sint16 *rDesValMax;
    sint16 uRelPosnOpenLrn;
    sint16 uRelPosnClsdLrn;
#endif
    sint16 rDesValByp;
    sint16 r;
    sint16 Comr;
    sint16 Epm_nEng_loc;
    sint16 EngDa_tEng_loc;
    sint16 BattU_u_loc;
    sint16 InjCtl_qSetUnBal_loc;
    uint16 *stClnVerifyReq;
	#if (COL_CLNVRFY_FEAT == 1)

	uint16           *ClnVrfyRlsCndTst; 
	bool  			 *flgDiagStrtClnVrfy ;

    uint8 stExtDemmsg; /* External demand to trigger Clean and Verify */
	#endif
    uint8 ECBVlv_stPs_loc;
#if((CMBTYP_SY == CMBTYP_DS))
    bool CoEng_flgShOffCtrlDne_loc;
#endif
    uint8 CoEng_st_loc;
    uint8 CoEng_stOld_loc;
#if (STSP_SY > 0)
    uint8 CoEng_stStopEng_loc;
#endif
#if(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    uint8 HESrv_stMSid_loc;
#endif
    uint8 *numClnVerify;
    uint8 o_p_Ats;
    uint8 lrn_o_p_Ats;
    bool AIRSYSCALCLOC;
#if(COL_ETCACTRTST_FEAT == 1)
    sint16 rTst_loc;
    uint16 stTst_loc;
#endif
#if (COL_ETCACTROFSLRN_FEAT == 1)
    sint16 rTstrOfsLrn_loc;
    uint8 stTstrOfsLrn_loc;
#endif

    uint8 T15_st_loc;


    uint32 *nrDesValCntMsg; /*for rdesval counter calculations*/
    DELib_DesValCntEEP_t *DesValCntEEP;
	uint8 Epm_stSpd_loc;
    bool *flgShOffCtrlDne;
    uint8 *stActvn;
    uint8 *stDeactvn;
#if(CMBTYP_SY == CMBTYP_DS)
    uint8 swtFlgShOffCtrlDne_C;
#endif
	uint8 *stActrROM;
}ActrLib_CO_msg;

#if ((COL_DESVALOSCI_FEAT) == 1)
typedef struct
{
    sint32 rDesValStyOld;
    sint8 stDesValStyDir;
    bool stStyDesValActvOld;
    SrvB_SWTmrS16 tmrDesValOsciPause;
    sint32 tiDesValStyDly;
    uint8 cntDesValOsci;
    sint16 rDesValStyOld1; /* without normalisation factor */
}DELib_ElecActr_DesValOsciStat_t;
#endif

#if (COL_CLNVRFY_FEAT == 1)
typedef struct
{
    SrvB_SWTmrS32 tmrClnVerifyLck;
    SrvB_SWTmrS16 tmrCleanVerify;
	sint32 tmrDebLoIdl;
	sint32 tmrClnVrfySpct;
    sint16 rActSprgStrt;
#if(COL_ETCACTRTST_FEAT == 1 )
    bool stSprgBrk;
#endif
	bool LrnSuc; /*Learning succesfull during clean verify suspect*/
    bool flgExtDemOld;
    bool flgExtDem;
	bool stExtDemOld;
	bool flgDiagStrtClnVrfyOld;
}DELib_ElecActr_ClnVrfyStat;
#endif

typedef struct
{
#if (COL_CLNVRFY_FEAT == 1)
    DELib_ElecActr_ClnVrfyStat ClnVrfyStat;
#endif
    SrvB_SWTmrS16 tmrSoftShOff;
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
	SrvB_SWTmrS16 tmrNoiseTst;
	SrvB_SWTmrS16 tmrNoiseTstTot;
	SrvB_SWTmrS16 tmrNoiseRngTestTarPosnRea;
	SrvB_SWTmrS16 tmrWaitTarPosnRea;
	sint32 tmrDebTarPosnRea;
	uint8 steepold;
	uint8 status;
#endif 
    sint32 rFailSafeRmpState; 
    sint16 RmpDirFailSafe;
	uint8 stEepWr;
    uint8 tmrIni;
    bool stFailSafeRmpTrgOld;
    bool stSoftShOff;
#if ((COL_DESVALOSCI_FEAT) == 1)
    DELib_ElecActr_DesValOsciStat_t DesValOscistat;
#endif
#if(COL_MULHYSAVL_FEAT == 1)
    uint8 idxOld;
    uint8 idx2Old;
#endif

#if (STSP_SY > 0)
	sint32 tmrDeactvnSpSt;
#endif
sint16 rDesValOld;
 uint16 rTmpSumDesVal;
 sint32 tmrDeactvnNEng;
 sint32 tmrShOffCtrlDne;
}ActrLib_CO_stat;

typedef struct
{
    sint16 rDesActr_mp;
    sint16 rDesVal_mp;
    sint16 rDesValATS_mp;
    sint16 rDesValSty_mp;
    sint16 rActSprgDiff_mp;
    
	bool flgMonXPostDrv_mp;
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
	sint16 tiWaitTarPosnRea_mp;
	sint16 tiNoiseTst_mp;
	sint16 tiNoiseTstTot_mp;
	sint16 tiNoiseRngTestTarPosnRea_mp;
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
}ActrLib_CO_mp;

#endif /*#if (COL_ELECACTR_FEAT == 1)*/

#endif /* DELIB_ELECACTRCOORR_H_ */
