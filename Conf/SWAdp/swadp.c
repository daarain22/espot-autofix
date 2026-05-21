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

/************************************************************************/
#define     SWAdp_ModId            /* Module Identifier */

/************************************************************************/
/* Include Headerfiles */
/************************************************************************/
#include SYSTEM_H

#include DFPMDEF_H
#include <swadp.d>

#include "coetm_clgdem_dat.h"
#include "dsm.h"                               /* diagnostic systems manager header fil         */
#include "pwm.h"                               /* PWM input output module header                */
#include "devlib.h"         /* pwm outputs error handling module             */
#include "swadp.h"
#include "reset.h"
#include "rba_calwup.h"
#include "rba_SyC.h"

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef NUMCASMAX
  #error >>>> 'NUMCASMAX' not defined!
#endif
#ifndef PSPCTL_ACTVREASPSP_BP
  #error >>>> 'PSPCTL_ACTVREASPSP_BP' not defined!
#endif
#ifndef PSPCTL_ACTVREASHTG_BP
  #error >>>> 'PSPCTL_ACTVREASHTG_BP' not defined!
#endif
#ifndef HLSDEM_STSETPFLT_TIPIN
  #error >>>> 'HLSDEM_STSETPFLT_TIPIN' not defined!
#endif
#ifndef HLSDEM_STSETPFLT_PT1
  #error >>>> 'HLSDEM_STSETPFLT_PT1' not defined!
#endif
#ifndef HLSDEM_STSETPFLT_STP
  #error >>>> 'HLSDEM_STSETPFLT_STP' not defined!
#endif
#ifndef RNGMOD_ADAP
  #error >>>> 'RNGMOD_ADAP' not defined!
#endif
#ifndef PT_GRIP_NO_GRIP_MSK
  #error >>>> 'PT_GRIP_NO_GRIP_MSK' not defined!
#endif
#ifndef PT_GRIP_CLTH_SLIP_CLSD_MSK
  #error >>>> 'PT_GRIP_CLTH_SLIP_CLSD_MSK' not defined!
#endif
#ifndef STRT_STATUS_BP
  #error >>>> 'STRT_STATUS_BP' not defined!
#endif
#ifndef HLSDEM_STSETPFLT_RMP
  #error >>>> 'HLSDEM_STSETPFLT_RMP' not defined!
#endif
#ifndef STRTCTL_STSTA_BP
  #error >>>> 'STRTCTL_STSTA_BP' not defined!
#endif
#ifndef COENG_NOSTOPSCNDAIRDIA_BP
  #error >>>> 'COENG_NOSTOPSCNDAIRDIA_BP' not defined!
#endif
#ifndef AUTOSTRT_SY
  #error >>>> 'AUTOSTRT_SY' not defined!
#endif
#ifndef DIFFPRT_SY
  #error >>>> 'DIFFPRT_SY' not defined!
#endif
#ifndef WAHT_SY
  #error >>>> 'WAHT_SY' not defined!
#endif
#ifndef COM_STCANVERMSK_SY
  #error >>>> 'COM_STCANVERMSK_SY' not defined!
#endif
#ifndef COM_STCANVERMSK_V4
  #error >>>> 'COM_STCANVERMSK_V4' not defined!
#endif
#ifndef COM_STCANVERMSK_V6
  #error >>>> 'COM_STCANVERMSK_V6' not defined!
#endif
#ifndef SY_AGR
  #error >>>> 'SY_AGR' not defined!
#endif
#ifndef SY_ASTIKR
    #error >>>> 'SY_ASTIKR' not defined!
#endif
#ifndef SY_BDE
    #error >>>> 'SY_BDE' not defined!
#endif
#ifndef SY_DEGFE
    #error >>>> 'SY_DEGFE' not defined!
#endif
#ifndef SY_DKATLRS
    #error >>>> 'SY_DKATLRS' not defined!
#endif
#ifndef SY_FFV
    #error >>>> 'SY_FFV' not defined!
#endif
#ifndef SY_IUMPR
    #error >>>> 'SY_IUMPR' not defined!
#endif
#ifndef SY_KLDF
    #error >>>> 'SY_KLDF' not defined!
#endif
#ifndef SY_LCSS
    #error >>>> 'SY_LCSS' not defined!
#endif
#ifndef SY_LRSEZ
    #error >>>> 'SY_LRSEZ' not defined!
#endif
#ifndef SY_LSFNVK
    #error >>>> 'SY_LSFNVK' not defined!
#endif
#ifndef SY_LSUGR
    #error >>>> 'SY_LSUGR' not defined!
#endif
#ifndef SY_MDI
    #error >>>> 'SY_MDI' not defined!
#endif
#ifndef SY_SLS
    #error >>>> 'SY_SLS' not defined!
#endif
#ifndef SY_STA
    #error >>>> 'SY_STA' not defined!
#endif
#ifndef SY_STERVK
  #error >>>> 'SY_STERVK' not defined!
#endif
#ifndef SY_STETLR
  #error >>>> 'SY_STETLR' not defined!
#endif
#ifndef SY_SU
    #error >>>> 'SY_SU' not defined!
#endif
#ifndef SY_TFA
    #error >>>> 'SY_TFA' not defined!
#endif
#ifndef SY_TFST
    #error >>>> 'SY_TFST' not defined!
#endif
#ifndef SY_TKA
    #error >>>> 'SY_TKA' not defined!
#endif
#ifndef SY_TURBO
    #error >>>> 'SY_TURBO' not defined!
#endif
#ifndef SY_VS
    #error >>>> 'SY_VS' not defined!
#endif
#ifndef SY_ZYLZA
  #error >>>> 'SY_ZYLZA' not defined!
#endif
#ifndef TRQ_MAX
  #error >>>> 'TRQ_MAX' not defined!
#endif

//uint8 IKCtl_nUsdKnKSnsr=0;



/*{system_constant_check...}*/

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/
/* Define-Constants                                                     */
/************************************************************************/

#define ACCI_ACTIVE         1u
#define FAC256              8u          /*  generally usable */
#define KELVIN_OFFS_TAIKRG  0x2531u     /* phys. 273.15-50, 1 Inc = 6/256   */
#define LADM_ONE            4096u       /* q = 16/655361 */
#define LIMIT_101P6         4162u       /* 101.6 in relDK_q0p02441 to limit ThrVlv_rAct  */
#define OFF_TEMP		    64u			/* tans without Offset 			*/
#define PWM_MAXDUTY         10000u      /* MAX Duty for KPE */
#define UW_1_RANGE2         0x8000u     /* represents physical value 1  for a Word with range [0..2] */
/*{constant_definition...}*/


/************************************************************************/
/* Local Prototypes (attribute static)                                  */
/************************************************************************/

/**************************************************************************************************/

DevLib_PWMOutPar_t Fan_PwmOut ={0,100,100,3,65535,1,0} ;
const uint32 	MoCMem_ChksAry[2] ={0,0};	   /*wbi2si: fuer: out -> rba_MemLay_Cfg.c sonst Null pointer wenn konfiguration in rba_MemLay_EcucValues.arxml = 0*/
uint8 Com_CHRSM01Buff[8];
uint16 Exhmod_pEnvAppl = 0x00;

/**************************************************************************************************/
/* Pattern zur Bildung B_nachlstp    Pattern = 10010110 = 0x96                                                            */
MEMLAY_USE_PROTRAM(uint8, Swadp_b_nachlstp_pattern);

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/
void swadp_ini (void);
void swadp_ini2(void);
void swadp_syn(void);
void swadp_1ms(void);
void swadp_10ms(void);
void swadp_20ms(void);
void swadp_100ms(void);
void swadp_1000ms(void);
uint32 swadp_CheckSafety(void);

