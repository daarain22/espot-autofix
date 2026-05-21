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
#ifndef _COENG_AUTO_CONF_H
#define _COENG_AUTO_CONF_H

/*
 ***************************************************************************************************
 * Automatically generated configuration headerfile of CoEng_Conf
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */



/* Set CoEOM_OperMod%_Set */
#define COEOM_OPERMOD_SET_TYPEOF  CoEOM_OperMod_t_IMPL
#define COEOM_OPERMOD_SET_ITEMNB   12
#define COEOM_OPERMOD_SET_ITEMLST  &CoEOM_EomDftLoc_I,&CoEOM_EomBasis1_I,&CoEOM_EomBasis2_I,&CoEOM_EomBasis3_I,&CoEOM_EomDiagMgr_I,&CoEOM_EomWrmUpAdpr_I,&CoEOM_EomCatHeatgAdpr_I,&CoEOM_EomStrtAdpr_I,&CoEOM_EomBasisAllwd_I,&CoEOM_EomLimp_I,&CoEOM_EomTestLoc_I,&CoEOM_EomInhbdLoc_I
#define CoEOM_OperMod_Set(...) (CoEOM_OperMod_t_IMPL)CoEng_GetItem(COEOM_OPERMOD_SET, __VA_ARGS__)
#define CoEOM_OperMod_Set_GetItem(...) (CoEOM_OperMod_t_IMPL)CoEng_GetItem(COEOM_OPERMOD_SET, __VA_ARGS__)


/* Set CoEOM_OperModSub%_Set */
#define COEOM_OPERMODSUB_SET_TYPEOF  CoEOM_OperMod_t_IMPL
#define COEOM_OPERMODSUB_SET_ITEMNB   1
#define COEOM_OPERMODSUB_SET_ITEMLST  &CoEOM_EomDftLoc_I
#define CoEOM_OperModSub_Set(...) (CoEOM_OperMod_t_IMPL)CoEng_GetItem(COEOM_OPERMODSUB_SET, __VA_ARGS__)
#define CoEOM_OperModSub_Set_GetItem(...) (CoEOM_OperMod_t_IMPL)CoEng_GetItem(COEOM_OPERMODSUB_SET, __VA_ARGS__)


/* Set ENGSTRT_ESNSWLMODEPOI_SET */
#define ENGSTRT_ESNSWLMODEPOI_SET_TYPEOF  ENGSTRT_ESNSWL1_IMPL*
#define ENGSTRT_ESNSWLMODEPOI_SET_ITEMNB   4
#define ENGSTRT_ESNSWLMODEPOI_SET_ITEMLST  &ESNSWL_HOM,&ESNSWL_HOM_KL,&ESNSWL_HSP,&ESNSWL_HSP_KL
#define ENGSTRT_ESNSWLMODEPOI_SET(...) (ENGSTRT_ESNSWL1_IMPL*)CoEng_GetItem(ENGSTRT_ESNSWLMODEPOI_SET, __VA_ARGS__)
#define ENGSTRT_ESNSWLMODEPOI_SET_GetItem(...) (ENGSTRT_ESNSWL1_IMPL*)CoEng_GetItem(ENGSTRT_ESNSWLMODEPOI_SET, __VA_ARGS__)


/* Set ENGSTRT_ESSTTBASESYNCS0_SET */
#define ENGSTRT_ESSTTBASESYNCS0_SET_TYPEOF  ENGSTRT_ESSTT_BASE_IMPL*
#define ENGSTRT_ESSTTBASESYNCS0_SET_ITEMNB   2
#define ENGSTRT_ESSTTBASESYNCS0_SET_ITEMLST  &ESSTT_HDST,&ESSTT_NDST
#define ENGSTRT_ESSTTBASESYNCS0_SET(...) (ENGSTRT_ESSTT_BASE_IMPL*)CoEng_GetItem(ENGSTRT_ESSTTBASESYNCS0_SET, __VA_ARGS__)
#define ENGSTRT_ESSTTBASESYNCS0_SET_GetItem(...) (ENGSTRT_ESSTT_BASE_IMPL*)CoEng_GetItem(ENGSTRT_ESSTTBASESYNCS0_SET, __VA_ARGS__)


