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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _DELIB_ELECACTRCOLIB_C
#define _DELIB_ELECACTRCOLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/


#include "delib_elecactr_auto.h"


//#include "delib_glbdef_priv.h" // needed for inline functions in coordinator

#if (COL_ELECACTR_FEAT == 1)
#include "delib_elecactrcoorrlib_inf.h"
#include "delib_elecactrcoorrlib_dat.h"
#include "delib_elecactrcoorr.h"
#include "delib_elecactrcoorrlib.h"

#if(COL_MULHYSAVL_FEAT == 1)

LOCAL_INLINE sint16 ActrLib_MulHys(DELib_ElecActr_MulHysCal_t const *cal,
        ActrLib_CO_msg *msg,
        ActrLib_CO_stat *stat,
        sint16 rDesVal
);

#endif /* DELIB_MULHYSAVL_SY == 1 */

#if (COL_CLNVRFY_FEAT == 1)

LOCAL_INLINE sint16 ActrLib_ClnVrfy( ActrLib_CO_msg *msg,
        DELib_ElecActr_ClnVrfyCal_t const *cal,
        DELib_ElecActr_ClnVrfyStat *stat,
        DELib_Eep_t const *DELibEEP,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        sint16 *rActSprgDiff,

        uint32 swtConf2_C,

        sint32 Dt
);
#endif /* DELIB_CLNVRFYAVL_SY == 1 */

#if (COL_DESVALOSCI_FEAT == 1)

LOCAL_INLINE sint32 ActrLib_DesValOsci( DELib_ElecActr_DesValOsciCal_t const *cal,
        const ActrLib_CO_msg *msg,
        DELib_ElecActr_DesValOsciStat_t *stat,
        sint16 *rDesVal,
        sint32 Dt
);
#endif /* DELIB_DESVALOSCI_SY == 1 */

/**************************************************************************************************/
/* Function Name        : Elecactr_CO()                                                            */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/***/

void ActrLib_CO( ActrLib_CO_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        DELib_ElecActr_Cal_t const *cal,
        ActrLib_CO_mp *mp,
        ActrLib_CO_stat *stat,
        uint32 swtConf_C,
        uint32 swtConf2_C,
        const DELib_Eep_t *DELibEEP,
        sint32 Dt)
{
    SrvX_RampParam_t RmpStrFailSafe;
    sint32 rDesValSty=0; /* For internal calculations, stationary setpoint calculation */
    sint16 rDesVal; /* Desired value                                              */
#if (COL_CLNVRFY_FEAT == 1)
    sint16 rDesValClnVrfy; /* Desired value C & V                                        */
#endif
    sint16 uBattMin;
    sint16 uBattMax;
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
	uint8 stTarPosnRea;
	uint8 status;
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
    sint16 rDesValLimMax;
    sint16 rDesValLimMin;
    sint16 rDesValLimMinTemp;
    sint16 rDesValLimMaxTemp;
	
#if ((COL_POSGOVCAL_FEAT == 1) && (COL_ADCSENSCAL_FEAT == 1 || COL_SENTCAL_FEAT == 1 || COL_DELIB_ELECACTR_PWMIN_FEAT >= 1))		
    sint16 uRelPosMax;
    sint16 uRelPosMin;
#endif
	uint32  nrDesValCntOld_u32;
    sint16 rActSprgDiff=0; /* covered valve way                                          */
    bool stActrActvOld;
    bool stActrActv;
    bool stATSLrn;
    bool stTrnOnDly;
    bool stFailSafeRmpTrg;
    uint16 numDiffSumrDesVal;
    bool flgDeactvnShOffCtrlDneTmp;
#if (STSP_SY > 0)
    bool flgDeactvnSpStTmp;
    sint16 rActSettleThres;
	bool stActSettleThres;
#endif
    stATSLrn = FALSE;
	mp->flgMonXPostDrv_mp = FALSE;
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
status = FALSE;
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
    /* Obtain the setpoint based on master slave concept */
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    if(msg->HESrv_stMSid_loc != msg->AIRSYSCALCLOC)
    {
        msg->r = msg->Comr;
    }
#endif

    /* Inversion of Actr_r for setpoint calculation of Actr_rDesVal   */
    rDesVal = SrvX_IpoCurveS16(msg->r,msg->rDesActr_CUR);

    mp->rDesVal_mp = rDesVal;

    /* Multihysterese: */
#if(COL_MULHYSAVL_FEAT == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_MULTIHYSTERESE))
    {

        rDesVal=ActrLib_MulHys(msg->MulHysCal,
                msg,
                stat,
                rDesVal
        );

    }
#endif
#if(SYSDIAG_NRAFTRUNCOORRARRELEM_SC > 0)
SysDiag_AftRunCoorrGetVal(msg->o_p_Ats, &rDesVal);
#endif

    /* ***************************************************************************** */
    /*             Interface for actuator test  (CHECK THIS PART)                    */
    /* ***************************************************************************** */
    /* if test demand active; get value from tester */
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
if ((SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_AVRGUNFILTARYSIZE_BP)) && (SrvB_GetBitU32_B(swtConf_C, ACTR_SWTCONF_POSGOV_BP)))
{	
	if(SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_RESETLRN_BP) && !stat->steepold)
		{
		 SrvB_ClrBitU32(msg->stMon3msg,DELIB_ELECACTR_STMON3_NOISERNGTSTDONE_BP);
		}
	stat->steepold = (SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_RESETLRN_BP));
}
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
    if(ATS_GetStatus(msg->o_p_Ats) == ATS_ST_ACT)
    {
        ATS_SubsVal(&mp->rDesValATS_mp,msg->o_p_Ats);
        rDesVal = SrvX_IpoCurveS16(mp->rDesValATS_mp,msg->rDesActrATS_CUR);
    }
    /* MISRA RULE 12.4 VIOLATION: */
stATSLrn = (ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT);
SrvB_PutBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ATSLRNACTV_BP, stATSLrn);
    if(ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT)
    {
        ATS_SubsVal(&mp->rDesValATS_mp,msg->lrn_o_p_Ats);
        rDesVal = SrvX_IpoCurveS16(mp->rDesValATS_mp,msg->rDesActrLrnATS_CUR);
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
	if ((SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_AVRGUNFILTARYSIZE_BP)) && (SrvB_GetBitU32_B(swtConf_C, ACTR_SWTCONF_POSGOV_BP)))
	{
		if ((!SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTWOTARPOSNREA_BP)) && (!SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTTARPOSNREA_BP)))
		{
	stTarPosnRea =(bool)SrvX_TrnOnDly(((SrvB_GetBitU32_B(msg->stMonmsg, DELIB_ELECACTR_STMON_TARPOSNREA_BP)) || (SrvB_GetBitU32_B(msg->stMonmsg, DELIB_ELECACTR_STMON_CLSD_COPY_BP)) || (SrvB_GetBitU32_B(msg->stMonmsg, DELIB_ELECACTR_STMON_OPN_COPY_BP))),
                    &stat->tmrDebTarPosnRea,
                    SrvB_Mul_S32S32_S32((sint32)msg->NoiseCal->tiTarPosRea_C, TIME_DEB_10MS),
                    Dt);
		SrvB_PutBitU32(msg->stMon3msg,DELIB_ELECACTR_STMON3_NOISERNGTESTTARPOSNREA_BP,stTarPosnRea);	
		 if(SrvB_TestSWTmrS16(&stat->tmrWaitTarPosnRea))
                {
                    SrvB_StartSWTmrS16(&stat->tmrWaitTarPosnRea);
                }
		 mp->tiWaitTarPosnRea_mp = SrvB_DiffSWTmrS16(&stat->tmrWaitTarPosnRea);
		 if (SrvB_DiffSWTmrS16(&stat->tmrWaitTarPosnRea) >= msg->NoiseCal->tiWaitTarPosnRea_C)
		 {
			SrvB_SetBitU32(msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTWOTARPOSNREA_BP);
			SrvB_StopSWTmrS16(&stat->tmrWaitTarPosnRea);
		 }
		 if(SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTTARPOSNREA_BP))
		 {
		   SrvB_StopSWTmrS16(&stat->tmrWaitTarPosnRea);
		 }
		}
		else
		{
		    SrvB_StopSWTmrS16(&stat->tmrWaitTarPosnRea);
			mp->tiWaitTarPosnRea_mp = 0;
			if ((!SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTSTDONE_BP)))
			{
				if(SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTWOTARPOSNREA_BP) && !stat->status)
				{
					if(SrvB_TestSWTmrS16(&stat->tmrNoiseRngTestTarPosnRea))
					{
						SrvB_StartSWTmrS16(&stat->tmrNoiseRngTestTarPosnRea);
					}
					mp->tiNoiseRngTestTarPosnRea_mp = SrvB_DiffSWTmrS16(&stat->tmrNoiseRngTestTarPosnRea);
					stat->status =(SrvB_DiffSWTmrS16(&stat->tmrNoiseRngTestTarPosnRea) >= msg->NoiseCal->tiNoiseRngTestTarPosnRea_C);
				}	
				else
				{
					SrvB_StopSWTmrS16(&stat->tmrNoiseRngTestTarPosnRea);
					mp->tiNoiseRngTestTarPosnRea_mp = 0;
				}
				if ( stat->status || SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTTARPOSNREA_BP) )
				{
						DELib_ElecActr_NoiseRngTestCalcIMPL(
						msg->stMon3msg,
						mp,
						stat,
						msg->NoiseCal,
						msg,
						(uint8) msg->_numArrySize,
						msg->NoiseRngTestCalc,
						msg->NoiseRngTestRead, 
#if (COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0)
                        msg->uRawUnFilAry, /*Stored Array*/
#else
                            NULL,
#endif /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) END*/
#if (COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0)
                        msg->uRawAryNoiseRngTestTmp
#else
                         NULL
#endif /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) END*/
						);
    }
			}
		}
	}
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
}

