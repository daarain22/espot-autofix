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

#ifndef DELIB_ELECACTRVDPOSNGOVR_INF_H_
#define DELIB_ELECACTRVDPOSNGOVR_INF_H_

#if (COL_ELECACTR_FEAT == 1)

typedef struct
{

    sint32 tiDisplay[ACTR_TIDISPLAY_ARRAY_SIZE];
    sint32 drActFltState;
	sint32 duRawFltState;
    
    sint16 uRawOld;
    
    uint8 cntduRaw;
	#if (COL_HBR_FEAT == 1)
	bool stERHbrOn;
	bool stEFHbrOn;
	#endif // COL_HBR_FEAT == 1

}ActrLib_VDPOSGOV1_stat;








/*---------------------------------------------*/

typedef struct
{
    uint32 stMon2msg;
    uint32 stMon3msg;
    uint32 stMonGovr;
    sint16 rActmsg;
    sint16 rDesVal;
	sint16 drDesVal;
    sint16 rEMFComp;
    sint16 rFrc2msg;
    sint16 rGov2Maxmsg;
    sint16 rGov2Minmsg;
    sint16 rGovActrByp;
    sint16 rGovDesVal;
    sint16 rHystmsg;
    sint16 rOutDMax;
    sint16 rPreCtrlVal;
    sint16 uRawmsg;
    sint16 rGovActrRls;
    sint16 rGovMinTemp;
    sint16 rGovMaxTemp;
	sint16 tArmtr;
	uint16 stLimIniI;
	uint16 stIniI;
    bool dirRlsFunc;
	sint16 drDesValFlt;
}DELIB_PIDGOVR_MSG_IMPL;

typedef struct
{
    DSM_FIdType fidfrzVal;
}DSM_ELECACTRGOVR_IMPL;

typedef struct
{

    DELIB_PIDGOVR_MSG_IMPL pidMsg;
    DSM_ELECACTRGOVR_IMPL dsm;
    DELIB_ELECACTRPIDGOVR_IMPL *ElecActrPIDGovr;
    DELIB_ELECACTRPIDGOVRCAL_T_IMPL *ElecActrPIDGovrCal;
    DELIB_IMGOVRLRNT_CAL_T_IMPL *ImGovrLrntCal;
    DELib_ElecActr_SensCal_t const *sensCal;
    DELib_ElecActr_PosGovCal_t const *posGovCal;

    DSM_FIdType frzVal;
    Pwmout_signal_t sig_O_P_CJ945;
#if(COL_CJ945CAL_FEAT)
    Pwmout_appar_t const *pwm;
    #if(ECU_GENR_SY == 6)
    uint8   swtDutyCycInv_C;
    #endif
#endif
#if(COL_HBR_FEAT)
    Hbr_Signal_t sig_O_P_HBR;
    DELib_ElecActr_HbrCal_t const *HbrCal;
#endif
    uint32 *stMon2msg;
    uint32 stMon3msg;
    uint32 stMon;
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    uint32 CJ230MSLOC;
    uint32 CJ945MSLOC;
    uint8 HESrv_stMSid_loc;
#endif
#if(COL_ETCACTRTST_FEAT == 1)
    uint16 stTst;
    sint16 rTst_loc;
#endif
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    sint16 rGovMaxTemp;
    sint16 rGovMinTemp;
	sint16 tArmtr;
#endif
    /* RCMS00781446: Autosar naming convention for DELib Labels.*/
    sint16 *ratActPosnmsg;
    const sint16 *ratActLinCur;
    sint16 *uRawmsg;
#if (COL_PLSTCMP_FEAT == 1)
    sint16 uRawPlst;
#endif
    sint16 *rSensmsg;
    real32 *rTransfCur;
    sint16 rGovDesVal;
    sint16 *rActmsg;
	sint16 *tiDfltMov;
    sint16 *rActrmsg;
    sint16 rDesVal;
    const sint16 *rCnv_CUR;
	const sint16 *rDflDtyCyc_CUR;
    sint16 *rHWE;
    sint16 *rGovDvtmsg;
    sint16 *rGovActrmsg;
    sint16 *rCoilComp;
    sint16 rEMFComp;
    sint16 pDsbcmsg;
    sint16 rGovActrByp;
    sint16 *rGovMaxmsg;
    sint16 *rGovMinmsg;
    sint16 facCorFltmsg;
    sint16 rPsByp;
    sint16 *rActSignmsg;
    sint16 *rOutDRaw;
    sint16 *rOutD;
    sint16 *drActmsg;
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
	DELib_ElecActr_NoiseCal_t const *NoiseCal;
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
    sint16 rPsDiamsg;
    sint16 *rOutI;
    sint16 *rActrLimMsg;
    sint16 Epm_nEng_loc;
	sint16 drDesVal;
	sint16 drDesValFlt;
	uint16 *stLimIniI;
	uint16 stIniI;
#if ( COL_DELIB_ELECACTR_AVRGFLTSIZ_FEAT >= 1 )
    uint8 numArrSize;
#endif /*(COL_FIRAVL_FEAT == 1)*/
#if(COL_ETCACTROFSLRN_FEAT == 1)
    uint8 stTstrOfsLrn;
#endif
    uint8 *stADCFIDErr;
    uint8 lrn_o_p_Ats;
    uint8 dtyCyc_o_p_Ats;
    sint16 *duRawmsg;
#if (COL_DELIB_ELECACTR_AVRGSPDFLTSIZ_FEAT > 0)
    uint8 numduRawArrSize;
    sint16 *duRawArr;
    sint16 *duRawArrCopy;
# endif //COL_DELIB_ELECACTR_AVRGSPDFLTSIZ_FEAT
	sint16 rSensPWMINmsg;
	sint16 *rActOld;
    uint32 *stMonGovr;
}ActrLib_VDPOSGOV1_msg;

typedef struct
{

	sint16  rLrntOut_mp; 
#if(COL_SENTCAL_FEAT == 1)
    uint16 cntErrSENT_mp;
    sint16 SENTDat_mp;
#endif
#if ( COL_DELIB_ELECACTR_AVRGFLTSIZ_FEAT == 1 )
    sint16 uRawFltd2_mp;
#endif /*(ACTRLIB_FIRAVL_SY == 1)*/
    sint16 rOutP_mp;
    sint16 rCnv_mp;
    sint16 rFrc_mp;
	uint16 stLimIniI_mp;	
#if (COL_HBR_FEAT == 1)	
	uint8 stHbrgSwtOn_mp;
#endif //COL_HBR_FEAT == 1
#if (COL_CJ945CAL_FEAT == 1 && ECU_GENR_SY == 6)
	sint16 rPsInv_mp;
#endif
}ActrLib_VDPOSGOV1_mp;

#endif /*(COL_ELECACTR_FEAT == 1)*/
#endif /* DELIB_ELECACTRVDPOSGOVR_INF_H_ */
