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
#ifndef _APP_PLAUSBRK_INL_H
#define _APP_PLAUSBRK_INL_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
*/
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* define bitmask for external demands */
#define APP_EXTDEM_MSK  ( GLBDA_STTRQDEM_DCS_MSK \
                        | GLBDA_STTRQDEM_TCS_MSK \
                        | GLBDA_STTRQDEM_TRAINC_MSK \
                        | GLBDA_STTRQDEM_TRADEC_MSK )
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__vehdev__10ms__RAM__s32__START   /* Start Macro for resource optimisation           */
/* debouncestate appgradient above threshold */
static SrvX_DebounceState_t stAPPGradDeb;
__PRAGMA_USE__vehdev__10ms__RAM__s32__END     /* End Macro for resource optimisation             */


__PRAGMA_USE__vehdev__10ms__RAM__x32__START    /* Start Macro for resource optimisation          */
static sint32 tmrPlaBrkDetDeb;                 /* timer for delay app/brk plausibility detected  */
static sint32 tmrPlaBrkRstDeb;                 /* timer for app/brk plausibility reset           */
static sint32 tmrtiStartUp;
#if(APP_ACTVBRKSYSAVL_SC != FALSE)
static sint32 tmrActvBrkSys;
#endif				   	
__PRAGMA_USE__vehdev__10ms__RAM__x32__END      /* End  Macro for resource optimisation           */


__PRAGMA_USE__vehdev__10ms__RAM__x8__START     /* Start Macro for resource optimisation          */
/* local state for Brk active, reset condition not fulfilled */
static bool stBrkActv;
/* local state for Brk Main Switch old */
static bool stBrkMnOld;
/* local state for Brk Redundant Switch old */
static bool stBrkRedOld;
/* local state for plauserror */
static bool stPlaAPPBrk;
/* local state for plauserror detected */
static bool stPlaAPPBrkDet;
 /* local state for EPB active */
static bool stEPBActv;
/* local state for EPB Signal old */
static bool stEPBOld;
/*local state for detecting a transition */
static bool stBrkFF;
/* local state for output of FlipFlop to detect plauserror */
static bool stPlaAPPBrkFF;
/* static variable for EdgeRaising */
#if(APP_ACTVBRKSYSAVL_SC != FALSE)
static bool stOldT15Val;
#endif


