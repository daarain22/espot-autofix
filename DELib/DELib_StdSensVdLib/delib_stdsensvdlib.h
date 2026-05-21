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




#ifndef _DELIB_STDSENSVDLIB_H
#define _DELIB_STDSENSVDLIB_H

#include "common.h"
#include "dsm.h"
#include "srvb.h"
#include "srvx.h"
#include "devlib.h"
#include "ats.h"
#include "pwm.h"
#include "delib.h"
#include "delib_glbdef_dat.h"
#include "delib_glbdef.h"
#include "delib_stdsens_dat.h"
#include "delib_stdsensvdlib_dat.h"
#include "hesrv.h"

#include "delib_glbdefac_dat.h"
#include "delib_glbdefac_pub.h"
#if(COL_STDSENSPNP_FEAT==1)
    #include "codvar.h"
#endif
#if (COL_SENTSENS_FEAT == 1)
#if(ECU_GENR_SY == 6)
#include "rba_SentAdapt.h" 
#else
  #include "pcsi.h"
#endif
#endif

typedef struct
{
    DSM_FIdType frzVal;
    DSM_FIdType rplVal;
    DSM_FIdType FidPhysRng;
    DSM_DFCType physrnglo;
    DSM_DFCType physrnghi;
    DSM_DSQType sens;
	#if((DELIB_RQONE00422998_SC == 1) && (COL_GRADIENT_FEAT == 1))
	DSM_DFCType gradrngchk;
	DSM_FIdType	FIdgradrngchk;
	sint16	dtGradThres_C;
	#endif //DELIB_RQONE00422998_SC
    sint16 *tmsg;
	sint16 tDflVal;
	uint8 stSnsrAvlDSQ_C;
    sint16 *tunfltmsg;
    sint16 tSensmsg;
    sint16 *dtActmsg;
    uint8  ats;

	#if (COL_RELPRES_FEAT==1)
	sint16 envp;
	#endif
	#if (COL_SPDUP_FEAT==1)
	DELib_SpdUp_cal_t const *SpdUpCal;
	const sint16                   *tiDelayDT1_CUR;
	const sint16                   *KdDT1_CUR;
	sint16 *tprdcmsg;
	sint16 dt1out; /* local variable to store the output of DT1 filter */
	sint16 pt1out; /* local variable to store the output of PT1 filter */
	sint16	SpdUpEpmnEng;
	#endif
	#if(COL_EEPSIGSEL_FEAT==1)
	uint8 *swtEEPSig;	
	#endif
	#if(COL_ADCINDIGOUT_FEAT==1)
	uint8  *stHysRawVal;
	DSM_DFCType RngFltDetn;
	sint16 tLoThres_C;
	sint16 tHiThres_C;	
    DELib_DigInPar_t  const *DigInCal;
	bool   stRaw;
    #endif /*(COL_ADCINDIGOUT_FEAT==1)*/
	#if(COL_FLOAT_FEAT==1)
	real32 *dtActmsg_f;
	real32 *tmsg_f;
    real32 *tunfltmsg_f;
    real32 tSensmsg_f;
	real32 dt1out_f; /* local variable to store the output of DT1 filter */
	real32 pt1out_f; /* local variable to store the output of PT1 filter */
	real32 *tprdcmsg_f;
	real32 tidtPT1_f;
	real32 tiPT1_f;
	real32 tiSpdUpPT1_f;
	real32 tDflVal_f;
	#if((DELIB_RQONE00422998_SC == 1) && (COL_GRADIENT_FEAT == 1))
	real32 dtGradThres_f_C;
	#endif //DELIB_RQONE00422998_SC
	#endif
	#if(COL_DIGSENSPLAUS_FEAT==1)
	sint16 stActSensPlaus;
	#endif
	bool                             bCodAvl;
}DELib_StdSens_VD_msg;


typedef struct
{
    DevLib_TransStageState TransStageState;
    sint32 dtActFltState;
    sint32 tFltState;
	#if(COL_SPDUP_FEAT==1)
	SrvX_DT1State_t  DT1State;
	sint32  PT1State;	
	#endif
	#if(COL_ADCINDIGOUT_FEAT==1)
	DELib_DigIn_stat   stDebDigSens;
	#endif /*(COL_ADCINDIGOUT_FEAT==1)*/
	#if(COL_FLOAT_FEAT==1)
	real32 PT1State_f;
	real32 dtPT1State_f;
	SrvF_DT1State_t DT1State_f;
	real32 SpdUpPT1State;
	DELib_TransStageState TransStageState_f;
	#endif
}DELib_StdSens_VD_stat;

#if((COL_ADCSENS_FEAT == 1) || (COL_PWMSENS_FEAT == 1) || (COL_CANSENS_FEAT == 1) || (COL_SENTSENS_FEAT == 1) || (COL_DIGSENS_FEAT == 1))

  void DELib_StdSens_VD(DELib_StdSens_VD_msg            *msg,
                        DELib_StdSens_Cal_t     const   *cal,
                        uint32                          swtConf_C,
                        DELib_StdSens_VD_stat           *stat,
                        DevLib_TransStagePar    const   *TransStage,
						#if(COL_FLOAT_FEAT==1)
						DELib_TransStagePar    const   *TransStage_f,
						#endif
                        SrvX_RampParam_t        const   *RmpSlp,
						#if(COL_FLOAT_FEAT==1)
						SrvF_RampParam_t        const   *RmpSlp_f,
						#endif
                        sint16                          modelvalue,
						#if(COL_FLOAT_FEAT==1)
						real32                          modelvalue_f,
						#endif
                        DELib_StdSens_GradCal_t const   *gradcal,
                        sint32                          Dt
                        );
						
#endif						

#endif