/********************************/
/*{static_function_prototype...}*/
/********************************/
static inline void setAdapterVariables_1ms (void)  __attribute__ ((always_inline));
static inline void setAdapterVariables_10ms (void)  __attribute__ ((always_inline));
static inline void setAdapterVariables_20ms (void)  __attribute__ ((always_inline));
static inline void setAdapterVariables_100ms (void) __attribute__ ((always_inline));
static inline void setAdapterVariables_1000ms (void) __attribute__ ((always_inline));

/******************************************************************************/
/* Name: setAdapterVariables_1ms                                             */
/*                                                                            */
/* Description: set variables that are input for another module but there is  */
/*              no "ordinary" module that provides these variables as output  */
/*              --> to be called during initialization and cyclic 1ms refresh*/
/******************************************************************************/

#define START_SECTION_Slow_Codemem
#include "pragma.h"
uint8 SWADP_start_running_at_the_moment;
uint8 SWADP_T50_Start;

static inline void setAdapterVariables_1ms (void)
{
	sint32 temp_s32;
	sint32 temp1_s32;

    if (((T50_st & 0x1)==0x1) && (SWADP_start_running_at_the_moment == 0))
    {
		 SWADP_T50_Start = (T50_st & 0x1);
		 SWADP_start_running_at_the_moment = 0x1;
	 }
	 else if ((SWADP_start_running_at_the_moment == 0x1) && ((T50_st & 0x1)==0x0))
	 {
		 SWADP_start_running_at_the_moment = 0;
	 }
	/*update with swadp inits to v210*/
	pabvvk_w = ExhMod_pExhCat1UsB1;
    pabnav_w = pabnav_w_msg;
	
	
	//c pavast consistency checks
	EngDa_tFld[ENGDA_TFLD_TCLNT_POS] = CEngDsT_t;
    	EngDa_tFld[ENGDA_TFLD_TOIL_POS]  = Oil_tSwmp;
    	EngDa_tFld[ENGDA_TFLD_TENG_POS]  = EngDa_tEng;
    	EngDa_tFld[ENGDA_TFLD_TENGSTRT_POS] = EngDa_tStrt;
    	EngDa_tFld[ENGDA_TFLD_TFUEL_POS] = FuelT_t;
    	EngDa_tFld[ENGDA_TFLD_TINTAKEAIR_POS] = AirSys_tFld[tans_w];
    	EngDa_tFld[ENGDA_TFLD_TENVAIR_POS] = EnvT_t;
		
	temp_s32 = MulS32((sint32)5, (sint32)pvdr_w) >> 6;
	
    if( temp_s32 < MININT16 )
    {
    	Air_pCACDs = MININT16;
    }
    else
    {
    	Air_pCACDs = (sint16) ( temp_s32 > (sint32) MAXINT16 ? MAXINT16 : temp_s32 );
    }
	
	
	temp1_s32 = MulS32((sint32)5, (sint32)pvd_w) >> 6;
    if( temp1_s32 < MININT16 )
    {
        Air_pCACUs  = MININT16;
    }
    else
    {
        Air_pCACUs  = (sint16) ( temp1_s32 > (sint32) MAXINT16 ? MAXINT16 : temp1_s32 );
    }
	
	#if (SY_TKA == 0)
           tka = 144;
	   (CEngUsT_t = (sint16) Add_NOLIMIT_u16u16_u16((Mul_NOLIMIT_u8u8_u16(tka, (uint8) 15) >> 1), (uint16) 2251));
    #endif

	
	}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"


/******************************************************************************/
/* Name: setAdapterVariables_10ms                                             */
/*                                                                            */
/* Description: set variables that are input for another module but there is  */
/*              no "ordinary" module that provides these variables as output  */
/*              --> to be called during initialization and cyclic 10ms refresh*/
/******************************************************************************/



#define START_SECTION_Slow_Codemem
#include "pragma.h"