__PRAGMA_USE__vehdev__10ms__RAM__x8__END       /* End  Macro for resource optimisation           */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE bool APP_PlausAPPBrk( sint16 rAPP, sint16 drAPP )
{
    /* local state for plauscheck during external demand */
    bool stExtDem;
    /* local state for plauserror reset */
    bool stPlaAPPBrkRst;
    /* local state for plauserror detected debounced value */
    bool stPlaAPPBrkDetDeb;
    /* local state for plauserror reset debounced value */
    bool stPlaAPPBrkRstDeb;
    /* local state for APP idle */
    bool stAPPIdl;
    /* local state for APP gradient */
    bool stAPPGrad;
    /* local state for APP reset condition fulfilled */
    bool stAPPRst;
    /* local state for Brk active, reset condition not fulfilled last cycle */
    bool stBrkActvOld;
    /* local state to inhibit APP/Brk plaus by order of activation (APP before Brk) */
    bool stBrkInh;
    /* local state for release APP/Brk plaus by engine speed */
    bool stNRls;
    /* local state for release APP/Brk plaus by vehicle speed */
    bool stVRls;
    /* local state for EPB Signal */
    bool stEPB;
    /* local state for release APP/Brk plaus by brake cylinder pressure */
    bool stBrkMnCylPres;
	/*local state for reset condition of FF*/
	bool _bStartUp;
	/*local state for set condition of FF with respect to past value of ff*/
	bool tmp1;
	/*local state for set condition of FF*/
	bool tmp2;
	/*local state for plauserror with reference to monitoring information*/
	bool tmp3;
	/*local state for debouncing of APP_bStartUp_mp*/
	bool stInitDebStrtUpCmpl;
	/*Local state for Brk_stRed taking into consideration if active brake system is present*/
    uint8 stBrkRed;
	/*Local state for Brk_stMn taking into consideration if active brake system is present*/
    uint8 stBrkMn;
	/* local state for active system braking after delay */
	#if(APP_ACTVBRKSYSAVL_SC != FALSE)
    bool stActvBrkSys;
    #endif
    sint16 nSpd;
	
	#if(APP_ACTVBRKSYSAVL_SC != FALSE)
	if(SrvB_EdgeRising(T15_st, &stOldT15Val))
	{	
		/* Initialization required for the turn off delay timer */
		tmrActvBrkSys = MAXSINT32;
	}
	#endif
	
    /* ---------- Calculation of detection and reset conditions ---------- */
    /* MISRA RULE 43 VIOLATION : The Message GlbDa_stTrqDem is checked for bit number 2,4,16,32 */ 
    if (APP_swtVehDynReqd_C != FALSE)
    {   /* plauscheck inactiv during external demand */
        stExtDem = (bool)((GlbDa_stTrqDem & APP_EXTDEM_MSK) == 0); /* =!ExtDem activ */
    }
    else
    {   /* plauscheck activ independent of external demand */
        stExtDem = TRUE;
    }
    
    /* State APP idle*/
    if(rAPP == 0)
    {
        stAPPIdl = TRUE;
    }
    else
    {
        stAPPIdl = FALSE;
    }


    /* State APP gradient above threshold*/
    stAPPGrad = SrvX_Debounce( (bool) ((drAPP > APP_drUnFltLim_C) && (APP_swtAppGradEna_C != FALSE)),
                                &stAPPGradDeb,
                                &APP_GradCondDeb,
                                DT);

    APP_stGradRst = stAPPGrad;
	/* State APP reset conditions fulfilled */
    if((stAPPIdl || stAPPGrad) != FALSE)
    {
        stAPPRst = TRUE;
    }
    else
    {
        stAPPRst = FALSE;
    }
    
    if((APP_swtEPBEna_C == 1) && (DSM_GetDscPermission(FId_APPEPBMsgErr) != FALSE))
    {
        stEPB = Brk_bEmgcyDeclDem; /* status EPB received over CAN */
    }
    else
    {
        stEPB = FALSE;
    }

    /* keep actual state of BrkActv combined with stEPBActv to check order of activation Brk/APP */
    stBrkActvOld = stBrkActv || stEPBActv; /* no stEBPActvOld variable is needed */
	
	/*Delay when system braking  is not active*/
	
	#if(APP_ACTVBRKSYSAVL_SC != FALSE)
	stActvBrkSys = (bool)SrvX_TrnOffDly(Brk_stActvBrkSys,&tmrActvBrkSys,App_tiBrkSysTurnOff_C,DT);
    #endif
	
	#if(APP_ACTVBRKSYSAVL_SC != FALSE)
	if(((SrvB_GetBitU8_B(APP_swtActvBrkOn_C,(uint32)0)) != 0) && (stActvBrkSys != 0))
	{
		stBrkMn = 0;
	}
	else
	{
		stBrkMn = Brk_stMn;
	}
	#else
	stBrkMn = Brk_stMn;
	#endif
	
	#if(APP_ACTVBRKSYSAVL_SC != FALSE)
	if(((SrvB_GetBitU8_B(APP_swtActvBrkOn_C,(uint32)1)) != 0) && (stActvBrkSys != 0))
	{
		stBrkRed = 0;
	}
	else
	{
		stBrkRed = Brk_stRed;
	}
	#else
	stBrkRed = Brk_stRed;
	#endif
	
    if (APP_swtBrkDet_C == 1) /* Detecting Brk via edge of signal */
    {
        /* detect rising edge main switch or redundant switch*/
        if (((stBrkMn != FALSE) && (stBrkMnOld == FALSE)) ||
             ((stBrkRed != FALSE) && (stBrkRedOld == FALSE)))
        {
            stBrkFF = TRUE; /* set of flip-flop */
        }
        /* detect falling edge main switch or redundant switch */
        /* or APP release condition fulfilled*/
        if ( ((stBrkMn == FALSE) && (stBrkMnOld != FALSE)) ||
              ((stBrkRed == FALSE) && (stBrkRedOld != FALSE)))
        {
             stBrkFF = FALSE; /* reset of flip-flop */
        }
        if(APP_swtBrkInvld_C == FALSE)
        {
            stBrkActv = stBrkFF;
        }
        else
        {
             stBrkActv =  (stBrkFF || (DSM_GetDscPermission(FId_APPBrkInvld) == FALSE));
        }
    }
    else /* Detecting Brk via state of signal */
    {
        stBrkActv = ((DSM_GetDscPermission(FId_APPBrkDef) != FALSE) &&
                      (Brk_st == BRK_ST_3) );
    }
    /* keep state of Brk switches for detection of edges */
    stBrkMnOld  = stBrkMn;
    stBrkRedOld = stBrkRed;

    if((stEPB != FALSE) && (stEPBOld == FALSE))
    {
        stEPBActv = TRUE; /* set of flip-flop */
    }
    if((stEPB == FALSE) && (stEPBOld != FALSE))
    {
        stEPBActv = FALSE; /* reset of flip-flop */
    }
    /* else keep state */
    /* keep state of EBP switches for detection of edges */
    stEPBOld = stEPB;

    APP_stEPB_mp = stEPBActv;

    /* Inhibit Plaus detection, APP must be pressed before Brk */
    /* !! Caution: stPlaAPPBrkDet is the value from last cycle (static) */
    /* The new value stPlaAPPBrkDet for will be calculated afterwards !!*/
    if((stBrkActvOld == FALSE) || (stPlaAPPBrkDet != FALSE))
    {
         stBrkInh = TRUE;
    }
     else
    {
        stBrkInh = FALSE;
    }
    /* Calculate state Plausibility-error detected */
    if ((stExtDem != FALSE)  &&
         (stAPPRst == FALSE)  &&
         (stBrkActv != FALSE) &&
         (stBrkInh != FALSE))
    {
        stPlaAPPBrkDet = TRUE;
    }
    else
    {
        stPlaAPPBrkDet = FALSE;
    }
    /* Calculate state Plausibility-error reset */
    /* Reset conditions from APP and Brk */
    stPlaAPPBrkRst = (stAPPRst || (stBrkActv == FALSE));
    
    APP_stPlaBrkDet_mp = stPlaAPPBrkDet;
    APP_stPlaBrkRst_mp = stPlaAPPBrkRst;


    /* ---------- Calculation release conditions of plauscheck  ---------- */

    #if((HEVTYP_SY > 0)||(EVTYP_SY > 0))
	/* For Hybrid or Electric vehicles */
	nSpd = SrvB_Max_S16(Epm_nEng, SrvB_Abs16(PT_nClth));
    #else
	/* For conventional vehicles */
	nSpd = Epm_nEng; 
    #endif	

    /* Plaus check released by engine speed condition */
    if (nSpd >= APP_nLim_C)

    {
        stNRls = TRUE;
    }
    else
    {
        stNRls = FALSE;
    }
    
    /* Plaus check released by vehicle speed condition */
    if ((DSM_GetDscPermission(FId_APPVel) == FALSE) ||
         (VehV_v >= APP_vLim_C))
    {
        stVRls = TRUE;
    }
    else
    {
        stVRls = FALSE;
    }
    
    /* Plaus check released by brake cylinder pressure condition */
	if(APP_swtBrkPres_C == 0)
	{
		stBrkMnCylPres = TRUE;
	}	
	else
	{
		#if(BRK_BRKR_SY >= BRKR_PWM_ON)
		
			if(APP_flgSwtBrkSig_C && (DSM_GetDscPermission(FId_APPBrkRatMsgErr) != FALSE))
			{
				if(Brk_r > APP_ratBrkThres_C)
				{
					stBrkMnCylPres = TRUE;
				}
				else
				{
					stBrkMnCylPres = FALSE;
				}	
			}
			else
			{
				if (DSM_GetDscPermission(FId_APPBrkPresMsgErr) != FALSE)
				{
	   
				/* check if driver is pressed the brake by comparing the 
					cylinder pressure is greater than threshold value*/ 
      				if(Brk_pMnCyl > APP_pBrkPresThres_C)
        			{
            			stBrkMnCylPres = TRUE;
        			}
        			else
        			{
            			stBrkMnCylPres = FALSE;
        			} 
				}
				else
				{
					stBrkMnCylPres = TRUE;
				}
	
			}	
		
		#else
		
			if (DSM_GetDscPermission(FId_APPBrkPresMsgErr) != FALSE)
			{
	
      			if(Brk_pMnCyl > APP_pBrkPresThres_C)
        		{
            		stBrkMnCylPres = TRUE;
        		}
        		else
        		{
            		stBrkMnCylPres = FALSE;
        		} 
			}
			else
			{
				stBrkMnCylPres = TRUE;
			}
	
		#endif
	}
   
    /* Debouncing detected and released plausibility error*/
    /* MISRA RULE 42 VIOLATION : The parameter is logically tested and passed to function,hence no problem */ 
    tmp1 = (bool)SrvX_TrnOnDly(((stPlaAPPBrkDet && stNRls && stVRls && stBrkMnCylPres) != FALSE),
                                        &tmrPlaBrkDetDeb,
                                        APP_tiPlaBrkDetDeb_C,
                                        DT);
    stPlaAPPBrkDetDeb = (APP_bPlaBrkProt || tmp1);
    /* Debouncing reset of plausibility error*/
    /* MISRA RULE 42 VIOLATION : The parameter is logically tested and passed to function,hence no problem */
    tmp2 = (bool)SrvX_TrnOnDly((stPlaAPPBrkRst != FALSE),
                                       &tmrPlaBrkRstDeb,
                                       APP_tiPlaBrkRstDeb_C,
                                       DT);
	
		
	/* Debouncing for App_bstartUp_mp */
    stInitDebStrtUpCmpl = (bool)SrvX_TrnOnDly(TRUE,&tmrtiStartUp,APP_tiStartUp_C,DT);
	
	if ( APP_bPlaBrkProt !=0 )
	{
		_bStartUp = stInitDebStrtUpCmpl;
	}
	else  
	{
		_bStartUp = TRUE;
	}
	
	APP_bStartUp_mp = _bStartUp;
	stPlaAPPBrkRstDeb = (tmp2 && _bStartUp);
	
	
    if (stPlaAPPBrkRstDeb != FALSE)
    {
        /*reset flip-flop*/
        stPlaAPPBrkFF = FALSE;
		/*plausibility with brake*/
		APP_bPlaBrkProt = stPlaAPPBrkFF;
		APP_stPlaBrkL1 = (uint8)stPlaAPPBrkFF;
    }
    else if (stPlaAPPBrkDetDeb != FALSE)
    {
        /*set flip-flop*/
		stPlaAPPBrkFF = TRUE;
		/*plausibility with brake*/
		APP_bPlaBrkProt = stPlaAPPBrkFF;
		APP_stPlaBrkL1 = (uint8)stPlaAPPBrkFF;
    }
    else
    {
          /* empty else */
    }
    
	APP_bPlaBrkL12 = ((MoFAPP_stPlaBrkMsg && APP_bPlaBrkL12) ? TRUE : APP_stPlaBrkL1);
    tmp3 = (APP_bPlaBrkL12 ? APP_bPlaBrkL12 : MoFAPP_stPlaBrkShOffMsg);
    /* EPB without override */
    stPlaAPPBrk = (stPlaAPPBrkFF || tmp3) || stEPBActv;

    /* return state of plausibility with brake */
    return stPlaAPPBrk;
}

#endif
