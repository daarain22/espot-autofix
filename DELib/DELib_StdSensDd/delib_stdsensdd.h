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




#ifndef _DELIB_STDSENSDD_H
#define _DELIB_STDSENSDD_H

#include "delib_glbdef.h"

typedef struct
{
    DSM_FIdType sspMon;       /*FID for analog sensor supply error */
    DSM_FIdType FidSigErr;    /*FID for general CAN error */
    DSM_DFCType srcMin;       /*DFC for SRC check */
    DSM_DFCType srcMax;       /*DFC for SRC check */
    DSM_DFCType Sig;          /*DFC for CAN Signal check */
    sint16 *uRawmsg;
    sint16 *rDtyCycRawmsg;
    sint16 *tiPerRawmsg;
    sint16 *tSensmsg;
	sint16 *tSensmsgCpl;
	sint16 uRawptr;
    sint16 rDtyCycRawptr;
    sint16 tiPerRawptr;
    sint16 tSensptr;
	sint16 tSensptrCpl;
    sint16 caninputmsg;
    #if(COL_STDSENSPNP_FEAT==1)
    uint8               CodVarMsk;
    #endif
    #if(COL_DIGSENS_FEAT==1)
	bool   stRaw;
    #endif //(COL_ADCSENS_FEAT==1)
	const sint16 *tADCSensTransf_CUR;
	const sint16 *tPWMSensTransf_MAP;
	#if(COL_SPDSENS_FEAT==1)
	uint8	stPwmTmrOvf;
	sint16 Epm_nEng_loc;
	sint16 reslHndlrmsg;
	sint32 tiPerRawSpdSnsrptr;
	#if(DELIB_RQONE00374908_SC == 1)
	sint16 ActrAswInp;
	sint16 rDesMin_C;
	#endif /*DELIB_RQONE00374908_SC == 1*/
	#endif//COL_SPDSENS_FEAT == 1
	#if(COL_FLOAT_FEAT==1)
	real32 uRawptr_f;
	uint32 tADCSensTransf_CUR_N_u32;
	const real32 *tADCSensTransf_CUR_XDist_r32;
	const real32 *tADCSensTransf_CUR_Values_r32;
	real32 tSensptr_f;
	real32 *tSensmsg_f;
	real32 rDtyCycRawptr_f;
    real32 tiPerRawptr_f;
	uint32 tPWMSensTransf_MAP_Nx_u32;
	uint32 tPWMSensTransf_MAP_Ny_u32;
	const real32 *tPWMSensTransf_MAP_XDist_r32;
	const real32 *tPWMSensTransf_MAP_YDist_r32;
	const real32 *tPWMSensTransf_MAP_Values_r32;
	#endif
    bool                             bCodAvl;
	#if(DELIB_RQONE00422998_SC == 1 && COL_ADCSENS_FEAT == 1)
	sint16	srcOpn_loc;
	DSM_DFCType srcOpn;
	#endif //(DELIB_RQONE00422998_SC == 1 && ADCSENS_FEAT == 1)
}DELib_StdSens_DD_msg;

typedef struct
{
#if(COL_DIGSENS_FEAT==1)
	DELib_DigIn_stat   stDebDigSens;
#endif //(COL_DIGSENS_FEAT == 1)
}DELib_StdSens_DD_stat;

#endif
