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

#ifndef _DELIB_STDSENSVDMONLIB_C
#define _DELIB_STDSENSVDMONLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
#include "delib_stdsens_auto.h"


#if (COL_STDSENS_FEAT== 1)

#include "delib_glbdef.h"
#include "delib_stdsens_dat.h"
#include "delib_stdsensvdmonlib_dat.h"
#include "delib_stdsensvdmonlib.h"
#include "StdSens.h"

  void DELib_StdSens_VDMon(DELib_StdSens_VDMon_msg            *msg,
                        uint32                          swtConf_C,
						#if (COL_PLAUS_FEAT==1 || COL_DIGSENS_FEAT==1 || DELIB_RQONE00422998_SC==1)
                        DELib_StdSens_VDMon_stat           *stat,
						#endif
                        #if(COL_STDSENSPHYSRNGCHK_FEAT == 1)
                        DevLib_PhysRng_t        const   *PhysRngPar,
                        #endif
						#if(COL_STDSENSPHYSRNGCHK_FEAT == 1 && COL_FLOAT_FEAT == 1)
                        DELib_PhysRng_t        const   *PhysRngPar_f,
                        #endif
                        #if(COL_PLAUS_FEAT ==1)
                        DELib_StdSens_PlausCal_t const *PlausCal,
                        #endif
                        DELib_StdSens_Cal_t    const *cal,
						#if(COL_DIGSENSPLAUS_FEAT ==1)
                        DELib_StdSens_DigSensPlausCal_t const *DigSensPlausCal,
						#endif	
						DELib_StdSens_VDMon_mp  			*mp,   
                        sint32                          Dt
                        )
{

  /* Local structure for holding inputs to transstage function*/
  DevLib_TransStageInput DELib_StdSens_TransStageInput;
  
  #if(COL_FLOAT_FEAT==1)
  DELib_TransStageInput DELib_StdSens_TransStageInput_f;
  #endif

 #if (COL_STDSENSPHYSRNGCHK_FEAT == 1) 
 DELib_Snsr_Info temp_sensor;
 #endif
 
 #if(DELIB_RQONE00422998_SC == 1)
  DevLib_PhysRng_t	DynThresPhysRngPar;
 #if(COL_FLOAT_FEAT==1)
 DELib_PhysRng_t	DynThresPhysRngPar_f;
 #endif //COL_FLOAT_FEAT
 #endif//DELIB_RQONE00422998_SC
 #if (COL_PLAUS_FEAT ==1)
 /* Local definitions for Plaus Check */
 DELib_Snsr_Info Plaus_Snsr_Info;
 DELib_Snsr_Info numSel1_Snsr_Info;
 DELib_Snsr_Info numSel2_Snsr_Info;
 sint16          xPlausDiff;
 uint8           numPlausSnsr;
 uint8           ctPlausErr;
 uint8           count;
 bool            stOnePlausSnsrInVld;
 bool 			 stTrnOnDly;
 bool            stEngOffTi;
 bool            stEngOffPlaus;
 bool            stRefTempLimOK;
 bool            stEcuOffTi;
 bool            stphyval;
 bool            stParkHeatrDeactv;
 sint16          RefTempLo;
 sint16			 RefTempHi;
 bool			 stPlausStop;
 #if(COL_FLOAT_FEAT==1)
    real32          xPlausDiff_f;
	real32          RefTempLo_f;
	real32			RefTempHi_f;
	uint8			count_f;
 #endif
   

 #endif

  bool                   stSnsrState;  /** TRUE -  sensor detected , FALSE - no sensor detected**/

  #if (COL_DIGSENSPLAUS_FEAT ==1)
	uint8 stActSens;                                    
    uint8 stActSensInAct;                                                                              
    uint8 stActSensDef; 
    bool stDebPreHeal;                                                                             
    bool stDebDef;                                                                                 
    bool stDebPreDef; 
	DELib_Snsr_Info DigSensPlaus_Snsr_Info;
	uint8 stFidSigErr;
  #endif
  uint8 stDSQSnsr;
  

  #if (COL_PLAUS_FEAT ==1)

 stRefTempLimOK  = TRUE;
 stPlausStop	 = FALSE;
    #if(COL_FLOAT_FEAT==1)
	RefTempLo_f = (real32)0;
	RefTempHi_f = (real32)0;
   #endif

 #endif

 #if (COL_DIGSENSPLAUS_FEAT ==1)
  stFidSigErr = TRUE;
 #endif
  
    /* Input value is set */
  DELib_StdSens_TransStageInput.InVal = msg->tSensmsg;
  
  #if(COL_FLOAT_FEAT==1)
  DELib_StdSens_TransStageInput_f.InVal = msg->tSensmsg_f;
  #endif

stSnsrState =  SrvB_GetBitU32_B(swtConf_C, SENS_SWTCONF_ENABLE_BP) &&
					(!(SrvB_GetBit(swtConf_C, SENS_SWTCONF_STDSENSFULLDEACTV_BP)
		|| SrvB_GetBitU32_B(swtConf_C, SENS_SWTCONF_STDSENSPNP_BP)
		) || msg->bCodAvl);

if(stSnsrState)
{
    stDSQSnsr = cal->DSQSnsrPrs_C;
}
else
{
    stDSQSnsr = cal->DSQSnsrAbsnt_C;
}

DSM_RepSignalQuality(msg->dsqsnsr, stDSQSnsr);

    if(stSnsrState)
    {  
	
/**************************************************************************************************/
/*                      START: DIGSENS PLAUSIBILITY CHECK                                         */
/**************************************************************************************************/
 #if (COL_DIGSENSPLAUS_FEAT ==1)   
	 
	 if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_DIGSENSPLAUS_BP))
	 {
		 DELib_Snsr_Read(DigSensPlausCal->DigSensRdnt_C, &DigSensPlaus_Snsr_Info);
		 mp->stActSensRdnt_mp = DigSensPlaus_Snsr_Info.phyval;
		 if (SrvB_GetBit(DigSensPlausCal->swtDigSensPlaus_C, DIGSENSPLAUS_IGNORET15STATUS_BP))
	     {
			 msg->stT15DigPlaus = TRUE;
	     }		
		 
		 #if (COL_CANSENS_FEAT ==1 )
			 if( SrvB_GetBit(swtConf_C, SENS_SWTCONF_CANSENS_BP))
			 {
			     stFidSigErr = DSM_GetDscPermission(msg->FidSigErr);
			 }
		 #endif
		 
		 if (DSM_GetDscPermission(msg->FIdDigSensPlaus) && (DigSensPlaus_Snsr_Info.stvld == 1) && stFidSigErr)
		 {
			 if(!SrvB_GetBit(DigSensPlausCal->swtDigSensPlaus_C, DIGSENSPLAUS_NRMCHECK_BP))
			 {
				 stActSens = DELIB_DIGSENS_OFF;
				 
				 if(msg->stT15DigPlaus == TRUE)                                                                           
				 {                                                                                              
					 /* If Neutral condition */                                                                
					 if( stat->stFreeze != FALSE )                                                             
					 {                                                                                          
						 /* Door "Surely closed" = FALSE and "may have been closed" = FALSE */               
						 stActSens = DELIB_DIGSENS_OFF;                                                                  			
						 /* If one or both the signals are active */                                            
						 if (( msg->tSensmsg || DigSensPlaus_Snsr_Info.phyval ) != FALSE)                                                
						 { 																				   
							 /* Go to normal operating condition i.e., no neutral condition  */                 
							 stat->stFreeze = FALSE ;                                                                 
						 }                                                                                      
					 }                                                                                          
					 else                                                                                       
					 {                                                                                          
						 /* Test if both signals are FALSE && */                                                
						 /* Test if state = provisional defect */                                               
						 stActSensInAct = (bool)(!(msg->tSensmsg || DigSensPlaus_Snsr_Info.phyval)); /*Status when both Signals are inactive*/     
						 stActSensDef = (bool)(stat->stDeb & (uint8) DSM_ST_DEB_PRELIM_DEF_MSK);/*Preliminary defect*/    
						 if((stActSensInAct && stActSensDef) != FALSE)                                                  		
						 {                                                                                      
							 /* Go to neutral condition */                                                      
							 stat->stFreeze = TRUE ;                                                                  
							 /* Brake "Surely pressed" = FALSE and "may have been pressed" = FALSE */           
							 stActSens = DELIB_DIGSENS_OFF;                                                              
						 }                                                                                      
					 }                                                                                          
																													   
					 /***********************************************************************************       
					 *          Reporting Plausibility error to DSM when there is no freeze             *       
					 ***********************************************************************************/       																					   
					 /* If no neutral condition */                                                              
					 if(stat->stFreeze == FALSE)                                                                
					 {                                                                                          
						 /* If both the signals are not similar */                                              
						 if( msg->tSensmsg != DigSensPlaus_Snsr_Info.phyval)                                                             
						 {                                                                                      
							 /* Non plausible condition  */                                                     
							 stat->stNplErr = TRUE ;                                                            
						 }                                                                                      
																											   
						 /* If both signals are TRUE */                                                         
						 if(( msg->tSensmsg && DigSensPlaus_Snsr_Info.phyval )!= FALSE)                                                
						 {                                                                                      
							 /* Plausible condition  */                                                         
							 stat->stNplErr = FALSE ;                                                           
						 }                                                                                      
																											   
						/* Note : if both signals are FALSE and stDeb = DSM_ST_DEB_PRELIM_DEF_MSK, then it's   
							 a neutral condition already taken care above in FREEZE HANDLING */                  
																											   
						 /* If both signals are FALSE */                                                        
						 if((msg->tSensmsg || DigSensPlaus_Snsr_Info.phyval) == FALSE)                                                 
						 {                                                                                      
							/* If the state = final ok */                                                      
							 if(stat->stDeb == (uint8)DSM_ST_DEB_STAGE_OK_VALUE )                               
							 {   /* Report ok */                                                                
								 stat->stNplErr = FALSE ;                                                       
							 }                                                                               																								   
							 /* Test if the state = provisional ok || */                                        
							 /* Test if state = final defect */                                                 
							 stDebPreHeal = (bool)(stat->stDeb & (uint8)DSM_ST_DEB_PRELIM_HEAL_MSK);            
							 stDebDef = (bool)(stat->stDeb & (uint8)DSM_ST_DEB_DEFECT_MSK);                           
							 if(( stDebPreHeal || stDebDef )!=FALSE)                                            
							 {                                                                                  
								 /* Report fault */                                                             
								 stat->stNplErr = TRUE ;                                                              
							 }                                                                                  
																											   
						 }                                                                                      																					   
						 /* Report new status to DSM (if there is NO Freeze Condition) */                     
						 stat->stDeb = (uint8)DSM_DebRepCheck( msg->DFCDigSensPlaus				 
												 , ((stat->stNplErr != FALSE) ?                                       
														DSM_CHECK_RESULT_DEF  :                                
														DSM_CHECK_RESULT_OK )                                  
												 , 0                                                            
												 , (uint32)DT );                                                        
					 } /* end if!(stat->stFreeze) */                                                                  
				 } /* end  if(T15_st == T15_ON) */                                                              
				 else                                                                                           
				 {                                                                                              

					 /* Test if provisional defect || */                                                    
					 /* Test if neutral condition */                                                        
					 stDebPreDef = (bool)(stat->stDeb & (uint8)DSM_ST_DEB_PRELIM_DEF_MSK);                  
					 if(( stDebPreDef || (stat->stFreeze) ) !=FALSE)                                        
					 {                                                                                      
						 /* Plausible condition  */                                                          
						 stat->stNplErr = FALSE ;																			   
						 /* Reset freeze flag i.e., go to no normal condition */                            
						 stat->stFreeze = FALSE ;                                                                 
					 }                                                                                      
					 /* If provisional ok */                                                                
					 if(( stat->stDeb & (uint8)DSM_ST_DEB_PRELIM_HEAL_MSK ) != FALSE)                             
					 {                                                                                      
						 /* Non plausible condition  */                                                     
						 stat->stNplErr = TRUE ;                                                                  
					 }                                                                                      
					 /* Report new status to DSM */                                                         
					 stat->stDeb = (uint8)DSM_DebRepCheck( msg->DFCDigSensPlaus                                           
											 , ((stat->stNplErr != FALSE) ?                                      
													 DSM_CHECK_RESULT_DEF  :                               
													 DSM_CHECK_RESULT_OK )                                 
											 , 0                                                           
											 , (uint32)DT );                                                       
				 }                                                             
				 /* Test if there is no freeze */                                                               
				 if(stat->stFreeze == FALSE) 
				 {                                                                                              
					 if((stat->stDeb & (uint8)(DSM_ST_DEB_DEFECT_MSK))!=FALSE) /* State 3 final defect State */   
					 {                                                                                      
						 /*********************     FINAL DEFECT STATE   **************************/                 
						 stActSens = DELIB_DIGSENS_INTERMEDIATE;                                                             
					 }                                                                                      
																										   
					 else if((stat->stDeb & (uint8)DSM_ST_DEB_PRELIM_DEF_MSK)!=FALSE)/*State2 prov defect State*/ 
					 {                                                                                      
						 /*********************    PROVISIONAL DEFECT STATE  **********************/                  
						 stActSens = DELIB_DIGSENS_INTERMEDIATE;                                                              																			   
					 }                                                                                      
					 else if((stat->stDeb & (uint8)DSM_ST_DEB_PRELIM_HEAL_MSK)!=FALSE)/*State4 prov healed Stat*/ 
					 {                                                                                      
						 /**********************  PROVISIONAL HEALED STATE   ***********************/       																											                   
						 stActSens = DELIB_DIGSENS_ON;                                                              																										   
					 }                                                                                    
					 else                                              
					 {                                                                                     																			   
						 /********************       FINAL HEALED STATE   **************************/                                                    
						 if( msg->tSensmsg != FALSE)                                                          
						 {                                                                                        
							 stActSens = DELIB_DIGSENS_ON;                                                          
						 }                                                                                  
						 else                                                  
						 {                                                                                                     
							stActSens = DELIB_DIGSENS_OFF;                                                          
						 }                                                                                  
					 }
					 SrvB_ClrBit(*(msg->stMon), DELIB_STDSENS_STMON_FREEZEDEBOUNCETIMER_BP);
				 }/* end of if!(stat->stFreeze) */  
				 else
				 {
					SrvB_SetBit(*(msg->stMon), DELIB_STDSENS_STMON_FREEZEDEBOUNCETIMER_BP);
				 }	
			 }
			 /* Basic Plausibility check */
			 else
			 {
				 if (msg->tSensmsg && DigSensPlaus_Snsr_Info.phyval)
				 {
					 stActSens = DELIB_DIGSENS_ON;
				 }
				 else
				 {
					 if ((!msg->tSensmsg) && (!DigSensPlaus_Snsr_Info.phyval))	
					 {
					 	 stActSens = DELIB_DIGSENS_OFF;
					 }
					 else
					 {
						 stActSens = DELIB_DIGSENS_INTERMEDIATE;
					 }                    
				 }                      
				 PARAM_UNUSED(DSM_DebRepCheck( msg->DFCDigSensPlaus                                          
											 ,((msg->tSensmsg != DigSensPlaus_Snsr_Info.phyval)?                                      
												 DSM_CHECK_RESULT_DEF  :                               
												 DSM_CHECK_RESULT_OK )                                 
											 , 0                                                           
											 , (uint32)DT ));
			 }
			 /* Basic Plausibility check ends*/
		 }
		 else
		 {
			 DSM_ResetDebounce(msg->DFCDigSensPlaus);
			 SrvB_ClrBit(*(msg->stMon), DELIB_STDSENS_STMON_FREEZEDEBOUNCETIMER_BP);
			 stActSens = DELIB_DIGSENS_INTERMEDIATE;
		 }		 
		 *msg->stActSensPlaus = stActSens;
	 }	 
