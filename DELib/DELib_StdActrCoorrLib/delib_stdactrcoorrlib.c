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

#ifndef _DELIB_STDACTRCOLIB_C
#define _DELIB_STDACTRCOLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/

#include "delib_stdactr_auto.h"

#if defined ( COL_STDACTR_FEAT )
#if (COL_STDACTR_FEAT == 1)

#include "delib_stdactrcoorrlib_inf.h"
#include "delib_stdactrcoorr.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrcoorrlib.h"


/*******************************************Init***************************************************/
/**************************************************************************************************/
/* Function Name        : DELib_StdActrCo()                                                         */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/


  void DELib_StdActrCo( ActrElec_CoMsg                  *msg,
                         ActrElec_CoStat                *stat,
                      uint32                            swtConf_C,
                      DELib_StdActr_Cal_t          const  *cal,
                      sint32 Dt)

{

	  bool stRls;
	  bool stRlsTrgOfftime;
	  bool stRlsTryAbsDrvCyc;
	  bool stRlsActvEdgRsng;
	  bool stRlsActvEdgFlng;
	  bool stTrnOnDly;
      DELib_Snsr_Info sensinfo;
      DELIB_MINRUNTIME_MSG_IMPL        MinRnMsg;
	  #if(COL_PWMOUTCAL_FEAT == 1)
	  bool stActvnTmp;
	  bool stActvnTmpTrnOnDly;
	  #if(COL_STDACTRCLDSTRT_FEAT == 1)
		DELib_Snsr_Info tActvn1_Snsrinfo;
		DELib_Snsr_Info tActvn2_Snsrinfo;
		sint16 tiDlyActrDeactvn;
		bool stDeactvnTmpTrnOffDly;
	  #endif
	  #endif

/****************************************************************************************************/
/****************************************************************************************************/
/*                                                                                                  */
/*                                        #####                                                     */
/*                                       #     #   ####                                             */
/*                                       #        #    #                                            */
/*                                       #        #    #                                            */
/*                                       #        #    #                                            */
/*                                       #     #  #    #                                            */
/*                                        #####    ####                                             */
/****************************************************************************************************/

if(!SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_COORDISBL_BP))
{
	/* Create bit-coded message PrfXXX_stCoeng from CoEng_st */
	SrvB_PutBitU8(msg->stCoEng, ACTR_COORD_COENG_STANDBY_BP, (msg->CoEng_st_loc == (uint8)COENG_STANDBY));
	SrvB_PutBitU8(msg->stCoEng, ACTR_COORD_COENG_READY_BP, (msg->CoEng_st_loc == (uint8)COENG_READY));
	SrvB_PutBitU8(msg->stCoEng, ACTR_COORD_COENG_CRANKING_BP, (msg->CoEng_st_loc == (uint8)COENG_CRANKING));
	SrvB_PutBitU8(msg->stCoEng, ACTR_COORD_COENG_RUNNING_BP, (msg->CoEng_st_loc == (uint8)COENG_RUNNING));
	SrvB_PutBitU8(msg->stCoEng, ACTR_COORD_COENG_STOPPING_BP, (msg->CoEng_st_loc == (uint8)COENG_STOPPING));
	SrvB_PutBitU8(msg->stCoEng, ACTR_COORD_COENG_FINISH_BP, (msg->CoEng_st_loc == (uint8)COENG_FINISH));
	SrvB_PutBitU8(msg->stCoEng, ACTR_COORD_COENG_STANDBYBOOT_BP, ((msg->CoEng_st_loc == (uint8)COENG_STANDBY)&&(msg->CoEng_stOld_loc == (uint8)COENG_STANDBY)));

	if(DSM_GetDscPermission(msg->FidRls) == TRUE)
	{
		stat->tmrRlsActvRsng = MAXSINT32;
		stat->tmrRlsActvFlng = MAXSINT32;
	}      
stRlsTryAbsDrvCyc = (stat->numRlsTryAbsDrvCyc < msg->RlsFunCal->numRlsTryAbsDrvCycMax_C) ? TRUE : FALSE;

stRlsTryAbsDrvCyc = (bool)(msg->RlsFunCal->numRlsTryAbsDrvCycMax_C == 255) ? TRUE : stRlsTryAbsDrvCyc;

stRls = (!DSM_GetDscPermission(msg->FidRls)) && stRlsTryAbsDrvCyc && stat->stRlsActvTrnOffDly;

stRlsActvEdgRsng = SrvB_EdgeRising(stRls, &stat->stRlsActvEdgRsngOld);

*msg->stRlsActv = (bool)SrvX_TrnOffDly(stRlsActvEdgRsng,
                                        (&stat->tmrRlsActvRsng),
                                        SrvB_Mul_S32S32_S32(msg->RlsFunCal->tiRls_C,TIME_MS_10MS_RES),
                                        SrvB_Div_S32S32_S32(Dt,TIME_DT_1MS));
										
if(*msg->stRlsActv==TRUE)
{
*msg->rRls = msg->RlsFunCal->rRls_C;
}
else
{
*msg->rRls = PRC_ZERO;
} 										

stRlsActvEdgFlng = SrvB_EdgeFalling(*msg->stRlsActv, &stat->stRlsActvEdgFlngOld);

if(stRlsActvEdgFlng == 1)
{
stat->numRlsTryAbsDrvCyc = stat->numRlsTryAbsDrvCyc + 1;
}

stTrnOnDly =  (bool)SrvX_TrnOffDly(stRlsActvEdgFlng,
                                        (&stat->tmrRlsActvFlng),
                                        SrvB_Mul_S32S32_S32(msg->RlsFunCal->tiRlsWait_C,TIME_MS_10MS_RES),
                                        SrvB_Div_S32S32_S32(Dt,TIME_DT_1MS));

stat->stRlsActvTrnOffDly = !stTrnOnDly;

if(*msg->stRlsActv == TRUE)
{
*msg->rDesVal = *msg->rRls;
}
else
{
	  //linearizing cureve
*msg->rDesVal = SrvX_IpoCurveS16(msg->r,msg->rDesActr_CUR);
}




     #if(COL_DIGOUTCAL_FEAT == 1)
     if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
     {
         
         if (SrvB_GetBitU32_B(msg->stMon,DELIB_STDACTR_STMON_DTYLIMOFF_BP))
         {
             *msg->rDesVal = PRC_ZERO;
         }
         if (SrvB_GetBitU32_B(msg->stMon,DELIB_STDACTR_STMON_DTYLIMON_BP))
         {
              *msg->rDesVal = PRC_100;
         }
     }
     #endif


	if  (!(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP)))
	{
	*msg->rDesVal = SrvX_PT1S16(*msg->rDesVal,
							&stat->rDesValSlwRespState,
                            cal->tiSlwRespSimPT1_C,
                            Dt);
	}

	
	//When the openload status is active from Wup OL diagnosis the desired value is bypassed to failsafe value
	// for proper OL diagnosis
     #if(COL_DIAFADEOUT_FEAT == 1)
     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP)&&(msg->stOLActv))
        {
            *msg->rDesVal = cal->rDesValOff_C; /*Default value*/
        }
     #endif

	if( (*msg->stFirstEngStrt ==FALSE) &&
	    (((msg->CoEng_st_loc == (uint8)COENG_CRANKING) || (msg->CoEng_st_loc == (uint8)COENG_RUNNING)) ||
		(msg->VehV_v_loc >= cal->vThresFirstEngStrt_C)) )
	{	 
		*msg->stFirstEngStrt =  TRUE;
	}

	if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_ACTRACTVFIRSTENGSTRT_BP))	
	{
		if (*msg->stFirstEngStrt == FALSE)
		{
			*msg->rDesVal = cal->rDesValFirstEngStrt_C;
		}	
	}
	 
     /* Substitute the request status with actuator test (if active) request value */
     ATS_SubsVal ((*msg).rDesVal, msg->o_s_Ats);

     /* Return the value passed to the actuator to the ATS function */
     ATS_UpdActrVal (*msg->rDesVal, msg->o_s_Ats);

     /*********************************************************************************************/
     /***************************** ASCET BYPASS for StdActr_rDesVal ******************************/
     /*********************************************************************************************/
     /* if ASCET Bypass is ACTIVE     --> rDesValByp != 0x7fff (Holds the bypass requested value) */
     /* if ASCET Bypass is not ACTIVE --> rDesValByp == 0x7fff                                    */
     /* When ASCET Bypass is active, rDesVal is replaced with bypass requested value (rDesValByp) */
     if(msg->rDesValByp != 0x7fff) *msg->rDesVal = msg->rDesValByp;
     /* End of ASCET BYPASS for StdActr_rDesVal                                                   */
     // When the Actuator is not active yet the desired value is the failsafe value

	//If the actuator is not connected and detected through codavl or through PNP DELIB_STDACTR_STMON_ACTRAVL_BP is ZERO .
	//when there is any error in the powerstages or in the Actuator then the failsafe value is given
	if(!SrvB_GetBitU32_B(msg->stMon,DELIB_STDACTR_STMON_ACTRAVL_BP)|| !DSM_GetDscPermission(msg->FidOff))
	{
    *msg->rDesVal = cal->rDesValOff_C;
	}

