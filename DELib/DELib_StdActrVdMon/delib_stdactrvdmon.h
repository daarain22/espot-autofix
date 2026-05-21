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

#ifndef DELIB_STDACTRVDMON_H_
#define DELIB_STDACTRVDMON_H_


#if (COL_STDACTR_FEAT == 1)
#define DELIB_STDACTRVDMON_DIGPWRSTGDIAG_START 0
#define DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TON   1
#define DELIB_STDACTRVDMON_DIGPWRSTGDIAG_TOFF  2
#define DELIB_STDACTRVDMON_DIGPWRSTGDIAG_WAIT  3
#endif
#if (COL_STDACTR_FEAT == 1)


enum stMSErrBitPosStdActr{ STDACTR_DFC_SCB_BP,
                           STDACTR_DFC_SCG_BP,
                           STDACTR_DFC_OL_BP,
                           STDACTR_DFC_OVRTMP_BP,
                           STDACTR_DFC_DIAGGRDKEY1_BP,
                           STDACTR_DFC_DIAGGRDKEY2_BP,
                           STDACTR_DFC_DIAGGRDKEY3_BP,
                           STDACTR_DFC_DIAGGRDKEY4_BP,
                           STDACTR_DFC_DIAGGRDKEY5_BP,
                           STDACTR_DFC_DIAGGRDKEY6_BP,
                           STDACTR_DFC_DIAGGRDKEY7_BP,
                           STDACTR_DFC_DIAGGRDKEY8_BP,
                           STDACTR_DFC_DIAGGRDKEY9_BP,
                           STDACTR_DFC_DIAGGRDKEY10_BP,
						   STDACTR_DFC_DIAGGRDKEY11_BP,
						   STDACTR_DFC_DIAGGRDKEY12_BP,
                           STDACTR_DFC_HBROPNLD_BP,
                           STDACTR_DFC_HBROVRTMP_BP,
                           STDACTR_DFC_HBROVRCURR_BP,
                           STDACTR_DFC_HBRTMPOVRCURR_BP,
                           STDACTR_DFC_HBRUNDVTG_BP,
                           STDACTR_DFC_HBRSCOVRLD_BP,
                           STDACTR_DFC_HBRSCBATT1_BP,
                           STDACTR_DFC_HBRSCBATT2_BP,
                           STDACTR_DFC_HBRSCGND1_BP,
                           STDACTR_DFC_HBRSCGND2_BP,                           
						   STDACTR_DFC_CTRLDECLD_BP,
						   STDACTR_DFC_JAMVLV_BP,
						   STDACTR_DFC_JAMVLVRHU_BP,
						   STDACTR_DFC_JAMVLVALTV_BP,
						   STDACTR_DFC_OLTMP_BP,
						   STDACTR_DFC_DIAGGRDKEYERR_BP,
						   STDACTR_DFC_CTRLDEMAX_BP,
						   STDACTR_DFC_CTRLDEMIN_BP,
						   STDACTR_DFC_PYFBSIGERR_BP,
						   STDACTR_DFC_DIAGGRDKEYERRRHU_BP,
						   STDACTR_DFC_DIAGGRDKEY1RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY2RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY3RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY4RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY5RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY6RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY7RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY8RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY9RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY10RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY11RHU_BP,
						   STDACTR_DFC_DIAGGRDKEY12RHU_BP,
						   STDACTR_DFC_NUMDFC};
