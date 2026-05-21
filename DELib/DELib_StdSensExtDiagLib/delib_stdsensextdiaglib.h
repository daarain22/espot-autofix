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




#ifndef _DELIB_STDSENSEXTDIAGLIB_H
#define _DELIB_STDSENSEXTDIAGLIB_H

#include "common.h"
#include "dsm.h"
#include "srvb.h"
#include "srvx.h"
#include "srvf.h"
#include "devlib.h"
#include "delib.h"
#include "delib_stdsens_dat.h"
#include "delib_stdsensextdiaglib_dat.h"

typedef struct
{
  real32  sum_r32;
  uint8   N_u8;
  real32 *beg_pr32;
  real32 *end_pr32;
  real32 *act_pr32;
} DELib_Avrgsldngr32_t;

#if((COL_EXTDIAG_FEAT == 1) || (COL_OFFSLRN_FEAT == 1))
typedef struct
{
#if((COL_EXTDIAG_FEAT == 1) || (COL_OFFSLRN_FEAT == 1))
	      uint8           CoEng_st_loc;
	      uint8           stPostDriveWait;
	      sint16          *xOfsLrn;
		  uint8          *stMonExtDiag;
	      sint16          xSensmsg;
	      uint8           SyC_stSub_loc;	
#endif		  
#if(COL_EXTDIAG_FEAT == 1)
          SrvF_PT1Param_t dVolPT1Struct;    /* PT1 structure for floating operation       */
          DSM_FIdType     DynChk;	
          DSM_FIdType     FIdPlaus;
          DSM_FIdType     FIdDiffHsLn;
          DSM_FIdType     FIdHsLnChk;
          DSM_FIdType     FIdHsLnChng;
          DSM_DFCType     DFCPlaus;  
          DSM_DFCType     DynPlausErr;			  
          DSM_DFCType     DFCHsLnSot;			  
          DSM_DFCType     DFCNplHsLn;			  
          DSM_DFCType     DFCNplHsChng;			  
          real32          dVol;
          real32          dVolmsg;
          real32          ddVol;
          real32          dVolMinHysUp_C;
          real32          dVolMinHysDwn_C;
          real32          ddVolHsLnPos_C;
          real32          ddVolHsLnNeg_C;
          real32          dVolHsLnSot_C;
          real32          ddVolHsLnSot_C;
          uint16          tixDiffStyChk_C;
		  sint16          xDiffMaxVar_C;
          sint16          xHsChng_C;
          sint16          xHsLnNeg_C;		  
	const void            *dxMinPosDiff_CUR;
	const void            *dxMinNegDiff_CUR;
          sint16          xmsg;	
          sint16          *xMinSty;	
          sint16          xSensOffsCorrd;	
          sint16          xSensOffsCorrdPT1Out;	
          sint16          dxSensOffsCorrd;
          sint16          xPlausChkPos_C;
          sint16          xPlausChkNeg_C;
          uint8           stSensIniEnd;
          sint16          xSensIni;
          uint8           *stPlausChkDne;	  
          uint8           *stCfg;	
#endif

#if(COL_OFFSLRN_FEAT == 1)
          DSM_FIdType     OfsLrnNoTstInhib;
          DSM_FIdType     OfsLrnDefInhib;
          DSM_DFCType     DfcDrft;	
          uint32          CoEng_tiNormal_loc;
          sint16          xMdl;
          sint16          xTolcMin_C;
          sint16          xTolcMax_C;
          bool            bOfsLrnExt;
#endif	
}DELib_StdSens_ExtDiag_msg;
#endif

#if((COL_EXTDIAG_FEAT == 1) || (COL_OFFSLRN_FEAT == 1))
typedef struct
{
#if(COL_EXTDIAG_FEAT == 1)
          DELib_Avrgsldngr32_t AvrgsldnStructr32;
          SrvB_AvrgsldngS32_t AvrgsldnStructs32;
		  SrvB_SWTmrS16   tmrDiffTmp;
          real32          dVolSetPT1State;       /* PT1 state variable setpoint                    */
          real32          dVolOld;		  
          sint32          tmrFinish;
          sint32          xSensOffsCorrdPT1State;		  
          sint16          xSensOffsCorrdPT1OutOld;		  
          sint16          xDiffTemp;		  
          bool            stHystMdl;	
#endif
		  uint8           stEepWr;
#if(COL_OFFSLRN_FEAT == 1)
	      sint32          tmrOfsLrnRls;
          sint32          tmrOfsLrn;
	      sint32          xsum;
	      sint16          xmax;
	      sint16          xmin;
	      uint8           cnt;
	      bool            stPostDrv;		  
          bool            stOfsLrnRlsOld;
          bool            stOfsLrnFinOld;
          bool            stOfsLrnFin;
#endif	
}DELib_StdSens_ExtDiag_stat;
#endif

#if(COL_EXTDIAG_FEAT == 1)
typedef struct
{
#if(COL_EXTDIAG_FEAT == 1)
          real32          ddVolFlt_mp;
#endif
}DELib_StdSens_ExtDiag_mp;
#endif


#if((COL_ADCSENS_FEAT == 1) || (COL_PWMSENS_FEAT == 1) || (COL_CANSENS_FEAT == 1) || (COL_SENTSENS_FEAT == 1))

#if(COL_EXTDIAG_FEAT == 1)

  void DELib_StdSens_ExtDiag(	DELib_StdSens_ExtDiag_msg  				*msg,
								DELib_StdSens_ExtPlausCal_t    const	*cal,
								uint32                         			 swtConf_C,
                                DELib_StdSens_ExtDiag_mp                *mp,								
								DELib_StdSens_ExtDiag_stat     			*stat,
								sint32                         			 Dt
							);


  real32 DELib_AverageSliding_r32( DELib_Avrgsldngr32_t *const Struct_cpst, 
                                   real32                      Inp_r32);	
								   
#endif

#if(COL_OFFSLRN_FEAT == 1)
  void DELib_StdSens_OfsLrn(	DELib_StdSens_ExtDiag_msg    			*msg,
								DELib_StdSens_OfsLrnCal_t     const   	*cal,
								uint32                          		 swtConf_C,
								DELib_StdSens_ExtDiag_stat      		*stat,
								sint32                          		 Dt
							);
#endif
						
#endif						

#endif


