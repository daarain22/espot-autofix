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
#define _DELIB_ELECACTRCOLIB_C

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
#include "delib_elecactr_auto.h"


//#include "delib_glbdef_priv.h" // needed for inline functions in vdmon.
#if (COL_ELECACTR_FEAT == 1)
#include "delib_elecactrvdmonlib_inf.h"
#include "delib_elecactrvdmonlib_dat.h"
#include "delib_elecactrvdmon.h"
#include "delib_elecactrvdmonlib.h"
#include "delib_glbdefac_pub.h"
#if (COL_GOVDVTMONCAL_FEAT == 1)
   /* DELib.1.10.0-Inlining GovDvtMon */

        LOCAL_INLINE    void ActrLib_GovDvtMon(ActrLib_VDMON_msg               *msg,
                                             #if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                                             DELib_ElecActr_MSErrCal_t const *MSErrCal,
                                             #endif
                                             DELib_ElecActr_Cal_t      const *cal,
                                             uint32                           swtConf_C,

                                             uint32                           swtConf2_C,

                                             ActrLib_VDMON_stat              *stat,
                                             ActrLib_VDMON_mp                   *mp,
                                             sint32                           Dt
                                            );
#endif/*(COL_GOVDVTMONCAL_FEAT == 1)*/


#if (COL_ACTRTEMPMODELAVL_FEAT == 1)

LOCAL_INLINE void ActrLib_HsngTempModel( ActrLib_VDMON_msg *msg,
        DELib_TempModelEEP_t *TempModelEEP,
        ActrLib_VDMON_mp *mp,
        ActrLib_VDMON_stat *stat,
        sint32 Dt
);
#endif/*(COL_ACTRTEMPMODELAVL_FEAT == 1)*/

#if (COL_HBR_FEAT ==1)

LOCAL_INLINE uint8 ActrLib_PwrStg_CJ230 (ActrLib_VDMON_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        DiaActr_ElecHBrdgDiagSigPrmClass_t const *HbrDiacal,
        uint8 stPwrStgDiaDis,
        ActrLib_VDMON_stat *stat,
        uint32 swtConf2_C,
        sint32 Dt
);
#endif /* (COL_HBR_FEAT ==1)*/

#if (COL_CJ945CAL_FEAT==1)

LOCAL_INLINE void ActrLib_PwrStg_CJ945(ActrLib_VDMON_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
		uint32 swtConf2_C,
#endif
        uint8 stPwrStgDiaDis,
        uint32 swtConf_C,
        sint32 Dt
);
#endif /* (ACTRLIB_CJ945CAL_SY==1)*/

#if ((COL_DIGCAL_FEAT) == 1)
LOCAL_INLINE sint16 ActrLib_DigStLin(ActrLib_VDMON_msg *msg,
        ActrLib_VDMON_stat *stat,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
		uint32 swtConf2_C,
#endif
        uint32 swtConf_C,
        sint32 Dt);
#endif



void ActrLib_VDMon( ActrLib_VDMON_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        DELib_ElecActr_Cal_t const *cal,
        uint32 swtConf_C,

        uint32 swtConf2_C,

        ActrLib_VDMON_mp *mp,
        ActrLib_VDMON_stat *stat,
        DevLib_PWMOutPar_t const *pwmout,
#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
        DELib_TempModelEEP_t *TempModelEEP,
#endif
        sint32 Dt)
{
    sint16 rCmdNrm_Cur[5];
    sint16 uMaxPhysSRCMin;
    sint16 uMinPhysSRCMax;
    sint16 rDesValOBD;
    sint16 rCmdNrm;
    sint16 rActNrm;
    uint8 stPwrStgDis; /* Status of power stage ENABEL/DISABEL         */
    uint8 stPwrStgDiaDis; /* Status of power stage diagnosis ENABLE/DISABLE  */
    uint8 stActrTmp; /* Signal quality                              */
    uint8 stHBrgSigQual; /* Signal Quality from H-Bridge Diagnosis      */
    uint8 stHbrgDiag; /*Gives status whether Hbrige is controlled by DEDia or DE;True -> Hbr is controlled by dedia */
    uint8 stPWMDiag; /*gives status whether the PWM powerstage is in error*/
    bool stPhysSRCMin;
    bool stPhysSRCMax;
	bool    stActrActv;
	DELib_Snsr_Info Engtemp_Snsrinfo;
	DELib_Snsr_Info Exhtemp_Snsrinfo;
	DELib_Snsr_Info Airtemp_Snsrinfo;
#if (COL_ELECACTRATSRLS_FEAT == 1)
	bool    stATSRls;
	sint16  TECUt_loc;
	bool	stCldStrt;
#endif
#if (COL_ELECACTRCLDSTRT_FEAT == 1)
	sint16	tiAftStrt;
	sint16	tEngCld;
#endif
	uint8	stDSQActr;

    //Actr_HBrgLoc.stPsShOff = FALSE;
    stHbrgDiag = FALSE; /*Gives status that Hbrige is controlled by DE*/
    stPWMDiag = FALSE; /*Gives status that PWM power stage condtion*/
#if (COL_ELECACTRATSRLS_FEAT == 1)
	stCldStrt = FALSE; /*Gives status that cold start condtion*/
#endif
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
    uint8 bpMSErr_u8; /* Local variable for fault coupling                    */
#endif

    /* Reset _mp for PostDrv Delay */
    mp->stOLXPostDrv_mp = FALSE;
	stDSQActr = cal->DSQActrAbsnt_C;

    /*******************************************************************************************************************/
    /*       #        # # #  # # # # #  # # #        # # # #  #       # # # #     # # #        # #      # # # # # # #  */
    /*      # #     #            #      #    #       #        #       #         #              # ##     # #     #      */
    /*     #   #    #            #      #    #       #        #       #        #               # # #    # #     #      */
    /*    #     #   #            #      #   #  ####  #        #       #        #         ####  # #  #   # #     #      */
    /*   # # # # #  #            #      # #          # # #    #       # # #    #               # #   #  # #     #      */
    /*   #       #  #            #      #   #        #        #       #        #               # #    # # #     #      */
    /*   #       #  #            #      #    #       #        #       #         #              # #     ## #     #      */
    /*   #       #    # # #      #      #     #      # # # #  # # # # # # # #     # # #        # #      # #     #      */
    /*******************************************************************************************************************/

    /**************************************************************************************************/
    /********************************* Initialisation Begin *******************************************/
    /**************************************************************************************************/

#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    if ( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP) )
    {
        mp->facClgEngEnvCrvIn_mp = 0;
    }

#endif

    /**************************************************************************************************/
    /********************************* Initialisation End *********************************************/
    /**************************************************************************************************/

	DELib_Snsr_Read(cal->numEngDaTempDesVal_C, &Engtemp_Snsrinfo);
	DELib_Snsr_Read(cal->numExhTempDesVal_C, &Exhtemp_Snsrinfo);
	DELib_Snsr_Read(cal->numAirTempDesVal_C, &Airtemp_Snsrinfo);
    /* Copy Info from stMon2 to stMon */
    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_OPN_COPY_BP, (SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_OPN_BP)));
    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_CLSD_COPY_BP, (SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_BP)));

    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_AIRTEMP_BP, SrvB_IntervalClosed_S32_B(cal->tAirSysFldMin_C,
                    Airtemp_Snsrinfo.phyval,
                    cal->tAirSysFldMax_C ));

    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_EXHTEMP_BP, SrvB_IntervalClosed_S32_B(cal->tExhFldMin_C,
                    Exhtemp_Snsrinfo.phyval,
                    cal->tExhFldMax_C));

    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_ENGTEMP_BP, SrvB_IntervalClosed_S32_B(cal->tEngDaFldMin_C,
                    Engtemp_Snsrinfo.phyval,
                    cal->tEngDaFldMax_C ));

    /* Set quality OK(Throttle valve can be controlled based on the control value) */
    stActrTmp = DSM_QUAL_ALL_OK;
    stHBrgSigQual = DSM_QUAL_ALL_OK;

    /**********************************************************************************************
     * Distance counter- calculation START
     */
    /*Check if the acutator is replaced, if yes, then reset counter.*/
    if ( SrvB_GetBit(msg->stMonmsgVdSens, DELIB_ELECACTR_STMONVDSENS_RESETLRN_BP))
    {
        msg->cntActrDst = 0;
    }
    /*Counter increase*/
    if ( ( (((sint32)(msg->GlbDa_lTotDst / 1000)) % 500) == 0) &&
            (SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_DST_CTR_INC_BP)) &&
            (msg->cntActrDst < 255) )
    {
        (msg->cntActrDst)++;
    }

    /*Set status bit to indicate the possibility of counter increase.*/
    SrvB_PutBit( *msg->stMonmsg, DELIB_ELECACTR_STMON_DST_CTR_INC_BP, ( ((((sint32)(msg->GlbDa_lTotDst / 1000)) % 500) == 499) ? 1 : 0 ) );
    /* Distance counter - calculation END
     ***********************************************************************************************/

    /* Perform SRC check and offset learning only if sensor is present */
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) ||
            SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP) ||
            SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        /* if there is no ADC error and no sensor supply error do SRC                             */
        if( msg->stADCFIDErr && DSM_GetDscPermission(msg->sspMon) )
        {
            uMaxPhysSRCMin = msg->sensCal->uRawMinMechBnd_C;
            uMinPhysSRCMax = msg->sensCal->uRawMaxMechBnd_C;
            stPhysSRCMin =(bool)((msg->uRaw > msg->sensCal->uMin_C) && (msg->uRaw < uMaxPhysSRCMin));
            stPhysSRCMax =(bool)((msg->uRaw < msg->sensCal->uMax_C) && (msg->uRaw > uMinPhysSRCMax));

            /* perform the Phys SRC_Min error check and error debouncing */
            PARAM_UNUSED( DSM_DebRepCheck(msg->physSrcMin
                            ,(stPhysSRCMin ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                            ,0
                            ,(uint32)Dt));

            /* perform the Phys SRC_Max error check and error debouncing */
            PARAM_UNUSED( DSM_DebRepCheck(msg->physSrcMax
                            ,(stPhysSRCMax ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                            ,0
                            ,(uint32)Dt));
        }
        else
        {
            /* if ADC or sensor supply error then reset debouncing                                */
            DSM_ResetDebounce(msg->physSrcMin);
            DSM_ResetDebounce(msg->physSrcMax);
        }

        /* collect faults */
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PHYSRCMIN_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->physSrcMin)));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PHYSRCMAX_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->physSrcMax)));
        }

        /* WORKARAOUND -> Copy fault state back from stMon2 */
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_SRCMIN_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    (SrvB_GetBit(msg->stMon2msg,DELIB_ELECACTR_STMON2_DFC_SRCMIN_BP)));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_SRCMAX_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    (SrvB_GetBit(msg->stMon2msg,DELIB_ELECACTR_STMON2_DFC_SRCMAX_BP)));
        }
}
#endif
    }
    /* Digital input for status line diagnosis is present */
#if ((COL_DIGCAL_FEAT) == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_DIGCAL_BP))
    {
        mp->tmrStLn_mp = ActrLib_DigStLin(msg,
                stat,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                MSErrCal,
				swtConf2_C,
#endif
                swtConf_C,
                Dt);

    }
#endif

    /*
     ***************************************************************************************************
     * Power stage/Power stage diagnosis ENABLE/DISABLE
     ***************************************************************************************************
     */
    /* Disabling of power stage diagnosis */
    stPwrStgDiaDis = (uint8)((msg->DevLib_stPwrStgEnaCond_loc & cal->stPwrStgDiaDis_C) > 0);

    /* Disabling of power stages */
    stPwrStgDis = (uint8)((msg->DevLib_stPwrStgEnaCond_loc & cal->stPwrStgDis_C) >0);
    /*
     ***************************************************************************************************
     * Switching between power stages
     ***************************************************************************************************
     */
    SrvB_ClrBit(*msg->stMonmsg,DELIB_ELECACTR_STMON_PSSHOFF_BP );
    SrvB_ClrBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_PSCTRLOUT_BP);

#if ((COL_HBR_FEAT) == 1)
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HBR_BP))
    {
        stHBrgSigQual = ActrLib_PwrStg_CJ230(
                msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                MSErrCal,
#endif
                msg->HbrDiacal,
                stPwrStgDiaDis,
                stat,

                swtConf2_C,
                Dt);
    }
#endif

#if ((COL_CJ945CAL_FEAT) == 1)
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_CJ945_BP))
    {
        ActrLib_PwrStg_CJ945 (msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                MSErrCal,
				swtConf2_C,
#endif
                stPwrStgDiaDis,
                swtConf_C,
                Dt
        );

    } /* cJ945 */
#endif

    /* Extend AfterRun if requested */
    if(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP))
    {
        /* Set _mp for PostDrv Delay */
        mp->stOLXPostDrv_mp = TRUE;
        #if(ECU_GENR_SY != 6)
        SyC_WaitPostDrv ();
		#endif
    }
	/* ***************************************************************************** */
    /*             			DSQ interface for ActrActv                               */
    /* ***************************************************************************** */
	
	stActrActv =  SrvB_GetBitU32_B(swtConf_C, ACTR_SWTCONF_ENABLE_31);
	
	if(stActrActv)
	{
		stDSQActr = cal->DSQActrPrs_C;
	}
	DSM_RepSignalQuality(msg->dsqactr, stDSQActr);	