static inline void setAdapterVariables_10ms (void)
{
	SUSPENDINTERRUPTS_IMPL_SuspInt();

	RESUMEINTERRUPTS_IMPL_ResInt();

    PUT_B_kl15(T15_st);

    //LWrd   temp_U32;
    sint16 temp_s16;
	sint16 pwr2trq;

	EngTrqPtd_trqSet = TRQ_MAX;
	EngTrqPtd_trqLead = TRQ_MAX;
	
 
    /****************************Füllungspaket 10ms*************************/
   

    /* for AVUS - BGPIRG, SSTNW */
  


      VehMot_drAccPedUnFlt = SrvB_Mul16(VehMot_drAccPedUnFltCor, 2);

      Com_pIntMnf = SrvB_MulDiv16(ps_w_msg,5,128);

    
      #if (SY_DSS > 0)
          Com_stPIntMnf = GET_B_psrgg;
      #else
          Com_stPIntMnf = 0x0u;
      #endif

    /* End Testintegration VEH 4.A.0 */


    CoETS_trqInrLim = MINIMUM(EngDem_trqInrLim, MINIMUM(EngDem_trqInrLimCtOff, EngDem_trqInrLimLead));

    temp_s16 = SrvB_Max( /* trqInrDrvSlow */
                         SrvB_Sub16(CoPT_trqClthWoIntv, RngMod_trqClthMin),
                         TRQ_ZERO
                       );
    CoETS_trqInrActDrv = SrvB_Add16(
                                     SrvB_Min(temp_s16, CoETS_trqInrLimSet),
                                     CoETS_trqUnFltLtd
                                   );


    EngDem_nMax = nsber_w_msg >>1;   /* instead of EngDem_nMax = 0; */

    RngMod_trqInrBsMin_MSG = RngMod_trqInrBsMin;


    SpdGov_nLimLo = HLSDem_nSetPLo;

    ThrVlv_rAct = SrvB_Mul16(wdkba_w_msg, 2);
    if (ThrVlv_rAct < 0)
    {
        ThrVlv_rAct = 0;
    }
    else
    {
        if (ThrVlv_rAct > (sint16) (LIMIT_101P6 * 2))
        {
            ThrVlv_rAct = (sint16) (LIMIT_101P6 * 2);
        }
    }

	/*from swadp_veh*/

    /* Testintegration VEF + CAN + CCTL + De 4.A.0 */
    /* MCOP: Message AccPed_trqWhlMin is used in ACCI_Gov_Proc in acci_gov_msg.xmlACCI_State_Proc in acci_state_msg.xml but not defined in any of the files */
    /* From ClearCase medc_adapt.c: Needed as long as AccPed_trqWhlMin_mp is not changed to AccPed_trqWhlMin */
    /* Contact: Wegscheider Helmut DS-EEA2-Wi, Lang Martin DS/EEA2-Wi */


    /* required by VehV_VD since VehV4.2.0 */
    PthSet_trqInrSet = ActMod_trqInr;

/* -> Update to Bosch PwrTrn*/

    PT_rTraLoRng = PT_rTraLoRng_C;
    Tra_rV2NLoRng = SrvB_MulDiv16(PT_rTraV2N, PT_rTraLoRng_C, TRANS_R_RES_REV);
    PT_stGrip = PT_bGrip;

    Tra_numGearPreChk = Tra_numGear;

    CoVeh_nMinSysErr = AccPed_nMin;
    CoVeh_nMaxSysErr = LLim_nMax;
    CoME_nMax = ESS_nMax;
    Tra_trqDesMax =  TRQ_MAX;
    Tra_trqLeadMax =  TRQ_MAX;
    Tra_trqDesMin =  TRQ_MIN;
    Tra_trqLeadMin =  TRQ_MIN;

/*Update to Bosch Egsys*/
    PUT_B_hshe(GET_HEGO_bS2B1HtgOn);

/*    Speed limittion inactive*/
    ACCtl_flgACReq = GET_B_koe;

    if(Epm_nEng != EPM_N_ZERO)
    {
    pwr2trq = SrvB_MulDiv16( EEM_pwrAltDes, NORM_TRQACS, Epm_nEng);
    }
    else
    {
    pwr2trq = TRQ_ZERO;
    }

	AltIO_trqDes = pwr2trq;

	/* integration of TM1.2 TDEV*/
	
	PUT_CoVMD_flgIdleDrv(GET_B_ll);
	APP1_uRaw = APP_uRaw1;
	PUT_B_nmin(GET_B_nmin_msg);
	PUT_B_nmot(GET_B_nmot_msg);
	PUT_B_desee(GET_B_desee_msg);
	
	/* TM1.2 AirSys fixes */
	rl_w = rl_w_msg;
	/* end of TM1.2 AirSys fixes */
	
	
	/*based on V210;1 update*/
	
	TiOff_tiStrtEndOff = SrvB_Div_U32U32_S32((uint32)tnst_w, (uint32) 100);
	
	minmx_w_msg = SrvB_Mul_U32U32_U16((uint32)MDIMX, (uint32)256);
	CoEng_bStrtEndIA = GET_B_stendzw_msg;
	FlSplG_flgNoGdiInj = !(GET_B_stendzw_msg);
	
	/* start of update with swadp inits to v210 line */

	B_airbag_msg = B_airbag;
	B_bevab = B_bevab_msg;
	B_dtmbh_msg = B_tmsrt_msg;
	B_evloc = B_evloc_msg;
	B_pug = B_pug_msg;
	B_pugg = B_pugg_msg;
	CoETS_trqInrDetModeFild = CoETS_trqInrDetMode;
	CoPT_flgFuCutOffActv = B_sa_msg;
	ESS_uBatt = BattU_u;
	Ign_ia_PrMap_s8 = Ign_iaPrMap_s8;
	RngMod_trqClthBs = Add_NOLIMIT_s16s16_s16(RngMod_trqInrMax, RngMod_trqClthMin);
	Tra_numGearAftShft = Tra_numGear;
	tnst_w = tnst_w_msg;
    pu_w = pur_w_msg;
    CoEOM_stEomStb = CoEOM_stEomTarInj;
	ngfil_msg = ngfil;
    ngfil_w_msg = ngfil_w;
	miszul_w_msg =  Div_limit_s32s16_u16((sint32) EngTrqPtd_trqSet << 16, MoX_trqNorm_C);
	fho = fho_msg;
	drlas_w = drlas_w_msg;
	B_hdr = B_hdr_msg;
	B_gaeing = B_gaeing_msg;
	B_zwflbk = B_zwflbk_msg;
	PUT_B_stoanf_msg(CoVeh_stEngStopOrd != (uint8)0);
	
	
	/*75 to 110*/
	B_te = B_te_msg;
	imsteini = imsteini_msg;
	B_fs = B_fs_msg;
	B_gsch = B_gsch_msg;
	B_mtr = B_mtr_msg;
	PUT_CoEng_bStrtEndTrqStruct (EngStrt_bStrtEnd);
	CoEng_bFrstStrtEnd = EngStrt_bFrstStrtEnd;
	prmxnl_w = prmxnl_w_msg;
	
	/* end of 75 to 110*/
	
	/*pending inits with v210*/
	gangi = Tra_numGear;
	flb_w = flb_w_msg;
	PUT_B_ll(GET_B_ll_msg);
	rlrints_w_msg = sub_U16U16_U16 (rfrints_w_msg, rirints_w_msg);
	ubsq =  Div_limit_s16s8_u8(BattU_u, (sint8)5); 	
	ubsq_w =  Mul_limit_s16s8_u16(BattU_u, (sint8)50);
	PhyMod_moiEng = PhyMod_moiEng_C;
	rirints_w_msg = rfrints_w_msg;
	
	//c pavast consistency checks
	PUT_B_katfz_msg(GET_B_katfz);
	B_koe = B_koe_msg;
	B_lsuoffs = B_lsuoffs_msg;
	B_rfevlsu = B_rfevlsu_msg;
	B_rmavlsu = B_rmavlsu_msg;
	B_stend = EngStrt_bStrtEnd;
	B_stendz = EngStrt_bFrstStrtEnd;
	B_tatmsa = B_tatmsa_msg;
	bdemodzw = bdemodzw_msg;
	Dfftl_rTrqDfftl       = Dfftl_rTrqDfftl_C;
	Dfftl_stCfg           = Dfftl_stCfg_C;
	EngDa_tStrt = CEngDsT_tStrt;
	EngPrt_trqLimWoIncLd = TRQ_MAX;
	fethmnmx = fethmnmx_msg;
	fethmnmx_w = fethmnmx_w_msg;
	FlSys_tFlHPSys = (Add_NOLIMIT_s16s16_u16(Mul_NOLIMIT_s16s8_s16(Sub_NOLIMIT_u8u8_s16(tfuelhpsq_msg, (uint8)64U), (sint8)15), (sint16)5463) >> 1);
	fra_w = fra_w_msg;
	frm_w = frm_w_msg;
	mibmn_w = mibmn_w_msg;
	mifa_w = mifa_w_msg;
	ml_w = ml_w_msg;
	rk_w = InjSys_ratFuM;
	tavv_w_msg = EnvT_t;
	
	#if(DIFFPRT_SY == 0)
      VehMot_trqPrtDfftl = TRQPRPHIGH_MAX;
    #endif
	
	if(GET_HLSDem_bNMaxPrio)

    {
        EngDem_stErr = 8;
    }
	
	tmst = Div_limit_s32s8_u8(Sub_NOLIMIT_s32s16_s32((sint32)CEngDsT_tStrt << 1, (sint16)4503), (sint8)15);
	tmot = Div_limit_s32s8_u8(Sub_NOLIMIT_s32s16_s32((sint32)CEngDsT_t << 1, (sint16)4503), (sint8)15);
	Air_tCACDs = ((sint16)tans * 15 + 4503) / 2;
	
	StrtCtl_stT75 = (uint8) (SrvB_GetBit(T15_st,0) && (!SrvB_GetBit(T50_st,0)));
	StSys_stStrtRlsFrm = ( uint8 )( SRV_GETBIT_U16_out( StrtCtl_stStrtRls, STRTCTL_RLSRPM_BP ) );
	
	/* end of update with swadp inits to v210 line */
	
}
#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

/******************************************************************************/
/* Name: setAdapterVariables_20ms                                             */
/*                                                                            */
/* Description: set variables that are input for another module but there is  */
/*              no "ordinary" module that provides these variables as output  */
/*              --> to be called during initialization and cyclic 20ms refresh*/
/******************************************************************************/

#define START_SECTION_Slow_Codemem
#include "pragma.h"

