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

#ifndef DELIB_ELECACTRVDSNSR_H_
#define DELIB_ELECACTRVDSNSR_H_

#if (COL_ELECACTR_FEAT == 1)

 #if(HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    #ifndef _ACTRLIB_VDSENSMS_IMPL_
    #define _ACTRLIB_VDSENSMS_IMPL_
    #endif
 #endif /*END OF (HESRV_HETYP_SY == HESRV_MASTERSLAVE)*/


typedef struct
{
    DSM_FIdType ofsLrnInhib;
    DSM_DFCType drftClsd;
    DSM_DFCType drftOpn;
	#if(COL_EXTDDRIFTDIAG_FEAT ==1)
    DSM_DFCType drftrng;
    DSM_DFCType LonTimeDrftClsd;
    DSM_DFCType LonTimeDrftOpn;
    DSM_DFCType ShrtTimeDrftClsd;
    DSM_DFCType ShrtTimeDrftOpn;
	#endif
}ACTRLIB_VDSENS_DFC_IMPL;

typedef struct
{

    uint32 stMonVdSens;
	uint32 stMonmsg;
    uint32 stMon2msg;
    uint32 stMon3msg;
    uint32 CoEng_tiNormal_loc;
    uint16 stOfsLrnEnvCond;
    uint16 stTst;
    uint16 tiActrAdpClsd;
    uint16 tiActrAdpOpn;
    sint16 rDrftClsd;
    sint16 rDrftOpn;
    sint16 uRelPosOpn;
    sint16 uRelPosClsd;
	sint16 uRelPosClsdLrnFst;
	sint16 uRelPosClsdLrnLst;
	sint16 uRelPosOpnLrnFst;
	sint16 uRelPosOpnLrnLst;
    real32 *rTransfCur;
    sint16 EnvP_p_loc;
    sint16 InjCtl_qSetUnBal_loc;
    sint16 Epm_nEng_loc;
    sint16 uRawmsg;
    sint16 pDsbcmsg;
    sint16 rGovDesLimMin;
    sint16 rGovDesLimMax;
    sint16 rActrmsg; /* Control value for usage in offset learn*/
    sint16 rActrLimMsg;

    sint16 uRelPosOpnByp;
    sint16 uRelPosClsdByp;
    uint8 stTstrOfsLrn;
    uint8 Brk_st_loc;
    uint8 numClnVerify;
    uint8 lrn_O_P_Ats;
    sint8 numCntBrk;
	#if(DELIB_RQONE00458807_SC == 1)
    uint8 stClnVrfyOfsLrnEval_C; 
    uint8 flgDiagStrtClnVrfy;
	#endif
}ACTRLIB_VDSENS_MSG_IMPL;

#endif //#if (COL_ELECACTR_FEAT == 1)

#endif /* DELIB_ELECACTRVDSNSR_H_ */