/* Set ENGSTRT_STSTRTREQ_SET */
#define ENGSTRT_STSTRTREQ_SET_ITEMNB   6
#define ENGSTRT_STSTRTREQ_SET_ITEMLST  ENGSTRT_NOSTRT,ENGSTRT_LOP,ENGSTRT_PREINJ,ENGSTRT_HIPCOLD,ENGSTRT_HIPMID,ENGSTRT_HIPWRM


/* Set ENGSTRT_MFAIRSTRT_SET */
#define ENGSTRT_MFAIRSTRT_SET_TYPEOF  ENGSTRT_MFAIRSTRT_IMPL*
#define ENGSTRT_MFAIRSTRT_SET_ITEMNB   1
#define ENGSTRT_MFAIRSTRT_SET_ITEMLST  &MFAIRSTRT_BASE
#define ENGSTRT_MFAIRSTRT_SET(...) (ENGSTRT_MFAIRSTRT_IMPL*)CoEng_GetItem(ENGSTRT_MFAIRSTRT_SET, __VA_ARGS__)
#define ENGSTRT_MFAIRSTRT_SET_GetItem(...) (ENGSTRT_MFAIRSTRT_IMPL*)CoEng_GetItem(ENGSTRT_MFAIRSTRT_SET, __VA_ARGS__)


/* Set ENGSTRT_TIFACAIRPTHTRAN_SET */
#define ENGSTRT_TIFACAIRPTHTRAN_SET_TYPEOF  ENGSTRT_TIFACAIRPTHTRAN_IMPL*
#define ENGSTRT_TIFACAIRPTHTRAN_SET_ITEMNB   1
#define ENGSTRT_TIFACAIRPTHTRAN_SET_ITEMLST  &TIFACAIRPTHTRAN_BASE
#define ENGSTRT_TIFACAIRPTHTRAN_SET(...) (ENGSTRT_TIFACAIRPTHTRAN_IMPL*)CoEng_GetItem(ENGSTRT_TIFACAIRPTHTRAN_SET, __VA_ARGS__)
#define ENGSTRT_TIFACAIRPTHTRAN_SET_GetItem(...) (ENGSTRT_TIFACAIRPTHTRAN_IMPL*)CoEng_GetItem(ENGSTRT_TIFACAIRPTHTRAN_SET, __VA_ARGS__)


/* Set ENGSTRT_TIFACAIRPTHTRANCON_SET */
#define ENGSTRT_TIFACAIRPTHTRANCON_SET_TYPEOF  ENGSTRT_TIFACAIRPTHTRANCON_IMPL*
#define ENGSTRT_TIFACAIRPTHTRANCON_SET_ITEMNB   1
#define ENGSTRT_TIFACAIRPTHTRANCON_SET_ITEMLST  &TIFACAIRPTHTRANCON_BASE
#define ENGSTRT_TIFACAIRPTHTRANCON_SET(...) (ENGSTRT_TIFACAIRPTHTRANCON_IMPL*)CoEng_GetItem(ENGSTRT_TIFACAIRPTHTRANCON_SET, __VA_ARGS__)
#define ENGSTRT_TIFACAIRPTHTRANCON_SET_GetItem(...) (ENGSTRT_TIFACAIRPTHTRANCON_IMPL*)CoEng_GetItem(ENGSTRT_TIFACAIRPTHTRANCON_SET, __VA_ARGS__)