else
{
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
	if ((SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_AVRGUNFILTARYSIZE_BP)) && (SrvB_GetBitU32_B(swtConf_C, ACTR_SWTCONF_POSGOV_BP)))
	{
		SrvB_ClrBitU32(msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTWOTARPOSNREA_BP);		
		SrvB_ClrBitU32(msg->stMon3msg,DELIB_ELECACTR_STMON3_NOISERNGTESTTARPOSNREA_BP);	
		SrvB_StopSWTmrS16(&stat->tmrWaitTarPosnRea);
		mp->tiWaitTarPosnRea_mp = 0;
		stat->tmrDebTarPosnRea = 0;
		SrvB_StopSWTmrS16(&stat->tmrNoiseTstTot);
		mp->tiNoiseTst_mp = 0;
		mp->tiNoiseTstTot_mp = 0;
		SrvB_StopSWTmrS16(&stat->tmrNoiseTst);
	    SrvB_StopSWTmrS16(&stat->tmrNoiseRngTestTarPosnRea);
		mp->tiNoiseRngTestTarPosnRea_mp = 0;
		stat->status = 0;
	}
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
}
    /*Setpoint from ETC tester interface*/
    /*Setpoint from ETC test function*/
#if(COL_ETCACTRTST_FEAT == 1)
    if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP))
    {
        if(SrvB_GetBit(msg->stTst_loc , ACTR_ACTRTSTACTV_BP))
        {
            rDesVal = msg->rTst_loc;
        }

    }
#endif

#if(COL_ETCACTROFSLRN_FEAT == 1)   /*Setpoint from ETCoffsetlearn function*/
    if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTROFSLRNACTV_BP))
    {
        if (SrvB_GetBit(msg->stTstrOfsLrn_loc,ACTR_ETCOFSLRNACTV_BP))

        {
            rDesVal = msg->rTstrOfsLrn_loc;
        }
    }
#endif

    if((SrvB_GetBit(swtConf_C, ACTR_SWTCONF_COMBINEDACTUATOR)) && (msg->ECBVlv_stPs_loc))
    {
        rDesVal = -rDesVal; /* BEEHR */
    }
    /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
    stTrnOnDly =(bool)(SrvX_TrnOnDly(!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP),(&stat->tmrIni),(cal->tiIni_C),(uint8)(Dt/1000)));
    /* Minimum init duration elapsed */
    if (stTrnOnDly)
    {
        SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP);
    }

    /* Error: do init again OR Init not completed */
    if (!DSM_GetDscPermission(msg->fid_ini))
    {
        SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP);
    }

    /* Give Init DC during this period */
    if (!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP))
    {
        /* If engine goes to cranking, then give standby duty cycle */
        if (msg->CoEng_st_loc==COENG_CRANKING)
        {
            rDesVal = cal->rDesValIniStdBy_C;
        }
        else
        {
            rDesVal = cal->rDesValIni_C;
        }

        /* Convert to Prc resolution */
        /* MISRA RULE 10.1 VIOLATION: */
        rDesVal *= (sint16)PRC_RES_REV;
    }

    /* Calculate the battery voltage Min-Max thresholds */
    if( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP) &&
            ((!SrvB_GetBit(DELibEEP->stActr_u8, ACTR_STACTR_CLSDPOSVAL)) ||
                    (!SrvB_GetBit(DELibEEP->stActr_u8, ACTR_STACTR_OPNPOSVAL ))))
    {
        uBattMin = cal->uBattMinNoLrn_C;
        uBattMax = cal->uBattMaxNoLrn_C;
    }
    else
    {
        uBattMin = cal->uBattMin_C;
        uBattMax = cal->uBattMax_C;
    }

    /* Check if battery voltage is within Min-Max boundary */
    SrvB_PutBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_BATTVOLT_BP, SrvB_IntervalClosed_S32_B(uBattMin, msg->BattU_u_loc, uBattMax));

    /* Check if Engine Temperature is within Min Max boundary */
    SrvB_PutBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ENGTEMP_BP , SrvB_IntervalClosed_S32_B(cal->tEngMin_C, msg->EngDa_tEng_loc, cal->tEngMax_C) );



    /* ***************************************************************************** */
    /*               Cleaning Function/Trigger Offset Learning                       */
    /* ***************************************************************************** */

#if (COL_CLNVRFY_FEAT == 1)
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_CLNVRFY_BP))
    {
		rDesValClnVrfy = ActrLib_ClnVrfy(msg, /* Message structure                  */
                msg->ClnVrfyCal, /* Calibration Parameter Structure    */
                &stat->ClnVrfyStat, /* Static variables Structure         */
                DELibEEP, /* EEP Data                           */
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                MSErrCal,
#endif
                &rActSprgDiff,

                swtConf2_C,

                Dt);
        if (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP))
        {
            rDesVal = rDesValClnVrfy;
        }
    }
#endif                                                 /* End of DELIB_CLNVRFYAVL_SY         */

    /* Update the measurement point */
    mp->rDesActr_mp = rDesVal;

    /* ***************************************************************************** */
    /*             Set point calculation in the stationary operating state           */
    /* ***************************************************************************** */

#if (COL_DESVALOSCI_FEAT == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_DESVALOSCI_BP))
    {
        rDesValSty = (sint32)ActrLib_DesValOsci( msg->DesValOsciCal,
                msg,
                &stat->DesValOscistat,
                &rDesVal,
                DT );
    }
#endif

    /*********************************************************************************/
    /************** Actuator Activation/Deactivation Monitor *************************/
    /*********************************************************************************/


    /*actuator was activ?*/
    stActrActvOld = SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP);

    /*Evaluate activation conditions*/

    /*Activation Bit 0*/
    SrvB_PutBitU8(msg->stActvn, (uint32)ACTR_ACTVN_RPM_BP,
            (uint32)(msg->Epm_nEng_loc > cal->nMinActrActv_C));
    /*Activation Bit 1*/
    SrvB_PutBitU8(msg->stActvn, (uint32)ACTR_ACTVN_T15_BP,
            (uint32)(msg->T15_st_loc));

    if(SrvB_GetBit(*msg->stActvn, ACTR_ACTVN_RPM_BP))
    {
        SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ENGSPDREACHED_BP);
    }

    if (SrvB_TstBitInMask(*msg->stActvn, cal->swtActvn_C))
    {
        SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP);
    }

    /*Evaluate deactivation conditions*/
	#if(CMBTYP_SY == CMBTYP_DS)	
	if(msg->swtFlgShOffCtrlDne_C > 0)
	{
		flgDeactvnShOffCtrlDneTmp = msg->CoEng_flgShOffCtrlDne_loc;
	}
	else
	{
		flgDeactvnShOffCtrlDneTmp = (bool)(((msg->CoEng_st_loc == COENG_STOPPING) || (msg->CoEng_st_loc == COENG_FINISH) ||((msg->CoEng_st_loc == COENG_STANDBY) && (msg->CoEng_stOld_loc == COENG_FINISH)))  && (msg->Epm_stSpd_loc == EPM_SPD_ZERO));
	}
	#else
	flgDeactvnShOffCtrlDneTmp = (bool)(((msg->CoEng_st_loc == COENG_STOPPING) || (msg->CoEng_st_loc == COENG_FINISH) ||((msg->CoEng_st_loc == COENG_STANDBY) && (msg->CoEng_stOld_loc == COENG_FINISH))) && (msg->Epm_stSpd_loc == EPM_SPD_ZERO));
	#endif
    	
	#if (STSP_SY > 0)
    flgDeactvnSpStTmp = (bool)((msg->CoEng_stStopEng_loc > 0) && ( (msg->Epm_stSpd_loc) == EPM_SPD_ZERO)); 
    rActSettleThres = SrvB_Mul16(cal->rActSpStThres_C,SrvB_Div16(FACT_RES_REV,FACT_RES_REV_LESS));
    stActSettleThres = (bool)(msg->rAct < rActSettleThres);
	#endif

    /*Deactivation Bit 0*/
    SrvB_PutBitU8(msg->stDeactvn, ACTR_DEACTVN_SHOFFCTRLDNE_BP,
            ((bool)SrvX_TrnOnDly(flgDeactvnShOffCtrlDneTmp, (&stat->tmrShOffCtrlDne), (cal->tiShOffCtrlDne_C * 10), (Dt/1000))));
    /*Deactivation Bit 1*/
    #if (STSP_SY > 0)
    SrvB_PutBitU8(msg->stDeactvn, ACTR_DEACTVN_SPST_BP,
            ((bool)SrvX_TrnOnDly(flgDeactvnSpStTmp, (&stat->tmrDeactvnSpSt), (cal->tiDeactvnSpSt_C * 10), (Dt/1000)) && stActSettleThres));
    #else
    SrvB_PutBitU8(msg->stDeactvn, ACTR_DEACTVN_SPST_BP,FALSE);
    #endif
	
    if (SrvB_TstBitInMask(*msg->stDeactvn, cal->swtDeactvn_C))
    {
        SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP);
    }
	if((*msg->stDeactvn == (uint8)0) && ((msg->CoEng_st_loc == COENG_STOPPING) || (msg->CoEng_st_loc == COENG_FINISH)))
		{
			mp->flgMonXPostDrv_mp = TRUE;
			#if(ECU_GENR_SY != 6)
			SyC_WaitPostDrv();
			#endif
		}
	

    /* temporary activation due to:            */
    /*   - valve postion is above a threshold  */
    /*   - Cleaning/Verify is active           */
    /*   - ATS is active                       */
    /*   - Initialization of valve is active   */
    if(((ATS_GetStatus(msg->o_p_Ats) == ATS_ST_ACT) || (stATSLrn))||
            (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP))||
            (!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP))
