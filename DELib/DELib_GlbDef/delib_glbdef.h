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

#ifndef _DELIB_GLBDEF_H                                    /* protect multiple includes              */
#define _DELIB_GLBDEF_H                                    /* obsolete when consolidation is ready   */

/***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "cpu.h"
#include "srvb.h"
#include "srvx.h"
#include "srvf.h"
#include "dsm.h"
#include "pwm.h"
#include "ddrc_prot.h"
#include "dsmrdy_prot.h"
#include "delib_glbdef_dat.h"
#include "delib_glbdefac_dat.h"
#include "delib_elecactrddsnsrreadlib_dat.h"

#include "delib_stdactr_auto.h"
#include "delib_elecactr_auto.h"
#include "delib_stdsens_auto.h"
#if(COL_SENTCAL_FEAT ==1 || COL_SENTSENS_FEAT ==1 )
#if(ECU_GENR_SY == 6)
#include "rba_SentAdapt.h" 
#else
#include "pcsi.h"
#endif
#endif
#include "devlib.h"


/***************************************************************************************************
 * Damos generated files
 ***************************************************************************************************
 */


/***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define DELIB_TSNSR 0
#define DELIB_PSNSR 1
#define DELIB_DSNSR 2
#define DELib_Dio_GetPRFX3(Id, ext)                                           Dio_Get(Id##ext)
#define DELib_Dio_GetPRFX2(Id, ext)                                           DELib_Dio_GetPRFX3(Id, ext)
#define DELib_Dio_GetPRFX(Id, ext)                                            DELib_Dio_GetPRFX2(Id, ext)

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    #define MSERR_NO_BITPOS   0xFF
#endif

/******************************************/
/******************************************/
/******************************************/
/* Debug Information activation condition */
#define DELIB_DEBUGINFO                   0
/******************************************/
/******************************************/
/******************************************/


/********************** Defines for PWMIN **********************************************************************/
#define ACTR_PWMIN_NUMERRMAX          5
/***************************************************************************************************************/

/*--------------- Enum for SENT Error counter select----------------------------------*/
#define ACTR_SENT_CRC_E             0
#define ACTR_SENT_INVMSN_E          1
#define ACTR_SENT_DATACOUNTER_E     2
#define ACTR_SENT_FAULTCODE_E       3

/*-----------------------------------------------------------------------------*/


/**************************Defines for swtDGK_C****************************************************/
 #define DELIB_DGKALVRMN		0	/*Alive DFC remanent - If 1, alive is not reset in case of
                                    SCG disable by disablemask, if 0 alive debounce info will be reset*/
 #define DELIB_DGKWINRMN		1	/*DGK windows DFC remanent - If 1, DGK windows are not reset
                                    in case of SCG disable by disablemask, if 0 DFC reset and cleared*/
 #define DELIB_DGKSCGFRZ		2	/*SCG debounce freeze if SCG DFC is disabled. If this bit is
                                    set, then the DFC debounce will be frozen for the time until the 
									DFC is disbaled.*/
 #define DELIB_DGKENASNGWIN		3	/*Single window enabled at DGK, if bit is set. Single 
                                    windows without closing next window can be detected.*/
 #define DELIB_DGKALVNORST		4	/*If alive failure is detected, the window DFCs will only be reset, 
									if debouncing for alive is over*/


/*Defines for DGK->stBits*/
#define TEMP_DEFECT  0x01
#define FINAL_DEFECT 0x00
#define DELIB_HEALING_RAMP_DESIRED_BP     0x01   /* healing ramp is desired                      */
#define DELIB_HEALING_RAMP_ACTIVE_BP      0x02   /* healing ramp is active                       */
#define DELIB_DEFECT_RAMP_COMPLETED_BP    0x03   /* defect ramp already completed                */
#define DELIB_DEFECT_RAMP_ACTIVE_BP       0x04   /* defect ramp is active                        */
#define DELIB_FIRST_CALL_BP               0x00   /* first call of the function                   */
#define DELIB_RAMP_DIR_INFO_BITS_START    0x05   /* starting position of ramp direction info     */
#define DELIB_RAMP_DIR_INFO_LEN           0x02   /* length of ramp direction information         */
#define DELIB_RISING_RAMP                 0x01   /* ramp is rising                               */
#define DELIB_FALLING_RAMP                0x02   /* ramp is falling                              */