/**************************************************************************************************/
/*                      END: DIGSENS PLAUSIBILITY CHECK                                         */
/**************************************************************************************************/
#endif

	
	/**** perform PRC****/
 #if (COL_STDSENSPHYSRNGCHK_FEAT == 1)
    if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_PHYSRNGCHK_BP))
    {
		if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP)==0)
		{
			DELib_Snsr_Read(msg->numtSel_C, &temp_sensor);
			if((msg->CoEng_tiNormal_loc >= msg->tiEngOnMin_C) &&
				SrvB_IntervalClosed_S32_B(msg->tSnsrMin_C, temp_sensor.phyval,msg->tSnsrMax_C))
			{

            #if(DELIB_RQONE00422998_SC == 1)
			DynThresPhysRngPar.Min_C = SrvX_IpoCurveS16(msg->EpmnEng, msg->DynThresPhysRngLo_CUR);
			DynThresPhysRngPar.Max_C = SrvX_IpoCurveS16(msg->EpmnEng, msg->DynThresPhysRngHi_CUR);
			DevLib_PhysRngChk(DELib_StdSens_TransStageInput.InVal
                          ,&DynThresPhysRngPar
                          ,msg->physrnghi
                          ,msg->physrnglo
                          ,msg->FidPhysRng   /* if SRC or sensor supply error then reset debouncing --> With debounce state of 0 there is no substitute reaction via inhibitmatrix anymore*/
                          ,0
                          ,DT);
			#else
            /* Physical Range check for sensed value */
            DevLib_PhysRngChk(DELib_StdSens_TransStageInput.InVal
                          ,PhysRngPar
                          ,msg->physrnghi
                          ,msg->physrnglo
                          ,msg->FidPhysRng   /* if SRC or sensor supply error then reset debouncing --> With debounce state of 0 there is no substitute reaction via inhibitmatrix anymore*/
                          ,0
                          ,DT);
			#endif //DELIB_RQONE00422998_SC
			}
			else
			{   /* Reset the debounce in the DFC for the Physical range check */
				DSM_ResetDebounce(msg->physrnghi);
				DSM_ResetDebounce(msg->physrnglo);
			}
		}		
		#if (COL_FLOAT_FEAT == 1)
		if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
		{
	    
			DELib_Snsr_Read(msg->numtSel_C, &temp_sensor);
			if((msg->CoEng_tiNormal_loc >= msg->tiEngOnMin_C) &&
				(msg->tSnsrMin_f_C < temp_sensor.phyval_f) && (temp_sensor.phyval_f < msg->tSnsrMax_f_C))
			{
				#if(DELIB_RQONE00422998_SC == 1)
				/* Engine speed based thresholds for Physical Range check for sensed value */
				DynThresPhysRngPar_f.Min_C = SrvF_IpoCurve_R32_R32(msg->EpmnEng, msg->PhysRngLo_f_CUR_Nx_u32, msg->PhysRngLo_f_CUR_XDist_r32, msg->PhysRngLo_f_CUR_Values_r32);
				DynThresPhysRngPar_f.Max_C = SrvF_IpoCurve_R32_R32(msg->EpmnEng, msg->PhysRngHi_f_CUR_Nx_u32, msg->PhysRngHi_f_CUR_XDist_r32, msg->PhysRngHi_f_CUR_Values_r32);
				DELib_PhysRngChk(DELib_StdSens_TransStageInput_f.InVal
                      ,&DynThresPhysRngPar_f
                      ,msg->physrnghi
                      ,msg->physrnglo
                      ,msg->FidPhysRng   /* if SRC or sensor supply error then reset debouncing --> With debounce state of 0 there is no substitute reaction via inhibitmatrix anymore*/
                      ,0
                      ,DT);	
				#else
				/* Physical Range check for sensed value */
				DELib_PhysRngChk(DELib_StdSens_TransStageInput_f.InVal
                      ,PhysRngPar_f
                      ,msg->physrnghi
                      ,msg->physrnglo
                      ,msg->FidPhysRng   /* if SRC or sensor supply error then reset debouncing --> With debounce state of 0 there is no substitute reaction via inhibitmatrix anymore*/
                      ,0
                      ,DT);					 
				#endif //DELIB_RQONE00422998_SC	
			}
			else
			{   /* Reset the debounce in the DFC for the Physical range check */
				DSM_ResetDebounce(msg->physrnghi);
				DSM_ResetDebounce(msg->physrnglo);
			}
        }		
		#endif		
    }
  #endif

  #if (COL_PLAUS_FEAT ==1)

