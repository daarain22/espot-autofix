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

#ifndef DELIB_STDACTRDD_H_
#define DELIB_STDACTRDD_H_


typedef struct
{
   uint32  stMon;
   uint32  *stMonDD;

   Pwmout_signal_t                  sig_O_P;
   Dio_Signal_t                     sigdig_O_D;
   DevLib_DigOutPar_t        const *digout;
   Pwmout_appar_t            const *pwm;
   DevLib_PWMOutPar_t        const *pwmout;
   const sint16                    *rCnv_MAP;
   sint16                    EnvP_p_loc;
   #if(COL_HBROUTCAL_FEAT)
   Hbr_Signal_t                     sig_O_HBR;
   DELib_StdActr_HbrCal_t    const *StdHbrCal;
   #endif
   #if (COL_DIAFADEOUT_FEAT == 1)
   DELIB_DIAFADOUTCAL_IMPL      *diafadeoutcal;
   #endif
#if (COL_PWMOUTCAL_FEAT == 1)
    DELIB_HLDCURLIMIT_IMPL          *HldLmt;
    DELIB_HLDCAL_IMPL               *HldLmtCal;
    const sint16                    *frqPs_CUR;
	sint16							Epm_nEng_loc;
 	#if(COL_EXTFRQDMD_FEAT)
	    sint16                      fActr;
    #endif
	uint32							stMonCo;
	#if(ECU_GENR_SY == 6)
    uint8   swtDutyCycInv_C;
    #endif
#endif
    sint16                          *rpsMin;
    sint16                          *rpsMax;
    sint16                          *rPs;
	 sint16                         rActr;
    sint16                           rPsByp;
    sint16                           BattU_facCor_loc;

    /*sint16                          rDesVal;*/
    bool                            *stPs;
   #if(COL_STDACTRDITHER_FEAT)
    DELib_Dither_Struct *Dither_ptr;
    uint16 tDitherAmp_C;
    const sint16    *rDitherAmp_MAP;
   #endif
   uint8     o_dtycyc_s_Ats;
   uint16    DevLib_stPwrStgEnaCond_loc;
}ActrElec_DDMsg;

typedef struct
{
    uint8                     stHys;
    sint16                    rActrOld;
    #if(COL_STDACTRDITHER_FEAT)
    DELib_Dither_Stat_Struct *Dither_Stat_ptr;
    #endif //dither
	
}ActrElec_DDStat;


typedef struct
{
    sint16          rPsDiaLim_mp;
    sint16          tEngDaFrqPs_mp;
    sint16          tiPeriod_mp;
    #if (COL_PWMOUTCAL_FEAT == 1 && ECU_GENR_SY == 6)
	sint16 rPsInv_mp;
    #endif
}DELib_StdActrDD_mp;

#endif /* DELIB_STDACTRDD_H_ */