/**************************************************************************************************/

/***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
#if(COL_FLOAT_FEAT==1)
 
typedef struct
{
    real32 InVal;       /* sensed value                                                           */
    real32 ModVal;      /* model value                                                            */
    uint8  stSig;       /* signal status                                                          */
    uint8  stErr;       /* status of the errors                                                   */
} DELib_TransStageInput;

typedef struct
{
    real32 OldVal;      /* last valid value                                                       */
    uint8  StateVal;    /* status of the previous errors                                          */
} DELib_TransStageState;

typedef struct
{
    real32 Dfl_C;
    uint8 stSensId_C;
} DELib_TransStagePar;

typedef struct
{
    real32 Min_C;
    real32 Max_C;
} DELib_PhysRng_t;


#endif

#if (DELIB_RQONE00422998_SC == 1)
typedef struct
{
    SrvB_SWTmrS16 tmrTempErrOk;
    uint8 ctTempErr;
} DELib_TmpErr_stat;
typedef struct
{
	DSM_FIdType	FIdTmpErrCnt;
	DSM_DFCType	DFCTmpErr;
} DELib_TmpErr_msg;
typedef struct
{
	sint16	tiTempErrOk_C;
	uint8	numTempErrDef_C;
} DELib_TmpErrPar;
#endif //DELIB_RQONE00422998_SC
 /*************************************************************************************************
 *          Typedef for Hystersis compensation2
 ***************************************************************************************************/
 typedef struct
 {
    sint16 ActrElec_pDsbc;
    sint16 ActrElec_rDesVal;
    sint16 rPreCtrlVal;
    sint16 ActrElec_rGovDvt;
	sint16 ActrElec_rGovActr;
	sint16 BattU_u;
	sint16 tPreCtlTemp;
	sint16 ActrElec_drGovDvt;
	uint32 swtConf2C_loc;
 }DELIB_HYSTCOMP2MSG_IMPL;

 typedef struct
 {
   sint16 ActrElec_drFildHysDesVal_mp;
   sint16 ActrElec_rDesValHystFild_mp;
 }DELIB_HYSTCOMP2MP_IMPL;
/***************************************************************************************************/
typedef struct
{
    uint32  nrDesValCnt_u32;
}DELib_DesValCntEEP_t;

 typedef struct
 {
   SrvX_DebounceState_t     stDebDigIn;
 }DELib_DigIn_stat;
 

/********************** Half of the maximum number of DFCs for diagnostic ground keying ************************/
#define DELIB_DIAGGRDKEY_NUMERRMAX 12
/***************************************************************************************************************/
#if (COL_DELIB_ELECACTR_DIAGGRNDKEYCAL_FEAT == 1 || COL_DELIB_STDACTR_DGKCAL_FEAT == 1)

 typedef struct
 { 
    DSM_DFCType					DFCDiagGrdKeyErr;
	DSM_DFCType					scg;
	DSM_DFCType					DFCDiagGrdKey[DELIB_DIAGGRDKEY_NUMERRMAX];
	DSM_FIdType					PsErr;
	DSM_FIdType					CircErr;
	DELib_DiagGrdKey_t			const *prm;
	DELib_DiagGrdKeyWin_t		const *prmWin[DELIB_DIAGGRDKEY_NUMERRMAX];
	uint16						*stWinDiagGrdKey;
	uint8						numDiagGrdKeyWin;
	uint16						stPrevTstRslt;
    SrvB_SWTmrS32               *tmrDiagGrdKey;
	SrvB_SWTmrS32               *tmrDebDGK;
 }DELib_DGK_Msg_t;
#if(COL_OBD_RHUSTD_FEAT == 1)
  
  typedef struct
 {
   DSM_DFCType                   DFCDiagGrdKeyRHU[DELIB_DIAGGRDKEY_NUMERRMAX];
   DSM_DFCType                   DFCDiagGrdKeyErrRHU;
 }DELib_DFCSel_msg;

 #endif 