#if (COL_ELECACTRATSRLS_FEAT == 1)	

	if (SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_ATSRLS_BP))
	 {
	
#if(TECU_TMSGFMT_SC == 2)
	 {
		TECUt_loc = msg->TECU_t_loc[msg->numECUTSel_C];
	 }
#else
	 {
		TECUt_loc = msg->TECU_t_loc;
	 }
#endif
	 
	 msg->ATSParam.TECU_t_loc = TECUt_loc;
	 }
	 #endif

#if (COL_ELECACTRCLDSTRT_FEAT == 1)       
     if (SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_CLDSTRT_BP))
	 {
		 tiAftStrt = SrvX_IpoCurveS16(msg->EnvT_t_loc, msg->tiAftStrtElec_CUR);
		 tEngCld = SrvX_IpoCurveS16(msg->EnvT_t_loc, msg->tEngCld_CUR);

#if (COL_ELECACTRATSRLS_FEAT == 1)		 
		 stCldStrt = DELib_GlbDef_CldStrt ( *msg->CldStrtCal,
											&msg->CldStrtParam,
											tEngCld,
											tiAftStrt );
#else
		 (void)DELib_GlbDef_CldStrt ( *msg->CldStrtCal,
											&msg->CldStrtParam,
											tEngCld,
											tiAftStrt );
#endif
	 }
#endif

#if (COL_ELECACTRATSRLS_FEAT == 1)

	if (SrvB_GetBitU32_B(swtConf2_C, ACTR_SWTCONF2_ATSRLS_BP))
	 {
	 
	 stATSRls = DELib_GlbDef_ATSRls (  	*msg->ATSCal, 
										&msg->ATSParam,
										stActrActv,
										stCldStrt );
	 
	 ATS_UpdEnaCond (stATSRls, msg->o_p_Ats);
	 
	 ATS_UpdEnaCond (stATSRls, msg->lrn_o_p_Ats);
	 
	 ATS_UpdEnaCond (stATSRls, msg->dtyCyc_o_p_Ats);
	 
	 }
	 #endif


    /* Evaluate the signal quality */
    if(ATS_GetStatus(msg->o_p_Ats) == ATS_ST_ACT )
    {
        /* Actuator test active - the actuator is not controllable for the control function */
        stActrTmp = DSM_QUAL_TESTER;
    }
    else if(ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT)
    {
        /* Actuator test active - the actuator is not controllable for the control function */
        stActrTmp = DSM_QUAL_TESTER;
    }
    else if(ATS_GetStatus(msg->dtyCyc_o_p_Ats) == ATS_ST_ACT )
    {
        /* Actuator test active - the actuator is not controllable for the control function */
        stActrTmp = DSM_QUAL_TESTER;
    }

#if (COL_ETCACTRTST_FEAT == 1)
    else if ((SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                    SrvB_GetBit(msg->stTst , ACTR_TSTACTV_BP)))
    {
        stActrTmp = DSM_QUAL_TESTER;
    }
#endif

#if(COL_ETCACTROFSLRN_FEAT == 1)
    else if ((SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTROFSLRNACTV_BP)&&
                    SrvB_GetBit(msg->stTstrOfsLrn , ACTR_ETCOFSLRNACTV_BP)))
    {
        stActrTmp = DSM_QUAL_TESTER;
    }
#endif
    else
    {
        /* Is a battery voltage within limits? */
        if ((msg->DevLib_stPwrStgEnaCond_loc & DEVLIB_BATT_ERR_BMSK) == 0)
        {
            /* If battery voltage correction in not done when it is required */
            if ( (SrvB_GetBit(msg->DevLib_stPwrStgEnaCond_loc,DEVLIB_PSDISBL_BATTCORFAC_BP) != FALSE )
                    &&(pwmout->swtBattCor_C == FALSE)
            )
            {
                /* Actuator can exhibit a reduced performance - but it was decided by application */
                stActrTmp = DSM_QUAL_2;
            }
        }
        else
        {
            /* Battery voltage is HIGH/LOW- The actuator may exhibit a reduced performance! */
            stActrTmp = DSM_QUAL_REDUCED;
        }
    }
#if ((COL_HBR_FEAT) == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HBR_BP))
    {
        /*check if Hbridge is controlled by DEDia*/
        /*MISRA RULE 12.4 VIOLATION: Both functions returns only the status of Powerstages
         hence it ok to have both functions in logical OR statement*/
        if((DiaActr_ElecHBrdgDiag_GetDiagCtrl((stat->HbrgSig))!=0) || (Hbr_GetStatus(msg->sig_O_P_HBR)==0xFF))
        {
            stHbrgDiag = TRUE;
            SrvB_SetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_PSCTRLOUT_BP);
        }

    }
#endif
#if ((COL_CJ945CAL_FEAT) == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_CJ945_BP))
    {
		if (DiaActr_ElecPsDiag_EvlnShtOff(msg->psDiag))
		{
		stPWMDiag = TRUE;
		}
	}
#endif

    /* Check if  Power Stage is disabled */
    if ( (stPwrStgDis) || /* Powerstage shutoff by application */
            (stHbrgDiag) || /* Power stage is controlled by DEDia for diagnosis or due to error*/
            (stPWMDiag)||/*PWM power stage is in error*/
            (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKPLS_BP)) || /* Spring Break detection active*/
            ((!DSM_GetDscPermission(msg->FIdActrOff)) && (!SrvB_GetBit(msg->stMon2msg,DELIB_ELECACTR_STMON2_DFLMOV_BP))))

    {

        SrvB_SetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_PSSHOFF_BP);
	if(!stHbrgDiag) /*Signal quality updated by DEDia for Hbrigde diagnosis*/
        {
		stActrTmp = DSM_QUAL_INVALID;
        }

    }

	#if ((COL_HBR_FEAT) == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_HBR_BP))
    {
	//If the chip is disabled then switch off the Powerstage instead of doing freewheeling
		if(SrvB_GetBit(*msg->stMonmsg,DELIB_ELECACTR_STMON_ICDIS_BP))
		{
		  PARAM_UNUSED(Hbr_SwitchOff(msg->sig_O_P_HBR))
		}
	}
	#endif //COL_HBR_FEAT == 1



    /* reported signal quality should be the worst value among the valve and power stage errors */
    stActrTmp = SrvB_Max_U8(stActrTmp, stHBrgSigQual);

    /* DSQ setting for Smart Device */
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_DIGCAL_BP))
    {
        if(DSM_GetDebStatus(msg->stLnSig) & (DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK))
        {
            stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_INVALID);
        }
        // erst bei entprellten Fehler setzen ????? Wenn ja, welcher Wert in der Vorentprellung?
    }

#if ((ACTRLIB_DSQSET_SY) == 1)
    /* Set DSQ to reduced actuator availability during active clean and verify function */
    if(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_CLEANVERIFYACTV_BP) ||(!SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_INIEND_BP))|| !SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP))
    {
        /* set signal quality to reduced actuator availability */
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_10);
    }

    if(SrvB_GetBit(msg->stMon3msg,DELIB_ELECACTR_STMON3_DESVALOSCI_ACTV_BP)||SrvB_GetBit(msg->stMon3msg,DELIB_ELECACTR_STMON3_MULHYSACTV_BP))
    {
        /* set signal quality to reduced actuator availability */
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_1);
    }
    if(SrvB_GetBit(msg->stMon3msg,DELIB_ELECACTR_STMON3_DESVALLIM_BP))
    {
        /* set signal quality to reduced actuator availability */
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_5);
    }
    if(SrvB_GetBit(*msg->stMonmsg,DELIB_ELECACTR_STMON_GOVDVT_BP))
    {
        /* set signal quality to reduced actuator availability */
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_12);

    }
    if(SrvB_GetBit(msg->stMon2msg,DELIB_ELECACTR_STMON2_IEFFLIMITACTV_BP))
    {
        stActrTmp = SrvB_Max_U8(stActrTmp,DSM_QUAL_REDUCED);
    }
#endif

    /*Fid used to identify whether the actuator quality is invalid or reduced*/
    if(!DSM_GetDscPermission(msg->QlyReduced))
    {
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_REDUCED);
    }
    if(!DSM_GetDscPermission(msg->QlyInvalid))
    {
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_INVALID);
    }
    /* Fail Safe */
    /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
    if (!SrvB_SwitchHystLR_S32_B(msg->uBattU, cal->uFailSafeBattMin_C , cal->uFailSafeBattMax_C, &stat->stFailSafe))
    {
        SrvB_SetBitU32(msg->stMonmsg, DELIB_ELECACTR_STMON_FAILSAFEACTV_BP); 
	
        PARAM_UNUSED( DSM_DebRepCheck(msg->FailSafeActv
                        ,DSM_CHECK_RESULT_DEF
                        ,0
                        ,(uint32)Dt))
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_10);
    }
    else
    {
        SrvB_ClrBitU32(msg->stMonmsg,DELIB_ELECACTR_STMON_FAILSAFEACTV_BP);
        PARAM_UNUSED( DSM_DebRepCheck(msg->FailSafeActv
                     ,DSM_CHECK_RESULT_OK
                     ,0
                     ,(uint32)Dt))
    }
    if(SrvB_GetBitU32_B(msg->stMon3msg, DELIB_ELECACTR_STMON3_FAILSAFERMPACTV_BP))
    {
        stActrTmp = SrvB_Max_U8(stActrTmp, DSM_QUAL_REDUCED);	
    }

    /* Report the Signal Quality to the DSM */
    DSM_RepSignalQuality(msg->actr,stActrTmp);

    /*********** Master/Slave specific code ***********/
#if HESRV_HETYP_SY == HESRV_MASTERSLAVE
    *msg->stActrmsg = stActrTmp;
#endif
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FAILSAFEACTV_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->FailSafeActv)));
        }
}
#endif
    /*
     ****************************************************************************************************
     * Begin - Enable governor deviation monitoring(GDMon) block
     ****************************************************************************************************
     */

    if((!(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP))) ||
            ((msg->posGovCal->swtGovByp_C & 0x01)!=FALSE) ||
            (!DSM_GetDscPermission(msg->frzVal) && ((msg->posGovCal->swtGovByp_C & 0x02)!=FALSE)))
    /* if there is governor bypass */
    {
        /* Deactivate monitoring */
    }
    else /* no governor bypass */
    {
        /*
         ****************************************************************************************************
         * Begin - I-Eff monitoring
         ****************************************************************************************************
         */
        if(!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_RLSACT_BP))
        {
            PARAM_UNUSED( DSM_DebRepCheck( msg->CurrLim
                            ,(SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_IEFFLIMITACTV_BP)) ?
                            DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                            ,0
                            ,(uint32)Dt
                    ));
        }

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_CURRLIM_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->CurrLim)));
        }
}
#endif

    }
#if (COL_GOVDVTMONCAL_FEAT == 1)
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_GOVDVTMON_BP))
    {
        ActrLib_GovDvtMon(msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                MSErrCal,
#endif
                cal,
                swtConf_C,

                swtConf2_C,

                stat,
                mp,
                Dt
        );
    }
#endif

    /**************************************/
    /* Function to count temporary errors */
    if((!DSM_GetDscPermission(msg->FIdTmpErrCnt)) && (!SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_TEMPERR_BP)))
    {
        stat->ctTempErr++;
        SrvB_StartSWTmrS16(&stat->tmrTempErrOk);
    }

    if(DSM_GetDscPermission(msg->FIdTmpErrCnt))
    {
        if(!SrvB_TestSWTmrS16(&stat->tmrTempErrOk))
        {
            if(SrvB_DiffSWTmrS16(&stat->tmrTempErrOk) >= cal->tiTempErrOk_C)
            {
                stat->ctTempErr = 0;
                SrvB_StopSWTmrS16(&stat->tmrTempErrOk);
            }
        }
    }

    DSM_RepCheck( msg->DfcTmpErr
            ,((stat->ctTempErr >= cal->numTempErrDef_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
            ,DSM_TST_READY
            ,((stat->ctTempErr >= cal->numTempErrDef_C) ? DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00)
            ,0 );

    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_TEMPERR_BP, (!DSM_GetDscPermission(msg->FIdTmpErrCnt)));
    /**************************************/
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_TMPERR_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->DfcTmpErr)));
    }
    }