/* Set ENGSTRT_IDXSTRTEND_SET */
#define ENGSTRT_IDXSTRTEND_SET_ITEMNB   0
#define ENGSTRT_IDXSTRTEND_SET_ITEMLST  
#define ENGSTRT_IDXSTRTEND_SET(...) ()CoEng_GetItem(ENGSTRT_IDXSTRTEND_SET, __VA_ARGS__)
#define ENGSTRT_IDXSTRTEND_SET_GetItem(...) ()CoEng_GetItem(ENGSTRT_IDXSTRTEND_SET, __VA_ARGS__)


/* Set STRTEND_NENG_SET */
#define STRTEND_NENG_SET_TYPEOF  ENGSTRT_STRTEND_NENG_IMPL*
#define STRTEND_NENG_SET_ITEMNB   1
#define STRTEND_NENG_SET_ITEMLST  &NENG
#define STRTEND_NENG_SET(...) (ENGSTRT_STRTEND_NENG_IMPL*)CoEng_GetItem(STRTEND_NENG_SET, __VA_ARGS__)
#define STRTEND_NENG_SET_GetItem(...) (ENGSTRT_STRTEND_NENG_IMPL*)CoEng_GetItem(STRTEND_NENG_SET, __VA_ARGS__)


/* Set ENGSTRT_AGIGNSTRT_SET */
#define ENGSTRT_AGIGNSTRT_SET_TYPEOF  ENGSTRT_AGIGNSTRT_IMPL*
#define ENGSTRT_AGIGNSTRT_SET_ITEMNB   2
#define ENGSTRT_AGIGNSTRT_SET_ITEMLST  &ZWSTT_LOP,&ZWSTT_HIP
#define ENGSTRT_AGIGNSTRT_SET(...) (ENGSTRT_AGIGNSTRT_IMPL*)CoEng_GetItem(ENGSTRT_AGIGNSTRT_SET, __VA_ARGS__)
#define ENGSTRT_AGIGNSTRT_SET_GetItem(...) (ENGSTRT_AGIGNSTRT_IMPL*)CoEng_GetItem(ENGSTRT_AGIGNSTRT_SET, __VA_ARGS__)


/* Set ENGSTRT_AGIGNSTRTOFFS_SET */
#define ENGSTRT_AGIGNSTRTOFFS_SET_TYPEOF  ENGSTRT_AGIGNSTRTOFFS_IMPL*
#define ENGSTRT_AGIGNSTRTOFFS_SET_ITEMNB   1
#define ENGSTRT_AGIGNSTRTOFFS_SET_ITEMLST  &ZWSTT_FOLW
#define ENGSTRT_AGIGNSTRTOFFS_SET(...) (ENGSTRT_AGIGNSTRTOFFS_IMPL*)CoEng_GetItem(ENGSTRT_AGIGNSTRTOFFS_SET, __VA_ARGS__)
#define ENGSTRT_AGIGNSTRTOFFS_SET_GetItem(...) (ENGSTRT_AGIGNSTRTOFFS_IMPL*)CoEng_GetItem(ENGSTRT_AGIGNSTRTOFFS_SET, __VA_ARGS__)


/* Set InjSys_InjMode_Set */
#define INJSYS_INJMODE_SET_TYPEOF  INJSYS_PKTVRNTINSTSELN_IMPL*
#define INJSYS_INJMODE_SET_ITEMNB   20
#define INJSYS_INJMODE_SET_ITEMLST  &GDIOff,&HO1,&HO2,&HO3,&HP2,&HP3_1S2K,&HP3_2S1K,&HO1_KH,&HO2_KH,&HO3_KH,&HP2_KH,&HP3_1S2K_KH,&HP3_2S1K_KH,&SHO1,&SHO2,&SHO3,&SHP3,&SH1,&SH2,&SH3
#define InjSys_InjMode_Set(...) (INJSYS_PKTVRNTINSTSELN_IMPL*)CoEng_GetItem(INJSYS_INJMODE_SET, __VA_ARGS__)
#define InjSys_InjMode_Set_GetItem(...) (INJSYS_PKTVRNTINSTSELN_IMPL*)CoEng_GetItem(INJSYS_INJMODE_SET, __VA_ARGS__)


