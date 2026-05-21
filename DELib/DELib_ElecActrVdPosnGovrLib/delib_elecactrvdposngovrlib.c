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

#ifndef _DELIB_ELECACTRVDPOSNGOVRLIB_C
#define _DELIB_ELECACTRVDPOSNGOVRLIB_C

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/


#include "delib_elecactr_auto.h"




#if (COL_ELECACTR_FEAT == 1)
#include "delib_elecactrvdposngovrlib_inf.h"
#include "delib_elecactrvdposngovrInplib_dat.h" /*needed for the release function cal*/
#include "delib_elecactrvdposngovrinp.h"
#include "delib_elecactrvdposngovr.h"
#include "delib_elecactrgovrlib.h"
#include "delib_elecactrvdposngovrlib.h"



void ActrLib_VDPosGov1(ActrLib_VDPOSGOV1_msg *msg, ActrLib_VDPOSGOV2_msg const *msg2, DELib_ElecActr_Cal_t const *cal,
        ActrLib_VDPOSGOV1_mp *mp, ActrLib_VDPOSGOV1_stat *stat1, DevLib_PWMOutPar_t const *pwmout, uint32 swtConf_C,
        uint32 swtConf2_C, sint32 Dt)
{

    /* Local structures */

#if(COL_CJ945CAL_FEAT == 1)
    Pwmout_appar_t PWM_Local; /* Local structure for module_Pwm                */
	#if(ECU_GENR_SY == 6)
	sint16 rPsInv;
	#endif
#endif

    uint32 Period; // temperoy variable to update the output frequency
    sint32 duRaw;
    sint16 drAct;
	uint8 tiDisplay_Pos;
#if (COL_DELIB_ELECACTR_AVRGSPDFLTSIZ_FEAT > 0)
    uint8 cnt_ArrCopy;
#endif	
    bool stPSActv; /* Powerstage active?                                        */
	bool stLimIniIRstDly;
#if(COL_HBR_FEAT == 1)
	bool stERHbrgSwtOnRls;
	bool stEFHbrgSwtOnRls;
#endif

    stPSActv = TRUE;
    Period = 0;

    /**************************************************************************************************/
    /*                        ######  ######   #####                                                  */
    /*                        #     # #     # #     #  ######  #    #   ####                          */
    /*                        #     # #     # #        #       ##   #  #                              */
    /*                        #     # #     #  #####   #####   # #  #   ####                          */
    /*                        #     # #     #       #  #       #  # #       #                         */
    /*                        #     # #     # #     #  #       #   ##  #    #                         */
    /*                        ######  ######   #####   ######  #    #   ####                          */
    /*                                                                                                */
    /**************************************************************************************************/

#if (COL_SENTCAL_FEAT == 1)
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP))
    {
        *msg->stADCFIDErr = 1; /* 1 -> OK */

    }
#endif

#if (COL_DELIB_ELECACTR_PWMIN_FEAT == 1)
    /* In case of POWER-ON RESET, ActrLib_DiaPWMIn is called only after the Actuator start up duration */

    if(SrvB_GetBit(swtConf_C , ACTR_SWTCONF_PWMIN_BP))
    {
        *msg->stADCFIDErr = 1; /* 1 -> OK */

    }

