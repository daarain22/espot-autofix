/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 ***************************************************************************************************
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
 * $FDEF______:$
 *
 ***************************************************************************************************
 </RBHead>*/

#include "delib_stdactrvdmonlib_inf.h"
#define CODE_SECTION // to avoid error in macrodef.h
#include "hesrv_macrodef.h"
#undef CODE_SECTION
#include "sctpmp2_msg.h"
#include "sctpmp2_auto.h"
#include "sctpmp2vdmon_auto.h"

#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
#include "sctpmp2_delib_stdactrvdmonb1_dat.h"
#endif //DELIB_TWINFLOW == DELIB_TWINFLOWB1
#include "delib_glbdefac_pub.h"
#include "sctpmp2_delib_stdactrvdmon_dat.h"

#include "delib_stdactrvdmon.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrvdmonlib.h"
#if(ECU_GENR_SY == 6) /* MDGC1 */
#include "rba_SyC_User_SCtPmp2_stdactrvdmon.h"
#endif


/**************************************************************************************************/
/*                                                                                                */
/*    Static variables                                                                            */
/*                                                                                                */
/**************************************************************************************************/

DELib_StdActr_VDMonstat SCtPmp2_Monstat;

#if (OBD_RHUSTD_FEAT == 1)
static DELIB_OBDSTAT_IMPL SCtPmp2_DeLibObd_static; /*will be put in a OBD static structure*/
#endif




#if ((PWMOUTCAL_FEAT) == 1 || (DIGOUTCAL_FEAT) == 1)               
SrvB_SWTmrS16 SCtPmp2tmrDiaLimDtyCyc;				
#endif

#if(HBROUTCAL_FEAT == 1)
SrvB_SWTmrS16 SCtPmp2tmrOpnLd;
#endif

#if (DELIB_STDACTR_DGKCAL_FEAT >= 1)
static SrvB_SWTmrS32 SCtPmp2_tmrDiagGrdKey;
static SrvB_SWTmrS32 SCtPmp2_tmrDebDGK;
#endif
#if (PWMOUTCAL_FEAT == 1)
	/* Setting up static data for Power stage errors diagnosis
	*  Name of diagnosis signal class of type DiaAcr_DiagSigClass_t : stdPsDiag  
	*  Number of errors to be handled                               : NUM_STDACTR_PWRSTGERR_DIAG  */
	DiaActr_DiagSig(SCtPmp2_stdPwmPsDiag, NUM_STDACTR_PWRSTGERR_DIAG); 
#endif
#if (DIGOUTCAL_FEAT == 1)
	/* Setting up static data for Power stage errors diagnosis
	*  Name of diagnosis signal class of type DiaAcr_DiagSigClass_t : stdPsDiag  
	*  Number of errors to be handled                               : NUM_STDACTR_PWRSTGERR_DIAG  */
	DiaActr_DiagSig(SCtPmp2_stdDigPsDiag, NUM_STDACTR_PWRSTGERR_DIAG); 
#endif

/**************************************************************************************************/

#if(HBROUTCAL_FEAT == 1)
/* MISRA RULE 8.7 VIOLATION: Possibility to reuse the static variables across other processes hence the variables are made static globally*/
DiaActr_ElecHBrdgDiagDef(SCtPmp2_DiaHbrSig,10)
#endif

#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (DELIB_STDACTR_MSERRCOM_FEAT == 1))
/*Local array containing diagnostic fault paths in the Master Slave failure couple coordinator    */
static const DSM_DFCType *DFC_SCtPmp2MSErr_pcs[STDACTR_DFC_NUMDFC] =
{ &DFC_SCtPmp2SCB, &DFC_SCtPmp2SCG, &DFC_SCtPmp2OL, &DFC_SCtPmp2OvrTemp,
#if (DELIB_STDACTR_DGKCAL_FEAT >= 1)
        &DFC_SCtPmp2DiagGrdKey1,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 2)
        &DFC_SCtPmp2DiagGrdKey2,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 3)
        &DFC_SCtPmp2DiagGrdKey3,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 4)
        &DFC_SCtPmp2DiagGrdKey4,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 5)
        &DFC_SCtPmp2DiagGrdKey5,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 6)
        &DFC_SCtPmp2DiagGrdKey6,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 7)
        &DFC_SCtPmp2DiagGrdKey7,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 8)
        &DFC_SCtPmp2DiagGrdKey8,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 9)
        &DFC_SCtPmp2DiagGrdKey9,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 10)
        &DFC_SCtPmp2DiagGrdKey10,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 11)
        &DFC_SCtPmp2DiagGrdKey11,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 12)
        &DFC_SCtPmp2DiagGrdKey12,
#else
        NULL,
#endif
#if (HBROUTCAL_FEAT == 1)
        &DFC_SCtPmp2HBrgOpnLd,
        &DFC_SCtPmp2HBrgOvrTemp,
        &DFC_SCtPmp2HBrgOvrCurr,
        &DFC_SCtPmp2HBrgTempOvrCurr,
        &DFC_SCtPmp2HBrgUndrVltg,
        &DFC_SCtPmp2HBrgShCirOvrLd,
        &DFC_SCtPmp2HBrgShCirBatt1,
        &DFC_SCtPmp2HBrgShCirBatt2,
        &DFC_SCtPmp2HBrgShCirGnd1,
        &DFC_SCtPmp2HBrgShCirGnd2,