/* Set InjSys_PktIfIni_Set */
#define INJSYS_PKTIFINI_SET_TYPEOF  INJSYS_PKTIFINI_IMPL*
#define INJSYS_PKTIFINI_SET_ITEMNB   1
#define INJSYS_PKTIFINI_SET_ITEMLST  &InjSys_PktIfIni
#define InjSys_PktIfIni_Set(...) (INJSYS_PKTIFINI_IMPL*)CoEng_GetItem(INJSYS_PKTIFINI_SET, __VA_ARGS__)
#define InjSys_PktIfIni_Set_GetItem(...) (INJSYS_PKTIFINI_IMPL*)CoEng_GetItem(INJSYS_PKTIFINI_SET, __VA_ARGS__)


/* Set InjSys_P1V1_Set */
#define INJSYS_P1V1_SET_TYPEOF  INJSYS_P1V1_IMPL*
#define INJSYS_P1V1_SET_ITEMNB   2
#define INJSYS_P1V1_SET_ITEMLST  &InjSys_P1V1I1_HO,&InjSys_P1V1I2_HO
#define InjSys_P1V1_Set(...) (INJSYS_P1V1_IMPL*)CoEng_GetItem(INJSYS_P1V1_SET, __VA_ARGS__)
#define InjSys_P1V1_Set_GetItem(...) (INJSYS_P1V1_IMPL*)CoEng_GetItem(INJSYS_P1V1_SET, __VA_ARGS__)


/* Set InjSys_P1V2_Set */
#define INJSYS_P1V2_SET_TYPEOF  INJSYS_P1V2_IMPL*
#define INJSYS_P1V2_SET_ITEMNB   4
#define INJSYS_P1V2_SET_ITEMLST  &InjSys_P1V2I1_HO,&InjSys_P1V2I2_HO,&InjSys_P1V2I3_HO,&InjSys_P1V2I4_HO
#define InjSys_P1V2_Set(...) (INJSYS_P1V2_IMPL*)CoEng_GetItem(INJSYS_P1V2_SET, __VA_ARGS__)
#define InjSys_P1V2_Set_GetItem(...) (INJSYS_P1V2_IMPL*)CoEng_GetItem(INJSYS_P1V2_SET, __VA_ARGS__)


/* Set InjSys_P1V3_Set */
#define INJSYS_P1V3_SET_TYPEOF  INJSYS_P1V3_IMPL*
#define INJSYS_P1V3_SET_ITEMNB   2
#define INJSYS_P1V3_SET_ITEMLST  &InjSys_P1V3I1_HO,&InjSys_P1V3I2_HO
#define InjSys_P1V3_Set(...) (INJSYS_P1V3_IMPL*)CoEng_GetItem(INJSYS_P1V3_SET, __VA_ARGS__)
#define InjSys_P1V3_Set_GetItem(...) (INJSYS_P1V3_IMPL*)CoEng_GetItem(INJSYS_P1V3_SET, __VA_ARGS__)


/* Set InjSys_P1V4_Set */
#define INJSYS_P1V4_SET_TYPEOF  INJSYS_P1V4_IMPL*
#define INJSYS_P1V4_SET_ITEMNB   4
#define INJSYS_P1V4_SET_ITEMLST  &InjSys_P1V4I1_HP,&InjSys_P1V4I2_HP,&InjSys_P1V4I3_HP,&InjSys_P1V4I4_HP
#define InjSys_P1V4_Set(...) (INJSYS_P1V4_IMPL*)CoEng_GetItem(INJSYS_P1V4_SET, __VA_ARGS__)
#define InjSys_P1V4_Set_GetItem(...) (INJSYS_P1V4_IMPL*)CoEng_GetItem(INJSYS_P1V4_SET, __VA_ARGS__)


