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

#ifndef _DELIB_ELECACTRVDPOSNGOVINPLIB_C
#define _DELIB_ELECACTRVDPOSNGOVINPLIB_C

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
#include "delib_elecactr_auto.h"

#if (COL_ELECACTR_FEAT == 1)
#include "delib_elecactrvdposngovrinplib_inf.h"
#include "delib_elecactrvdposngovrinp.h"
#include "delib_elecactrvdposngovrinplib.h"
#include "delib_glbdefac_pub.h"

LOCAL_INLINE void ActrLib_ParSelCtl(ActrLib_VDPOSGOV_msg *msg, ActrLib_VDPOSGOV_stat *stat, sint32 Dt);

#if (COL_RLSFUNC_FEAT == 1)

LOCAL_INLINE bool ActrLib_RlsFunc( ActrLib_VDPOSGOV_msg *msg,
        ActrLib_VDPOSGOV_stat *stat,
        ActrLib_VDPOSGOV_mp *mp,
        uint32 swtConf_C,

        uint32 swtConf2_C,

        DELib_Eep_t *DELibEEP,
        sint32 Dt
);
#endif /* DELIB_RLSFUNCAVL_SY == 1 */

#if (COL_ACTRTEMPMODELAVL_FEAT == 1)

LOCAL_INLINE void ActrLib_ArmtrTempModel( ActrLib_VDPOSGOV_msg *msg,
        ActrLib_VDPOSGOV_mp *mp,
        sint32 Dt
);

#endif /* ACTRLIB_ACTRTEMPMODELAVL_SY == 1 */

void ActrLib_VDPosGov2(ActrLib_VDPOSGOV_msg *msg, ActrLib_VDPOSGOV2_msg *msg2,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        DELib_ElecActr_Cal_t const *cal, ActrLib_VDPOSGOV_mp *mp, ActrLib_VDPOSGOV_stat *stat,
        DevLib_TransStagePar const *TransStage, SrvX_RampParam_t const *RmpSlp,
        DevLib_PWMOutPar_t const *pwmout, uint32 swtConf_C, uint32 swtConf2_C, DELib_Eep_t *DELibEEP, sint32 Dt)
{
    /* Local structures */
    DevLib_TransStageInput Actr_TransStageInput; /* Local structure for transstage function       */
    SrvX_RampParam_t RmpStr; /* Ramp Structure                                             */

    SrvX_DT1Param_t DParamEMFComp; /* D-parameter structure for EMF compensation*/
    SrvX_IWinParam_t IParamFrc; /* I-parameter structure for friction compensation            */

    /* Local 32 bit variables */
    sint32 iEffFltParam; /* PT1 filter time constant for effective current filter */
    sint32 SmlSigPosPKp;
    sint32 SmlSigPosIKi;
    sint32 SmlSigNegPKp;
    sint32 SmlSigNegIKi;
    sint32 PKpPos;
    sint32 PKpNeg;
    sint32 tiEMFCompT1;
    sint32 SmlSigPosDKd;
    sint32 SmlSigNegDKd;
    sint32 EMFCompKd;
    sint32 DKdPos;
    sint32 DKdNeg;
    sint32 tiGovDT1;
    sint32 Kp; /* P governor */
    sint32 Ki; /* I governor */
    sint32 KiPos; /* I governor */
    sint32 KiNeg; /* I governor */
    sint32 Kd; /* D governor */
    sint32 SlpRmpPos; /* ramp slope */
    sint32 SlpRmpNeg; /* ramp slope */
#if(COL_LRNFRCENA_FEAT == 1)
    sint32 drLrnFrcIntegX; /* X for LrnFrc integrator*/
    sint32 rFltdGovDvt; /* Filtered governor deviation                               */
    sint16 rLrnFrc = 0; /*Self-learning friction value*/
    sint16 rLrnFrcTot = 0; /* Learned friction compensation in total, including limitation.*/
    bool stFltdZeroCrossing; /* Status of filtered zero crossing                          */
    bool stActrEndState;
    bool stOscDetected;
#endif
#if (COL_POSGOVPARACUR_FEAT == 1)
    sint32 facKPID;
#endif
     sint32     tiDesValGovFlt;
	 sint16		rDesValDvt;

    /* Local 16 bit variables */
    sint16 trqMot;
    sint16 facGear;

    sint16 rAbsActr; /* Absolute value of Actr_rActr                              */
    sint16 iEff; /* Effective current through actuator                        */
    sint16 iEffFlt; /* Filtered effective current through actuator               */
    sint16 tArmtrFlt; /* Filtered actuator armature temperature                    */
    sint16 rGovLimEffMax; /* Max Gov output based on effective current through Actr    */
    sint16 rGovLimEffMin; /* Min Gov output based on effective current through Actr    */
    sint16 rGovLimMax; /* Max Gov output Final                                      */
    sint16 rGovLimMin; /* Min Gov output Final                                      */
    sint16 rGovDesVal; /* Internal position set point value for governor            */
    sint16 rGovDvt; /*Temperory variable to calculate governer deviation         */
    sint16 rFrc; /* Duty cycle for compensation of the friction               */
    sint16 rActMin; /* Minimum rAct before starting the ramp                     */
    sint16 rActMax; /* Maximum rAct before starting the ramp                     */
    sint16 duRawMin; /* Minimum speed of the plate to detect complete closing     */
    sint16 duRawMax; /* Maximum speed of the plate to detect complete closing     */
    sint16 rPIDWinPos; /* Positive window for governor                              */
    sint16 rPIDWinNeg; /* Negative window for governor                              */
    sint16 rDesValMin;
    sint16 rDesValMax;
	sint16 RampIni;
    sint16 RmpDir;
    sint16 rFrcCrvVal;
    sint16 rGovDvtThres;
    sint16 facCorFlt; /* Filtered battery correction factor                        */
    sint16 rActInv;
    sint16 rGovDesValInv;
    sint16 rPreCtrlVal; /* Pre control value for governor with friction compensation */
    sint16 rPreCtl2In; /* Input value for PreCtl2_MAP depending on swtConf.PRECTL2IN*/
    sint16 rPreCtrlCurve; /* Pre control value for governor with friction compensation */
#if(COL_PDSBCCOMP_FEAT == 1)
    sint16 facrPreCtrlVal;
#endif
    sint16 AbsrGovDvt;
    sint16 rPreCtlIP[MAX_PRECTLIN]; /*Input array to store the precontrol input values*/
	sint16 facFrcCorr;
    /* Local 8 bit variables */
	bool stDesValDir;
	bool stGovDvtDir;
	bool stDir;
    bool stRmpActvOld;
    bool stClsdOpnOld;
    bool stClsdOpnAct;
    bool stMechBndOld;
    bool stMechBndAct;
    bool StRSClsOld;
    bool StRSOpnOld;
    bool stCldRmpOld;
    bool stTrnOnDly;
    bool stCoorIni; /*status of first run of the coordinator*/
#if ((ACTRLIB_IINITSPEZIAL_SY) == 1)
    bool stMaxDesReached;
    bool stMinDesReached;
#endif
    bool stLimI;
    bool stOscHystOld;
    bool dirRlsFunc;
    bool stZeroCrossing; /* Status of zero crossing                                   */
    bool stFrcCompActv; /* Status of friction compensation active                    */
    bool stFrcRmpThres; /* Status of speed of throttle value                         */
	bool stFrcRmpThresRaw; /* Status of speed of throttle value - raw value of DT1 controller */
    uint stJamVlvOpnDisblMsk; /* status of disable mask of JamVlvOpn DFC*/
    uint stJamVlvClsdDisblMsk; /* status of disable mask of JamVlvClsd DFC*/
	sint32	TeQ_drGovDvt;
	sint16	drGovDvt_temp;
	bool sttrqActrMinThres;
	bool sttrqActrMaxThres;
	DELib_Snsr_Info Engtemp_Snsrinfo;
	//Local variable for predesval ramp
    #if(COL_PREDESVALRMP_FEAT)
    SrvX_RampParam_t RmpStrPre;   /* Pre desval Ramp Structure                       */
    sint32 rDesValtmp;
    bool stRmpPreSet;
    bool stRmpPreRstHi;
    bool stRmpPreRstLo;
    bool stRmpSet; /* Set condition for the Ramp function  */
    bool stRmpRst; /* Reset Condition for the Ramp Funciton    */
    bool stDesValRmpPreActv; /*Status of the PreDesired Value Ramp Function*/
    bool stPreDesValRmp; /* status of predesval ramp active */
    #endif
	// end of local variable for predesval ramp
	sint16 rGovDesValDiff;
	bool stHysEngTemp;
    bool stDflDty; /*Local variable for default dutycycle delay*/
	
#if (DELIB_RQONE00425596_SC == 1)
    bool EngOffPrmActvOld;  /* Local variable for saving the old value of DELIB_ELECACTR_STMON2_ENGOFFPARAMACTV_BP */
#endif
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE && (COL_DELIB_ELECACTR_PWMIN_FEAT == 1 || COL_DELIB_ELECACTR_FMIN_FEAT == 1) && COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint8 bpMSErr_u8; /* Local variable for fault coupling                    */
#endif

    /* ***************************************************************************** */
    /*             Local Variable Initialisations for Actr_Governor                */
    /* ***************************************************************************** */

    /* Set parameters for PI controller,Pos=0,Neg=1 -> no SmlSig usage */
    rPIDWinPos = 0;
    rPIDWinNeg = 1;
    PKpPos = 0;
    PKpNeg = 0;
    KiPos = 0;
    KiNeg = 0;
    Kp = 0;
    Ki = 0;
    Kd = 0;
    rAbsActr = 0;
    iEffFlt = 0;
    tArmtrFlt = 0;
    rGovLimMax = PRC_100;
    rGovLimMin = -PRC_100;
    rGovDesVal = 0;
    stTrnOnDly = FALSE;
#if ((ACTRLIB_IINITSPEZIAL_SY) == 1)
    stMaxDesReached = FALSE;
    stMinDesReached = FALSE;
#endif
    dirRlsFunc = FALSE;
    rPreCtl2In = 0;
    rPreCtrlVal = 0;
	stDesValDir	= 0;
	stGovDvtDir	= 0;
	stDir = 0;
	TeQ_drGovDvt  = 0;
	drGovDvt_temp = 0;
	tiDesValGovFlt = 0;
	rDesValDvt = 0;
	facGear = 0;
	stCoorIni = 0;
	RmpDir = RAMP_END;
	
#if (DELIB_RQONE00425596_SC == 1)
    EngOffPrmActvOld = FALSE;
#endif
	mp->rPreCtlVal_mp = rPreCtrlVal; // Measuring point to hold the value of the precontrol value to the governor
	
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

    /* Perform signal aquistion and offset learning only if sensor present */
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
            || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        /* if there is no ADC error and no sensor supply error do SRC */
        if (msg->stADCFIDErr && DSM_GetDscPermission(msg->sspMon))
        {
            /* perform the SRC_Min error check and error debouncing */
            PARAM_UNUSED(
                    DSM_DebRepCheck(msg->srcMin,
                            ((msg->uRawmsg < msg->sensCal->uMin_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK), 0,
                            (uint32) Dt));

            /* perform the SRC_Max error check and error debouncing */
            PARAM_UNUSED(
                    DSM_DebRepCheck(msg->srcMax,
                            ((msg->uRawmsg > msg->sensCal->uMax_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK), 0,
                            (uint32) Dt));
        }
        else
        {
            /* if ADC or sensor supply error then reset debouncing */
            DSM_ResetDebounce(msg->srcMin);
            DSM_ResetDebounce(msg->srcMax);
        }
    }

    /*Initialise the structure -> very important*/
    Actr_TransStageInput.stSig = DSM_QUAL_ALL_OK;

    /* Initialise error status */
    Actr_TransStageInput.stErr = 0;

    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
            || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        /* Input value is set */
        Actr_TransStageInput.InVal = msg->rSensmsg;

    }
    else
    {
        /* simulate actuator behaviour */
        /* Actr_rSens = rDesValFlt in case of intelligent actuator OR EPW otherwise it would be the actual position */
        Actr_TransStageInput.InVal = SrvX_PT1S16(
                (SrvB_RangeLimiter_S16(msg->rDesVal, cal->rCtlRngMin_C, cal->rCtlRngMax_C)), /* BEEHR */
                &stat->rDesValFltState, cal->tiDesValFlt_C, Dt);
    }

    /* Get the error status from DD through the inline function */
    if (!DSM_GetDscPermission(msg->frzVal))
    {
        /* Final defect ? */
        if (!DSM_GetDscPermission(msg->rplVal))
        {
            SrvB_SetBit(Actr_TransStageInput.stErr, FINAL_DEFECT);
        }

        SrvB_SetBit(Actr_TransStageInput.stErr, TEMP_DEFECT);
    }

    /* Get the model value from VD through the inline function */
    Actr_TransStageInput.ModVal = NULL;
    msg2->stErr = Actr_TransStageInput.stErr;
    /* Calling the Transatge functinality  */
    msg2->rAct2msg = DevLib_TransStage(&stat->TransStageState /* static state structure */
    , &Actr_TransStageInput /* Input structure        */
    , TransStage /* Parameter Structure    */
    , RmpSlp /* Ramp slopes            */
    , Dt /* Sampling time          */
    );

    /***************************************** BEEHR *********************************************/
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_COMBINEDACTUATOR))
    {
        rActInv = SrvB_Abs_S32_S16(*msg->rActsignmsg);
    }
    else
    {
        rActInv = *msg->rActsignmsg;
    }
    /*********************************************************************************************/

    *msg->rActInvmsg = SrvB_Sub_S32S32_S16(PRC_100, rActInv);

    /************************************************************************************/
    /********************************* No Move Detection ********************************/
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
            || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        if (SrvB_Abs16(msg->duRawmsg) < cal->duMovDet_C)
        {
            stat->numNoMove++;
        }
        else
        {
            stat->numNoMove = 0;
        }
    }

    stat->numNoMove = SrvB_Min_U8(stat->numNoMove, cal->numMinNoMove_C);

    SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_NOMOVEDET_BP, (stat->numNoMove == cal->numMinNoMove_C));
    /************************************************************************************/
	
	/*Default movement of actuator inhibiting BP(DELIB_ELECACTR_STMON2_DFLMOV_BP) set/unset*/
    /* Provide default duty cycle indefinitely, if maximum value of time is calibrated */
    if(cal->tiDflDtyCyc_C == MAXUINT8)
    {
        stDflDty = FALSE;
    }
    else
    {
        /* If maximum value is not calibrated, the duration for providing default
         duty cycle is taken care through TrnOnDly() */
        /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
        stDflDty=(bool)SrvX_TrnOnDly(!DSM_GetDscPermission(msg->FIdActrOff),
                &stat->tmrDflDtyCyc,
                SrvB_Mul_S32S32_U16(cal->tiDflDtyCyc_C,FACT100_RES_REV),
                SrvB_Div_S32S32_U16(Dt,TIME_DT_1MS));
    }

    if(!DSM_GetDscPermission(msg->FIdActrOff)&&!stDflDty)
    {
        SrvB_SetBit(*msg->stMon2msg,DELIB_ELECACTR_STMON2_DFLMOV_BP);
    }
    else
    {
        SrvB_ClrBit(*msg->stMon2msg,DELIB_ELECACTR_STMON2_DFLMOV_BP);
    }

    /************************************************************************************/
    /************************************************************************************/
    /***************************** Advanced OpnLd Diagnosis - Part 1 ********************/
    /************************************************************************************/

    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
            || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        ; /* Do nothing */
        /* WORKARAOUND FOR PROCESS PRIO */
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
        SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DFC_SRCMIN_BP, DSM_GetSFCErD(DSM_GetCheckStatus(msg->srcMin)));
        SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DFC_SRCMAX_BP, DSM_GetSFCErD(DSM_GetCheckStatus(msg->srcMax)));
