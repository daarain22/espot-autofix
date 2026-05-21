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
#define 	MisfDet_AdpPrj_ModId					/* module identifier		*/

/* Include Headerfiles													*/
/* ===================													*/
#include	PROJECT_H		/* project specific header file				*/
							/*  (defined in MAKE-file)					*/
#include	<misfdet_adpprj.d>		/* DAMOS definitions and declarations:		*/
#include "misfdet.h"

/************** Definitions ****************/
#if (NUMCYLCAL_SY == 0)
#if (TOTALNUMEXHBNK_SY == 1)
        #define _BANKINDEX_     0u
    #else
        #define _BANKINDEX_     bankindex
#endif
    #define _SY_ZZBANK_  (SY_ZZBANK)
#else
    #define _SY_ZZBANK_  (KW_MisfDet_zzBank)
    #define _BANKINDEX_     bankindex
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
    #define ANZ_ADAP_ZYL  (( MISFDET_NUMCYLENG_SC /( 2UL-(MISFDET_NUMCYLENG_SC & 1UL)) ) - 1UL)
    #define ANZ_UNADAP_ZYL (MISFDET_NUMCYLENG_SC - ANZ_ADAP_ZYL)
	
	 #if (SY_DMDSEGV>0)
	    #define ANZ_AVR     17
    #if(ANZ_AVR > 37)
        #error >>>> 'ANZ_AVR' too big
    #endif
    #define ZYL_DELAY   (ANZ_AVR >> 1)
    #define ZYL_CORR    (ZYL_DELAY % MISFDET_NUMCYLENG_SC)
	
	#endif
#endif
/****************End of definitions**********/


/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/
void MisfDet_AdpPrj_ini (void);
#if(MDG1MSGCNCPT_SC >0)
void MisfDet_AdpPrj_IniEnd(void);
void MisfDet_AdpPrj_inisyn (void);
void MisfDet_AdpPrj_syn (void);
void MisfDet_AdpPrj_10ms(void);
void MisfDet_AdpPrj_20ms(void);
void MisfDet_AdpPrj_50ms(void);
void MisfDet_AdpPrj_100ms(void);
void MisfDet_AdpPrj_1000ms(void);
void MisfDet_AdpPrj_Proc_EngReStrt(void);
#endif


/****************************************************************
process: MisfDet_AdpPrj_ini(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_rini
#include "pragma.h"
void MisfDet_AdpPrj_ini (void)
{

#if (SY_DMDADAP == 0)
    tskdelay = TSKDELAY_SY;
#endif
#if(MDG1MSGCNCPT_SC >0)
#if(ECUNUM_SY >1 )
	{
		uint8 i;
		for (i=0;i<MISFDET_NUMCYLENG_SC;i++)
		{
			MisfDet_Cyl2EcuCyl_msg[i] = MisfDet_Cyl2EcuCyl[i];
		}
	}
#endif
#if (SY_DMDHSC > 0)
	afmimn_msg = afmimn;
	afmimx_msg = afmimx;
	afnmn_msg = afnmn;
	afnmx_msg = afnmx;
	#if (SY_DMDHSC > 2)
	afnmn_w_msg = afnmn_w;
	afnmx_w_msg = afnmx_w;
	#endif
#endif
	PUT_B_ivzabg1_msg(GET_B_ivzabg1);
	PUT_B_ivzkat1_msg(GET_B_ivzkat1);
	flgmdetyp_msg = flgmdetyp;
	
	/*dmdstp export variables */
	PUT_B_mdstop_msg(GET_B_mdstop);
	PUT_B_milstp_msg(GET_B_milstp);
	PUT_B_stpon_msg(GET_B_stpon);
	
/* variables from dmdfof */
#if (MISFDET_NUMCYLMAX_SC > 2)
	{
		uint32 i;
		for (i=0; i<(ANZ_ADAP_ZYL); i++)
		{
			fseof1_msg[i]   = fseof1[i] ;
			#if(SY_DMDSEGV > 0)
				fseof1kh_msg[i] = fseof1kh[i];
				fsof1kh_msg[i]  = fsof1kh[i] ;
			#endif
		}
	}
	PUT_B_fofr_msg(GET_B_fofr);
	PUT_B_fofreol_msg(GET_B_fofreol);
	fofresz_msg = fofresz ;
	fofsampidx_msg = fofsampidx ;
	#if (SY_DMDSEGV > 0)
		fofreszkh_msg = fofreszkh ;
	#endif
	#if(MISFDET_ADPNDATAEEP_SC == 0)
		fofstat_msg = fofstat ;
	#endif