#else
        NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,
#endif
#if (STDACTRCLDSTRT_FEAT == 1) && (PWMOUTCAL_FEAT == 1) && (DELIB_STDACTR_DGKCAL_FEAT>= 1)
        &DFC_SCtPmp2CtrlDeCld,
#else
        NULL,
#endif
#if (STDACTRCLDSTRT_FEAT == 1) && (DELIB_STDACTR_DGKCAL_FEAT>0)
        &DFC_SCtPmp2JamVlv,
#else
        NULL,
#endif
#if (STDACTRCLDSTRT_FEAT == 1) && (DELIB_STDACTR_DGKCAL_FEAT>0) && (OBD_RHUSTD_FEAT == 1)
        &DFC_SCtPmp2JamVlvRHU,
#else
        NULL,
#endif
#if (STDACTRCLDSTRT_FEAT == 1) && (DELIB_STDACTR_DGKCAL_FEAT>0)
        &DFC_SCtPmp2JamVlvAltv,
#else
        NULL,
#endif
#if (DIAFADEOUT_FEAT==1)
        &DFC_SCtPmp2OLTmp,
#else
        NULL,
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT>0)
        &DFC_SCtPmp2DiagGrdKeyErr,
#else
        NULL,
#endif
#if (PLAUSIBILITY_FEAT==1)
        &DFC_SCtPmp2CtrlDeMax,
#else
        NULL,
#endif
#if (PLAUSIBILITY_FEAT==1)
        &DFC_SCtPmp2CtrlDeMin,
#else
        NULL,
#endif
#if (PLAUSIBILITY_FEAT==1)
        &DFC_SCtPmp2PyFbSigErr,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>0) && OBD_RHUSTD_FEAT == 1)
        &DFC_SCtPmp2DiagGrdKeyErrRHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>0) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey1RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>1) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey2RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>2) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey3RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>3) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey4RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>4) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey5RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>5) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey6RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>6) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey7RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>7) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey8RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>8) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey9RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>9) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey10RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>10) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey11RHU,
#else
        NULL,
#endif
#if ((DELIB_STDACTR_DGKCAL_FEAT>11) && (OBD_RHUSTD_FEAT == 1))
        &DFC_SCtPmp2DiagGrdKey12RHU,
#else
        NULL,
#endif
        };
#endif