typedef struct
{
    Pwmout_signal_t                  sig_O_P;
    Dio_Signal_t                     sigdig_O_D;
    DevLib_DigOutPar_t        const *digout;
    //Pwmout_appar_t            const *pwm;
    DevLib_PWMOutPar_t        const *pwmout;
    uint8                           o_s_Ats;
	uint8                           o_dtycyc_s_Ats;
#if(COL_HBROUTCAL_FEAT)
    DELib_StdActr_HbrCal_t    const *StdHbrCal;
    DiaActr_ElecHBrdgDiagSigPrmClass_t const *StdHbrDiaCal;
    Hbr_Signal_t                     sig_O_HBR;
    DSM_DFCType hBrgOpnLd;
    DSM_DFCType hBrgOvrCurr;
    DSM_DFCType hBrgTempOvrCurr;
    DSM_DFCType hBrgOvrTemp;
    DSM_DFCType hBrgUndrVltg;
    DSM_DFCType hBrgShCirOvrLd;
    DSM_DFCType hBrgShCirBatt1;
    DSM_DFCType hBrgShCirBatt2;
    DSM_DFCType hBrgShCirGnd1;
    DSM_DFCType hBrgShCirGnd2;
#endif
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_STDACTR_MSERRCOM_FEAT == 1)
    uint32                          *stMSErr;
#endif
#if (COL_DIAFADEOUT_FEAT == 1)

    DSM_DFCType               olTmp;
    sint16                       *tiSwtOff;
    DELIB_DIAFADOUT_IMPL         *diafadeout;
    DELIB_DIAFADOUTCAL_IMPL      *diafadeoutcal;
#endif
   DELIB_STDDIAG_IMPL            StdActrDiag;
#if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    DELib_DGK_Msg_t               DGKDiagmsg;
	DELIB_DIAGGRDKEY_IMPL 		  *DGKSelf;
#endif
#if ((COL_DELIB_STDACTR_DGKCAL_FEAT == 1)	 && (COL_OBD_RHUSTD_FEAT == 1))
	DELib_DFCSel_msg				 DFCSelmsg;
    #if (COL_STDACTRCLDSTRT_FEAT == 1)
    DSM_DFCType                      DFCJamVlvRHU;
	#endif
#endif	
#if (COL_OBD_RHUSTD_FEAT == 1)
    uint8							 stObd;
#endif		
    DSM_DFCType                      scb;
    DSM_DFCType                      scg;
    DSM_DFCType                      ol;
    DSM_DFCType                      ovrTemp;
    DSM_DSQType                      dsq;
    DSM_DSQType                      dsqSens;
#if(DELIB_RQONE00446098_SC == 1 && COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
    DSM_FIdType                     FidQlyActrRed;
    DSM_FIdType                     FidQlyActrInvld;
    uint8                           stSensDSQ;
#endif
    uint32                           stErr;
    uint32                          *stMon;
    uint32                          stMonCo;
    uint32                          stMonDDSens;
    sint16                          rPs;
    sint16                           BattU_facCor_loc;
    uint16                           DevLib_stPwrStgEnaCond_loc;
#if(COL_DIAFADEOUT_FEAT == 1)
    //sint16                           rps_curr;
    //sint16                             CEngUsT_t_loc;
    uint8                           *stOLCnf;
    uint8                           *ctOLCnf;
    uint8                           *stOLActv;
    DSM_FIdType                      FidDiaFadeOut;
#endif
#if(COL_HBROUTCAL_FEAT)
    uint8                           stHbrOLDiagExtReq;
    uint8                           *stHbrOLDiagStMac;
#endif
#if (COL_CODAVL_FEAT == 1)
    bool                             bCodAvl;
#endif
#if(COL_STDACTRPNP_FEAT == 1)
    uint8                     CodVarMsk;
#endif
    uint8                       stPs;
#if (COL_PLAUSIBILITY_FEAT == 1)
    uint8                     *stPlaus;
    DSM_DFCType   CtrlDeMax;
    DSM_DFCType   CtrlDeMin;
    DSM_DFCType   PyFbSigErr;
    DSM_FIdType   FidPy;
#endif
    DSM_FIdType   FidMon;
    DSM_FIdType   FidPwrStg;
#if (COL_STDACTRCLDSTRT_FEAT == 1)	
	
	DELib_CldStrt_t const 		*CldStrtCal;
	const sint16 				*tiAftStrt_CUR; 
	const sint16 				*tEngCld_CUR;