#endif

    /***************************************************************************************************/
    /****************************** OBD ****************************************************************/
    /***************************************************************************************************/
    if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP))
    {
        /*************************************** BEEHR ********************************************/
        if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_COMBINEDACTUATOR))
        {
            rDesValOBD = SrvB_Abs_S32_S16(msg->rDesVal);
        }
        else
        {
            rDesValOBD = msg->rDesVal;
        }
        /******************************************************************************************/

        /***************************Calculate normalised Desired Value ****************************/
        if (SrvB_GetBit(cal->swtNrmInv_C, ACTR_CMDNRM_INV_BP))
        {
            /* MISRA RULE 10.1 VIOLATION: */
            rCmdNrm = (sint16)PRC_100 - rDesValOBD;
        }
        else
        {
            rCmdNrm = rDesValOBD;
        }
        /* MISRA RULE 10.1 VIOLATION: */
        rCmdNrm = SrvB_RangeLimiter_S16( rCmdNrm, PRC_ZERO, PRC_100);
    }
    else
    {
        /* get commanded value from cure */
        rCmdNrm_Cur[0] = 2;
        rCmdNrm_Cur[1] = pwmout->rMin_C;
        rCmdNrm_Cur[2] = pwmout->rMax_C;

        if (SrvB_GetBit(cal->swtNrmInv_C,ACTR_CMDNRM_INV_BP) )
        {
            rCmdNrm_Cur[3] = PRC_100;
            rCmdNrm_Cur[4] = PRC_ZERO;
        }
        else
        {
            rCmdNrm_Cur[3] = PRC_ZERO;
            rCmdNrm_Cur[4] = PRC_100;
        }
        rCmdNrm = SrvX_IpoCurveS16(msg->rPs,rCmdNrm_Cur);
    }

    *msg->rCmdNrm = (uint8)SrvB_MulDiv_S32S32S32_S16(rCmdNrm, MAXUINT8, PRC_100);

    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ADCSENSCAL_BP) ||
            SrvB_GetBit(swtConf_C, ACTR_SWTCONF_SENTCAL_BP) ||
            SrvB_GetBit(swtConf_C, ACTR_SWTCONF_PWMIN_BP))
    {
        if ( SrvB_GetBit(cal->swtNrmInv_C, ACTR_ACTNRM_INV_BP) )
        {
            /* invert rActNrm                                                                      */
            /* MISRA RULE 10.1 VIOLATION: */
            rActNrm = (sint16)PRC_100 - msg->rSens;
        }
        else
        {
            /* no invert rActNrm                                                                   */
            rActNrm = msg->rSens;
        }
        /* MISRA RULE 10.1 VIOLATION: */
        rActNrm = SrvB_RangeLimiter_S16(rActNrm, PRC_ZERO, PRC_100);

        if ( SrvB_GetBit(cal->swtNrmInv_C, ACTR_NRM_INV_BP) )
        {
            /* invert rNrm                                                                         */
            *msg->rNrm = SrvB_Sub_S32S32_S16(PRC_100,SrvB_MulDiv_S32S32S32_S16(msg->uRaw, PRC_100,msg->sensCal->uRefSens_C));
        }
        else
        {
            /* no invert rNrm                                                                      */
            *msg->rNrm = SrvB_MulDiv_S32S32S32_S16(msg->uRaw, PRC_100,msg->sensCal->uRefSens_C);
        }

        *msg->rActNrm = (uint8)SrvB_MulDiv_S32S32S32_S16(rActNrm, MAXUINT8, PRC_100);

        /***************************Calculate normalised GovDvt ***********************************/
        if (*msg->rCmdNrm == 0)
        {
            if (*msg->rActNrm == 0)
            {
                *msg->rGovDvtNrm = 128; /* 128 represents 0% for rGovDvtNrm */
            }
            else
            {
                *msg->rGovDvtNrm = 255; /* In this case OBD wants 99,2% on rGovDvtNrm --> Only 99.19% hardcoded possible */
            } /* Hardconded to save an additional systemconstant - like done in airctl_mon_priv.h*/
        }
        else
        {
            /* Calculate normalised GovDvt
             *
             *                        (actual value - desired value)   * 100 %
             *  ActrLib_rGovDvtNrm = -----------------------------------------
             *                                desired value
             */
            *msg->rGovDvtNrm = SrvB_Add_S32S32_U8(SrvB_MulDiv_S32S32S32_S16( SrvB_Sub_S32S32_S16( (sint16)*msg->rActNrm , (sint16)*msg->rCmdNrm ),
                            128, (sint16)*msg->rCmdNrm ), 128);
        }
    }
    /***************************************************************************************************/
    /****************************** END OBD ************************************************************/
    /***************************************************************************************************/
    /*ActrElec_rActTst to provide the actual position of the actuator according to the "Air System" convention*/

    *msg->rActTstmsg = SrvX_IpoCurveS16(msg->rAct,msg->rActTst_CUR);

    /************************ TEMPERATURE MODEL FOR ACTUATORS - Start *****************************/
    /****** DC motor housing temperature calculation *******/

#if ((COL_ACTRTEMPMODELAVL_FEAT) == 1)
    if ( SrvB_GetBit(swtConf_C, ACTR_SWTCONF_ACTRTEMPMODEL_BP) )
    {

        ActrLib_HsngTempModel(msg, /* Message structure                  */
                TempModelEEP, /* EEP Structure                      */
                mp, /* Measuring point Structure          */
                stat, /* static variable structure          */
                Dt
        );

    }
#endif
    /************************ TEMPERATURE MODEL FOR ACTUATORS - End *******************************/

    /* Update old status into static variable */
    (stat->stSyCSubOld) = (msg->stSycSub);

    if(!DSM_GetDscPermission(msg->FidCtrlErr)) //check for all powerstage, jammedvalve, all actuator errors
    {
        *msg->stCtrl = 0x03;
    }
    else if((!(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP)) ||
                    /* MISRA RULE 12.6 VIOLATION: */
                    (!DSM_GetDscPermission(msg->frzVal) && (msg->posGovCal->swtGovByp_C & 0x02))) || //check for openloop operation
            (msg->posGovCal->swtGovByp_C & 0x01) ||
            SrvB_GetBit(msg->stMon2msg , DELIB_ELECACTR_STMON2_RLSDIR_BP))
    {
        *msg->stCtrl = 0x01;
    }
    else
    {
        *msg->stCtrl = 0x02;
    }

}

#if (COL_ACTRTEMPMODELAVL_FEAT == 1)

void ActrLib_TempModel_Init( ActrLib_VDMON_msg *msg,
        const DELib_TempModelEEP_t *TempModelEEP,
        ActrLib_VDMON_stat *stat
)
{
    uint16 stEepRead;
    sint16 tDiffEng; /* Variable to hold the engine temp diff w.r.t temp at previous engine off */
    sint16 tDiffEnvTEng;

    tDiffEng = 0;
    stEepRead = Eep_ReadBlockStatus(EEP_DELIB_TENGOFF_S16);
    /* Read the engine temp at previous engine off into ActrElec_tEngOff */
    if(  (EEP_READRAM_I_SUCCEEDED != Eep_ReadRam( EEP_DELIB_TENGOFF_S16, &tDiffEng )) /*If reading was not ok*/
	   ||((stEepRead & EEP_STAT_INI_RUN_MSK) == 0) /*Rom->Ram transfer was not ok during Ini*/
	   ||((stEepRead & EEP_STAT_INI_ORGVAL_MSK) == 0) /*Not the original values were transferred (e.g. replacement was used)*/
	   #if DELIB_DBG_SC > 0
	   || (SrvB_GetBit(msg->swtEepDbg_C, DELIB_EEPDBG_READTENGOFF_BP) != 0)
	   #endif
      )
    {
        tDiffEng = msg->EnvT_t_loc;
    }
	(*( msg->tEngOff ) ) = tDiffEng;

    /* Calculate the difference between the engine temp at previous engine off and current temp */
    tDiffEng = SrvB_Max_S16( SrvB_Sub_S32S32_S16( tDiffEng, (msg->tEngDaEng) ), ZERO );
    tDiffEng = SrvB_Add_S32S32_S16( tDiffEng, TEMP_CELS_ZERO);
    stat->tDiffEng = tDiffEng;

    /* Check whether the engine was switched off for a short time */
    if(( ( tDiffEng <= ( msg->TempModelCal->tDiffEngMin_C ) ) != FALSE ) && (DSM_GetDscPermission(msg->FidTempMdlEEPErr)))
    { /* If the engine was switched-off for a short time then intialise the integrator with
     temperature at previous engine off which is stored in EEPROM */
        tDiffEnvTEng = (TempModelEEP->tArmtrOff_s16);
        tDiffEng = (TempModelEEP->tHsngOff_s16);
        (*(msg->tArmtrInit)) = tDiffEnvTEng;
        (*(msg->tHsngInit)) = tDiffEng;

        *msg->dHtArmtrIntState = PWR_W_ZERO;
        stat->tHsngIntState = PWR_W_ZERO;

        /* Activating temperature model*/
        (*(msg->stTempModActv ) ) = TRUE;
    }
    else
    /* If the engine was switched-off for long duration then no need to intialize the integrator or
     activate temperature model */
    {
        (*(msg->stTempModActv ) ) = FALSE;
        (*(msg->tArmtrInit)) = TEMP_CELS_ZERO;
        (*(msg->tHsngInit)) = TEMP_CELS_ZERO;

    }
    SrvB_StopSWTmrS16(&stat->tmrstTempModActv);
    SrvB_StopSWTmrS32(&stat->tmrstEngTempGrad);
    stat->tEngTempGrad = 0;
    stat->tEngGradOld = TEMP_CELS_ZERO;

}

#endif //#if (COL_ACTRTEMPMODELAVL_FEAT == 1)
#if ((COL_DIGCAL_FEAT) == 1)