void SCtPmp2_StdActrVDMon_Proc(void)
{
    /**************************************************************************************************/
    /*                                                                                                */
    /*    Locals declaration                                                                          */
    /*                                                                                                */
    /**************************************************************************************************/

    DELib_StdActr_VDMonMsg VDMonMsg;
	DELib_StdActr_VDMon_mp  SCtPmp2_Monmp;

	#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (DELIB_STDACTR_MSERRCOM_FEAT == 1))
		int i;
	#endif //(HESRV_HETYP_SY == HESRV_MASTERSLAVE) && DELIB_STDACTR_MSERRCOM_FEAT == 1)

    /******************************************************************************************************/
#if(DELIB_TWINFLOW == DELIB_TWINFLOWB2)
    if ((HESrv_swtScndFlwActv_C != FALSE) || (HESRV_ENASCNDFLW_SY != 0))
#endif
    {/*For master slave*/
        if (SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENABLE_31))
        {

#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (DELIB_STDACTR_MSERRCOM_FEAT == 1))
            VDMonMsg.stMSErr = &SCtPmp2_stMSErr;
#endif

            /* Position sensor connected to this ECU */
#if (((PWMOUTCAL_FEAT == 1) || (HBROUTCAL_FEAT == 1)) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))

            if ((HESrv_stMSid == SCtPmp2_O_P_MSLOC)||
                    (SCtPmp2_O_P_MSLOC == HESRV_LOCAL))

#endif

            /* Position sensor connected to this ECU */
#if ((DIGOUTCAL_FEAT == 1) && (HESRV_HETYP_SY == HESRV_MASTERSLAVE))
            if ((HESrv_stMSid == SCtPmp2_O_D_MSLOC) ||
                    (SCtPmp2_O_D_MSLOC == HESRV_LOCAL))

#endif
            { /*MSLOC*/
#if (PWMOUTCAL_FEAT == 1)
                VDMonMsg.sig_O_P = SCtPmp2_O_P;
                		VDMonMsg.stdPwmOutPsDiag = &SCtPmp2_psDiagPwmOut;
				VDMonMsg.stdPwmPsDiag	= &SCtPmp2_stdPwmPsDiag;
				VDMonMsg.pwmout = &SCtPmp2_PwmOut;
				
            	#if(DIAGCURRENA_FEAT == 1)
		VDMonMsg.stDiagCurr = SCtPmp2_stDiagCurr;
		VDMonMsg.swtDiagCurrMsk_C = SCtPmp2_swtDiagCurrMsk_C;
            	#endif		
#endif
#if ((PWMOUTCAL_FEAT) == 1 || (DIGOUTCAL_FEAT) == 1) 
                SCtPmp2_Monstat.tmrDiaLimDtyCyc = &SCtPmp2tmrDiaLimDtyCyc;			
				VDMonMsg.CoEng_st_loc = CoEng_st;
				VDMonMsg.stPwrStgEnaCond  = &SCtPmp2_stPwrStgEnaCond;	
				VDMonMsg.stErrInfo =  &SCtPmp2_stErrInfo;
#endif

#if (HBROUTCAL_FEAT == 1)
                VDMonMsg.stHbrOLDiagExtReq = SCtPmp2_stHbrOLDiagExtReq;
                VDMonMsg.stHbrOLDiagStMac = &SCtPmp2_stHbrOLDiagStMac;
                VDMonMsg.StdHbrCal = &SCtPmp2_StdHbrCal;
                VDMonMsg.StdHbrDiaCal = &SCtPmp2_StdHbrDiaCal;
                VDMonMsg.hBrgOpnLd = DFC_SCtPmp2HBrgOpnLd;
                VDMonMsg.hBrgOvrCurr = DFC_SCtPmp2HBrgOvrCurr;
                VDMonMsg.hBrgTempOvrCurr = DFC_SCtPmp2HBrgTempOvrCurr;
                VDMonMsg.hBrgOvrTemp = DFC_SCtPmp2HBrgOvrTemp;
                VDMonMsg.hBrgUndrVltg = DFC_SCtPmp2HBrgUndrVltg;
                VDMonMsg.hBrgShCirOvrLd = DFC_SCtPmp2HBrgShCirOvrLd;
                VDMonMsg.hBrgShCirBatt1 = DFC_SCtPmp2HBrgShCirBatt1;
                VDMonMsg.hBrgShCirBatt2 = DFC_SCtPmp2HBrgShCirBatt2;
                VDMonMsg.hBrgShCirGnd1 = DFC_SCtPmp2HBrgShCirGnd1;
                VDMonMsg.hBrgShCirGnd2 = DFC_SCtPmp2HBrgShCirGnd2;
                VDMonMsg.sig_O_HBR = SCtPmp2_O_HBR;
                SCtPmp2_Monstat.StdHbrgSig = &SCtPmp2_DiaHbrSig;
                SCtPmp2_Monstat.tmrOpnLd = &SCtPmp2tmrOpnLd;
#endif
#if (STDACTRCLDSTRT_FEAT == 1)
				
				VDMonMsg.CldStrtCal = &SCtPmp2_CldStrtCal;
				VDMonMsg.tiAftStrt_CUR 	= SCtPmp2_tiAftStrt_CUR; 
	            VDMonMsg.tEngCld_CUR 	= SCtPmp2_tEngCld_CUR;
	#if (DELIB_STDACTR_DGKCAL_FEAT >= 1)
	            VDMonMsg.vVehMax_C      = SCtPmp2_vVehMax_C;
				VDMonMsg.tEngHeat_CUR   = SCtPmp2_tEngHeat_CUR;
				VDMonMsg.VehV           = VehV_v;
				VDMonMsg.stHotLmp       = Telltl_stHotLmp;
				VDMonMsg.DFCJamVlv      = DFC_SCtPmp2JamVlv;
				#if (OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCJamVlvRHU   = DFC_SCtPmp2JamVlvRHU;
			    #endif
				VDMonMsg.DFCJamVlvAltv  = DFC_SCtPmp2JamVlvAltv;
				VDMonMsg.FIdAdvDGKJam   = FId_SCtPmp2DiagGrdKeyAdvJam;
				VDMonMsg.CtrlDeCld 	= DFC_SCtPmp2CtrlDeCld;
	#endif
#endif
				VDMonMsg.EnvT_t_loc = EnvT_t;
				VDMonMsg.CldStrtParam.CoEng_tiNormal_loc 	= CoEng_tiNormal;
#if (STDACTRATSRLS_FEAT == 1)				
				VDMonMsg.ATSCal         			= &SCtPmp2_ATSCal;
				VDMonMsg.ATSParam.Epm_nEng_loc  	= Epm_nEng;
				VDMonMsg.ATSParam.EngDa_tEng_loc  	= EngDa_tEng;
				VDMonMsg.ATSParam.VehV_v_loc  		= VehV_v;
				VDMonMsg.ATSParam.BattU_u_loc  		= BattU_u;
				VDMonMsg.TECU_t_loc  				= TECU_t;
				VDMonMsg.ATSParam.OilP_p_loc  		= OilP_p;
				VDMonMsg.ATSParam.FidATSRls      	= FId_SCtPmp2ATSRls;
#endif
#if(TECU_TMSGFMT_SC == 2 && STDACTRATSRLS_FEAT == 1)
				VDMonMsg.numECUTSel_C  	= SCtPmp2_numECUTSel_C;
#endif				
				VDMonMsg.dsqactr = DSQ_SCtPmp2ActrActv;
#if (DIGOUTCAL_FEAT == 1)
                VDMonMsg.sigdig_O_D = SCtPmp2_O_D;
				VDMonMsg.stdDigOutPsDiag = &SCtPmp2_psDiagDigOut;
				VDMonMsg.stdDigPsDiag	= &SCtPmp2_stdDigPsDiag;			
#endif
#if (DIAFADEOUT_FEAT == 1)
                VDMonMsg.diafadeout = &SCtPmp2_DiaFadOut;
                VDMonMsg.diafadeoutcal = &SCtPmp2_StdDiaCal;
                VDMonMsg.FidDiaFadeOut = FId_SCtPmp2DiaFadeOut;
#endif
                VDMonMsg.DevLib_stPwrStgEnaCond_loc = DevLib_stPwrStgEnaCond;
                VDMonMsg.BattU_facCor_loc = BattU_facCor;
#if ((PWMOUTCAL_FEAT == 1) || (DIGOUTCAL_FEAT == 1))
                VDMonMsg.scb = DFC_SCtPmp2SCB;
                VDMonMsg.scg = DFC_SCtPmp2SCG;
                VDMonMsg.ol = DFC_SCtPmp2OL;
                VDMonMsg.ovrTemp = DFC_SCtPmp2OvrTemp;
#if(SWSHARING_FEAT == 0)
                VDMonMsg.dsqSens = DSQ_SCtPmp2Sens;
#endif
#endif
#if(DELIB_RQONE00446098_SC == 1 && DELIB_STDACTR_DGKCAL_FEAT > 0)
                VDMonMsg.FidQlyActrRed = FId_SCtPmp2QlyActrRed;
                VDMonMsg.FidQlyActrInvld = FId_SCtPmp2QlyActrInvld;
                VDMonMsg.stSensDSQ = SCtPmp2_stSensDSQ;
#endif
                VDMonMsg.dsq = DSQ_SCtPmp2Actr;
                VDMonMsg.rPs = SCtPmp2_rPs;
                VDMonMsg.stMon = &SCtPmp2_stMon;
#if(COORDISBL_FEAT == 0)				
                VDMonMsg.stMonCo = SCtPmp2_stMonCo;
#else
				VDMonMsg.stMonCo = 0;
#endif	/*#if(COORDISBL_FEAT == 0)*/			 
                VDMonMsg.stMonDDSens = SCtPmp2_stMonDDSens;
                VDMonMsg.stPs = SCtPmp2_stPs;
#if(COORDISBL_FEAT == 0)				
                VDMonMsg.o_s_Ats = SCtPmp2_O_S_ATS;
#endif				
				VDMonMsg.o_dtycyc_s_Ats = SCtPmp2_DTYCYC_O_S_ATS;
                VDMonMsg.FidMon = FId_SCtPmp2Mon;
                VDMonMsg.FidPwrStg = FId_SCtPmp2PwrStg;

#if (DIAFADEOUT_FEAT == 1)
                VDMonMsg.olTmp = DFC_SCtPmp2OLTmp;
                VDMonMsg.StdActrDiag.ActrElec_OlTmp = DFC_SCtPmp2OLTmp;
                VDMonMsg.StdActrDiag.ActrElec_Ol = DFC_SCtPmp2OL;
                VDMonMsg.tiSwtOff = &SCtPmp2_tiSwtOff;
                VDMonMsg.ctOLCnf = &SCtPmp2_ctOLCnf;
                VDMonMsg.stOLCnf = &SCtPmp2_stOLCnf;
                VDMonMsg.stOLActv = &SCtPmp2_stOLActv;
                VDMonMsg.StdActrDiag.Fid_ActrElecOLActv = FId_SCtPmp2OLActv;
#endif

#if (CODAVL_FEAT == 1)
                VDMonMsg.bCodAvl = SCtPmp2_bCodAvl;
#endif

#if (OBD_RHUSTD_FEAT == 1)
    SCtPmp2_DeLibObd_static.DELibtmrMonRHU = 0;
#endif

#if (RHUSTGYPRS_SY == 1 && OBD_RHUSTD_FEAT == 1 )


                SCtPmp2_stOBD = OBD_ModeIMPL(&SCtPmp2_DeLibObd_static
                        ,SCtPmp2_stOBD
                        ,SCtPmp2_OBDStdCal.tiDebStOpModeRHU_C
#if((CMBTYP_SY == CMBTYP_GS))
                        ,EGSys_bCH
#else
                        ,0
#endif
                        ,SCtPmp2_OBDStdCal.stOpModeMskExtRHU_C
                        ,CSERS_stRlsMonRhu
                );

                VDMonMsg.stObd = SCtPmp2_stOBD;


#endif

#if (DELIB_STDACTR_DGKCAL_FEAT >= 1)
				VDMonMsg.DGKSelf = &SCtPmp2_DiagGrdKey;
				VDMonMsg.DGKDiagmsg.tmrDiagGrdKey = &SCtPmp2_tmrDiagGrdKey;
				VDMonMsg.DGKDiagmsg.numDiagGrdKeyWin = DELIB_STDACTR_DGKCAL_FEAT;
				VDMonMsg.DGKDiagmsg.stWinDiagGrdKey = &SCtPmp2_stMonDiagGrdKey;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKeyErr = DFC_SCtPmp2DiagGrdKeyErr;
				VDMonMsg.DGKDiagmsg.scg = DFC_SCtPmp2SCG;
				VDMonMsg.DGKDiagmsg.PsErr = FId_SCtPmp2PsErr;
				VDMonMsg.DGKDiagmsg.CircErr = FId_SCtPmp2CircErr;
				VDMonMsg.DGKDiagmsg.prmWin[0] = &SCtPmp2_DiagGrdKeyWinCal1;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[0] = DFC_SCtPmp2DiagGrdKey1;
				VDMonMsg.DGKDiagmsg.prm = &SCtPmp2_DiagGrdKeyCal;
                VDMonMsg.DGKDiagmsg.tmrDebDGK = &SCtPmp2_tmrDebDGK;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[0] = DFC_SCtPmp2DiagGrdKey1RHU;
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyErrRHU = DFC_SCtPmp2DiagGrdKeyErrRHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 2)
				VDMonMsg.DGKDiagmsg.prmWin[1] = &SCtPmp2_DiagGrdKeyWinCal2;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[1] = DFC_SCtPmp2DiagGrdKey2;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[1] = DFC_SCtPmp2DiagGrdKey2RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 3)
				VDMonMsg.DGKDiagmsg.prmWin[2] = &SCtPmp2_DiagGrdKeyWinCal3;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[2] = DFC_SCtPmp2DiagGrdKey3;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[2] = DFC_SCtPmp2DiagGrdKey3RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 4)
				VDMonMsg.DGKDiagmsg.prmWin[3] = &SCtPmp2_DiagGrdKeyWinCal4;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[3] = DFC_SCtPmp2DiagGrdKey4;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[3] = DFC_SCtPmp2DiagGrdKey4RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 5)
				VDMonMsg.DGKDiagmsg.prmWin[4] = &SCtPmp2_DiagGrdKeyWinCal5;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[4] = DFC_SCtPmp2DiagGrdKey5;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[4] = DFC_SCtPmp2DiagGrdKey5RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 6)
				VDMonMsg.DGKDiagmsg.prmWin[5] = &SCtPmp2_DiagGrdKeyWinCal6;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[5] = DFC_SCtPmp2DiagGrdKey6;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[5] = DFC_SCtPmp2DiagGrdKey6RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 7)
				VDMonMsg.DGKDiagmsg.prmWin[6] = &SCtPmp2_DiagGrdKeyWinCal7;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[6] = DFC_SCtPmp2DiagGrdKey7;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[6] = DFC_SCtPmp2DiagGrdKey7RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 8)
				VDMonMsg.DGKDiagmsg.prmWin[7] = &SCtPmp2_DiagGrdKeyWinCal8;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[7] = DFC_SCtPmp2DiagGrdKey8;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[7] = DFC_SCtPmp2DiagGrdKey8RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 9)
				VDMonMsg.DGKDiagmsg.prmWin[8] = &SCtPmp2_DiagGrdKeyWinCal9;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[8] = DFC_SCtPmp2DiagGrdKey9;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[8] = DFC_SCtPmp2DiagGrdKey9RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 10)
				VDMonMsg.DGKDiagmsg.prmWin[9] = &SCtPmp2_DiagGrdKeyWinCal10;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[9] = DFC_SCtPmp2DiagGrdKey10;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[9] = DFC_SCtPmp2DiagGrdKey10RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 11)
				VDMonMsg.DGKDiagmsg.prmWin[10] = &SCtPmp2_DiagGrdKeyWinCal11;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[10] = DFC_SCtPmp2DiagGrdKey11;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[10] = DFC_SCtPmp2DiagGrdKey11RHU;
				#endif