/**************************************************************************************************/
/*                      START: ENGOFF PLAUSIBILITY RELEASE CONDITIONS                            */
/**************************************************************************************************/
if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_ENGOFFPLAUSCHK_BP))
{

    /* Clear plausibility check active bit */
    SrvB_ClrBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP);

    /* convert engine off time from s->min */
    msg->EngDatiEngOff = SrvB_Div16(msg->EngDatiEngOff, 60);

    /* Check validity of all sensor in the MAP */
    stOnePlausSnsrInVld = FALSE;
	
	  if((DSM_GetDscPermission(msg->FIdEngOffPlausLdc))) 
	    {
	      RefTempLo = (PlausCal->EngOffPlausCal->tRefThresLo_C);
	      RefTempHi = (PlausCal->EngOffPlausCal->tRefThresHi_C);
		}
	  else
		{
	      RefTempLo = (PlausCal->EngOffPlausCal->tRefErrThresLo_C);
	      RefTempHi = (PlausCal->EngOffPlausCal->tRefErrThresHi_C);
		}
		
		#if (COL_FLOAT_FEAT == 1)
		if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
		{
			if((DSM_GetDscPermission(msg->FIdEngOffPlausLdc))) 
			{
			RefTempLo_f = (PlausCal->EngOffPlausFloatCal->tRefThresLo_f_C);
			RefTempHi_f = (PlausCal->EngOffPlausFloatCal->tRefThresHi_f_C);
			}
			else
			{
			RefTempLo_f = (PlausCal->EngOffPlausFloatCal->tRefErrThresLo_f_C);
			RefTempHi_f = (PlausCal->EngOffPlausFloatCal->tRefErrThresHi_f_C);
			}
		}
		#endif		


    for( numPlausSnsr=0; (numPlausSnsr <PlausCal->EngOffPlaus_MAP[0]); numPlausSnsr++)
    {
        DELib_Snsr_Read((uint16)PlausCal->EngOffPlaus_MAP[2+numPlausSnsr], &Plaus_Snsr_Info);
        stOnePlausSnsrInVld = stOnePlausSnsrInVld || (!Plaus_Snsr_Info.stvld);

			if((RefTempLo < Plaus_Snsr_Info.phyval) && (Plaus_Snsr_Info.phyval < RefTempHi))
		    { 
		     stphyval = TRUE;
			}
			 else 
			{
			 stphyval = FALSE;
			}
			stRefTempLimOK =  stRefTempLimOK && stphyval;
		  
			#if (COL_FLOAT_FEAT == 1)
			if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
			{
				if((RefTempLo_f < Plaus_Snsr_Info.phyval_f) && (Plaus_Snsr_Info.phyval_f < RefTempHi_f))
				{ 
					stphyval = TRUE;
				}
				else 
				{
					stphyval = FALSE;
				}
				stRefTempLimOK =  stRefTempLimOK && stphyval;
			}
			#endif
	
	
    }

    /* Start plausibility duration timer if :
    -> No engine activity AND
    -> Engine off for a long time: temperature and pressure of checking sensors are @ "rest" AND
    -> Plausibility check not completed for this driving cycle
    -> No error in the DELib sensor compared and no error in Engine off timer value
    -> All sensors in MAP are valid */
		stEngOffTi = (bool)(msg->EngDatiEngOff >= (PlausCal->EngOffPlausCal->tiEngOffMin_C));		
		stEngOffPlaus = (DSM_GetDscPermission(msg->FIdEngOffPlaus));
		if(stEngOffTi != FALSE)
		{
			SrvB_SetBitU32(msg->stMon, DELIB_STDSENS_STMON_STENGOFFTIME_BP);
		}
		else
		{
			SrvB_ClrBitU32(msg->stMon, DELIB_STDSENS_STMON_STENGOFFTIME_BP);
		}
		if(stEngOffPlaus != FALSE)
		{
			SrvB_SetBitU32(msg->stMon, DELIB_STDSENS_STMON_ALLPLAUSSENSOK_BP);
		}
		else
		{
			SrvB_ClrBitU32(msg->stMon, DELIB_STDSENS_STMON_ALLPLAUSSENSOK_BP);
		}
        		

        if(stRefTempLimOK != FALSE)
		{
			SrvB_SetBitU32(msg->stMon, DELIB_STDSENS_STMON_STREFTEMPLIMITOK_BP);
		}
		else
		{
			SrvB_ClrBitU32(msg->stMon, DELIB_STDSENS_STMON_STREFTEMPLIMITOK_BP);
		}
	    stEcuOffTi = (bool)((msg->EngDatiEcuOff) >= SrvB_Mul_S32S32_S32((PlausCal->EngOffPlausCal->tiEcuOffMin_C),60));		
		if(stEcuOffTi != FALSE)
		{
			SrvB_SetBitU32(msg->stMon, DELIB_STDSENS_STMON_STECUOFFTIME_BP);
		}
		else
		{
			SrvB_ClrBitU32(msg->stMon, DELIB_STDSENS_STMON_STECUOFFTIME_BP);
		}	
		if((PlausCal->EngOffPlausCal->tiPlausEnble_C != MAXSINT32) && (SrvB_DiffSWTmrS32(&stat->tmrPlausEnble) > SrvB_Div_S32S32_S32((PlausCal->EngOffPlausCal->tiPlausEnble_C),10)))
			{
				SrvB_StopSWTmrS32(&stat->tmrPlausEnble);
				if((!SrvB_GetBitU32_B(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSFIN_BP)) && (!SrvB_GetBitU32_B(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP)))
				{
				    DSM_SetDFCFinal(msg->DFCPlaus);
				}
			}
	
