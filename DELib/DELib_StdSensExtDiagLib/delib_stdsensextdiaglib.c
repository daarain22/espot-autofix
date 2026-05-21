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

#ifndef _DELIB_STDSENSEXTDIAGLIB_C
#define _DELIB_STDSENSEXTDIAGLIB_C  /* Used by own header to determine that it is included by its owner.    */

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
#include "delib_stdsensextdiaglib_inf.h"
#include "delib_stdsens_auto.h"
#include "delib_glbdef.h"
#include "syc.h"
#if (COL_STDSENS_FEAT== 1)
#include "delib_stdsensextdiaglib.h"
#include "StdSens.h"

/**************************************************************************************************/
/*                                                                                                */
/* INTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/

 /****************************************************************************************************************/
 /* Function Name        : DELib_StdSens_ExtDiag()                                                               */
 /* Function description : This function is performing the following functionalities:                            */
 /*                        - Static and Dynamic plausibility check                                               */
 /*                        - Hose line monitoring                                                                */
 /*                                                                                                              */
 /* Input parameters     : DELib_StdSens_ExtDiag_msg       Structure to pass messages, DFCs, Systemconts, Fids...*/
 /*                        DELib_StdSens_ExtPlausCal_t     Structure to pass application-constants               */
 /*                        DELib_StdSens_ExtDiag_stat  	   Structure to pass statics for function                */
 /*                        Dt                   		   Scheduling time of the Calling process                */
 /*                                                                                                              */
 /* Return value         : None                            Parameters passed by reference                        */
 /*                                                                                                              */
 /****************************************************************************************************************/

#if(COL_EXTDIAG_FEAT == 1)


real32 DELib_AverageSliding_r32(DELib_Avrgsldngr32_t *const Struct_cpst, real32 Inp_r32)
{

     /* calculate the new sum */
     Struct_cpst->sum_r32      = (Struct_cpst->sum_r32 -  ((*Struct_cpst->act_pr32) + Inp_r32));

     /* swap the actual value (act) against the new one (Inp) */
     *Struct_cpst->act_pr32    = Inp_r32;

     /* compare references */
     if( Struct_cpst->act_pr32 == Struct_cpst->end_pr32 )
     {
         /* close the  memory loop */
         Struct_cpst->act_pr32 = Struct_cpst->beg_pr32;
     }
     else
     {
         /* actualize actual reference */
         (Struct_cpst->act_pr32)++;
     }

     return ((Struct_cpst->sum_r32)/(real32)Struct_cpst->N_u8);

}