#endif
#if (DELIB_STDACTR_DGKCAL_FEAT >= 12)
				VDMonMsg.DGKDiagmsg.prmWin[11] = &SCtPmp2_DiagGrdKeyWinCal12;
				VDMonMsg.DGKDiagmsg.DFCDiagGrdKey[11] = DFC_SCtPmp2DiagGrdKey12;
				#if(OBD_RHUSTD_FEAT == 1)
				VDMonMsg.DFCSelmsg.DFCDiagGrdKeyRHU[11] = DFC_SCtPmp2DiagGrdKey12RHU;
				#endif
#endif

#if (STDACTRPNP_FEAT == 1)
                VDMonMsg.CodVarMsk = CODVAR_MSK_SCTPMP2_BP;
#endif

#if (PLAUSIBILITY_FEAT == 1)
                VDMonMsg.CtrlDeMax = DFC_SCtPmp2CtrlDeMax;
                VDMonMsg.CtrlDeMin = DFC_SCtPmp2CtrlDeMin;
                VDMonMsg.PyFbSigErr = DFC_SCtPmp2PyFbSigErr;
                VDMonMsg.FidPy = FId_SCtPmp2Py;
                VDMonMsg.stPlaus = &SCtPmp2_stPlaus;
                VDMonMsg.FidPy = FId_SCtPmp2Py;