#endif
    /**************************************************************************************************/
    /*                                                                                                */
    /*                                    #     # ######                                              */
    /*                                    #     # #     #                                             */
    /*                                    #     # #     #                                             */
    /*                                    #     # #     #                      *msg->uRawmsg          */
    /*                                     #   #  #     #                                             */
    /*                                      # #   #     #                                             */
    /*                                       #    ######                                              */
    /*                                                                                                */
    /**************************************************************************************************/
    *msg->rActmsg = msg2->rAct2msg;

    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
            || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP))
        {
            /* Convert to physical value Volt -> Prc */
            *msg->rSensmsg = DELib_TransfCurveS16_S16_R32(*msg->uRawmsg, msg->rTransfCur);
        }
		else if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
		{
			*msg->rSensmsg = msg->rSensPWMINmsg;
		}
		else
		{
			;
		}
        if (msg2->stErr == 0)
        {
            *msg->rActmsg = *msg->rSensmsg;
        }
    }
    /* Calculating signal gradient = Actuator speed */
    drAct = ActrLib_Gradient(*msg->rActmsg, *msg->rActOld, Dt);
    drAct = SrvX_PT1S16(drAct, &stat1->drActFltState, cal->tidrActFlt_C, Dt);

    *msg->drActmsg = drAct; /* PrcPerSec */

    /* calculate real actuator speed */
    /* Slowest speed that can be detected in ElecActr (3300/4096)mV % 100ms ~= 10mV/s*/
    /* assuming this as the resolution of ActrElec_duRaw (1bit=10mV/s) */
    /* With sint16 range the highest speed measurable = 10*32767 mV/s = 327670mV/s => typically
     this would correspond to 327670*100/5000 = 6554%/s !!!!*/
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
            || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        if (stat1->uRawOld >= 0)
        {
		
			if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_AVRGSPDFLTSIZ_BP)==1)
			{
            /* Calculate gradient using gldef function */
            duRaw = SrvB_Sub_S32S32_S16(*msg->uRawmsg, stat1->uRawOld);
#if (COL_DELIB_ELECACTR_AVRGSPDFLTSIZ_FEAT > 0)
            if(msg->numduRawArrSize>0)
            {
                msg->duRawArr[stat1->cntduRaw]=(sint16)duRaw;
                stat1->cntduRaw++;
                if(stat1->cntduRaw==msg->numduRawArrSize)
                {
                    stat1->cntduRaw=0;
                }
                for(cnt_ArrCopy=0; cnt_ArrCopy<msg->numduRawArrSize;cnt_ArrCopy++)
                {
                    msg->duRawArrCopy[cnt_ArrCopy]=msg->duRawArr[cnt_ArrCopy];
                }
                duRaw = DELib_GlbDef_Avrg(msg->duRawArrCopy,msg->numduRawArrSize,msg->posGovCal->numMdnAvrgSpd_C);
            }
#endif
            duRaw = SrvB_MulDiv_S32S32S32_S32(duRaw, TIME_DT_1S, Dt);
			/* duRaw resolution conversion % by factor 50*/
            duRaw = SrvB_Div_S32S32_S16(duRaw, (VOLT_ADC_RES_REV * 10));
            /* Maybe we could reuse tidrActFlt_C==> not sure!!! */
            /* Copy to message */
            *msg->duRawmsg = (sint16) duRaw;
			}
			else
			{
            /* Calculate gradient using gldef function */
            duRaw = SrvB_MulDiv_S32S32S32_S32(SrvB_Sub_S32S32_S16(*msg->uRawmsg, stat1->uRawOld),TIME_DT_1S,Dt);
            /* duRaw resolution conversion % by factor 50*/
            duRaw = SrvB_Div_S32S32_S16(duRaw,(VOLT_ADC_RES_REV*10));
            /* Maybe we could reuse tidrActFlt_C==> not sure!!! */
            duRaw = SrvX_PT1S16(duRaw, &stat1->duRawFltState,cal->tiduRawFlt_C, Dt);
            /* Copy to message */
            *msg->duRawmsg = (sint16)duRaw;
			}

        }
        /* Copy value for next raster */
        stat1->uRawOld = *msg->uRawmsg;
    }

    /**************************************************************************************************/
    /*                                                                                                */
    /*                #     # ######  ######                   #####                                  */
    /*                #     # #     # #     #   ####    ####  #     #   ####   #    #                 */
    /*                #     # #     # #     #  #    #  #      #        #    #  #    #                 */
    /*                #     # #     # ######   #    #   ####  #  ####  #    #  #    #                 */
    /*                 #   #  #     # #        #    #       # #     #  #    #  #    #                 */
    /*                  # #   #     # #        #    #  #    # #     #  #    #   #  #                  */
    /*                   #    ######  #         ####    ####   #####    ####     ##                   */
    /*                                                                                                */
    /**************************************************************************************************/

    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP))
    {

        *msg->rGovMaxmsg = msg2->rGovMaxmsg;
        *msg->rGovMinmsg = msg2->rGovMinmsg;

        msg->pidMsg.dirRlsFunc = msg2->dirRlsFunc;
#if (COL_RLSFUNC_FEAT == 1)
        msg->pidMsg.rGovActrRls = msg2->rGovActrRls;
#endif
        msg->pidMsg.rActmsg = *msg->rActmsg;
        msg->pidMsg.rDesVal = msg->rDesVal;
		msg->pidMsg.drDesVal = msg->drDesVal;
		msg->pidMsg.drDesValFlt = msg->drDesValFlt;
        msg->pidMsg.rEMFComp = msg->rEMFComp;
        msg->pidMsg.rFrc2msg = msg2->rFrc2msg;
        msg->pidMsg.rGov2Maxmsg = msg2->rGovMaxmsg;
        msg->pidMsg.rGov2Minmsg = msg2->rGovMinmsg;
        msg->pidMsg.rGovActrByp = msg->rGovActrByp;
        msg->pidMsg.rGovDesVal = msg->rGovDesVal;
        msg->pidMsg.rHystmsg = msg2->rHystmsg;
        msg->pidMsg.rOutDMax = msg2->rOutDMax;
        msg->pidMsg.rPreCtrlVal = msg2->rPreCtrlVal;
        msg->pidMsg.stMon2msg = *msg->stMon2msg;
		msg->pidMsg.stMonGovr = *msg->stMonGovr;
        msg->pidMsg.stMon3msg = msg->stMon3msg;
        msg->pidMsg.uRawmsg = *msg->uRawmsg;
		msg->pidMsg.stLimIniI = *msg->stLimIniI;
		msg->pidMsg.stIniI = msg->stIniI;
#if(COL_ACTRTEMPMODELAVL_FEAT ==1)
        msg->pidMsg.rGovMinTemp = msg->rGovMinTemp;
        msg->pidMsg.rGovMaxTemp = msg->rGovMaxTemp;
		msg->pidMsg.tArmtr = msg->tArmtr;
#else
        msg->pidMsg.rGovMinTemp = 0;
        msg->pidMsg.rGovMaxTemp = 0;
#endif

        msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->DParam = (msg2->DParam);
        msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->IParam = (msg2->IParam);
        msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->PParam = (msg2->PParam);
#if (COL_LNRGOVRLMT_FEAT ==1)		
		msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rGovActr = *msg->rGovActrmsg;
#endif

        DELIB_ELECACTRPIDGOVR_IMPL_DELib_ElecActrPIDGov(msg->ElecActrPIDGovr, swtConf_C, &msg->pidMsg, &msg->dsm,
                msg->posGovCal, cal, msg->ElecActrPIDGovrCal,msg->ImGovrLrntCal,swtConf2_C);
			

        *msg->rActrmsg = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rActr;
        *msg->rActrLimMsg = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rActrLim;
        *msg->rOutDRaw = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rOutDRaw;
        *msg->rGovMaxmsg = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rGovMax;
        *msg->rGovMinmsg = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rGovMin;
        *msg->stMonGovr = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_stMonGovr;

        /* Bit to set the DSQ to quality reduced*/
        /***************************************************************************************/
        /* update the measuring points */
        mp->rOutP_mp = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->rOutPmp;
        mp->rFrc_mp = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->rFrcmp;
#if (COL_LNRGOVRLMT_FEAT ==1)		
        mp->rLrntOut_mp = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rLrntOut;		
#endif		
        /* update of the messages */
        *msg->rCoilComp = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rCoilComp;
        *msg->rOutI = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rOutI;
        *msg->rGovActrmsg = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rGovActr;

        *msg->rGovDvtmsg = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->ActrElec_rGovDvt;
        *msg->rOutD = msg->ElecActrPIDGovr->DELIB_ELECACTRPIDGOVR_IMPL_FastNoReIni->rDT1Outmsg;
		*msg->stLimIniI = msg->pidMsg.stLimIniI;

    }
    else
    {
        /* if there is governor bypass */
        *msg->rActrmsg = msg->rDesVal;
    }

    /*To give negative duty cycle for _c time to actuator if there is no return spring to the actuator*/
    if (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DFLMOV_BP))
    {
		if(*msg->tiDfltMov >= (sint16)SrvB_Mul_U32U32_S16((uint32)cal->tiDflDtyCyc_C, (uint32)(100)))
		{
			*msg->rActrmsg = SrvB_RangeLimiter_S16(((sint16)SrvX_IpoCurveS16(*msg->tiDfltMov,msg->rDflDtyCyc_CUR)), *msg->rGovMinmsg, *msg->rGovMaxmsg);
			*msg->tiDfltMov = *msg->tiDfltMov;
		}
		else
		{
			*msg->rActrmsg = SrvB_RangeLimiter_S16(((sint16)SrvX_IpoCurveS16(*msg->tiDfltMov,msg->rDflDtyCyc_CUR)), *msg->rGovMinmsg, *msg->rGovMaxmsg);
			*msg->tiDfltMov = (sint16)SrvB_Add_S32S32_S16( ((sint32)*msg->tiDfltMov), ((sint32)SrvB_Div_S32S32_S32((sint32)Dt,(sint32)1000)));
		}
    }
	else
	{
		*msg->tiDfltMov = (sint16)0;
	}
    /**************************************************************************************************/

    /**************************************************************************************************/
    /*                                                                                                */
    /*                                        ######  ######                                          */
    /*                                        #     # #     #                                         */
    /*                                        #     # #     #                                         */
    /*                                        #     # #     #                                         */
    /*                                        #     # #     #                                         */
    /*                                        #     # #     #                                         */
    /*                                        ######  ######                                          */
    /*                                                                                                */
    /**************************************************************************************************
     Obtain value form VD and convert to duty cycle
     **************************************************************************************************/

    /* Convert control value to duty cycle for the valve */
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP) && DSM_GetDscPermission(msg->frzVal)
            && ((msg->posGovCal->swtGovByp_C & 0x04) != FALSE))
    {
        /* rHWE is with DTY_CYC_RES and rActr message is with PRC_RES, so conversion is required */
        *msg->rHWE = SrvB_MulDiv_S32S32S32_S16(*msg->rActrmsg, DTY_CYC_RES_REV, PRC_RES_REV);
    }
    else
    {
        *msg->rHWE = SrvX_IpoCurveS16(*msg->rActrmsg, msg->rCnv_CUR);
    }