LOCAL_INLINE sint16 ActrLib_DigStLin(ActrLib_VDMON_msg *msg,
        ActrLib_VDMON_stat *stat,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
		uint32 swtConf2_C,
#endif
        uint32 swtConf_C,
        sint32 Dt)
{
    uint8 sig_error; /* Local variable for sig error                */
    uint8 npl_error; /* Local variable npl error                    */
    uint8 govdvt_error; /*Local variable for governor deviation*/
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint8 bpMSErr_u8; /* Local variable for fault coupling                    */
#endif

    /* Set sig and npl error as ok */
    sig_error = DSM_CHECK_RESULT_OK;
    npl_error = DSM_CHECK_RESULT_OK;
    govdvt_error = DSM_FAULT_PERCENT_00;
    SrvB_ClrBit(*msg->stMonmsg,DELIB_ELECACTR_STMON_SIGERR_BP); /*Clear bit for SIGNAL ERROR*/

    /* State machine for status line diagnosis */
    switch(*msg->stmsg)
    {
        /* reading first digital value */
        case ACTR_STATUSLINE_READING_FIRST_VALUE:
        /* if reset occured (not power on reset) */
        if((Reset_dActEnvSWReset_ps->dResetType_u16 != SWRESET_POWERON_E) ||
                (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_STLNALVTSTSKIP_BP))
        )
        {
            /* Change state to reset debounce */
            *msg->stmsg = ACTR_STATUSLINE_WAITING_FOR_DEBOUNCE_TIMER;

            /* Start a timer for reset debouncing */
            SrvB_StartSWTmrS16(&stat->tmrStLn);
        }
        /* if status line is high -> defect */
        else if (*msg->stLnActr != FALSE)
        {
            /* Status line defect */
            *msg->stmsg = ACTR_STATUSLINE_DEFECT;

        }
        /* if status line is low -> start timer and change status */
        else
        {
            /* Wait for status line to be high */
            *msg->stmsg = ACTR_STATUSLINE_WAITING_FOR_HIGH;

            /* Start timer for waiting for high on status line */
            SrvB_StartSWTmrS16(&stat->tmrStLn);
        }
        break;

        /* Waiting for debounce timer */
        case ACTR_STATUSLINE_WAITING_FOR_DEBOUNCE_TIMER:
        /* Debounce timer has elapsed */
        if (SrvB_DiffSWTmrS16(&stat->tmrStLn) >= msg->digCal->tiDebRst_C)
        {
            /* Change status to throttle OK */
            *msg->stmsg = ACTR_STATUSLINE_ACTUATOR_OK;

            /*Restart timer to measure LOW time*/
            SrvB_StartSWTmrS16(&stat->tmrStLn);
        }
        break;

        /* Waiting for high state */
        case ACTR_STATUSLINE_WAITING_FOR_HIGH:
        /* Timer is running */
        if (!SrvB_TestSWTmrS16(&stat->tmrStLn))
        {
            /* Time has elapsed the threshold */
            if (SrvB_DiffSWTmrS16(&stat->tmrStLn) >= msg->digCal->tiStLnLo_C)
            {
                /* Stop timer and staus is set to defect */
                *msg->stmsg = ACTR_STATUSLINE_DEFECT;

                /* Stop timer */
                SrvB_StopSWTmrS16(&stat->tmrStLn);
            }
        }
        /* Line is high */
        if (*msg->stLnActr != FALSE)
        {
            /* Change state to wait for end of high */
            *msg->stmsg = ACTR_STATUSLINE_WAIT_FOR_END_OF_HIGH;

            /* Start timer for the above wait */
            SrvB_StartSWTmrS16(&stat->tmrStLn);

        }
        break;

        /* waiting for line to go low */
        case ACTR_STATUSLINE_WAIT_FOR_END_OF_HIGH:
        /*if line goes low before the time stop timer and set status to defect*/
        if (*msg->stLnActr == FALSE)
        {
            /* Status is defective */
            *msg->stmsg = ACTR_STATUSLINE_DEFECT;

            /* Stop timer */
            SrvB_StopSWTmrS16(&stat->tmrStLn);
        }

        /* timer running and time elapsed is greater than threshold */
        if (!SrvB_TestSWTmrS16(&stat->tmrStLn))
        {
            /* Status line is remaining high */
            if (SrvB_DiffSWTmrS16(&stat->tmrStLn) >= msg->digCal->tiStLnHi_C)
            {
                /* status is OK and stop timer */
                *msg->stmsg = ACTR_STATUSLINE_ACTUATOR_OK;

                /*Restart timer to measure LOW time*/
                SrvB_StartSWTmrS16(&stat->tmrStLn);
            }
        }
        break;

        /*status is defect */
        case ACTR_STATUSLINE_DEFECT:
        /* Set npl error */
        npl_error = DSM_CHECK_RESULT_DEF;
        break;

        /* actuator valve is ok */
        case ACTR_STATUSLINE_ACTUATOR_OK:
        /* if line is false then throttle valve defect */
        if ( (*msg->stLnActr == SrvB_GetBit(swtConf_C, ACTR_SWTCONF_STLNACTRDFLVL_BP)) &&
                (SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_AIRTEMP_BP)) &&
                (SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_EXHTEMP_BP)) &&
                (SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_ENGTEMP_BP)) )
        {
            /* Throttle valve is defective */
            *msg->stmsg = ACTR_STATUSLINE_ACTUATOR_DEFECT;

            /* Set sig error */
            sig_error = DSM_CHECK_RESULT_DEF;

            /*Restart timer to measure LOW time*/
            SrvB_StartSWTmrS16(&stat->tmrStLn);
        }
        /* Status line is high */
        else
        {
            /*Reset governot deviation counter, if HIGH time is above threshold*/
            if (SrvB_DiffSWTmrS16(&stat->tmrStLn) > msg->digCal->tiGovDvtCntrRst_C)
            {
                *msg->cntrStLnGovDvt = 0;
                SrvB_StopSWTmrS16(&stat->tmrStLn);
            }
            /* Set no sig error */
            sig_error = DSM_CHECK_RESULT_OK;
        }
        break;

        /* if there is defect */
        case ACTR_STATUSLINE_ACTUATOR_DEFECT:
        /* if line goes high then throttle valve OK */
        if (*msg->stLnActr != SrvB_GetBit(swtConf_C, ACTR_SWTCONF_STLNACTRDFLVL_BP))
        {
            /*increase counter of governor devitaion if timer is within bounds*/
            if ( (SrvB_DiffSWTmrS16(&stat->tmrStLn) >= msg->digCal->tiStLnLoGovMin_C)
                 && /*If Actuator defect is debounced, then  dont increase the counter*/
                 (DSM_GetSFCDeb(DSM_GetCheckStatus(msg->stLnSig)) != DSM_DEBOUNCE_PERCENT_100)
                )
            {
                *msg->cntrStLnGovDvt = *msg->cntrStLnGovDvt + 1;
            }

            /*Check if counter threshold reached, then permanent governor deviation must be set.*/
            if (*msg->cntrStLnGovDvt > msg->digCal->cntrStLnGovDvt_C)
            {
                /*Permanent governor deviation*/
                *msg->stmsg = ACTR_STATUSLINE_GOVDVT_DEFECT;
                /*Set no sig error*/
                sig_error = DSM_CHECK_RESULT_OK;
            }
            else /*Threshold not reached, actuator ok*/
            {
                /* Throttle valve is OK */
                *msg->stmsg = ACTR_STATUSLINE_ACTUATOR_OK;

                /* Set no sig error */
                sig_error = DSM_CHECK_RESULT_OK;
                /*Start HIGH timer*/
                SrvB_StartSWTmrS16(&stat->tmrStLn);
            }
        }
        /* Status line is low */
        else
        {
            /* Set sig error */
            sig_error = DSM_CHECK_RESULT_DEF;
        }
        break;

        /*Permanent governor deviation detected*/    
        case ACTR_STATUSLINE_GOVDVT_DEFECT:
            /*Set permanent governor deviation error.*/
            govdvt_error = DSM_FAULT_PERCENT_100;
            SrvB_StopSWTmrS16(&stat->tmrStLn);
            break;
        
        /* Default state: Dont enter !!! */
        default:
        /* Status line defect */
        *msg->stmsg = ACTR_STATUSLINE_DEFECT;
        break;
    }

    if(msg->SyC_tiFrst10ms_loc < msg->digCal->tiMaxIni_C)
    {
        /* debounce for NPL error */
        PARAM_UNUSED(DSM_DebRepCheck(msg->stLnNpl,npl_error,0,(uint32)Dt));
        /*Bit to indicate signal status line error or not*/
        SrvB_PutBit(*msg->stMonmsg,DELIB_ELECACTR_STMON_SIGERR_BP,(sig_error!=0));
        /* debounce for signal error */
        PARAM_UNUSED( DSM_DebRepCheck(msg->stLnSig,sig_error,0,(uint32)Dt));
        
        /* debounce for governor deviation error */
        DSM_RepCheck(msg->stLnGovDvt
                     ,govdvt_error
                     ,DSM_TST_READY
                     ,((govdvt_error == DSM_FAULT_PERCENT_00) ? DSM_DEBOUNCE_PERCENT_00 : DSM_DEBOUNCE_PERCENT_100)
                     ,0
                    );
    }

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_STLNNPL_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->stLnNpl)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_STLNSIG_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->stLnSig)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_STLNGOVDVT_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->stLnGovDvt)));
    }	
}
#endif

    /*Store the actual value of the time to the MP*/
    if (SrvB_TestSWTmrS16(&stat->tmrStLn))
    {
        /*Timer is not running*/
        return 0;
    }
    else
    {
        /*Copy time to mp*/
        return SrvB_DiffSWTmrS16(&stat->tmrStLn);
    }
}
#endif /* ACTRLIB_DIGAVL_SY */

#if (COL_GOVDVTMONCAL_FEAT == 1)

LOCAL_INLINE void ActrLib_GovDvtMon(ActrLib_VDMON_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        DELib_ElecActr_Cal_t const *cal,
        uint32 swtConf_C,

        uint32 swtConf2_C,

        ActrLib_VDMON_stat *stat,
        ActrLib_VDMON_mp *mp,
        sint32 Dt
)
{

    SrvX_DebounceParam_t tiGovDvt; /* Debounce parameter for governor deviation   */
    sint16 rGovDvtZeroCross;
    sint16 rDvtMax;
    sint16 rDvtMin;
	sint16 tiDebGovDvtOk_loc;
	sint16 tiDebGovDvtDef_loc;
	SrvX_DebounceParam_t tiGovDvtTargetReach; /* Debounce parameter for governor deviation   */
	sint16 rCtlRngMax;
	sint16 rCtlRngMin;
	sint16 rDesVal;
	uint8 stGovDvtRngReac;
	#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
	SrvX_DebounceParam_t tiGovDvtMIL; /* Debounce parameter for governor deviation   */
	sint16 rDvtMinMIL = 0;
	sint16 rDvtMaxMIL = 0;
	bool stGovDvtMinMIL = FALSE;
	bool stGovDvtMaxMIL = FALSE;
	bool stGovDvtActv = TRUE;
	bool stJamVlvActv = TRUE;
	uint stMonMILDisblMsk; /* status of disable mask of GovDvt MIL DFC's*/
	#endif
    bool stTrnOnDly;
	bool stEngDa;
	bool stCoEng;
    bool stEnaMon = FALSE; /* TRUE => Enable monitoring                 */
	bool stGovDvtMin; /* TRUE = governor deviation present         */
    bool stGovDvtMax; /* TRUE = governor deviation present         */
    uint stMonDisblMsk; /* status of disable mask of GovDvt DFC's*/
    uint stJamVlvOpnDisblMsk; /* to store the status of disable mask of the jammed valve open DFC     */
    uint stJamVlvClsdDisblMsk; /* to store the status of disable mask of the jammed valve closed DFC  */
    DELib_Snsr_Info temp_info;
	DELib_Snsr_Info Engtemp_Snsrinfo;
	DELib_Snsr_Info Exhtemp_Snsrinfo;
	DELib_Snsr_Info Airtemp_Snsrinfo;
	sint32 tiAftStrtRed; /* time theshold for coldstart monitoring  */

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint8 bpMSErr_u8; /* Local variable for fault coupling                    */
#endif

//     if(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_GOVDVTMON_BP))
    {

        /*
         *****************************************************************************************************
         * GvnrDvt Calculation for GvnrDvt Monitoring
         *****************************************************************************************************
         */
		 rCtlRngMax = cal->rCtlRngMax_C;
		 rCtlRngMin = cal->rCtlRngMin_C;
		 /*Switch to a new threshold when ATS is active to control the deviation monitoring*/
		if(ATS_GetStatus(msg->lrn_o_p_Ats) == ATS_ST_ACT)
		{
		 rCtlRngMax = cal->rCtlRngMaxATS_C;
		 rCtlRngMin = cal->rCtlRngMinATS_C;
		}

		if( msg->govDvtMonCal->swtDesVal_C == 1)
		{
			rDesVal = msg->rGovDesVal;
		}
		else
		{
			rDesVal = msg->rDesVal;
		}
		*msg->rDesValFltMon = SrvX_PT1S16(SrvB_RangeLimiter_S16(rDesVal, rCtlRngMin, rCtlRngMax),
                &stat->rDesValFltMonPT1,
                msg->govDvtMonCal->tiDesValFltMon_C,
                Dt);

        *msg->rGovDvtFlt = SrvB_Sub_S32S32_S16((SrvB_RangeLimiter_S16( *msg->rDesValFltMon, rCtlRngMin, rCtlRngMax)),
                (SrvB_RangeLimiter_S16( msg->rActSign, rCtlRngMin, rCtlRngMax)));

		/*To check if the Actuator has reached its Target Position*/

		/* setting of debounce slope */
		SrvX_DebounceSetparam(&tiGovDvtTargetReach,
                    msg->govDvtMonCal->tidebActrPosReaOk_C,
					msg->govDvtMonCal->tidebActrPosReaDef_C);

		/*To set or heal the target position bit based on the debounce defect / ok times */
		stGovDvtRngReac = SrvX_Debounce((bool)(SrvB_Abs_S32_S16(*msg->rGovDvtFlt) > msg->govDvtMonCal->rGovDvtLimThd_C),
                        &stat->stGovDvtRngReac,
                        &tiGovDvtTargetReach,
                        DT);

		/*Information regarding the target postion reached*/
		SrvB_PutBitU32(msg->stMonmsg,DELIB_ELECACTR_STMON_TARPOSNREA_BP,(!stGovDvtRngReac));
        /*
         *****************************************************************************************************
         * GvnrDvt Zero Crossing Calculation
         *****************************************************************************************************
         */
        //BEEHR EEGR -> function has to move to PosGov -> Bit abwechselnd setzen und löschen oder durch GvnrDvtMin/Max ersetzen
        // Bei GvnrDvtMin/Max ist diese Funktion gar nicht mehr notwendig
        rGovDvtZeroCross = SrvB_Sub_S32S32_S16(msg->rDesVal, msg->rActSign);

        SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_GVNRDVTZEROCROSS_BP,
                (((rGovDvtZeroCross >= 0) && (stat->rGovDvtZeroCrossOld < 0)) ||
                        ((rGovDvtZeroCross < 0) && (stat->rGovDvtZeroCrossOld >= 0))));

        stat->rGovDvtZeroCrossOld = rGovDvtZeroCross;
        /*
         *****************************************************************************************************
         * Begin - Enable cold start detection block
         *****************************************************************************************************
         */
        rDvtMax = SrvX_IpoCurveS16(msg->rActSign,msg->rDvtMax_CUR);
        rDvtMin = SrvX_IpoCurveS16(msg->rActSign,msg->rDvtMin_CUR);
		#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
		if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_OBDRHU_BP))
		{
		rDvtMaxMIL	= SrvX_IpoCurveS16(msg->rActSign,msg->rDvtMaxMIL_CUR);
		rDvtMinMIL	= SrvX_IpoCurveS16(msg->rActSign,msg->rDvtMinMIL_CUR);
		}
		#endif
        DELib_Snsr_Read(msg->govDvtMonCal->numColdStrtTSel_C, &temp_info);
		DELib_Snsr_Read(msg->govDvtMonCal->numEngTemp_C, &Engtemp_Snsrinfo);
		DELib_Snsr_Read(msg->govDvtMonCal->numExhTemp_C, &Exhtemp_Snsrinfo);
		DELib_Snsr_Read(msg->govDvtMonCal->numAirTemp_C, &Airtemp_Snsrinfo);
        mp->tColdStrt_mp=temp_info.phyval;
		stEngDa = (bool)(Engtemp_Snsrinfo.phyval < SrvX_IpoCurveS16(msg->EnvT_t_loc, msg->tEngCld_CUR)); /*  Engine still cold             */
        tiAftStrtRed = SrvB_Mul_S32S32_S32((sint32)100, (sint32)(SrvX_IpoCurveS16(temp_info.phyval, msg->tiAftStrtRed_CUR)));
        stCoEng = (bool)(msg->CoEng_tiNormal_loc < ((uint32)((tiAftStrtRed >= 0) ? (uint32)tiAftStrtRed  : (uint32)0))); /*  Short time since engine start */
        if(		stEngDa && stCoEng &&
                (Exhtemp_Snsrinfo.phyval < msg->govDvtMonCal->tExhCld_C) && /* 2) Exhaust gas still cold        */
                (Airtemp_Snsrinfo.phyval < msg->govDvtMonCal->tAirSysFldMinCld_C) && /* 3) Intake air cold               */
                (msg->rAct < msg->govDvtMonCal->rActLow_C) && /* 4) Actuator near lower stop      */
                DSM_GetDscPermission(msg->govOnCld) && /* 6) No system fault               */
                (!SrvB_GetBit(*msg->stMonmsg ,DELIB_ELECACTR_STMON_GVNRDVTZEROCROSS_BP)) && /* 7) No sign change of GvnrDvt     */
                (!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_TEMPGOVOFF_BP))
        )
        {
            /*
             ****************************************************************************************************
             * Begin - Cold start monitoring
             ****************************************************************************************************
             */
            PARAM_UNUSED( DSM_DebRepCheck( msg->GovDvtCld
                            ,((*msg->rGovDvtFlt > rDvtMax) ||
                                    (*msg->rGovDvtFlt < rDvtMin)) ?
                            DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
                            ,0
                            ,(uint32)Dt
                    ));
        }
        else
        {
            DSM_ResetDebAndClearDFC(msg->GovDvtCld);
        }
		SrvB_PutBitU32(msg->stMonmsg, DELIB_ELECACTR_STMON_MONRLSENGONTIME_BP, (msg->CoEng_tiNormal_loc >= msg->govDvtMonCal->tiEngRunRls_C));

