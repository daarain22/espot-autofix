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

#ifndef DELIB_STDACTRCOORR_H_
#define DELIB_STDACTRCOORR_H_

/**************************************************************************************************************
 * ************************************************************************************************************
 * ***************** Local structure of Coordinator process****************************************************
 * ************************************************************************************************************
 */
typedef struct
{
    DSM_FIdType                      FidOff;
    DSM_FIdType                      FidPwrStgReEnaDis;
    uint32                           stMon;
    uint32                          *stMonCo;
    sint16                           r;
    sint16                          *rDesVal;
    sint16                           rDesValByp;
    sint16                           rPs;
    const sint16                    *rDesActr_CUR;
#if(COL_DIAFADEOUT_FEAT == 1)
    uint8                           stOLActv;
#endif
#if (COL_CODAVL_FEAT == 1)
    bool                             bCodAvl;
#endif
    uint8                           *stDesVal;
    uint8                            o_s_Ats;
    uint16                           DevLib_stPwrStgEnaCond_loc;

    DELIB_MINRUNCAL_IMPL             *MinRncal;
    DELIB_MINRUN_IMPL                *MinRn;
	
	DELib_RlsFunCal_t                const *RlsFunCal;
	DSM_FIdType                      FidRls;
	uint8							 *stRlsActv;
	sint16                           *rRls;
	uint8 							 CoEng_st_loc;
	uint8 							 CoEng_stOld_loc;
	uint8							 *stCoEng;
	#if(COL_PWMOUTCAL_FEAT)
	#if(COL_STDACTRCLDSTRT_FEAT)
	const sint16 					*tiDlyActrDeactvn_MAP;
	sint16 							TDlyActrDeactvnXAxis_mp;
	sint16 							TDlyActrDeactvnYAxis_mp;
	DELib_StdActr_ReFrz_t			*StdReFrzCal;
	#endif
	#endif
	bool							*stFirstEngStrt;
	sint16							VehV_v_loc;
}ActrElec_CoMsg;

typedef struct
{
    uint8                     stHysDesVal;
    bool                      stMoCSOPOld;
    bool                     stFidOld_stc;
	
	uint8					 numRlsTryAbsDrvCyc;
	bool 					 stRlsActvTrnOffDly;
	bool 					 stRlsActvEdgRsngOld;
	bool 					 stRlsActvEdgFlngOld;
	bool 					 stMinOffTimeOld;

	sint32 					tmrRlsActvRsng;
	sint32 					tmrRlsActvFlng;
	sint32					rDesValSlwRespState;
	#if (COL_PWMOUTCAL_FEAT)
	sint32 					tiActvnDly;
	bool 					stActvnTmpTrnOnDlyOld;
	#if (COL_STDACTRCLDSTRT_FEAT)
	sint32 					tiDeactvnDly;
	bool 					stDeactvnTmpTrnOffDlyOld;
	#endif
	#endif
}ActrElec_CoStat;


#endif /* DELIB_STDACTRCOORR_H_ */