#endif
    }
    else
    {
        Actr_TransStageInput.stSig = SrvB_Max_U8(Actr_TransStageInput.stSig, DSM_QUAL_MEAS);
    }

    /* Report signal quality to DSM */
    DSM_RepSignalQuality(msg->sens, Actr_TransStageInput.stSig);

    /* Update the ATS */
    ATS_UpdActrVal(*msg->rActmsg, msg->o_p_Ats);
    ATS_UpdActrVal(*msg->rActmsg, msg->lrn_o_p_Ats);

    /*********** Master/Slave specific code ***********/
#if HESRV_HETYP_SY == HESRV_MASTERSLAVE
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
            || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        *msg->stSensmsg = Actr_TransStageInput.stSig;
    }
#endif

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
       
      rDesValDvt = SrvB_Sub_S32S32_S16(msg->rDesVal,*msg->rActmsg);
		 mp->rDesValDvt_mp = rDesValDvt;
		 tiDesValGovFlt = SrvX_IpoMapS16S16(rDesValDvt, msg->rDesVal, msg->tiDesValGovFlt_MAP);
		 
		    /* Resolution handling for time constant*/
         tiDesValGovFlt = SrvB_Mul_S32S32_S32(tiDesValGovFlt,100);
         tiDesValGovFlt = SrvB_Div_S64S32_S32(MAXUINT32, tiDesValGovFlt);
         mp->tiDesValGovFlt_mp = tiDesValGovFlt;	
		 
    /* PT1 filter the desire value for the slow response simulation */
         stCoorIni = SrvB_EdgeRising_B(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_FRSTRUN_BP),&stat->CoorIniDne);
         if(stCoorIni)
         {
             SrvX_PT1SetState(&stat->rDesValGovFltPT1,msg->rDesVal);
         }
    msg->rDesVal = SrvX_PT1S16(msg->rDesVal, &stat->rDesValGovFltPT1, tiDesValGovFlt, Dt);

    /* Update the PT1 filtered value */
    *msg->rDesValFlt = msg->rDesVal;

    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP))
    {
		DELib_Snsr_Read(msg->RmpEngOffCal->numEngOffTSel_C, &Engtemp_Snsrinfo);		
		stHysEngTemp = SrvB_SwitchHystLR_S32_B( Engtemp_Snsrinfo.phyval,msg->RmpEngOffCal->tEngTLoThres_C, msg->RmpEngOffCal->tEngTHiThres_C, &stat->stEngTemp);					
        SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_ENGTEMPREACHED_BP, stHysEngTemp);
        SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_ENGTEMPDEFECT_BP, (!DSM_GetDscPermission(msg->FidEngTempDef)));
		
        SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_IINI_BP);
        SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DT1INI_BP);
        SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_FIDGOVON_BP, (!DSM_GetDscPermission(msg->govOn)));

        if (!(((msg->posGovCal->swtGovByp_C & 0x01) != FALSE)
                || (!DSM_GetDscPermission(msg->frzVal) && ((msg->posGovCal->swtGovByp_C & 0x02) != FALSE))))
        {

#if (COL_RLSFUNC_FEAT == 1)
            /*###################### RELEASE FUNCTION ############################*/
            if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_RLSFUNCACTV))
            {
                dirRlsFunc = ActrLib_RlsFunc(msg,
                        stat,
                        mp,
                        swtConf_C,
                        swtConf2_C,

                        DELibEEP,
                        Dt);
                msg2->dirRlsFunc = dirRlsFunc;
				msg2->rGovActrRls = stat->rGovActrRls;
            }
#endif

            if ((!SrvB_GetBit(swtConf_C, ACTR_SWTCONF_RLSFUNCACTV)) && (SrvB_GetBit(msg->stMon, DELIB_ELECACTR_STMON_GOVDVT_BP)))
            {
                stJamVlvOpnDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->jamVlvOpn)); /* getting status of Disable mask of DFC_ActrElecJamVlvOpn  */
                stJamVlvClsdDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->jamVlvClsd));/* getting status of Disable mask of DFC_ActrElecJamVlvClsd */
                if (((stJamVlvOpnDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) == 0)
                        && ((stJamVlvClsdDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) == 0)) /* checking JamVlv DFC's not disabled                      */
                {
                    SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP);
                }
            }

            /*###################### RELEASE FUNCTION END ############################*/

            /* no governor bypass */
            /* ***************************************************************************** */
            /*            Code for Actr_Governor                                           */
            /* ***************************************************************************** */
            if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOVPAR2CAL))
            {
                ActrLib_ParSelCtl(msg, stat, Dt);
            }

           


/******* Functionality to ramp the setpoint in a certain range ( PreDesVal function )******************************************/
/*###################### PREDESVAL FEAT ############################*/

#if(COL_PREDESVALRMP_FEAT == 1)
     if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PREDESVALRMP_BP))
     {
            /* Mul by 100 is to reduce losses in the Ramp function */
#ifndef __ASW_NAMES__
            RmpStrPre.SlopePos = SrvB_Mul_S32S32_S32(msg->DesValRmpPreCal->slpPos_C, 100);
            RmpStrPre.SlopeNeg = SrvB_Mul_S32S32_S32(msg->DesValRmpPreCal->slpNeg_C, 100);
#else
            RmpStrPre.Pos_C = SrvB_Mul_S32S32_S32(msg->DesValRmpPreCal->slpPos_C, 100);
            RmpStrPre.Neg_C = SrvB_Mul_S32S32_S32(msg->DesValRmpPreCal->slpNeg_C, 100);
#endif

     /******************* Condition for predesval ramp active *************************************/
            /* PreDesVal functionality can be disabled with Lo_C > Hi_C calibration */
            stPreDesValRmp = (bool)(msg->DesValRmpPreCal->rDesValThresHi_C > msg->DesValRmpPreCal->rDesValThresLo_C);

            /* PreDesVal functionality can be disabled if below positive or negative ramp slope calibration are have MAXSINT32 */
            stPreDesValRmp = (bool) ((stPreDesValRmp) && (((!(msg->DesValRmpPreCal->slpPos_C == 0x7fffffff)) && ((*msg->rGovDvtmsg) >= 0))
                                    || ((!(msg->DesValRmpPreCal->slpNeg_C == 0x7fffffff)) && ((*msg->rGovDvtmsg) <= 0))) );

            /* PreDesVal functionality can be disabled if below below conditions are false */
            stPreDesValRmp = (bool) ((stPreDesValRmp) && ((SrvB_GetBit(msg->DesValRmpPreCal->swtRmpActvSet_C, ACTR_STRMPCONDSET_SET_BP))
                                    || (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP)
                                            && SrvB_GetBit(msg->DesValRmpPreCal->swtRmpActvSet_C,
                                                    ACTR_STRMPCONDSET_CLEANVERIFY_BP))
                                    || (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP)
                                            && SrvB_GetBit(msg->DesValRmpPreCal->swtRmpActvSet_C,
                                                    ACTR_STRMPCONDSET_SOFTSHUTOFF_BP))));
     /******************* End of Condition for predesval ramp active *******************************/

            if(stPreDesValRmp == 1)
            { /* This functionality can be disabled with Lo_C > Hi_C calibration */

                /* RSFF Set logic */
                /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&&' or '||' has side effects.
                 This can be ignored */
                stRmpPreSet = SrvB_IntervalOpen_S32_B(
                        SrvB_Sub_S32S32_S16(msg->DesValRmpPreCal->rDesValThresLo_C, msg->DesValRmpPreCal->rDvt_C),
                        *msg->rActsignmsg,
                        SrvB_Add_S32S32_S16(msg->DesValRmpPreCal->rDesValThresHi_C, msg->DesValRmpPreCal->rDvt_C));

                stRmpPreSet = (bool)(SrvB_Abs_S32_S16(msg->duRawmsg) <= msg->DesValRmpPreCal->duRawMax_C)
                        && stRmpPreSet;
                /*  Set Logic is assigned to bits of stRmpCondSet   */
                if (stRmpPreSet)
                {
                    SrvB_SetBitU16(msg->stRmpCondSet, ACTR_STRMPCONDSET_SET_BP);
                }
                else
                {
                    SrvB_ClrBitU16(msg->stRmpCondSet, ACTR_STRMPCONDSET_SET_BP);
                }

                /*  Input set condition to the Ramp Function must also consider Clean and Verify status */
                if (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP) && stRmpPreSet)
                {
                    SrvB_SetBitU16(msg->stRmpCondSet, ACTR_STRMPCONDSET_CLEANVERIFY_BP);
                }
                else
                {
                    SrvB_ClrBitU16(msg->stRmpCondSet, ACTR_STRMPCONDSET_CLEANVERIFY_BP);
                }
                /*  Input set condition to the Ramp Function must also consider Soft ShutOff status */
                if (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP) && stRmpPreSet)
                {
                    SrvB_SetBitU16(msg->stRmpCondSet, ACTR_STRMPCONDSET_SOFTSHUTOFF_BP);
                }
                else
                {
                    SrvB_ClrBitU16(msg->stRmpCondSet, ACTR_STRMPCONDSET_SOFTSHUTOFF_BP);
                }
                /* RSFF Reset logic */

                stRmpPreRstHi = (bool)(msg->rDesVal > msg->DesValRmpPreCal->rDesValThresHi_C);

                stRmpPreRstHi = (bool)(
                        *msg->rActsignmsg
                                > SrvB_Sub_S32S32_S16(msg->DesValRmpPreCal->rDesValThresHi_C,
                                        msg->DesValRmpPreCal->rDvt_C)) && stRmpPreRstHi;

                stRmpPreRstHi = (bool)(SrvB_Abs_S32_S16(msg->duRawmsg) <= msg->DesValRmpPreCal->duRawMax_C)
                        && stRmpPreRstHi;

                stRmpPreRstLo = (bool)(msg->rDesVal < msg->DesValRmpPreCal->rDesValThresLo_C);

                stRmpPreRstLo = (bool)(
                        *msg->rActsignmsg
                                < SrvB_Add_S32S32_S16(msg->DesValRmpPreCal->rDesValThresLo_C,
                                        msg->DesValRmpPreCal->rDvt_C)) && stRmpPreRstLo;

                stRmpPreRstLo = (bool)(SrvB_Abs_S32_S16(msg->duRawmsg) <= msg->DesValRmpPreCal->duRawMax_C)
                        && stRmpPreRstLo;
                /*  Reset Logic is assigned to bits of stRmpCondRst */
                if (stRmpPreRstLo || stRmpPreRstHi)
                {
                    SrvB_SetBitU16(msg->stRmpCondRst, ACTR_STRMPCONDRST_RESET_BP);
                }
                else
                {
                    SrvB_ClrBitU16(msg->stRmpCondRst, ACTR_STRMPCONDRST_RESET_BP);
                }
                /*  Input set condition to the Ramp Function must also consider Clean and Verify status */
                if (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP) && (stRmpPreRstLo || stRmpPreRstHi))
                {
                    SrvB_SetBitU16(msg->stRmpCondRst, ACTR_STRMPCONDRST_CLEANVERIFY_BP);
                }
                else
                {
                    SrvB_ClrBitU16(msg->stRmpCondRst, ACTR_STRMPCONDRST_CLEANVERIFY_BP);
                }
                /*  Input set condition to the Ramp Function must also consider Soft ShutOff status */
                if (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP) && (stRmpPreRstLo || stRmpPreRstHi))
                {
                    SrvB_SetBitU16(msg->stRmpCondRst, ACTR_STRMPCONDRST_SOFTSHUTOFF_BP);
                }
                else
                {
                    SrvB_ClrBitU16(msg->stRmpCondRst, ACTR_STRMPCONDRST_SOFTSHUTOFF_BP);
                }
                /* The reset condition is activated based on swtRmpActvRst_C    */
                if ((msg->DesValRmpPreCal->swtRmpActvRst_C & (*msg->stRmpCondRst)) != 0)
                {
                    stRmpRst = 1;
                }
                else
                {
                    stRmpRst = 0;
                }
                /* The set condition is activated based on swtRmpActvSet_C  */
                if ((msg->DesValRmpPreCal->swtRmpActvSet_C & (*msg->stRmpCondSet)) != 0)
                {
                    stRmpSet = 1;
                }
                else
                {
                    stRmpSet = 0;
                }

                stat->stRmpPreFF = SrvB_RSFF(stRmpRst, stRmpSet, &stat->stRmpPreFF);
                /*  The Output of the FF is made available in stDesValRmpPreActv    */
                stDesValRmpPreActv = stat->stRmpPreFF;
                /*  The status of the PreDesVal Ramp function is made to reflect in a stMon3 bit    */
                if (stDesValRmpPreActv)
                {
                    SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DESVALRMPPRE_ACTV_BP);
                }
                else
                {
                    SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DESVALRMPPRE_ACTV_BP);
                }

                if (stDesValRmpPreActv)
                { /* Ramp function */
                    if (!(stat->stRmpPreFFOld))
                    {
                        SrvX_RampSetState(&stat->rPreGovRmpState, SrvB_Mul_S32S32_S32(*msg->rActsignmsg, 100));
                        SrvX_RampDirInit(&stat->RmpDirPre);
                    }
					/*This is to activate extended governor deviation monitoring time to prevent unnecessary setting of governor deviation DFCs*/
					SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP);

                    rDesValtmp = SrvB_RangeLimiter_S16((msg->rDesVal), msg->DesValRmpPreCal->rDesValThresLo_C,
                            msg->DesValRmpPreCal->rDesValThresHi_C);
                    rDesValtmp = SrvB_Mul_S32S32_S32(rDesValtmp, 100); /* Mul by 100 is to reduce losses in the Ramp function */

					/*This is to prevent sudden jumps during change in direction of Ramp*/
					if(rDesValtmp < stat->rDesValtmpOld)
					{
					stat->RmpDirPre = RAMP_FALLING;
					}
					else if(rDesValtmp > stat->rDesValtmpOld)
					{
					stat->RmpDirPre = RAMP_RISING;
					}
					else
					{
					;
					}

					stat->rPreGovDesVal = SrvX_Ramp(rDesValtmp, &stat->rPreGovRmpState, &stat->RmpDirPre, &RmpStrPre,
                            Dt);
                    stat->rPreGovDesVal = SrvB_Div_S32S32_S16(stat->rPreGovDesVal, 100);/* Remove the factor "100" multiplied until now */
					stat->rDesValtmpOld = rDesValtmp;
					mp->rDesValtmp_mp = SrvB_Div_S32S32_S16(rDesValtmp, 100);
                }
                else
                {
					
					SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP);

                    if (*msg->rActsignmsg
                            >= SrvB_Sub_S32S32_S16(msg->DesValRmpPreCal->rDesValThresHi_C, msg->DesValRmpPreCal->rDvt_C))
                    {
                        stat->rPreGovDesVal = SrvB_Max_S16(msg->rDesVal, msg->DesValRmpPreCal->rDesValThresHi_C);
                    }

                    if (*msg->rActsignmsg
                            <= SrvB_Add_S32S32_S16(msg->DesValRmpPreCal->rDesValThresLo_C, msg->DesValRmpPreCal->rDvt_C))
                    {
                        stat->rPreGovDesVal = SrvB_Min_S16(msg->rDesVal, msg->DesValRmpPreCal->rDesValThresLo_C);
                    }

                }

                stat->stRmpPreFFOld = stat->stRmpPreFF;

                mp->rPreGovDesVal_mp = (sint16) stat->rPreGovDesVal;
                mp->stRmpPreFFRstHi_mp = stRmpPreRstHi;
                mp->stRmpPreFFRstLo_mp = stRmpPreRstLo;

            }
            else
            { /* functionality disabled */
                mp->rPreGovDesVal_mp = msg->rDesVal;
                mp->stRmpPreFFRstHi_mp = FALSE;
                mp->stRmpPreFFRstLo_mp = FALSE;
                (*msg->stRmpCondRst) = 0;
                (*msg->stRmpCondSet) = 0;
				stat->rPreGovDesVal = msg->rDesVal;
				SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP);
				SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DESVALRMPPRE_ACTV_BP);
            }
	 }
	 else
	 {
	 	stat->rPreGovDesVal = msg->rDesVal;
	 }