#if(COL_ETCACTRTST_FEAT == 1)
            || (SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                    SrvB_GetBit(msg->stTst_loc , ACTR_ACTRTSTACTV_BP))
#endif
#if(COL_ETCACTROFSLRN_FEAT == 1)
            ||(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_TSTROFSLRNACTV_BP)&& SrvB_GetBit(msg->stTstrOfsLrn_loc,ACTR_ETCOFSLRNACTV_BP))
#endif
    )
    {
        SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_TEMPACT_BP);
    }
    else
    {
        SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_TEMPACT_BP);
    }
    if (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP) || SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_TEMPACT_BP))
    {
        SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP);
    }
    else
    {
        SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP);
    }

    /* 3333333333333333333333333333333333333333333333333333333333333 */
    if(SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_FIDGOVON_BP) || SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP)) /* ?? && (!SrvB_GetBit(CoEng_stShutOffPath, COENG_PATH_CLOSE_THROTTLE)) */
    {
        SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP);
    }

    /*actuator now activ?*/
    stActrActv = SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP);

    /*********************************************************************************/
    /************************** Actuator soft shut off *******************************/
    /*********************************************************************************/
    /*FlipFlop for Actuator soft shut off (Hard Timeout)*/
    if(stActrActv)
    {
        stat->stSoftShOff = FALSE;
    }

    if(((stActrActvOld && !stActrActv) || (!stActrActv && (msg->rAct > cal->rActActrActv_C)))
            && (!stat->stSoftShOff) && (!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_FIDGOVON_BP)))
    {
        SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP);
        stat->stSoftShOff = TRUE;
        SrvB_StartSWTmrS16(&stat->tmrSoftShOff);
    }

    if(((!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP))&&(SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP)))||
            ((SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP)) && (SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP)))||
            (stActrActv) )
    {
        SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP);
        SrvB_StopSWTmrS16(&stat->tmrSoftShOff);
    }
    else if(!SrvB_TestSWTmrS16(&stat->tmrSoftShOff))
    {
        if (SrvB_DiffSWTmrS16(&stat->tmrSoftShOff) >= cal->tiSoftShOff_C)
        {
            SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP);
            SrvB_StopSWTmrS16(&stat->tmrSoftShOff);
        }
    }
    else
    {
        ;
    }
    /* Set the setpoint value to 0% */
    if(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP))
    {
        rDesVal = cal->rDesValSoftShOff_C;
    }

    /************************************************************************************/

    /* update the mps */
    mp->rDesValSty_mp = (sint16)rDesValSty;
    *msg->stActrROM = DELibEEP->stActr_u8;
    mp->rActSprgDiff_mp = rActSprgDiff;

	SrvB_ClrBitU32(msg->stMon3msg,DELIB_ELECACTR_STMON3_FAILSAFERMPACTV_BP);	
	stFailSafeRmpTrg = DSM_GetDscPermission(msg->FailSafeActvFId);
    /* Fail Safe */
    if (!stFailSafeRmpTrg)
    {
        rDesVal = cal->rDesValFailSafe_C;
    }
	else if((cal->slpFailSafePos_C != MAXSINT32) && (cal->slpFailSafeNeg_C != MAXSINT32))
	{
		
		if(!stat->stFailSafeRmpTrgOld)
		{
		    SrvX_RampSetState(&stat->rFailSafeRmpState, SrvB_Mul_S32S32_S32(cal->rDesValFailSafe_C, 100));
            SrvX_RampDirInit(&stat->RmpDirFailSafe);
			
			/*This is to prevent sudden jumps during change in direction of Ramp*/
            if(rDesVal < cal->rDesValFailSafe_C)
            {
            stat->RmpDirFailSafe = RAMP_FALLING;
            }
            else if(rDesVal > cal->rDesValFailSafe_C)
            {
            stat->RmpDirFailSafe = RAMP_RISING;
            }
            else
            {
            ;
            }
		}
		
		if(stat->RmpDirFailSafe != RAMP_END)
		{
		
			#ifndef __ASW_NAMES__
            RmpStrFailSafe.SlopePos = SrvB_Mul_S32S32_S32(cal->slpFailSafePos_C, 100);
            RmpStrFailSafe.SlopeNeg = SrvB_Mul_S32S32_S32(cal->slpFailSafeNeg_C, 100);
            #else
            RmpStrFailSafe.Pos_C = SrvB_Mul_S32S32_S32(cal->slpFailSafePos_C, 100);
            RmpStrFailSafe.Neg_C = SrvB_Mul_S32S32_S32(cal->slpFailSafeNeg_C, 100);
            #endif
			
		    /*This is to prevent sudden jumps during change in direction of Ramp*/
            if(rDesVal < stat->rDesValOld)
            {
            stat->RmpDirFailSafe = RAMP_FALLING;
            }
            else if(rDesVal > stat->rDesValOld)
            {
            stat->RmpDirFailSafe = RAMP_RISING;
            }
            else
            {
            ;
            }
		    
		    rDesVal = SrvB_Div_S32S32_S16(SrvX_Ramp(SrvB_Mul_S32S32_S32(rDesVal, 100), &stat->rFailSafeRmpState, &stat->RmpDirFailSafe, &RmpStrFailSafe,
                            Dt), 100);
							
			SrvB_SetBitU32(msg->stMon3msg, DELIB_ELECACTR_STMON3_FAILSAFERMPACTV_BP);			
		}    
    }	
	else
    {
        ; /* Do nothing */
    }
	stat->stFailSafeRmpTrgOld = stFailSafeRmpTrg;
	
    /* Limiting the desired value based on how much the actautor is allowed to travel */
    if(SrvB_GetBitU32_B(swtConf_C, ACTR_SWTCONF_POSGOV_BP) &&
			(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) ||
            SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP) ||
            SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP)))
    {
        rDesValLimMax = DELib_TransfCurveS16_S16_R32(msg->sensCal->uCtlRngMax_C,msg->rTransfCur);
        rDesValLimMin = DELib_TransfCurveS16_S16_R32(msg->sensCal->uCtlRngMin_C,msg->rTransfCur);
        if(msg->sensCal->uCtlRngMin_C == U_MIN)
        {
            rDesValLimMin = -PRC_200;

        }
        if(msg->sensCal->uCtlRngMax_C == U_MAX)
        {
            rDesValLimMax = PRC_200;
        }

        rDesValLimMinTemp = SrvB_Min_S16(rDesValLimMin,rDesValLimMax);
        rDesValLimMaxTemp = SrvB_Max_S16(rDesValLimMin,rDesValLimMax);

#if ((COL_POSGOVCAL_FEAT == 1) && (COL_ADCSENSCAL_FEAT == 1 || COL_SENTCAL_FEAT == 1 || COL_DELIB_ELECACTR_PWMIN_FEAT >= 1))		
		/* The set point limitation can be disabled based on the mask during:           */
		/*   - Always					  												*/
		/*   - Cleaning/Verify is active  												*/
		/*   - ATS is active          													*/
		/*   - offset learning is done by ETC      										*/
		/*   - ETC based actuator and powestage test is active             				*/
		/*   - Initialization of valve is active   										*/
		if((SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP) && SrvB_GetBitU8_B(msg->PosGovCal->stSpLimnDiMask_C, DELIB_ELECACTR_STSPLIMNDIMASK_CLEANVERIFY_BP)) ||
			#if(COL_ETCACTROFSLRN_FEAT == 1)
				((SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_TSTROFSLRNACTV_BP)&& SrvB_GetBitU8_B(msg->stTstrOfsLrn_loc, ACTR_ETCOFSLRNACTV_BP)) && SrvB_GetBitU8_B(msg->PosGovCal->stSpLimnDiMask_C, DELIB_ELECACTR_STSPLIMNDIMASK_ETCOFSLRNACTV_BP)) ||
			#endif
			#if(COL_ETCACTRTST_FEAT == 1)
				((SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_TSTENABLE_BP) && SrvB_GetBitU16_B(msg->stTst_loc, ACTR_ACTRTSTACTV_BP)) && SrvB_GetBitU8_B(msg->PosGovCal->stSpLimnDiMask_C, DELIB_ELECACTR_STSPLIMNDIMASK_ETCACTRTST_BP)) ||
			#endif
				((!SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP)) && SrvB_GetBitU8_B(msg->PosGovCal->stSpLimnDiMask_C, DELIB_ELECACTR_STSPLIMNDIMASK_INIEND_BP)) ||
				(SrvB_GetBitU32_B(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ATSLRNACTV_BP) && SrvB_GetBitU8_B(msg->PosGovCal->stSpLimnDiMask_C, DELIB_ELECACTR_STSPLIMNDIMASK_ATSLRN_BP)) ||
				SrvB_GetBitU8_B(msg->PosGovCal->stSpLimnDiMask_C, DELIB_ELECACTR_STSPLIMNDIMASK_ALWYSDEACTV_BP))
		
		{
			rDesValLimMaxTemp = PRC_200;
			rDesValLimMinTemp = -PRC_200;
		}
		else
		/* In dynamic set point limitation, the minimum and maximum value is calculated based on the last learned values*/		
		{
		/* The dynamic set point limitation can be disabled on either side by calibrating the corresponding offset value as 0x7FFF*/
		if(msg->PosGovCal->rDesValMaxOff_C != MAXSINT16)
				{
					uRelPosMax = SrvB_GetBitU32_B(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP) ? msg->uRelPosnOpenLrn : msg->uRelPosnClsdLrn;
					rDesValLimMaxTemp = SrvB_Min_S16(SrvB_Sub_S32S32_S16(DELib_TransfCurveS16_S16_R32(uRelPosMax,msg->rTransfCur),msg->PosGovCal->rDesValMaxOff_C), rDesValLimMaxTemp);					
				}
				if(msg->PosGovCal->rDesValMinOff_C != MAXSINT16)
				{				
					uRelPosMin = SrvB_GetBitU32_B(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP) ? msg->uRelPosnClsdLrn : msg->uRelPosnOpenLrn;
					rDesValLimMinTemp = SrvB_Max_S16(SrvB_Add_S32S32_S16(DELib_TransfCurveS16_S16_R32(uRelPosMin,msg->rTransfCur),msg->PosGovCal->rDesValMinOff_C), rDesValLimMinTemp);
				}
		} 
		*msg->rDesValMax = rDesValLimMaxTemp;
		*msg->rDesValMin = rDesValLimMinTemp;


