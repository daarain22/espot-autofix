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

#ifndef _DELIB_STDSENSVDLIB_C
#define _DELIB_STDSENSVDLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
#include "delib_stdsens_auto.h"


#if (COL_STDSENS_FEAT== 1)
#include "delib_glbdef.h"
#include "delib_stdsens_dat.h"
#include "delib_stdsensvdlib.h"
#include "StdSens.h"

/**************************************************************************************************/
/*                                                                                                */
/* INTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/
  
  sint16 DELib_StdSens_Gradient(sint32 Val,
                                sint32 ValOld,
                                sint32 Dt);

  sint16 DELib_StdSens_Gradient(sint32 Val,
                                sint32 ValOld,
                                sint32 Dt)
  {
     sint32 tmp;
     sint16 drVal;

     tmp   = SrvB_Mul32((SrvB_Sub16(Val,ValOld)),TIME_DT_1S);
     drVal = SrvB_Div16(tmp,Dt);

     return(drVal);
  }
    
      #if(COL_FLOAT_FEAT==1)
  real32 DELib_StdSens_Gradient_f(real32 Val,
                                real32 ValOld,
                                real32 dt);

  real32 DELib_StdSens_Gradient_f(real32 Val,
                                real32 ValOld,
                                real32 dt)
  {
     real32 tmp_r32;
     real32 drVal_r32;

     tmp_r32   = Val - ValOld;
     drVal_r32 = (tmp_r32 / dt);

     return(drVal_r32);
  }
  #endif
 /*****************************************************************************************************/
 /*                                                                                                   */
 /*                                      #     # ######                                               */
 /*                                      #     # #     #                                              */
 /*                                      #     # #     #                                              */
 /*                                      #     # #     #                                              */
 /*                                       #   #  #     #                                              */
 /*                                        # #   #     #                                              */
 /*                                         #    ######                                               */
 /*                                                                                                   */
 /* Function Name        : DELib_StdSens_VD()                                                               */
 /* Function description : This function is performing the following functionalities:                 */
 /*                        - Physical Range check for the sensed temperature                          */
 /*                        - Transstage functionality (replacement value and DSQ handling)            */
 /*                        - Gradient calculation                                                     */
 /*                        - PT1 filtering                                                            */
 /*                        - ATS intervention                                                         */
 /*                                                                                                   */
 /* Input parameters     : DELib_StdSens_VD_msg       Structure to pass messages, DFCs, Systemconts, Fids...*/
 /*                        DELib_StdSens_Cal_t        Structure to pass application-constants               */
 /*                        DELib_StdSens_VD_stat      Structure to pass statics for function                */
 /*                        DevLib_TransStagePar Parameters for Transstage                             */
 /*                        SrvX_RampParam_t     Ramp parameters for Transstage                        */
 /*                        DevLib_PhysRng_t     Physical range parameters                             */
 /*                        modelvalue           Model value from Inline function                      */
 /*                        DELib_StdSens_GradCal_t    Structure to pass application-constants for gradient  */
 /*                        Dt                   Scheduling time of the Calling process                */
 /*                                                                                                   */
 /* Return value         : None                 Parameters passed by reference                        */
 /*                                                                                                   */
 /*****************************************************************************************************/
 #if((COL_ADCSENS_FEAT == 1) || (COL_PWMSENS_FEAT == 1) || (COL_CANSENS_FEAT == 1) || (COL_SENTSENS_FEAT == 1) || (COL_DIGSENS_FEAT == 1))

  void DELib_StdSens_VD(DELib_StdSens_VD_msg            *msg,
                        DELib_StdSens_Cal_t     const   *cal,
                        uint32                          swtConf_C,
                        DELib_StdSens_VD_stat           *stat,
                        DevLib_TransStagePar    const   *TransStage,
						#if(COL_FLOAT_FEAT==1)
						DELib_TransStagePar    const   *TransStage_f,
						#endif
                        SrvX_RampParam_t        const   *RmpSlp,
						#if(COL_FLOAT_FEAT==1)
						SrvF_RampParam_t        const   *RmpSlp_f,
						#endif
                        sint16                          modelvalue,
						#if(COL_FLOAT_FEAT==1)
						real32                          modelvalue_f,
						#endif
                        DELib_StdSens_GradCal_t const   *gradcal,
                        sint32                          Dt
                        )
{

  /* Local structure for holding inputs to transstage function*/
  DevLib_TransStageInput DELib_StdSens_TransStageInput;
  
  #if(COL_FLOAT_FEAT==1)
  DELib_TransStageInput DELib_StdSens_TransStageInput_f;
  #endif
  
  #if(COL_SPDUP_FEAT ==1)
    sint16 tidelaydt1; /*local variable for Dt1 time delay parameter*/
    sint16 kddt1; /*local variable for Dt1 slope parameter*/
    sint32 tidelaydt1conv; /*local variable for Dt1 time delay parameter*/
    sint32 kddt1conv; /*local variable for Dt1 slope parameter*/
	SrvX_DT1Param_t SpdUpDT1Param;
	#if(COL_FLOAT_FEAT==1)
	SrvF_DT1Param_t SpdUpDT1Param_f;
	SrvF_PT1Param_t SpdUpPT1Param_f;
	#endif
  #endif
   
   #if(COL_FLOAT_FEAT==1)
   SrvF_PT1Param_t    PT1Param_f;
   SrvF_PT1Param_t    dtPT1Param_f;
   #endif
   
  /* For Gradient calculation */
	 sint16              tAct;
     #if(COL_FLOAT_FEAT==1)
	 real32              tAct_r32 ;
	 #endif
  sint16                 dtAct;
     #if(COL_FLOAT_FEAT==1)
	 real32              dtAct_r32 ;
	 #endif
  #if(COL_RELPRES_FEAT ==1)
  sint16                 tRelSensmsg; 
  #if(COL_FLOAT_FEAT==1)
  real32				 tRelSensmsg_r32;
  #endif
  #endif
  bool                   stSnsrState;  /** TRUE -  sensor detected , FALSE - no sensor detected**/

  #if(COL_ADCINDIGOUT_FEAT == 1)
  uint8  				 stRaw;
  #endif /*(COL_ADCINDIGOUT_FEAT == 1)*/
  


  #if(COL_ADCINDIGOUT_FEAT == 1)
  stRaw = 0;
  #endif /*(COL_ADCINDIGOUT_FEAT == 1)*/
  
      #if(COL_FLOAT_FEAT==1)
	 tAct_r32 = (real32)0;
	 #endif
	 
	 #if((COL_FLOAT_FEAT==1) && (COL_RELPRES_FEAT ==1))
	 tRelSensmsg_r32  = (real32)0;
	 #endif

  /*Initialise the structure -> very important*/
  DELib_StdSens_TransStageInput.stSig = DSM_QUAL_ALL_OK;
  /* Initialise error status */
  DELib_StdSens_TransStageInput.stErr = 0;
  
  #if(COL_FLOAT_FEAT==1)
  DELib_StdSens_TransStageInput_f.stSig = DSM_QUAL_ALL_OK;
  DELib_StdSens_TransStageInput_f.ModVal = (real32)NULL;
  /* Initialise error status */
  DELib_StdSens_TransStageInput_f.stErr = 0;
  #endif
  
  /* Code for Relative Pressure calculation */
  #if(COL_RELPRES_FEAT==1) /* if relative pressure feature is enabled */
			if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_RELPRES_BP))/* condition to check the position of the relative pressure switch selection */
			{
				tRelSensmsg =  SrvB_Sub16(msg->tSensmsg,msg->envp);  /* Take the relaive pressure value */
				#if(COL_FLOAT_FEAT==1)
				if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
				{
				tRelSensmsg_r32 =  msg->tSensmsg_f - ((real32)msg->envp * (real32)100); 
				}
				#endif
			}
			else
			{
				tRelSensmsg = msg->tSensmsg;  /* Take the normal pressure value */
				#if(COL_FLOAT_FEAT==1)
				if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
				{
				tRelSensmsg_r32 =  msg->tSensmsg_f; 
				}
				#endif
			}
				msg->tSensmsg = tRelSensmsg;
				#if(COL_FLOAT_FEAT==1)
				if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
				{
				 msg->tSensmsg_f = tRelSensmsg_r32; 
				}
				#endif
  #else /* if relative pressure feature is disabled */
			/* do nothing */ 
			/* takes the value before the eep signal selector switch */
  #endif