#else
     stat->rPreGovDesVal = msg->rDesVal;
#endif     // end of #if(COL_PREDESVALRMP_FEAT == 1)

/******* End of Pre Functionality to ramp the setpoint in a certain range ( PreDesVal function )******************************************/

/************************** End of Pre Desired Value Ramp *****************************************************************/

/************************** Desired Value Ramp / End Stop Ramp ************************************************************/

            /******************************* Ramp Parameter setting *******************************/
            if (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_SCNDPARAMSET_ACTV_BP))
            {
                rActMin = msg->PosGovPar2Cal->rActMinShOff_C;
                rActMax = msg->PosGovPar2Cal->rActMaxShOff_C;
                rDesValMin = msg->PosGovPar2Cal->rDesValMinShOff_C;
                rDesValMax = msg->PosGovPar2Cal->rDesValMaxShOff_C;
                duRawMin = msg->PosGovPar2Cal->duRawMinShOff_C;
                duRawMax = msg->PosGovPar2Cal->duRawMaxShOff_C;
                msg2->rOutDMax = msg->PosGovPar2Cal->rOutDMaxShOff_C;
                SlpRmpPos = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->slpRmpPos_C, (RMP_NRM_FACT / RMP_NRM_FACT16));
                SlpRmpNeg = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->slpRmpNeg_C, (RMP_NRM_FACT / RMP_NRM_FACT16));
            }
            else
            {
                rActMin = msg->posGovCal->rActMin_C;
                rActMax = msg->posGovCal->rActMax_C;
                rDesValMin = msg->posGovCal->rDesValMin_C;
                rDesValMax = msg->posGovCal->rDesValMax_C;
                duRawMin = msg->posGovCal->duRawMin_C;
                duRawMax = msg->posGovCal->duRawMax_C;
                msg2->rOutDMax = msg->posGovCal->rOutDMax_C;
                SlpRmpPos = SrvB_Mul_S32S32_S32(msg->posGovCal->slpRmpPos_C, (RMP_NRM_FACT / RMP_NRM_FACT16));
                SlpRmpNeg = SrvB_Mul_S32S32_S32(msg->posGovCal->slpRmpNeg_C, (RMP_NRM_FACT / RMP_NRM_FACT16));
            }

                if ((ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT)
#if(COL_ETCACTROFSLRN_FEAT == 1)
                ||(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTROFSLRNACTV_BP) &&
                        SrvB_GetBit(msg->stTstrOfsLrn , ACTR_ETCOFSLRNACTV_BP))
#endif
                )
                {
                    rActMin = msg->posGovCal->rActMinLrnATS_C;
                    rActMax = msg->posGovCal->rActMaxLrnATS_C;
                    rDesValMin = msg->posGovCal->rDesValMinLrnATS_C;
                    rDesValMax = msg->posGovCal->rDesValMaxLrnATS_C;
                    SlpRmpPos = (msg->posGovCal->slpRmpPosLrnATS_C != 0x7fff)?(SrvB_Mul_S32S32_S32(msg->posGovCal->slpRmpPosLrnATS_C,(RMP_NRM_FACT / RMP_NRM_FACT16))):(SlpRmpPos);
                    SlpRmpNeg = (msg->posGovCal->slpRmpNegLrnATS_C != 0x7fff)?(SrvB_Mul_S32S32_S32(msg->posGovCal->slpRmpNegLrnATS_C,(RMP_NRM_FACT / RMP_NRM_FACT16))):(SlpRmpNeg);
                }
            

            /* Initialization of Ramp Slope Values */
            SrvX_RampSetSlope(&RmpStr, SlpRmpPos, SlpRmpNeg);
            /*********************************************************************************/
            /******************************* Setpoint limitation *****************************/
            /*********************************************************************************/
			
            /* setpoint from the ramp function */
			if(rDesValMin > rDesValMax)
			{
			 rGovDesVal = SrvB_RangeLimiter_S16((sint16) stat->rPreGovDesVal, rDesValMax,rDesValMin);
            }
			else
			{
            rGovDesVal = SrvB_RangeLimiter_S16((sint16) stat->rPreGovDesVal, rDesValMin, rDesValMax);
			}
			
			
			/*********************************************************************************/
            /*              Condition check for initialization of governor                   */
            /*********************************************************************************/
            if ((((SrvB_Abs_S32_S16(*msg->rGovDvtmsg) < msg->posGovCal->rGovDvtThresGovOn_C) && (SrvB_Abs_S32_S16(*msg->drDesValFlt) <=  msg->posGovCal->drDesValFltThresGovOn_C))
                    || (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKPLS_BP)))
#if(COL_ETCACTRTST_FEAT == 1)
            ||(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                    SrvB_GetBit(msg->stTst , ACTR_PSTSTACTV_BP))
#endif
            )
            {
                SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_TEMPGOVOFF_BP);
            }
            else if (ATS_GetStatus(msg->dtyCyc_o_p_Ats) == ATS_ST_ACT)
            {
                SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_TEMPGOVOFF_BP);
            }
            else
            {
                SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_TEMPGOVOFF_BP);
            }

            StRSClsOld = stat->StRSCls;
            StRSOpnOld = stat->StRSOpn;
            stCldRmpOld = stat->stCldRmp;
            /*
             ********************************************************************
             * Cold start detection
             ********************************************************************
             */
            if (!DSM_GetDscPermission(msg->cldstrt))
            {
                if ((SrvB_Abs_S32_S16(msg->duRawmsg) > msg->posGovCal->duCldMov_C)
                        && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_COLDSTRTRAMPON_BP)))
                {
                    stat->stCldRmp = TRUE;
                }
            }

            /* ################################################################ */
            /* #### Desired value calculation - Block  DesValRamp          #### */
            /* ################################################################ */
            /* RS Flip-Flop_CLOSE Switching logic */
            if (stat->rPreGovDesVal <= rDesValMax)
            {
                stat->StRSCls = FALSE;
            }
            else if ((*msg->rActsignmsg > rActMax) && (msg->duRawmsg < duRawMax) && (stat->rPreGovDesVal > rDesValMax))
            {
                stat->StRSCls = TRUE;
            }
            else
            {
                ;
            }

            /* RS Flip-Flop_OPEN Switching logic */
            if (stat->rPreGovDesVal >= rDesValMin)
            {
                stat->StRSOpn = FALSE;
            }
            else if ((*msg->rActsignmsg < rActMin) && (msg->duRawmsg > duRawMin) && (stat->rPreGovDesVal < rDesValMin))
            {
                stat->StRSOpn = TRUE;
            }
            else
            {
                ;
            }

            stRmpActvOld = SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_STRMPACTV_BP);
			
			if (stRmpActvOld && 
			    ((stat->StRSCls && (stat->rPreGovDesVal < stat->rPreGovDesValOld)&&(*msg->rGovDesVal >= stat->rPreGovDesVal))
				||(stat->StRSOpn && (stat->rPreGovDesVal > stat->rPreGovDesValOld)&&(*msg->rGovDesVal <= stat->rPreGovDesVal))) &&
				(rDesValMax > rDesValMin) /*To enable ramp to ramp in both directions incase min and max ranges are inverted*/
				)
			{
				SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_STRMPACTV_BP);
			}			
            /* Updation of Mechanical Stop Driving Active status */
            else if ((!StRSOpnOld && stat->StRSOpn && (stat->rPreGovDesVal <= *msg->rActsignmsg))
                    || (!StRSClsOld && stat->StRSCls && (stat->rPreGovDesVal >= *msg->rActsignmsg))
                    || (stat->StRSOpn && (stat->rPreGovDesVal < stat->rPreGovDesValOld))
                    || (stat->StRSCls && (stat->rPreGovDesVal > stat->rPreGovDesValOld)) || (!stCldRmpOld && stat->stCldRmp))
            {
                /* Setting the respective bit in Actr_stMon - Mechanical Driving Active Status */
                SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_STRMPACTV_BP);
            }			
			else
			{
				;
			}
				if((ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT) && SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_STRMPACTV_BP))
				{
				  SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP);
				}

            if (!stRmpActvOld && SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_STRMPACTV_BP))
            {
				RampIni = *msg->rGovDesVal;
				if(!StRSClsOld && stat->StRSCls)
				{
					RampIni = rDesValMax;
				}					
				else if(!StRSOpnOld && stat->StRSOpn)
				{
					RampIni = rDesValMin;	
				}
				else
				{
					;
				}
								
                if (((stat->StRSCls && ((*msg->rActsignmsg < RampIni)||(*msg->rActsignmsg > stat->rPreGovDesVal)))
                || (stat->StRSOpn && ((*msg->rActsignmsg > RampIni)||(*msg->rActsignmsg < stat->rPreGovDesVal)))) && (!stat->stCldRmp))
                {
                    SrvX_RampSetState(&stat->rRmpDesVal, RampIni);
                }
                else
                {
                    SrvX_RampSetState(&stat->rRmpDesVal, *msg->rActsignmsg);
                }
            }

            if (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_STRMPACTV_BP))
            {
                SrvX_RampDirInit(&RmpDir);
				rGovDesVal = (sint16) SrvX_Ramp(stat->rPreGovDesVal, &stat->rRmpDesVal, &RmpDir, &RmpStr, Dt);
			}
            else
            {
                if (stat->StRSCls || stat->StRSOpn)
                {
                rGovDesVal = (sint16) stat->rPreGovDesVal;
                }
            }
#if (DELIB_RQONE00425596_SC == 1)
            EngOffPrmActvOld = SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_ENGOFFPARAMACTV_BP);
#endif
            if ( (msg->RmpEngOffCal->slpRmpEngOff_C != 0x7fff)                                                 &&
                 (msg->CoEng_st_loc != COENG_RUNNING)                                                       &&
                 (msg->CoEng_st_loc != COENG_CRANKING)                                                      &&
                 ((!msg->T15_st_loc) || (SrvB_GetBit(msg->RmpEngOffCal->stRmpEngOff_C , ACTR_ENGOFFRAMPACTVALWAYS_BP)))  &&
                 (!SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_ENGTEMPREACHED_BP))                                  &&
                 (!SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_ENGTEMPDEFECT_BP))
               )
            {
               SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_ENGOFFPARAMACTV_BP);
               /*This is to activate extended governor deviation monitoring time to prevent unnecessary setting of governor deviation DFCs*/
               SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP);

               if ((stat->rGovDesValOld2 == PRC_200)
/* check rising edge of DELIB_ELECACTR_STMON2_ENGOFFPARAMACTV_BP */
#if (DELIB_RQONE00425596_SC == 1)
                   || ((EngOffPrmActvOld == FALSE) && (msg->flgEnaReiniRmpEngOff_C != FALSE))
#endif
                   )
               {
                   stat->rGovDesValOld2 = rGovDesVal = *msg->rActmsg;
               }
               else
               {
                  rGovDesValDiff = SrvB_Abs_S32_S16(SrvB_Sub_S32S32_S16(rGovDesVal, stat->rGovDesValOld2));

                  if(rGovDesVal > stat->rGovDesValOld2)
                  {
                     rGovDesVal = stat->rGovDesValOld2 + SrvB_Min_S16(rGovDesValDiff, ((msg->RmpEngOffCal->slpRmpEngOff_C)/(sint16)(1000000/Dt)));
                  }
                  if(rGovDesVal < stat->rGovDesValOld2)
                  {
                     rGovDesVal = stat->rGovDesValOld2 - SrvB_Min_S16(rGovDesValDiff, ((msg->RmpEngOffCal->slpRmpEngOff_C)/(sint16)(1000000/Dt)));
                  }
               }
            }
            else
            {
               SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_ENGOFFPARAMACTV_BP);
			   SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP);
            }
            /* MISRA RULE 9.1 VIOLATION: RmpDir is initialsed using SrvX_RampDirInit(&RmpDir) */
            if (((stat->rPreGovDesVal != stat->rPreGovDesValOld)
                    && (((stat->StRSOpn && (stat->rPreGovDesVal > *msg->rActsignmsg))
                            || (stat->StRSCls && (stat->rPreGovDesVal < *msg->rActsignmsg)))
							&& (rDesValMax > rDesValMin) /*To enable ramp to ramp in both directions incase min and max ranges are inverted*/
						))
                    || (!stat->StRSOpn && !stat->StRSCls && !stat->stCldRmp) || (RmpDir == RAMP_END))
            {
                SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_STRMPACTV_BP);
				if(ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT)
				{
				 SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP);
				}
            }
            /* MISRA RULE 9.1 VIOLATION: RmpDir is initialsed using SrvX_RampDirInit(&RmpDir) */
            /* Reset the F/F if target is reached - Cold start detection*/
            if (stat->stCldRmp && (RmpDir == RAMP_END))
            {
                stat->stCldRmp = FALSE;
            }
			if(cal->swtrGovDesVal_C == 1)
			{
			*msg->drDesVal = ActrLib_Gradient(rGovDesVal, stat->rGovDesValOld, (Dt*10)); /* Multiplied by 10 to cancel the resolution */
			}
			else
			{
			*msg->drDesVal = ActrLib_Gradient(*msg->rDesValFlt, stat->rDesValFltOld, (Dt*10)); /* Multiplied by 10 to cancel the resolution */
			}
			*msg->drDesValFlt = SrvX_PT1S16(*msg->drDesVal, &stat->drDesValFltPT1, cal->tidrDesValFlt_C, Dt);
			stat->rDesValFltOld = *msg->rDesValFlt;
			stat->rPreGovDesValOld = (sint16) stat->rPreGovDesVal;
            stat->rDesValOld = msg->rDesVal;

            /*************************************************************************************************/
            /********************************* LMS/UMS Detection FlipFlops ***********************************/
            stClsdOpnOld = SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP) || SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP);
            stMechBndOld = SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MAXMECHBND_SUSPECT_BP)
                    || SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MINMECHBND_SUSPECT_BP);

            if ((rGovDesVal > msg->posGovCal->rGovDesValMax_C) && (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_NOMOVEDET_BP)))
            {
                SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MAXMECHBND_SUSPECT_BP);
            }
            
                if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP)
                        || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)
                        || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
                {
                    trqMot = SrvX_IpoCurveS16(*msg->rActrmsg, msg->trqMot_CUR);
                    facGear = SrvX_IpoCurveS16(msg->uRawmsg, msg->facGear_CUR);
                    *msg->trqActrmsg = SrvB_MulDiv16(trqMot, facGear, 100);
                    mp->trqMot_mp = trqMot;
                    mp->facGear_mp = facGear;
                }
            
				#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
					if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP))
					{
						sttrqActrMaxThres = (bool)(*msg->trqActrmsg >= SrvX_IpoCurveS16(*(msg->tArmtr),msg->trqActrThresMax_CUR));
						sttrqActrMinThres = (bool)(*msg->trqActrmsg <= SrvX_IpoCurveS16(*(msg->tArmtr),msg->trqActrThresMin_CUR));
					}
					else
					{
						sttrqActrMaxThres = (bool)(*msg->trqActrmsg >= msg->posGovCal->trqActrThresMax_C);
						sttrqActrMinThres = (bool)(*msg->trqActrmsg <= msg->posGovCal->trqActrThresMin_C);
					}
				#else
						sttrqActrMaxThres = (bool)(*msg->trqActrmsg >= msg->posGovCal->trqActrThresMax_C);
						sttrqActrMinThres = (bool)(*msg->trqActrmsg <= msg->posGovCal->trqActrThresMin_C);
				#endif
			
            /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
            stTrnOnDly = (bool) SrvX_TrnOnDly(
                    (sttrqActrMaxThres 
                            && (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MAXMECHBND_SUSPECT_BP))), &stat->tmrDebClsd,
                    SrvB_Mul_S32S32_S32((sint32) msg->posGovCal->tiDebMaxMechBnd_C, TIME_DEB_10MS), Dt);
            if (stTrnOnDly)
            {
                if (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP))
                {
                    SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP);
                }
                else
                {
                    SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP);
                }
            }

            if ((rGovDesVal < msg->posGovCal->rGovDesValMin_C) && (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_NOMOVEDET_BP)))
            {
                SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MINMECHBND_SUSPECT_BP);
            }

            /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
            stTrnOnDly = (bool) SrvX_TrnOnDly(
                    (sttrqActrMinThres
                            && (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MINMECHBND_SUSPECT_BP))), &stat->tmrDebOpn,
                    SrvB_Mul_S32S32_S32((sint32) msg->posGovCal->tiDebMinMechBnd_C, TIME_DEB_10MS), Dt);

            if (stTrnOnDly)
            {
                if (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP))
                {
                    SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP);
                }
                else
                {
                    SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP);
                }
            }

            if (!SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_NOMOVEDET_BP)
                    || SrvB_IntervalClosed_S32_B(cal->rCtlRngMin_C, rGovDesVal, cal->rCtlRngMax_C)) /* BEEHR */
            {
                SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP);
                SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP);
                SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MAXMECHBND_SUSPECT_BP);
                SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MINMECHBND_SUSPECT_BP);
            }

            stClsdOpnAct = (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP) || SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP));
            stMechBndAct = (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MAXMECHBND_SUSPECT_BP)
                    || SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_MINMECHBND_SUSPECT_BP));

            if (!stClsdOpnOld && stClsdOpnAct)
            {
                DELibEEP->numReaMechBnd_u32++;
            }

            if (SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_RESETLRN_BP))
            {
                DELibEEP->numReaMechBnd_u32 = 0;
            }
            /***************************************************************************************************/

            rGovDvt = SrvB_Sub_S32S32_S16(rGovDesVal, *msg->rActsignmsg);

			stDesValDir = SrvB_SwitchHystLR_S32_B(*msg->drDesValFlt,
												msg->posGovCal->drDesValDwn_C,
												msg->posGovCal->drDesValUp_C,
												&stat->stHysDesVal);
			stGovDvtDir = SrvB_SwitchHystLR_S32_B(*msg->rGovDvtmsg,
												msg->posGovCal->rGovDvtDwn_C,
												msg->posGovCal->rGovDvtUp_C,
												&stat->stHysGovDvt);
			stDir = stDesValDir && stGovDvtDir;
			SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DIRDETN_BP, stDir);
            /***************************** governor parameter adaptation ***************************************/
            /***************************************************************************************************/
            tiGovDT1 = SrvB_Mul_S32S32_S32(msg->posGovCal->tiGovDT1_C, TWO_POW_TIMEDELAY_S_2_NRM);
			