#if(COL_ETCACTRTST_FEAT == 1)
    if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
            SrvB_GetBit(msg->stTst , ACTR_PSTSTACTV_BP))
    {
        *msg->rHWE =SrvB_MulDiv_S32S32S32_S16 (msg->rTst_loc, DTY_CYC_RES_REV, PRC_RES_REV);
    }
#endif

    /* Update the measurement point */
    mp->rCnv_mp = *msg->rHWE;

    /**************************************************************************************************
     Calculations specific to CJ230/TLE7209 & CJ945/TLE6244power stages
     **************************************************************************************************/

    /************* CJ945/TLE6244power stage *************/
#if ((COL_CJ945CAL_FEAT) == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_CJ945_BP))
    {
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
        stPSActv = (bool)((msg->HESrv_stMSid_loc == msg->CJ945MSLOC) || (msg->CJ945MSLOC == HESRV_LOCAL));
#endif
    }
#endif

    /******************* CJ230/TLE7209 *******************/
#if ((COL_HBR_FEAT) == 1)
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HBR_BP))
    {

        /* Enable/Disable the IC  actrlib.h: sig_O_DDis_CJ230  sig_O_DDis_CJ230                                    */
        /* -->> DIO is not supporting functions at the moment, so Dio_Set has to be called in elec_priv.h          */
        /* Dio_SetIndirect( &Dio_SignalOutTable_ca[msg->sig_O_DDis_CJ230], SrvB_GetBit(msg->stMon, DELIB_ELECACTR_STMON_ICDIS_BP));*/

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
        stPSActv = (bool)((msg->HESrv_stMSid_loc == msg->CJ230MSLOC) || (msg->CJ230MSLOC == HESRV_LOCAL));
#endif
    }
