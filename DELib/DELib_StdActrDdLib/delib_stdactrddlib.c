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

#ifndef _DELIB_STDACTRDDLIB_C
#define _DELIB_STDACTRDDLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/



#include "delib_stdactr_auto.h"


#if defined ( COL_STDACTR_FEAT )
#if (COL_STDACTR_FEAT == 1)
#include "delib_stdactrddlib_inf.h"
#include "delib_stdactrdd.h"
#include "delib_stdactrlib.h"
#include "delib_stdactrddlib.h"
/****************************************************************************************************/
/****************************************************************************************************/
/*                                  ######  ######                                                  */
/*                                  #     # #     #                                                 */
/*                                  #     # #     #                                                 */
/*                                  #     # #     #                                                 */
/*                                  #     # #     #                                                 */
/*                                  #     # #     #                                                 */
/*                                  ######  ######                                                  */
/*                                                                                                  */
/****************************************************************************************************/



/**************************************************************************************************/
/* Function Name        : DELib_StdActrDD()                                                         */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/
  void DELib_StdActrDD( ActrElec_DDMsg                  *msg,
                      DELib_StdActr_Cal_t         const *cal,
                      uint32                            swtConf_C,
                      ActrElec_DDStat                   *stat,
                      DELib_StdActrDD_mp                *mp,
                      sint32 Dt)

{

sint16 rPs;
#if((COL_PWMOUTCAL_FEAT == 1))
      Pwmout_appar_t      PWM_local = {0,0,0,0,0};           /* local structure definition for Pwmout_appar_t*/
#endif

#if ((COL_PWMOUTCAL_FEAT) == 1 )

    sint16              frqPs;              /* desired frequency of PWM signal */
    sint16              tiPeriod;           /* local variable of tiPer_c */
    sint16              rPerUnit;           /* Local variable of PWM_rPerUn */
    sint16              rPsLim;             /*rPs limit value*/
	#if(ECU_GENR_SY == 6)
	sint16 rPsInv;
	#endif
	DELIB_HLDMSG_IMPL HldMsg;				//message structure used for holding current limitation
	DELib_Snsr_Info sensinfo;
	DELib_Snsr_Info Engtemp_Snsrinfo;

#endif

#if(COL_STDACTRDITHER_FEAT)
	sint16 rPsDither;
	DELib_Snsr_Info tDitherAmp;
#endif
//***************************Initilization section for local variables************************************
#if ((COL_HBROUTCAL_FEAT ==1))
	uint8 		temp;
	temp  = 0;
#endif



/***********************************************************************************************************/

    //Duty cycle converion curve from %
     rPs = SrvX_IpoMapS16S16(msg->rActr,msg->EnvP_p_loc,msg->rCnv_MAP);


	#if(COL_PWMOUTCAL_FEAT ||COL_HBROUTCAL_FEAT)
     if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP) || SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))
     {
      *msg->rpsMax = msg->pwmout->rMax_C;
      *msg->rpsMin = msg->pwmout->rMin_C;
     }
	#endif

	if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
    {
        *msg->rpsMax = DTY_CYC_MAX;
        *msg->rpsMin = DTY_CYC_MIN;
    }

/********************************* Diagnosis FadeOut Function ***************************************/
//diagnostic dutycycle should be given when the pump is in diagnostic mode at the start up.
//Diagnostic mode is detected in monitoring functions of stdactr
/*****************************************************************************************************/
#if (COL_DIAFADEOUT_FEAT == 1)
        if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DIAFADEOUT_BP))   /* select Diagnosis FadeOut-Mode (BIT2:  1=ON  0=OFF) */
        {

            if(SrvB_GetBitU32_B(msg->stMon, DELIB_STDACTR_STMON_DIAMODE_BP))
              {
               *msg->rpsMax    = SrvB_Min_S16(*msg->rpsMax,msg->diafadeoutcal->rDiaMax_C);
              }
        }

#endif //diafadeout