#if(COL_PDSBCCOMP_FEAT == 1)
           if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP))
           {
			if(!DSM_GetDscPermission(msg->FId_pDsbcInvld))
			{
				SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP);
			}
			else
			{	
				SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP);
			}
           }
#endif
			
#if (COL_POSGOVPARACUR_FEAT == 1)
            if( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOVPARACUR_BP))
            {
			
                /***************************************************************************************************/
                /*       I, P and D parameter adaption depending from Governor deviation                           */
                /***************************************************************************************************/
                
				if(SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP))
				{
					/* kp from curve depending of governor deviation */
					Kp = SrvB_Mul_S32S32_S32(SrvX_IpoCurveS16(rGovDvt, msg->Kp_CUR),TWO_POW_KP_1_NRM);
					/* ki from curve depending of governor deviation */
					Ki = SrvB_Mul_S32S32_S32(SrvX_IpoCurveS16(rGovDvt, msg->Ki_CUR),TWO_POW_KI_1_NRM);
					/* kd from curve depending of governor deviation */
					Kd = SrvB_Mul_S32S32_S32(SrvX_IpoCurveS16(rGovDvt, msg->Kd_CUR),TWO_POW_KD_1_NRM);
				}
				else
				{			
					/* kp from curve depending of governor deviation */
					Kp = SrvB_Mul_S32S32_S32(SrvX_IpoMapS16S16(rGovDvt, msg->xVal, msg->Kp_MAP),TWO_POW_KP_1_NRM);
					/* ki from curve depending of governor deviation */
					Ki = SrvB_Mul_S32S32_S32(SrvX_IpoMapS16S16(rGovDvt, msg->xVal, msg->Ki_MAP),TWO_POW_KI_1_NRM);
					/* kd from curve depending of governor deviation */
					Kd = SrvB_Mul_S32S32_S32(SrvX_IpoMapS16S16(rGovDvt, msg->xVal, msg->Kd_MAP),TWO_POW_KD_1_NRM);
				}
                //To be implemented once codesyntax is released from codesyntax team
                /*Kd = SrvX_IpoMap_S16S16_S32(rGovDvt,msg->xVal,
                 msg->Kd_MAP[0],
                 msg->Kd_MAP[1],
                 &(msg->Kd_MAP[2]),
                 &(msg->Kd_MAP[2+msg->Kd_MAP[0]]),
                 &(msg->Kd_MAP[2+msg->Kd_MAP[0]+msg->Kd_MAP[1]]));
                 Kd = SrvB_Mul_S32S32_S32(Kd,TWO_POW_KD_1_NRM);*/
				msg->rGovIn[ACTR_GOVIN_RDESVAL] = msg->rDesVal;
				msg->rGovIn[ACTR_GOVIN_RGOVDESVAL] = *msg->rGovDesVal;
				msg->rGovIn[ACTR_GOVIN_RACT] = *msg->rActmsg;
				switch(msg->posGovCal->numGainCorrCurIn_C)
			    {
					case 		ACTR_GOVIN_RDESVAL 	 	:  *msg->rCurIn = msg->rGovIn[ACTR_GOVIN_RDESVAL];
															break;
					case 		ACTR_GOVIN_RGOVDESVAL 	:  *msg->rCurIn = msg->rGovIn[ACTR_GOVIN_RGOVDESVAL];
															break;
					case 		ACTR_GOVIN_RACT		 	:  *msg->rCurIn = msg->rGovIn[ACTR_GOVIN_RACT];
															break;
					default						 		:  *msg->rCurIn = msg->rGovIn[ACTR_GOVIN_RACT];
															break;
			    }
                /* weighting factor for Kp */
				if(SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DIRDETN_BP))
			    {
					facKPID = (sint32)SrvX_IpoCurveS16(*msg->rCurIn, msg->facKpUp_CUR);
				}
				else
				{
					facKPID = (sint32)SrvX_IpoCurveS16(*msg->rCurIn, msg->facKpDwn_CUR);
				}
				mp->facKp_mp = (sint16)facKPID;
                //facKPID = (sint32)SrvX_IpoCurveS16(*msg->rActsignmsg, msg->facKp_CUR);
                /* Kp = Kp * facKPID */
                Kp = SrvB_MulShRight_S32S32_S32(Kp, facKPID, FACT_NRM_EXP);
                /* weighting factor for Kp */
#if(COL_PDSBCCOMP_FEAT == 1)
                if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP))
                {
                    facKPID = (sint32)SrvX_IpoCurveS16(msg->dpDsbcmsg, msg->facKp2_CUR);
					if(SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP))
					{
						facKPID = 1;
					}
                    /* Kp = Kp * facKPID */
                    Kp = SrvB_MulDiv_S32S32S32_S32(Kp,facKPID,FACT100_RES_REV);
                }
#endif

                /* weighting factor for Ki */
				if(SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DIRDETN_BP))
				{
					facKPID = (sint32)SrvX_IpoCurveS16(*msg->rCurIn, msg->facKiUp_CUR);
				}
				else
				{
					facKPID = (sint32)SrvX_IpoCurveS16(*msg->rCurIn, msg->facKiDwn_CUR);
				}
				mp->facKi_mp = (sint16)facKPID;
                //facKPID = (sint32)SrvX_IpoCurveS16(*msg->rActsignmsg, msg->facKi_CUR);
                /* Ki = Ki * facKPID */
                Ki = SrvB_MulShRight_S32S32_S32(Ki, facKPID, FACT_NRM_EXP);

                /* weighting factor for Kd */
				if(SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DIRDETN_BP))
				{
					facKPID = (sint32)SrvX_IpoCurveS16(*msg->rCurIn, msg->facKdUp_CUR);
				}
				else
				{
					facKPID = (sint32)SrvX_IpoCurveS16(*msg->rCurIn, msg->facKdDwn_CUR);
				}
				mp->facKd_mp = (sint16)facKPID;
                //facKPID = (sint32)SrvX_IpoCurveS16(*msg->rActsignmsg, msg->facKd_CUR);
                /* Kd = Kd * facKPID */
                Kd = SrvB_MulShRight_S32S32_S32(Kd, facKPID, FACT_NRM_EXP);
            }