#if(COL_ETCACTRTST_FEAT == 1)
        if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP))
        {
            SrvB_PutBitU8(msg->stMonRlsEnvCond , DELIB_ELECACTR_STMONRLSENVCOND_BRKPRSD_BP , !SrvB_GetBit(msg->stMonmsgVdSens, DELIB_ELECACTR_STMONVDSENS_BREAKST_BP));
            SrvB_PutBitU8(msg->stMonRlsEnvCond , DELIB_ELECACTR_STMONRLSENVCOND_ENVPRES_LOW_BP , SrvB_GetBit(msg->stMonmsgVdSens, DELIB_ELECACTR_STMONVDSENS_ENVPRES_BP));
            SrvB_PutBitU8(msg->stMonRlsEnvCond , DELIB_ELECACTR_STMONRLSENVCOND_ENGONTIME_SHO_BP ,SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_MONRLSENGONTIME_BP));
            SrvB_PutBitU8(msg->stMonRlsEnvCond , DELIB_ELECACTR_STMONRLSENVCOND_DISBLFRSTLRN_ACTV_BP ,!SrvB_GetBit(msg->stMonmsgVdSens, DELIB_ELECACTR_STMONVDSENS_DISBLMONTILFRSTLRN_BP));
        }
#endif

        if ( (!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_RLSACT_BP)) &&
                (
                        (!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP))
                        || SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_RLSACTVDURINGSHOFF_BP)

                ) && /* 1) (no jammed valve)          */
                (DSM_GetDscPermission(msg->govOn)) && /* 2) (no system error)          */
                (DSM_GetDscPermission(msg->cldstrt)) && /* 3) (no cold start detected)   */
                /****This section is bypassed when POSGOV is bypassed:
                 DELIB_ELECACTR_STMONVDSENS_ENVPRES_BP,DELIB_ELECACTR_STMONVDSENS_BREAKST_BP,DELIB_ELECACTR_STMONVDSENS_ENGONTIME_BP is calculated only when POSGOV is available in VDSens*****/
                ((((SrvB_GetBit(msg->stMonmsgVdSens, DELIB_ELECACTR_STMONVDSENS_ENVPRES_BP)) && /* 4) EnvP_p above threshold(for EPWs only) */
                                        (!SrvB_GetBit(msg->stMonmsgVdSens, DELIB_ELECACTR_STMONVDSENS_BREAKST_BP)) && /* 5) Brake active(for EPWs only)*/
                                        (SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_MONRLSENGONTIME_BP))) || (!SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP)))
#if(COL_ETCACTRTST_FEAT == 1)
                        ||(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                                SrvB_GetBit(msg->stTst , ACTR_TSTACTV_BP))
#endif
                ) && /* 6) time after start           */
                /**************************************************************************************************/
                (SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP) || /* 7) (power stage active)       */
                        SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP)) &&
				(ATS_GetStatus(msg->dtyCyc_o_p_Ats) != ATS_ST_ACT) &&
                ((!SrvB_GetBit(msg->stMonmsgVdSens, DELIB_ELECACTR_STMONVDSENS_DISBLMONTILFRSTLRN_BP))
#if(COL_ETCACTRTST_FEAT == 1)
                        ||(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                                SrvB_GetBit(msg->stTst , ACTR_TSTACTV_BP))
#endif
                )
        )

        {
            stEnaMon = TRUE;
            /*
             ****************************************************************************************************
             * Begin - Governor devation monitoring
             ****************************************************************************************************
             */
            /* Extended Governor Deviation Monitoring */
           	if(SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_EXTGOVDVTMONACTV_BP))
			{
			tiDebGovDvtOk_loc = (msg->govDvtMonCal->tiDebGovDvtOk_C)+(msg->govDvtMonCal->tiExtGovDvtMonDiff_C);
			tiDebGovDvtDef_loc = SrvX_IpoMapS16S16(SrvB_Abs_S32_S16(*msg->rGovDvtFlt), msg->rActSign, (msg->tiDebGovDvtDef_MAP))+(msg->govDvtMonCal->tiExtGovDvtMonDiff_C);
			}
			else
			{  
			tiDebGovDvtOk_loc = msg->govDvtMonCal->tiDebGovDvtOk_C;
            tiDebGovDvtDef_loc =  SrvX_IpoMapS16S16(SrvB_Abs_S32_S16(*msg->rGovDvtFlt), msg->rActSign, (msg->tiDebGovDvtDef_MAP));			
			}
			
			/* setting of debounce slope */
			SrvX_DebounceSetparam(&tiGovDvt,
                    tiDebGovDvtOk_loc,
					tiDebGovDvtDef_loc);
		
            stMonDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->govDvtMin)); /*Disable mask status of DFC_ActrElecGovDvtMin */
            if((stMonDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) == 0) /*check if DFC_ActrElecGovDvtMin is not disabled */
            {
                /* Debouncing of governor deviation Min  */
                PARAM_UNUSED(SrvX_Debounce((bool)(*msg->rGovDvtFlt < rDvtMin),
                        &stat->stGovDvtMin,
                        &tiGovDvt,
                        Dt));
            }
            else /*if DFC is disabled, initialise the timer to 0 for next enable condition */
            {
                stat->stGovDvtMin.Timer = 0;
            }

            stMonDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->govDvtMax)); /*Disable mask status of DFC_ActrElecGovDvtMax */
            if((stMonDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) == 0) /*check if DFC_ActrElecGovDvtMax is not disabled */
            {
                /* Debouncing of governor deviation Max  */
                PARAM_UNUSED(SrvX_Debounce((bool)(*msg->rGovDvtFlt > rDvtMax),
                        &stat->stGovDvtMax,
                        &tiGovDvt,
                        Dt));
            }
            else /*if DFC is disabled, initialise the timer to 0 for next enable condition */
            {
                stat->stGovDvtMax.Timer = 0;
            }

            stGovDvtMin = stat->stGovDvtMin.XOld;
            stGovDvtMax = stat->stGovDvtMax.XOld;
			*msg->stGovDvtMin2 = stGovDvtMin;
			*msg->stGovDvtMax2 = stGovDvtMax;
            SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_GOVDVTTEMP_BP, ((*msg->rGovDvtFlt < rDvtMin) || (*msg->rGovDvtFlt > rDvtMax)));
            SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_GOVDVT_BP, (stGovDvtMax || stGovDvtMin));
			#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
			/* Debouncing of governor deviation Min  */
			/* setting of debounce slope */
			if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_OBDRHU_BP) && SrvB_GetBit(msg->stObd, DELIB_RHUACTV_BP))
			{
            SrvX_DebounceSetparam(&tiGovDvtMIL,
								  msg->govDvtMonCal->tiDebGovDvtMILOk_C ,
								  SrvX_IpoMapS16S16(SrvB_Abs_S32_S16(*msg->rGovDvtFlt), msg->rActSign, (msg->tiDebGovDvtMILDef_MAP)));
            stMonMILDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->DFC_govDvtMinRHU1)); /*Disable mask status of DFC_ActrElecGovDvtMinRHU1 */

            if((stMonMILDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) == 0) /*check if DFC_ActrElecGovDvtMinRHU1 is not disabled */
            {
			/* Debouncing of governor deviation Min for MIL */					  
            stGovDvtMinMIL = SrvX_Debounce((bool)(*msg->rGovDvtFlt < rDvtMinMIL),
							 &stat->stGovDvtMinMIL,
							 &tiGovDvtMIL,
							 Dt);
            }
            else /*if DFC is disabled, initialise the timer to 0 for next enable condition */
            {
                stat->stGovDvtMinMIL.Timer = 0;
            }	
            stMonMILDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->DFC_govDvtMaxRHU1)); /*Disable mask status of DFC_ActrElecGovDvtMaxRHU1 */
            if((stMonMILDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) == 0) /*check if DFC_ActrElecGovDvtMaxRHU1 is not disabled */
            {
							  
            /* Debouncing of governor deviation Max for MIL */
			stGovDvtMaxMIL = SrvX_Debounce((bool)(*msg->rGovDvtFlt > rDvtMaxMIL),
							 &stat->stGovDvtMaxMIL,
							 &tiGovDvtMIL,
							 Dt);
            }
            else /*if DFC is disabled, initialise the timer to 0 for next enable condition */
            {
                stat->stGovDvtMaxMIL.Timer = 0;
            }
			stGovDvtMinMIL = stat->stGovDvtMinMIL.XOld;
            stGovDvtMaxMIL = stat->stGovDvtMaxMIL.XOld;
			*msg->stGovDvtMin1 = stGovDvtMinMIL;
			*msg->stGovDvtMax1 = stGovDvtMaxMIL;
			}
			#endif
            /* Report control deviation */
            if(!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP))
            {
				#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
				if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_OBDRHU_BP))
				stGovDvtActv = DSM_GetDscPermission(msg->FId_GovDvtActv) && (!SrvB_GetBit(msg->stObd, DELIB_RHUACTV_BP));
				if(stGovDvtActv)
				#endif
            {
                DSM_RepCheck( msg->govDvtMin
                        ,(stGovDvtMin ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                        ,DSM_TST_READY
                        ,(stGovDvtMin ? DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00)
                        ,0 );

                DSM_RepCheck( msg->govDvtMax
                        ,(stGovDvtMax ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                        ,DSM_TST_READY
                        ,(stGovDvtMax ? DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00)
                        ,0 );
				}
				#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
				if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_OBDRHU_BP))
				{
				stJamVlvActv = DSM_GetDscPermission(msg->FId_JamVlvActv) && (!SrvB_GetBit(msg->stObd, DELIB_RHUACTV_BP));
				}
				if(stJamVlvActv)
				#endif
				{
                /* Report the jammed valve status to DSM */
                DSM_RepCheck(msg->jamVlvOpn,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00 ,
                        0);

                DSM_RepCheck(msg->jamVlvClsd,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00 ,
                        0);
				}
            }
        }
        *msg->stDFCGovDvtMaxErrFlg = (uint8)DSM_GetSFCErr(DSM_GetCheckStatus(msg->govDvtMax));
        *msg->stDFCGovDvtMinErrFlg = (uint8)DSM_GetSFCErr(DSM_GetCheckStatus(msg->govDvtMin));

        SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_GOVMONACTV_BP,stEnaMon);
        /*
         ****************************************************************************************************
         * End
         ****************************************************************************************************
         */
        stJamVlvOpnDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->jamVlvOpn)); /* getting status of Disable mask of DFC_ActrElecJamVlvOpn */
        stJamVlvClsdDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->jamVlvClsd)); /* getting status of Disable mask of DFC_ActrElecJamVlvClsd*/
        if (((stJamVlvOpnDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) ==0 ) &&
                ((stJamVlvClsdDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) ==0)) /* checking JamVlv DFC's not disabled                      */
        {
            /* MISRA RULE 12.10 VIOLATION: Calculations are done directly for resource optimization and to avoid use of local variables*/
            stTrnOnDly =(bool)SrvX_TrnOnDly( (SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP)) || (SrvB_GetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_GOVDVT_BP) && (!(SrvB_GetBit(swtConf_C, ACTR_SWTCONF_POSGOV_BP))) ),
                    &stat->tmrDebJamVlv,
                    SrvB_Mul_S32S32_S32((sint32)msg->govDvtMonCal->tiDebJamVlv_C, TIME_DEB_10MS),
                    Dt);
            if(stTrnOnDly

                    || (SrvB_GetBit(swtConf2_C,ACTR_SWTCONF2_RLSACTVDURINGSHOFF_BP) && SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_JAMVLV_BP) && (msg->rAct < msg->govDvtMonCal->rActJamClsd_C))

            )
            {
                if(((msg->rAct > msg->govDvtMonCal->rActJamClsd_C) && (!SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP))) ||
                        ((msg->rAct < msg->govDvtMonCal->rActJamClsd_C) && (SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_CLSD_AT_ZERO_PRC_BP)))
                )
                {
					#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
					if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_OBDRHU_BP))
					{
					stJamVlvActv = DSM_GetDscPermission(msg->FId_JamVlvActv) && (!SrvB_GetBit(msg->stObd, DELIB_RHUACTV_BP));
					}
					if(stJamVlvActv)
					#endif
					{
                    /* Report to DSM to indicate jammed condition of the valve */
                    DSM_RepCheck( msg->jamVlvClsd
                            ,DSM_FAULT_PERCENT_100
                            ,DSM_TST_READY
                            ,DSM_DEBOUNCE_PERCENT_100
                            ,0 );

                    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_RESETJAMVLV))
                    {
                        DSM_RepCheck( msg->jamVlvOpn
                                ,DSM_FAULT_PERCENT_00
                                ,DSM_TST_READY
                                ,DSM_DEBOUNCE_PERCENT_00
                                ,0 );
                    }
					}
                    SrvB_SetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_JAMVLVCLSD_BP);
                }
                else
                {
					#if(RHUSTGYPRS_SY==1 && COL_OBD_RHU_FEAT==1)
					if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_OBDRHU_BP))
					{
					stJamVlvActv = DSM_GetDscPermission(msg->FId_JamVlvActv) && (!SrvB_GetBit(msg->stObd, DELIB_RHUACTV_BP));
					}
					if(stJamVlvActv)
					#endif
					{
                    /* Report to DSM to indicate jammed condition of the valve */
                    DSM_RepCheck( msg->jamVlvOpn
                            ,DSM_FAULT_PERCENT_100
                            ,DSM_TST_READY
                            ,DSM_DEBOUNCE_PERCENT_100
                            ,0 );

                    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_RESETJAMVLV))
                    {
                        DSM_RepCheck( msg->jamVlvClsd
                                ,DSM_FAULT_PERCENT_00
                                ,DSM_TST_READY
                                ,DSM_DEBOUNCE_PERCENT_00
                                ,0 );
                    }
					}
                    SrvB_SetBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_JAMVLVOPN_BP);
                }
            }
        }
        else
        {
            ;
        }

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_JAMVLVOPN_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->jamVlvOpn)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_JAMVLVCLS_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->jamVlvClsd)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_GOVDVTMIN_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->govDvtMin)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_GOVDVTMAX_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->govDvtMax)));
        }
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_GOVDVTCLD_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->GovDvtCld)));
        }
}
#endif
    }

}
#endif //(DELIB_GOVDVTMONCAL_SY == 1)