#endif

 typedef struct
{
 uint8 Aiecd_tmr;
 uint8 swtconf;
 uint8 stObd;
 uint8 stActrCtrl;
 uint8 stCtrl;
 uint8 stCtrlB2;
 uint32 stMonmsg;
 uint32 stMon2msg;
 DSM_FIdType JamVlvRHU;
 DSM_DFCType JamVlvRHU2OpnOn;
 DSM_DFCType JamVlvRHU2ClsdOn;
 DSM_DFCType GovDvtMaxRHU2;
 DSM_DFCType GovDvtMinRHU2;
 DSM_DFCType StLnSigRHU;
 DSM_FIdType GovDvtRHU;
 DSM_DFCType JamVlvRHU1OpnOn;
 DSM_DFCType JamVlvRHU1ClsdOn;
 DSM_DFCType GovDvtMaxRHU1;
 DSM_DFCType GovDvtMinRHU1;
 uint8  stGovDvtMin1;
 uint8  stGovDvtMax1;
 uint8  stDFCGovDvtMinErrFlg;
 uint8  stDFCGovDvtMaxErrFlg;
 uint8  stGovDvtMin2;
 uint8  stGovDvtMax2;
 #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
 uint32 stMSErrmsg;
 DELib_ElecActr_MSErrCal_t ActrElec_MSErrCal;
 uint32					swtConfC_loc;
 uint32					swtConf2C_loc;
 #endif
}DELIB_OBDMSG_IMPL;

typedef struct
{
 sint32 DELibtmrMonRHU;
}DELIB_OBDSTAT_IMPL;

#if(COL_SENTCAL_FEAT || COL_SENTSENS_FEAT ==1)
typedef struct
{
	DSM_DFCType 			dfcActrElecSentTyp;
	uint32 					ActrElec_numSentSnsrSlowMID1andMID3;
	uint8 					ActrElec_stSentErr;
	uint8 					T15_st_Loc;
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
	uint32					ActrElec_stMSErr;
	uint32					swtConf_C;
	DELib_ElecActr_MSErrCal_t DELib_ElecActr_MSErrCal_t;
#endif
}DELIB_SENTSLOWDATAERRORMSG_IMPL;
typedef struct
{
	DSM_DFCType 	dfcActrElecSentCom;
	DSM_DFCType 	dfcActrElecSentData;
	DSM_DFCType 	dfcActrElecSentFastCh1Snsr;
	uint16 			ActrElec_numSentRaw;
	uint8 			ActrElec_stSentErr;
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
	uint32			swtConf_C;
	uint32			ActrElec_stMSErr;
	DELib_ElecActr_MSErrCal_t DELib_ElecActr_MSErrCal_t;
#endif
}DELIB_SENTFASTDATAERRORMSG_IMPL;
#endif
#if ((COL_DELIB_ELECACTR_FMIN_FEAT == 1) || (COL_DELIB_ELECACTR_PWMIN_FEAT == 1))

 typedef struct
 {
    DSM_DFCType                              SCBErr;
    DSM_DFCType                              SCGErr;
    DSM_DFCType                              tiPerdOutdRng;
    uint                                     pwmIn;
    sint16                                  *rRaw;
    uint8                                    PWMIn_SysConst;
    uint8                                    FMIn_SysConst;
    DELib_ElecActr_PWMFMInCal_t       const *PWMFMInCal;
	#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
	uint32 stMSErr;
	#endif
 }DELib_PWMFMIn_msg;

 typedef struct
 {
    DSM_DFCType                              PWMErr[(ACTR_PWMIN_NUMERRMAX*2)+3];
    DELib_ElecActr_PWMInThresCal_t    const *PWMInCal;
    DELib_ElecActr_PWMInErrThresCal_t const *PWMInErrThresCal[ACTR_PWMIN_NUMERRMAX];
    uint32                                  *stMonPWMIn;
 }DELib_PWMIn_msg;

 typedef struct
 {
    DSM_DFCType                              FMErr[(ACTR_PWMIN_NUMERRMAX*2)+1];
    DELib_ElecActr_FMInErrThresCal_t  const *FMInErrThresCal[ACTR_PWMIN_NUMERRMAX];
    DELib_ElecActr_FMInThresCal_t     const *FMInCal;
    uint32                                  *stMonFMIn;
    sint16                                  *fRaw;
 }DELib_FMIn_msg;