#endif
	/*dmdadap export varaibes */
#if (SY_DMDADAP == 1)	
	fsr_w_msg[zzyllfb] = fsr_w[zzyllfb];
#endif
#endif	 	 
}
#define STOP_SECTION_Task_rini
#include "pragma.h"

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_inisyn(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_rinisyn
#include "pragma.h"
void MisfDet_AdpPrj_inisyn(void)
{
	
	PUT_B_milstp_msg(GET_B_milstp);
	PUT_B_stpon_msg(GET_B_stpon);
	
}
#define STOP_SECTION_Task_rinisyn
#include "pragma.h"

#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_IniEnd(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_rIniEnd
#include "pragma.h"
void MisfDet_AdpPrj_IniEnd (void)
{
	
	/*Exported variables from SSTDMD */
	tengdmd_msg = tengdmd;
	tengstdmd_msg = tengstdmd;
	
}
#define STOP_SECTION_Task_rIniEnd
#include "pragma.h"
#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_syn(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_rsyn
#include "pragma.h"
void MisfDet_AdpPrj_syn (void)
{

#if (TOTALNUMEXHBNK_SY > 1)
	uint8 bankindex;
#endif
#if(ECUNUM_SY == 1)                                                                  /* 100/_syn */
    #if (TOTALNUMEXHBNK_SY == 2)
        bankindex =((uint8)( (_SY_ZZBANK_>>zzyllfb) & 0x01));
    #endif
#else
        bankindex = MisfDet_Cyl2ExhBnk[zzyllfb];
#endif

	/* Exported variables from DMDDLU */
	PUT_B_dluerk_msg(GET_B_dluerk);
	PUT_B_dlutsk_msg(GET_B_dlutsk);
#if( (NUMCYLCAL_SY == 1) || (MISFDET_NUMCYLMAX_SC != 3) )	
	#if(MISFDET_NUMCYLMAX_SC != 5)
	dlurs_w_msg = dlurs_w;
	#endif
#endif
	
	/* Exported variables from DMDLAD */
	PUT_B_tnalu_msg(GET_B_tnalu);
	PUT_B_mderk_msg(GET_B_mderk);
#if ((SY_DMDPAT > 0) || (SY_DMDCYLID > 0 ) || (MISFDET_DISBL_ASD_SY > 0) )
	PUT_B_MisfCont_msg(GET_B_MisfCont);
#endif

	/* Exported variables from DMDLU */
	PUT_B_lutsk_msg(GET_B_lutsk);
#if(MISFDET_REDFCT_SC ==0)
	lums_w_msg = lums_w;
#endif
	lurs_w_msg = lurs_w;
	
	/* Exported variables from DMDLUA */
	luar_w_msg = luar_w;
	
	/*Exported varialbe from DSWES */
	//PUT_B_swe_s_msg(GET_B_swe_s);	
	
	PUT_B_cntmde_msg(GET_B_cntmde);
	PUT_B_ivzabg1_msg(GET_B_ivzabg1);
	PUT_B_ivzkat1_msg(GET_B_ivzkat1);
	PUT_B_kh1i_msg(GET_B_kh1i);
	PUT_B_mdarv_msg(GET_B_mdarv);
#if(ECUNUM_SY > 1) 
	PUT_B_mdarvt_msg(GET_B_mdarvt);
#endif
	PUT_B_mdkat_msg(GET_B_mdkat);
	flgmdetyp_msg = flgmdetyp;
	flgmdkatbnk_msg = flgmdkatbnk;
	flgtiab_msg = flgtiab;
#if(SY_GDIPFI == 0)
	#if(ECUNUM_SY > 1)
		flgtiabt_msg = flgtiabt;
	#endif
#endif
#if(SY_NG>1)
	fzabgsCng_w_msg = fzabgsCng_w;
	fzabgzylCng_w_msg[zzyllfb] = fzabgzylCng_w[zzyllfb];
#endif
	fzabgzyl_w_msg[zzyllfb] = fzabgzyl_w[zzyllfb];
	fzkatsb_w_msg[_BANKINDEX_]= fzkatsb_w[_BANKINDEX_];
	fzabgs_w_msg = fzabgs_w;
	fzkatzyl_w_msg[zzyllfb] = fzkatzyl_w[zzyllfb];

#if(SY_SCH>1)	
	fzmdzyls_w_msg[zzyllfb] = fzmdzyls_w[zzyllfb];
#endif
	fzmdzyl_w_msg[zzyllfb] = fzmdzyl_w[zzyllfb];
	ivzabg_w_msg = ivzabg_w;
	ivzkat_w_msg = ivzkat_w;
	MisfDet_cntrMisfCatNotWght_msg = MisfDet_cntrMisfCatNotWght;
#if(SY_SCH==1)
	zzuends_l_msg = zzuends_l;
#endif
	zzuend_l_msg = zzuend_l;
	
	/* dmdmon export variables*/
	
	//MisfDet_CntrItvlCritDsbcDmf_msg = MisfDet_CntrItvlCritDsbcDmf;
	//MisfDet_CntrItvlCritDsbcDmfLfTi_msg = MisfDet_CntrItvlCritDsbcDmfLfTi;
	//MisfDet_MeanDstBtwCritDsbcDmf_msg = MisfDet_MeanDstBtwCritDsbcDmf;
	//MisfDet_MeanTiBtwCritDsbcDmf_msg = MisfDet_MeanTiBtwCritDsbcDmf;
	//MisfDet_stMisfWoCritDsbcDmf_msg = MisfDet_stMisfWoCritDsbcDmf;
	
	/*dmdmstp export variables */
#if((SY_ZGST>0)||(SY_AFIMVAR==5))
	PUT_B_dmddiszg_msg(GET_B_dmddiszg);
#endif
	PUT_B_fofstp_msg(GET_B_fofstp);
#if(ECUNUM_SY==2) 
	PUT_B_fofstpt_msg(GET_B_fofstpt);
	PUT_B_fokstpt_msg(GET_B_fokstpt);
	PUT_B_fonstpt_msg(GET_B_fonstpt);
	PUT_B_lustopt_msg(GET_B_lustopt);
	PUT_B_milstpt_msg(GET_B_milstpt);
#endif
	PUT_B_fokstp_msg(GET_B_fokstp);
	PUT_B_fonstp_msg(GET_B_fonstp);
	PUT_B_lustop_msg(GET_B_lustop);
	PUT_B_lutsval_msg(GET_B_lutsval);
	PUT_B_mdnmn_msg(GET_B_mdnmn);
	PUT_B_milstp_msg(GET_B_milstp);
	PUT_B_stpon_msg(GET_B_stpon);
	PUT_B_swe_msg(GET_B_swe);
	lutsinvala_l_msg = lutsinvala_l;	
	
	/* Variables form DMDZMS */
#if (SY_DMDZMS > 0)
#if(SY_DMDCYLID > 0)
    PUT_B_TstMisfDD_msg(GET_B_TstMisfDD);
	zmstestcylidx_msg   = zmstestcylidx ;
#endif
zmscritflgstinj_msg = zmscritflgstinj ;
#endif
/* variables from DMDZAG */
#if (SY_DMDZAGVAR == 2)
	#if (SY_DMDCYLID > 0)
		dmdflginjdistst_msg = dmdflginjdistst ;
	#endif
	#if(SY_DMDZAG > 0)
		flgstign_msg = flgstign ;
		flgstign_w_msg = flgstign_w ;
		flgstinj_w_msg = flgstinj_w ;
	#endif
	#if ((SY_DMDZAG > 0) || (SY_DMDZMS == 0))
		flgstinj_msg = flgstinj ;
	#endif
	#if ((SY_GDIPFI > 0) && (SY_DMDZAG > 1))
		flgstinjpfi_w_msg = flgstinjpfi_w ;
	#endif
#endif
	/*variables from DMDFOF */
#if (SY_DMDSEGV > 0)
	PUT_B_fofrkh_msg(GET_B_fofrkh);
#endif
	PUT_B_fofr_msg(GET_B_fofr);
	PUT_B_folunw_msg(GET_B_folunw);
	fofstat_msg = fofstat; 
	tsk_l_msg   = tsk_l;
#if (MISFDET_NUMCYLMAX_SC > 2)
	#if (SY_DMDSEGV>0)
	{
		uint32 zzylfof;
  
        if(zzyldmd >= ZYL_CORR)    /* calculation of zzylfof */
        {
            zzylfof = zzyldmd - (uint8)ZYL_CORR;
        }
        else
        {
            zzylfof = zzyldmd + (uint8)(MISFDET_NUMCYLENG_SC - ZYL_CORR);
        }
		
		if(zzylfof >= ANZ_UNADAP_ZYL)
		{
			fsof1kh_msg[zzylfof-ANZ_UNADAP_ZYL] = fsof1kh[zzylfof-ANZ_UNADAP_ZYL];
		}
		flmxofkh_w_msg = flmxofkh_w ;
	}
	#endif
	PUT_B_fofreol_msg(GET_B_fofreol);
	PUT_B_fofadpen_msg(GET_B_fofadpen);
	PUT_B_fofrun_msg(GET_B_fofrun);
	fofresz_msg = fofresz ;
	fofsampidx_msg = fofsampidx ;
	miofof_w_msg = miofof_w;
	miufof_w_msg = miufof_w;
	nofof_w_msg = nofof_w;
	nufof_w_msg = nufof_w;
#endif

#if ((SY_DMDPAT > 0) || (SY_DMDCYLID > 0 ) || (MISFDET_DISBL_ASD_SY > 0) )
contmfcnt_msg[zzyllfb] = contmfcnt[zzyllfb];
#endif

#if (SY_DMDADAP == 1)
	/*dmdadap export variables */
	#if (SY_DMDZAG > 0)
		PUT_B_mdstim_msg(GET_B_mdstim);
	#endif
	flutskzy_w_msg[zzyllfb] = flutskzy_w[zzyllfb];
	lutskzyl_w_msg[zzyllfb] = lutskzyl_w[zzyllfb];
	lutsk_w_msg = lutsk_w;
	lutszyl_w_msg[zzyllfb] = lutszyl_w[zzyllfb];
	luts_w_msg = luts_w;
	zzyllfb_msg = zzyllfb;
#endif
#if (SY_DMDADAP == 1)
	{
	/*dmdadap export variables */
		uint32 i;
		i = (esst_smi04aduw+0x8000)>>16; 
		bitsadapr_msg[i] = bitsadapr[i];
	
		PUT_B_adapfsrst_msg(GET_B_adapfsrst);
		PUT_B_fonr_msg(GET_B_fonr);
		PUT_B_fsmxplsc_msg(GET_B_fsmxplsc);
		PUT_B_fsrnp_msg(GET_B_fsrnp);
		PUT_B_fsrstnp_msg(GET_B_fsrstnp);
		fonstat_msg = fonstat;
		fsr_w_msg[zzyllfb] = fsr_w[zzyllfb];
		idxfob_msg = idxfob;
	}
#endif

}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"
#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_10ms(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_r10ms
#include "pragma.h"
void MisfDet_AdpPrj_10ms(void)
{
	/*dmdmstp export variables */
	midmdgrad_w_msg = midmdgrad_w;
	/*dswec export variable*/
	#if(MISFDET_ROUGHROADTYP_SC == 5)
		PUT_B_swe_b_msg(GET_B_swe_b);
	#endif
		
}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"
#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_20ms(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_r20ms
#include "pragma.h"
void MisfDet_AdpPrj_20ms (void)
{
		/*Exported variables from BGRBS */
		//bsc_msg = bsc;
		
		/*Exported varialbe from DSWEC */
		//PUT_B_swe_c_msg(GET_B_swe_c);
	
		/*dswec export variables 
		PUT_B_swe_c_msg(GET_B_swe_c); */
	
		/*dmdstp export variables */
		PUT_B_mddrla_msg(GET_B_mddrla);
		PUT_B_mdmi_msg(GET_B_mdmi);
		
		/* Exported variables from SSTDMD */
	midmd_msg = midmd;
	midmd_w_msg = midmd_w;
	
#if (SY_DMDADAP == 1)
	{
	/*dmdadap export variables */
		
		PUT_B_fonresf_msg(GET_B_fonresf);
		PUT_B_fonrset_msg(GET_B_fonrset);
		fsrnpcnt_msg = fsrnpcnt;
	}
#endif		
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"
#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_50ms(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_r50ms
#include "pragma.h"
void MisfDet_AdpPrj_50ms (void)
{
#if(SY_SCH > 0)
	PUT_B_abgien_msg(GET_B_abgien);
#endif
	
	/*dmdstp export variables */
	PUT_B_mdnmx_msg(GET_B_mdnmx);
		
}
#define STOP_SECTION_Task_r50ms
#include "pragma.h"
#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_100ms(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
void MisfDet_AdpPrj_100ms (void)
{
	tengdmd_msg = tengdmd;
	tengstdmd_msg = tengstdmd;

#if(MISFDET_CYLSELVDI_SC==0)
	flgabfz_msg = flgabfz;
	#if(ECUNUM_SY >1)
		flgabfzt_msg = flgabfzt;
	#endif
#endif
#if ((SY_DMDZAG !=1) && (ECUNUM_SY >1))
	{
		uint8 i;
		for(i=0u; i<MISFDET_NUMCYLECU_SC; i++)
		{
			dfzCont_msg[i] = dfzCont[i];
		}
	}
#endif

#if(SY_BDE == 0)
	flgevok_msg = flgevok;
#endif
			
		/* dmdmon export variables  */
		//MisfDet_dstTotDmfDsbc_msg = MisfDet_dstTotDmfDsbc;
		//MisfDet_dstTotDmfDsbcSuspc_msg = MisfDet_dstTotDmfDsbcSuspc;
		//MisfDet_tiTotDmfDsbc_msg = MisfDet_tiTotDmfDsbc;
		//MisfDet_tiTotDmfDsbcSuspc_msg = MisfDet_tiTotDmfDsbcSuspc;
		
		/*dmdstp export variables */
	PUT_B_mdtnst_msg(GET_B_mdtnst);
		
		/*dmdfof export variablses */
#if (MISFDET_NUMCYLMAX_SC > 2)
	#if ((SY_HEV > 0) && (SY_FOFHEV > 0))
		mimnfof_w_msg = mimnfof_w;
		mimxfof_w_msg = mimxfof_w;
		nmnfof_w_msg  = nmnfof_w;
		nmxfof_w_msg  = nmxfof_w;
		priobbfof_msg = priobbfof;
	#endif
#endif
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"
#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_1000ms(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_r1000ms
#include "pragma.h"
void MisfDet_AdpPrj_1000ms (void)
{
	uint32 idx;
    /* Exported variables from DMDMON */
	PUT_B_milabg_msg(GET_B_milabg);
	PUT_B_milkat_msg(GET_B_milkat);
		

		/* dmdmon export variables  */
	//MisfDet_ratDstTotDmfDsbcSuspcToVehMilg_msg = MisfDet_ratDstTotDmfDsbcSuspcToVehMilg;
	//MisfDet_ratDstTotDmfDsbcToVehMilg_msg = MisfDet_ratDstTotDmfDsbcToVehMilg;
	//MisfDet_ratTiTotDmfDsbcSuspcToTotVehOperTi_msg = MisfDet_ratTiTotDmfDsbcSuspcToTotVehOperTi;
	//MisfDet_ratTiTotDmfDsbcToTotVehOperTi_msg = MisfDet_ratTiTotDmfDsbcToTotVehOperTi;
	//MisfDet_stMisfWoCritDsbcDmf_msg = MisfDet_stMisfWoCritDsbcDmf;
		
	/* variables from DMDFOF */

#if (MISFDET_NUMCYLMAX_SC > 2)
	PUT_B_fonresd_msg(GET_B_fonresd);
	for(idx=0; idx < ANZ_ADAP_ZYL; idx++)
	{
		fseof1_msg[idx]   = fseof1[idx];
	#if (SY_DMDSEGV > 0)
		fseof1kh_msg[idx] = fseof1kh[idx];
    #endif
    }
	#if (SY_DMDSEGV > 0)
		fofreszkh_msg = fofreszkh ;
	#endif
#endif
}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
#endif

#if(MDG1MSGCNCPT_SC >0)
/****************************************************************
process: MisfDet_AdpPrj_Proc_EngReStrt(void)
purpose: Provide messages interfaces
****************************************************************/
#define START_SECTION_Task_rini
#include "pragma.h"

#if (SY_DMDADAP == 1)
void    MisfDet_AdpPrj_Proc_EngReStrt(void)
{
   PUT_B_adpstpmf_msg(GET_B_adpstpmf);
   fsr_w_msg[zzyllfb] = fsr_w[zzyllfb];
}
#endif 

#define STOP_SECTION_Task_rini
#include "pragma.h"
#endif