/*******************************************************************************************************/	
/* Checking for Park Heater Active, If active, plausibility shouldn't be initiated */
/*******************************************************************************************************/
	DELib_Snsr_Read(PlausCal->EngOffPlausCal->numSelTPlausRls1_C, &numSel1_Snsr_Info);	
	DELib_Snsr_Read(PlausCal->EngOffPlausCal->numSelTPlausRls2_C, &numSel2_Snsr_Info);	

	stParkHeatrDeactv = numSel1_Snsr_Info.stvld && numSel2_Snsr_Info.stvld;
	if(stParkHeatrDeactv)
	{
		stParkHeatrDeactv = (bool)(SrvB_AbsDiff_S32S32_S16((sint32)numSel1_Snsr_Info.phyval, (sint32)numSel2_Snsr_Info.phyval) <= PlausCal->EngOffPlausCal->tDiffThresMax_C) ;
		#if (COL_FLOAT_FEAT == 1)
		if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
		{
			stParkHeatrDeactv = (bool)(((numSel1_Snsr_Info.phyval_f > numSel2_Snsr_Info.phyval_f) ? (numSel1_Snsr_Info.phyval_f - numSel2_Snsr_Info.phyval_f) :
				(numSel2_Snsr_Info.phyval_f - numSel1_Snsr_Info.phyval_f)) <= PlausCal->EngOffPlausFloatCal->tDiffThresMax_f_C) ;
		}
		#endif
	}
	SrvB_PutBitU32(msg->stMon, DELIB_STDSENS_STMON_PARKHEATRACTV_BP, !stParkHeatrDeactv);