#if ((COL_PWMOUTCAL_FEAT ==1) )
if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
{

	   /*******************************************************/
	   /*Library to calculate the maximum holding dutycycle*/
	   /*******************************************************/
	   HldMsg.ActrElec_rDesValOld = stat->rActrOld;
	   HldMsg.ActrElec_rDesVal = msg->rActr;
	   HldMsg.ActrElec_rMin = *msg->rpsMin;
	   HldMsg.ActrElec_rMax = *msg->rpsMax;
	   HldMsg.snsr_Info = &sensinfo;
	   HldMsg.Epm_nEng_loc = msg->Epm_nEng_loc;

	   DELIB_HLDCURLIMIT_IMPL_HldCurLimit(msg->HldLmt,
	                                      &HldMsg,
										  msg->HldLmtCal);
       //Max limit of the rps is calculated and updated
	   *msg->rpsMax = SrvB_Min_S16(*msg->rpsMax,HldMsg.ActrElec_rMax) ;
	   stat->rActrOld = msg->rActr ; /*copy previous raster value */


	/*************************************************************************************************/
	//Change in frequency of the output dependent on the oil temperature for some pumps.
	/*************************************************************************************************/


    PWM_local = *(msg->pwm);
    #ifndef __ASW_NAMES__
        tiPeriod = PWM_local.Pwmout_tiPeriod;
        rPerUnit = PWM_local.Pwmout_rusPerUnit;
    #else
        tiPeriod = PWM_local.tiPer_C;
        rPerUnit = PWM_local.rPerUn_C;
    #endif
	
	DELib_Snsr_Read(cal->numEngDaFrqPs_C, &Engtemp_Snsrinfo);
	mp->tEngDaFrqPs_mp = Engtemp_Snsrinfo.phyval;
    #if (COL_EXTFRQDMD_FEAT ==1)
	//time period calculation for hwe with frequency interface PrfXXX_fActr
	if (SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_EXTFRQDMD_BP))
	{
	    tiPeriod = SrvB_Div_S32S32_S16(TIMEDT_RES_REV,SrvB_MulDiv_S32S32S32_S32(rPerUnit,msg->fActr,TVAVSADIA_FRQ_RES_REV));
	}
    #else
	//time period calculation for hwe with the calibrated frequency
   if(tiPeriod == 0)
	{
    frqPs = SrvX_IpoCurveS16(mp->tEngDaFrqPs_mp,msg->frqPs_CUR);
    tiPeriod = SrvB_Div_S32S32_S16(TIMEDT_RES_REV,SrvB_MulDiv_S32S32S32_S32(rPerUnit,frqPs,TVAVSADIA_FRQ_RES_REV));
	}
    #endif
	mp->tiPeriod_mp = tiPeriod;

	#ifndef __ASW_NAMES__
    PWM_local.Pwmout_tiPeriod = tiPeriod;
	rPsLim = SrvB_MulDiv_S32S32S32_S16(290 * 100, DTY_CYC_RES_REV, PWM_local.Pwmout_tiPeriod * msg->pwm->Pwmout_rusPerUnit);
	#else
    PWM_local.tiPer_C = tiPeriod;
	rPsLim = SrvB_MulDiv_S32S32S32_S16(290 * 100, DTY_CYC_RES_REV, PWM_local.tiPer_C * msg->pwm->rPerUn_C);
	#endif

    /********************************************************************************/
	//Dutycycle limitation based on the debounce time of the powerstage DFC's
	//Calculation of the functionality and its trigger is provided in monitoring
	/********************************************************************************/
	mp->rPsDiaLim_mp = rPsLim;

	if(SrvB_GetBitU32_B(msg->stMon, DELIB_STDACTR_STMON_DTYLIMON_BP))
	{
     *msg->rpsMin = SrvB_Max_S16(*msg->rpsMin,rPsLim);
     *msg->rpsMax = SrvB_Min_S16(*msg->rpsMax,SrvB_Mul_S32S32_S16(100 /*100%*/, DTY_CYC_RES_REV) - rPsLim );
	}

}
#endif //PWMOUT_FEAT

       #if(COL_STDACTRDITHER_FEAT)
  	  	if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_DITHER_BP))
		{
	  	  	DELib_Snsr_Read(msg->tDitherAmp_C, &tDitherAmp);
			msg->Dither_ptr->xAmp=SrvX_IpoMap_S16S16_S16(rPs,tDitherAmp.phyval,
														 msg->rDitherAmp_MAP[0],
														 msg->rDitherAmp_MAP[1],
														&(msg->rDitherAmp_MAP[2]),
														&(msg->rDitherAmp_MAP[2+msg->rDitherAmp_MAP[0]]),
														&(msg->rDitherAmp_MAP[2+msg->rDitherAmp_MAP[0]+msg->rDitherAmp_MAP[1]]));
	  	  	msg->Dither_ptr->en  = TRUE;
	  	  	rPsDither = DELib_Dither(msg->Dither_ptr, stat->Dither_Stat_ptr, Dt);
	        rPs+=rPsDither;
		}
        #endif
   if((msg->DevLib_stPwrStgEnaCond_loc & cal->stActrStop_C) >0)
      {
	     rPs = cal->rActrStop_C;
      }
	/*Power stage outputs are provided to Hwe if the powerstage is active*/
	/*the status of the powerstage is provided in the monitoring*/
   if(!SrvB_GetBitU32_B(msg->stMon, DELIB_STDACTR_STMON_PWRSTGACTV_BP))
     {
         rPs = cal->rPsOff_C;


                #if(COL_HBROUTCAL_FEAT ==1 )
					if( SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP) && !SrvB_GetBitU32_B(msg->stMon, DELIB_STDACTR_STMON_HBRCTLDEDIA_BP) ) //Hbrige controlled by DEDia
						{
							(void)Hbr_SwitchOff(msg->sig_O_HBR);
						}
				#endif
		 
				#if ((COL_PWMOUTCAL_FEAT) == 1)
                if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
                {
                   /* call the PWM shut-off function */
                   Pwmout_SwitchOffFunc(msg->sig_O_P);
                }
                #endif

                #if ((COL_DIGOUTCAL_FEAT) == 1)
                if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGDIG_BP))
                {
                    //dio_switchoff should not be called for PNP since theis will make the detection of OL and SCG not possible
                    if(SrvB_GetBitU32_B(msg->stMon, DELIB_STDACTR_STMON_ACTRAVL_BP))
                            {
                                Dio_SwitchOffFunc(msg->sigdig_O_D);
                            }
                    else
                    {
                    }

                }
                #endif


        }

     else
     {

         /*****************************************************************************************/
         /******************************* ASCET BYPASS for StdActr_rPs ****************************/
         /*****************************************************************************************/
         /* if ASCET Bypass is ACTIVE     --> rPsByp != 0x7fff (Holds the bypass requested value) */
         /* if ASCET Bypass is not ACTIVE --> rPsByp == 0x7fff                                    */
         /* When ASCET Bypass is active, rPs is replaced with bypass requested value (rPsByp)     */
         if(msg->rPsByp != 0x7fff)
         {
             rPs = msg->rPsByp;
         }
         /* End of ASCET BYPASS for StdActr_rPs                                                   */


		ATS_SubsVal (&rPs, msg->o_dtycyc_s_Ats);

         //Battery correction done for PWm and Hbridges.
        #if((COL_PWMOUTCAL_FEAT ||COL_HBROUTCAL_FEAT) == 1 )
         if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP) ||SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))
         {
             if (msg->pwmout->swtBattCor_C != 0)
             {
                 rPs = SrvB_MulDiv_S32S32S32_S16(rPs, msg->BattU_facCor_loc, FACT_RES_REV);
             }
         }
        #endif // pwm&&Hbr
		

		/* Set a replacement value if the actuator is not active*/
		#if(COL_PWMOUTCAL_FEAT == 1)
		if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
		{
			if(!SrvB_GetBitU32_B(msg->stMonCo, DELIB_STDACTR_STMONCO_ACTRACTV_BP))
			{
				rPs = cal->rPsActrOff_C;
			}
		}
		#endif //COL_PWMOUTCAL_FEAT

         /*Limit the rps values between the updated limits*/
         rPs = SrvB_RangeLimiter_S16(rPs,*msg->rpsMin,*msg->rpsMax);

        #if ((COL_PWMOUTCAL_FEAT) == 1)
         if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGPWM_BP))
         {
		    /******************************* PWM Inversion (Module_swtDutyCycInv_C = stLvl_C)************************************************/
                #if(ECU_GENR_SY == 6)  /* Only for MDG Software */
				    if(msg->swtDutyCycInv_C == 3)
				    {
					    rPsInv = SrvB_Sub_S32S32_S16(DTY_CYC_MAX, rPs);
				        mp->rPsInv_mp = rPsInv;
						rPsInv = SrvB_RangeLimiter_S16(rPsInv,*msg->rpsMin,*msg->rpsMax);
				        Pwm_Out(msg->sig_O_P, rPsInv, &PWM_local);
				    }
					else
					{
						mp->rPsInv_mp = rPs;
						Pwm_Out(msg->sig_O_P, rPs, &PWM_local);
					}
				#else
				Pwm_Out(msg->sig_O_P, rPs, &PWM_local);
                #endif
		        /*******************************PWM Inversion End*********************************************/	
            
         }
       #endif

       #if(COL_HBROUTCAL_FEAT ==1)
        if(SrvB_GetBitU32_B(swtConf_C, DELIB_STDACTR_SWTCONF_PWRSTGHBR_BP))
          {
              (void)Hbr_SwitchOn(msg->sig_O_HBR);
              (void)Hbr_SetOutPeriod(msg->sig_O_HBR, msg->StdHbrCal->tiHbrPer_C);                     // Set the HBR output period
              (void)Hbr_SetOutDtyCyc(msg->sig_O_HBR,SrvB_MulDiv_S32S32S32_S16(rPs,MAXSINT16,DTY_CYC_MAX));       // Set the HBR output dutycycle
          }
      #endif

  }

      *msg->rPs = rPs;
      *msg->stPs =   SrvB_SwitchHystLR_S32_B(rPs,cal->rHysLo_C,cal->rHysHi_C,&stat->stHys);
      PARAM_UNUSED(Dt);
  }

#endif
#endif
#endif