#if (COL_DELIB_STDACTR_DGKCAL_FEAT == 1)
	DSM_DFCType                      DFCJamVlv;
	DSM_DFCType                      DFCJamVlvAltv;
	DSM_DFCType                      CtrlDeCld;
    sint16                           vVehMax_C;
    sint16                           const *tEngHeat_CUR;
    sint16                           VehV;
    uint8                            stHotLmp;	
	DSM_FIdType                      FIdAdvDGKJam;
#endif
#endif
#if (COL_STDACTRATSRLS_FEAT == 1)
	DELib_ATSCal_t				const *ATSCal;
	DELib_ATSParam_Struct		ATSParam;
#endif
	DELib_CldStrtParam_Struct 	CldStrtParam;	
	sint16 						EnvT_t_loc;
	DSM_DSQType               dsqactr;
#if (COL_STDACTRATSRLS_FEAT == 1)		
#if(TECU_TMSGFMT_SC == 2)
	sint16 				*TECU_t_loc;
	uint8 				numECUTSel_C;
#else
	sint16 				TECU_t_loc;
#endif
#endif
#if((COL_DIAGCURRENA_FEAT == 1)	&& ((COL_PWMOUTCAL_FEAT == 1) || (COL_DIGOUTCAL_FEAT == 1)))
	uint8 				stDiagCurr;
	uint8 				swtDiagCurrMsk_C;
#endif
#if(COL_PWMOUTCAL_FEAT == 1)
	DiaActr_SigPrmClass_t	const *stdPwmOutPsDiag;
	DiaActr_DiagSigClass_t	*stdPwmPsDiag;
#endif
#if(COL_DIGOUTCAL_FEAT == 1) 
	DiaActr_SigPrmClass_t	const *stdDigOutPsDiag;
	DiaActr_DiagSigClass_t	*stdDigPsDiag;
#endif
#if((COL_PWMOUTCAL_FEAT) == 1 || (COL_DIGOUTCAL_FEAT) == 1 ) 
	uint8               CoEng_st_loc;
	uint8               *stPwrStgEnaCond;	
	uint32 				*stErrInfo;
#endif
	sint16	BattU_u_loc;
	uint8	stActrAvlDSQ_C;
}DELib_StdActr_VDMonMsg;

typedef struct
{
    sint16                    rPsOld;
#if(COL_HBROUTCAL_FEAT == 1)
    DiaActr_ElecHBrdgDiagSigClass_t *StdHbrgSig;
    SrvB_SWTmrS16             *tmrOpnLd;
#endif
#if((COL_DIAGCURRENA_FEAT == 1)	&& ((COL_PWMOUTCAL_FEAT == 1) || (COL_DIGOUTCAL_FEAT == 1)))
	uint8 				stOLcurrSwOff;
	uint8 				stOLcurrSwOn;	
#endif
#if((COL_PWMOUTCAL_FEAT) == 1 || (COL_DIGOUTCAL_FEAT) == 1) 
	uint8                 ststate;
	uint8                 digDiagTry;
	bool                  stofftimeactOld;
	bool                  stminruntimeactOld;
	SrvB_SWTmrS16         *tmrDiaLimDtyCyc; 
	sint32	tmrPwrStg;
#endif
	bool stHysBattVolt;
	SrvX_DebounceState_t stBattVoltDeb;
}DELib_StdActr_VDMonstat;

typedef struct
{
    uint32           stPrevTstRslt_mp;
	uint8			 selfDiagPostDrv_mp;
	#if((COL_DIAGCURRENA_FEAT == 1)	&& (ECU_GENR_SY == 6))
	uint8			 stOlCurrReq_mp;
	#endif //(COL_DIAGCURRENA_FEAT == 1)&&(ECU_GENR_SY == 6)
}DELib_StdActr_VDMon_mp;
#endif

#endif /* DELIB_STDACTRVDMON_H_ */