/*******************************************************************************************************/	

	if ((stEngOffTi) && (!SrvB_GetBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSFIN_BP)) &&	(stEngOffPlaus) && !stOnePlausSnsrInVld 
				&& (stRefTempLimOK) && (stEcuOffTi) && stParkHeatrDeactv)
    {
		if ((msg->EpmnEng <= 0) && (SrvB_TestSWTmrS16(&stat->tmrEngOffPlausChk)))
		{
			SrvB_StartSWTmrS16(&stat->tmrEngOffPlausChk);
		}
    }
    else
    {
        SrvB_StopSWTmrS16(&stat->tmrEngOffPlausChk);
    }
    /* If engine starts running, plausibility should be aborted after a delay */
	stTrnOnDly = (bool)SrvX_TrnOnDly((msg->EpmnEng > 0),&stat->tmrEngOffPlausAbrtDly,(PlausCal->EngOffPlausCal->tiEngOffPlausAbrtDly_C*10),(DT/1000));
	if (stTrnOnDly)
    {
        SrvB_StopSWTmrS16(&stat->tmrEngOffPlausChk);

		if((!SrvB_GetBitU32_B(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSFIN_BP)) && (!SrvB_GetBitU32_B(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP)))
				{
				    stPlausStop = TRUE;
					DSM_SetDFCFinal(msg->DFCPlaus);
				}	

    }

    /* Plausibility duration timer is running */
    if (!SrvB_TestSWTmrS16(&stat->tmrEngOffPlausChk))
    {
	
		if(PlausCal->EngOffPlausCal->tiPlausEnble_C == MAXSINT32)
	{
        /* Plausibility check active */
        SrvB_SetBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP);
		}
		else 
		{
			if(!SrvB_TestSWTmrS32(&stat->tmrPlausEnble))
			{
				SrvB_SetBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP);
			}
		}
	    if(SrvB_DiffSWTmrS16(&stat->tmrEngOffPlausChk)>= PlausCal->EngOffPlausCal->tiEngOffPlausDur_C)
        {
            if(SrvB_GetBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP))
			  {
			    SrvB_SetBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSFIN_BP);
				stPlausStop = TRUE;
			  }
			SrvB_ClrBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP);
            SrvB_StopSWTmrS16(&stat->tmrEngOffPlausChk);
        }
    }