#endif	/*((COL_POSGOVCAL_FEAT == 1) && (COL_ADCSENSCAL_FEAT == 1 || COL_SENTCAL_FEAT == 1 || COL_DELIB_ELECACTR_PWMIN_FEAT >= 1)) */		
        /*Bit to indicate the desied value is more than the limit set */
        SrvB_PutBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_DESVALLIM_BP,((rDesVal > rDesValLimMaxTemp) || (rDesVal < rDesValLimMinTemp)));
        rDesVal = SrvB_RangeLimiter_S16(rDesVal,rDesValLimMinTemp,rDesValLimMaxTemp);
    }

    /*********************************************************************************************/
    /***************************** ASCET BYPASS for ActrElec_rDesVal *****************************/
    /*********************************************************************************************/
    /* if ASCET Bypass is ACTIVE     --> rDesValByp != 0x7fff (Holds the bypass requested value) */
    /* if ASCET Bypass is not ACTIVE --> rDesValByp == 0x7fff                                    */
    /* When ASCET Bypass is active, rDesVal is replaced with bypass requested value (rDesValByp) */

    if(msg->rDesValByp != 0x7fff)
    {
        rDesVal = msg->rDesValByp;
    }
    /* End of ASCET BYPASS for ActrElec_rDesVal                                                  */

 /*********Start rdesval counter**********/
	nrDesValCntOld_u32 = (*msg).DesValCntEEP->nrDesValCnt_u32;

    numDiffSumrDesVal = SrvB_AbsDiff_S32S32_U16((sint32) rDesVal,(sint32) stat->rDesValOld);
    stat->rTmpSumDesVal =  stat->rTmpSumDesVal + numDiffSumrDesVal;   /*get the absolute value of the difference of new and old rDesVal */

    if( (stat->rTmpSumDesVal >= cal->rDesValCntMinThrd_C) && (cal->rDesValCntMinThrd_C != 65535) ){
        (*msg).DesValCntEEP->nrDesValCnt_u32 = SrvB_Add_U32U32_U32( (*msg).DesValCntEEP->nrDesValCnt_u32, 1) ;
        stat->rTmpSumDesVal = 0;
     }

    if( (cal->swtRstrDesValCnt_C == 1) || (SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_RESETLRN_BP) == 1) ){ /*msg stMonVdSens  DELIB_ELECACTR_STMONVDSENS_RESETLRN_BP variable from ats */
        (*msg).DesValCntEEP->nrDesValCnt_u32 = 0;
       }


       *msg->nrDesValCntMsg = (*msg).DesValCntEEP->nrDesValCnt_u32;
	if(nrDesValCntOld_u32 != (*msg).DesValCntEEP->nrDesValCnt_u32)
	{
	   stat->stEepWr = TRUE;
	}

    /**********End rdesval counter**********/

    stat->rDesValOld  = rDesVal;
    /* update the message */
    *msg->rDesVal = rDesVal;
	 SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_FRSTRUN_BP);
    PARAM_UNUSED(swtConf2_C);
}

#if(COL_MULHYSAVL_FEAT == 1)
/* Multihysterese: */

LOCAL_INLINE sint16 ActrLib_MulHys(DELib_ElecActr_MulHysCal_t const *cal,
        ActrLib_CO_msg *msg,
        ActrLib_CO_stat *stat,
        sint16 rDesVal
)
{

    /* Multihysterese: */
    sint16 rDesVal_loc;
    uint8 idxMax;
    uint8 idx;
    uint8 idx2;
    uint8 i;
    SrvB_ClrBit(*msg->stMon3msg , DELIB_ELECACTR_STMON3_MULHYSACTV_BP);
    idxMax =(uint8)(msg->rDesActrHyst_CUR)[0];
    idx = 1;
    idx2 = 1;
    /* MISRA RULE 1.1 VIOLATION: functional expectation */
    sint16 rDesActrHyst2CUR[(2*idxMax)+1];

    rDesVal_loc = rDesVal;

    /* Set Curve 2 */
    rDesActrHyst2CUR[0] = idxMax;

    for(i=idxMax+1;i<=(uint8)(2*idxMax);i++)
    {
        rDesActrHyst2CUR[i] = (msg->rDesActrHyst_CUR)[i];
    }
    for(i=1;i<=idxMax;i++)
    {
        rDesActrHyst2CUR[i] = (msg->rDesActrHyst2CUR_CA)[i-1];
    }

    /* get index of curve 1 and 2 */
    while ((rDesVal >= (msg->rDesActrHyst_CUR)[idx]) && (idx <= idxMax))
    {
        idx++;
    }
    while ((rDesVal >= rDesActrHyst2CUR[idx2]) && (idx2 <= idxMax))
    {
        idx2++;
    }

    idx = SrvB_Max_U8((idx-1),1);
    idx2 = SrvB_Max_U8((idx2-1),1);

    if((idx > stat->idxOld) || (idx2 > stat->idx2Old))
    {   SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_HYSTCURVE1_BP);SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_HYSTCURVE2_BP);}
    if((idx < stat->idxOld) || (idx2 < stat->idx2Old))
    {   SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_HYSTCURVE2_BP);SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_HYSTCURVE1_BP);}

    if(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_HYSTCURVE1_BP))
    {
        rDesVal = (msg->rDesActrHyst_CUR)[idxMax+idx];
    }
    if(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_HYSTCURVE2_BP))
    {
        rDesVal = rDesActrHyst2CUR[idxMax+idx2];
    }

    stat->idxOld = idx;
    stat->idx2Old = idx2;

    /* Limitation of Hysteresis for required range of rDesVal */
    if ((!SrvB_IntervalClosed_S32_B(cal->rDesValMin_C,rDesVal_loc,cal->rDesValMax_C)))
    {
        rDesVal = rDesVal_loc;
    }
    else
    {
        SrvB_SetBit(*msg->stMon3msg , DELIB_ELECACTR_STMON3_MULHYSACTV_BP);
    }
    return(rDesVal);
}
#endif

/* ***************************************************************************** */
/*             CLEAN AND VERIFY FUNCTION (INCLUDES SPRING BREAK DETECTION)       */
/* ***************************************************************************** */
#if (COL_CLNVRFY_FEAT == 1)