#endif

            if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOVPAR1CAL)
                    || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOVPAR2CAL))
            {
                if (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_SCNDPARAMSET_ACTV_BP))
                {
                    SmlSigNegPKp = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->SmlSigNegPKpShOff_C, TWO_POW_KP_1_NRM);
                    SmlSigPosPKp = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->SmlSigPosPKpShOff_C, TWO_POW_KP_1_NRM);
                    SmlSigNegIKi = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->SmlSigNegIKiShOff_C, TWO_POW_KI_1_NRM);
                    SmlSigPosIKi = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->SmlSigPosIKiShOff_C, TWO_POW_KI_1_NRM);
                    KiPos = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->IKiPosShOff_C, TWO_POW_KI_1_NRM);
                    KiNeg = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->IKiNegShOff_C, TWO_POW_KI_1_NRM);
                    rPIDWinPos = msg->PosGovPar2Cal->rPIDWinPosShOff_C;
                    rPIDWinNeg = msg->PosGovPar2Cal->rPIDWinNegShOff_C;
                    PKpPos = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->PKpPosShOff_C, TWO_POW_KP_1_NRM);
                    PKpNeg = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->PKpNegShOff_C, TWO_POW_KP_1_NRM);
                    DKdPos = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->DKdPosShOff_C, TWO_POW_KD_1_NRM);
                    DKdNeg = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->DKdNegShOff_C, TWO_POW_KD_1_NRM);
                    tiGovDT1 = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->tiGovDT1ShOff_C, TWO_POW_TIMEDELAY_S_2_NRM);
                    SmlSigPosDKd = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->SmlSigPosDKdShOff_C, TWO_POW_KD_1_NRM);
                    SmlSigNegDKd = SrvB_Mul_S32S32_S32(msg->PosGovPar2Cal->SmlSigNegDKdShOff_C, TWO_POW_KD_1_NRM);
                    rGovDvtThres = msg->PosGovPar2Cal->rGovDvtThresShOff_C;
                }
                else
                {
                    SmlSigNegPKp = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->SmlSigNegPKp_C, TWO_POW_KP_1_NRM);
                    SmlSigPosPKp = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->SmlSigPosPKp_C, TWO_POW_KP_1_NRM);
                    SmlSigNegIKi = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->SmlSigNegIKi_C, TWO_POW_KI_1_NRM);
                    SmlSigPosIKi = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->SmlSigPosIKi_C, TWO_POW_KI_1_NRM);
                    KiPos = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->IKiPos_C, TWO_POW_KI_1_NRM);
                    KiNeg = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->IKiNeg_C, TWO_POW_KI_1_NRM);
                    rPIDWinPos = msg->PosGovPar1Cal->rPIDWinPos_C;
                    rPIDWinNeg = msg->PosGovPar1Cal->rPIDWinNeg_C;
                    PKpPos = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->PKpPos_C, TWO_POW_KP_1_NRM);
                    PKpNeg = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->PKpNeg_C, TWO_POW_KP_1_NRM);
                    DKdPos = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->DKdPos_C, TWO_POW_KD_1_NRM);
                    DKdNeg = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->DKdNeg_C, TWO_POW_KD_1_NRM);
                    SmlSigPosDKd = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->SmlSigPosDKd_C, TWO_POW_KD_1_NRM);
                    SmlSigNegDKd = SrvB_Mul_S32S32_S32(msg->PosGovPar1Cal->SmlSigNegDKd_C, TWO_POW_KD_1_NRM);
                    rGovDvtThres = msg->PosGovPar1Cal->rGovDvtThres_C;
                }

                if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOVPAR1CAL)
                        || SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_SCNDPARAMSET_ACTV_BP))
                {
                    /***************************************************************************************************/
                    /*       I, P and D parameter adaption depending on various conditions of Governor deviation       */
                    /*                            and relative position of actuator valve.                             */
                    /***************************************************************************************************/
                    if (rGovDvt >= 0)
                    /* deviation greater than zero?? */
                    {
                        /* amplification factors for positive small signals */
                        Kp = SmlSigPosPKp;
                        /* amplification factors for positive small signals */
                        Ki = SmlSigPosIKi;
                    }
                    else
                    /* deviation less than zero?? */
                    {
                        /* amplification factors for negative small signals */
                        Kp = SmlSigNegPKp;
                        /* amplification factors for negative small signals */
                        Ki = SmlSigNegIKi;
                    }

                    if (rGovDvt < rPIDWinNeg)
                    /* deviation less than negative window border ?? */
                    {
                        /* D amplification factor for negative large signal */
                        Kd = DKdNeg;
                    }
                    else if (rGovDvt > rPIDWinPos)
                    /* deviation greater than positive window border ?? */
                    {
                        /* D amplification factor for positive large signal */
                        Kd = DKdPos;
                    }
                    else if ((SrvB_Abs_S32_S16(rGovDvt)) < rGovDvtThres)
                    /* absolute of deviation less than the threshold?? */
                    {
                        /* D amplification factor is zero */
                        Kd = 0;
                    }
                    else if (rGovDvt >= 0)
                    /* deviation greater than zero?? */
                    {
                        /* D amplification factor for positive small signal */
                        Kd = SmlSigPosDKd;
                    }
                    else
                    /* deviation less than zero?? */
                    {
                        /* D amplification factor for negative small signal */
                        Kd = SmlSigNegDKd;
                    }
                }
            }

            /* Set parameters for P controller */
            SrvX_PWinSetKp(&msg2->PParam, Kp, PKpPos, PKpNeg);
            SrvX_PWinSetWin(&msg2->PParam, rPIDWinPos, rPIDWinNeg);

            /* Set paramters for I controller */
            SrvX_IWinSetKi(&msg2->IParam, Ki, KiPos, KiNeg);
            SrvX_IWinSetWin(&msg2->IParam, rPIDWinPos, rPIDWinNeg);

            /* Set the Paramters for D controller */
            SrvX_DT1SetParam(&msg2->DParam, tiGovDT1, Kd);
            /***************************************************************************************************/
            /***************************************************************************************************/

            /*************************************************************************/
            /******************** limitation for rGovActr ****************************/
            /*************************************************************************/
            /* limitation for rGovActr */
            if ((SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP) || SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP))
                    && (SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_OFSLRNAVL_BP)) && (!SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_LRNEND_BP)))
            {
                if (SrvB_GetBit(msg->stExtDemmsg, ACTR_STEXTDEM_ZERO_BP)
                        && (!(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_TEMPACT_BP))))
                {
                    #if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
					if ((SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP)
                        || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)|| SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP)))
						{
						rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C, SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMaxLrn_CUR), (sint32)FACT100_RES_REV));
						rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C), SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMinLrn_CUR), (sint32)FACT100_RES_REV));
						}
					else
					{
						rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C, msg->posGovCal->rGovMaxLrn_C);
						rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C), msg->posGovCal->rGovMinLrn_C);
					}
					#else
						rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C, msg->posGovCal->rGovMaxLrn_C);
						rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C), msg->posGovCal->rGovMinLrn_C);
					#endif
                }
                else
                {
                    #if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
					if ((SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP)
                        || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)|| SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP)))
					{
						rGovLimMax = SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMaxLrn_CUR),(sint32)FACT100_RES_REV);
						rGovLimMin = SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMinLrn_CUR),(sint32)FACT100_RES_REV);
					}
					else
					{
						rGovLimMax = msg->posGovCal->rGovMaxLrn_C;
						rGovLimMin = msg->posGovCal->rGovMinLrn_C;
					}
					#else
						rGovLimMax = msg->posGovCal->rGovMaxLrn_C;
						rGovLimMin = msg->posGovCal->rGovMinLrn_C;
					#endif
                }
            }
            else if (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP) || SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP))
            {
                if (SrvB_GetBit(msg->stExtDemmsg, ACTR_STEXTDEM_ZERO_BP)
                        && (!(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_TEMPACT_BP))))
                {
					#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
					if ((SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP)
                        || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)|| SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP)))
					{
						#if(COL_PDSBCCOMP_FEAT == 1)
						if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP)&& !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP) )
						{
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C,  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoMapS16S16(*(msg->tArmtr), msg->pDsbcmsg, msg->rGovMaxMechBnd_MAP),(sint32)FACT100_RES_REV));
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C),  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoMapS16S16(*(msg->tArmtr), msg->pDsbcmsg,msg->rGovMinMechBnd_MAP),(sint32)FACT100_RES_REV));
						}
						else
						{
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C,  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMaxMechBnd_CUR),(sint32)FACT100_RES_REV));
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C),  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMinMechBnd_CUR),(sint32)FACT100_RES_REV));
						}
						#else
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C,  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMaxMechBnd_CUR),(sint32)FACT100_RES_REV));
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C),  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMinMechBnd_CUR),(sint32)FACT100_RES_REV));
						#endif	
					}
					else
					{
						#if(COL_PDSBCCOMP_FEAT == 1)
						if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP)&& !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP) )
						{
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C,  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMaxMechBnd_CUR),(sint32)FACT100_RES_REV));
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C),  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMinMechBnd_CUR),(sint32)FACT100_RES_REV));
						}
						else
						{
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C, msg->posGovCal->rGovMaxMechBnd_C);
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C), msg->posGovCal->rGovMinMechBnd_C);						
						}
						#else
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C, msg->posGovCal->rGovMaxMechBnd_C);
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C), msg->posGovCal->rGovMinMechBnd_C);
						#endif
					}
					#else
						#if(COL_PDSBCCOMP_FEAT == 1)
						if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP)&& !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP) )
						{
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C,  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMaxMechBnd_CUR),(sint32)FACT100_RES_REV));
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C),  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMinMechBnd_CUR),(sint32)FACT100_RES_REV));
						}
						else
						{
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C, msg->posGovCal->rGovMaxMechBnd_C);
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C), msg->posGovCal->rGovMinMechBnd_C);						
						}
						#else
							rGovLimMax = SrvB_Min_S16(msg->posGovCal->rGovMaxExtDem_C, msg->posGovCal->rGovMaxMechBnd_C);
							rGovLimMin = SrvB_Max_S16((-msg->posGovCal->rGovMaxExtDem_C), msg->posGovCal->rGovMinMechBnd_C);
						#endif
					#endif
                }
                else
                {
					#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
					if ((SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP)) && (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP)
                        || SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP)|| SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP)))
					{
						#if(COL_PDSBCCOMP_FEAT == 1)
						if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP)&& !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP) )
						{
							rGovLimMax =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoMapS16S16(*(msg->tArmtr), msg->pDsbcmsg, msg->rGovMaxMechBnd_MAP), (sint32)FACT100_RES_REV);
							rGovLimMin =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoMapS16S16(*(msg->tArmtr), msg->pDsbcmsg, msg->rGovMinMechBnd_MAP), (sint32)FACT100_RES_REV);
						}
						else
						{
							rGovLimMax =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMaxMechBnd_CUR), (sint32)FACT100_RES_REV);
							rGovLimMin =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMinMechBnd_CUR), (sint32)FACT100_RES_REV);
						}
						#else
							rGovLimMax =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMaxMechBnd_CUR), (sint32)FACT100_RES_REV);
							rGovLimMin =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(*(msg->tArmtr),msg->rGovMinMechBnd_CUR), (sint32)FACT100_RES_REV);
						#endif
					}
					else
					{
						#if(COL_PDSBCCOMP_FEAT == 1)
						if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP)&& !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP) )
						{
							rGovLimMax =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMaxMechBnd_CUR), (sint32)FACT100_RES_REV);
							rGovLimMin =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMinMechBnd_CUR), (sint32)FACT100_RES_REV);
						}
						else
						{
							rGovLimMax = msg->posGovCal->rGovMaxMechBnd_C;
							rGovLimMin = msg->posGovCal->rGovMinMechBnd_C;
						}
						#else
							rGovLimMax = msg->posGovCal->rGovMaxMechBnd_C;
							rGovLimMin = msg->posGovCal->rGovMinMechBnd_C;
						#endif	
					}
					#else
						#if(COL_PDSBCCOMP_FEAT == 1)
						if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP)&& !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP) )
						{
							rGovLimMax =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMaxMechBnd_CUR), (sint32)FACT100_RES_REV);
							rGovLimMin =  SrvB_MulDiv16((sint32)facGear,(sint32)SrvX_IpoCurveS16(msg->pDsbcmsg,msg->rGovMinMechBnd_CUR), (sint32)FACT100_RES_REV);
						}
						else
						{
							rGovLimMax = msg->posGovCal->rGovMaxMechBnd_C;
							rGovLimMin = msg->posGovCal->rGovMinMechBnd_C;
						}
						#else
							rGovLimMax = msg->posGovCal->rGovMaxMechBnd_C;
							rGovLimMin = msg->posGovCal->rGovMinMechBnd_C;
						#endif
					#endif
				}
            }
            else
            {
                rGovLimMax = msg->posGovCal->rGovMax_C;
                rGovLimMin = msg->posGovCal->rGovMin_C;
            }
            /**************************************************************************/
            /********************** Limitation of iEff ********************************/
            /**************************************************************************/
            if (!SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_RLSACT_BP))
            {
                rAbsActr = SrvB_Abs_S32_S16(*msg->rActrmsg);

                /* Effective current flowing through Actr */
                iEff = SrvX_IpoCurveS16(rAbsActr, msg->iEff_CUR);

                /* Selection of the PT1 filter time constant for effective current through Actr */
                if (msg->posGovCal->rCrntMax_C < rAbsActr)
                {
                    iEffFltParam = msg->posGovCal->tiCrntEffFltParFst_C;
                }
                else
                {
                    iEffFltParam = msg->posGovCal->tiCrntEffFltParSlw_C;
                }

                /* Effective current filtered */
                iEffFlt = SrvX_PT1S16(iEff, &stat->iEffPT1State, iEffFltParam, Dt);

#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
                if ( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP) )
                {
                    /* armature temperature filtered */
                    tArmtrFlt = SrvX_PT1S16(*(msg->tArmtr), &stat->tArmtrPT1State, msg->TempModelCal->tiArmtrFlt_C, Dt);
                }
#endif
			  /*Limiting the current based on temperature without the temperature model*/
              if (!(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP)) )
			  {
				/*To Limit the Effective current when the Current value reaches a heating value*/
				if(SrvB_SwitchHystLR_S32_B(iEffFlt, msg->posGovCal->iEffCool_C , msg->posGovCal->iEffHeat_C, &stat->stiEff))
				{
					/*The temperature of the armature is given value of 200*/
					tArmtrFlt = TEMPCELS_200;
				}
				/*To prevent limiting of the Effective current when the Current value reaches a cooling value*/
				else
				{
					/*The temperature of the armature is given the value of 0*/
					tArmtrFlt = TEMPCELS_ZERO;
				}
			  }

                /* Max Gov limit */
                rGovLimEffMax = SrvX_IpoMapS16S16(iEffFlt, tArmtrFlt, msg->rGovMax_MAP);

                /* Min Gov limit */
                rGovLimEffMin = (sint16) - rGovLimEffMax;

                /* current Limitation active */
                SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_IEFFLIMITACTV_BP, rGovLimEffMax < msg->posGovCal->rGovLimEffMax_C);

                rGovLimMax = SrvB_Min_S16(rGovLimEffMax, rGovLimMax);
                rGovLimMin = SrvB_Max_S16(rGovLimEffMin, rGovLimMin);
            }
            msg2->rGovMaxmsg = rGovLimMax;
            msg2->rGovMinmsg = rGovLimMin;
            /*************************************************************************/
            /*************************************************************************/
            /******************************************************************************************/
            /**************************** Governor Initialization *************************************/
            /******************************************************************************************/
#if ((ACTRLIB_IINITSPEZIAL_SY) == 1)
            if( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_INII_BP))
            {

                if (rGovDesVal > msg->posGovCal->rGovDesMaxIniI_C) 
				{
					stMaxDesReached = 1;
				}
                if (rGovDesVal < msg->posGovCal->rGovDesMinIniI_C) 
				{
					stMinDesReached = 1;
				}

                stTrnOnDly = (bool) SrvX_TrnOnDly( stat->stMaxDesReachedOld,
                        &stat->tmrGovMaxInitI,
                        SrvB_Mul_S32S32_S32(msg->posGovCal->tiGovDesMaxIniI_C, TIME_DEB_10MS),
                        Dt);
                SrvB_ClrBitU16(msg->stIniImsg, ACTR_STACTR_MECLENDSTOPSPCLINI);
                if ( ((stat->stMaxDesReachedOld==1) && (stMaxDesReached==0) && (stTrnOnDly || (*msg->rActsignmsg > msg->posGovCal->rActMaxIniI_C)))||
                        ((stat->stMinDesReachedOld==1) && (stMinDesReached==0) && (*msg->rActsignmsg < msg->posGovCal->rActMinIniI_C)))
                {
                    SrvB_SetBitU16(msg->stIniImsg,ACTR_STACTR_MECLENDSTOPSPCLINI);
                    //SrvX_IWinSetState(&stat2->IState, msg->posGovCal->rIniI_C);
                }
                stat->stMaxDesReachedOld = stMaxDesReached;
                stat->stMinDesReachedOld = stMinDesReached;
            }
            else
            {
                stat->stMaxDesReachedOld = 0;
                stat->stMinDesReachedOld = 0;
            }
#endif
            SrvB_ClrBitU16(msg->stIniImsg, ACTR_STACTR_MECLENDSTOPINI);
            if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_INII_BP)
                    && ((stClsdOpnOld && !stClsdOpnAct)
                            || (stMechBndOld && !stMechBndAct
                                    && SrvB_GetBit(swtConf_C, ACTR_SWTCONF_INIIMECHBNDSUSPECT_BP))))

            {
                SrvB_SetBitU16(msg->stIniImsg,ACTR_STACTR_MECLENDSTOPINI);
                //SrvX_IWinSetState(&stat2->IState, msg->posGovCal->rIniI_C);
            }
            SrvB_ClrBitU16(msg->stIniImsg, ACTR_STACTR_GOVSWTOFFINI);
            if ((SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_TEMPGOVOFF_BP))
                    || (!(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP)
                            || SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP))))
            {
                /* Initialise D-component with zero */
                //SrvX_DT1SetState(&stat2->DState, *msg->rActsignmsg, 0);
                SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_DT1INI_BP);
                SrvB_SetBitU16(msg->stIniImsg,ACTR_STACTR_GOVSWTOFFINI);
                //SrvX_IWinSetState(&stat2->IState, msg->posGovCal->rIniI_C);
            }
            else
            {
                rPreCtlIP[0] = msg->rDesVal;
                rPreCtlIP[1] = rGovDesVal;
                rPreCtlIP[2] = *msg->rActmsg;

#if(COL_HYSTCOMP_FEAT == 1)
                if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_HYSTCOMP2_BP))
                {
                    // Hystersis compensation 2 Available
                    rPreCtl2In = DELib_PreCtlSel(rPreCtlIP,msg->posGovCal->numPreCtlHystIn_C);
                    msg->Hystcomp2msg.rPreCtrlVal = rPreCtl2In;
                    msg->Hystcomp2msg.ActrElec_rGovDvt = rGovDvt;
					msg->Hystcomp2msg.swtConf2C_loc	= swtConf2_C;
					TeQ_drGovDvt = SrvX_CalcTeQ_S32(msg->posGovCal->tiGovDvtDT1_C, Dt);
					SrvX_DT1Typ2Calc(rGovDvt, &stat->DParamHystComp2, msg->posGovCal->KdGovDvtDT1_C, TeQ_drGovDvt,Dt);
					drGovDvt_temp = SrvX_DT1Typ2Out_S16(&stat->DParamHystComp2);
					*msg->drGovDvtmsg = drGovDvt_temp/10;                    //Resolution changed from rGovDvt to drGovDvt
                    /*Hystersis compensation value based on direction of desired value and governer deviation
                     is Autocoded in delib_GlbdefAc.c*/
					msg->Hystcomp2msg.ActrElec_drGovDvt = *msg->drGovDvtmsg;
					msg->Hystcomp2msg.ActrElec_rGovActr = msg->rGovActrmsg;
					DELib_Snsr_Read(msg->posGovCal->numPreCtlTemp_C, &Engtemp_Snsrinfo);
					msg->Hystcomp2msg.tPreCtlTemp		= Engtemp_Snsrinfo.phyval;
                    rPreCtrlVal = (sint16) DELIB_HYSTCOMP2_IMPL_HystComp2(msg->HystComp2stat,&msg->Hystcomp2msg,&mp->Hystcomp2mp);
                    mp->rPreCtl2HystIn_mp = rPreCtl2In;
                }
#endif //ACTRLIB_HYSTCOMP_SY
                rPreCtl2In = DELib_PreCtlSel(rPreCtlIP, msg->posGovCal->numPreCtlMapIn_C);
                mp->rPreCtl2MapIn_mp = rPreCtl2In;
				if(!SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP))
				{
					rPreCtrlVal = SrvB_Add_S32S32_S16(rPreCtrlVal,
                        SrvX_IpoMapS16S16(rPreCtl2In, msg->pDsbcmsg, msg->rPreCtl2_MAP));
				}