/**************************************************************************************************/
/*                      END: ENGOFF PLAUSIBILITY RELEASE CONDITIONS                               */
/**************************************************************************************************/

/**************************************************************************************************/
/*                      START: ENGOFF PLAUSIBILITY CHECK                                          */
/**************************************************************************************************/

    /* Plausibility check active */
    if (SrvB_GetBit(*(msg->stMon), DELIB_STDSENS_STMON_ENGOFFPLAUSACTV_BP))
    {
        /* Initialize Plaus error counter*/
        ctPlausErr = 0;
		
		count	= 0;
		#if(COL_FLOAT_FEAT==1)
		count_f	= 0;
		#endif

        /* Loop through the x-axis of the MAP */
        for( numPlausSnsr=0; (numPlausSnsr <PlausCal->EngOffPlaus_MAP[0]); numPlausSnsr++)
        {
            /* Get external sensor to be compared with delib sensor */
            DELib_Snsr_Read((uint16)PlausCal->EngOffPlaus_MAP[2+numPlausSnsr], &Plaus_Snsr_Info);

            /* Difference between external sensor and delib sensor */
            xPlausDiff = SrvB_Sub16(Plaus_Snsr_Info.phyval, msg->tSensmsg);
			
			if((!DSM_GetDscPermission(msg->FIdEngOffPlausLdc)))
			{			
				if(SrvB_Abs16(xPlausDiff) > SrvB_Sub16((SrvX_IpoMapS16S16(PlausCal->EngOffPlaus_MAP[2+numPlausSnsr], msg->EngDatiEngOff, PlausCal->EngOffPlaus_MAP)),(PlausCal->EngOffPlausCal->tFacHeal_C)))
				{
					count++;
				}
			}			
			else
			{
            /* Plausibity error should be reported if difference is greater than the calibrated threshold */
            if(SrvB_Abs16(xPlausDiff) > SrvX_IpoMapS16S16(PlausCal->EngOffPlaus_MAP[2+numPlausSnsr], msg->EngDatiEngOff, PlausCal->EngOffPlaus_MAP))
            {
                count++;
            }
			}
			
			ctPlausErr = count;

			#if(COL_FLOAT_FEAT==1)
			if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_FLOAT_BP))
			{
			xPlausDiff_f = Plaus_Snsr_Info.phyval_f - msg->tSensmsg_f;
			
			if((!DSM_GetDscPermission(msg->FIdEngOffPlausLdc)))
			{			
				if(SrvF_Abs_R32(xPlausDiff_f) > (real32)((real32)SrvX_IpoMapS16S16(PlausCal->EngOffPlaus_f_MAP[2+numPlausSnsr], msg->EngDatiEngOff, PlausCal->EngOffPlaus_f_MAP) - PlausCal->EngOffPlausFloatCal->tFacHeal_f_C))
				{
					count_f++;
				}
			}
			else
			{			
				/* Plausibity error should be reported if difference is greater than the calibrated threshold */
				if(SrvF_Abs_R32(xPlausDiff_f) > (real32)SrvX_IpoMapS16S16(PlausCal->EngOffPlaus_f_MAP[2+numPlausSnsr], msg->EngDatiEngOff, PlausCal->EngOffPlaus_f_MAP))
				{
				count_f++;
				}
			}			
				ctPlausErr = count_f;			
			}
			#endif			
		
        }

        if(ctPlausErr == PlausCal->EngOffPlaus_MAP[0])
        {
            PARAM_UNUSED(DSM_DebRepCheck(msg->DFCPlaus, DSM_CHECK_RESULT_DEF, DSM_ATTR_NON_REPORT,(uint32)DT));
        }
        /* If plaus check is done and not failed with all sensor then delib sensor is ok */
        else if(ctPlausErr == 0)
        {
            PARAM_UNUSED(DSM_DebRepCheck(msg->DFCPlaus, DSM_CHECK_RESULT_OK, DSM_ATTR_NON_REPORT,(uint32)DT));
        }
        /* anything in b/w cannot be decided */
		else
		{
			/* Do Nothing */
		}


    }
    else
    {
		if(stPlausStop == TRUE)
		{
			if((DSM_GetDebStatus(msg->DFCPlaus) & (DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK)) != 0)
			{
				DSM_RepCheck(msg->DFCPlaus, DSM_CHECK_RESULT_DEF, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
			}
			else if((DSM_GetDebStatus(msg->DFCPlaus) & (DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_TST_MSK)) != 0)
			{
				DSM_RepCheck(msg->DFCPlaus, DSM_CHECK_RESULT_OK, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
			}
			else
			{
				/*To avoid Misra warning*/
			}
		}
		DSM_ResetDebounce(msg->DFCPlaus);
    }

}
/**************************************************************************************************/
/*                      END: ENGOFF PLAUSIBILITY CHECK                                            */
/**************************************************************************************************/

  #endif


  }   /** end of PRC**/
  else
  {
	if (SrvB_GetBit(swtConf_C, SENS_SWTCONF_STDSENSFULLDEACTV_BP) || SrvB_GetBit(swtConf_C, SENS_SWTCONF_STDSENSPNP_BP))
	{
	#if (COL_STDSENSPHYSRNGCHK_FEAT == 1)
		if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_PHYSRNGCHK_BP))
		{
					DSM_RepCheck (msg->physrnghi
                        ,DSM_FAULT_PERCENT_00
                        ,DSM_TST_READY
                        ,DSM_DEBOUNCE_PERCENT_00
                        ,0
                        );
						
					DSM_RepCheck (msg->physrnglo
                        ,DSM_FAULT_PERCENT_00
                        ,DSM_TST_READY
                        ,DSM_DEBOUNCE_PERCENT_00
                        ,0
                        );
		}	
	#endif	
	#if (COL_PLAUS_FEAT ==1)	
		if(SrvB_GetBit(swtConf_C, SENS_SWTCONF_ENGOFFPLAUSCHK_BP))
		{		
					DSM_RepCheck (msg->DFCPlaus
                        ,DSM_FAULT_PERCENT_00
                        ,DSM_TST_READY
                        ,DSM_DEBOUNCE_PERCENT_00
                        ,0
                        );
		}
	#endif	
	}
  }

	#if(DELIB_RQONE00422998_SC == 1)
	DELib_TmpErrDetn(msg->tmpErrstat
									,msg->tmpErrmsg
									,msg->tmpErrcal
					,&stat->stTmpErrOld);
									
	SrvB_PutBitU32(msg->stMon, DELIB_STDSENS_STMON_TMPERR_BP, stat->stTmpErrOld);
	#endif//DELIB_RQONE00422998_SC

  PARAM_UNUSED(swtConf_C);
  PARAM_UNUSED(Dt);
  PARAM_UNUSED(mp->stActSensRdnt_mp);
}

#endif

#endif