void DELib_StdSens_ExtDiag(	DELib_StdSens_ExtDiag_msg                   *msg,
								DELib_StdSens_ExtPlausCal_t    const	*cal,
								uint32                         			 swtConf_C,
                                DELib_StdSens_ExtDiag_mp                *mp,
								DELib_StdSens_ExtDiag_stat     			*stat,
								sint32                         			 Dt
							)
{
/*  Static Plausibility*/
    /*  Dynamic Plausibility*/
        real32 fact;		
		bool            stTrnOnDlyFinish;
		bool            stEdgeRisingOfsLrnFin;
		uint8           stCfgOld;
		
		fact = 0.00023283064365387f;
		stCfgOld = *msg->stCfg;
		
if(SrvB_GetBit(swtConf_C,SENS_SWTCONF_PLAUSSTRTUP_BP))	
{	

		if((msg->CoEng_st_loc == COENG_READY) ||
		   (msg->CoEng_st_loc == COENG_CRANKING) ||
		   (msg->CoEng_st_loc == COENG_RUNNING))
		{   
		    if(DSM_GetDscPermission(msg->FIdPlaus) &&
		       (msg->stSensIniEnd != FALSE) &&
		       (*msg->stPlausChkDne == FALSE))
		    {
		    
		        DSM_RepCheck( msg->DFCPlaus,
                             (SrvB_IntervalClosed_S32_B(msg->xPlausChkNeg_C, msg->xSensIni, msg->xPlausChkPos_C)? DSM_CHECK_RESULT_OK : DSM_CHECK_RESULT_DEF),
                              DSM_TST_READY,
                             (SrvB_IntervalClosed_S32_B(msg->xPlausChkNeg_C, msg->xSensIni, msg->xPlausChkPos_C) ? DSM_DEBOUNCE_PERCENT_00 : DSM_DEBOUNCE_PERCENT_100),
                              0
                            );
                *msg->stPlausChkDne = TRUE;
            }
        }
		else
		{
		    *msg->stPlausChkDne = FALSE;
		}
		
		stTrnOnDlyFinish      = SrvX_TrnOnDlyBoolean_B_inline((bool)(msg->CoEng_st_loc == COENG_FINISH),&stat->tmrFinish, SrvB_Mul_S32S32_S32((sint32)cal->tiPBalPrs_C, TIME_DEB_10MS), Dt);
		if(msg->CoEng_st_loc == COENG_FINISH)
		{
		    if(stTrnOnDlyFinish == TRUE)
			{
			    SrvB_SetBitU8(msg->stCfg, DELIB_STCFG_PBAL_BP);
			}
			else
			{
			    SrvB_ClrBitU8(msg->stCfg, DELIB_STCFG_PBAL_BP);
				msg->stPostDriveWait = TRUE; 
			}
		}		
}		
		
		
if(SrvB_GetBitU32_B(swtConf_C,SENS_SWTCONF_DYNPLAUS_BP))	
{	
      /*  PT1 filtering of dVol*/		
#ifndef __ASW_NAMES__
       /** define structure type according to CORE naming convention for internal use */
		msg->dVolPT1Struct.T1 = (real32)(1.0f/(fact*(real32)cal->tiDynPlaus_C));
#else
/** define structure type according to ASW naming convention */
        msg->dVolPT1Struct.T1_C = (real32)(1.0f/(fact*(real32)cal->tiDynPlaus_C));
#endif /*__ASW_NAMES__*/		

        msg->dVol    =    SrvF_PT1( msg->dVolmsg,                      /* input to PT1 */
                                   &msg->dVolPT1Struct,             /* param struct */
                                   &stat->dVolSetPT1State,          /* state for PT1 */
                            ((real32)Dt * (real32)TIME_RES_FL)      /* sampling time */
                                   );

       /*  PT1 filtering of pSensOffsCorrd */	
	    msg->xSensOffsCorrdPT1Out = SrvX_PT1S16(msg->xSensOffsCorrd,&stat->xSensOffsCorrdPT1State, cal->tiDynPlaus_C, Dt);

	    /* To detect positive or negative flow */
        PARAM_UNUSED(SrvF_SwitchHystLR_R32_B((msg->dVol), msg->dVolMinHysDwn_C, msg->dVolMinHysUp_C, (&stat->stHystMdl)))

		/* Gradient calculation for PT1 filtered dVol and pOffsCorrd */
        msg->ddVol    = ((msg->dVol - stat->dVolOld)*(real32)TIME_DT_1S)/(real32)Dt;
		stat->dVolOld = msg->dVol;
        msg->dxSensOffsCorrd = ActrLib_Gradient(msg->xSensOffsCorrdPT1Out,
                                                      stat->xSensOffsCorrdPT1OutOld,
                                                      Dt
													 );	

        if(stat->AvrgsldnStructr32.N_u8 > 0)
        {

                msg->ddVol = DELib_AverageSliding_r32(&stat->AvrgsldnStructr32, msg->ddVol);
			
		}
		if(stat->AvrgsldnStructs32.N_u8 > 0)
        {		
                msg->dxSensOffsCorrd = (sint16)SrvB_AverageSliding_S32(&stat->AvrgsldnStructs32, msg->dxSensOffsCorrd);
            
        }
        mp->ddVolFlt_mp = msg->ddVol;						
        if((stat->stHystMdl != FALSE) &&
		   (DSM_GetDscPermission(msg->DynChk)) &&
		  ((msg->ddVol < msg->ddVolHsLnNeg_C) || (msg->ddVol > msg->ddVolHsLnPos_C)))
		{
		    
		    if(((msg->dxSensOffsCorrd < SrvF_RealToInteger_R32_S16(SrvF_IpoCurve(msg->ddVol, msg->dxMinPosDiff_CUR))) && (msg->ddVol > msg->ddVolHsLnPos_C))  || 
			   ((msg->dxSensOffsCorrd > SrvF_RealToInteger_R32_S16(SrvF_IpoCurve(msg->ddVol, msg->dxMinNegDiff_CUR))) && (msg->ddVol < msg->ddVolHsLnNeg_C)))
            {
                PARAM_UNUSED(DSM_DebRepCheck( msg->DynPlausErr,
                                              DSM_CHECK_RESULT_DEF,
                                              0,
                                      (uint32)Dt))			
            }
			else
			{
                PARAM_UNUSED(DSM_DebRepCheck( msg->DynPlausErr,
                                              DSM_CHECK_RESULT_OK,
                                              0,
                                      (uint32)Dt))			

            }
        }
		else
	    {
	        DSM_ResetDebounce(msg->DynPlausErr);
        }		

	
	stat->xSensOffsCorrdPT1OutOld = msg->xSensOffsCorrdPT1Out;	
}

if(SrvB_GetBitU32_B(swtConf_C,SENS_SWTCONF_HSLNMON_BP))	
{


    if( DSM_GetDscPermission(msg->FIdDiffHsLn) &&
	   (msg->ddVol > msg->ddVolHsLnSot_C) &&
	   (msg->dVolmsg > msg->dVolHsLnSot_C)
	  )
	{

        PARAM_UNUSED(DSM_DebRepCheck( msg->DFCHsLnSot,
                                      (msg->xmsg < msg->xHsLnNeg_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK,
                                      0,
                                     (uint32)Dt))
	}
    else
  	{
  	    DSM_ResetDebounce(msg->DFCHsLnSot);
    }							 
	
    if(DSM_GetDscPermission(msg->FIdHsLnChk))
	{

        PARAM_UNUSED(DSM_DebRepCheck( msg->DFCNplHsLn,
                                      (msg->xmsg < msg->xHsLnNeg_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK,
                                      0,
                                     (uint32)Dt))
	}
    else
  	{
  	    DSM_ResetDebounce(msg->DFCNplHsLn);
    }	

    if(SrvB_Abs_S32_S16(SrvB_Sub_S32S32_S16(msg->xSensmsg, stat->xDiffTemp)) > msg->xDiffMaxVar_C)
	{
        SrvB_StartSWTmrS16(&stat->tmrDiffTmp);
		stat->xDiffTemp = msg->xSensmsg;
	}
	else if((!SrvB_TestSWTmrS16(&stat->tmrDiffTmp)) && (SrvB_DiffSWTmrS16(&stat->tmrDiffTmp) >= cal->tiDiffStyChk_C))
	{
	    SrvB_StopSWTmrS16(&stat->tmrDiffTmp);
		*msg->xMinSty   = SrvB_Min_S16(*msg->xMinSty, msg->xSensmsg);
	}  
	else
	{
	}  

    stEdgeRisingOfsLrnFin    = SrvB_EdgeRising_B((SrvB_GetBitU32_B(*msg->stMonExtDiag, DELIB_STMON_EXTDIAG_OFSLRNFIN_BP)), &stat->stOfsLrnFinOld);	
    if( DSM_GetDscPermission(msg->FIdHsLnChng) &&
	    stEdgeRisingOfsLrnFin
	   )
	{
        DSM_RepCheck(  msg->DFCNplHsChng,
                                   ((SrvB_Sub_S32S32_S16(*msg->xMinSty, *msg->xOfsLrn) < msg->xHsChng_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK),
                                    DSM_TST_READY,
                                   ((SrvB_Sub_S32S32_S16(*msg->xMinSty, *msg->xOfsLrn) < msg->xHsChng_C) ? DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00),
                                    0
                                  );
	}
    	
}
if(stCfgOld != *msg->stCfg)
{
	stat->stEepWr = TRUE;
}
}
#endif
 /****************************************************************************************************************/
 /* Function Name        : DELib_StdSens_OfsLrn()                                                                */
 /* Function description : This function is performing the following functionalities:                            */
 /*                        - Offset Learning                                                                     */
 /*                                                                                                              */
 /* Input parameters     : DELib_StdSens_ExtDiag_msg       Structure to pass messages, DFCs, Systemconts, Fids...*/
 /*                        DELib_StdSens_OfsLrnCal_t       Structure to pass application-constants               */
 /*                        DELib_StdSens_ExtDiag_stat  	   Structure to pass statics for function                */
 /*                        Dt                   		   Scheduling time of the Calling process                */
 /*                                                                                                              */
 /* Return value         : None                            Parameters passed by reference                        */
 /*                                                                                                              */
 /****************************************************************************************************************/

#if(COL_OFFSLRN_FEAT == 1)
void DELib_StdSens_OfsLrn(  DELib_StdSens_ExtDiag_msg    			*msg,
                            DELib_StdSens_OfsLrnCal_t     const   	*cal,
                            uint32                          		 swtConf_C,
                            DELib_StdSens_ExtDiag_stat      		*stat,
                            sint32                          		 Dt
                         )
{

    DELib_Snsr_Info temp_sensor;
    DELib_Snsr_Info temp_env;
    sint16          xAvrg;
    bool            stOfsLrnRls;
    bool            stTrnOnDlyPostDrv;
    bool            stTrnOnDlyFinish;
    bool            stEdgeFallingOfsLrnRls;
	bool            stEdgeRisingPostDrv;
	sint16          xOfsLrnOld;
	
	xOfsLrnOld = *msg->xOfsLrn;
	
	if(SrvB_GetBitU32_B(swtConf_C,SENS_SWTCONF_OFSLRN_BP))    
    {
	    DELib_Snsr_Read(cal->numTSensOfsLrn_C, &temp_sensor);	
        DELib_Snsr_Read(cal->numTEnvOfsLrn_C, &temp_env);
        xAvrg            = *msg->xOfsLrn;	
        stTrnOnDlyFinish = SrvX_TrnOnDlyBoolean_B_inline((bool)(msg->CoEng_st_loc == COENG_FINISH),&stat->tmrOfsLrnRls, SrvB_Mul_S32S32_S32((sint32)cal->tiOfsLrnRlsMinDly_C, TIME_DEB_10MS), Dt); 
        
        if(DSM_GetDscPermission(msg->OfsLrnNoTstInhib) &&
           DSM_GetDscPermission(msg->OfsLrnDefInhib) &&
          (stTrnOnDlyFinish && msg->bOfsLrnExt) &&
           SrvB_IntervalClosed_S32_B(cal->tSensOfsLrnMin_C, temp_sensor.phyval,cal->tSensOfsLrnMax_C) &&
           SrvB_IntervalClosed_S32_B(cal->tEnvOfsLrnMin_C, temp_env.phyval,cal->tEnvOfsLrnMax_C) &&
          (msg->CoEng_tiNormal_loc > cal->tiEngRunMin_C) &&
          !SrvB_GetBitU32_B(*msg->stMonExtDiag, DELIB_STMON_EXTDIAG_OFSLRNFIN_BP))
        {
            stOfsLrnRls = 1;
        }
        else
        {
            stOfsLrnRls = 0;
        }		
        
        if(stOfsLrnRls)
        {
            stat->xsum = SrvB_Add_S32S32_S32(stat->xsum, msg->xSensmsg);
            stat->xmax = SrvB_Max_S16(stat->xmax, msg->xSensmsg);
            stat->xmin = SrvB_Min_S16(stat->xmin, msg->xSensmsg);
            stat->cnt  = SrvB_Add_U32U32_U8(stat->cnt, 1); 
        
            if(stat->cnt >= 6)
            {
                xAvrg = SrvB_Div_S32U32_S16(SrvB_Sub_S32S32_S32(stat->xsum, SrvB_Add_S32S32_S32(stat->xmax, stat->xmin)), SrvB_Sub_U32U32_U8(stat->cnt, 2));

			    DSM_RepCheck( msg->DfcDrft,
                     (SrvB_IntervalClosed_S32_B(msg->xTolcMin_C, xAvrg, msg->xTolcMax_C)? DSM_CHECK_RESULT_OK : DSM_CHECK_RESULT_DEF),
                      DSM_TST_READY,
                     (SrvB_IntervalClosed_S32_B(msg->xTolcMin_C, xAvrg, msg->xTolcMax_C) ? DSM_DEBOUNCE_PERCENT_00 : DSM_DEBOUNCE_PERCENT_100),
                      0 
	    			);
			}
            else
            {
                ;
            }
        }
        else
        {
            stat->cnt  = 0;      
            stat->xmin = MAXSINT16;
            stat->xmax = MINSINT16;
            stat->xsum = 0; 
        }
        
        stEdgeFallingOfsLrnRls = SrvB_EdgeFalling_B(stOfsLrnRls,&stat->stOfsLrnRlsOld);	
        stTrnOnDlyPostDrv      = SrvX_TrnOnDlyBoolean_B_inline((msg->SyC_stSub_loc == SYC_POSTDRIVE),&stat->tmrOfsLrn, SrvB_Mul_S32S32_S32((sint32)cal->tiOfsLrnDlyMax_C, TIME_DEB_10MS), Dt);
        stEdgeRisingPostDrv    = SrvB_EdgeRising_B((msg->SyC_stSub_loc == SYC_POSTDRIVE), &stat->stPostDrv);
        PARAM_UNUSED(SrvB_RSFF_B(stEdgeRisingPostDrv,
                      stTrnOnDlyPostDrv ||
                     (stat->cnt >= 6)   ||
                      stEdgeFallingOfsLrnRls,
        		     &stat->stOfsLrnFin));
        			 
        if(stat->stOfsLrnFin == 1)
        {
            SrvB_SetBitU8(msg->stMonExtDiag, DELIB_STMON_EXTDIAG_OFSLRNFIN_BP);
        }  
        else
        {
            SrvB_ClrBitU8(msg->stMonExtDiag, DELIB_STMON_EXTDIAG_OFSLRNFIN_BP);
			msg->stPostDriveWait = TRUE;
        }
	 
        *msg->xOfsLrn = SrvB_RangeLimiter_S16(xAvrg, msg->xTolcMin_C, msg->xTolcMax_C);

    }
	else
	{
	    ;
    }
	if(xOfsLrnOld != *(msg->xOfsLrn))
	{
		stat->stEepWr = TRUE;
	}
 	
}
#endif


#endif

#endif