#if ((COL_HBR_FEAT) == 1)

LOCAL_INLINE uint8 ActrLib_PwrStg_CJ230(ActrLib_VDMON_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
#endif
        DiaActr_ElecHBrdgDiagSigPrmClass_t const *HbrDiacal,
        uint8 stPwrStgDiaDis,
        ActrLib_VDMON_stat *stat,
		uint32 swtConf2_C,
        sint32 Dt
)
{
    bool devlib_hbrg_opnovr_old;

    bool stCycTempPsDiagTrig;
    bool stCycPsDiagTrig;
    bool stPermActPosEdge;
	bool ATS_Getst;

    uint8 stHBrgSigQual;
    uint8 StOpnLd; //To know about the status of openload;
    uint8 stHbr;//Status of Control of Bridge by DEDia
	uint sthBrgOpnLdDisblMsk;
    devlib_hbrg_opnovr_old = FALSE;
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint8 bpMSErr_u8; /* Local variable for fault coupling                    */
#endif

    StOpnLd = 0;
    /*
     ***************************************************************************************************
     * Calculations specific to CJ230/TLE7209 power stages
     ***************************************************************************************************
     */
    /**************************/
    /* CJ230 is used bit7 = 0 */
    if(DiaActr_ElecHBrdgDiag_GetOpenLoadMod((stat->HbrgSig)) == DIAACTR_ELECHBRDGDIAG_OLMODSWTOFF)
    {
        /************************************************************************************/
        /***************************** Advanced OpnLd Diagnosis - Part 2 ********************/
        /************************************************************************************/
        /* Adv Open load  diagnosis can be done if:
         1) Valve not active
         2) If the valve cannot be actuated(eg. Jammed state)
         3) OpenLoad is suspected from AOL-functionality and GovDvt is reportet
         */

        /*To deactivate openload diagnosis when ever deviation becomes greater than threshold value*/
        stCycTempPsDiagTrig = ( (SrvB_GetBit(msg->stMon2msg, DELIB_ELECACTR_STMON2_TEMPGOVOFF_BP)) &&
							  (!SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SPRGBRKPLS_BP)) && 
							  (SrvB_GetBit(msg->Hbrcal->swtOlDiagMask_C, ENAOLDIAG_TEMPGOVOFF_BP))
							);
		stCycPsDiagTrig =(	(!DSM_GetDscPermission(msg->FIdPsDiag))  ||
							(
							(msg->Hbrcal->swtOpnLdDiaStrt_C)  &&
							(!(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP)))  &&
							(!(SrvB_GetBit(msg->stDeactvn, ACTR_DEACTVN_SPST_BP)))  &&
							(msg->stActvn == ACTR_STACTVN)
                ) ||
							(
							(!(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP)))  &&
							(SrvB_GetBit(msg->stDeactvn, ACTR_DEACTVN_SPST_BP))  &&
							(SrvB_GetBit(msg->Hbrcal->swtOlDiagMask_C, ENAOLDIAG_STOPPHASE_STSP_BP))
							)
							||
							((!(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP)))  &&
							(SrvB_GetBit(msg->stDeactvn, ACTR_DEACTVN_SHOFFCTRLDNE_BP))  &&
							(SrvB_GetBit(msg->Hbrcal->swtOlDiagMask_C, ENAOLDIAG_ACTRDEACTV_BP)))
						 );

        stPermActPosEdge = SrvB_EdgeRising(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_PERMACT_BP), &stat->stPermActOld);
		
		/* To avoid disabling of the powerstage in the very first raster */
		ATS_Getst = (ATS_GetStatus(msg->dtyCyc_o_p_Ats) != ATS_ST_ACT);
						 
		sthBrgOpnLdDisblMsk = DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg->hBrgOpnLd)); /* getting status of Disable mask of DFC_ActrElechBrgOpnLd*/
							  
        /************************************************************************************/
        /***************************** Advanced OpnLd Diagnosis - Part 2 ********************/
        /************************************************************************************/
        /* Adv Open load  diagnosis can be done if:
         1) Valve not active
         2) If the valve cannot be actuated(eg. Jammed state)
         3) OpenLoad is suspected from AOL-functionality and GovDvt is reportet
         4) Tester Request ActrElec_DTYCYC_O_P_ATS is not active
         */
		if( ((sthBrgOpnLdDisblMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) ==0 ) && /* checking OpnLd DFC's not disabled */
			((stCycPsDiagTrig &&
			(!(SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_SOFTSHUTOFF_BP) || SrvB_GetBit(msg->stMon3msg, DELIB_ELECACTR_STMON3_ACT_BP)))) || stCycTempPsDiagTrig) &&
            (!stPermActPosEdge) &&
            (!SrvB_GetBit(msg->stMon2msg,DELIB_ELECACTR_STMON2_DFLMOV_BP)) &&
			( ATS_Getst )
        )

        {

            /* if timer is stopped */
            if(SrvB_TestSWTmrS16(&stat->tmrOpnLd))
            {
                SrvB_StartSWTmrS16(&stat->tmrOpnLd);

                (void) DiaActr_ElecHBrdgDiag_OpenLoadDiagReq((stat->HbrgSig));
                SrvB_SetBit(*msg->stMonmsgExt,DELIB_ELECACTR_STMONEXT_OPNDSR_BP);
                //stat->OpnDsr = TRUE;

            }

            /* Toggle between OL-DIAG and OTHER POWERSTAGE DIAG (scb,scg) */
            /*Get the openload status*/
            StOpnLd = *msg->stOpnLdDia;
            if(!SrvB_GetBit(*msg->stMonmsgExt,DELIB_ELECACTR_STMONEXT_OPNDSR_BP)) /* if OL-diag currently not desired */
            {

                if(SrvB_DiffSWTmrS16(&stat->tmrOpnLd) > msg->Hbrcal->tiBtwOpnLd_C) /* Should be more than the maximum of the debounce times of hbrg_scb, hbrg_scg, ...   */
                {
                    SrvB_StartSWTmrS16(&stat->tmrOpnLd);
                    /* Set open load diagnosis as desired */
                    (void) DiaActr_ElecHBrdgDiag_OpenLoadDiagReq((stat->HbrgSig));
                    //stat->OpnDsr = TRUE;
                    SrvB_SetBit(*msg->stMonmsgExt,DELIB_ELECACTR_STMONEXT_OPNDSR_BP);
                }
            }
            else /* if OL-diag currently desired */
            {

                (void) DiaActr_ElecHBrdgDiag_OpenLoadDiagReq((stat->HbrgSig));
                if(SrvB_DiffSWTmrS16(&stat->tmrOpnLd) > SrvB_Add_S32S32_S16(HbrDiacal->tiExtdOpenLoadDiagDurn_C , HbrDiacal->tiOpenLoadDiagDurn_C ))
                {
                    SrvB_StartSWTmrS16(&stat->tmrOpnLd);
                    /* Reset open load diagnosis as desired */
                    (void) DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort((stat->HbrgSig));
                    SrvB_ClrBit(*msg->stMonmsgExt,DELIB_ELECACTR_STMONEXT_OPNDSR_BP);
                    //stat->OpnDsr = FALSE;
                }
            }

#if(COL_ETCACTRTST_FEAT == 1)
            if((SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                            SrvB_GetBit(msg->stTst , ACTR_PSOLACTV_BP)))
            {
                (void) DiaActr_ElecHBrdgDiag_OpenLoadDiagReq((stat->HbrgSig));
                SrvB_StopSWTmrS16(&stat->tmrOpnLd);
                SrvB_SetBit(*msg->stMonmsgExt,DELIB_ELECACTR_STMONEXT_OPNDSR_BP);
                //stat->OpnDsr = TRUE;
            }
            else if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_TSTENABLE_BP) &&
                    !SrvB_GetBit(msg->stTst , ACTR_PSOLACTV_BP)&& SrvB_GetBit(msg->stTst ,ACTR_PSTSTACTV_BP))
            {
                (void) DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort((stat->HbrgSig));
                SrvB_StopSWTmrS16(&stat->tmrOpnLd);
                SrvB_ClrBit(*msg->stMonmsgExt,DELIB_ELECACTR_STMONEXT_OPNDSR_BP);
                //stat->OpnDsr = FALSE;
            }
            else
            {
            }
#endif

        }
        else
        {
            /* No OL-diag requested, because actuator is active */
            (void) DiaActr_ElecHBrdgDiag_OpenLoadDiagAbort((stat->HbrgSig));
            SrvB_StopSWTmrS16(&stat->tmrOpnLd);
            SrvB_ClrBit(*msg->stMonmsgExt,DELIB_ELECACTR_STMONEXT_OPNDSR_BP);

            //stat->OpnDsr = FALSE;
        }

        /* For falling edge detection of OL-diag-over bit from devlib */

        devlib_hbrg_opnovr_old = (bool) ((StOpnLd == DIAACTR_ELECHBRDGDIAG_OLOVER) ||
                (StOpnLd == DIAACTR_ELECHBRDGDIAG_OLABORT));
        /************************************************************************************/
    } /* end  if( ( msg->diagcal->swtChpSel_C & DEVLIB_HBRG_HWSEL_MSK ) == 0) */

    /* To avoid disabling of the powerstage in the very first raster */

    /* Function to handle H-Bridge diagnosis */
    (void) DiaActr_ElecHBrdgDiag((stat->HbrgSig),
            HbrDiacal,
            stPwrStgDiaDis,
            Dt);

    /*Function to return the current quality of the Bridge*/
    stHBrgSigQual =(uint8) DiaActr_ElecHBrdgDiag_GetSigQly((stat->HbrgSig));
    StOpnLd=DiaActr_ElecHBrdgDiag_GetOpenLoadDiagSts((stat->HbrgSig));

    /* Update Open Load Diagnosis Status message */
    *msg->stOpnLdDia = StOpnLd;

    /********************************************************/
    /********** Advanced OpnLd Diagnosis  - Part 3 **********/
    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_OPNLDEND_BP, /* Falling edge detection of OL-diag-over bit from devlib for resetting the DELIB_ELECACTR_STMON2_OPNLD_SUSPECT_BP Bit */
            ((!devlib_hbrg_opnovr_old) &&
                    ((StOpnLd == DIAACTR_ELECHBRDGDIAG_OLOVER) ||
                            (StOpnLd == DIAACTR_ELECHBRDGDIAG_OLABORT))));
    /********************************************************/

    /* No extended postdrive due to OL-diagnosis required because of permanent monitoring of OL-Error */

    stHbr = DiaActr_ElecHBrdgDiag_GetDiagCtrl((stat->HbrgSig));
    SrvB_PutBit(*msg->stMonmsg, DELIB_ELECACTR_STMON_ICDIS_BP,((!DSM_GetDscPermission(msg->FIdActrOff)&&!SrvB_GetBit(msg->stMon2msg,DELIB_ELECACTR_STMON2_DFLMOV_BP)
                            &&(stHbr ==DIAACTR_ELECHBRDGDIAG_CTRLNOT))));

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGOVRCURR_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgOvrCurr)));
    }

    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGTMPOVRCURR_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgTempOvrCurr)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGOVRTMP_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgOvrTemp)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGUNDVTG_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgUndrVltg)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGSCOVRLD_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirOvrLd)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGSCBATT1_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirBatt1)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGSCBATT2_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirBatt2)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGSCGND1_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirGnd1)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGSCGND2_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgShCirGnd2)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_HBGOPNLD_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->hBrgOpnLd)));
    }
}
#endif
    return stHBrgSigQual;
	PARAM_UNUSED(swtConf2_C);
}
#endif /*((COL_HBR_FEAT) == 1)*/