#endif

    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_CJ945_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HBR_BP))
    {
#if ((COL_CJ945CAL_FEAT) == 1)
        if( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_CJ945_BP))
        {
            PWM_Local = *(msg->pwm);
             #ifndef __ASW_NAMES__
			Period = msg->pwm->Pwmout_tiPeriod;
			#else
			Period = (uint32)msg->pwm->tiPer_C;
			#endif

        }
#endif
#if ((COL_HBR_FEAT) == 1)
        //Set the Frequency of output for the Hbridge
        if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HBR_BP))
        {
            Period = msg->HbrCal->tiPwmPer_C;
        }
#endif
        /* Special Frequency for triggering first learning (End-of-line) */
        if (ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT)
        {
            Period = (uint32) cal->tiPerFrstLrn_C;
        }

        /* Special Frequency for clearing EEP values stored in SMART actuator*/
#if(COL_ETCACTROFSLRN_FEAT == 1)
        if (SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTROFSLRNACTV_BP) &&
                SrvB_GetBit(msg->stTstrOfsLrn , ACTR_ETCRESETLRN_BP))
        {
            Period = (uint32)cal->tiPerResetLrn_C;
        }
#endif

        /*
         ***************************************************************************************************
         * Battery correction
         ***************************************************************************************************
         */
		  if ( SrvB_GetBit(swtConf2_C, ACTR_SWTCONF2_BATCORRDIS_BP))
		  {
		 SrvB_PutBit(*msg->stMonGovr, DELIB_ELECACTR_STMONGOVR_MAXPWRDMD_BP,(SrvB_Abs_S32_S16(*msg->rActrmsg)>=PRC_100));
		 }
		 
        if ((pwmout->swtBattCor_C != 0) &&  (!SrvB_GetBit(*msg->stMonGovr, DELIB_ELECACTR_STMONGOVR_MAXPWRDMD_BP)))
        {
            *msg->rHWE = SrvB_MulShRight_S32S32_S16(*msg->rHWE, msg->facCorFltmsg, FACT_NRM_EXP);
        }

        /* limit the control value between lower and upper limts */
        *msg->rHWE = SrvB_RangeLimiter_S16(*msg->rHWE, pwmout->rMin_C, pwmout->rMax_C);

        /* ATS intervention point */
        ATS_SubsVal(msg->rHWE, msg->dtyCyc_o_p_Ats);