/*Function to decide Minimum runtime and Minimum off time of the valve or pump*/
/*The trigger for mimimum runtime or off time is calculated based on present and previous values*/
/*The min runtime functionality is a sub libray call which returns the output and status during minruntime and off time*/
if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_MINRUN_BP)||SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP) )
{

    MinRnMsg.OffReq = FALSE;
    MinRnMsg.OnReq = FALSE;
    stRlsTrgOfftime = SrvB_EdgeFalling(SrvB_GetBitU32_B(*msg->stMonCo,DELIB_STDACTR_STMONCO_OFFTIMEACT_BP), &stat->stMinOffTimeOld);	
    /*Request conditions for minimum on time and Minimum off time*/
    if((((msg->rPs > cal->rPsOff_C)&& (*msg->rDesVal <= cal->rDesValOff_C))||
               (DSM_GetDscPermission(msg->FidPwrStgReEnaDis) && !stat->stFidOld_stc) ||
               ((stat->stMoCSOPOld) && (!SrvB_GetBitU16_B(msg->DevLib_stPwrStgEnaCond_loc, DEVLIB_MOCSOP_PSTSTACTV_BP))))&&
               !SrvB_GetBitU32_B(*msg->stMonCo,DELIB_STDACTR_STMONCO_MINRUNTIMEACT_BP))
       {

           MinRnMsg.OffReq = TRUE;
       }

    else if((((msg->rPs <= cal->rPsOff_C) && !SrvB_GetBitU32_B(*msg->stMonCo,DELIB_STDACTR_STMONCO_OFFTIMEACT_BP)) ||
	   stRlsTrgOfftime) &&
	   (*msg->rDesVal > cal->rDesValOff_C))
    {
        MinRnMsg.OnReq = TRUE;
    }
	else
	{
		;
	}


    MinRnMsg.minRun_snsrInfo = &sensinfo;
    MinRnMsg.Desired = *msg->rDesVal;
	//Fucntion call for Minruntime library
    DELIB_MINRUN_IMPL_MinrunTime(msg->MinRn,
                                 &MinRnMsg,
                                 msg->MinRncal
								);
	//Calculated desired value is updated in desired value message
    *msg->rDesVal = MinRnMsg.Out;
    SrvB_PutBitU32(msg->stMonCo,DELIB_STDACTR_STMONCO_MINRUNTIMEACT_BP , MinRnMsg.stRun);
    SrvB_PutBitU32(msg->stMonCo,DELIB_STDACTR_STMONCO_OFFTIMEACT_BP , MinRnMsg.stOff);

    if(SrvB_GetBit(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP))
    {
        //to limit the desired value based on temperature.
        if(*msg->rDesVal > cal->rDesValOff_C)
        {
            *msg->rDesVal = SrvB_Max_S16(*msg->rDesVal, MinRnMsg.rMin);
        }
    }
}
stat->stMoCSOPOld = SrvB_GetBitU16_B(msg->DevLib_stPwrStgEnaCond_loc, DEVLIB_MOCSOP_PSTSTACTV_BP);
stat->stFidOld_stc = DSM_GetDscPermission(msg->FidPwrStgReEnaDis);