/* End of Code for Relative Pressure calculation */
  

      /* Input value is set */

  DELib_StdSens_TransStageInput.InVal = msg->tSensmsg;
  #if(COL_DIGSENSPLAUS_FEAT == 1)
  if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_DIGSENSPLAUS_BP))
  {
	 DELib_StdSens_TransStageInput.InVal = msg->stActSensPlaus;
  }
  #endif
  
  #if(COL_FLOAT_FEAT==1)
  if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
  {
  DELib_StdSens_TransStageInput_f.InVal = msg->tSensmsg_f;
  }
  #endif

stSnsrState =  SrvB_GetBitU32_B(swtConf_C, SENS_SWTCONF_ENABLE_BP) &&
					(!(SrvB_GetBit(swtConf_C, SENS_SWTCONF_STDSENSFULLDEACTV_BP)
		|| SrvB_GetBitU32_B(swtConf_C, SENS_SWTCONF_STDSENSPNP_BP)
		) || msg->bCodAvl);

    if(stSnsrState)
    {  /**** perform PRC****/

    /* Get the error status from inhibit matrix */
  if (!DSM_GetDscPermission(msg->frzVal))
  {
     /* Final defect ? */
     if (!DSM_GetDscPermission(msg->rplVal))
     {
        SrvB_SetBit(DELib_StdSens_TransStageInput.stErr, FINAL_DEFECT);
     }

     SrvB_SetBit(DELib_StdSens_TransStageInput.stErr, TEMP_DEFECT);
  }

   #if(COL_FLOAT_FEAT==1)
   if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
   {
     if (!DSM_GetDscPermission(msg->frzVal))
  {
     /* Final defect ? */
     if (!DSM_GetDscPermission(msg->rplVal))
     {
        SrvB_SetBit(DELib_StdSens_TransStageInput_f.stErr, FINAL_DEFECT);
     }

     SrvB_SetBit(DELib_StdSens_TransStageInput_f.stErr, TEMP_DEFECT);
  }
  DELib_StdSens_TransStageInput_f.ModVal = modelvalue_f;
  }
   #endif
  /* Get the model value through the inline function of the module itself*/
  DELib_StdSens_TransStageInput.ModVal = modelvalue;

  /* For Gradient calculation */
  tAct = *msg->tunfltmsg;
  #if(COL_FLOAT_FEAT==1)
  if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
  {
  tAct_r32 = *msg->tunfltmsg_f;
  }
  #endif

  /* Calling the Transatge functinality for error handling */
  *msg->tunfltmsg = DevLib_TransStage(  &stat->TransStageState     /* static state structure */
                                      ,&DELib_StdSens_TransStageInput   /* Input structure        */
                                      ,TransStage                 /* Parameter Structure    */
                                      ,RmpSlp                     /* Ramp slopes            */
                                      ,Dt                         /* Sampling time          */
                                       );
	#if(COL_FLOAT_FEAT==1)
	if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
	{									   
									     /* Calling the Transatge functinality for error handling */
  *msg->tunfltmsg_f = DELib_TransStage(  &stat->TransStageState_f     /* static state structure */
                                      ,&DELib_StdSens_TransStageInput_f   /* Input structure        */
                                      ,TransStage_f                 /* Parameter Structure    */
                                      ,RmpSlp_f                     /* Ramp slopes            */
                                      ,((real32)Dt * (real32)TIME_RES_FL)                         /* Sampling time          */
                                       );
	}
	#endif								   

  /* Gradient calculation */
  if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_GRADIENT_BP))
  {
     /* Calculating signal gradient = temperature change */
     dtAct = DELib_StdSens_Gradient(*msg->tunfltmsg, tAct, Dt);
     /* Filter to reduce runaways */
     dtAct = SrvX_PT1S16(dtAct, &stat->dtActFltState,gradcal->tidtPT1_C, Dt);
	#if(DELIB_RQONE00422998_SC == 1)
	if(DSM_GetDscPermission(msg->FIdgradrngchk))
	{
	/* Gradient range check */
	PARAM_UNUSED(DSM_DebRepCheck(msg->gradrngchk
				,(SrvB_Abs16(dtAct) > msg->dtGradThres_C)?
				DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
				,0
				,(uint32)Dt
				));
	}
	#endif //DELIB_RQONE00422998_SC == 1
     *msg->dtActmsg = dtAct; /*PrcPerSec*/
	 #if(COL_FLOAT_FEAT==1)
	 if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
	 {
	 dtAct_r32 = DELib_StdSens_Gradient_f(*msg->tunfltmsg_f, tAct_r32, ((real32)Dt * (real32)TIME_RES_FL));
	 dtPT1Param_f.T1	=	msg->tidtPT1_f;
	 dtAct_r32 = SrvF_PT1(dtAct_r32,&dtPT1Param_f,&stat->dtPT1State_f, ((real32)Dt * (real32)TIME_RES_FL));
	 *msg->dtActmsg_f = dtAct_r32; /*PrcPerSec*/
	 }
	#if(DELIB_RQONE00422998_SC == 1)
	if(DSM_GetDscPermission(msg->FIdgradrngchk))
	{
	/* Gradient range check */
	PARAM_UNUSED(DSM_DebRepCheck(msg->gradrngchk
				,(SrvF_Abs_R32(dtAct_r32) > msg->dtGradThres_f_C)?
				DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
				,0
				,(uint32)Dt
				));
	}
	 #endif
	#endif //COL_FLOAT_FEAT == 1
  }

  *msg->tmsg = SrvX_PT1S16(*msg->tunfltmsg, &stat->tFltState,cal->tiPT1_C, Dt);
	
	#if(COL_FLOAT_FEAT==1)
	if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
	{
	PT1Param_f.T1	=	msg->tiPT1_f;
	*msg->tmsg_f = SrvF_PT1(*msg->tunfltmsg_f,&PT1Param_f,&stat->PT1State_f, ((real32)Dt * (real32)TIME_RES_FL));
	}
	#endif
	
	#if(COL_ADCINDIGOUT_FEAT==1)
	if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_ADCINDIGOUT_BP))
		{
			msg->stRaw  = SrvB_SwitchHystLR_S32_B(*msg->tmsg,
											msg->tLoThres_C,
											msg->tHiThres_C,
											msg->stHysRawVal);
										
			PARAM_UNUSED(DSM_DebRepCheck(msg->RngFltDetn
						,((*msg->tmsg >= msg->tLoThres_C) && (*msg->tmsg <= msg->tHiThres_C)) ?
						DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK
						,0
						,(uint32)Dt
						));
        stRaw = msg->stRaw;	
		DELib_GlbAdp_DDSens( &stRaw,
                           (bool)SrvB_GetBit(swtConf_C, SENS_SWTCONF_INVDIGIN_BP),
                           &stat->stDebDigSens,
                           *msg->DigInCal,
                           Dt);
		*msg->tmsg = stRaw;
	}
	#endif  /* End of (COL_ADCINDIGOUT_FEAT==1) */