#endif
		VDMonMsg.BattU_u_loc	=	BattU_u;
		VDMonMsg.stActrAvlDSQ_C	=	SCtPmp2_stActrAvlDSQ_C;
#if (DIGOUTCAL_FEAT == 1)
		#if ((DIAGCURRENA_FEAT == 1) && (ECU_GEN_SY !=6))
		if(SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
            	{		
                	if(SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAGCURR_BP))
                	{
                	    if(SrvB_GetBitU8_B(SCtPmp2_stDiagCurr, DELIB_STDIAGCURR_SWT_BP) && SrvB_GetBitU8_B(SCtPmp2_swtDiagCurrMsk_C, DELIB_STDIAGCURR_SWT_BP))
                	    {
			    	SCtPmp2_Monstat.stOLcurrSwOn = 0xFF;	
				if((SCtPmp2_Monstat.stOLcurrSwOff != 0x00) && (SCtPmp2_Monstat.stOLcurrSwOff != 0x02))
				{
					SCtPmp2_Monstat.stOLcurrSwOff = Dio_OLcurr_SwOff(SCtPmp2_O_D);		
				}
                	    }
                	    else
                	    {
				SCtPmp2_Monstat.stOLcurrSwOff = 0xFF;			    	
				if((SCtPmp2_Monstat.stOLcurrSwOn != 0x00) && (SCtPmp2_Monstat.stOLcurrSwOn != 0x02))
				{
					SCtPmp2_Monstat.stOLcurrSwOn = Dio_OLcurr_SwOn(SCtPmp2_O_D);
				}
                	    }

                	    if(SrvB_GetBitU8_B(SCtPmp2_stDiagCurr, DELIB_STDIAGCURR_OLSCG_BP) && SrvB_GetBitU8_B(SCtPmp2_swtDiagCurrMsk_C, DELIB_STDIAGCURR_OLSCG_BP))
                	    {
								DiaActr_ElecPsDiagErrorCfgOL(&SCtPmp2_stdDigPsDiag,TRUE,TRUE);
								DiaActr_ElecPsDiagErrorCfgSCG(&SCtPmp2_stdDigPsDiag,TRUE,TRUE);
               	 	    }
               	 	    else
               	 	    {
								DiaActr_ElecPsDiagErrorCfgOL(&SCtPmp2_stdDigPsDiag,FALSE,FALSE);
								DiaActr_ElecPsDiagErrorCfgSCG(&SCtPmp2_stdDigPsDiag,FALSE,FALSE);
						}
					
               	 	}
		}
        #endif //(DIAGCURRENA_FEAT == 1) && (ECU_GEN_SY !=6)