static inline void setAdapterVariables_20ms (void)
{

    sint16 temp_s16;
	

    /* %BGRLXZW1.30 */
    /* tolc         ub      temp_ub_q1_o60   int = phys + 60          -60...195
    *  Oil_tSwmp    sw      Temp_Cels        int = 10 * p + 2731.4   -273,14...3003.56°C
    *  tolc = Oil_tSwmp *0,1 - 213
    *  used in 50ms Raster
    */
    temp_s16 = (sint16)(Oil_tSwmp/10) -213 ;

    if (temp_s16 < MINBYTE)
    {
		tolc_msg = MINBYTE;
    }
    else if (temp_s16 > MAXBYTE)
    {
		tolc_msg = MAXBYTE;
    }
    else
    {
		tolc_msg = (uint8) temp_s16;
    }


   /****************************Füllungspaket******************************/

/*  update AirC_stCmprRedTrq and AirC_stCmpr*/
  AirC_stCmprRedTrq = AirC_stPsCmprRedTrq;

  /* TM1.2 AirSys fixes for SW */
  rkte_w = rkte_w_msg;
  /* end of TM1.2 AirSys fixes for SW */
  
  /*update with Swadp inits to v210*/
  
  PUT_GEVCtl_flgCamsftErrDstcn(SrvB_GetBit(GEVCtl_stReqRefAdpn_C, 5));
  tmotab = Div_limit_s32s8_u8(Sub_NOLIMIT_s32s16_s32((sint32)CEngDsT_tStop << 1, (sint16)4503), (sint8)15);
  
  pslm_w_msg = psrmh_w_msg * 2;
	fupshsps_w_msg = fupsrls_w_msg;
	pbrihsps_w_msg = pbrints_w_msg;
	
  /*75 to 110*/
  
  pndkf_w_msg = pndk_w_msg >> 1;
  B_dtezamh_msg = PUT_B_dtezamh_msg(GET_B_dtepfa_msg && (!GET_B_spdtevh_msg));
  B_ko_msg = (SrvB_GetBit(Com_stAC, 5));
  B_kuppl = (((PT_stTraType == TRATYPE_MT_SY) ? (GETBIT_U8_getBit((uint8) 0, Clth_st)) : false));
  B_lduv = B_lduv_msg;
  /* end of 75 to 110*/
  
  /*pending inits to v210 line */
  AirC_stCmprCAN = ((SrvB_GetBit(Com_stAC, 5)) ? (uint8)1 : (uint8)0);
  AirC_stCmprRedTrq = AirC_stPsCmprRedTrq;
  PIntkMnfld_p = psr_w_msg;
  vfzg = SrvB_Div_S32S32_U8((sint32)VehV_v,(sint32)125);
  Com_vVeh2 = Com_vVeh;
  ExhMod_dmExhS1B1 = SrvB_Mul_S32S32_S16((sint32)ExhMod_mfExhS1B1,(sint32)10);
  fetazw_w_msg = IKCtl_facFillgRed_u16;
  
  //c pavast consistency corrections
  B_khakt = B_khakt_msg;
  B_khatrip = B_khatrip_msg;
  EISGov_nSetPLo = HLSDem_nSetPLo;
  EngDa_pwrEngHi = EngDa_pwrCrksftMax;
  EngDa_tiEngOff = (sint32)tabst_w;
  imlatm_w = ExhMod_mAirMfIntegEngStrt;
  rl = rl_msg;
  SpdGov_rIncrRmn = MAXSINT16;
  TiOff_stTiStrtEndOffVW = SrvB_Div_U32U32_U8((uint32)tnst_w,(uint32)100);
  AirSys_pCACDsNrm = Air_pCACDs;
  ASDdc_stDisable = PthSet_bOvrRun;
  
  
  uint32 fl1;

   static uint32 fl2;

   fl1 = Div_NOLIMIT_u32u16_u32(Mul_NOLIMIT_u16u16_u32(vsksml_w, (uint16) 32768), (uint16) 8590);

   fl2 = Add_limit_u32u32_u32(fl1, fl2);

  /* Overflow comphensation */

  if (fl2 > (uint32) 2097088U)
  {
    fl2 = Sub_limit_u32u32_u32(fl2, (uint32) 2097152U);

    FlSys_volFlConsDspl = (sint16) 32767;
  }
  
  /* No overflow */

  else
  {
    FlSys_volFlConsDspl = Div_limit_u32u8_s16(fl2, (uint8) 64);

  }   
  /* end if */
  
  /*end of update with swadp inits to V210*/
}
#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

/******************************************************************************/
/* Name: setAdapterVariables                                                  */
/*                                                                            */
/* Description: set variables that are input for another module but there is  */
/*              no "ordinary" module that provides these variables as output  */
/*              --> to be called during initialization and cyclic refresh     */
/******************************************************************************/

#define START_SECTION_Slow_Codemem
#include "pragma.h"

static inline void setAdapterVariables_100ms (void)
{
  //uint16 temp_u16;


    //temp_u16 = (( (uint16) SubU16((sint32)(((uint16) MulU16((uint32)(tosp_w_msg), (uint32)(3)))), (sint32)(27283)) ) >> 7);


	tans = tans_msg;
    
/*from swadp_veh_gs*/
    BasSvrAppl_swtLCodAC     = vkKlima;   /* According to Mr Bjoern Kopp */
    
    FlSys_dvolFlCons = SrvB_Div_U32U32_S16((uint32)InjSys_dvolFu,(uint32)8389);


  (FlSys_volFlConsTot = Mul_NOLIMIT_u32s16_s32((uint32) vsksml_w, (sint16) 15625) >> 18);

/* End of workaround - Fuel consumption info for the instrument cluster */

  FanCtl_tiAR = CoETM_tiClgAftRun_mp ;

  PUT_B_enramph(GET_HEGOD_bS2B1PhyEnaRampLim);

  AC_rClgDem = PRC_ZERO;
  
  /* start of fixes with v210;1*/
	
	FanCtl_rFan1ActMdl = SrvB_Div_S32S32_U8((sint32)Fan_r, (sint32)32); 
	EngDa_tiEngOn =SrvB_Mul_U32U32_S32((uint32)top_w, (uint32)360);
	
	/*end of fixes with V210;1*/
  
  /*update with V210;2 */
  
  FuelT_t = (Add_NOLIMIT_s16s16_u16(Mul_NOLIMIT_s16s8_s16(Sub_NOLIMIT_u8u8_s16(tfuelsq_msg, (uint8)64U), (sint8)15), (sint16)5463) >> 1);
  
  /* end of fixes with V210;2 */
  
  /* start of update with swadp inits to V210 */
  
  B_rdyelsu = B_rdyelsu_msg;
  B_tal = B_tal_msg;
  B_talval = B_talval_msg;
  CEngDsT_tCorrnVal = CEngDsT_tSnsrFild;
  CEngDsT_tSnsrFltd = CEngDsT_tSnsrFild;
  DFES_ctOBD_msg = DFES_ctOBD;
  tumbcm_msg = (uint8)SrvB_MulDiv_U32U32U32_U16(SrvB_Sub_U32U32_U32((uint32)tumcbcm, (uint32)2),(uint32)2, (uint32)3);
  nmaxsta_w_msg = MAXWORD;
  pvds_w = pvds_w_msg;
  tabmot_w_msg =  SrvB_Mod_U32U32_U16((uint32) tabst_w, (uint32)4);

  /* 75 to 110 */
  
  B_ate = B_ate_msg;
  B_dtest = B_dtest_msg;
  B_dteird = B_dteird_msg;
  B_dtes = B_dtes_msg;
  B_dtefrr = B_dtefrr_msg;
  B_ethadap = B_ethadap_msg;  
  tumc_msg = (uint8)SrvB_MulDiv_U32U32U32_U16(SrvB_Sub_U32U32_U32((uint32)tumcbcm, (uint32)2),(uint32)2, (uint32)3);
  B_obdbra = B_obdbra_msg;
  
  /* end of 75 to 110 */
  /*pending inits to v210*/
  
  //EngDa_tStrt = CEngDsT_tStrt;
  EngTmr_tiEngOff =  SrvB_Mul_U32U32_S32((uint32)tengs_w_msg, (uint32)4);
  vsksml_w = SrvB_Mul_U32U32_U16((uint32)InjSys_dvolFumL, (uint32)2);
  tnst = tnst_msg;
  B_ecuntoff_msg = GET_B_nachlstp;
  
  //c pavast consistency checks
  B_ethhte = B_ethhte_msg;
  EGSys_tMnCatMod = ExhMod_tCat1B1;
  EngDa_stTiEngOff = ((GET_B_abstgp) ? 0 : 1);
  
  if (GET_CoVeh_stEngStopOrd)
    {
      SET_SwsVW_bStopActv;
    }
    else
    {
      CLR_SwsVW_bStopActv;
    }
	
	#if(WAHT_SY==0)
    	WaHtEl_st[0] = 0;
    	WaHtEl_st[1] = 0;
    	WaHtEl_st[2] = 0;
    #endif
	
	AirC_stCmpr = AirC_stPsCmpr ;
	B_wuc_msg = (DSM_GetTrigger(DTRG_WarmUpCycle));
  
  /* end of update with swadp inits to V210 */
}

