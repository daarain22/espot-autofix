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
 * $FDEF______:$
 *
 *************************************************************************
 * List of changes
 * $History$
 ***************************************************************************************************
</RBHead>*/
#ifndef _DELIB_GLBSRVSNSRSELN_PUB_H                                    /* protect multiple includes              */
#define _DELIB_GLBSRVSNSRSELN_PUB_H                                    /* obsolete when consolidation is ready   */

#include "delib_elecactr_auto.h"
#include "delib_stdactr_auto.h"
#include "delib_stdsens_auto.h"


enum SNSR
{	
	/************************************************/
	/*				Temperature Sensor				*/
	/************************************************/
	DFLTEMP
	,NOTEMP
	#if(ENVT_TYPAVL_SY)
	,ENVT
	#endif
	#if((INTKAIRT_SNSR1POS_SC == 5)||(INTKAIRT_SNSR2POS_SC == 5)||(INTKAIRT_SNSR3POS_SC == 5))
	,AFST
	#endif
	#if((INTKAIRT_SNSR1POS_SC == 4)||(INTKAIRT_SNSR2POS_SC == 4)||(INTKAIRT_SNSR3POS_SC == 4))
	,CACUST
	#endif
	#if((INTKAIRT_SNSR1POS_SC == 3)||(INTKAIRT_SNSR2POS_SC == 3)||(INTKAIRT_SNSR3POS_SC == 3))
	,CACDST
	#endif
	#if((INTKAIRT_SNSR1POS_SC == 1)||(INTKAIRT_SNSR2POS_SC == 1)||(INTKAIRT_SNSR3POS_SC == 1))
	,TINTKVUS
	#endif
	#if(CENGDST_TYPAVL_SY)
	,CENGDST
	#endif
	#if(OILT_TYPAVL_SY)
	,OILT
	#endif
	#if(FUELT_TYPAVL_SY)
	,FUELT
	#endif
	#if(TEGRCLRUS_TYPAVL_SY)
	,TEGRCLRUS
	#endif
	#if(TEGRCLRDS_TYPAVL_SY)
	,TEGRCLRDS
	#endif
	#if(TTRBNUS_TYPAVL_SY)
	,TTRBNUS
	#endif
	#if(TOXICATUS_TYPAVL_SY)
	,TOXICATUS
	#endif
	#if(TOXICATDS_TYPAVL_SY)
	,TOXICATDS
	#endif
	#if(TPFLTUS_TYPAVL_SY)
	,TPFLTUS
	#endif
	#if(TPFLTDS_TYPAVL_SY)
	,TPFLTDS
	#endif
	#if(CENGUST_TYPAVL_SY)
	,CENGUST
	#endif
	#if(TEGRCLR2DS_TYPAVL_SY)
	,TEGRCLR2DS
	#endif
	#if(TEGRCLRLPDS_TYPAVL_SC)
	,TEGRCLRLPDS
	#endif
	#if(CTEGRCLRUS_TYPAVL_SY)
	,CTEGRCLRUS
	#endif
	#if(CCACLPDST_TYPAVL_SY)
	,CCACLPDST
	#endif
	#if(DELIB_ENGDATENG_TYPAVL_SC)
	,ENGDATENG
	#endif
	#if(DELIB_HVDDC_TYPAVL_SC)
	,HVDDC
	#endif
	#if(HYDSYSLOPT_TYPAVL_SC)
	,HYDSYSLOPT
	#endif
	#if(HYDSTORGHIPT_TYPAVL_SC)
	,HYDSTORGHIPT
	#endif
	#if(ENGMIDT_TYPAVL_SC)
	,ENGMIDT
	#endif
	#if(HVACSPT_TYPAVL_SC)
	,HVACSPT
	#endif
	#if(ENGCMPTMTT_TYPAVL_SY)
	,ENGCMPTMTT
	#endif
	#if(CENGUST2_TYPAVL_SC)
	,CENGUST2
	#endif
	#if(SCTPMP1T_TYPAVL_SY)
	,SCTPMP1T
	#endif
	#if(CTEVINVRUS_TYPAVL_SY)
	,CTEVINVRUS
	#endif
	#if(CTEVCHRGRDS_TYPAVL_SY)
	,CTEVCHRGRDS
	#endif
	#if(CTEVLEDS_TYPAVL_SY)
	,CTEVLEDS
	#endif
	#if(CTEVEMDS_TYPAVL_SY)
	,CTEVEMDS
	#endif
	#if(CHDT_TYPAVL_SC)
	,CHDT
	#endif
	#if(HYDSTORGLOPT_TYPAVL_SC)
	,HYDSTORGLOPT
	#endif
	#if(HYDSYSHIPTSEC_TYPAVL_SC)
	,HYDSYSHIPTSEC
	#endif
	#if(CCACHPDST_TYPAVL_SY)
	,CCACHPDST
	#endif
	#if(GBXOILT_TYPAVL_SY)
	,GBXOILT
	#endif
	#if(AIRTIN_TYPAVL_SC)
	,AIRTIN
	#endif
	#if(AIRTOUT_TYPAVL_SY)
	,AIRTOUT
	#endif
	#if(COOLTTIN_TYPAVL_SC)
	,COOLTTIN
	#endif
	#if(COOLTTOUT_TYPAVL_SY)
	,COOLTTOUT
	#endif
	#if(COOLTTRADROUT_TYPAVL_SC)
	,COOLTTRADROUT
	#endif
	#if(HTANKT_TYPAVL_SY)
	,HTANKT
	#endif
	#if(HTIN_TYPAVL_SC)
	,HTIN
	#endif
	#if(HTOUT_TYPAVL_SC)
	,HTOUT
	#endif
	#if(CACDSTLP_TYPAVL_SC)
	,CACDSTLP
	#endif
	#if(ENGOILT_TYPAVL_SC)
	,ENGOILT
	#endif
	#if(AIRHUMT_TYPAVL_SC)
	,AIRHUMT
	#endif
	#if(CMPRHP2DST_TYPAVL_SC)
	,CMPRHP2DST
	#endif
	#if(OILCOOLRDST_TYPAVL_SC)
	,OILCOOLRDST
	#endif
	/************************************************/
	/*					Pressure Sensor				*/
	/************************************************/
	,NOPRES
	#if(ENVP_TYPAVL_SY)
	,ENVP
	#endif
	#if(PAIRFLTDS_TYPAVL_SY)
	,PAIRFLTDS
	#endif
	#if(CACUSP_TYPAVL_SY)
	,CACUSP
	#endif
	#if(CACDSP_TYPAVL_SY)
	,CACDSP
	#endif
	#if(PINTKVUS_TYPAVL_SY)
	,PINTKVUS
	#endif
	#if(OILP_TYPAVL_SY)
	,OILP
	#endif
	#if(FUELP_TYPAVL_SY)
	,FUELP
	#endif
	#if(PTRBNUS_TYPAVL_SY)
	,PTRBNUS
	#endif
	#if(PTRBNDS_TYPAVL_SY)
	,PTRBNDS
	#endif
	#if(PPFLTUS_TYPAVL_SY)
	,PPFLTUS
	#endif
	#if(PPFLTDIFF_TYPAVL_SY)
	,PPFLTDIFF
	#endif
	#if(BRKBSTP_TYPAVL_SC)
	,BRKBSTP
	#endif
	#if(CRKCSPABSLT_TYPAVL_SY)
	,CRKCSPABSLT
	#endif
	#if(GBXOILP_TYPAVL_SY)
	,GBXOILP
	#endif
	#if(WTRCOOLTP_TYPAVL_SY)
	,WTRCOOLTP
	#endif
	#if(WTRCOOLTP1_TYPAVL_SY)
	,WTRCOOLTP1
	#endif
	#if(AIRPIN_TYPAVL_SY)
	,AIRPIN
	#endif
	#if(AIRPOUT_TYPAVL_SC)
	,AIRPOUT
	#endif
	#if(COOLTPIN_TYPAVL_SC)
	,COOLTPIN
	#endif
	#if(COOLTPOUT_TYPAVL_SC)
	,COOLTPOUT
	#endif
	#if(HPDIFF_TYPAVL_SC)
	,HPDIFF
	#endif
	#if(HPIN_TYPAVL_SC)
	,HPIN
	#endif
	#if(HPOUTPRR_TYPAVL_SY)
	,HPOUTPRR
	#endif
	#if(HTANKP_TYPAVL_SY)
	,HTANKP
	#endif
	#if(EXHPPFLT_TYPAVL_SY)
	,EXHPPFLT
	#endif
	#if(CACDSPLP_TYPAVL_SC)
	,CACDSPLP
	#endif
	#if(PEXHMNFLD_TYPAVL_SC)
	,PEXHMNFLD
	#endif
	#if(PTRBNABSLTUS_TYPAVL_SC)
	,PTRBNABSLTUS
	#endif
	#if(FLFLTDSP_TYPAVL_SC)
	,FLFLTDSP
	#endif
	
	/************************************************/
	/*				Digital Sensor					*/
	/************************************************/	
	,NODIG
	#if(PASSDOORRDNT_TYPAVL_SC)
	,PASSDOORRDNT
	#endif
};

void DELib_GlbSrvSnsrSeln_Proc(void);
#endif //_DELIB_GLBSRVSNSRSELN_PUB_H