#endif
                DELib_StdActrVDMon(&VDMonMsg,
            #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1))
			#if (DELIB_STDACTR_MSERRCOM_FEAT == 1)
                        &SCtPmp2_MSErrCal,
			#else
			NULL,
#endif
#endif
                        &SCtPmp2_StdCal, SCtPmp2_swtConfC, SCtPmp2_swtConf2C,&SCtPmp2_Monstat, &SCtPmp2_Monmp, DT);


            } /*MSLOC*/
			
	 SCtPmp2_selfDiagPostDrv_mp = SCtPmp2_Monmp.selfDiagPostDrv_mp;
	 #if((DIAGCURRENA_FEAT == 1) && (ECU_GEN_SY == 6))
	 SCtPmp2_selfDiagPostDrv_mp = SCtPmp2_Monmp.stOlCurrReq_mp;
	 #endif //DIAGCURRENA_FEAT == 1 && ECU_GEN_SY == 6
#if(ECU_GENR_SY == 6)
	if (SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DTYLIMON_BP))
	{
		if(SCtPmp2_Monmp.selfDiagPostDrv_mp) //part of local structure and not a measurement point. therefore it can be read
		{
			rba_SyC_User_SCtPmp2_stdactrvdmon_RequestProlong_PostDrive();
		}
		else
		{
			rba_SyC_User_SCtPmp2_stdactrvdmon_ReleaseProlong_PostDrive();
		}
	}
#endif

#if(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#if ((DIGOUTCAL_FEAT == 1) )
            if (!((HESrv_stMSid == SCtPmp2_O_D_MSLOC) ||
                            (SCtPmp2_O_D_MSLOC == HESRV_LOCAL)))

#endif
            /* Position sensor connected to this ECU */
#if ((PWMOUTCAL_FEAT == 1) || (HBROUTCAL_FEAT == 1))

            if (!((HESrv_stMSid == SCtPmp2_O_P_MSLOC)||
                            (SCtPmp2_O_P_MSLOC == HESRV_LOCAL)))

#endif
            {/*MSLOC*/

			#if (DELIB_STDACTR_MSERRCOM_FEAT == 1)
                /* No M/S CAN error exist */
                if (DSM_GetDscPermission(FId_SCtPmp2MSCANErr) != FALSE)
                {
                    /* write current state of DFC, depends on Com message */
                    for (i = 0; i < STDACTR_DFC_NUMDFC; i++)
                    {
if                    (DFC_SCtPmp2MSErr_pcs[i] != NULL)
                    {
                        (void)DSM_RepCheck(*DFC_SCtPmp2MSErr_pcs[i],
                        (SrvB_GetBit(Com_stMSErrSCtPmp2,
                                        ActrLib_MSErr(&SCtPmp2_MSErrCal,i))) ?
                        DSM_FAULT_PERCENT_100 : DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        (SrvB_GetBit(Com_stMSErrSCtPmp2,
                                        ActrLib_MSErr(&SCtPmp2_MSErrCal,i))) ?
                        DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00,
                        0);
                    }
                }
            }
			#endif //DELIB_STDACTR_MSERRCOM_FEAT == 1
        }/*MSLOC*/
#endif /*#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE))*/

    } //Swtconf
}/*For MasterSlave*/

} //Proc