#endif

/***************************************************************************************************
 * Prototype definitions
 ***************************************************************************************************
 */
  #if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
  uint8 ActrLib_MSErr(DELib_ElecActr_MSErrCal_t const *cal, uint32 DFCPos );
#endif

  sint16 ActrLib_Gradient(sint32 Val,
                          sint32 ValOld,
                          sint32 Dt);
 sint16 DELib_PreCtlSel(sint16 const *PreCtlInArr ,
                        uint8 SelIndex);

#if ((COL_DELIB_ELECACTR_FMIN_FEAT == 1) || (COL_DELIB_ELECACTR_PWMIN_FEAT == 1))

  void ActrLib_DiaPWMIn( DELib_PWMFMIn_msg       msgPWMFMIn,
                         DELib_PWMIn_msg         msgPWMIn,
                         DELib_FMIn_msg          msgFMIn,
                         sint16                 *rSensmsg,
                         bool                    swtConf_PWM,
                         bool                    swtConf_FM,
#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_MSERRCOM_FEAT == 1))
                    DELib_ElecActr_MSErrCal_t *MSErrCal,
					bool swtConf2_MSErrCom,
#endif
						 sint32 Dt

                       );
  #endif

  void DELib_GlbAdp_DDSens( bool                             *stRawVal,
                            bool                              stInv,
                            DELib_DigIn_stat         *stat,
                            DELib_DigInPar_t          DigInCal,
                            sint32                            Dt
                          );

#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT == 1) && (COL_POSGOVCAL_FEAT == 1))
void DELib_ElecActrDDReadNoiseRngTest(sint16 _uRaw, uint8 *_idxArr, sint16 *_uRawArr, uint8 _numArrSize, uint8 *_flgFirstRun);
#endif   /*((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT == 1) && (COL_POSGOVCAL_FEAT == 1))*/
#if (COL_DELIB_ELECACTR_DIAGGRNDKEYCAL_FEAT == 1 || COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
void DELib_DiagGrdKey(DELIB_DIAGGRDKEY_IMPL * self,
					  DELib_DGK_Msg_t msg,
					  bool stDi,
					  sint32 Dt
					  );
					  
void DELib_DiagGrdKey_Inin(DELIB_DIAGGRDKEY_IMPL * self);
					
#if(COL_OBD_RHUSTD_FEAT == 1)					
					
  DSM_DFCType DELib_DFCSel(DSM_DFCType DFC_normal,DSM_DFCType DFC_RHU,uint8 stObd);
  
#endif  
					
  					
  #endif

typedef struct
{
	DSM_FIdType FidATSRls; 
	sint16 Epm_nEng_loc;
	sint16 EngDa_tEng_loc;
	sint16 VehV_v_loc;
	sint16 BattU_u_loc;
	sint16 TECU_t_loc;
	sint16 OilP_p_loc;
}DELib_ATSParam_Struct;

typedef struct
{
	uint32 CoEng_tiNormal_loc;
}DELib_CldStrtParam_Struct;


sint16 DELib_TransfCurveS16_S16_R32(sint16 volt_s16, real32 const *TransfCur_r32);
#if(COL_STDACTRDITHER_FEAT)
typedef struct
{
	uint32 tiPer;	// Dither time period
    sint16 xAmp;		// Dither amplitude
 	bool   en;			// Dither enable
}DELib_Dither_Struct;

typedef struct
{
	SrvX_StateRamp_t RampState;
}DELib_Dither_Stat_Struct;
sint16 DELib_Dither(DELib_Dither_Struct *dither, DELib_Dither_Stat_Struct *dither_stat, sint32 Dt);


#endif
sint16 DELib_GlbDef_Avrg(sint16 * AvrgArr, uint8 numAvrgArrSize, uint8 numMdnAvrg);

#if (COL_STDACTRCLDSTRT_FEAT == 1 || COL_ELECACTRCLDSTRT_FEAT == 1)
bool DELib_GlbDef_CldStrt (DELib_CldStrt_t CldStrt,
						   DELib_CldStrtParam_Struct const *CldStrtParam,
						   sint16 tEngCld,
						   sint16 tiAftStrt );