#if(COL_PDSBCCOMP_FEAT == 1)
                if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_PDSBCCOMP_BP))
                {
                    facrPreCtrlVal = SrvX_IpoCurveS16(msg->dpDsbcmsg, msg->facPreCtl_CUR);
					if(SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_PDSBCINVLD_BP))
					{
						facrPreCtrlVal = 1;
					}
                    rPreCtrlVal = SrvB_MulDiv_S32S32S32_S16(rPreCtrlVal,facrPreCtrlVal,FACT100_RES_REV);
                }
#endif

                /* PreCtl MAP */
                rPreCtrlCurve = DELib_PreCtlSel(rPreCtlIP, msg->posGovCal->numPreCtlCurIn_C);
                mp->rPreCtl2CurIn_mp = rPreCtrlCurve;
                rPreCtrlVal = SrvB_Add_S32S32_S16(rPreCtrlVal,
                        SrvX_IpoMapS16S16(rPreCtrlCurve, *msg->rActmsg, msg->rPreCtl_MAP));

                msg2->rPreCtrlVal = rPreCtrlVal;

                mp->rPreCtlVal_mp = rPreCtrlVal; // Measuring point to hold the value of the precontrol value to the governor

                /******************************************************************************************/
                /******************************************************************************************/
                /******************************************************************************************/
                /* Minimum holding current detection logic */
                /******************************************************************************************/


				stLimI = (bool)(SrvB_Abs_S32_S16(*msg->drDesValFlt) <= msg->posGovCal->drGovDesValMinLimI_C);
                /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
                stLimI = (bool)(SrvX_TrnOnDly(stLimI, &stat->cntLimI, msg->posGovCal->cntLimI_C, 1));

                if (stLimI)
                {
                    if ((SrvB_Abs_S32_S16(rGovDvt) < SrvX_IpoCurveS16(rGovDesVal, msg->rGovDvtLimI_CUR))
                            && (SrvB_IntervalClosed_S32_B(rDesValMin, msg->rDesVal, rDesValMax)))
                    {
                        SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_LIMI_BP);
                    }
                    else
                    {
                        SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_LIMI_BP);
                    }
                }
                else
                {
                    SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_LIMI_BP);
                }
                /* Oscillation detection */
                /* Big set point jump is detected */
                if (SrvB_Abs_S32_S16(SrvB_Sub_S32S32_S16(rGovDesVal, stat->rGovDesValOld))
                        >= msg->posGovCal->rGovDesValJmpMin_C)
                {
                    /* Reset the oscillation counter */
                    stat->cntOsc = 0;

                    /* Start the timer to wait for the valve to settle */
                    SrvB_StartSWTmr10msU8(&stat->tmrSettle);
                }

                /* Timer is running */
                if (!SrvB_TestSWTmr10msU8(&stat->tmrSettle))
                {
                    /* Settling time elapsed */
                    if (SrvB_DiffSWTmr10msU8(&stat->tmrSettle) >= msg->posGovCal->tiSettle_C)
                    {
                        /* Stop timer */
                        SrvB_StopSWTmr10msU8(&stat->tmrSettle);
                    }
                }

                /* Check whether oscillation around the setpoint is of big amplitude */
                stOscHystOld = stat->stOscHyst;
                PARAM_UNUSED(SrvB_SwitchHystLR_S32_B(rGovDvt, -msg->posGovCal->rGovDvtOscThres_C, msg->posGovCal->rGovDvtOscThres_C,
                        &stat->stOscHyst));

                /* Actuator has settled */
                if (SrvB_TestSWTmr10msU8(&stat->tmrSettle))
                {
                    /* increment oscillation counter till it reaches the max:limit */
                    if ((stat->stOscHyst != stOscHystOld) && (stat->cntOsc < msg->posGovCal->cntOscThres_C))
                    {
                        stat->cntOsc++;
                    }
                }

                

                SrvB_PutBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OSCDET_BP, stat->cntOsc >= msg->posGovCal->cntOscThres_C);

                /***************************************************************************************************/
                /*************************** Friction compensating block *******************************************/
                /***************************************************************************************************/
                /*Detection of zero crossing*/
                /*  current gvnr deviation greater than 0 and previous cycle value was less than 0
                 current value less than 0, previous cycle value was greater than 0 OR */
                stZeroCrossing = (bool)(
                        ((rGovDvt >= PRC_ZERO) && (!stat->StGovDvtOld))
                                || ((rGovDvt < PRC_ZERO) && stat->StGovDvtOld));

                /*Status to indicate if gvnr deviation is within the limits where compensation is required*/
                AbsrGovDvt = (sint16) SrvB_Abs_S32_S16(rGovDvt);
                stFrcCompActv = (bool)(
                        (AbsrGovDvt >= msg->posGovCal->rGovDvtMaxFrcRmp_C)
                                || (AbsrGovDvt < msg->posGovCal->rGovDvtFrcInactv_C));
                /*Limit below which integrator is started*/
                stFrcRmpThres = (bool)((sint16) SrvB_Abs_S32_S16(msg->duRawmsg) >= msg->posGovCal->duRawFrcRmpThres_C);	

				/*Additional limit below which integrator is started*/
                stFrcRmpThresRaw = (bool)((sint16) SrvB_Abs_S32_S16(msg->rOutDRaw) >= msg->posGovCal->rOutDFrcRmpThres_C);	
				

                /*********************************************/
                /*    Self-learning friction compensation    */

#if(COL_LRNFRCENA_FEAT == 1)
     if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_LRNFRCENA_BP))
     {
                /*Calculation of filtered governor deviation*/
                rFltdGovDvt = SrvX_PT1S16(rGovDesVal, &stat->iFltdGovDevState, msg->LrnFrcCal->tiLrnFrcDes_C, Dt);
                mp->rFltdGovDesVal_mp = (sint16) rFltdGovDvt;
                rFltdGovDvt = rFltdGovDvt - (*msg->rActsignmsg);

                /*Filtered zero crossing. If 1, yes.*/
                stFltdZeroCrossing = (bool)(
                        ((rFltdGovDvt >= PRC_ZERO) && (!stat->stFltdGovDvtOld))
                                || ((rFltdGovDvt < PRC_ZERO) && stat->stFltdGovDvtOld));

                /*Oscillation detected*/
                stOscDetected = (bool)(SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OSCDET_BP));

                /*Check if the actuator is in an end state. If 1, yes.*/
                stActrEndState = (bool)(
                        (rGovDesVal >= msg->LrnFrcCal->rLrnFrcPosMax_C)
                                || (rGovDesVal <= msg->LrnFrcCal->rLrnFrcPosMin_C));

                /*If end state or zero crossing is reached, then counter must be reset.*/
                if (stActrEndState || stFltdZeroCrossing)
                {
                    stat->cntLrnFrc = 0;
                }

                /*If Actuator end state or oscillation is detected, then integration with 0*/
                if (stActrEndState || stOscDetected)
                {
                    /*In case of oscillation the integrator must have a decreased value.*/
                    if ((stOscDetected == TRUE) && (stat->stOscDetOld == FALSE))
                    {
                        /* MISRA RULE 12.7,12.8 VIOLATION: Needed for increasing the resolution of the PID gain*/
                        drLrnFrcIntegX = -( ((sint32)(msg->LrnFrcCal->rLrnFrcOscDec_C))<<16 );
                    }
                    else
                    {
                        drLrnFrcIntegX = 0;
                    }

                }
                else
                {
                    /*If the counter elapsed the timer threshold, then the learned
                     friction value should be increased (counter has an 5ms resolution, 1 means 5ms)*/
                    if ((stat->cntLrnFrc * (Dt / 1000)) > msg->LrnFrcCal->tiLrnFrcThres_C)
                    {
                        if (stat->stLrnFrcLimUpper == FALSE)
                        {
                            drLrnFrcIntegX = msg->LrnFrcCal->drLrnFrcIncVal_C;
                        }
                        else
                        {
                            drLrnFrcIntegX = 0;
                        }
                    }
                    else
                    {
                        /*If minimum deviation is not reached, then the learned friction will not be changed,
                         otherwise decreased.*/
                        if ((SrvB_Abs_S32_S32(rFltdGovDvt) > msg->LrnFrcCal->rLrnFrcMinDvt_C)
                                && (stat->stLrnFrcLimLower == FALSE))
                        {
                            drLrnFrcIntegX = -msg->LrnFrcCal->drLrnFrcDecVal_C;
                        }
                        else
                        {
                            drLrnFrcIntegX = 0;
                        }
                        stat->cntLrnFrc++;
                    }
                }

                /*Integrator old*/
                stat->rLrnFrcIntegOld = (stat->rLrnFrcIntegOld + drLrnFrcIntegX);

                /*Calculation the new Learned friction percent*/
                rLrnFrc = (sint16)(stat->rLrnFrcIntegOld >> 16);

                /*Measurement point*/
                mp->rLrnFrc_mp = rLrnFrc;

                /*Multiplication with the actual position&disturbance pressure correction factor*/
                rLrnFrcTot = SrvX_IpoMapS16S16(*msg->rActsignmsg, msg->pDsbcmsg, msg->facLrnFrcCorr_MAP);
                rLrnFrcTot = SrvB_MulShRight_S32S32_S16(rLrnFrcTot, rLrnFrc, FACT_NRM_EXP);

                /*Limitation Upper*/
                stat->stLrnFrcLimUpper = (bool)(rLrnFrcTot > msg->LrnFrcCal->rLrnFrcMax_C);

                /*Limitation Lower*/
                stat->stLrnFrcLimLower = (bool)(rLrnFrcTot < msg->LrnFrcCal->rLrnFrcMin_C);

                rLrnFrcTot = SrvB_RangeLimiter_S16(rLrnFrcTot, msg->LrnFrcCal->rLrnFrcMin_C,
                        msg->LrnFrcCal->rLrnFrcMax_C);

                /*Measurement point*/
                mp->rLrnFrcAbs_mp = rLrnFrcTot;

                /*Additional increase depending on the actual position&disturbance pressure*/
                rLrnFrcTot = SrvB_Add_S32S32_S16(rLrnFrcTot,
                        SrvX_IpoMapS16S16(*msg->rActsignmsg, msg->pDsbcmsg, msg->rFrc_MAP));

                /*If governor deviation is lower as 0, then the sign will be negative.*/
                if (rGovDvt < PRC_ZERO)
                {
                    rLrnFrcTot *= -1;
                }

                /*Multiplication with the actuator position change depending factor*/
                rLrnFrc = SrvX_IpoCurveS16(SrvB_Abs_S32_S16(*msg->rActsignmsg - msg->rActOld),
                        msg->facLrnFrcDiff_CUR);
                rLrnFrcTot = SrvB_MulShRight_S32S32_S16(rLrnFrc, rLrnFrcTot, FACT_NRM_EXP);

                /*Measurement point*/
                mp->rLrnFrcTot_mp = rLrnFrcTot;

                /*Storing the status of the filtered governor deviation for the next cycle
                 The status is true if gvnr deviation is non-negative, else false*/
                stat->stFltdGovDvtOld = (bool)(rFltdGovDvt >= PRC_ZERO);

                /*Oscillation info old*/
                stat->stOscDetOld = stOscDetected;

     }
#endif
                /* End of self-learning friction compensation*/
                /*********************************************/

                /*If any of the above status is true, integrator should be initialised*/
                if (stZeroCrossing || stFrcCompActv || stFrcRmpThres || stFrcRmpThresRaw)
                {
                    rFrcCrvVal = SrvX_IpoCurveS16(*msg->rActsignmsg, msg->rFrc_CUR);

                    /*The initialisation depends on the sign of the governor deviation*/
                    if (rGovDvt >= PRC_ZERO)
                    {
                        SrvX_IWinSetState(&stat->IStateFrc, rFrcCrvVal);
                        rFrc = rFrcCrvVal;
                    }
                    else
                    {
                        SrvX_IWinSetState(&stat->IStateFrc, -rFrcCrvVal);
                        rFrc = (sint16) - rFrcCrvVal;
                    }

                    if (((sint16) SrvB_Abs_S32_S16(rGovDvt)) < msg->posGovCal->rGovDvtFrcInactv_C)
                    {
                        rFrc = PRC_ZERO;
                    }
                }
                /*Compensation required above the threshold*/
                else
                {
                    /*Initialise the parameters for the integrator*/
                    SrvX_IWinSetKi(&IParamFrc, msg->posGovCal->IKiFrcSlp_C, msg->posGovCal->IKiFrcSlp_C,
                            msg->posGovCal->IKiFrcSlp_C);
                    SrvX_IWinSetWin(&IParamFrc, PRC_ZERO, PRC_ZERO);

                    /*Integrate with the input governor deviation*/
                    rFrc = SrvX_IWinS16(rGovDvt, &stat->IStateFrc, &IParamFrc, Dt);

                    /*Anti reset windup*/
                    /*If the state is more than the maximum, reinitialise to the maximum*/
                    if ((stat->IStateFrc >> 16) > msg->posGovCal->rFrcMax_C)
                    {
                        SrvX_IWinSetState(&stat->IStateFrc, msg->posGovCal->rFrcMax_C);
                    }
                    /*If the state is more than the negative maximum , reinitialise to negative maximum*/
                    else if ((stat->IStateFrc >> 16) < -msg->posGovCal->rFrcMax_C)
                    {
                        SrvX_IWinSetState(&stat->IStateFrc, -msg->posGovCal->rFrcMax_C);
                    }
                    else
                    {
                        ;
                    }
                }

                /*Storing the status of the governor deviation for the next cycle
                 The status is true if gvnr deviation is non-negative, else false */
                stat->StGovDvtOld = (bool)(rGovDvt >= PRC_ZERO);
                /*Limit the output*/
                if (!SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_OSCDET_BP) && !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_LIMI_BP))
                {
                    /*Self-learning friction compensation*/
                    #if(COL_LRNFRCENA_FEAT == 1)
     				if(SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_LRNFRCENA_BP))
                    {
                        rFrc = rLrnFrcTot;
                    }
					#endif
                    /*Limit*/
                    rFrc = SrvB_RangeLimiter_S16(rFrc, -msg->posGovCal->rFrcMax_C, msg->posGovCal->rFrcMax_C);
                }
                else
                {
                    rFrc = PRC_ZERO;
					SrvX_IWinSetState(&stat->IStateFrc, PRC_ZERO);					
                }
                facFrcCorr =  SrvX_IpoMapS16S16(*msg->rGovDvtmsg, msg->duRawmsg, msg->facFrcCorr_MAP);
                rFrc       =  SrvB_MulDiv16(rFrc,facFrcCorr,FACT_RES_REV);
                msg2->rFrc2msg = rFrc;
                /***************************************************************************************************/
                /***************************************************************************************************/

                /***************************************************************************************************/
                /************************ alternative Friction compensating block **********************************/
                /***************************************************************************************************/
#if (COL_HYSTCOMP_FEAT == 1)
                if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HYSTCOMP_BP))
                {
                    if(SrvB_IntervalClosed_S32_B(rPIDWinNeg, rGovDvt, rPIDWinPos))
                    {
                        msg2->rHystmsg = SrvX_IpoCurveS16(*msg->rActsignmsg, msg->rFrcSmlSig_CUR);
                    }
                    else
                    {
                        msg2->rHystmsg = SrvX_IpoCurveS16(*msg->rActsignmsg, msg->rFrc_CUR);
                    }

                }