void SCtPmp2_VDMon_Ini(void)
{

    /*******************************************************************************/
//Local Variable Declaration
    /*******************************************************************************/
#ifdef B1_AND_SINGLE_CODE
#if (DIAFADEOUT_FEAT == 1)
    DELIB_DIAFADOUTMSG_IMPL DiaFadMsg;
#endif
#endif

#if(HBROUTCAL_FEAT == 1)
    uint8 temp; /*temperory variable to avoid misra warning of unused return value*/
#endif

    /**************************************************************************/
//Message Initilizations
    /**************************************************************************/
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (DELIB_STDACTR_MSERRCOM_FEAT == 1)
    SCtPmp2_stMSErr = 0;
#endif

#if (HBROUTCAL_FEAT == 1)
    SCtPmp2_stHbrOLDiagStMac = 0;
#endif

    SCtPmp2_stMon = 0;

#if (DIAFADEOUT_FEAT == 1)
    SCtPmp2_tiSwtOff = 0;
    SCtPmp2_ctOLCnf = 0;
    SCtPmp2_stOLCnf = 0;
    SCtPmp2_stOLActv = 0;
#endif

#if (PLAUSIBILITY_FEAT == 1)
    SCtPmp2_stPlaus = 0;
#endif
#if ((PWMOUTCAL_FEAT) == 1 || (DIGOUTCAL_FEAT) == 1)
    SCtPmp2_stPwrStgEnaCond = 0;  
	SCtPmp2_stErrInfo = 0;
#endif
    /**************************************************************************************************/
	/*                                     PWM power stage diagnosis                                  */
    /**************************************************************************************************/
#if (PWMOUTCAL_FEAT == 1)
	/* Diagnosis signal initialisation */
	DiaActr_ElecPsDiagInitSig(&SCtPmp2_stdPwmPsDiag, SCtPmp2_O_P, DIAACTR_SIGTYPE_PWMOUT); 
	/* Diagnosis error initialisation - SCB*/
	DiaActr_ElecPsDiag_InitSCB(&SCtPmp2_stdPwmPsDiag, DFC_SCtPmp2SCB); 
	/* Diagnosis error initialisation - SCG*/
	DiaActr_ElecPsDiag_InitSCG(&SCtPmp2_stdPwmPsDiag, DFC_SCtPmp2SCG); 
	/* Diagnosis error initialisation - OT */
	DiaActr_ElecPsDiag_InitOT(&SCtPmp2_stdPwmPsDiag, DFC_SCtPmp2OvrTemp); 	
#if (DIAFADEOUT_FEAT == 1)
	/* Diagnosis error initialisation - OT */
	if ( SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP)) /***** Initalisation for diagnosis-fadeout *****/
    { 
	DiaActr_ElecPsDiag_InitOL(&SCtPmp2_stdPwmPsDiag, DFC_SCtPmp2OLTmp); 
	}
	else
	{
	DiaActr_ElecPsDiag_InitOL(&SCtPmp2_stdPwmPsDiag, DFC_SCtPmp2OL); 
	}
#else 
	DiaActr_ElecPsDiag_InitOL(&SCtPmp2_stdPwmPsDiag, DFC_SCtPmp2OL); 
	#endif 
#endif //#if (PWMOUTCAL_FEAT == 1)	
#if (DIGOUTCAL_FEAT == 1)
	/* Diagnosis signal initialisation */
	DiaActr_ElecPsDiagInitSig(&SCtPmp2_stdDigPsDiag, SCtPmp2_O_D, DIAACTR_SIGTYPE_DIGOUT); 
	/* Diagnosis error initialisation - SCB*/
	DiaActr_ElecPsDiag_InitSCB(&SCtPmp2_stdDigPsDiag, DFC_SCtPmp2SCB); 
	/* Diagnosis error initialisation - SCG*/
	DiaActr_ElecPsDiag_InitSCG(&SCtPmp2_stdDigPsDiag, DFC_SCtPmp2SCG); 
	/* Diagnosis error initialisation - OT */
	DiaActr_ElecPsDiag_InitOT(&SCtPmp2_stdDigPsDiag, DFC_SCtPmp2OvrTemp); 	
	
#if (DIAFADEOUT_FEAT == 1)
	/* Diagnosis error initialisation - OT */
	if ( SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP)) /***** Initalisation for diagnosis-fadeout *****/
    { 
	DiaActr_ElecPsDiag_InitOL(&SCtPmp2_stdDigPsDiag, DFC_SCtPmp2OLTmp); 
	}
	else
	{
	DiaActr_ElecPsDiag_InitOL(&SCtPmp2_stdDigPsDiag, DFC_SCtPmp2OL); 
	}
#else
	DiaActr_ElecPsDiag_InitOL(&SCtPmp2_stdDigPsDiag, DFC_SCtPmp2OL); 
#endif
#endif 
    /**************************************************************************/
//Static Variable Initilizations
    /**************************************************************************/

#if (DIAFADEOUT_FEAT == 1)
    if ( SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP)) /***** Initalisation for diagnosis-fadeout *****/
    { /****/
        DELIB_DIAFADOUT_IMPL_DiaFadOutRst(&SCtPmp2_DiaFadOut);
        DELIB_DIAFADOUT_IMPL_OlDiagRst(&SCtPmp2_DiaFadOut);
        DELIB_DIAFADOUT_IMPL_DiaFadOut_ini(&SCtPmp2_DiaFadOut,
                &DiaFadMsg);
        SCtPmp2_stOLCnf = DiaFadMsg.ActrElec_stOLCnf;
        //Diafadeout ini required
    }
#endif

#if (DELIB_STDACTR_DGKCAL_FEAT >= 1)
    DELib_DiagGrdKey_Inin(&SCtPmp2_DiagGrdKey);
#endif

#if ((PWMOUTCAL_FEAT) == 1 || (DIGOUTCAL_FEAT) == 1)    
    SCtPmp2tmrDiaLimDtyCyc.tiStrd = 0;
    SCtPmp2_Monstat.ststate = DELIB_STDACTRVDMON_DIGPWRSTGDIAG_START;
	SCtPmp2_Monstat.digDiagTry = 0;
	SCtPmp2_Monstat.stminruntimeactOld = 0;
	SCtPmp2_Monstat.stofftimeactOld = 0;	