#define STOP_SECTION_Slow_Codemem
#include "pragma.h"

#define START_SECTION_Slow_Codemem
#include "pragma.h"

static inline void setAdapterVariables_1000ms (void)
{
/* --->  resource saving - new code syntaxes */
    /* <---  resource saving - new code syntaxes */

    /* Testintegration VEF + CAN + CCTL + De 4.A.0 */
    /* Global swadp_veh Review: GS does not use Funktionskodierung so values can be constant zero */
    /* Created one block for all these Messages */
  
    /* used in frmappl_std_eng_frm_conf.XML for PQ24                                        */
    /* Therefore added systemconstant for !=PQ24 for this Dummy assignment                  */
    /* Contact: Stadler Christan DS/EEA2-Wi, Henzel Oleg GS/ESI4                            */
    /* If not also for V6 then there is the DAMOS ERROR:                                    */
    /* Ram-Größen, die in einer SG-Funktion enthalten sind, aber nicht im OSp existieren:   */
    /* Ram: EngPrt_stFlClgDSP      Fkt: FrmAppl_Std_Eng (ref)                               */

}
#define STOP_SECTION_Slow_Codemem
#include "pragma.h"


/*-- SWADAP_ini ----------------------------------------------------*/
#define START_SECTION_Task_rini
#include "pragma.h"
void swadp_ini(void)
{
	SUSPENDINTERRUPTS_IMPL_SuspInt();

	RESUMEINTERRUPTS_IMPL_ResInt();

    PUT_B_kl15 (T15_st);

	tans_w = SrvB_Mul16((uint16)tans_msg,(uint16)256);
    PUT_B_pwf   (Eep_EnvRamInvld != FALSE);
	PUT_B_eepwf ( (Eep_EnvRamInvld != FALSE) || (Eep_EnvRamHist != FALSE) );
	PUT_B_eepwf_msg (GET_B_eepwf);
	EngDa_pwrEngHi = EngDa_pwrCrksftMax;

	Dio_Set(DUMMY_HFM_PS, FALSE);
	Dio_Set(DUMMY_ColdStartValve_PS, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_1A, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_2A, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_3A, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_4A, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_1B, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_2B, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_3B, FALSE);
	Dio_Set(DUMMY_A_P_AVSA_4B, FALSE);
	Dio_Set(DUMMY_P_WGV, FALSE);

/* Workaround for ComStack. Start of CAN */
SWadp_BSWMTriggerCounter = 0;
/* End of Workaround for CAN */


    setAdapterVariables_1000ms();
    setAdapterVariables_100ms();
    setAdapterVariables_20ms();
    setAdapterVariables_10ms();
    setAdapterVariables_1ms();

	GbxMTAT_stTraType = TRA_MT;

	CLR_DrvPrgSwt_bWntrActv;

    CLR_TWCC_bTstReqPri;

	SwsVW_stStrtStopSys = 0; //CoVOM_stSSE;
	EngDa_tFld[ENGDA_TFLD_TCLNT_POS] = CEngDsT_t;
    	EngDa_tFld[ENGDA_TFLD_TOIL_POS]  = Oil_tSwmp;
    	EngDa_tFld[ENGDA_TFLD_TENG_POS]  = EngDa_tEng;
    	EngDa_tFld[ENGDA_TFLD_TENGSTRT_POS] = EngDa_tStrt;
    	EngDa_tFld[ENGDA_TFLD_TFUEL_POS] = FuelT_t;
    	EngDa_tFld[ENGDA_TFLD_TINTAKEAIR_POS] = AirSys_tFld[tans_w];
    	EngDa_tFld[ENGDA_TFLD_TENVAIR_POS] = EnvT_t;

	#define AIRSYS_TFLD_TCACDS_POS      0x00  /* charge air temperature position */
	#define AIRSYS_TFLD_TAFS_POS        0x01  /* air flow sensor temperature position */
	#define AIRSYS_TFLD_TENV_POS        0x02  /* environmental temperature position */
	#define AIRSYS_TFLD_TEGRCLRDS_POS   0x03  /*EGR cooler downstream temperature position */
	#define AIRSYS_TFLD_TEGRCLRLPDS_POS 0x04 /*Low pressure EGR cooler downstream temperature position*/
	#define AIRSYS_TFLD_TVIRTAIR_POS    0x05 /*Virtual inlet air temperature*/
	#define AIRSYS_TFLD_TENVSENS_POS    0x06

    CLR_B_lamlash;
	CLR_B_uscherf;
    CLR_CoEng_bTrqRampEna;
	BasSvr_bFuncTstReq = 0;
	CLR_B_nmin;
	CLR_B_nmot;
	CLR_B_desee;
	
	/* update with v210;1 begins*/
	
	B_rqtmsv_msg = 0;
	B_fabks_msg = 0;
	arqtbks_w_msg = 0;
	B_rqtbks_msg = 0;
	B_stopping_msg = 0;
	FanCtl_rFan1ActMdl = SrvB_Div_S32S32_U8((sint32)Fan_r, (sint32)32); 
	CLR_B_fahdrps_msg;
	CoEng_tiStrtDly = 0;
	mitibgr_w_msg =65535; 
	arqtmsv_w_msg = 0;
	
	B_tank_msg = 0;  /*update with v210;2*/
	B_tankg_msg = 0; /*update with v210;2*/
	
	
	/* start of update with swadp inits to v210 line*/
	
	B_anpulser_msg = 0;
	B_asc_reg_msg = 0;
	B_bbkoptuf_msg = 0;
	B_craus_msg = 0;
	B_ctum_msg = 1;
	B_denox_msg = 0;
	B_dfonrst_msg = 0;
	B_evabu_msg = 0;
	B_faam_msg = 0;
	B_fabe_msg = 0;
	B_fadylsu_msg = 0;
	B_fafkmsla_msg = 0;
	B_fahfm_msg = 0;
	B_fahsh_msg = 0;
	B_fakndetl_msg = 0;
	B_fakrs_msg = 0;
	B_falbk_msg = 0;
	B_falr_msg = 0;
	B_falshvs_msg = 0;
	B_fanfg_msg = 0;
	B_faparl_msg = 0;
	B_fapllsu_msg = 0;
	B_fbkvpa_msg = 0;
	B_rqtlbk_msg = 0;
	B_rqtmtr_msg = 0;
	B_stswenof_msg = 0;
	B_teftstft_msg = 0;
	B_zmsoff_msg = 0;
	DrvPrgSwt_bDrvPrgAvl = 0;
	DrvPrgSwt_bSprt = 0;
	DrvPrgSwt_bSprtPlus = 0;
	DrvPrgSwt_stEffModReqd = 0;
	tpsats_msg = 0;
	EngStrt_flgDrctStrtRels = 0;
	FfPrm_flgModCalc_msg = 0;
	GEVCtl_flgLoPOil = 0;
	IntkAirT_flgCrss1MaxErr = 0;
	IntkAirT_flgCrss1MaxHeal = 0;
	IntkAirT_flgCrss1MinErr = 0;
	IntkAirT_flgCrss1MinHeal = 0;
	IntkAirT_flgCrssChk1NumrInc = 0;
	OCWDA_bWDAActv = 0;
	OilPCtl_bOilCtlErr = 0;
	SwsVW_stStrtStopAvl = 0;
	arqtlbk_w_msg = 0;
	arqtmtr_w_msg = 0;
	bdemodst = 255;
	bdemodst_msg = 255;
	devoff_msg = 0;
	dnststacko_msg = 0;
	etakhmn_w_msg = 32768;
	etakhtrp_w = 32768;
	etakhtrp_w_msg = 32768;
	frks = 0;
	fwnwa_msg = 0;
	msabnhk_w = 0;
	msabvtl_w = 0;
	nsoloffs_msg = 0;
	Brk_flgWhlAccLim = 0;
	rl_w = rl_w_msg;
	B_nwswg_msg = 0;
	B_fnwaktve_msg = 0;
	B_ldob_msg = 0;
    fkpsr_w_msg = 32768;
	ftbr_w_msg = 32768;
	flb_msg = 255;
	flb_w_msg = 65535;
	CEngDsT_flgSwtCorrnVal = 1;
	B_faatm_msg = 0;
	B_lambtox_msg = 0;
	B_tevioi_msg = 0; 
	B_teviot_msg =0; 
	tispldp_w_msg =0; // tispldp_w;
	tispldpx_w_msg = 0; //tispldpx_w;
	tpldptc_w_msg = 0; // tpldptc_w;
	tpldptcx_w_msg = 0; //tpldptcx_w;
	B_spdtetld_msg = 0; //B_spdtetld;
	
	/* 75 to 110*/
	
	B_pwf_msg = B_pwf;
	PUT_B_cdldp_msg(GET_B_cdldp);
	IntkAirT_tAirFltDs = 0;
	Lub_flgPistCoolErr = 0; 
	fethmnmx = fethmnmx_msg;
	B_clradbbo_msg = 0;
	timnausg_w_msg = 0;
	abo_msg = 0;
	B_faomsv_msg = 0;
	B_treslra_msg = 0;
	B_falra_msg = 0;
	B_hspv_msg =0;
	CLR_B_hspzw;
    B_kupp1_msg = 0;
	B_mwte_msg = 0;
	CLR_B_nlhf_um_msg;
	CLR_B_nlzoff_msg;
	tmot3tcc_msg = 0;
	tans3tcc_msg = 0;
	B_stendzcc_msg = 0;
	B_en3tcc_msg = 0;
	B_fadegfe_msg = 0;
	pafgmode_msg = 0;
	B_bkvp_msg = 0;
	B_scvena_msg = 0;
	B_fofkhseg = 0;
	B_rqttev_msg = 0;
	arqttev_w_msg = 0;
	B_fates_msg = 0;
	B_fa_msg = 0;
	B_faldp_msg = 0;

	/* end of 75 to 110 */
	
	/* pending inits to v210 line*/
	
	AirC_bBackliteHeatgReq = 0;
	B_anpulser = 0;
	B_fa = 0;
	B_fadylsu = 0;
	B_fabe = 0;
	B_fan = 0;
	B_fanfg = 0;
	BasSvrAppl_swtLCodSTS = 0;
	CoVeh_stEngStopOrd = 0;
	CoVeh_stEngStrtOrd = 0;
	Dspl_bTransptProtn = 0;
	EEM_stSail = 0;
	EngDa_tVirtEngTemp = 0;
	HLSDem_bShrtTrpSpdRmp = 0;
	LIGov_facPreCtlWoStab = 0;
	Mo_flgICOMsg = 0;
	MoCADC_stMsg = 0;
	MoF_stBrkstLim = 0;
	MoF_stDemEnBrkDemRls =0;
	MoF_stGbxNPosRlsMsg = 0;
	MoFAPP_stLimpMsg = 0;
	MoFAPP_stPlaBrkMsg = 0;
	MoFAPP_stPlaBrkShOffMsg =0;
	MoFDrAs_stACCPtdMsg = 0;
	MoFDrAs_stPtdMsg = 0;
	MoFExtInt_stDCSPtdMsg = 0;
	Shtrp_stAct = 0;
	Shtrp_stDemOilPSwtVlvCtl = 0;
	Shtrp_stTstMode = 0;
	SWaPmp_tiARPmp2 = 0;
	TrbCh_r = 0;
	B_teza_msg = 0;
	HEGO_bS1B1Vld = 0;
	HEGOD_bLoadIncReqTran = 0;
	S_e_u_bridge_msg = 1;
	Com_stVehV2 = 0;
	BasSvrAppl_St_stTstMode = 0;
	B_scio_msg = 0;
	B_ldp = 0;
	CoPOM_tqStrtDevStrtr = 1000;
	BusDiag_bTDiagStrt = 0;
	Frm_True_cb = 0;
	StSys_stStrtDisengaFrm = 0;
	SwsVW_rWaPmpHeat = 0;
	SwsVW_stVlvHeat = 0;
	SwsVW_bVlvGbxClg = 0;
	Frm_False_cb = 0;
	BusDiag_bNoMon = 0;
	SwsVW_bVlvGbxClgPrs = 0;
	BasSvrAppl_swtCodStrtStp = 0;
	BasSvrAppl_swtCodElecPrkBrk = 0;
	Frm_0x00 = 0;
	Frm_0xFE = 0;
	B_gaenres_msg = 0;
	B_fofrun0 = 0;
	DrvPrgSwt_numCurrCAN = 0;
	DrvPrgSwt_st = 0;
	MoF_trqBrkAbs = 0;
	B_ecuntoff_msg = GET_B_nachlstp;
	StrtCtl_stStA = 5; //initialised to 5 because of some error with actual clarified value (StrtCtl_stStA_CW)
	EGSDU_tiS2B1LtrDlyEvln = 0;
	EGSDU_tiS2B1RtlDlyEvln = 0;
	
	CBTr_bProgmAbort = 0;
	//added during BSW1509 update
	 if (Epm_nEng < EpmCrS_nMinInc_C)            // Check for low speed condition
    {
        CLR_B_nmot_msg;
        SET_B_nmin_msg;
    }

    nmot = 0;
	nmot_w = 0;		
	//c and pavast consistency corrections
	
	//10ms corrections
	EngDem_stTrqLimErr = 0;     /* =0 (Stephan Nierlich)  */
    InjCtl_qSetUnBal = 0;       /* =0 (Stephan Nierlich) */
	MoX_nMaxICOMsg = 20000;	//ENG_NMAX_GS
	Tra_stTII = 0;
    Tra_stTSC = 0;
	CLR_DOGov_bActv;
	SwsVW_stStrtStopDrv = 0;
	CLR_B_evasel;
    CLR_PT_bMaxRngEng;
	CoVeh_stNSetPSysErr = 3;
    CoME_stNSetP = 3;
	Gbx_rTrqTra = 0;
	Com_bCrpActvd = 0;
	Shtrp_rTrqSetPointDia = 0;
	CoPT_bTraIncIntvActvDes = 0;
	BrkP_uRaw = 0;
	SET_B_ctum;
	PUT_B_katfz_msg(GET_B_katfz);
	PUT_SpdGov_bNLimActv ((uint8)0) ;

	
	//20ms corrections
	Tra_rIncFree = 0;
	ExhMod_mO2StrCat2B1 = 0;
	(AirC_stCmprDigIn = (uint8)0);
	
	//100ms corrections
	B_gasts = 0;
	CLR_Tra_bCANErrMax;
	FanCtl_stHotLmp = 0;
	
	//1000ms corrections
	AFCtl_stFltFul = 0;
	CLR_AVS_ASAdapReq;
	CEngTAvrg_t = 0;
	PT_trqClthWoDstC = 0;
	CoEOM_stOpModeAct = 0;
	ElM_trqAct = 0;
	CHdT_t = 2731;
    CHdT_tCnv = ((48*4)/3);
	BasSvrAppl_swtFCodAIRBG1 = 0;
    BasSvrAppl_swtFCodVehV = 0;
    BasSvrAppl_swtFCodAC = 0;
    BasSvrAppl_swtFCodESP = 0;
    BasSvrAppl_swtFCodSLmpCtl = 0;
    BasSvrAppl_stFCodPresent = 0;
	InjSys_qTot = 0;
	
	//pending interfaces
	
	PhyMod_trqDynEng = 0;
	Brk_bRollrModeDeactv = 0;
	B_tal_msg = 0;
	B_talval_msg = 0;
	BrkBstP_p = 0;
	BrkBstP_flgOHBV = 0;
	BrkBstP_stCANErr = 0;
	B_airbag_msg = B_airbag;
	B_mddrla = 0;
	BasSvrAppl_swtCodSvcIntrvExtn = 0;
	BasSvrAppl_swtLCodPrePost = 0;
	frm2_w_msg = 0;
	Shtrp_nSetPointDia = 0;
	FanCtl_stOk = 0;
	
	B_dteird = B_dteird_msg;
	B_stend = EngStrt_bStrtEnd;
	CEngDsT_tCorrnVal = CEngDsT_tSnsrFild;
	EngDa_tiEngOff = (sint32)tabst_w;
	EngDa_tiEngOn =SrvB_Mul_U32U32_S32((uint32)top_w, (uint32)360);
	FlSys_tFlHPSys = (Add_NOLIMIT_s16s16_u16(Mul_NOLIMIT_s16s8_s16(Sub_NOLIMIT_u8u8_s16(tfuelhpsq_msg, (uint8)64U), (sint8)15), (sint16)5463) >> 1);
	frm_w = frm_w_msg;
	grundwert_msg = SY_GRDWRT ;
	ml_w = ml_w_msg;
	pabvvk_w = ExhMod_pExhCat1UsB1;
	PthSet_trqInrSet = ActMod_trqInr;
	tavv_w_msg = EnvT_t;
	vfzg = SrvB_Div_S32S32_U8((sint32)VehV_v,(sint32)125);
	tmot = Div_limit_s32s8_u8(Sub_NOLIMIT_s32s16_s32((sint32)CEngDsT_t << 1, (sint16)4503), (sint8)15);
	Air_tCACDs = ((sint16)tans * 15 + 4503) / 2;
	
	#if (SY_TKA == 0)
           tka = 144;
	   (CEngUsT_t = (sint16) Add_NOLIMIT_u16u16_u16((Mul_NOLIMIT_u8u8_u16(tka, (uint8) 15) >> 1), (uint16) 2251));
    #endif
	
	

	/* end of update with swadp inits to v210 line*/
	
}
#define STOP_SECTION_Task_rini
#include "pragma.h"
/*-- SWADAP_ini end ------------------------------------------------*/