LOCAL_INLINE sint16 ActrLib_ClnVrfy( ActrLib_CO_msg *msg,
        DELib_ElecActr_ClnVrfyCal_t const *cal,
        DELib_ElecActr_ClnVrfyStat *stat,
        DELib_Eep_t const *DELibEEP,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        sint16 *rActSprgDiff,

        uint32 swtConf2_C,

        sint32 Dt)
{
    /* Local variables */
    sint16 rDesVal; /* Desired value                                              */
    sint16 rDesValOpn;
    sint16 rDesValClsd;
    uint16 stClnVerifyMsk; /* Mask to select count 1 or count 2 of C&V function          */
    sint16 tiDesValOpn;
    sint16 tiDesValClsd;
    sint16 tiDesValThres;
    uint8  stLrnSucReq;
    bool bSprgBrkDef = FALSE; /* error status of spring break detection                     */
    bool stClnVerifyOld;
    bool stLI;
    bool stclnvrfy;
    bool stenv;
	bool flgExtDemTmp;
    bool rstExtDem;
    bool setExtDem;
	bool flgClnVerifyNotFinshd;
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE)&& (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
    uint8 bpMSErr_u8; /* Local variable for fault coupling                    */
#endif

    /* Initialization of local variables */
    rDesVal = 0;
    stenv = FALSE;
	stLrnSucReq = 0;
    /* check if overrun function should be scheduled now */
    if ((SrvB_GetBit(cal->swtFeatClnVerify_C, ACTR_STCLNVERIFY_OVRRUN_BP)) &&
            (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_BATTVOLT_BP)) &&
            (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ENGTEMP_BP )))
    {
        DSCHED_setReady(msg->coord);
    }

    /* ***************************************************************************** */
    /*              C&V trigger locking                                              */
    /* ***************************************************************************** */

    /* Lock timer is running: Cannot trigger C&V function during this time */
    if (!SrvB_TestSWTmrS32(&stat->tmrClnVerifyLck))
    {
		/*if Lock timer tiClnVerifyLoIdlLck_C = 255 then it will run infinitely */
        if(((stat->LrnSuc == FALSE)&&(SrvB_DiffSWTmrS32(&stat->tmrClnVerifyLck) >= cal->tiClnVerifyLoIdlLck_C*500))
                || (SrvB_GetBit(*msg->stClnVerifyReq, ACTR_STCLNVERIFY_SHOFFDNE_BP)))
        {
            /* Lock time has elapsed */
            /* Stop lock timer */
            SrvB_StopSWTmrS32(&stat->tmrClnVerifyLck);
        }
    }

    /* Long idle detection: Engine running and Low engine speed for a longer duration */
    stLI =(bool)((msg->Epm_nEng_loc < cal->nLoIdl_C) && (msg->CoEng_st_loc == COENG_RUNNING) && (msg->InjCtl_qSetUnBal_loc < cal->qLoIdl_C));
	if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_CLTHLNGIDL_BP))
	{
		stLI = stLI&&(msg->stClth ==0); /*clutch not pressed*/
	}
    /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
    stLI =(bool)SrvX_TrnOnDly(stLI,(&stat->tmrDebLoIdl),(cal->tiLoIdl_C*1000),(DT/1000));
    SrvB_PutBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_LNGIDL_BP, stLI);

    /* To detect transition in C&V active status */
    stClnVerifyOld = SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP);
    SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP);

    /* Check for C&V activation request conditions and update the bits of stClnVerifyReq */
    /* stClnVerifyReq - Bit 0 */

    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_SHOFFDNE_BP,
            (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ENGSPDREACHED_BP) && (SrvB_GetBit(*msg->stDeactvn, ACTR_DEACTVN_SHOFFCTRLDNE_BP))));

    /* stClnVerifyReq - Bit 1 */
    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_COENGRDY_BP,
            (msg->CoEng_st_loc == (uint8)COENG_READY));

    /* stClnVerifyReq - Bit 2 */
    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_CRANKING_BP,
            (msg->CoEng_st_loc == (uint8)COENG_CRANKING) && (!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP)|| SrvB_GetBit(cal->swtPermActDeactvn_C, ACTR_CVPERMACTDEACTVN_CRK_BP)));

    /* stClnVerifyReq - Bit 3 */
    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_CLSDPOSVAL_BP,
            ((!SrvB_GetBit(DELibEEP->stActr_u8, ACTR_STACTR_CLSDPOSVAL)) && (!SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_READRAM_NOT_SUCCEEDED_BP)) && (!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP)||SrvB_GetBit(cal->swtPermActDeactvn_C, ACTR_CVPERMACTDEACTVN_CLSD_BP))));

    /* stClnVerifyReq - Bit 4 */
    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_OPNPOSVAL_BP,
            ((!SrvB_GetBit(DELibEEP->stActr_u8, ACTR_STACTR_OPNPOSVAL)) && (!SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_READRAM_NOT_SUCCEEDED_BP)) && (!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP) || SrvB_GetBit(cal->swtPermActDeactvn_C, ACTR_CVPERMACTDEACTVN_OPN_BP))));

    /* stClnVerifyReq - Bit 5 */
    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_OVRRUN_BP,
            (DSM_GetDscPermission(msg->coord) != FALSE));

    /* stClnVerifyReq - Bit 8 */
    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_LNGIDL_BP,
            ((SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_LNGIDL_BP)) && (uint32)(msg->EnvP_p_loc >= cal->pMinLoIdl_C)));

	     /* stClnVerifyReq - Bit 9 */

	SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_DIAGTST_BP,
					*msg->flgDiagStrtClnVrfy);

  #if (COL_STEXTDEM_FEAT == 1)
    /* stClnVerifyReq - Bit 15 */
    SrvB_PutBitU16(msg->stClnVerifyReq, ACTR_STCLNVERIFY_STEXTDEM_BP,
            SrvB_GetBit(msg->stExtDemmsg, ACTR_STEXTDEM_CLNVRFY_BP));
  #endif
	 
	     /* Each bit of ActrElec_ClnVrfyRlsCndTst is FALSE if each release condition of clean and verify for tester is TRUE */
	
	
	
	/* ActrElec_ClnVrfyRlsCndTst - Bit 0 */
	    #if (STSP_SY > 0)
		
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_STSTOP_BP,
						(msg->CoEng_stStopEng_loc && !(SrvB_GetBit(cal->swtFeatClnVerify_C, ACTR_STCLNVERIFY_STARTSTOP_BP))));
		#else
		
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_STSTOP_BP,0);
		
		#endif
	/* ActrElec_ClnVrfyRlsCndTst - Bit 1 */
	
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_BATTVOLT_BP,!(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_BATTVOLT_BP)));
		
	/* ActrElec_ClnVrfyRlsCndTst - Bit 2 */
	
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_ENGTEMPTHR_BP,!(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ENGTEMP_BP)));
		
	
	/* ActrElec_ClnVrfyRlsCndTst - Bit 3 */
	
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_ENGTEMP_BP,!(SrvB_GetBit(msg->stMonmsg, DELIB_ELECACTR_STMON_ENGTEMP_BP)));
	
	/* ActrElec_ClnVrfyRlsCndTst - Bit 4 */
	
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_EXHTEMP_BP,!(SrvB_GetBit(msg->stMonmsg, DELIB_ELECACTR_STMON_EXHTEMP_BP)));
		
	/* ActrElec_ClnVrfyRlsCndTst - Bit 5 */
	
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_AIRTEMP_BP,!(SrvB_GetBit(msg->stMonmsg, DELIB_ELECACTR_STMON_AIRTEMP_BP)));
		
	/* ActrElec_ClnVrfyRlsCndTst - Bit 6 */
	
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_INIEND_BP,!(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP)));
		
	/* ActrElec_ClnVrfyRlsCndTst - Bit 7 */
	#if(DELIB_RQONE00458807_SC == 1)
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_EPMENG_BP, !(SrvB_IntervalClosed_S32_B( msg->nEngClnVrfyMin_C, msg->Epm_nEng_loc, msg->nEngClnVrfyMax_C)));
	#else
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_EPMENG_BP,(uint32)!(msg->Epm_nEng_loc == 0));
	#endif
	/* ActrElec_ClnVrfyRlsCndTst - Bit 8 */
	
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_BATTTHR_BP,(uint32)!(msg->BattU_u_loc > cal->ubatTstRlsClnVerify_C));
		
   	/* ActrElec_ClnVrfyRlsCndTst - Bit 9 */
#if(CMBTYP_SY == CMBTYP_DS)
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_COEOM_BP,!(CoEOM_CmpSt(msg->CoEOM_stOpModeAct_loc,cal->stClnVrfyOpModeMsk_C)));		
#else
		SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_COEOM_BP, FALSE);
#endif

