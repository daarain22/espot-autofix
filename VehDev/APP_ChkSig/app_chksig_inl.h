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


#ifndef _APP_CHKSIG_INL_H
#define _APP_CHKSIG_INL_H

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

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__vehdev__10ms__RAM__s32__START   /* Start Macro for resource optimisation            */

	/* debouncestate reset condition app idle */
	static SrvX_DebounceState_t stAPPAliveDeb;

__PRAGMA_USE__vehdev__10ms__RAM__s32__END     /* End Macro for resource optimisation              */

__PRAGMA_USE__vehdev__10ms__RAM__x32__START   /* Start Macro for resource optimisation            */

	/* Static state for plausibility Ramp */
	static sint32 stRmpPlaAPP;

__PRAGMA_USE__vehdev__10ms__RAM__x32__END     /* End  Macro for resource optimisation             */

__PRAGMA_USE__vehdev__10ms__RAM__x16__START   /* Start Macro for resource optimisation            */

	/* Unlimited value of APP */
	static sint16 rUnLim;
	/* local return value for checked APP value  */
	static sint16 rChk;
	/* Static state for plausibility Ramp direction */
	static sint16 stRmpPlaAPPDir;

__PRAGMA_USE__vehdev__10ms__RAM__x16__END     /* End  Macro for resource optimisation             */

__PRAGMA_USE__vehdev__10ms__RAM__x8__START    /* Start Macro for resource optimisation            */

	/* Static state of plausibility  */
	static bool stPlaOld;
	/* Static state of plausibility ramp */
	static bool stRmpPlaActv;
	/* debouncestate reset condition app idle */
	static uint8 stSigSrcOld;
	/* local state for alive detection */
	static bool stAPPalive;