#endif

#if((DIAGCURRENA_FEAT == 1) && ((PWMOUTCAL_FEAT == 1) || (DIGOUTCAL_FEAT == 1)) && (ECU_GEN_SY != 6))
	SCtPmp2_Monstat.stOLcurrSwOff = 0xFF;
	SCtPmp2_Monstat.stOLcurrSwOn = 0xFF;	
#endif
#if((DIAGCURRENA_FEAT == 1) && ((PWMOUTCAL_FEAT == 1) || (DIGOUTCAL_FEAT == 1)) && (ECU_GEN_SY == 6))
	SCtPmp2_Monstat.stOLcurrSwOff = E_NOT_OK ;
	SCtPmp2_Monstat.stOLcurrSwOn = E_NOT_OK ;
#endif

	SCtPmp2_Monstat.stBattVoltDeb.XOld = TRUE;

// Initilization of Electrical Hbridge Parameters

#if(HBROUTCAL_FEAT == 1)

    SCtPmp2tmrOpnLd.tiStrd = 0;

    /* Initialise H-Bridge Signal object */
    SCtPmp2_Monstat.StdHbrgSig = &SCtPmp2_DiaHbrSig;

    DiaActr_ElecHBrdgDiagSigIni(SCtPmp2_Monstat.StdHbrgSig,
            SCtPmp2_O_HBR/* H-Bridge output signal name */
    );

    /* If switchoff mode diagnosis required for OL */
    if ((Hbr_StSwtOffModeDiag (SCtPmp2_O_HBR) & HBR_SWTOFFDIAG_OL_MSK) != FALSE)
    {
        /* Set OL diagnosis mode to Switchoff mode */
        temp = DiaActr_ElecHBrdgDiag_SetOpenLoadMod(SCtPmp2_Monstat.StdHbrgSig,
                DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF);
    }

    /* Initialise H-Bridge Error objects */
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgShCirBatt1,
            DIAACTR_ELECHBRDGDIAG_ERRSCB1);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgShCirBatt2,
            DIAACTR_ELECHBRDGDIAG_ERRSCB2);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgShCirGnd1,
            DIAACTR_ELECHBRDGDIAG_ERRSCG1);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgShCirGnd2,
            DIAACTR_ELECHBRDGDIAG_ERRSCG2);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgShCirOvrLd,
            DIAACTR_ELECHBRDGDIAG_ERRSCOL);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgOvrTemp,
            DIAACTR_ELECHBRDGDIAG_ERROVERT);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgOpnLd,
            DIAACTR_ELECHBRDGDIAG_ERROPENLOAD);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgUndrVltg,
            DIAACTR_ELECHBRDGDIAG_ERRUNDRU);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgOvrCurr,
            DIAACTR_ELECHBRDGDIAG_ERRCURRLIMN);
    temp = DiaActr_ElecHBrdgDiagErrIni ( SCtPmp2_Monstat.StdHbrgSig,
            DFC_SCtPmp2HBrgTempOvrCurr,
            DIAACTR_ELECHBRDGDIAG_ERRCURRREDN);
#endif //HBROUTCAL_FEAT
    /**************************************************************************************************/
//Ini Calculations
    /**************************************************************************************************/
#if ((DELIB_STDACTR_DGKCAL_FEAT >= 1) && (PWMOUTCAL_FEAT == 1))
    if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_DIAGGRDKEY_BP))
    {
        DiaActr_ElecPsDiagErrorCfgSCG(&SCtPmp2_stdPwmPsDiag,FALSE,TRUE);
        /* To tell the ErrorHandler Function that DGK is used --> So the SCG error will be handled by the function for DGK (DevLib_DiaCtlLine) itself */
        
    }
#endif

    if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENABLE_31))
    {
        if (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP)
                || SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP)
                || SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))
        {
            SrvB_SetBitU32(&SCtPmp2_stMon, DELIB_STDACTR_STMON_ACTRAVL_BP);
        }
#if (CODAVL_FEAT == 1)
        if( (SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_FULLDEACTV_BP)
		|| SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_OLDEACTV_BP)
		|| SrvB_GetBitU32_B(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_PNPACTV_BP)
		) 
		&& (SCtPmp2_bCodAvl == FALSE))
        {
            SrvB_ClrBitU32(&SCtPmp2_stMon,DELIB_STDACTR_STMON_ACTRAVL_BP);
        }
#endif
    }
	if(SrvB_GetBitU32_B(SCtPmp2_stMon,DELIB_STDACTR_STMON_ACTRAVL_BP))
    {
		DSM_RepSignalQuality(DSQ_SCtPmp2ActrActv, SCtPmp2_StdCal.DSQActrPrs_C);
	}
	else
	{
		DSM_RepSignalQuality(DSQ_SCtPmp2ActrActv, SCtPmp2_StdCal.DSQActrAbsnt_C);
	}
	
	if(!(SrvB_GetBit(SCtPmp2_swtConfC, DELIB_STDACTR_SWTCONF_ENABLE_31)))
	{
		/* Report the Signal Quality to the DSM */
        DSM_RepSignalQuality(DSQ_SCtPmp2Actr, SCtPmp2_stActrDSQ_C);
	}
	
} //IniEnd
