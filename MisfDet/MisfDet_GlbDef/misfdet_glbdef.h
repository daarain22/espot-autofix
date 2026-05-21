/*
 * misfdet_glbdef.h
 *
 *  Created on: 26.10.2012
 *      Author: pol2fe
 */

#ifndef MISFDET_GLBDEF_H_
#define MISFDET_GLBDEF_H_

#include <misfdet_glbdef.d>

#if (CMBTYP_SY == 0) /* DS */
    #if (NUMCYLCAL_SY == 0)
        #define MISFDET_NUMCYLENG_SC ((uint8)NUMCYLACT_SY)
        #define MISFDET_NUMCYLECU_SC ((uint8)(NUMCYLACT_SY / ECUNUM_SY))
    #else
        #define MISFDET_NUMCYLENG_SC ((uint8)Epm_numCyl)
        #define MISFDET_NUMCYLECU_SC ((uint8)(Epm_numCyl / ECUNUM_SY))
    #endif
#else /* (GS) */
    #if (NUMCYLCAL_SY == 0)
        #define MISFDET_NUMCYLENG_SC ((uint8)(NUMCYLACT_SY * ECUNUM_SY))
        #define MISFDET_NUMCYLECU_SC ((uint8)(NUMCYLACT_SY))
    #else
        #define MISFDET_NUMCYLENG_SC ((uint8)(Epm_numCyl * ECUNUM_SY))
        #define MISFDET_NUMCYLECU_SC ((uint8)Epm_numCyl)
    #endif
#endif

#define NUMCYL_CAL_OR_LTEQ_2 ((NUMCYLCAL_SY == 1) ||  (MISFDET_NUMCYLMAX_SC <=  2))
#define NUMCYL_CAL_OR_EQ_4   ((NUMCYLCAL_SY == 1) ||  (MISFDET_NUMCYLMAX_SC == 4))
#define NUMCYL_CAL_OR_GTEQ_4 ((NUMCYLCAL_SY == 1) ||  (MISFDET_NUMCYLMAX_SC >= 4))
#define NUMCYL_CAL_OR_ODD    ((NUMCYLCAL_SY == 1) ||  (MISFDET_NUMCYLMAX_SC == 3) || (MISFDET_NUMCYLMAX_SC == 5))
#define NUMCYL_CAL_OR_EVEN   ((NUMCYLCAL_SY == 1) || ((MISFDET_NUMCYLMAX_SC != 3) && (MISFDET_NUMCYLMAX_SC != 5)))


#if (NUMCYLCAL_SY == 0)
     #define IF_NUMCYL_GT_2 
     #define IF_NUMCYL_LTEQ_2 
     #define IF_NUMCYL_EQ_4
     #define IF_NUMCYL_GTEQ_4
     #define IF_NUMCYL_ODD 
     #define IF_NUMCYL_EVEN
#else
     #define IF_NUMCYL_GT_2     if(MISFDET_NUMCYLENG_SC > 2)
     #define IF_NUMCYL_LTEQ_2   if(MISFDET_NUMCYLENG_SC <= 2)
     #define IF_NUMCYL_EQ_4     if(MISFDET_NUMCYLENG_SC == 4)
     #define IF_NUMCYL_GTEQ_4   if(MISFDET_NUMCYLENG_SC >= 4)
     #define IF_NUMCYL_ODD      if((MISFDET_NUMCYLENG_SC == 3) || (MISFDET_NUMCYLENG_SC == 5))
     #define IF_NUMCYL_EVEN     if((MISFDET_NUMCYLENG_SC != 3) && (MISFDET_NUMCYLENG_SC != 5))
#endif 