/****************************************************************
process: swadp_ini2
purpose:
****************************************************************/

#define START_SECTION_Task_rini2
#include "pragma.h"

void swadp_ini2 (void)
{

}

#define STOP_SECTION_Task_rini2
#include "pragma.h"



/*-- SWADAP_1ms ---------------------------------------------------*/
#define START_SECTION_Task_r1ms
#include "pragma.h"
void swadp_1ms(void)
{

    setAdapterVariables_1ms();

}
#define STOP_SECTION_Task_r1ms
#include "pragma.h"
/*-- SWADAP_1ms end -----------------------------------------------*/

/*-- SWADAP_10ms ---------------------------------------------------*/
#define START_SECTION_Task_r10ms
#include "pragma.h"
void swadp_10ms(void)
{

    setAdapterVariables_10ms();
	
	if (SyC_stSub == SYC_POSTDRIVE)
	{
	    /* Nachbildung B_nachlstp */
    Swadp_b_nachlstp_pattern = 0x96;

	}
	
	//added during BSW1509 update
	if (Epm_nEng < EpmCrS_nMinInc_C)            // Check for low speed condition
    {
        SET_B_nmin_msg;
    }
    else
    {
        CLR_B_nmin_msg;
    } // endif 

	PUT_B_nmot_msg(!GET_B_nmin_msg);
	
	if (Epm_stSpd != 0)                         // speed is not available via CrS signal!
    {
        nmot_w   = (uint16)Epm_nEng << 1;    // nmot_w ( * 2), Epm_nEng is always positive, no overflow will occur

    } // endif Epm_stSpd
	
	nmot   = Epm_nEngLRes;                      // Low Res: 1 Bit = 40rpm

}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"
/*-- SWADAP_10ms end -----------------------------------------------*/