#endif

                /******************************************************************************************/

                /*EMF compensation*/
                tiEMFCompT1 = SrvB_Mul_S32S32_S32(msg->posGovCal->tiEMFCompT1_C, TWO_POW_TIMEDELAY_S_2_NRM);
                EMFCompKd = SrvB_Mul_S32S32_S32(msg->posGovCal->EMFCompKd_C, TWO_POW_KD_1_NRM);
                SrvX_DT1SetParam(&DParamEMFComp, tiEMFCompT1, EMFCompKd);
                *msg->rEMFComp = SrvX_DT1S16(*msg->rActsignmsg, &stat->DStateEMFComp, &DParamEMFComp, Dt);

                /******************************************************************************************/
            }

            /*************************************** BEEHR ********************************************/
            if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_COMBINEDACTUATOR))
            {
                rGovDesValInv = SrvB_Abs_S32_S16(rGovDesVal);
            }
            else
            {
                rGovDesValInv = rGovDesVal;
            }
            /******************************************************************************************/
            /******************************************************************************************/

            /************************ TEMPERATURE MODEL FOR ACTUATORS - Start *************************/
            /****** DC motor armature temperature calculation *******/
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)

            if ( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP) )
            {

                ActrLib_ArmtrTempModel(msg, /* Message structure                  */
                        mp, /* Measuring point Structure          */
                        Dt
                );

            }

#endif
            /************************ TEMPERATURE MODEL FOR ACTUATORS - End ***************************/
			stat->rGovDesValOld = rGovDesVal;
            stat->rGovDesValOld2 = rGovDesVal;

            /* update the measuring points */
            mp->pDsbc_mp = msg->pDsbcmsg;
            mp->rAbsActr_mp = rAbsActr;
            mp->iEffFlt_mp = iEffFlt;
            mp->tArmtrFlt_mp = tArmtrFlt;
            mp->rRmpDesVal_mp = (sint16) stat->rRmpDesVal;

            /* update of the messages */
            /* MISRA RULE 10.1 VIOLATION: */
            *msg->rGovDesValInv = (sint16)PRC_100 - SrvB_RangeLimiter_S16(rGovDesValInv, PRC_ZERO, PRC_100);
            *msg->rGovDesVal = rGovDesVal;

        }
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
    /**************************************************************************************************/
    /**************************************************************************************************
     * Battery voltage correction factor
     ***************************************************************************************************/
    /* Optimization-Do battery correction factor filtering & correction only if battery correction required */
    if (pwmout->swtBattCor_C != 0)
    {
        /* Battey voltage correction */
        facCorFlt = SrvX_PT1S16(msg->BattU_facCor_loc, &stat->facCorFltState, cal->tiBattCorFacFlt_C, Dt);

        /* Additional correction when engine in START mode */
        if ((msg->CoEng_st_loc == COENG_READY) || (msg->CoEng_st_loc == COENG_CRANKING))
        {
            facCorFlt = SrvB_MulShRight_S32S32_S16(facCorFlt, cal->facCorStrt_C, FACT_NRM_EXP);
        }
    }
    else
    {
        facCorFlt = 0;
    }

    /* Update the measurement point */
    *msg->facCorFltmsg = facCorFlt;
    /*********************************************************************************************/
    PARAM_UNUSED(swtConf2_C);

}

#if (COL_ACTRTEMPMODELAVL_FEAT == 1)

LOCAL_INLINE void ActrLib_ArmtrTempModel( ActrLib_VDPOSGOV_msg *msg,
        ActrLib_VDPOSGOV_mp *mp,
        sint32 Dt
)
{

    sint64 dHtArmtrIntStateOld; /*Old value of the integrator*/
    sint32 uAppliedEMF; /* Applied EMF to the motor - actuator temperature model */
    sint32 dUBckEMFConst; /* local variable - actuator temperature model */
    sint32 uBckEMF; /* Back EMF - actuator temperature model */
    sint32 uEffVltg; /* Effective voltage across armature - actuator temperature model */
    sint32 gArmtr; /* Aramture conductance - actuator temperature model */
    sint32 dHtArmtr; /* Heat generated in armature - actuator temperature model */
    sint32 dHtArmtrInteg; /*local vairable to store heat flow in a  second*/
    sint16 tArmtr; /*local variable for armature temperature*/
	bool stminvltgreg;

    //PARAM_UNUSED(Dt);
    /* Clear measurement points*/
    mp->uEffVltg_mp = 0;
    mp->dHtArmtr_mp = 0;

    if(msg->stTempModActv)
    {
        /* Calculation of applied EMF to the motor */
        /* EMF applied = ( Duty cycle ) * ( Battey voltage ) */
        /* Remove resolution of rHWE and multiply by 0.01. So, (0.01 / DTY_CYC_RES_REV) = (1/10000)*/
        uAppliedEMF = SrvB_MulDiv_S32S32S32_S16( *(msg->rHWE), msg->uBattU, TEN_THOUSAND );

        /* Back EMF constant */
        dUBckEMFConst = SrvX_IpoCurveS16((msg->uRawmsg), (msg->tiBckEMFConst_CUR) );
        /* Back EMF = ( Rotational speed ) * ( Back EMF constant ) */
        uBckEMF = SrvB_Mul_S32S32_S32((msg->duRawmsg), dUBckEMFConst);
        /* Adjust resolution */
        uBckEMF = SrvB_MulDiv_S32S32S32_S32(uBckEMF, 10, 500);
        uBckEMF = SrvB_Div_S32S32_S32( uBckEMF, VOLT_BATT_PHY );

        /* Effective voltage across armature = ( Applied EMF ) - ( Back EMF ) */
        uEffVltg = SrvB_Sub_S32S32_S16( uAppliedEMF, uBckEMF );
        /* Update measurement point */
        mp->uEffVltg_mp = (sint16)uEffVltg;

        /* Calculation of heat generated in armature */
        /* Heat generated = ( (Effective voltage)^2 ) * ( Armature conductance ) */
        gArmtr = SrvX_IpoCurveS16( *(msg->tArmtr), (msg->gArmtr_CUR) );
        /* Remove reolsution of uEffVltg and convert from millivolt to volt */
        uEffVltg = SrvB_Mul_S32S32_S32( uEffVltg, uEffVltg );
        /* As the voltage is multiplied twice, resolution of uEffVltg should be removed twice */
        /* VOLTBATT_PHY_SQ = ( VOLT_BATT_PHY * VOLT_BATT_PHY ) = 400 */
        uEffVltg = SrvB_Mul_S32S32_S32( uEffVltg, VOLTBATT_PHY_SQ );
        /* uEffVltg mV is multiplied twice, hence divide by MICROVOLT_TO_VOLT = 1000000 */
        dHtArmtr = SrvB_MulDiv_S32S32S32_S32( gArmtr, uEffVltg, MILLIVOLTSQ_TO_VOLT );
        /* Update measurement point */
        mp->dHtArmtr_mp = (sint16)dHtArmtr;

        /* Calculation of aramture temperature */
        /* Change in aramture temperature: ( ( Heat added ) - ( Heat exchanged ) ) / ( Heat capacity ) */
        /* Heat exchanged = Heat exchanged between armature and housing */
        /* Remove resolution of capHtArmtr_C */
        dHtArmtr = SrvB_Sub_S32S32_S16( dHtArmtr, msg->dHtArmtrHsng );

        /*--------------------------------------To Integrate Very low heat flow in range of mW---------------------------------------------------*/
        /*------------------------------------------------Start of 32 bit Integrator------------------------------------------------------*/
        /* Heat flow = Integral of (change in heat flow) Change internal value to degree celsius */

        /*Store the old value of the integrator*/
        dHtArmtrIntStateOld = *msg->dHtArmtrIntState;

        /*Integrate the change in Heat flow over(J/s) 1s => Total energy accumulated (J)*/
        /*heat flow for 1 raster = Heat flow for second * Dt */
        *msg->dHtArmtrIntState += (sint64)SrvB_MulDiv_S32S32S32_S32(dHtArmtr,Dt,TIME_DT_1MS);

        /* Remove resolution of dHtArmtr (0.01), capHtArmtr_C(10^-5) and add resolution of temperature (0.1).The
         value comes to 1000000 */
        /* Heat flow / Heat capacity => Temperature */

        dHtArmtrInteg = SrvB_Div_S64S32_S32((*msg->dHtArmtrIntState * msg->TempModelCal->capHtArmtr_C),(sint32)(THOUSAND * THOUSAND * TIME_DT_1MS));
        /*Final Armature Temperature = Initial Temperature + Change in Temperature*/

        tArmtr = SrvB_Add_S32S32_S16(dHtArmtrInteg, msg->tArmtrInit);
        /*Limit the Armature temperature within the environmental temperature and max allowable armature temperature*/

        if(tArmtr >= (msg->TempModelCal->tArmtrMax_C))
        {
            tArmtr = (msg->TempModelCal->tArmtrMax_C);
            /*Integrator is saturated with old value if Armature Temperature is Limited*/
            if(*msg->dHtArmtrIntState > dHtArmtrIntStateOld)
            {
                *msg->dHtArmtrIntState = dHtArmtrIntStateOld;
            }
        }
        if(tArmtr <= (msg->tEnvT))
        {
            tArmtr = ((msg->tEnvT));
            /*Integrator is saturated with old value if Armature Temperature is Limited*/
            if(*msg->dHtArmtrIntState < dHtArmtrIntStateOld)
            {
                *msg->dHtArmtrIntState = dHtArmtrIntStateOld;
            }
        }
        /*-----------------------------------End  of 32 bit Integrator------------------------------------------------------*/
        *(msg->tArmtr) = tArmtr;

    }
    else
    {
        *(msg->tArmtr) = msg->TempModelCal->tDflArmtr_C;

    }
    /* Limit the governor output based on armature temperature */
    /******************   Minimum voltage request  ********************/
    stminvltgreg = (SrvB_SwitchHystLR_S32_B(*(msg->tArmtr),
                        msg->TempModelCal->tArmtrThresLo_C,
                        msg->TempModelCal->tArmtrThresHi_C,
                        msg->stHysArmtrTemp));   
	SrvB_PutBitU8(msg->stVltgReqmsg,DELIB_MINVLTGREQ_BP,stminvltgreg); 
    /******************   End of Minimum voltage request  *************/            

}

#endif /* ACTRLIB_ACTRTEMPMODELAVL_SY == 1 */

/**************************************************************************************************/
/*                                  RELEASE FUNCTION                                              */
/**************************************************************************************************/

#if (COL_RLSFUNC_FEAT == 1)

LOCAL_INLINE bool ActrLib_RlsFunc( ActrLib_VDPOSGOV_msg *msg,
        ActrLib_VDPOSGOV_stat *stat,
        ActrLib_VDPOSGOV_mp *mp,
        uint32 swtConf_C,

        uint32 swtConf2_C,
        DELib_Eep_t *DELibEEP,
        sint32 Dt
)