/* Set InjSys_P1V5_Set */
#define INJSYS_P1V5_SET_TYPEOF  INJSYS_P1V5_IMPL*
#define INJSYS_P1V5_SET_ITEMNB   2
#define INJSYS_P1V5_SET_ITEMLST  &InjSys_P1V5I1_SHO,&InjSys_P1V5I2_SHO
#define InjSys_P1V5_Set(...) (INJSYS_P1V5_IMPL*)CoEng_GetItem(INJSYS_P1V5_SET, __VA_ARGS__)
#define InjSys_P1V5_Set_GetItem(...) (INJSYS_P1V5_IMPL*)CoEng_GetItem(INJSYS_P1V5_SET, __VA_ARGS__)


/* Set InjSys_P1V6_Set */
#define INJSYS_P1V6_SET_TYPEOF  INJSYS_P1V6_IMPL*
#define INJSYS_P1V6_SET_ITEMNB   1
#define INJSYS_P1V6_SET_ITEMLST  &InjSys_P1V6I1_SHO
#define InjSys_P1V6_Set(...) (INJSYS_P1V6_IMPL*)CoEng_GetItem(INJSYS_P1V6_SET, __VA_ARGS__)
#define InjSys_P1V6_Set_GetItem(...) (INJSYS_P1V6_IMPL*)CoEng_GetItem(INJSYS_P1V6_SET, __VA_ARGS__)


/* Set InjSys_P1V7_Set */
#define INJSYS_P1V7_SET_TYPEOF  INJSYS_P1V7_IMPL*
#define INJSYS_P1V7_SET_ITEMNB   1
#define INJSYS_P1V7_SET_ITEMLST  &InjSys_P1V7I1_SHO
#define InjSys_P1V7_Set(...) (INJSYS_P1V7_IMPL*)CoEng_GetItem(INJSYS_P1V7_SET, __VA_ARGS__)
#define InjSys_P1V7_Set_GetItem(...) (INJSYS_P1V7_IMPL*)CoEng_GetItem(INJSYS_P1V7_SET, __VA_ARGS__)


/* Set InjSys_P2V1_Set */
#define INJSYS_P2V1_SET_TYPEOF  INJSYS_P2V1_IMPL*
#define INJSYS_P2V1_SET_ITEMNB   4
#define INJSYS_P2V1_SET_ITEMLST  &InjSys_P2V1I1_HP,&InjSys_P2V1I2_HP,&InjSys_P2V1I3_HP,&InjSys_P2V1I4_HP
#define InjSys_P2V1_Set(...) (INJSYS_P2V1_IMPL*)CoEng_GetItem(INJSYS_P2V1_SET, __VA_ARGS__)
#define InjSys_P2V1_Set_GetItem(...) (INJSYS_P2V1_IMPL*)CoEng_GetItem(INJSYS_P2V1_SET, __VA_ARGS__)


/* Set InjSys_P2V2_Set */
#define INJSYS_P2V2_SET_TYPEOF  INJSYS_P2V2_IMPL*
#define INJSYS_P2V2_SET_ITEMNB   2
#define INJSYS_P2V2_SET_ITEMLST  &InjSys_P2V2I1_HP,&InjSys_P2V2I2_HP
#define InjSys_P2V2_Set(...) (INJSYS_P2V2_IMPL*)CoEng_GetItem(INJSYS_P2V2_SET, __VA_ARGS__)
#define InjSys_P2V2_Set_GetItem(...) (INJSYS_P2V2_IMPL*)CoEng_GetItem(INJSYS_P2V2_SET, __VA_ARGS__)


/* Set InjSys_P2V3_Set */
#define INJSYS_P2V3_SET_TYPEOF  INJSYS_P2V3_IMPL*
#define INJSYS_P2V3_SET_ITEMNB   1
#define INJSYS_P2V3_SET_ITEMLST  &InjSys_P2V3I1_HP
#define InjSys_P2V3_Set(...) (INJSYS_P2V3_IMPL*)CoEng_GetItem(INJSYS_P2V3_SET, __VA_ARGS__)
#define InjSys_P2V3_Set_GetItem(...) (INJSYS_P2V3_IMPL*)CoEng_GetItem(INJSYS_P2V3_SET, __VA_ARGS__)