#if (COL_CJ945CAL_FEAT==1)
/* MISRA RULE 16.7 VIOLATION: stMon is used for master slave configuration*/

LOCAL_INLINE void ActrLib_PwrStg_CJ945 (ActrLib_VDMON_msg *msg,
#if ((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
        DELib_ElecActr_MSErrCal_t const *MSErrCal,
		uint32 swtConf2_C,
#endif
        uint8 stPwrStgDiaDis,	
        uint32 swtConf_C,
        sint32 Dt
)
{
    uint8 stDoTstImp; /* Test impulse status                         */
	uint32 stErrInfo;

		
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
    uint8 bpMSErr_u8; /* Local variable for fault coupling                    */
#endif
#if(COL_DELIB_ELECACTR_DIAGGRNDKEYCAL_FEAT)
    uint8 stDGKDis;
#endif
	stDoTstImp = TRUE;
    /*
     ***************************************************************************************************
     * Calculations specific to CJ945/TLE6244 power stages
     ***************************************************************************************************
     */
    
        /* To tell the ErrorHandler Function that DGK is used --> So the SCG error will be handled by the function for DGK (DevLib_DiaCtlLine) itself */

	/* enable/disable power stage diagnosis*/    
	DiaActr_ElecPsDiagCfgDiag(msg->psDiag, stPwrStgDiaDis); 
	 
	/* power stage diagnosis normal function */
	(void)DiaActr_ElecPsDiag(msg->psDiag, msg->pwmPsDiagCal, Dt); 
	
	stErrInfo = DiaActr_ElecPsDiag_stErrInfo(msg->psDiag);
	
	*msg->stErrInfo = stErrInfo;

    /* Function used to do Error handling, battery correction and Limitation */
#if ((COL_DELIB_ELECACTR_DIAGGRNDKEYCAL_FEAT) != 0)
    /* Diagnostic ground keying functionality */
    if (SrvB_GetBit(swtConf_C, ACTR_SWTCONF_DIAGGRDKEY_BP))
    {
		msg->DGKDiagmsg.stPrevTstRslt = SrvB_GetBit(stErrInfo,DEVLIB_SCG_BP);
        stDGKDis = !DSM_GetDscPermission(msg->FIdMon);
        DELib_DiagGrdKey(msg->DGKSelf,
				msg->DGKDiagmsg,
                stDGKDis,
                Dt);

    }
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 0)
    {
		bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY1_BP);
		if(bpMSErr_u8 != MSERR_NO_BITPOS)
		{
			SrvB_PutBit(*msg->stMSErr,
					bpMSErr_u8,
					DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[0])));
		}
	}
	
	if(msg->DGKDiagmsg.numDiagGrdKeyWin > 1)
    {
		bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY2_BP);
		if(bpMSErr_u8 != MSERR_NO_BITPOS)
		{
			SrvB_PutBit(*msg->stMSErr,
					bpMSErr_u8,
					DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[1])));
		}
	}
	
    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 2)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY3_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[2])));
        }
	}
	if(msg->DGKDiagmsg.numDiagGrdKeyWin > 3)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY4_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[3])));
        }
    }

    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 4)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY5_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[4])));
        }
	}
	
	if(msg->DGKDiagmsg.numDiagGrdKeyWin > 5)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY6_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[5])));
        }
    }

    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 6)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY7_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[6])));
        }
	}
    
	if(msg->DGKDiagmsg.numDiagGrdKeyWin > 7)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY8_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[7])));
        }
    }

    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 8)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY9_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[8])));
        }
	}
    
	if(msg->DGKDiagmsg.numDiagGrdKeyWin > 9)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY10_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[9])));
        }
    }
	
    if(msg->DGKDiagmsg.numDiagGrdKeyWin > 10)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY11_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[10])));
        }
	}
    
	if(msg->DGKDiagmsg.numDiagGrdKeyWin > 11)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEY12_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(*msg->stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKey[11])));
        }
    }
	{
	        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_DIAGGRDKEYERR_BP);
	        if(bpMSErr_u8 != MSERR_NO_BITPOS)
	        {
	            SrvB_PutBit(*msg->stMSErr,
	                    bpMSErr_u8,
	                    DSM_GetSFCErD(DSM_GetCheckStatus(msg->DGKDiagmsg.DFCDiagGrdKeyErr)));
	        }
	    }
}
#endif  /* #if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) */
#endif      /* #if ((ACTRLIB_DIAGGRDKEYAVL_SY) != 0)     */
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(SrvB_GetBit(swtConf2_C , ACTR_SWTCONF2_MSERRCOM_BP))
{
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_SCB_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->scb)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_SCG_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->scg)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_OL_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->ol)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_OVRTMP_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(*msg->stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msg->ovrTemp)));
    }
    }
#endif
} //end of ActrLib_PwrStg_CJ945()
#endif /* (ACTRLIB_CJ945CAL_SY==1)*/

#if (COL_ACTRTEMPMODELAVL_FEAT == 1)