__PRAGMA_USE__vehdev__10ms__RAM__x8__END      /* End  Macro for resource optimisation             */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE sint16 APP_CheckSig(sint16 rAPPFlt, bool stPla, uint8 stSigSrc)
{
	/* Local limit for APP value due to plausibility check */
    sint16 rPla;
    /* Local target of ramp, either substitute value or actual sensor input */
    sint16 rPlaTrgt;
    /* local value to hold state of debounced reset of alive detection*/
    bool stAPPaliveRstDeb;
    /* local state for Brk Signal */
    bool stBrk;
	/* local state for brake pressed*/
	bool stBrkPrsd;
	/* local state for limpmode */
    bool stLmpMod;
	#if (CMBTYP_SY == CMBTYP_GS)
	/* local variable for Single Sensor Error status at Throttle Valve*/
	bool bSngSensErr;
	#endif

	/* initialisation of Local variable*/
	stBrkPrsd = FALSE;
	#if ( (CMBTYP_SY == CMBTYP_GS) && (MDG1MSGCNCPT_SC == 0) )
	bSngSensErr = ThrVlv_bSngSensErr;
	#elif ( (CMBTYP_SY == CMBTYP_GS) && (MDG1MSGCNCPT_SC != 0) )
	bSngSensErr = ThrVlv_bSngSensErr_msg;
	#endif

    /* ---------------------- Calculation of state of alivedetection ---------------------------- */

    /* reset condition APP reaches idle */
    /* MISRA RULE 43 VIOLATION : Service library non compatible with ISO standards. */
    stAPPaliveRstDeb = SrvX_Debounce( (rUnLim <= APP_rThresAliveDet_C),
                                      &stAPPAliveDeb,
                                      &APP_AliveDeb,
                                      DT);

    /* if signalsource switched to APP1 or APP2 and alive detection is enabled*/
    if ((((SrvB_GetBit(stSigSrc,APP1_BP) != FALSE ) && (SrvB_GetBit(stSigSrcOld,APP1_BP) == FALSE))
      || ((SrvB_GetBit(stSigSrc,APP2_BP) != FALSE ) && (SrvB_GetBit(stSigSrcOld,APP2_BP) == FALSE)))
     && (APP_swtAliveDetEna_C != FALSE))
    {
		/* set flip-flop */
        stAPPalive = TRUE;
    }
    else if (stAPPaliveRstDeb != FALSE)
	{
        /* reset flip-flop */
        stAPPalive = FALSE;
    }
    else
    {
        /* empty else */
    }

	/* keep signalsource for next cycle */
    stSigSrcOld = stSigSrc;
    /* else keep state */
    APP_stAlive_mp = stAPPalive;

    /* -------------------- Calculation of errorreaction and substitutevalues ------------------- */

    /* Detect edges in plaus error */
    if (stPla != stPlaOld)
    {
        /* Enable ramp */
        stRmpPlaActv = TRUE;
        /* Reset ramp direction */
        stRmpPlaAPPDir = RAMP_END;
    }

    stPlaOld = stPla;

    /* Select ramp target */
    if (stPla != FALSE)
    {
        rPlaTrgt = APP_rPlaMaxVal_C;
    }
    else
    {
        rPlaTrgt = rAPPFlt;
    }

    /* If edges in plaus error are detected -> ramp to new target */
    /* MISRA RULE 43 VIOLATION : The Data rPlaTrgt passed to SrvX_Ramp is sint16,hence no problem */
    if (stRmpPlaActv != FALSE)
    {
        /* Ramp to rPlaDes */
        rPla = SrvX_Ramp( rPlaTrgt,
                          &stRmpPlaAPP,
                          &stRmpPlaAPPDir,
                          &APP_drLim,
                          DT);

        rPla = SrvB_Min_S16(rAPPFlt, rPla);

        /* Detect ramp end */
        if (stRmpPlaAPPDir == RAMP_END)
        {
            stRmpPlaActv = FALSE;
        }
    }
    else
    {
        rPla = SrvB_Min_S16(rAPPFlt, rPlaTrgt);

        /* Reset rampstate to actual value */
        SrvX_RampSetState(&stRmpPlaAPP, rPla);

    }

	if ((APP_swtEPBEna_C != FALSE) && (DSM_GetDscPermission( FId_APPEPBMsgErr )))
    {
        stBrk = Brk_bEmgcyDeclDem;
    }
    else
    {
        stBrk = FALSE;
    }

	/* if brake is pressed set APP to 0 */
    if ((stBrk != FALSE) || (Brk_st == BRK_ST_3) || (Brk_st == BRK_ST_2))
    {
		stBrkPrsd = TRUE;
   	}
	else
	{
		stBrkPrsd = FALSE;
	}

    /* Throttle valve sensor error interface added for GS */
	#if (CMBTYP_SY == CMBTYP_GS)
		stLmpMod=((bSngSensErr)||(SrvB_GetBit(stSigSrc, APPLIMP_BP)));
	#else
		stLmpMod= SrvB_GetBit(stSigSrc, APPLIMP_BP);
	#endif
    /* Check for limpmode of APP */
    if (stLmpMod != FALSE)
	{
		/* Check for limpmode of APP */
		/* if brake is pressed set APP to 0 */
		if (stBrkPrsd != FALSE)
		{
			rUnLim = 0;
		}
		else /* brake not pressed */
		{
			/* limit APP value and gradient */
			rUnLim = SrvB_Min_S16(rAPPFlt, SrvB_Add16(rChk, APP_drLimpMax_C));
			rUnLim = SrvB_Min_S16( rUnLim, APP_rLimpMax_C);
		}
	}
	else
	{
	    /* No limpmode, check for plausibility with brake */
        /* If plausibility check is enabled */
        if (APP_swtPlaChkEna_C != FALSE)
		{
			rUnLim = rPla;
        }
        else /* plausibility check disabled */
        {
            rUnLim = rAPPFlt;
        }
    }

	APP_rPla_mp   = rPla;
    APP_rUnLim_mp = rUnLim;

    /* Limit APP value if demanded from alivedetection */
    if ((stAPPalive != FALSE) || ((DSM_GetDscPermission(FId_APPDrft) == FALSE) && (stBrkPrsd != FALSE)))
    {
		rChk = 0;
    }
    else
    {
		rChk = rUnLim;
    }

    /* Errorreaction for plausibility fault with brake not implemented yet */
    return rChk;
}

#endif