#if(DELIB_RQONE00458807_SC == 1)	

	/*ActrElec_ClnVrfyRlsCndTst - Bit 10 */
	
	  SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_OFSLRNAVL_BP, (((msg->stClnVrfyOfsLrnEval_C == TRUE) &&(msg->numClnVerifyMin_C == 0)) ? (!SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_OFSLRNAVL_BP)) : FALSE));
	
	/*ActrElec_ClnVrfyRlsCndTst - Bit 11 */
	
	  SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_NOISERNGTSTDONE_BP, (!((msg->stClnVrfyOfsLrnEval_C == TRUE) &&(msg->numClnVerifyMin_C == 0)) ? (!SrvB_GetBit(DELibEEP->stActr_u8, ACTR_STACTR_NOISERNGTSTDONE_BP)) : FALSE));
	
	/* ActrElec_ClnVrfyRlsCndTst - Bit 12 */	
	
	  SrvB_PutBitU16( msg->ClnVrfyRlsCndTst, ACTR_CVRLSCNDTST_FIDCLNVRFY_BP, !(DSM_GetDscPermission(msg->fid_clnvrfy)));	
#endif

    /* Check for the mask to select count 1 or count 2 of C&V function */
    stClnVerifyMsk = SrvB_TstBitInMask((uint16)(*msg->stClnVerifyReq & cal->swtFeatClnVerify_C), cal->stClnVerifyCntMsk_C);


		
	flgClnVerifyNotFinshd = (bool)((!stClnVerifyMsk && (*msg->numClnVerify < cal->numMaxClean_C )) || ( stClnVerifyMsk && (*msg->numClnVerify < cal->numMaxClean2_C)));
	flgExtDemTmp = SrvB_GetBit(*msg->stClnVerifyReq, ACTR_STCLNVERIFY_STEXTDEM_BP) && SrvB_GetBit(cal->swtFeatClnVerify_C , ACTR_STCLNVERIFY_STEXTDEM_BP);


	rstExtDem = !flgExtDemTmp || !flgClnVerifyNotFinshd;
	setExtDem = !(stat->stExtDemOld) && flgExtDemTmp;
	stat->flgExtDem = SrvB_RSFF_B(rstExtDem,setExtDem,&stat->flgExtDem);
	
    if((stat->stExtDemOld != flgExtDemTmp )|| ((*msg->flgDiagStrtClnVrfy == TRUE) && (stat->flgDiagStrtClnVrfyOld == FALSE)))
		{
			stat->tmrClnVrfySpct = 0;
			*msg->numClnVerify = 0;
        if((*msg->flgDiagStrtClnVrfy == TRUE) && (stat->flgDiagStrtClnVrfyOld == FALSE))
        {
            SrvB_StopSWTmrS16(&stat->tmrCleanVerify);
		}
    }
	

	
	
#if (STSP_SY > 0)
    /* Disable C&V Function when engine ist stopped due to Start/Stop */
    if(!msg->CoEng_stStopEng_loc || (SrvB_GetBit(cal->swtFeatClnVerify_C, ACTR_STCLNVERIFY_STARTSTOP_BP)) || stat->flgExtDem)
    {
#endif


        /* MISRA RULE 12.4 VIOLATION: */

/* if any new environmental conditions are added here , it has to be added in msg->ClnVrfyRlsCndTst as well . */
        if(  (((SrvB_TstBitInMask(*msg->stClnVerifyReq, cal->swtFeatClnVerify_C))
            #if(CMBTYP_SY == CMBTYP_DS)
            && (CoEOM_CmpSt(msg->CoEOM_stOpModeAct_loc,cal->stClnVrfyOpModeMsk_C))
            #endif
            && (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_BATTVOLT_BP))
            && (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_ENGTEMP_BP ))
            && (SrvB_TestSWTmrS32(&stat->tmrClnVerifyLck))
            && flgClnVerifyNotFinshd
            && (SrvB_GetBit(msg->stMonmsg, DELIB_ELECACTR_STMON_ENGTEMP_BP))
            && (((SrvB_GetBit(*msg->stClnVerifyReq, ACTR_STCLNVERIFY_DIAGTST_BP)) & (SrvB_GetBit(cal->swtFeatClnVerify_C, ACTR_STCLNVERIFY_DIAGTST_BP))) ? ((msg->Epm_nEng_loc == 0) && (msg->BattU_u_loc > cal->ubatTstRlsClnVerify_C)) : 1)
            && (SrvB_GetBit(msg->stMonmsg, DELIB_ELECACTR_STMON_EXHTEMP_BP))
            && (SrvB_GetBit(msg->stMonmsg, DELIB_ELECACTR_STMON_AIRTEMP_BP))
            && (SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP)))
#if(COL_ETCACTRTST_FEAT == 1 )
            || (SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                SrvB_GetBit(msg->stTst_loc , ACTR_ACTRTSTACTV_BP))
#endif				
			|| (stat->flgExtDem)) && DSM_GetDscPermission(msg->fid_clnvrfy)
#if(DELIB_RQONE00458807_SC == 1)
			&& (((msg->stClnVrfyOfsLrnEval_C == TRUE) &&(msg->numClnVerifyMin_C == 0)) ? (SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_OFSLRNAVL_BP)) : TRUE)
#endif	
        )
/* if any new environmental conditions are added here , it has to be added in msg->ClnVrfyRlsCndTst as well . */
        {
            stenv = TRUE;
            SrvB_PutBitU32(msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYSPCT_BP,((msg->CoEng_st_loc == (uint8)COENG_RUNNING)&&(stat->LrnSuc==FALSE)));
            stclnvrfy=(bool)(SrvX_TrnOnDly(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYSPCT_BP),(&stat->tmrClnVrfySpct),(cal->tiClnVrfySpct_C*1000),(uint8)(Dt/1000)));

            if((SrvB_GetBit(*msg->stMon3msg,DELIB_ELECACTR_STMON3_CLEANVERIFYSPCT_BP) && stclnvrfy)||(!SrvB_GetBit(*msg->stMon3msg,DELIB_ELECACTR_STMON3_CLEANVERIFYSPCT_BP)))
            {
#if(COL_ETCACTRTST_FEAT == 1 )
            if (!(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                            SrvB_GetBit(msg->stTst_loc , ACTR_ACTRTSTACTV_BP)))
#endif
            {
                SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP);

                /*Bits are cleared for when clean verify becomes active*/
                SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLNVRFYSUCCESS_BP);
                SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLNVRFYINTRPT_BP);

                /* MISRA RULE 12.4 VIOLATION: functional expectation    */
                if(((!stClnVerifyMsk)&&(*msg->numClnVerify < SrvB_Sub_S32S32_U16(cal->numMaxClean_C, cal->numMaxEndStop_C)))||
                        (stClnVerifyMsk && (*msg->numClnVerify < cal->numMaxClean2_C )))
                {
                    rDesValOpn = SrvB_Mul_S32S32_S16(cal->rDesValOpn_C,SrvB_Div_S32S32_S16(FACT_RES_REV,FACT_RES_REV_LESS));
                    rDesValClsd = SrvB_Mul_S32S32_S16(cal->rDesValClsd_C,SrvB_Div_S32S32_S16(FACT_RES_REV,FACT_RES_REV_LESS));
                    tiDesValOpn = cal->tiDesValOpn_C;
                    tiDesValClsd = cal->tiDesValClsd_C;
                }
                else
                {
                    rDesValOpn = SrvB_Mul_S32S32_S16(cal->rDesValOpn2_C,SrvB_Div_S32S32_S16(FACT_RES_REV,FACT_RES_REV_LESS));
                    rDesValClsd = SrvB_Mul_S32S32_S16(cal->rDesValClsd2_C,SrvB_Div_S32S32_S16(FACT_RES_REV,FACT_RES_REV_LESS));
                    tiDesValOpn = cal->tiDesVal2_C;
                    tiDesValClsd = cal->tiDesVal2_C;
                }

                tiDesValThres = (((*msg->numClnVerify) % 2) == 0) ? tiDesValClsd : tiDesValOpn;
				
				if(SrvB_TestSWTmrS16(&stat->tmrCleanVerify))
                {
                    SrvB_StartSWTmrS16(&stat->tmrCleanVerify);
                }
				else
				{
                    if(SrvB_DiffSWTmrS16(&stat->tmrCleanVerify) >= tiDesValThres)
                    {
                        SrvB_StopSWTmrS16(&stat->tmrCleanVerify);
                        (*msg->numClnVerify)++;
						SrvB_StartSWTmrS16(&stat->tmrCleanVerify);
                    }
				}

                if((*msg->numClnVerify) % 2)
                {
                    rDesVal = rDesValOpn;
                }
                else
                {
                     rDesVal = rDesValClsd;
                }
            }

            /* *********************************************************************************************** */
            /*                              Springbreak detection                                              */
            /*                                                                                                 */
            /* *********************************************************************************************** */
            /* Rlease conditions for spring break detection   */
            if ((((*msg->numClnVerify == (cal->numSprgActv_C)) && /* correct w&verfiy phase    */
                                    (SrvB_GetBit(cal->swtFeatClnVerify_C, ACTR_STCLNVERIFY_SPRGBRK_BP))) /* sprgbrk released          */
#if(COL_ETCACTRTST_FEAT == 1)
                            ||((SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP)) &&
                                    (SrvB_GetBit(msg->stTst_loc , ACTR_SPRGBRKST_BP)))
#endif
                    ) &&
                    (!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKTST_BP)) && /* sprgbrk test not yet done */
                    (!SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKPLS_BP))) /* sprgbrk test not active   */
                {
                    /*activate spring break detection*/
                    SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKPLS_BP);
                    /*store start position fpr check*/
                    stat->rActSprgStrt = msg->rAct;
                }

                /*condition to end the test and validate the result*/
                /*   Spring Break Detection is still active  AND
                 (time of test has elapsed  OR
                 conditions for testrelease not longer fullfilled = rAct<40%)  */
                if(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKPLS_BP))
                {
                    /* MISRA RULE 12.4 VIOLATION: */
                    if ((((SrvB_DiffSWTmrS16(&stat->tmrCleanVerify)) > (cal->tiSprgBrk_C))&&(!SrvB_TestSWTmrS16(&stat->tmrCleanVerify)))
    #if(COL_ETCACTRTST_FEAT == 1)
                            ||((SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP)) && (!SrvB_GetBit(msg->stTst_loc , ACTR_SPRGBRKST_BP))&& (stat->stSprgBrk) )
    #endif
                            ||(msg->rAct < PRC_40))
                    {
                        /*calculate moved distance of valve done by spring force*/
                        *rActSprgDiff = SrvB_Sub_S32S32_S16(stat->rActSprgStrt,msg->rAct);

                        /*if valve distance too low, report error*/
                        if ( *rActSprgDiff <= (cal->rActSprgDiffPls_C))
                        {
                            bSprgBrkDef = TRUE;
                        }
                        /* perform the spring break error check and event error debouncing */
                        PARAM_UNUSED(DSM_DebRepCheck(msg->SprgBrk
                                        ,(bSprgBrkDef ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                                        ,0
                                    ,(uint32)Dt));

                        /*activate spring break detection*/
                        SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKPLS_BP);
                        SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKTST_BP);
                    }
                }

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
            bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_SPRGBRK_BP);
            if(bpMSErr_u8 != MSERR_NO_BITPOS)
            {
                SrvB_PutBit(*msg->stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msg->SprgBrk)));
            }
            }