#if ( MDG1MSGCNCPT_SC == 1)

	/* For FC : DMDDLU */
	#define GET_B_ll B_ll_msg
	
	
	/* For FC : DMDLAD */
	#define GET_B_autget GET_B_autget_msg
	#define GET_B_cvt GET_B_cvt_msg
	#define GET_B_kh GET_B_kh_msg
	#define gangi gangi_msg
	#define gangsist gangsist_msg
	#define tnst tnst_msg
	
	/*For FC : DMDLU */
	#define GET_B_cvoz GET_B_cvoz_msg
	#define GET_B_fa GET_B_fa_msg
	#define GET_B_koe GET_B_koe_msg
	#define GET_B_sch GET_B_sch_msg
	#define GET_B_vs GET_B_vs_msg
	#define GET_B_vvtnlf GET_B_vvtnlf_msg
	#define lurminstat lurminstat_msg
	#define rlgas_w rlgas_w_msg
	#define stbabgl stbabgl_msg
	#define tnst_w tnst_w_msg
	#define zwopt zwopt_msg
	#define GET_B_khakt GET_B_khakt_msg
	
	/*For FC : DMDLUA */
	#define GET_B_wk GET_B_wk_msg
	#define GET_B_wkr GET_B_wkr_msg
	
	/*For FC: SSTDMD */
	#define GET_B_gsch GET_B_gsch_msg
	#define miautget_w miautget_w_msg
	#define miist_w miist_w_msg
	#define tcylh tcylh_msg
	#define tcylhst tcylhst_msg

	/*For FC: BGRBS */
	#define GET_B_cdswe GET_B_cdswe_msg
	
	/*For FC: DSWEC */
	//<nothing>
	
	/*For FC: DSWES */
	//<nothing>
	
	/* mog4kor and bse4kor changes starts here */
	/* dmdmil messages */
	#define abmhdev 		abmhdev_msg 
	#define abmznd 			abmznd_msg
	#define GET_B_bz 		GET_B_bz_msg
	#define GET_B_cdmd		GET_B_cdmd_msg
	#define GET_B_cng		GET_B_cng_msg
	#define GET_B_gasts 	GET_B_gasts_msg
	#define GET_B_hos 		GET_B_hos_msg
	#define GET_B_kh 		GET_B_kh_msg
	#define GET_B_masterhw 	GET_B_masterhw_msg
	#define GET_B_mdarvc 	GET_B_mdarvc_msg
	#define GET_B_split 	GET_B_split_msg
	#define GET_B_tal		GET_B_tal_msg
	#define GET_B_talval	GET_B_talval_msg
	#define dfzContc		dfzContc_msg
	#define fethmnmx		fethmnmx_msg
	#define flgabfzc		flgabfzc_msg
	#define flgevokc		flgevokc_msg
	#define flgmdkatbnkc	flgmdkatbnkc_msg
	#define flgtiabc		flgtiabc_msg
	#define GET_InjSys_flgNoInjReq 	GET_InjSys_flgNoInjReq_msg
	#define rml				rml_msg
	#define splitng			splitng_msg
	#define tnst			tnst_msg
	#define zzhmb			zzhmb_msg
	
	/*dmdstp import variables */
	#define GET_B_asc_reg	GET_B_asc_reg_msg
	#define GET_B_asr		GET_B_asr_msg
	#define GET_B_autget	GET_B_autget_msg
	#define GET_B_cvoz		GET_B_cvoz_msg
	#define GET_B_cvt		GET_B_cvt_msg
	#define GET_B_cwzgst	GET_B_cwzgst_msg
	#define GET_B_dmbv		GET_B_dmbv_msg
	#define GET_B_dtest		GET_B_dtest_msg
	#define GET_B_eazgstv	GET_B_eazgstv_msg
	#define GET_B_eev		GET_B_eev_msg
	#define GET_B_esgcan	GET_B_esgcan_msg
	#define GET_B_ethadap	GET_B_ethadap_msg
	#define GET_B_ethnson	GET_B_ethnson_msg
	#define GET_B_evasel	GET_B_evasel_msg
	#define GET_B_evasldel  GET_B_evasldel_msg
	#define GET_B_faevzue	GET_B_faevzue_msg
	#define GET_B_fafonrm	GET_B_fafonrm_msg
	#define GET_B_fanwstaa	GET_B_fanwstaa_msg
	#define GET_B_fanwstae	GET_B_fanwstae_msg
	#define GET_B_fdr_reg	GET_B_fdr_reg_msg
	#define GET_B_fofstpc	GET_B_fofstpc_msg
	#define GET_B_fokstpc	GET_B_fokstpc_msg
	#define GET_B_fonstpc	GET_B_fonstpc_msg
	#define GET_B_gasreq	GET_B_gasreq_msg
	#define GET_B_gsch		GET_B_gsch_msg
	#define GET_B_hmbinst	GET_B_hmbinst_msg
	#define GET_B_hos		GET_B_hos_msg
	#define GET_B_hmbzylsy	GET_B_hmbzylsy_msg
	#define GET_B_injada	GET_B_injada_msg
	#define GET_B_khls		GET_B_khls_msg
	#define GET_B_koe		GET_B_koe_msg
	#define GET_B_lustopc	GET_B_lustopc_msg
	#define GET_B_milstpc	GET_B_milstpc_msg
	#define GET_B_msr		GET_B_msr_msg
	#define GET_B_sa		GET_B_sa_msg
	#define GET_B_sptngreq	GET_B_sptngreq_msg
	#define GET_B_sta		GET_B_sta_msg
	#define GET_B_su		GET_B_su_msg
	#define GET_B_su2		GET_B_su2_msg
	#define GET_B_swe_k		GET_B_swe_k_msg
	#define GET_B_swe_s		GET_B_swe_s_msg
	#define GET_B_vvtnlf	GET_B_vvtnlf_msg
	#define GET_B_wk		GET_B_wk_msg
	#define GET_B_wkauf		GET_B_wkauf_msg
	#define GET_B_wkr		GET_B_wkr_msg
	#define GET_B_zesync	GET_B_zesync_msg
	#define GET_B_zwget		GET_B_zwget_msg
	#define evz_austot		evz_austot_msg
	#define flamlu_w		flamlu_w_msg
	#define gangsist		gangsist_msg
	#define msntetev_w		msntetev_w_msg
	#define rlgas_w			rlgas_w_msg
	#define stbabgl			stbabgl_msg
	#define tnsezmot_w		tnsezmot_w_msg
	#define zzaehl			zzaehl_msg
	
	#if (SY_DMDADAP == 1)

	#define GET_B_dfonrst		GET_B_dfonrst_msg
	
	#if (BUEK_SY > 0)
	#define stdkgkupp			stdkgkupp_msg
	#endif

	#if (SY_SCH > 0)
	#define GET_B_zgst			GET_B_zgst_msg
	#endif	
	#endif
	
	/*dmdfof import variables */
	
	#if (MISFDET_NUMCYLMAX_SC > 2)

		#define GET_B_clradfof	GET_B_clradfof_msg


	#if (SY_DMDSEGV > 0)
		#define GET_B_efra		GET_B_efra_msg
		#define GET_B_eora		GET_B_eora_msg
		#define GET_B_fvlra		GET_B_fvlra_msg 
		#define GET_B_gaeing	GET_B_gaeing_msg

	#if (SY_STERVK > 0)
		#define GET_B_efra2		GET_B_efra2_msg	   
		#define GET_B_eora2		GET_B_eora2_msg
		#define GET_B_gaeing2	GET_B_gaeing2_msg
	#endif

	#endif

	#if(MISFDET_ADPNDATAEEP_SC == 0)
		#define GET_B_pwf		GET_B_pwf_msg
	#endif

	#if ((SY_PTL == 0) && (MISFDET_VAR_SY != 11))
		#define mdverf_w		mdverf_w_msg
	#endif

	#endif
	
	/*dmdzag import variables */
	
	#if((SY_DMDZAG > 0) && (SY_DMDZAGVAR == 2))

		#define GET_MisfDet_flgZagTrg	GET_MisfDet_flgZagTrg_msg

		#if ((SY_DMDCYLID > 0) && (ECUNUM_SY > 1))
			#define GET_B_TstMisfDDRx		GET_B_TstMisfDDRx_msg
			#define zmstestcylidxRx			zmstestcylidxRx_msg
		#endif

		#if (SY_HMBMBA > 0)
			#define GET_B_mbahw				GET_B_mbahw_msg
			#define GET_B_mbarmpa			GET_B_mbarmpa_msg
		
			#if (CDAWOSWILVLV_SC > 0)
				#define GET_B_mbeasy			GET_B_mbeasy_msg
			#else
				#define GET_B_mbav				GET_B_mbav_msg
			#endif
		#endif
		#if (SY_BDE > 0)
			#define zzylh					zzylh_msg
		#endif
	#endif
	
	/*dmdzms import variables */
	
	 #if (SY_DMDZMS > 0)
		#define GET_B_kupp1				GET_B_kupp1_msg
		#define GET_B_lr					GET_B_lr_msg
		#define frm_w						frm_w_msg
		#define lamsons_w					lamsons_w_msg
		  
		#if (SY_HEV > 0)
			#define CoPOM_numStrt				CoPOM_numStrt_msg
			#define ECl_trqAct				ECl_trqAct_msg
		#endif
  
	#endif

#endif

#endif /* MISFDET_GLBDEF_H_ */
