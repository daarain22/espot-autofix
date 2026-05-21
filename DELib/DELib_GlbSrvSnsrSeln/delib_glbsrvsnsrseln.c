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
 *************************************************************************
 * List of changes
 * $History$
 ***************************************************************************************************
</RBHead>*/

#define __DELIB_GLBDEF_C

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
	#include "common.h"
	#include "dsm.h"
	#include "delib_stdactr_auto.h"
	#include "delib_elecactr_auto.h"
	#include "delib_stdsens_auto.h"
	
	
	#include "delib_msg.h"
	
	#include "delib_glbsrvsnsrseln.h"
	#include "delib_glbsrvsnsrseln_pub.h"
	
	#include "delib_glbsrvsnsrseln_auto_dat.h"
	#include "delib_glbsrvsnsrseln_dat.h"
	
	
void DELib_GlbSrvSnsrSeln_Proc(void)
{

	/* DELib_Snsr_Read is given as accessed service in this proc to over come DAM-W of not defined or not assigned to a priority*/
	
	/**************************************************************************************************/
	/*    Locals declaration                                                                          */
	/**************************************************************************************************/
	
	enum SNSR idx;
	
	/* the variable T15_st is added in the SW accessed elements of glbdef_pavast.xml file inorder to generate delib_msg.h in case of no sensor configured. 
	The below line of code is to avoid the warning generated due to the variable T15_st  */
	uint8 stT15;
	stT15 = T15_st;
	(void)stT15; 
	
				/**************************************************************************************************/
				/*    TEMPERATURE	SENSOR                                                                        */
				/**************************************************************************************************/

				idx = DFLTEMP;
				DELib_phyArrSnsr[idx] = 0;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)0;
				#endif
                DELib_stArrSnsr[idx] = 1;
				DELib_idxArrSnsr[idx] = DELIB_DFLTEMP;
                
				idx = NOTEMP;
				DELib_phyArrSnsr[idx] = 0;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)0;
				#endif
                DELib_stArrSnsr[idx] = 0;
				DELib_idxArrSnsr[idx] = DELIB_NOTEMP;
				/**************************************************************************************************/
	            #if(ENVT_TYPAVL_SY)
				idx = ENVT;
				DELib_phyArrSnsr[idx] = EnvT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)EnvT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibEnvT);
				DELib_idxArrSnsr[idx] = DELIB_ENVT;
                #endif
                /**************************************************************************************************/
                #if((INTKAIRT_SNSR1POS_SC == 5)||(INTKAIRT_SNSR2POS_SC == 5)||(INTKAIRT_SNSR3POS_SC == 5))
                idx = AFST;
				DELib_phyArrSnsr[idx] = IntkAirT_tAirFltDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)IntkAirT_tAirFltDs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibAFST);
                DELib_idxArrSnsr[idx] = DELIB_AFST;
                #endif
                /**************************************************************************************************/
                #if((INTKAIRT_SNSR1POS_SC == 4)||(INTKAIRT_SNSR2POS_SC == 4)||(INTKAIRT_SNSR3POS_SC == 4))
                idx = CACUST;
				DELib_phyArrSnsr[idx] = IntkAirT_tCmprDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)IntkAirT_tCmprDs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCACUsT);
                DELib_idxArrSnsr[idx] = DELIB_CACUST;
                #endif
                /**************************************************************************************************/
                #if((INTKAIRT_SNSR1POS_SC == 3)||(INTKAIRT_SNSR2POS_SC == 3)||(INTKAIRT_SNSR3POS_SC == 3))
                idx = CACDST;
				DELib_phyArrSnsr[idx] = IntkAirT_tThrVlvUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)IntkAirT_tThrVlvUs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCACDsT);
                DELib_idxArrSnsr[idx] = DELIB_CACDST;
                #endif
                /**************************************************************************************************/
                #if((INTKAIRT_SNSR1POS_SC == 1)||(INTKAIRT_SNSR2POS_SC == 1)||(INTKAIRT_SNSR3POS_SC == 1))
                idx = TINTKVUS;
				DELib_phyArrSnsr[idx] = IntkAirT_tIntkMnfld;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)IntkAirT_tIntkMnfld /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTIntkVUs);
                DELib_idxArrSnsr[idx] = DELIB_TINTKVUS;
                #endif
                /**************************************************************************************************/
                #if(CENGDST_TYPAVL_SY)
                idx = CENGDST;
				DELib_phyArrSnsr[idx] = CEngDsT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CEngDsT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCEngDsT);
                DELib_idxArrSnsr[idx] = DELIB_CENGDST;
                #endif
                /**************************************************************************************************/
                #if(OILT_TYPAVL_SY)
                idx = OILT;
				DELib_phyArrSnsr[idx] = OilSwmpT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)OilSwmpT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibOilT);
                DELib_idxArrSnsr[idx] = DELIB_OILT;
                #endif
                /**************************************************************************************************/
                #if(FUELT_TYPAVL_SY)
                idx = FUELT;
				DELib_phyArrSnsr[idx] = FuelT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)FuelT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibFuelT);
                DELib_idxArrSnsr[idx] = DELIB_FUELT;
                #endif
                /**************************************************************************************************/
                #if(TEGRCLRUS_TYPAVL_SY)
                idx = TEGRCLRUS;
				DELib_phyArrSnsr[idx] = Air_tEGRClrUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_tEGRClrUs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTEGRClrUs);
                DELib_idxArrSnsr[idx] = DELIB_TEGRCLRUS;
                #endif
                /**************************************************************************************************/
                #if(TEGRCLRDS_TYPAVL_SY)
                idx = TEGRCLRDS;
				DELib_phyArrSnsr[idx] = Air_tEGRClrDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_tEGRClrDs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTEGRClrDs);
                DELib_idxArrSnsr[idx] = DELIB_TEGRCLRDS;
                #endif
                /**************************************************************************************************/
                #if(TTRBNUS_TYPAVL_SY)
                idx = TTRBNUS;
				DELib_phyArrSnsr[idx] = Exh_tTrbnUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_tTrbnUs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTTrbnUs);
                DELib_idxArrSnsr[idx] = DELIB_TTRBNUS;
                #endif
                /**************************************************************************************************/
                #if(TOXICATUS_TYPAVL_SY)
                idx = TOXICATUS;
				DELib_phyArrSnsr[idx] = Exh_tOxiCatUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_tOxiCatUs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTOxiCatUs);
                DELib_idxArrSnsr[idx] = DELIB_TOXICATUS;
                #endif
                /**************************************************************************************************/
                #if(TOXICATDS_TYPAVL_SY)
                idx = TOXICATDS;
				DELib_phyArrSnsr[idx] = Exh_tOxiCatDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_tOxiCatDs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTOxiCatDs);
                DELib_idxArrSnsr[idx] = DELIB_TOXICATDS;
                #endif
                /**************************************************************************************************/
                #if(TPFLTUS_TYPAVL_SY)
                idx = TPFLTUS;
				DELib_phyArrSnsr[idx] = Exh_tPFltUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_tPFltUs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTPFltUs);
                DELib_idxArrSnsr[idx] = DELIB_TPFLTUS;
                #endif
                /**************************************************************************************************/
                #if(TPFLTDS_TYPAVL_SY)
                idx = TPFLTDS;
				DELib_phyArrSnsr[idx] = Exh_tPFltDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_tPFltDs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTPFltDs);
                DELib_idxArrSnsr[idx] = DELIB_TPFLTDS;
                #endif
                /**************************************************************************************************/
                #if(CENGUST_TYPAVL_SY)
                idx = CENGUST;
				DELib_phyArrSnsr[idx] = CEngUsT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CEngUsT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCEngUsT);
                DELib_idxArrSnsr[idx] = DELIB_CENGUST;
                #endif
                /**************************************************************************************************/
				#if(TEGRCLR2DS_TYPAVL_SY)
                idx = TEGRCLR2DS;
				DELib_phyArrSnsr[idx] = TEGRClr2Ds_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)TEGRClr2Ds_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTEGRClr2Ds);
                DELib_idxArrSnsr[idx] = DELIB_TEGRCLR2DS;
                #endif
                /**************************************************************************************************/
				#if(TEGRCLRLPDS_TYPAVL_SC)
                idx = TEGRCLRLPDS;
				DELib_phyArrSnsr[idx] = Air_tEGRClrLPDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_tEGRClrLPDs /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibTEGRClrLPDs);
                DELib_idxArrSnsr[idx] = DELIB_TEGRCLRLPDS;
                #endif
                /**************************************************************************************************/
				#if(CTEGRCLRUS_TYPAVL_SY)
                idx = CTEGRCLRUS;
				DELib_phyArrSnsr[idx] = CTEGRClrUs_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CTEGRClrUs_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCTEGRClrUs);
                DELib_idxArrSnsr[idx] = DELIB_CTEGRCLRUS;
                #endif
                /**************************************************************************************************/
				#if(CCACLPDST_TYPAVL_SY)
                idx = CCACLPDST;
				DELib_phyArrSnsr[idx] = CCACLpDsT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CCACLpDsT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCCACLpDsT);
                DELib_idxArrSnsr[idx] = DELIB_CCACLPDST;
                #endif
                /**************************************************************************************************/
				#if(DELIB_ENGDATENG_TYPAVL_SC)
                idx = ENGDATENG;
				DELib_phyArrSnsr[idx] = EngDa_tEng;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)EngDa_tEng /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibEngDatEng);
                DELib_idxArrSnsr[idx] = DELIB_ENGDATENG;
				#endif
                /**************************************************************************************************/
				#if(DELIB_HVDDC_TYPAVL_SC)
                idx = HVDDC;
				DELib_phyArrSnsr[idx] = HVDDC_tAct;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HVDDC_tAct /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHVDDCtAct);
                DELib_idxArrSnsr[idx] = DELIB_HVDDC;
				#endif
                /**************************************************************************************************/
				#if(HYDSYSLOPT_TYPAVL_SC)
                idx = HYDSYSLOPT;
				DELib_phyArrSnsr[idx] = HydSysLoPT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HydSysLoPT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHydSysLoPT);
                DELib_idxArrSnsr[idx] = DELIB_HYDSYSLOPT;
				#endif
                /**************************************************************************************************/
				#if(HYDSTORGHIPT_TYPAVL_SC)
                idx = HYDSTORGHIPT;
				DELib_phyArrSnsr[idx] = HydStorgHiPT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HydStorgHiPT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHydStorgHiPT);
                DELib_idxArrSnsr[idx] = DELIB_HYDSTORGHIPT;
				#endif
                /**************************************************************************************************/
				#if(ENGMIDT_TYPAVL_SC)
                idx = ENGMIDT;
				DELib_phyArrSnsr[idx] = EngMidT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)EngMidT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibEngMidT);
                DELib_idxArrSnsr[idx] = DELIB_ENGMIDT;
				#endif
                /**************************************************************************************************/
				#if(HVACSPT_TYPAVL_SC)
                idx = HVACSPT;
				DELib_phyArrSnsr[idx] = HvacSpT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HvacSpT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHvacSpT);
                DELib_idxArrSnsr[idx] = DELIB_HVACSPT;
				#endif
                /**************************************************************************************************/
				#if(ENGCMPTMTT_TYPAVL_SY)
                idx = ENGCMPTMTT;
				DELib_phyArrSnsr[idx] = EngCmptmtT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)EngCmptmtT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibEngCmptmtT);
                DELib_idxArrSnsr[idx] = DELIB_ENGCMPTMTT;
				#endif
                /**************************************************************************************************/
				#if(CENGUST2_TYPAVL_SC)
                idx = CENGUST2;
				DELib_phyArrSnsr[idx] = CEngUsT2_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CEngUsT2_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCEngUsT2);
                DELib_idxArrSnsr[idx] = DELIB_CENGUST2;
				#endif
                /**************************************************************************************************/
				#if(SCTPMP1T_TYPAVL_SY)
                idx = SCTPMP1T;
				DELib_phyArrSnsr[idx] = SCtPmp1T_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)SCtPmp1T_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibSCtPmp1T);
                DELib_idxArrSnsr[idx] = DELIB_SCTPMP1T;
				#endif
                /**************************************************************************************************/
				#if(CTEVINVRUS_TYPAVL_SY)
                idx = CTEVINVRUS;
				DELib_phyArrSnsr[idx] = CTEVInvrUs_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CTEVInvrUs_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCTEVInvrUs);
                DELib_idxArrSnsr[idx] = DELIB_CTEVINVRUS;
				#endif
                /**************************************************************************************************/
				#if(CTEVCHRGRDS_TYPAVL_SY)
                idx = CTEVCHRGRDS;
				DELib_phyArrSnsr[idx] = CTEVChrgrDs_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CTEVChrgrDs_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCTEVChrgrDs);
                DELib_idxArrSnsr[idx] = DELIB_CTEVCHRGRDS;
				#endif
                /**************************************************************************************************/
				#if(CTEVLEDS_TYPAVL_SY)
                idx = CTEVLEDS;
				DELib_phyArrSnsr[idx] = CTEVLEDs_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CTEVLEDs_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCTEVLEDs);
                DELib_idxArrSnsr[idx] = DELIB_CTEVLEDS;
				#endif
                /**************************************************************************************************/
				#if(CTEVEMDS_TYPAVL_SY)
                idx = CTEVEMDS;
				DELib_phyArrSnsr[idx] = CTEVEMDs_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CTEVEMDs_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCTEVEMDs);
                DELib_idxArrSnsr[idx] = DELIB_CTEVEMDS;
				#endif
                /**************************************************************************************************/
				#if(CHDT_TYPAVL_SC)
                idx = CHDT;
				DELib_phyArrSnsr[idx] = CHdT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CHdT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCHdT);
                DELib_idxArrSnsr[idx] = DELIB_CHDT;
				#endif
                /**************************************************************************************************/
				#if(HYDSTORGLOPT_TYPAVL_SC)
                idx = HYDSTORGLOPT;
				DELib_phyArrSnsr[idx] = HydStorgLoPT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HydStorgLoPT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHydStorgLoPT);
                DELib_idxArrSnsr[idx] = DELIB_HYDSTORGLOPT;
				#endif
                /**************************************************************************************************/
				#if(HYDSYSHIPTSEC_TYPAVL_SC)
                idx = HYDSYSHIPTSEC;
				DELib_phyArrSnsr[idx] = HydSysHiPTSec_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HydSysHiPTSec_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHydSysHiPTSec);
                DELib_idxArrSnsr[idx] = DELIB_HYDSYSHIPTSEC;
				#endif
                /**************************************************************************************************/
				#if(CCACHPDST_TYPAVL_SY)
                idx = CCACHPDST;
				DELib_phyArrSnsr[idx] = CCACHpDsT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CCACHpDsT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCCACHpDsT);
                DELib_idxArrSnsr[idx] = DELIB_CCACHPDST;
				#endif
                /**************************************************************************************************/
				#if(GBXOILT_TYPAVL_SY)
                idx = GBXOILT;
				DELib_phyArrSnsr[idx] = GbxOilT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)GbxOilT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibGbxOilT);
                DELib_idxArrSnsr[idx] = DELIB_GBXOILT;
				#endif
                /**************************************************************************************************/
				#if(AIRTIN_TYPAVL_SC)
                idx = AIRTIN;
				DELib_phyArrSnsr[idx] = AirTIn_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)AirTIn_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibAirTIn);
                DELib_idxArrSnsr[idx] = DELIB_AIRTIN;
				#endif
                /**************************************************************************************************/
				#if(AIRTOUT_TYPAVL_SY)
                idx = AIRTOUT;
				DELib_phyArrSnsr[idx] = AirTOut_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)AirTOut_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibAirTOut);
                DELib_idxArrSnsr[idx] = DELIB_AIRTOUT;
				#endif
                /**************************************************************************************************/
				#if(COOLTTIN_TYPAVL_SC)
                idx = COOLTTIN;
				DELib_phyArrSnsr[idx] = CooltTIn_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CooltTIn_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCooltTIn);
                DELib_idxArrSnsr[idx] = DELIB_COOLTTIN;
				#endif
                /**************************************************************************************************/
				#if(COOLTTOUT_TYPAVL_SY)
                idx = COOLTTOUT;
				DELib_phyArrSnsr[idx] = CooltTOut_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CooltTOut_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCooltTOut);
                DELib_idxArrSnsr[idx] = DELIB_COOLTTOUT;
				#endif
                /**************************************************************************************************/
				#if(COOLTTRADROUT_TYPAVL_SC)
                idx = COOLTTRADROUT;
				DELib_phyArrSnsr[idx] = CooltTRadrOut_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CooltTRadrOut_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCooltTRadrOut);
                DELib_idxArrSnsr[idx] = DELIB_COOLTTRADROUT;
				#endif
                /**************************************************************************************************/
				#if(HTANKT_TYPAVL_SY)
                idx = HTANKT;
				DELib_phyArrSnsr[idx] = HTankT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HTankT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHTankT);
                DELib_idxArrSnsr[idx] = DELIB_HTANKT;
				#endif
                /**************************************************************************************************/
				#if(HTIN_TYPAVL_SC)
                idx = HTIN;
				DELib_phyArrSnsr[idx] = HTIn_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HTIn_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHTIn);
                DELib_idxArrSnsr[idx] = DELIB_HTIN;
				#endif
                /**************************************************************************************************/
				#if(HTOUT_TYPAVL_SC)
                idx = HTOUT;
				DELib_phyArrSnsr[idx] = HTOut_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HTOut_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHTOut);
                DELib_idxArrSnsr[idx] = DELIB_HTOUT;
				#endif
                /**************************************************************************************************/
				#if(CACDSTLP_TYPAVL_SC)
                idx = CACDSTLP;
				DELib_phyArrSnsr[idx] = CACDsTLP_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CACDsTLP_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCACDsTLP);
                DELib_idxArrSnsr[idx] = DELIB_CACDSTLP;
				#endif
                /**************************************************************************************************/
				#if(ENGOILT_TYPAVL_SC)
                idx = ENGOILT;
				DELib_phyArrSnsr[idx] = EngOilT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)EngOilT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibEngOilT);
                DELib_idxArrSnsr[idx] = DELIB_ENGOILT;
				#endif
                /**************************************************************************************************/
				#if(AIRHUMT_TYPAVL_SC)
                idx = AIRHUMT;
				DELib_phyArrSnsr[idx] = AirHumT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)AirHumT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibAirHumT);
				DELib_idxArrSnsr[idx] = DELIB_AIRHUMT;
				#endif
                /**************************************************************************************************/
				#if(CMPRHP2DST_TYPAVL_SC)
				idx = CMPRHP2DST;
				DELib_phyArrSnsr[idx] = CmprHP2DsT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CmprHP2DsT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCmprHP2DsT);
				DELib_idxArrSnsr[idx] = DELIB_CMPRHP2DST;
				#endif
				
				/**************************************************************************************************/
				#if(OILCOOLRDST_TYPAVL_SC)
				idx = OILCOOLRDST;
				DELib_phyArrSnsr[idx] = OilCoolrDsT_t;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)OilCoolrDsT_t /   (real32)10);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibOilCoolrDsT);
				DELib_idxArrSnsr[idx] = DELIB_OILCOOLRDST;
				#endif

				/**************************************************************************************************/
				/*    PRESSURE	SENSOR                                                                            */
				/**************************************************************************************************/

                idx = NOPRES;
				DELib_phyArrSnsr[idx] = 0;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)0;
				#endif
                DELib_stArrSnsr[idx] = 0;
				DELib_idxArrSnsr[idx] = DELIB_NOPRES;

                /**************************************************************************************************/
				#if(ENVP_TYPAVL_SY)
                idx = ENVP;
				DELib_phyArrSnsr[idx] = EnvP_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)EnvP_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibEnvP);
                DELib_idxArrSnsr[idx] = DELIB_ENVP;
                #endif
                /**************************************************************************************************/
                #if(PAIRFLTDS_TYPAVL_SY)
                idx = PAIRFLTDS;
				DELib_phyArrSnsr[idx] = Air_pAirFltDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_pAirFltDs * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPAirFltDs);
                DELib_idxArrSnsr[idx] = DELIB_PAIRFLTDS;
                #endif
                /**************************************************************************************************/
                #if(CACUSP_TYPAVL_SY)
                idx = CACUSP;
				DELib_phyArrSnsr[idx] = Air_pCACUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_pCACUs * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCACUsP);
                DELib_idxArrSnsr[idx] = DELIB_CACUSP;
				#endif
                /**************************************************************************************************/
                #if(CACDSP_TYPAVL_SY)
                idx = CACDSP;
				DELib_phyArrSnsr[idx] = Air_pCACDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_pCACDs * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCACDsP);
                DELib_idxArrSnsr[idx] = DELIB_CACDSP;
                #endif
                /**************************************************************************************************/
                #if(PINTKVUS_TYPAVL_SY)
                idx = PINTKVUS;
				DELib_phyArrSnsr[idx] = Air_pIntkVUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_pIntkVUs * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPIntkVUs);
                DELib_idxArrSnsr[idx] = DELIB_PINTKVUS;
                #endif
                /**************************************************************************************************/
                #if(OILP_TYPAVL_SY)
                idx = OILP;
				DELib_phyArrSnsr[idx] = OilP_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)OilP_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibOilP);
                DELib_idxArrSnsr[idx] = DELIB_OILP;
                #endif
                /**************************************************************************************************/
                #if(FUELP_TYPAVL_SY)
                idx = FUELP;
				DELib_phyArrSnsr[idx] = FuelP_pAct;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)FuelP_pAct * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibFuelP);
                DELib_idxArrSnsr[idx] = DELIB_FUELP;
                #endif
                /**************************************************************************************************/
                #if(PTRBNUS_TYPAVL_SY)
                idx = PTRBNUS;
				DELib_phyArrSnsr[idx] = Exh_pTrbnUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_pTrbnUs * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPTrbnUs);
                DELib_idxArrSnsr[idx] = DELIB_PTRBNUS;
                #endif
                /**************************************************************************************************/
                #if(PTRBNDS_TYPAVL_SY)
                idx = PTRBNDS;
				DELib_phyArrSnsr[idx] = Exh_pTrbnDs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_pTrbnDs * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPTrbnDs);
                DELib_idxArrSnsr[idx] = DELIB_PTRBNDS;
                #endif
                /**************************************************************************************************/
                #if(PPFLTUS_TYPAVL_SY)
                idx = PPFLTUS;
				DELib_phyArrSnsr[idx] = Exh_pPFltUs;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_pPFltUs * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPPFltUs);
                DELib_idxArrSnsr[idx] = DELIB_PPFLTUS;
                #endif
                /**************************************************************************************************/
                #if(PPFLTDIFF_TYPAVL_SY)
                idx = PPFLTDIFF;
				DELib_phyArrSnsr[idx] = Exh_pPFltDiff;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Exh_pPFltDiff * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPPFltDiff);
                DELib_idxArrSnsr[idx] = DELIB_PPFLTDIFF;
                #endif
                /**************************************************************************************************/
				#if(BRKBSTP_TYPAVL_SC)
                idx = BRKBSTP;
				DELib_phyArrSnsr[idx] = BrkBstP_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)BrkBstP_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibBrkBstP);
                DELib_idxArrSnsr[idx] = DELIB_BRKBSTP;
                #endif
                /**************************************************************************************************/
				#if(CRKCSPABSLT_TYPAVL_SY)
                idx = CRKCSPABSLT;
				DELib_phyArrSnsr[idx] = CrkcsPAbslt_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CrkcsPAbslt_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCrkcsPAbslt);
                DELib_idxArrSnsr[idx] = DELIB_CRKCSPABSLT;
                #endif
                /**************************************************************************************************/
				#if(GBXOILP_TYPAVL_SY)
                idx = GBXOILP;
				DELib_phyArrSnsr[idx] = GbxOilP_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)GbxOilP_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibGbxOilP);
                DELib_idxArrSnsr[idx] = DELIB_GBXOILP;
                #endif
                /**************************************************************************************************/
				#if(WTRCOOLTP_TYPAVL_SY)
                idx = WTRCOOLTP;
				DELib_phyArrSnsr[idx] = WtrCooltP_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)WtrCooltP_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibWtrCooltP);
                DELib_idxArrSnsr[idx] = DELIB_WTRCOOLTP;
                #endif
                /**************************************************************************************************/
				#if(WTRCOOLTP1_TYPAVL_SY)
                idx = WTRCOOLTP1;
				DELib_phyArrSnsr[idx] = WtrCooltP1_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)WtrCooltP1_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibWtrCooltP1);
                DELib_idxArrSnsr[idx] = DELIB_WTRCOOLTP1;
                #endif
                /**************************************************************************************************/
				#if(AIRPIN_TYPAVL_SY)
                idx = AIRPIN;
				DELib_phyArrSnsr[idx] = AirPIn_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)AirPIn_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibAirPIn);
                DELib_idxArrSnsr[idx] = DELIB_AIRPIN;
                #endif
                /**************************************************************************************************/
				#if(AIRPOUT_TYPAVL_SC)
                idx = AIRPOUT;
				DELib_phyArrSnsr[idx] = AirPOut_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)AirPOut_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibAirPOut);
                DELib_idxArrSnsr[idx] = DELIB_AIRPOUT;
                #endif
                /**************************************************************************************************/
				#if(COOLTPIN_TYPAVL_SC)
                idx = COOLTPIN;
				DELib_phyArrSnsr[idx] = CooltPIn_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CooltPIn_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCooltPIn);
                DELib_idxArrSnsr[idx] = DELIB_COOLTPIN;
                #endif
                /**************************************************************************************************/
				#if(COOLTPOUT_TYPAVL_SC)
                idx = COOLTPOUT;
				DELib_phyArrSnsr[idx] = CooltPOut_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)CooltPOut_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCooltPOut);
                DELib_idxArrSnsr[idx] = DELIB_COOLTPOUT;
                #endif
                /**************************************************************************************************/
				#if(HPDIFF_TYPAVL_SC)
                idx = HPDIFF;
				DELib_phyArrSnsr[idx] = HPDiff_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HPDiff_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHPDiff);
                DELib_idxArrSnsr[idx] = DELIB_HPDIFF;
                #endif
                /**************************************************************************************************/
				#if(HPIN_TYPAVL_SC)
                idx = HPIN;
				DELib_phyArrSnsr[idx] = HPIn_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HPIn_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHPIn);
                DELib_idxArrSnsr[idx] = DELIB_HPIN;
                #endif
                /**************************************************************************************************/
				#if(HPOUTPRR_TYPAVL_SY)
                idx = HPOUTPRR;
				DELib_phyArrSnsr[idx] = HPOutPrr_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HPOutPrr_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHPOutPrr);
                DELib_idxArrSnsr[idx] = DELIB_HPOUTPRR;
                #endif
                /**************************************************************************************************/
				#if(HTANKP_TYPAVL_SY)
                idx = HTANKP;
				DELib_phyArrSnsr[idx] = HTankP_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)HTankP_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibHTankP);
                DELib_idxArrSnsr[idx] = DELIB_HTANKP;
                #endif
                /**************************************************************************************************/
				#if(EXHPPFLT_TYPAVL_SY)
                idx = EXHPPFLT;
				DELib_phyArrSnsr[idx] = ExhPPflt_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)ExhPPflt_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibExhPPflt);
                DELib_idxArrSnsr[idx] = DELIB_EXHPPFLT;
                #endif
                /**************************************************************************************************/
				#if(CACDSPLP_TYPAVL_SC)
                idx = CACDSPLP;
				DELib_phyArrSnsr[idx] = Air_pCACDsPLP;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)Air_pCACDsPLP * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibCACDsPLP);
                DELib_idxArrSnsr[idx] = DELIB_CACDSPLP;
                #endif
                /**************************************************************************************************/
				#if(PEXHMNFLD_TYPAVL_SC)
                idx = PEXHMNFLD;
				DELib_phyArrSnsr[idx] = PExhMnfld_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)PExhMnfld_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPExhMnfld);
                DELib_idxArrSnsr[idx] = DELIB_PEXHMNFLD;
                #endif
                /**************************************************************************************************/
				#if(PTRBNABSLTUS_TYPAVL_SC)
                idx = PTRBNABSLTUS;
				DELib_phyArrSnsr[idx] = PTrbnAbsltUs_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)PTrbnAbsltUs_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibPTrbnAbsltUs);
                DELib_idxArrSnsr[idx] = DELIB_PTRBNABSLTUS;
                #endif
                /**************************************************************************************************/
				#if(FLFLTDSP_TYPAVL_SC)
                idx = FLFLTDSP;
				DELib_phyArrSnsr[idx] = FlFltDsP_p;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)((real32)FlFltDsP_p * (real32)100);
				#endif
                DELib_stArrSnsr[idx] = DSM_GetDscPermission(FId_DELibFlFltDsP);
                DELib_idxArrSnsr[idx] = DELIB_FLFLTDSP;
                #endif
                /**************************************************************************************************/

				/**************************************************************************************************/
				/*    DIGITAL	SENSOR                                                                            */
				/**************************************************************************************************/
				idx = NODIG;
				DELib_phyArrSnsr[idx] = 0;
				#if(COL_FLOAT_FEAT==1)
                DELib_xArrSnsr[idx] = (real32)0;
				#endif
                DELib_stArrSnsr[idx] = 0;
				DELib_idxArrSnsr[idx] = DELIB_NODIG;

                /**************************************************************************************************/
				#if(PASSDOORRDNT_TYPAVL_SC)
				idx = PASSDOORRDNT;
				DELib_phyArrSnsr[idx] = PassDoorRdnt_stActSens;
				#if(COL_FLOAT_FEAT==1)
				DELib_xArrSnsr[idx] = PassDoorRdnt_stActSens;
				#endif
				DELib_stArrSnsr[idx]  = DSM_GetDscPermission(FId_DELibPassDoorRdnt);
				DELib_idxArrSnsr[idx] = DELIB_PASSDOORRDNT;
				#endif
                /**************************************************************************************************/
}

void DELib_Snsr_Read(uint16 idxSnsr, DELib_Snsr_Info *temp)
{
	uint16 idx_map;
	for(idx_map=0; ((idx_map<DELIB_TOTALSNSR_SC) && (DELib_idxArrSnsr[idx_map] != idxSnsr)); idx_map++)
	{
		/* for loop is used to get the mapping of proper index for the sensor required */
		/*Do Nothing*/
	}
	if(idx_map<DELIB_TOTALSNSR_SC)
	{
	temp->phyval	= DELib_phyArrSnsr[idx_map];
	#if(COL_FLOAT_FEAT==1)
	temp->phyval_f  = DELib_xArrSnsr[idx_map];
	#endif
    temp->stvld     = DELib_stArrSnsr[idx_map];
	}
	else
	{
	temp->phyval	= 0;
	#if(COL_FLOAT_FEAT==1)
	temp->phyval_f  = (real32)0;
	#endif
    temp->stvld     = 0;	
	}

}