#endif

#if(COL_ETCACTRTST_FEAT == 1)
            stat->stSprgBrk = (SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) && SrvB_GetBit(msg->stTst_loc , ACTR_SPRGBRKST_BP));
#endif
            /* *********************************************************************************************** */
            /* *********************************************************************************************** */
        }
		}
		
		if((bool)((!stClnVerifyMsk && (*msg->numClnVerify >= cal->numMaxClean_C )) || ( stClnVerifyMsk && (*msg->numClnVerify >= cal->numMaxClean2_C))))
		{
			SrvB_ClrBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP);
			stenv = FALSE;
		}
		
        if(!stenv)
        {
            if ((SrvB_GetBit(cal->swtFeatClnVerify_C, ACTR_STCLNVERIFY_OVRRUN_BP)) && (DSM_GetDscPermission(msg->coord) != FALSE))
            {
                /* Overrun function need not be scheduled now */
                DSCHED_resetReady(msg->coord);
            }
            SrvB_StopSWTmrS16(&stat->tmrCleanVerify);
			SrvB_ClrBit(*msg->stMon3msg,DELIB_ELECACTR_STMON3_CLEANVERIFYSPCT_BP);	
		
    if (stClnVerifyOld && !SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP))
    {
			if((!stClnVerifyMsk && (*msg->numClnVerify >= cal->numMaxClean_C )) || ( stClnVerifyMsk && (*msg->numClnVerify >= cal->numMaxClean2_C)))   
                {
                    /*When Clean verify is over with all its attempts are executed then cleanverify is termed as success for this attempt*/
                    SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLNVRFYSUCCESS_BP);
                }
                else
                {
                    /*If the Clean verfy is interrupted then the number of clean verify attempts would not be compled hence termed as interrupted*/
                    SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLNVRFYINTRPT_BP);
                }
            }
            stat->tmrClnVrfySpct = 0;
            if((msg->CoEng_st_loc == COENG_RUNNING)&&(!flgExtDemTmp))
            {   
				*msg->numClnVerify =0;
            }
        }

		if(stat->flgExtDemOld && !(stat->flgExtDem))
		{
			SrvB_SetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLNVRFYSUCCESS_BP);
		}
#if (STSP_SY > 0)
    }
#endif

    /*Remember old value for falling edge */
    stat->flgExtDemOld     = stat->flgExtDem;
	stat->stExtDemOld = flgExtDemTmp;
    stat->flgDiagStrtClnVrfyOld = *msg->flgDiagStrtClnVrfy;

   if(((!stClnVerifyMsk && (*msg->numClnVerify >= cal->numMaxClean_C )) || ( stClnVerifyMsk && (*msg->numClnVerify >= cal->numMaxClean2_C)))  && *msg->flgDiagStrtClnVrfy)
   {
   *msg->flgDiagStrtClnVrfy =  FALSE;
   }



    /* Lock timer is started after every succesful or aborted C&V */
    if (stClnVerifyOld && !SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP))
    {
        SrvB_StartSWTmrS32(&stat->tmrClnVerifyLck);
		SrvB_ClrBit(*msg->stMon3msg,DELIB_ELECACTR_STMON3_CLEANVERIFYSPCT_BP);
		stat->tmrClnVrfySpct = 0;
		SrvB_PutBitU8(&stLrnSucReq, ACTR_LRNOPNSUC_BP, SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_LRNOPNCLNVRFY_BP));
		SrvB_PutBitU8(&stLrnSucReq, ACTR_LRNCLSDSUC_BP, SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_LRNCLSDCLNVRFY_BP));
		if(((stLrnSucReq & cal->swtLrnSuc_C)==cal->swtLrnSuc_C) && (stat->LrnSuc==FALSE))
		{
			stat->LrnSuc = TRUE;
		}
    }
    PARAM_UNUSED(swtConf2_C);
    return rDesVal;

}
#endif                                                      /* End of DELIB_CLNVRFYAVL_SY */

#if (COL_DESVALOSCI_FEAT == 1)

LOCAL_INLINE sint32 ActrLib_DesValOsci(DELib_ElecActr_DesValOsciCal_t const *cal,
        const ActrLib_CO_msg *msg,
        DELib_ElecActr_DesValOsciStat_t *stat ,
        sint16 *rDesVal ,
        sint32 Dt)
{
    sint32 rDesValSty; /* For internal calculations, stationary setpoint calculation */
    sint16 rDesValStySlp; /* To store the positive or negative rate                     */
    bool stStyDesValActv; /* Status of whether stat: setpoint value calc: is active     */
    bool stTrnOnDly;
    /* check whether the desired value is within the closed interval for the set point calculation
     in the stationary operating mode */
    stStyDesValActv = SrvB_IntervalClosed_S32_B(cal->rDesValStyLoThres_C,
            *rDesVal,
            cal->rDesValStyHiThres_C);

    stTrnOnDly =(bool)SrvX_TrnOnDly(stStyDesValActv,
            &stat->tiDesValStyDly,
            SrvB_Mul_S32S32_S32((sint32)cal->tiDesValStyDly_C,TIME_DEB_10MS),
            Dt);
    if(msg->PthSet_stOvrRun_loc)
    {
        DSCHED_setReady(msg->fid_coord1);
    }
    else
    {
        DSCHED_resetReady(msg->fid_coord1);
    }

    stStyDesValActv = (((stTrnOnDly && (!(msg->PthSet_stOvrRun_loc))) || (DSM_GetDscPermission(msg->fid_coord1) && (msg->PthSet_stOvrRun_loc)))&&(SrvB_GetBit(*msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP)));

    SrvB_PutBit(*msg->stMon3msg ,DELIB_ELECACTR_STMON3_DESVALOSCI_ACTV_BP, stStyDesValActv);
    if((SrvB_TestSWTmrS16(&stat->tmrDesValOsciPause))&& stStyDesValActv)
    {

        /*Rising edge of the activation of stationary setpoint value calculation*/
        /*If it was not active earlier and it is active now*/
        if(!stat->stStyDesValActvOld)
        {
            /*Initialise the direction to 1*/
            stat->stDesValStyDir = POS_DIR;
            /*Initialise the stationary setpoint value to the average value*/
            /*This corresponds to the value to be used in the current cycle, after initialisation*/
            /*The later stored value would have the SLPTIME_NORM factor, which is normalised later.
             For the uniform realisation, the factor is multiplied during initialisation*/
            stat->rDesValStyOld = cal->rDesValStyAvrg_C * SLPTIME_NORM;
            stat->rDesValStyOld1 = cal->rDesValStyAvrg_C;
        }

        /*The direction of oscillation can only be +1 or -1, if it enters this if condition*/
        /*If the direction is 1, the setpoint should be increased at the "positive" rate given by
         Actr_rDesValStySlp_C, but if the direction is -1, the setpoint is to be increased at
         negative rate*/
        if(stat->stDesValStyDir == POS_DIR)
        {
            /*Positive rate*/
            rDesValStySlp = cal->rDesValStySlp_C;
        }
        else
        {
            /*Negative rate*/
            rDesValStySlp = -cal->rDesValStySlp_C;
        }

        /*Multiplication with Time*/
        rDesValSty = SrvB_Mul_S32S32_S32(rDesValStySlp,Dt);

        /*Cancellation of millisecond. This is necessary to avoid overflows.*/
        rDesValSty = SrvB_Div_S32S32_S32(rDesValSty,TIME_DT_1MS);

        /*New value is the sum of the earlier calculated value and the current calculated value*/
        rDesValSty = SrvB_Add_S32S32_S32(rDesValSty,stat->rDesValStyOld);

        /*Store for the next cycle*/
        stat->rDesValStyOld = rDesValSty;

        /*Resolution cancellation of time and slope*/
        rDesValSty = SrvB_Div_S32S32_S32(rDesValSty,SLPTIME_NORM);

        /*Calculating the direction*/
        if(rDesValSty >= SrvB_Add_S32S32_S16(cal->rDesValStyAvrg_C,cal->rDesValStyOscMax_C ))
        {
            stat->stDesValStyDir = NEG_DIR;
        }
        else if(SrvB_Sub_S32S32_S16(cal->rDesValStyAvrg_C,cal->rDesValStyOscMax_C) >= rDesValSty)
        {
            stat->stDesValStyDir = POS_DIR;
        }
        else
        {
            ; /* Do nothing */
        }

        /*If calculation of stationary set point value is active then desired value is stationary
         set point value*/
        *rDesVal = (sint16)rDesValSty;
    }
    else
    {
        rDesValSty = PRC_ZERO;
    }

    if(stStyDesValActv)
    {
        if((rDesValSty >= cal->rDesValStyAvrg_C) && (stat->rDesValStyOld1 < cal->rDesValStyAvrg_C))
        {
            stat->cntDesValOsci++;
        }
        /* MISRA RULE 12.4 VIOLATION: */
        if((stat->cntDesValOsci >= cal->cntDesValOsciMax_C) && (SrvB_TestSWTmrS16(&stat->tmrDesValOsciPause)))
        {
            SrvB_StartSWTmrS16(&stat->tmrDesValOsciPause);
        }
        if(!SrvB_TestSWTmrS16(&stat->tmrDesValOsciPause))
        {
            rDesValSty = cal->rDesValStyAvrg_C;
            *rDesVal = (sint16)rDesValSty;
        }
        stat->rDesValStyOld1 =(sint16)rDesValSty;
    }
    /* MISRA RULE 12.4 VIOLATION: */
    if( !stStyDesValActv ||
            (!SrvB_TestSWTmrS16(&stat->tmrDesValOsciPause)))
    {
        stat->cntDesValOsci = 0;
    }
    /* MISRA RULE 12.4 VIOLATION: */
    if (((SrvB_DiffSWTmrS16(&stat->tmrDesValOsciPause) >= cal->tiDesValOsciPause_C) &&
                    (!SrvB_TestSWTmrS16(&stat->tmrDesValOsciPause))) ||
            (!stStyDesValActv))
    {
        SrvB_StopSWTmrS16(&stat->tmrDesValOsciPause);
    }

    /*Storing the status whether stationary value was calculated this cycle*/
    stat->stStyDesValActvOld = stStyDesValActv;

    return (sint16)rDesValSty;

}
#endif /* DELIB_DESVALOSCI_SY == 1 */