/*-- SWADAP_20ms --------------------------------------------------*/
#define START_SECTION_Task_r20ms
#include "pragma.h"
void    swadp_20ms(void)
{

    setAdapterVariables_20ms();

}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"
/*-- SWADAP_20ms end -----------------------------------------------*/

/*-- SWADAP_100ms --------------------------------------------------*/
#define START_SECTION_Task_r100ms
#include "pragma.h"
void swadp_100ms(void)
{
    setAdapterVariables_100ms();
	
   /* Nachbildung B_nachlstp */
   if (GET_B_stend)
   {
        CLR_B_nachlstp;
   }
  
}

#define STOP_SECTION_Task_r100ms
#include "pragma.h"
/*-- SWADAP_100ms end ----------------------------------------------*/

/*-- SWADAP_1000ms --------------------------------------------------*/
#define START_SECTION_Task_r1000ms
#include "pragma.h"
void swadp_1000ms(void)
{

    setAdapterVariables_1000ms();

}

#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
/*-- SWADAP_1000ms end ----------------------------------------------*/


/****************************************************************
process: \*{text}*\
purpose:
****************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
void    swadp_syn(void)
{

	B_tsroov_msg = B_tsroov;
	Ign_ratChrgAirCyl = AirMod_ratChrgAirCyl;
	PUT_MisfDet_flgZagTrg_msg(SrvB_GetBit(CWDMDZAG, 5));
	rl_w = rl_w_msg;
	mibmn_w = mibmn_w_msg;
	frm_w = frm_w_msg;
	CoEOM_stEomStb = CoEOM_stEomTarInj;
	/* 75 to 110 */
	
	frdter_w = frdter_w_msg;
	
	/* end of 75 to 110 */
	
	//pending interfaces with v210
	zzylh = zzylh_msg;
	rkukg_w = rkukg_w_msg;
    if (Epm_stSpd == 0)   // Status is EPM_SPD_CRS
    {
        nmot_w   =  (uint16)Epm_nEng << 1;    // nmot_w ( * 2), Epm_nEng is always positive, no overflow will occur

    }
	
	
	//c pavast comsistency check
	B_dtefrr = B_dtefrr_msg;
	B_gsch = B_gsch_msg;
	B_khakt = B_khakt_msg;
	B_koe = B_koe_msg;
	CoEng_bStrtEndIA = GET_B_stendzw_msg;
	PUT_CoEng_bStrtEndTrqStruct (EngStrt_bStrtEnd);
	EngTrqPtd_trqSet = TRQ_MAX;
	fethmnmx = fethmnmx_msg;
	fethmnmx_w = fethmnmx_w_msg;
	fho = fho_msg;
	flb_w = flb_w_msg;
	fra_w = fra_w_msg;
	tmot = Div_limit_s32s8_u8(Sub_NOLIMIT_s32s16_s32((sint32)CEngDsT_t << 1, (sint16)4503), (sint8)15);
}