{

    /* Local variables */
    sint16 KiRlsFunc;
    sint16 rGovActrRlsMax;
    sint16 rGovDvtRls;
    sint16 rMaxMovBack;
    uint8 tiRlsMoveCUR[5];
    uint8 numRlsTryOld;
    uint8 tiRlsMove;
	uint8 stVltgInctReqInhbmsg;	
    bool stGvnrDvtZeroCross;
    bool stRlsFuncMoveBackFirst;
    bool dirRlsFunc;

    uint stJamVlvOpnDisblMsk; /* to store the status of disable mask of the jammed valve open DFC     */
    uint stJamVlvClsdDisblMsk; /* to store the status of disable mask of the jammed valve closed DFC  */

    /* Initialization of local variables */
    KiRlsFunc = 0;
    stGvnrDvtZeroCross = FALSE;
    tiRlsMove = 0;
    dirRlsFunc = FALSE;
    rMaxMovBack = 0;
    stJamVlvOpnDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->jamVlvOpn)); /* getting status of Disable mask of DFC_ActrElecJamVlvOpn  */
    stJamVlvClsdDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->jamVlvClsd));/* getting status of Disable mask of DFC_ActrElecJamVlvClsd */
	stVltgInctReqInhbmsg = 0;
	
    if (((stJamVlvOpnDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) ==0 ) &&
            ((stJamVlvClsdDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) ==0)) /* checking JamVlv DFC's not disabled                      */
    {
        numRlsTryOld = stat->numRlsTry;

        rGovDvtRls = SrvB_Sub_S32S32_S16(msg->rDesVal, *msg->rActmsg);

        if( (((rGovDvtRls >= PRC_ZERO) && (stat->rGovDvtRlsOld < PRC_ZERO) ) ||
                        ((rGovDvtRls < PRC_ZERO) && (stat->rGovDvtRlsOld >= PRC_ZERO) )) &&
                (SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_RLSACT_BP)))
        {
            SrvB_StartSWTmr100msU8(&stat->tmrRlsWait);
            stGvnrDvtZeroCross = TRUE;
        }

        stat->rGovDvtRlsOld = rGovDvtRls;

        /*
         There are the following delays in the releasfunction due to the Advanced Open Load diagnosis:
         1. When actuator is jammed in the default-endstop (ract < rActDflPos_C) then the releasefunction will start with a delay of
         XXXVlv_HBrgPar.tiOpnLdDiaEna_C + XXXVlv_CJ230Cal.tiBtwOpnLd_C.
         2. When actuator is jammed in the default-endstop (ract < rActDflPos_C) then the waiting time between the release-tries
         (XXXVlv_RlsFuncCal->tiRlsWait_C) will be extended for the time XXXVlv_HBrgPar.tiOpnLdDiaEna_C.
         */
        if((DELibEEP->numRlsAtmpt_u32 >= msg->RlsFuncCal->numRlsTryAtmptMax_C) &&
                (msg->RlsFuncCal->numRlsTryAtmptMax_C != MAXUINT32) &&
                (SrvB_GetBit(msg->stMon, DELIB_ELECACTR_STMON_GOVDVT_BP)) &&
                (stat->numRlsTry == 0))
        {
            SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP);
        }

        /* Start Release function if:
         1. GovDvt error and no OL supsected
         2. Fid_govon not inhibited
         3. No wait timer running
         4. And no JamVlv set
         */
        /* MISRA RULE 12.4 VIOLATION: */
        if( (!DSM_GetDscPermission(msg->FId_RelFuncActv)) &&
                (SrvB_GetBit(msg->stMon, DELIB_ELECACTR_STMON_GOVDVTTEMP_BP)) && /* To exit the releasefunction immediately when there is no more Govenor-Deviation */
                SrvB_TestSWTmr100msU8(&stat->tmrRlsWait) &&
                ((SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP) &&
                                !SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP)) || SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_RLSACTVDURINGSHOFF_BP)) &&
                ((SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP)||
                                SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP)) || !SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_RLSACTVDURINGSHOFF_BP)))
        {
            /* Start the release function --> May the force be with you */
            SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_RLSACT_BP);

            if(stat->numRlsTry == 0)
            { /* start release attempt and save stuck position */
                stat->numRlsTry++;
                stat->numRlsTryAbs++;
                DELibEEP->numRlsAtmpt_u32++; /* EEPROM Counter for number of release attempts */
                stat->numRlsTryAbsDrvCyc++; /* RAM Counter for maximum number of release attempts in a driving cycle */

                if(rGovDvtRls > 0)
                {
                    /* MISRA RULE 10.1 VIOLATION */
                    stat->rGovActrRls = msg->posGovCal->rIniI_C + (sint16)PRC_20;
                }
                else
                {
                    /* MISRA RULE 10.1 VIOLATION */
                    stat->rGovActrRls = msg->posGovCal->rIniI_C - (sint16)PRC_20;
                }

                //SrvB_StartSWTmr10msU8(&stat->tmrRls);
				stat->signal = TRUE;

                if (*msg->rGovDvtmsg < 0)
                {
                    stat->fac_dir = 1; /* direction of "get ready to hit" move */
                }
                else
                {
                    stat->fac_dir = -1;
                }

                if( ((stat->fac_dir == -1) && (stat->rActStuck < *msg->rActmsg)) ||
                        ((stat->fac_dir == 1) && (stat->rActStuck > *msg->rActmsg)) ||
                        (stat->rActStuck == 0) )
                {
                    stat->rActStuck = *msg->rActmsg;
                }
            }

            if( stat->numRlsTry > (msg->RlsFuncCal->numRlsTryMax_C << 1))
            { /* max. moves / release attempt reached. increase number of attempts */
                stat->numRlsTry = 0;
                //SrvB_StopSWTmr10msU8(&stat->tmrRls);
				stat->signal = FALSE;
				stat->tmrRls = 0;
                /* start wait timer to give the actuator the possibility to move to des. value */
                SrvB_StartSWTmr100msU8(&stat->tmrRlsWait);
            }
            else
            {
                tiRlsMoveCUR[0] = 2;
                tiRlsMoveCUR[1] = 1;
                tiRlsMoveCUR[2] = msg->RlsFuncCal->numRlsTryAbsMax_C;
                tiRlsMoveCUR[3] = msg->RlsFuncCal->tiRlsMoveMax_C;
                tiRlsMoveCUR[4] = msg->RlsFuncCal->tiRlsMoveMin_C;

                tiRlsMove = SrvX_IpoCurveU8(stat->numRlsTryAbs, tiRlsMoveCUR);
                rGovActrRlsMax = SrvX_IpoCurveS16(*msg->rActmsg, msg->rGovActrRlsMax_CUR);

                stRlsFuncMoveBackFirst = SrvB_GetBit(swtConf_C, ACTR_SWTCONF_RLSFUNCMOVEBACKFIRST_BP);
                dirRlsFunc = ((((stat->numRlsTry%2)!=FALSE) && (!stRlsFuncMoveBackFirst)) || (((stat->numRlsTry%2)==0) && stRlsFuncMoveBackFirst));

                if((((SrvB_Sub_S32S32_S16(stat->rActStuck, *msg->rActmsg )) * stat->fac_dir) >= SrvX_IpoCurveS16(stat->rActStuck,msg->rMaxMoveRls_CUR)) && (dirRlsFunc))
                {
                    //SrvB_StopSWTmr10msU8(&stat->tmrRls);
					stat->signal = FALSE;
					stat->tmrRls = 0;
                    stat->numRlsTry++;
                    //SrvB_StartSWTmr10msU8(&stat->tmrRls);
					stat->signal = TRUE;
                }
                else if ((((SrvB_Sub_S32S32_S16(*msg->rActmsg, stat->rActStuck)) * stat->fac_dir) >= msg->RlsFuncCal->rDesValMoveBack_C) && (!(dirRlsFunc) ))
                {
                    //SrvB_StopSWTmr10msU8(&stat->tmrRls);
					stat->signal = FALSE;
					stat->tmrRls = 0;
                    stat->numRlsTry++;
                    //SrvB_StartSWTmr10msU8(&stat->tmrRls);
					stat->signal = TRUE;
                }
                //else if(!SrvB_TestSWTmr10msU8(&stat->tmrRls))
				else if(stat->signal==TRUE)
                {
                    //if((SrvB_DiffSWTmr10msU8(&stat->tmrRls) >= (tiRlsMove + msg->RlsFuncCal->tiRlsMove_C))&& (dirRlsFunc))
					if(((stat->tmrRls / 1000) >= ((tiRlsMove + msg->RlsFuncCal->tiRlsMove_C) * 10))&& (dirRlsFunc))
                    {
                        /* change direction, if timer elapsed or max. movement reached */
                        //SrvB_StopSWTmr10msU8(&stat->tmrRls);
						stat->signal = FALSE;
						stat->tmrRls = 0;
                        stat->numRlsTry++;
                        //SrvB_StartSWTmr10msU8(&stat->tmrRls);
						stat->signal = TRUE;
                        /*To prevent one raster of unwanted output from the release function if the time for forward movement is not wanted*/
                        if((tiRlsMove + msg->RlsFuncCal->tiRlsMove_C) == TIME_MS_ZERO)
                        {
                            dirRlsFunc = !dirRlsFunc;

                        }
                    }
                    //else if((SrvB_DiffSWTmr10msU8(&stat->tmrRls) >= msg->RlsFuncCal->tiDesValMoveBack_C)&& (!dirRlsFunc))
					else if(((stat->tmrRls / 1000) >= (msg->RlsFuncCal->tiDesValMoveBack_C * 10))&& (!dirRlsFunc))
                    {
                        //SrvB_StopSWTmr10msU8(&stat->tmrRls);
						stat->signal = FALSE;
						stat->tmrRls = 0;
                        stat->numRlsTry++;
                        //SrvB_StartSWTmr10msU8(&stat->tmrRls);
						stat->signal = TRUE;
                        /*To prevent one raster of unwanted output from the governer if the time for backward governing is not wanted*/
                        if(msg->RlsFuncCal->tiDesValMoveBack_C == TIME_MS_ZERO)
                        {
                            dirRlsFunc = !dirRlsFunc;
                        }
                    }
                    else
                    {
                        ;
                    }
                }
                else
                {
                    ;
                }

                if(dirRlsFunc)
                {
                    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_RLSFUNCINTEGRATOR))
                    {
                        /* KiPosRlsFunc */
                        if(rGovDvtRls > 0)
                        {
                            /* MISRA RULE 10.1 VIOLATION */
                            KiRlsFunc = ((-stat->fac_dir)* rGovActrRlsMax) - (sint16)PRC_20;
                        }
                        /* KiNegRlsFunc */
                        else
                        {
                            /* MISRA RULE 10.1 VIOLATION */
                            KiRlsFunc = ((-stat->fac_dir)* rGovActrRlsMax) + (sint16)PRC_20;
                        }

                        KiRlsFunc = SrvB_MulDiv_S32S32S32_S16( (KiRlsFunc - msg->posGovCal->rIniI_C) ,Dt ,(tiRlsMove*10000));
                        stat->rGovActrRls = SrvB_Add_S32S32_S16(stat->rGovActrRls, KiRlsFunc);
                    }
                    else
                    {
                        /* MISRA RULE 10.1 VIOLATION */
                        stat->rGovActrRls = (sint16)(PRC_100 * (-stat->fac_dir)); /* "hit" move */
                    }

                    if(((stat->rActStuck >= PRC_50) && (stat->fac_dir == -1)) || ((stat->rActStuck < PRC_50) && (stat->fac_dir == 1)))
                    {
                        stat->rGovActrRls = SrvB_RangeLimiter_S16(stat->rGovActrRls, -rGovActrRlsMax, rGovActrRlsMax);
                    }
                }
                else
                {
                    rMaxMovBack = SrvB_Add_S32S32_S16(msg->RlsFuncCal->rDesValMoveBack_C, PRC_1);
                    /* "get ready to hit" move */
                    msg->rDesVal = SrvB_Add_S32S32_S16(stat->rActStuck, (rMaxMovBack * stat->fac_dir));
                }
            }
        }
        else
        { /* if timer elapsed, stop it and check, if error present */
            if (!SrvB_TestSWTmr100msU8(&stat->tmrRlsWait))
            {
                if(SrvB_DiffSWTmr100msU8(&stat->tmrRlsWait) > msg->RlsFuncCal->tiRlsWait_C)
                {
                    SrvB_StopSWTmr100msU8(&stat->tmrRlsWait);
                    /* clear counters, if no error present */
                    stat->numRlsTry = 0;

                    if( (stat->numRlsTryAbs >= msg->RlsFuncCal->numRlsTryAbsMax_C) ||
                            ((DELibEEP->numRlsAtmpt_u32 >= msg->RlsFuncCal->numRlsTryAtmptMax_C) && ((msg->RlsFuncCal->numRlsTryAtmptMax_C)!= MAXUINT32)) ||
                            ((stat->numRlsTryAbsDrvCyc >= msg->RlsFuncCal->numRlsTryAbsDrvCycMax_C) && ((msg->RlsFuncCal->numRlsTryAbsDrvCycMax_C) != 255)) )
                    { /* max. release attempts reached. shut off actuator, set jammed valve error */
                        SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP);
                    }
                }
            }

            if(!SrvB_GetBit(msg->stMon, DELIB_ELECACTR_STMON_GOVDVT_BP))
            {
                stat->rActStuck = 0;
                stat->numRlsTryAbs = 0;
            }
            SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_RLSACT_BP);
        }
		SrvB_ClrBitU16(msg->stIniImsg, ACTR_STACTR_RLSFUNCINI);
        if((numRlsTryOld < stat->numRlsTry) || stGvnrDvtZeroCross)
        {
            if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_INII_BP))
            {
                SrvB_SetBitU16(msg->stIniImsg,ACTR_STACTR_RLSFUNCINI);
                //SrvX_IWinSetState(&stat2->IState, msg->posGovCal->rIniI_C);
            }
            if(rGovDvtRls > 0)
            {
                /* MISRA RULE 10.1 VIOLATION */
                stat->rGovActrRls = msg->posGovCal->rIniI_C + (sint16)PRC_20;
            }
            else
            {
                /* MISRA RULE 10.1 VIOLATION */
                stat->rGovActrRls = msg->posGovCal->rIniI_C - (sint16)PRC_20;
            }
            /* Initialise D-component with zero */
            SrvB_SetBit(*msg->stMon2msg,DELIB_ELECACTR_STMON2_DT1INI_BP);
            //SrvX_DT1SetState(&stat2->DState, *msg->rActmsg, 0);
        }

        if (SrvB_GetBit(msg->stMonVdSens, DELIB_ELECACTR_STMONVDSENS_RESETLRN_BP))
        {
            DELibEEP->numRlsAtmpt_u32 = 0;
        }


        if(((DELibEEP->numRlsAtmpt_u32 > msg->RlsFuncCal->numRlsAtmptVltgInctReqMax_C) && (msg->RlsFuncCal->numRlsAtmptVltgInctReqMax_C != MAXUINT32)) ||
        ((stat->numRlsTryAbsDrvCyc > msg->RlsFuncCal->numRlsAbsltDcycVltgInctReqMax_C) && (msg->RlsFuncCal->numRlsAbsltDcycVltgInctReqMax_C != MAXUINT8))  )
        { /*Number of release attempts in the driving cycle / Number of lifetime release attempts reaches a maximum limit */
	    	stVltgInctReqInhbmsg = 1;
        }
        
	    if(SrvB_GetBitU32_B(msg->stMon, DELIB_ELECACTR_STMON_GOVDVT_BP) && (!SrvB_GetBitU32_B(*msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP)) && (!(stVltgInctReqInhbmsg)))
	    {
	    	SrvB_SetBitU8(msg->stVltgReqmsg, DELIB_MAXVLTGREQ_BP);
	    }
	    else
	    {
	    	SrvB_ClrBitU8(msg->stVltgReqmsg, DELIB_MAXVLTGREQ_BP);
	    }
        
	    mp->stVltgInctReqInhbmsg_mp = stVltgInctReqInhbmsg;
	
    }
    else
    {
        //SrvB_StopSWTmr10msU8(&stat->tmrRls);
		stat->signal = FALSE;
		stat->tmrRls = 0;
        SrvB_StopSWTmr100msU8(&stat->tmrRlsWait);
        SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_RLSACT_BP);
        stat->rActStuck = 0;
        stat->numRlsTryAbs = 0;
        stat->numRlsTry = 0;
    }
	
	SrvX_TrnOnDly(stat->signal, &stat->tmrRls, MAXSINT32, Dt);
	
    mp->numRlsTry_mp = stat->numRlsTry;
    mp->numRlsTryAbs_mp = stat->numRlsTryAbs;
    mp->rActStuck_mp = stat->rActStuck;
    SrvB_PutBit(*msg->stMon2msg , DELIB_ELECACTR_STMON2_RLSDIR_BP, dirRlsFunc);
    return dirRlsFunc;

}
#endif /* DELIB_RLSFUNCAVL_SY == 1 */

/* ***************************************************************************** */
/*             Governor parameter selection control logic                        */
/* ***************************************************************************** */

LOCAL_INLINE void ActrLib_ParSelCtl(ActrLib_VDPOSGOV_msg *msg, ActrLib_VDPOSGOV_stat *stat, sint32 Dt)
{
    uint16 stPosGovShoff;
    bool stPosGovParTemp;
    bool stPosGovScndParamActv;
    bool stPosGovScndParamInActv;

    stPosGovShoff = 0;

    stPosGovParTemp = SrvB_IntervalClosed_S32_B(msg->PosGovPar2Cal->rActMinPosGovPar2_C, *msg->rActmsg,
            msg->PosGovPar2Cal->rActMaxPosGovPar2_C);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RACT_BP, stPosGovParTemp);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RACT_NO_BP, !stPosGovParTemp);

    stPosGovParTemp = SrvB_IntervalClosed_S32_B(msg->PosGovPar2Cal->rDesValMinPosGovPar2_C, msg->rDesVal,
            msg->PosGovPar2Cal->rDesValMaxPosGovPar2_C);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RDESVAL_BP, stPosGovParTemp);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RDESVAL_NO_BP, !stPosGovParTemp);

    stPosGovParTemp = (bool)((SrvB_Abs_S32_S16(msg->duRawmsg)) < (msg->PosGovPar2Cal->duRawMaxPosGovPar2_C));
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_DRACT_BP, stPosGovParTemp);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_DRACT_NO_BP, !stPosGovParTemp);

    stPosGovParTemp = (bool)((SrvB_Abs_S32_S16(*msg->rGovDvtmsg)) < (msg->PosGovPar2Cal->rGovDvtMaxPosGovPar2_C));
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RGOVDVT_BP, stPosGovParTemp);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RGOVDVT_NO_BP, !stPosGovParTemp);

    stPosGovParTemp = SrvB_GetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_NOMOVEDET_BP);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_NOMOV_BP, stPosGovParTemp);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_NOMOV_NO_BP, !stPosGovParTemp);

    stPosGovParTemp = SrvB_IntervalClosed_S32_B(msg->PosGovPar2Cal->rDesValMin2PosGovPar2_C, msg->rDesVal,
            msg->PosGovPar2Cal->rDesValMax2PosGovPar2_C);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RDESVAL2_BP, stPosGovParTemp);
    SrvB_PutBitU16(&stPosGovShoff, ACTR_POSGOVPAR2_RDESVAL2_NO_BP, !stPosGovParTemp);

    /* Debouncing shut off condition */
    /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
    stPosGovScndParamActv = (bool) SrvX_TrnOnDly(
            ((stPosGovShoff & (msg->PosGovPar2Cal->swtPosGovPar2Set_C)) == (msg->PosGovPar2Cal->swtPosGovPar2Set_C)),
            &stat->tmrDebShoff, SrvB_Mul_S32S32_S32((sint32) msg->PosGovPar2Cal->tiDebPosGovPar2_C, TIME_DEB_10MS), Dt);

    stPosGovScndParamInActv = (bool)(
            (stPosGovShoff & (msg->PosGovPar2Cal->swtPosGovPar2Rst_C)) == (msg->PosGovPar2Cal->swtPosGovPar2Rst_C));

    if (stPosGovScndParamActv)
	{
        SrvB_SetBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_SCNDPARAMSET_ACTV_BP);
	}
    if (stPosGovScndParamInActv)
	{
        SrvB_ClrBit(*msg->stMon2msg, DELIB_ELECACTR_STMON2_SCNDPARAMSET_ACTV_BP);
	}

}
#endif /*(COL_ELECACTR_FEAT == 1)*/
#endif /*_DELIB_ELECACTRVDPOSGOVINPLIB_C*/
