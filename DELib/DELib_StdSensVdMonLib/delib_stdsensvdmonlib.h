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




#ifndef _DELIB_STDSENSVDMONLIB_H
#define _DELIB_STDSENSVDMONLIB_H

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
#include "delib_glbsrvsnsrseln.h"
#include "delib_stdsens_dat.h"
#include "delib_stdsensvdmonlib_dat.h"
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
    DSM_FIdType FidPhysRng;
    DSM_DFCType physrnglo;
    DSM_DFCType physrnghi;
	uint32      CoEng_tiNormal_loc;
	uint32      tiEngOnMin_C;
	uint16      numtSel_C;
	sint16      tSnsrMax_C;
	sint16      tSnsrMin_C;
    #if (COL_PLAUS_FEAT==1)
    DSM_DFCType DFCPlaus;
    DSM_FIdType FIdEngOffPlaus;

	DSM_FIdType FIdEngOffPlausLdc;
	sint32      EngDatiEcuOff;	

    sint32      EngDatiEngOff;
	#endif
	#if (COL_PLAUS_FEAT==1 || DELIB_RQONE00422998_SC == 1)
    sint16      EpmnEng;
    #endif
	#if ((COL_PLAUS_FEAT==1) || (COL_DIGSENSPLAUS_FEAT ==1) || (DELIB_RQONE00422998_SC == 1))
    uint32 *stMon;
	#endif
    sint16 tSensmsg;

    DSM_DSQType  dsqsnsr;
	#if (COL_DIGSENSPLAUS_FEAT ==1)
	DSM_DFCType DFCDigSensPlaus;
	#if (COL_CANSENS_FEAT ==1 )
	DSM_FIdType FidSigErr;    /*FID for general CAN error */
	#endif
    DSM_FIdType FIdDigSensPlaus;
	uint8 stT15DigPlaus;
	sint16 *stActSensPlaus;
	#endif
	#if (COL_FLOAT_FEAT == 1)
	real32      tSnsrMax_f_C;
	real32      tSnsrMin_f_C;
	real32 		tSensmsg_f;
	#endif
    bool                             bCodAvl;
	#if(DELIB_RQONE00422998_SC == 1)
	DELib_TmpErr_stat				*tmpErrstat;
	DELib_TmpErr_msg				tmpErrmsg;
	DELib_TmpErrPar					tmpErrcal;
	const sint16					*DynThresPhysRngLo_CUR;
	const sint16					*DynThresPhysRngHi_CUR;
	#if (COL_FLOAT_FEAT == 1)
	uint32 							PhysRngHi_CUR_Nx_u32;
	const real32 					*PhysRngHi_CUR_XDist_r32;
	const real32 					*PhysRngHi_CUR_Values_r32;
	uint32 							PhysRngLo_CUR_Nx_u32;
	const real32 					*PhysRngLo_CUR_XDist_r32;
	const real32 					*PhysRngLo_CUR_Values_r32;
	#endif //COL_FLOAT_FEAT
	#endif//DELIB_RQONE00422998_SC
}DELib_StdSens_VDMon_msg;

#if ((COL_PLAUS_FEAT==1) || (COL_DIGSENS_FEAT == 1) || (DELIB_RQONE00422998_SC))
typedef struct
{
    sint32 tmrEngOffPlausAbrtDly;
    SrvB_SWTmrS16 tmrEngOffPlausChk;

	SrvB_SWTmrS32 tmrPlausEnble;
	#if (COL_DIGSENSPLAUS_FEAT==1)
    uint8 stFreeze ; /* Freeze flag for neutral condition */                                
	uint8 stDeb ;    /* DSM_DoDfpDebounce return value of DFCDigSensPlaus. */                                   
    uint8 stNplErr; 
	#endif
	#if(DELIB_RQONE00422998_SC == 1)
	bool stTmpErrOld;
	#endif //DELIB_RQONE00422998_SC

}DELib_StdSens_VDMon_stat;
#endif


typedef struct
{
	sint16	stActSensRdnt_mp;
}DELib_StdSens_VDMon_mp; 


#if(COL_PLAUS_FEAT ==1)
typedef struct
{
    const sint16              *EngOffPlaus_MAP;
	#if(COL_FLOAT_FEAT==1)
	const sint16              *EngOffPlaus_f_MAP;
	const DELib_EngOffPlausFloat_t *EngOffPlausFloatCal;
	#endif
    const DELib_EngOffPlaus_t *EngOffPlausCal;
}DELib_StdSens_PlausCal_t;
#endif

  void DELib_StdSens_VDMon(DELib_StdSens_VDMon_msg            *msg,
                        uint32                          swtConf_C,
						#if (COL_PLAUS_FEAT==1 || COL_DIGSENS_FEAT == 1 || DELIB_RQONE00422998_SC==1)
                        DELib_StdSens_VDMon_stat           *stat,
						#endif
                        #if(COL_STDSENSPHYSRNGCHK_FEAT == 1)
                        DevLib_PhysRng_t        const   *PhysRngPar,
                        #endif
						#if(COL_STDSENSPHYSRNGCHK_FEAT == 1 && COL_FLOAT_FEAT == 1)
                        DELib_PhysRng_t        const   *PhysRngPar_f,
                        #endif
                        #if(COL_PLAUS_FEAT ==1)
                        DELib_StdSens_PlausCal_t const *PlausCal,
                        #endif
                        DELib_StdSens_Cal_t    const *cal,
						#if(COL_DIGSENSPLAUS_FEAT ==1)
                        DELib_StdSens_DigSensPlausCal_t const *DigSensPlausCal,	   
						#endif
						DELib_StdSens_VDMon_mp  			*mp,
                        sint32                          Dt
                        );
						
#endif