#endif						   

#if (COL_STDACTRATSRLS_FEAT == 1 || COL_ELECACTRATSRLS_FEAT == 1)
bool DELib_GlbDef_ATSRls (DELib_ATSCal_t ATSCal, 
						  DELib_ATSParam_Struct const *ATSParam,
						  bool stActrActv,
						  bool stCldStrt );	
						   #endif
#if(COL_FLOAT_FEAT==1)
real32 DELib_TransStage( DELib_TransStageState       *State
                         ,DELib_TransStageInput       *InStruct
                         ,const DELib_TransStagePar   *ParStruct
                         ,const SrvF_RampParam_t       *RampStruct
                         ,real32                        T0
                       );
					   
void DELib_PhysRngChk(
     const real32                PhysVal
   , const DELib_PhysRng_t     *PhysValRng
   , const DSM_DFCType           DFC_PhysRngHi
   , const DSM_DFCType           DFC_PhysRngLo
   , const DSM_FIdType           FId_PhysRngChk
   , const bool                  stPhysRngChkDis
   , const sint32                dT
  );
					   
#endif
typedef struct
{
uint32 *detiCallback;
sint16 *uRawUnFltd;
uint8 *tmpStateIni;
sint32 *uRawPT1State;
DELIB_GLBDEF_FIRREAD_T_IMPL *FirRead;
bool *flgRdDne;
sint16 *uRawFilAry;
uint8 numFltrSize;

#if(COL_PLSTCMPSENS_FEAT == 1 || COL_PLSTCMP_FEAT == 1)
uint8 *stHEMOld;
DELIB_PLSTCMP_IMPL *PlstCmp1;
DELIB_PLSTCMP_IMPL *PlstCmp2;
uint8 CoEng_bHEM_loc;
sint16 Epm_nEng_loc;
DELib_ElecActr_PlstCmpCal1_t *PlstCmpCal;
DELib_ElecActr_PlstCmpCal_t *PlstCmpCal1;
DELib_ElecActr_PlstCmpCal_t *PlstCmpCal2;
sint16 *uRawPlst;
uint8 numCyl;
#endif /*(COL_PLSTCMPSENS_FEAT == 1 || COL_PLSTCMP_FEAT == 1)*/
sint16 *uRawPT1Fltd;
#if DELIB_DBG_SC > 0
uint16 *numBypIdx;
uint32 *tiMicro;
#endif
}DELib_GlbDef_DDReadFil_msg;

typedef struct
{
sint32 tiRawVoltPT1;
bool stFilEna;
bool stPLLEna;
bool stPTAfterFir;
bool stPLLHemEna;
#if DELIB_DBG_SC > 0
sint16 uSensBypBase;
sint16 uSensBypAmp;
sint16 uSensBypFrq;
#endif
}DELib_GlbDef_DDReadFil_cal;

typedef struct
{
sint16 uRawPT1Fltd;
#if DELIB_DBG_SC > 0
uint32 tiTicks;
#endif
sint16 uRawPlstCmpFltd;
#if (COL_PLSTCMPSENS_FEAT == 1 || COL_PLSTCMP_FEAT == 1)
uint8 numEngMod1_mp;
uint8 numEngMod2_mp;
#endif
}DELib_GlbDef_DDReadFil_mp;

void GlbDefDDReadFil(DELib_GlbDef_DDReadFil_msg * msg,
					  DELib_GlbDef_DDReadFil_cal * const cal,
					  DELib_GlbDef_DDReadFil_mp * mp,
					  sint16 valRaw
					  );
#if ((DELIB_RQONE00422998_SC == 1) && (COL_STDSENSPHYSRNGCHK_FEAT == 1))
	void	DELib_TmpErrDetn(DELib_TmpErr_stat		*stat
							,DELib_TmpErr_msg		msg
							,DELib_TmpErrPar		cal
							,bool 					*stTmpErr
							);
#endif 	//((DELIB_RQONE00422998_SC == 1) && (COL_STDSENSPHYSRNGCHK_FEAT == 1))						


#endif                                                  /* _DELIB_GLBDEF_H                           */