/* Activation and Deactivation conditions */
#if(COL_PWMOUTCAL_FEAT == 1)
	if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
	{
		if (SrvB_TstBitInMask(*msg->stCoEng, cal->mskActrActv_C))
		{
			stActvnTmp = TRUE;
		}
		else 
		{
			stActvnTmp = FALSE;
		}
		stActvnTmpTrnOnDly 	= SrvX_TrnOnDlyBoolean_B(stActvnTmp, &stat->tiActvnDly, SrvB_Mul_U32U32_S32((uint32)cal->tiDlyActrActvn_C, (uint32)100000), Dt);
		if( (stActvnTmpTrnOnDly == TRUE) && (stat->stActvnTmpTrnOnDlyOld == FALSE))
		{
			SrvB_SetBit(*msg->stMonCo, DELIB_STDACTR_STMONCO_ACTRACTV_BP);
		}
		#if ((COL_STDACTRCLDSTRT_FEAT) == 1)
		if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_CLDSTRT_BP))
		{
			DELib_Snsr_Read(msg->StdReFrzCal->numTSens1ActrDeactvn_C, &tActvn1_Snsrinfo);
			DELib_Snsr_Read(msg->StdReFrzCal->numTSens2ActrDeactvn_C, &tActvn2_Snsrinfo);
			msg->TDlyActrDeactvnXAxis_mp = tActvn1_Snsrinfo.phyval;
			msg->TDlyActrDeactvnYAxis_mp = tActvn2_Snsrinfo.phyval;
			tiDlyActrDeactvn = SrvX_IpoMapS16S16(tActvn1_Snsrinfo.phyval,tActvn2_Snsrinfo.phyval,msg->tiDlyActrDeactvn_MAP);
			stDeactvnTmpTrnOffDly 	= SrvX_TrnOffDlyBoolean_B(stActvnTmp, &stat->tiDeactvnDly, SrvB_Mul_U32U32_S32((uint32)tiDlyActrDeactvn, (uint32)100000), Dt);
			if((stDeactvnTmpTrnOffDly == FALSE) && (stat->stDeactvnTmpTrnOffDlyOld == TRUE))
			{
				SrvB_ClrBit(*msg->stMonCo, DELIB_STDACTR_STMONCO_ACTRACTV_BP);
			}
		stat->stDeactvnTmpTrnOffDlyOld = stDeactvnTmpTrnOffDly;
		}
		#endif  //COL_STDACTRCLDSTRT_FEAT
	stat->stActvnTmpTrnOnDlyOld = stActvnTmpTrnOnDly;
	}
	#endif //COL_PWMOUTCAL_FEAT
	
	     //For Digital acuaators stDesVal interface is provided using the desired value
     *msg->stDesVal = SrvB_SwitchHystLR_S32_B(SrvB_MulDiv_S32S32S32_S16(*msg->rDesVal,DTY_CYC_100,PRC_100),
                                      cal->rHysLo_C,
                                      cal->rHysHi_C,
                                      &stat->stHysDesVal);
	
PARAM_UNUSED(Dt);
}
}
#endif

#endif
#endif