#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#include "rba_Reg.h"
#include RBA_REG_ERAY_H

FUNC(void, FR_CODE) Fr_InitClock(void)
{
	uint32 readback;
    /* Reset EINIT bit */
    Mcu_Rb_ResetEndInit();

	/* ms81ru: needs to be checked, ERAY structure has changed */
	ERAY0.CLC = 0ul;
    readback = ERAY0.CLC;

    /* Set EINIT bit */
    Mcu_Rb_SetEndInit();

}
/* changes for BC : CalSup / 1.6.1_TEST_ESB3; 0 */
extern sint16 Epm_nEng;

uint32 swadp_CheckSafety(void)
{
   if (Epm_nEng == 0)
   {
       return 1ul /* RBA_ETKS_SAFESTATE_OK */;
   }
   else
   {
       return 0ul /* RBA_ETKS_SAFESTATE_NOK*/;
   }
}

/**
 * Callbackfunction for finishing Calibration Wakup.
 */
#include "rba_IoSigPwr.h"
uint32 swadp_CalWupFinish(void)
{
    uint32 finished_u32;

    finished_u32  = 0;

#if (RBA_CALWUP_ENABLE == STD_ON)
    Std_ReturnType PwrWak_StdRet;
    uint8          PwrWakSrc_u8; /* rba_IoSigPwr_stWakeUpSources_tu8 */

    /* get external data */
    PwrWak_StdRet = rba_IoSigPwr_ReadWakeUpSources(&PwrWakSrc_u8);

    if (PwrWak_StdRet == E_OK)
    {
        if( Bfx_TstBitMask_u8u8_u8(PwrWakSrc_u8, RBA_IOSIGPWR_MSK_WAKEUPSOURCE_PIN2) == TRUE )
        {
            finished_u32 = 1;
        }
    }
#endif

    return finished_u32;
}

/* end of changes for BC : CalSup / 1.6.1_TEST_ESB3; 0 */
#include "rba_EtkS.h"

void swadp_Init(void)
{
	rba_EtkS_DataFreezeReq_Init(&swadp_CheckSafety);

    // Initialise callback function for finishing calwup other than T15 On.
    rba_CalWup_SetFinishFunc(&swadp_CalWupFinish);

	Fr_InitClock(); /* changes for KnDet */
}

uint8 DFES_idxVisible[DFES_CNF_NUM_ENTRIES];

#include "sbib.h"
#include "tprot_info_conf.h"
#include "tprot_pub.h"
EcuMode_ModeType_t swadp_siafreigabe(void);
EcuMode_ModeType_t swadp_siafreigabe(void)
{
	return ECUMODE_APPLICATION_E;
}

uint32 MemLay_GetIntInfo(uint32 BlkId_u32, uint32 Index_u32)
{
	uint32 retval;

	if((BlkId_u32 == IB_TP_SUBID) && (Index_u32 == TPROT_ECUMODE_GETMODE_E))
	{
		retval = &swadp_siafreigabe;
	}
	else
	{
		retval = 0x00;
	}
	return ( retval);
}

/* Workaround for ComStack. Start vor CAN */

#include "Mcu.h"                 /* Included for enabling CAN communication BSW1305 and comstack update*/
#include "bswm.h"
#include "rba_can.h"
#include "rba_Reg_Can_ifx_dev3.h" /* Included for enabling CAN communication BSW1305 and comstack update*/

#define BSWM_COM_INIT_USER_10MS 1
/* Start the requests always with value 1 only */
#define BSWM_COM_INIT_REQUEST_FULL_COM_MODE 0
#define BSWM_COM_INIT_REQUEST_ALLOW_COM 1

void swadp_bsw_reini(void);
void swadp_bsw_reini(void)
{
    SWadp_BSWMTriggerCounter = 0;
}

void swadp_bsw_10ms(void);
void swadp_bsw_10ms(void)
{
    if (SWadp_BSWMTriggerCounter == 3)
    {
        Std_ReturnType retval;
        ComM_ModeType ComM_ModePtr;
        retval =  CanSM_GetCurrentComMode(1, &ComM_ModePtr);
        if ((retval == E_OK) && (ComM_ModePtr == COMM_NO_COMMUNICATION))
        {
            BswM_RequestMode(BSWM_COM_INIT_USER_10MS, BSWM_COM_INIT_REQUEST_FULL_COM_MODE);
            SWadp_BSWMTriggerCounter++;
        }
    }
    else if (SWadp_BSWMTriggerCounter == 4)
    {
		Std_ReturnType retval;
        BswM_RequestMode(BSWM_COM_INIT_USER_10MS, BSWM_COM_INIT_REQUEST_ALLOW_COM);
        SWadp_BSWMTriggerCounter++;
    }

    else if (SWadp_BSWMTriggerCounter < 255)
    {
        SWadp_BSWMTriggerCounter++;

    }

    /** MsgCnt and MsgChk rba_Nds_ComSCL **/

    Com_ctENG01MsgCnt = 0;
    Com_ctENG02MsgCnt = 0;
    Com_ctENG03MsgCnt = 0;

}
/*End of workaround for ComStack. Start vor CAN */

void Can_Busoff_Isr(void)
{
	return;
}

/* changes for BC : SIA / 16.2.0; 0 */

EcuMode_ModeType_t EcuMode_GetMode(void)
{
	return(TRUE);
}
/* end of changes for BC : SIA / 16.2.0; 0 */

uint8 const1;

void DIUMPR_SetInh(DSM_FIdType FIDName)
{

}

void CEngDsT_Vld2Lcy_Proc_1000ms(void)
{
}

void CEngDsT_Vld2Lcy_Proc_50ms(void)
{
}

void CEngDsT_Vld2Lcy_Proc_EngReStrt(void)
{
}

void CEngDsT_Vld2Lcy_Proc_Ini(void)
{
}

void CEngDsT_Vld2Lcy_Proc_IniDrv(void)
{
}

// workaround for BSW 1409
#include "avs.h"
#include "avs_pub.h"
AVS_GetReturn_t GetFETAKHLLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason)
{
return 0;
}
AVS_SetReturn_t SetFETAKHLLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason)
{
return 0;
}
AVS_SetReturn_t SetFETAKHTLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason)
{
return 0;
}
AVS_GetReturn_t GetFETAKHTLFA(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason)
{
return 0;
}



#if (CMBTYP_SY == CMBTYP_GS)


bool Sia_Rls (uint16 CmpnId);
bool Sia_Rls (uint16 CmpnId)
{
    RBA_BSWSRV_PARAM_UNUSED(CmpnId);
    /* release of path controlled by WFS function*/
    return(TRUE);
}
#endif
MEMLAY_USE_ENVRAM(sint16, EpmHCrS_ctAPTStopEnvRam);