#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1))
if ((SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_AVRGUNFILTARYSIZE_BP)) && (SrvB_GetBitU32_B(swtConf_C, ACTR_SWTCONF_POSGOV_BP)))
{	
	if(SrvB_GetBitU32_B(msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTESTWOTARPOSNREA_BP) && (!SrvB_GetBitU32_B(msg->stMon3msg, DELIB_ELECACTR_STMON3_NOISERNGTSTDONE_BP)))
	{
		*msg->rHWE = msg->NoiseCal->rPsFixd_C;
	}
}
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT > 0) && (COL_POSGOVCAL_FEAT == 1)*/
        /*
         ***************************************************************************************************
         * PS Output
         ***************************************************************************************************
         */
        if (stPSActv)
        {
            /* Check if  Power Stage is disabled */
            if (SrvB_GetBit(msg->stMon, DELIB_ELECACTR_STMON_PSSHOFF_BP))
            {
                /* Set ouput duty cycle to minimum */
                *msg->rHWE = cal->rPwrStgDis_C;
            }

            /********************************************************************************************/
            /******************************* ASCET BYPASS for ActrElec_rPs ******************************/
            /********************************************************************************************/
            /* if ASCET Bypass is ACTIVE     --> rPsByp != 0x7fff (Holds the bypass requested value)    */
            /* if ASCET Bypass is not ACTIVE --> rPsByp == 0x7fff                                       */
            /* When ASCET Bypass is active, *msg->rHWE is replaced with bypass requested value (rPsByp) */
            if (msg->rPsByp != 0x7fff)
            {
                *msg->rHWE = msg->rPsByp;
            }
#if ((COL_CJ945CAL_FEAT) == 1)
            /* End of ASCET BYPASS for ActrElec_rPs                                                     */
            if( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_CJ945_BP))
            {
                #ifndef __ASW_NAMES__
				PWM_Local.Pwmout_tiPeriod = Period;
				#else
				PWM_Local.tiPer_C = (sint16)Period;
				#endif

		        /******************************* PWM Inversion (Module_swtDutyCycInv_C = stLvl_C)************************************************/
                #if(ECU_GENR_SY == 6)  /* Only for MDG Software */
				    if(msg->swtDutyCycInv_C == 3)
				    {
					    rPsInv = SrvB_Sub_S32S32_S16(DTY_CYC_MAX, *msg->rHWE);
				        mp->rPsInv_mp = rPsInv;
						rPsInv = SrvB_RangeLimiter_S16(rPsInv, pwmout->rMin_C, pwmout->rMax_C);
				        Pwm_Out(msg->sig_O_P_CJ945, rPsInv, &PWM_Local);
				    }
					else
					{
						Pwm_Out(msg->sig_O_P_CJ945, *msg->rHWE, &PWM_Local);
					}
				#else
				Pwm_Out(msg->sig_O_P_CJ945, *msg->rHWE, &PWM_Local);
                #endif
		        /*******************************PWM Inversion End*********************************************/				
            }