LOCAL_INLINE void ActrLib_HsngTempModel( ActrLib_VDMON_msg *msg,
        DELib_TempModelEEP_t *TempModelEEP,
        ActrLib_VDMON_mp *mp,
        ActrLib_VDMON_stat *stat,
        sint32 Dt
)
{

    sint64 tHsngIntStateOld; /*Variable to hold the old sate of the integrator*/
    sint32 dHtArmtrHsng; /* Variable to hold amount of heat exchange between armature and housing */
    sint32 coefHtTransfEnvHsng; /* Variable to hold co-efficient b/w DC motor housing and environment */
    sint32 dHtAirSys; /* Variable to hold heat transferred from environment to DC motor housing */
    sint32 dHtEngDaFld; /* Variable to hold heat transferred from engine to DC motor housing */
    sint32 dHtExhFld; /* Variable to hold heat transferred from exhaust gas to DC motor housing */
    sint32 dHtHsngEnv; /* Variable to hold heat transferred from environment to housing */
    sint32 dHtHsngInteg; /* Variable to hold input to integrator */
    sint32 dHtCEngFan; /* Variable to hold input to ______________  */
    sint16 tHsng; /* Variable to hold local value of message ActrElec_tHsng */
    sint16 rGovMaxTemp; /* Variable to hold aramture temperature dependent maximum governor output */
    sint32 facPresDsbcLim;/* Variable to hold factor of pressure disturbance in armature */
	uint8 stEngtempWr;

    sint32 facClgEngEnv;
    sint32 tDiffEng; /* Variable to hold the engine temp diff w.r.t temp at previous engine off */
    sint32 tDiffEnvTEng;
    sint32 coefHtTransfAirHsng;
    sint32 dHtEnvSys;
    sint16 tEngTempGradAbs;
	DELib_Snsr_Info Airtemp_Snsrinfo;
	DELib_Snsr_Info Engtemp_Snsrinfo1;
	DELib_Snsr_Info Engtemp_Snsrinfo2;
	DELib_Snsr_Info Exhtemp_Snsrinfo;

    /* Clear measurement points */
    mp->facClgEngEnvCrvIn_mp = 0;
    mp->dHtHsngEnv_mp = 0;
	mp->dHtEnvSys_mp = 0;
	mp->dHtEngDaFld_mp = 0;
	mp->dHtExhFld_mp = 0;
	mp->dHtAirSys_mp = 0;
	mp->dHtCEngFan_mp = 0;
	mp->dHtHsng_mp = 0;
    mp->tEngTempGradAbs_mp = 0;
	DELib_Snsr_Read(msg->TempModelCal->numInitArmtrEng_C, &Engtemp_Snsrinfo1);

    if( (*(msg->stTempModActv)) == FALSE )
    {
        if(SrvB_TestSWTmrS16(&stat->tmrstTempModActv))
        {
            SrvB_StartSWTmrS16(&stat->tmrstTempModActv);
        }
        else
        {
            if(SrvB_DiffSWTmrS16(&stat->tmrstTempModActv) >= msg->TempModelCal->tiTempModInit_C)
            {
                SrvB_StopSWTmrS16(&stat->tmrstTempModActv);

				DELib_Snsr_Read(msg->TempModelCal->numInitArmtrAir_C, &Airtemp_Snsrinfo);
                /* Take the difference between engine temperature at previous engine off and current environment temp */
                tDiffEnvTEng = SrvB_Add_S32S32_S16( SrvB_Sub_S32S32_S16( (*(msg->tEngOff)) , (Airtemp_Snsrinfo.phyval) ), TEMP_CELS_ZERO );
                tDiffEnvTEng = SrvB_Max_S16((sint16)tDiffEnvTEng, ( msg->TempModelCal->tDiffEngOffEnvMax_C ) );
                /* Calculate a factor based on "engine temperature at previous engine off and current engine temp"
                 and engine temperature at previous engine off and current environment temp */
                tDiffEng = SrvB_Sub_S32S32_S16( SrvB_Min_S32(stat->tDiffEng, tDiffEnvTEng ), TEMP_CELS_ZERO);
                /* Store internally in terms of deg celsius */
                tDiffEnvTEng = SrvB_Sub_S32S32_S16( tDiffEnvTEng, TEMP_CELS_ZERO );
                facClgEngEnv = SrvB_MulDiv_S32S32S32_S32( tDiffEng, FACT_RES_REV, tDiffEnvTEng );
                /* Update measurement point */
                mp->facClgEngEnvCrvIn_mp =(sint16)facClgEngEnv;

                /* Calculate a factor based on temperature ratio */
                facClgEngEnv = SrvX_IpoCurveS16( facClgEngEnv, ((msg->facClgEngEnv_CUR)) );
                /* Intialise the integrator statics based on engine temp,environmental temperature and factor */
                tDiffEnvTEng = SrvB_Sub_S32S32_S16( (Engtemp_Snsrinfo1.phyval), (Airtemp_Snsrinfo.phyval) );
                tDiffEnvTEng = SrvB_MulDiv_S32S32S32_S32( tDiffEnvTEng, facClgEngEnv, FACT_RES_REV );
                tDiffEnvTEng = SrvB_Add_S32S32_S16( tDiffEnvTEng, (Airtemp_Snsrinfo.phyval) );

                (*(msg->tArmtrInit)) = (sint16)tDiffEnvTEng;
                (*(msg->tHsngInit)) = (sint16)tDiffEnvTEng;


                *msg->dHtArmtrIntState = PWR_W_ZERO;
                stat->tHsngIntState = PWR_W_ZERO;

                /* Activating temperature model*/
                (*(msg->stTempModActv ) ) = TRUE;
            }

        }
    }

    if(SrvB_TestSWTmrS32(&stat->tmrstEngTempGrad))
    {
        SrvB_StartSWTmrS32(&stat->tmrstEngTempGrad);
    }

    if(SrvB_DiffSWTmrS32(&stat->tmrstEngTempGrad) >= msg->TempModelCal->tiEngTempGrad_C)
    {
        SrvB_StartSWTmrS32(&stat->tmrstEngTempGrad);

        stat->tEngTempGrad = SrvB_Sub_S32S32_S16((msg->tEngDaEng), stat->tEngGradOld );
        stat->tEngGradOld = msg->tEngDaEng;

    }

    /* Update measurement point */
    mp->tEngTempGrad_mp = stat->tEngTempGrad;

    if(*(msg->stTempModActv))
    {
        /* Copy message ActrElec_tHsng to local variable */
        tHsng = *(msg->tHsng);

        /* Heat exhchanged between armature and housing =
         (Temperature difference between armature and housing) * (Heat transfer co-efficenient) */
        /* Remove resolution of coefHtTransfArmtrHsng_C and add resolution of dHtArmtrHsng by Xlying with TEMP_RES_REV */
        dHtArmtrHsng = SrvB_MulDiv_S32S32S32_S32( SrvB_Sub_S32S32_S16( msg->tArmtr, tHsng ),
                (msg->TempModelCal->coefHtTransfArmtrHsng_C),
                TEMP_RES_REV );

        /* Heat exchange between DC motor housing and sorroundings is dependent on engine temperature,
         exhaust gas temperature and environmental temperature */
        /* Calculate heat transfer co-efficient between DC motor housing and environment. Amount of heat
         transfer depends on the vehicle speed */
        coefHtTransfEnvHsng = SrvX_IpoMapS16S16( msg->vVehV, msg->rPsFan, (msg->coefHtTransfEnvHsng_MAP) );
		DELib_Snsr_Read(msg->TempModelCal->numEnvTempSelHsng_C, &Airtemp_Snsrinfo);
		
        /* Heat transferred from environment to DC motor housing. Remove resolution of coefHtTransfEnvHsng */
        dHtEnvSys = SrvB_Sub_S32S32_S16( Airtemp_Snsrinfo.phyval, tHsng );
        dHtEnvSys = SrvB_Mul_S32S32_S32( dHtEnvSys, coefHtTransfEnvHsng );
		mp->dHtEnvSys_mp = SrvB_Div_S32S32_S32( dHtEnvSys, TEMP_RES_REV );

		DELib_Snsr_Read(msg->TempModelCal->numEngTempSelHsng_C, &Engtemp_Snsrinfo2);
        /* Heat transferred from engine to DC motor housing. Consider the heat transfer co-efficient */
        /* Remove resolution of coefHtTransfEngHsng_C */
        dHtEngDaFld = SrvB_Sub_S32S32_S16( Engtemp_Snsrinfo2.phyval, tHsng );
        dHtEngDaFld = SrvB_Mul_S32S32_S32( dHtEngDaFld, msg->TempModelCal->coefHtTransfEngHsng_C );
		mp->dHtEngDaFld_mp = SrvB_Div_S32S32_S32( dHtEngDaFld, TEMP_RES_REV );

		DELib_Snsr_Read(msg->TempModelCal->numExhTempSelHsng_C, &Exhtemp_Snsrinfo);
        /* Heat transferred from exhaust gas to DC motor housing. Consider heat transfer co-efficient */
        /* Remove resolution of coefHtTransfExhHsng_C */
        dHtExhFld = SrvB_Sub_S32S32_S16( Exhtemp_Snsrinfo.phyval, tHsng );
        dHtExhFld = SrvB_Mul_S32S32_S32( dHtExhFld, msg->TempModelCal->coefHtTransfExhHsng_C );
		mp->dHtExhFld_mp = SrvB_Div_S32S32_S32( dHtExhFld, TEMP_RES_REV );

        /* Heat exchange between DC motor housing and sorroundings is dependent on engine temperature,
         exhaust gas temperature and environmental temperature */
        /* Calculate heat transfer co-efficient between DC motor housing and environment. Amount of heat
         transfer depends on the vehicle speed */
        coefHtTransfAirHsng = SrvX_IpoCurveS16( msg->mAFSAirPerCyl, (msg->coefHtTransfAirHsng_CUR) );
		DELib_Snsr_Read(msg->TempModelCal->numAirTempSelHsng_C, &Airtemp_Snsrinfo);
        /* Heat transferred from environment to DC motor housing. Remove resolution of coefHtTransfEnvHsng */
        dHtAirSys = SrvB_Sub_S32S32_S16( Airtemp_Snsrinfo.phyval, tHsng );
        dHtAirSys = SrvB_Mul_S32S32_S32( dHtAirSys, coefHtTransfAirHsng );
		mp->dHtAirSys_mp = SrvB_Div_S32S32_S32( dHtAirSys, TEMP_RES_REV );

        dHtCEngFan = SrvB_Sub_S32S32_S16((msg->tEngDaEng),(msg->tCEngDsT));
        dHtCEngFan = SrvB_MulDiv_S32S32S32_S32( dHtCEngFan, msg->TempModelCal->facEngCEngDsT_C, FACT_RES_REV);
        dHtCEngFan = SrvB_Sub_S32S32_S16((msg->tEngDaEng),dHtCEngFan);
        dHtCEngFan = SrvB_Sub_S32S32_S16(dHtCEngFan, tHsng);
        dHtCEngFan = SrvB_Mul_S32S32_S32(dHtCEngFan, SrvX_IpoCurveS16( msg->rPsFan, (msg->coefHtTransfClntHsng_CUR) ) );
		mp->dHtCEngFan_mp = SrvB_Div_S32S32_S32( dHtCEngFan, TEMP_RES_REV );

        /* Add all the above five to get heat transferred between DC motor housing and sorroundings */
        /* Add resolution of dHtHsngEnv by Xlying with TEMP_RES_REV */
        dHtHsngEnv = SrvB_Add_S32S32_S32( SrvB_Add_S32S32_S32( dHtEnvSys, dHtEngDaFld), dHtExhFld );
        dHtHsngEnv = SrvB_Add_S32S32_S32( SrvB_Add_S32S32_S32( dHtAirSys, dHtCEngFan), dHtHsngEnv );
        dHtHsngEnv = SrvB_Div_S32S32_S32( dHtHsngEnv, TEMP_RES_REV );
        /* Update measurement point */
        mp->dHtHsngEnv_mp = dHtHsngEnv;

        /* Heat exchanged   = ( ( Heat exchanged with armature ) + ( Heat exchanged with sorroundings ) *
         ( Heat capacity ) ) */
        /* Remove resolution of capHtHsng_C, dHtxxxx and add resolution of temperature. The value comes
         to 1000000 */
        dHtHsngInteg = SrvB_Add_S32S32_S32( dHtArmtrHsng, dHtHsngEnv );

		mp->dHtHsng_mp   = dHtHsngInteg;
        /*--------------------------------------------To Integrate Very low heat flow in range of mW---------------------------------------------------*/
        /*--------------------------------------------------------Start of 32 bit integrator-----------------------------------------------------------*/
        /*Store the old state of the integrator -> used while freezing the integrator*/
        tHsngIntStateOld = stat->tHsngIntState;

        /*Integrate the change in Heat flow over(J/s) 1s => Total energy accumulated (J)*/
        /*heat flow for 1 raster = Heat flow for second * Dt */
        stat->tHsngIntState += (sint64)SrvB_MulDiv_S32S32S32_S32(dHtHsngInteg,Dt,TIME_DT_1MS);

        /* Remove resolution of dHtHsngInteg (0.01), capHtArmtr_C(10^-5) and add resolution of temperature (0.1).The
         value comes to 1000000.   TIME_DT_1MS = 1000 (to change from ms to sec)*/
        /* Heat flow / Heat capacity => Temperature */
        dHtHsngInteg = SrvB_Div_S64S32_S32((stat->tHsngIntState * msg->TempModelCal->capHtHsng_C),(sint32)(THOUSAND * THOUSAND * TIME_DT_1MS));
        /* Update measurement point */

        tEngTempGradAbs = SrvB_Abs_S32_S16(stat->tEngTempGrad);
        mp->tEngTempGradAbs_mp = tEngTempGradAbs;
        /*Temperature generated multiplied a factor for heat capacity of the housing to get corrected value*/

        dHtHsngInteg = SrvB_MulDiv_S32S32S32_S32( dHtHsngInteg,SrvX_IpoCurveS16( tEngTempGradAbs, (msg->facCapHtHsng_CUR)),
                FACT_RES_REV);

        /*Final Housing Temperature = Initial Housing temperature + Change in Temperature*/
        tHsng = SrvB_Add_S32S32_S16(dHtHsngInteg,*(msg->tHsngInit));

        /*Limit the Housing temperature within the environmental temperature and max allowable Housing temperature*/
        if(tHsng >= msg->TempModelCal->tHsngMax_C )
        {
            tHsng = msg->TempModelCal->tHsngMax_C;
            /*Integrator is saturated with old value if Housing Temperature is Limited*/
            if(stat->tHsngIntState > tHsngIntStateOld)
            {
                stat->tHsngIntState = tHsngIntStateOld;
            }
        }

        /*Integrator is saturated with old value if Housing Temperature is Limited*/
        if(tHsng <= msg->EnvT_t_loc )
        {
            tHsng = msg->EnvT_t_loc;
            if(stat->tHsngIntState < tHsngIntStateOld)
            {
                stat->tHsngIntState = tHsngIntStateOld;
            }
        }
        /*------------------------------------------------------------End of 32 bit integrator--------------------------------------------------------*/
        *(msg->tHsng) = tHsng;
        /* Update into message */
        *(msg->dHtArmtrHsng) = (sint16)dHtArmtrHsng;
    }
    else
    {
        *(msg->tHsng) = msg->TempModelCal->tDflHsng_C;
    }

    /* Write housing temperature, armature temperatue and engine temperature into EEPROM at engine off */
    if( ( (msg->stSycSub) == SYC_POSTDRIVE) && ( (stat->stSyCSubOld) == SYC_DRIVE) )
    {
        TempModelEEP->tArmtrOff_s16 = (msg->tArmtr);
        TempModelEEP->tHsngOff_s16 = *(msg->tHsng);
		stat->Engtemp_phyval = Engtemp_Snsrinfo1.phyval;
		SrvB_SetBitU8(msg->stEepWr, DELIB_ELECACTR_STEEPWR_TEMPMODELVALCHG_BP);
		SrvB_ClrBitU8(msg->stEepWr, DELIB_ELECACTR_STEEPWR_ENGTEMP_BP);
		SrvB_ClrBitU8(msg->stEepWr, DELIB_ELECACTR_STEEPWR_TEMPMODELEEP_BP);
    }
	if(SrvB_GetBitU8_B(*(msg->stEepWr), DELIB_ELECACTR_STEEPWR_TEMPMODELVALCHG_BP))
	{
		if(!(SrvB_GetBitU8_B(*(msg->stEepWr), DELIB_ELECACTR_STEEPWR_ENGTEMP_BP)))
		{
			STD_SUSPEND_INTERRUPTS
			stEngtempWr = Eep_WriteRam( EEP_DELIB_TENGOFF_S16, &(stat->Engtemp_phyval));
			STD_RESUME_INTERRUPTS
			if(stEngtempWr == EEP_WRITERAM_I_SUCCEEDED)
			{
				SrvB_SetBitU8(msg->stEepWr, DELIB_ELECACTR_STEEPWR_ENGTEMP_BP);
			}
			else
			{
				SrvB_SetBitU8(msg->stEepWr, DELIB_ELECACTR_STEEPWR_TEMPMDLEEPERRSET_BP);
			}
		}
    }
	if((SrvB_GetBitU8_B(*(msg->stEepWr), DELIB_ELECACTR_STEEPWR_ENGTEMP_BP)) && (SrvB_GetBitU8_B(*(msg->stEepWr), DELIB_ELECACTR_STEEPWR_TEMPMODELEEP_BP)))
	{
		DSM_RepCheck(msg->TempMdlEEPErr
				     ,DSM_CHECK_RESULT_OK
				     ,DSM_TST_READY
				     ,DSM_DEBOUNCE_PERCENT_00
				     ,0 );
		SrvB_ClrBitU8(msg->stEepWr, DELIB_ELECACTR_STEEPWR_TEMPMDLEEPERRSET_BP);
		SrvB_ClrBitU8(msg->stEepWr, DELIB_ELECACTR_STEEPWR_TEMPMODELVALCHG_BP);
	}
	if(SrvB_GetBitU8_B(*(msg->stEepWr), DELIB_ELECACTR_STEEPWR_TEMPMDLEEPERRSET_BP))
	{
		DSM_RepCheck(msg->TempMdlEEPErr
				     ,DSM_CHECK_RESULT_DEF
				     ,DSM_TST_READY
				     ,DSM_DEBOUNCE_PERCENT_100
				     ,0 );
    }

    /* Calculate the maximum governor output based on armature temperature */
    rGovMaxTemp = SrvX_IpoCurveS16( msg->tArmtr, (msg->rGovMaxTemp_CUR) );
    /* Calculate correction factor based on pressure disturbance for maximum governor output */
    facPresDsbcLim = SrvX_IpoCurveS16( msg->pDsbc, (msg->facPresDsbcLim_CUR) );
    rGovMaxTemp = SrvB_MulDiv_S32S32S32_S16( rGovMaxTemp, facPresDsbcLim, FACT_RES_REV );
    *(msg->rGovMaxTemp) = rGovMaxTemp;
    /* Minimum limit of governor is same maximum limit but with a sign change */
    *(msg->rGovMinTemp) = ( 0 - (rGovMaxTemp) );

}
#endif//#if (COL_ACTRTEMPMODELAVL_FEAT == 1)

#endif //(COL_ELECACTR_FEAT == 1)
#endif //_DELIB_ELECACTRCOLIB_C