/*
  // Substitute the request with actuator test value if ATS is active
  ATS_SubsVal (&rEGRCPmpIn, EGRCPmp_O_P_ATS);

  // Initialize the signal quality to be OK
  stDSQ = DSM_QUAL_ALL_OK;                                       --> Kommentare unten falsch?

  // Return the value passed to the actuator to the ATS function
  ATS_UpdActrVal(rEGRCPmpIn, EGRCPmp_O_P_ATS);
*/

  /* Replace the value of message with the value from tester (or from application) */
  ATS_SubsVal(msg->tmsg,msg->ats);

  if(ATS_GetStatus(msg->ats) == ATS_ST_ACT )
  {
     /* Actuator test active - the sensor delivers value from tester */
     DSM_RepSignalQuality(msg->sens,DSM_QUAL_TESTER);
  }
  else
  {
     DSM_RepSignalQuality(msg->sens, DELib_StdSens_TransStageInput.stSig);
	 #if(COL_FLOAT_FEAT==1)
	if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
	{
	 DSM_RepSignalQuality(msg->sens, DELib_StdSens_TransStageInput_f.stSig);
	}
	 #endif
  }

  }   /** end of PRC**/

        else
        {
			if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_STDSENSFULLDEACTV_BP) || SrvB_GetBit(swtConf_C, SENS_SWTCONF_STDSENSPNP_BP))
			{
				DSM_RepSignalQuality(msg->sens, msg->stSnsrAvlDSQ_C);
				*msg->tmsg = msg->tDflVal;
				#if(COL_FLOAT_FEAT==1)
				*msg->tmsg_f = msg->tDflVal_f;
				#endif
				#if(COL_ADCINDIGOUT_FEAT==1)
				if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_ADCINDIGOUT_BP))
				{		
					DSM_RepCheck (msg->RngFltDetn
                        ,DSM_FAULT_PERCENT_00
                        ,DSM_TST_READY
                        ,DSM_DEBOUNCE_PERCENT_00
                        ,0
                        );
				}		
				#endif	
			}
        }

  
  /* code for speed up functionality implementation */
  #if(COL_SPDUP_FEAT == 1) /* Speed up function is enabled */
  if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_SPDUP_BP))
  {         
/* Parameter calculation for DT1 filter */	
	tidelaydt1  = SrvX_IpoCurveS16(msg->SpdUpEpmnEng,msg->tiDelayDT1_CUR); /* time delay for DT1 filter depending on engine speed */
	tidelaydt1conv = SrvB_Div32(CONV_T1_16_4_TO_1_T1_32,(sint32)tidelaydt1); /*converting the tidelay to 32 bit*/
	kddt1 = SrvX_IpoCurveS16(msg->SpdUpEpmnEng,msg->KdDT1_CUR); /* slope for DT1 filter depending on engine speed */
    kddt1conv = SrvB_MulDiv32(KD_RES_REV,(sint32)kddt1,KD_RNGINC_TO_KD); /*converting the slope to 32 bit*/
    SrvX_DT1SetParam(&SpdUpDT1Param,tidelaydt1conv,kddt1conv); /* Setting the parameters for DT1 filter */

	/* Assigning the DT1 parameters calculated from the curve using the Enigne speed */
/* Parameter calculation for PT1 filter */	
   msg->dt1out = SrvX_DT1S16(*msg->tmsg,&stat->DT1State,&SpdUpDT1Param, Dt); // dt1 filter in speed up function
   msg->pt1out = SrvX_PT1S16(msg->dt1out,&stat->PT1State,msg->SpdUpCal->tiPT1_C, Dt); // pt1 filter in speed up function
   *msg->tprdcmsg = SrvB_Add_S32S32_S16(*msg->tmsg,msg->pt1out); // add up the predicted value

	if(msg->SpdUpCal->swtActvtSpdUp_C == (uint8)1) /* switch to activate speed up in the main stream - module_t = module+tPrdc*/
	{
		*msg->tmsg = *msg->tprdcmsg;
	}
	else
	{
	/* Do nothing */
	}
	#if(COL_FLOAT_FEAT==1)
	if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
	{
    SpdUpDT1Param_f.T1 = ((real32)tidelaydt1 / (real32)100.204892966361);
	SpdUpDT1Param_f.Kd = ((real32)kddt1 / (real32)1000);
	SpdUpPT1Param_f.T1 = msg->tiSpdUpPT1_f ;
	
	/* Assigning the DT1 parameters calculated from the curve using the Enigne speed */
/* Parameter calculation for PT1 filter */	
   msg->dt1out_f = SrvF_DT1(*msg->tmsg_f,&SpdUpDT1Param_f,&stat->DT1State_f,((real32)Dt * (real32)TIME_RES_FL));
   msg->pt1out_f = SrvF_PT1(msg->dt1out_f,&SpdUpPT1Param_f,&stat->SpdUpPT1State, ((real32)Dt * (real32)TIME_RES_FL)); // pt1 filter in speed up function
   
   *msg->tprdcmsg_f = (*msg->tmsg_f + msg->pt1out_f); // add up the predicted value

	if(msg->SpdUpCal->swtActvtSpdUp_C == (uint8)1) /* switch to activate speed up in the main stream - module_t = module+tPrdc*/
	{
		*msg->tmsg_f = *msg->tprdcmsg_f;
	}
	else
	{
	/* Do nothing */
	}
	}
	#endif
	 
  }
  #endif
}

#endif

#endif

#endif