#endif
#if ((COL_HBR_FEAT) == 1)
            if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HBR_BP))
            {
				mp->stHbrgSwtOn_mp = FALSE;
				stERHbrgSwtOnRls = SrvB_EdgeRising(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP),&stat1->stERHbrOn);
				stEFHbrgSwtOnRls = SrvB_EdgeFalling(SrvB_GetBit(msg->stMon, DELIB_ELECACTR_STMON_PSCTRLOUT_BP) || SrvB_GetBit(msg->stMon,DELIB_ELECACTR_STMON_ICDIS_BP),&stat1->stEFHbrOn); 
                //If the chip is disabled then switch off the Powerstage instead of doing freewheeling
                if(stERHbrgSwtOnRls || stEFHbrgSwtOnRls)
                {
						  (void) Hbr_SwitchOn(msg->sig_O_P_HBR);
						  mp->stHbrgSwtOn_mp = TRUE;
                }
						
                        (void) Hbr_SetOutPeriod(msg->sig_O_P_HBR,Period); // Set the output period
                        (void) Hbr_SetOutDtyCyc(msg->sig_O_P_HBR,SrvB_MulDiv_S32S32S32_S16(*msg->rHWE,MAXSINT16,DTY_CYC_MAX));// Set the output dutycycle

                
            }
#endif
        }
    }
    *msg->rActOld = *msg->rActmsg;

    /***************************************** BEEHR *********************************************/
    *msg->rActSignmsg = *msg->rActmsg;
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_COMBINEDACTUATOR))
    {
        *msg->rActmsg = SrvB_Abs_S32_S16(*msg->rActmsg);
        *msg->rSensmsg = SrvB_Abs_S32_S16(*msg->rSensmsg);
    }
	if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP))
	{
      //*msg->stLimIniI |= msg->stIniI;
	  //*msg->stLimIniI &= msg->posGovCal->stLimIniIMask_C;
	  mp->stLimIniI_mp = 0;
	 for(tiDisplay_Pos=0;tiDisplay_Pos<ACTR_TIDISPLAY_ARRAY_SIZE;tiDisplay_Pos++)
	 {
		stLimIniIRstDly = (bool)SrvX_TrnOffDly(SrvB_GetBit(*msg->stLimIniI,tiDisplay_Pos),
												&stat1->tiDisplay[tiDisplay_Pos],
												SrvB_Mul32(msg->posGovCal->tiLimIniIRstDly_C,TIME_DEB_10MS),
												Dt);
		SrvB_PutBitU16(&mp->stLimIniI_mp,tiDisplay_Pos,stLimIniIRstDly);
	 }
	}
    /* RCMS00781446: Autosar naming convention for DELib Labels.*/
    *msg->ratActPosnmsg = SrvX_IpoCurveS16(*msg->rActmsg, msg->ratActLinCur);
    /*********************************************************************************************/
    PARAM_UNUSED(swtConf2_C);
}



#endif /*#if (COL_ELECACTR_FEAT == 1)*/

#endif /*_DELIB_ELECACTRVDPOSGOVRLIB_C*/