/* Set InjSys_P3V1_Set */
#define INJSYS_P3V1_SET_TYPEOF  INJSYS_P3V1_IMPL*
#define INJSYS_P3V1_SET_ITEMNB   1
#define INJSYS_P3V1_SET_ITEMLST  &InjSys_P3V1I1_SH
#define InjSys_P3V1_Set(...) (INJSYS_P3V1_IMPL*)CoEng_GetItem(INJSYS_P3V1_SET, __VA_ARGS__)
#define InjSys_P3V1_Set_GetItem(...) (INJSYS_P3V1_IMPL*)CoEng_GetItem(INJSYS_P3V1_SET, __VA_ARGS__)


/* Set InjSys_P3V2_Set */
#define INJSYS_P3V2_SET_TYPEOF  INJSYS_P3V2_IMPL*
#define INJSYS_P3V2_SET_ITEMNB   1
#define INJSYS_P3V2_SET_ITEMLST  &InjSys_P3V2I1_SH
#define InjSys_P3V2_Set(...) (INJSYS_P3V2_IMPL*)CoEng_GetItem(INJSYS_P3V2_SET, __VA_ARGS__)
#define InjSys_P3V2_Set_GetItem(...) (INJSYS_P3V2_IMPL*)CoEng_GetItem(INJSYS_P3V2_SET, __VA_ARGS__)


/* Set InjSys_P3V3_Set */
#define INJSYS_P3V3_SET_TYPEOF  INJSYS_P3V3_IMPL*
#define INJSYS_P3V3_SET_ITEMNB   1
#define INJSYS_P3V3_SET_ITEMLST  &InjSys_P3V3I1_SH
#define InjSys_P3V3_Set(...) (INJSYS_P3V3_IMPL*)CoEng_GetItem(INJSYS_P3V3_SET, __VA_ARGS__)
#define InjSys_P3V3_Set_GetItem(...) (INJSYS_P3V3_IMPL*)CoEng_GetItem(INJSYS_P3V3_SET, __VA_ARGS__)


/* Set InjSys_P3V4_Set */
#define INJSYS_P3V4_SET_TYPEOF  INJSYS_P3V4_IMPL*
#define INJSYS_P3V4_SET_ITEMNB   1
#define INJSYS_P3V4_SET_ITEMLST  &InjSys_P3V4I1_SHP
#define InjSys_P3V4_Set(...) (INJSYS_P3V4_IMPL*)CoEng_GetItem(INJSYS_P3V4_SET, __VA_ARGS__)
#define InjSys_P3V4_Set_GetItem(...) (INJSYS_P3V4_IMPL*)CoEng_GetItem(INJSYS_P3V4_SET, __VA_ARGS__)


/* Set InjSys_P3V5_Set */
#define INJSYS_P3V5_SET_TYPEOF  INJSYS_P3V5_IMPL*
#define INJSYS_P3V5_SET_ITEMNB   1
#define INJSYS_P3V5_SET_ITEMLST  &InjSys_P3V5I1_HPZ
#define InjSys_P3V5_Set(...) (INJSYS_P3V5_IMPL*)CoEng_GetItem(INJSYS_P3V5_SET, __VA_ARGS__)
#define InjSys_P3V5_Set_GetItem(...) (INJSYS_P3V5_IMPL*)CoEng_GetItem(INJSYS_P3V5_SET, __VA_ARGS__)




#define CoEng_GetItem( ITEMSETDEFINE, _Idx_)									\
({																				\
   ITEMSETDEFINE ## _TYPEOF _ItemLst_[] = { ITEMSETDEFINE ## _ITEMLST };		\
   _ItemLst_[ (_Idx_ < ITEMSETDEFINE ## _ITEMNB) ? _Idx_ : 0 ];					\
})


/* _COENG_AUTO_CONF_H */
#endif