#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
void DELib_ElecActr_NoiseRngTestCalcIMPL(uint32 *stActr, ActrLib_CO_mp *mp, ActrLib_CO_stat *stat, DELib_ElecActr_NoiseCal_t const *cal, ActrLib_CO_msg *msg, uint8 numArrSize, DELIB_GLBDEF_FIR_T_IMPL * self, 
DELIB_GLBDEF_FIRREAD_T_IMPL *NRead, sint16 *uRawAry, sint16 *uRawAryTmp)
{
uint8 _numArrSizeReal;
uint8 _flgBuf;
uint8 _idxTmp;
sint32 _tot;
sint32 _uRawUnfltNoiseMax;
sint16 tiNoiseTst;
sint16 tiNoiseTstTot;
_numArrSizeReal = ((NRead->flgFirstRun) ? NRead->idxArr : numArrSize);
_flgBuf = (uint8)(_numArrSizeReal > (uint8)1);
if ((numArrSize >= (uint8)1) && _flgBuf)
  {
	_idxTmp = (uint8)0;
	while (_idxTmp < _numArrSizeReal)
		{
			uRawAryTmp[_idxTmp] = uRawAry[_idxTmp];
			NRead->uSum = SrvB_Add_S32S32_S32((sint32)NRead->uSum, (sint32)uRawAryTmp[_idxTmp]);
			_idxTmp = SrvB_Add_U32U32_U8((uint32)_idxTmp, (uint32)1);
		}
	self->uRawAvrg = SrvB_Div_S32U32_S16((sint32)NRead->uSum, (uint32)_numArrSizeReal);
	_idxTmp = (uint8)0;
	_tot = (sint32)0;
	NRead->uSum = (sint32)0;
	while (_idxTmp < _numArrSizeReal)
		{
			_tot = SrvB_Add_S32S32_S32((sint32)_tot, (sint32)SrvB_Mul_S32S32_S32((sint32)SrvB_Sub_S32S32_S32((sint32)self->uRawAvrg, (sint32)uRawAryTmp[_idxTmp]), (sint32)SrvB_Sub_S32S32_S32((sint32)self->uRawAvrg, (sint32)uRawAryTmp[_idxTmp])));	
			_idxTmp = SrvB_Add_U32U32_U8((uint32)_idxTmp, (uint32)1);
		}
	self->uRawAvrg = (sint16)0; 
	*msg->uRawUnfltdVari = SrvB_Div_S32S32_S32((sint32)SrvB_Div_S32U32_S32((sint32)SrvB_Mul_S32S32_S32((sint32)_tot, (sint32)(2)), (uint32)SrvB_Sub_U32U32_U32((uint32)_numArrSizeReal, (uint32)1)), (sint32)5);
	_uRawUnfltNoiseMax = SrvB_Div_S32S32_S32((sint32)SrvB_Mul_S32S32_S32((sint32)SrvB_Mul_S32S32_S32((sint32)cal->uRawUnfltNoiseMax_C, (sint32)cal->uRawUnfltNoiseMax_C), (sint32)2), (sint32)5);
	if(*msg->uRawUnfltdVari > _uRawUnfltNoiseMax)
	{
		*msg->stNoiseTstRslt = FALSE;
		if(!SrvB_TestSWTmrS16(&stat->tmrNoiseTst))
		{
			SrvB_StopSWTmrS16(&stat->tmrNoiseTst);
		}
	}
	else
	{
		*msg->stNoiseTstRslt = TRUE;
		if(SrvB_TestSWTmrS16(&stat->tmrNoiseTst))
                {
                    SrvB_StartSWTmrS16(&stat->tmrNoiseTst);
                }
		tiNoiseTst = SrvB_Div_S32S32_S16((sint32)SrvB_DiffSWTmrS16(&stat->tmrNoiseTst), (sint32)10);
		 mp->tiNoiseTst_mp = tiNoiseTst;
		 if (tiNoiseTst >= cal->tiNoiseTst_C)
		 {
			SrvB_SetBitU32(stActr, DELIB_ELECACTR_STMON3_NOISERNGTSTDONE_BP);
			SrvB_StopSWTmrS16(&stat->tmrNoiseTst);
			mp->tiNoiseTst_mp = 0;
			SrvB_StopSWTmrS16(&stat->tmrNoiseTstTot);
			mp->tiNoiseTstTot_mp = 0;
			DSM_RepCheck( msg->PosnSensErr
						 ,DSM_CHECK_RESULT_OK
						 ,DSM_TST_READY
						 ,DSM_DEBOUNCE_PERCENT_00
						 ,0 );
		 }
	}
	if(!SrvB_GetBitU32_B(*stActr, DELIB_ELECACTR_STMON3_NOISERNGTSTDONE_BP))
	{
		if(SrvB_TestSWTmrS16(&stat->tmrNoiseTstTot))
		{
			SrvB_StartSWTmrS16(&stat->tmrNoiseTstTot);
        }
		else
		{
			tiNoiseTstTot = SrvB_Div_S32S32_S16((sint32)SrvB_DiffSWTmrS16(&stat->tmrNoiseTstTot), (sint32)10);
			mp->tiNoiseTstTot_mp = tiNoiseTstTot;
			if (tiNoiseTstTot >= cal->tiNoiseTstTot_C)
			 {
				SrvB_SetBitU32(stActr, DELIB_ELECACTR_STMON3_NOISERNGTSTDONE_BP);
				SrvB_StopSWTmrS16(&stat->tmrNoiseTstTot);
				mp->tiNoiseTstTot_mp = 0;
				DSM_RepCheck( msg->PosnSensErr
							 ,DSM_CHECK_RESULT_DEF
							 ,DSM_TST_READY
							 ,DSM_DEBOUNCE_PERCENT_100
							 ,0 );
			}
		}
	}
  }

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_POSNSENSERR_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->PosnSensErr)));
        }
}
#endif
}
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
#endif //(COL_ELECACTR_FEAT == 1)
#endif //_DELIB_ELECACTRCOLIB_C
