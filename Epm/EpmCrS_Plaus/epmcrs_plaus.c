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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "epmcrs_plaus_inf.h"

/*
 ***************************************************************************************************
 * check all defines and (system-)constants for validity and implementation
 ***************************************************************************************************
 */
#ifndef CRSSENSTYP_SY
    #error >>>> 'CRSSENSTYP_SY' not defined!
#endif

#ifndef CRS_TOOTHAVRG_SY
    #error >>>> 'CRS_TOOTHAVRG_SY' not defined!
#endif

#ifndef EPM_KEEPDGISYNC_SC
    #error >>>> 'EPM_KEEPDGISYNC_SC' not defined!
#endif

#if (EPM_KEEPDGISYNC_SC > 0)
    #ifndef EPM_STRTSELECT_SC
        #error >>>> 'EPM_STRTSELECT_SC' not defined!
    #endif
#endif

#ifndef EPMCRS_PLSWIDTHAPPLACTVD_SC
    #error >>>> 'EPMCRS_PLSWIDTHAPPLACTVD_SC' not defined!
#endif

#ifndef ECU_GENR_SY
    #error >>>> 'ECU_GENR_SY' not defined!
#endif

#ifndef EPMCRS_NRENGSPDSEGPLAUS_SC
    #error >>>> 'EPMCRS_NRENGSPDSEGPLAUS_SC' not defined!
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define EPMCRS_NORMALPLAUS  0
#define EPMCRS_KEEPDGISYNC  1

#define MAXACTIVE           2       /* maximum number of consecutive KEEPDGISYNC activations */

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#if (EPM_KEEPDGISYNC_SC == 1)
    static sint16 EpmCrS_phiEngStop;                   /* copy of engine stop position */
    static uint8 EpmCrS_ctActive;                      /* count KEEPDGISYNC activations */
#endif

MEMLAY_USE_ENVRAM(uint8, EpmCrS_ctReSyncAgClkDelta);
MEMLAY_USE_ENVRAM(uint8, EpmCrS_ctReSyncAgClkDeltaTot);

static bool stRstReSyncAgClkDelta; /* will be set TRUE if reset of EpmCrS_ctReSyncAgClkDelta done */
static uint8 ctAgClkDeltaCrsv; /* counter for crossing over of the angle clock bounds */



/*
 ***************************************************************************************************
 * function declarations
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
static void EpmCrS_ClrCntReSyncAgClkDeltaTot(void);
__PRAGMA_USE__CODE__epm__HighSpeed__END

#if ((EPM_KEEPDGISYNC_SC == 1) && (EPM_STRTSELECT_SC > 1))
    static inline bool StrtSelect_KeepDGISync (void);   /* select a type of starter */
#endif

#if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIPLSCORRNACTVD_SC != 0))
static void EpmCrS_CalcnPlsRng(void); /* to calculate the DGI Pulse range (forward and reverse) based on battery voltage */
#endif
/*
 ***************************************************************************************************
 * function definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Reset the counter for the total number of re-synchronisations
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
static void EpmCrS_ClrCntReSyncAgClkDeltaTot(void)
{
    if (EpmCrS_stClrCntReSyncAgClkDeltaTot_C)
    {
        EpmCrS_ctReSyncAgClkDeltaTot = 0;
    }
}
__PRAGMA_USE__CODE__epm__HighSpeed__END


/*
 ***************************************************************************************************
 * Type: function
 *
 * This function initializes the plaus window for the crankshaft window
 * it is called either by own IniEnd process or in Epm_OpMode
 *
 ***************************************************************************************************
 */
void EpmCrS_Plaus_Ini(void)
{
    uint8 numIgnInc = EpmCrS_numIgnInc_C;
    #if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIPLSCORRNACTVD_SC == 0))
    uint16 tiPlsFwd;
    uint16 tiPlsRev;
    #endif

    EpmCrS_ctRange = EPMCRS_NRENGSPDSEGPLAUS_SC-1;    /* system constant is used to indicate the number of
                                                         engine speed segments in plausibilization */

    /*The filtertime EpmCrS_tiGlitchFilter_CA has to fit for every enginespeed-range. So the
     *smallest possible value has to be used for initialization, because in case of loss of
     *synchronisation at high enginespeeds the filtertime otherwise could be bigger than the
     *toothtime => no re-synchronisation possible!
     *The other three values are factors that get bigger with higher enginespeeds. In these cases
     *the values of the 1st enginespeed-range have to be used to be able to re-synchronize also at
     *high enginespeeds.*/

      /*For MDG1 and MEDC17 Compatiblity  Arguments were encapsulated with System Condition.
        ECU_GENR_SY == 6 ==> MDG1
        ECU_GENR_SY != 6 ==> MEDC17 */
    EpmHCrS_SetPlausWin(
                         #if (ECU_GENR_SY == 6)
                         EpmCrS_tiGlitchFilterActv_CA[EPMCRS_NRENGSPDSEGPLAUS_SC-1],
                         EpmCrS_tiGlitchFilterInActv_CA[EPMCRS_NRENGSPDSEGPLAUS_SC-1],
                         #else
                         EpmCrS_tiGlitchFilter_CA[EPMCRS_NRENGSPDSEGPLAUS_SC-1],
                         #endif
                         EpmCrS_facIncPlausLow_CA[0],
                         EpmCrS_facIncPlausHigh_CA[0],
                         EpmCrS_facGapPlausHigh_CA[0]);

    /*initialize the factors for the algorithmen of synchronisation */
    EpmHCrS_SetGapCrit(  EpmCrS_facGapCrit1_C,
                         EpmCrS_facGapCrit2_C);

    #if (CRSSENSTYP_SY == 1)
    /* For DGI choice the number of tooth to ignore: numIgnIng is dependend from the first or */
    /* second engine start */
    if (EpmHCrS_ctIncEngPos != MAXUINT16)  /* if there a position, this is a second start */
    {
        numIgnInc = 1;  /* second start in start stop system with DGI */
    }

    #if (EPMCRS_DGIPLSCORRNACTVD_SC != 0)
    EpmCrS_CalcnPlsRng(); /* to calculate the DGI Pulse range (forward and reverse) based on battery voltage */
    #else
    #if (EPMCRS_PLSWIDTHAPPLACTVD_SC == 1)
    tiPlsFwd = EpmCrS_tiPlsFwd_C;
    tiPlsRev = EpmCrS_tiPlsRvs_C;
    #else
    tiPlsFwd = EPMCRS_TIPLSFWD;
    tiPlsRev = EPMCRS_TIPLSREV;
    #endif /* EPMCRS_PLSWIDTHAPPLACTVD_SC */

    /* Set compare windows for forward and reverse pulse detection */
    /* use system constants for forward and reverse pulse lengths EPMCRS_TIPLSFWD, EPMCRS_TIPLSREV*/
    /* use % calibration values for tolerances */
    EpmHCrS_tiMinPF = tiPlsFwd-((tiPlsFwd * EpmCrS_facIncPlsFwdTolc_C)/ FACT_RES_REV);
    EpmHCrS_tiMaxPF = tiPlsFwd+((tiPlsFwd * EpmCrS_facIncPlsFwdTolc_C)/ FACT_RES_REV);
    EpmHCrS_tiMinPR = tiPlsRev-((tiPlsRev * EpmCrS_facIncPlsRevTolc_C)/ FACT_RES_REV);
    EpmHCrS_tiMaxPR = tiPlsRev+((tiPlsRev * EpmCrS_facIncPlsRevTolc_C)/ FACT_RES_REV);
    #endif     /* EPMCRS_DGIPLSCORRNACTVD_SC */
    #endif  /* CRSSENSTYP_SY */

    /* calculate the angle of ignored increments  */
    EpmCrS_phiIgnInc = EpmSrv_CnvInc2Ag( (sint16) numIgnInc);

    /*1st initialize the time and the number of teeth for which the input signal at motorstart or
     *after the loss of synchronisation is ignored.
     *2nd initialize the possible minimum and maximum enginespeed */
    EpmHCrS_SetIgnLimit( EpmCrS_tiIgnSig_C,
                                numIgnInc,
                         EpmCrS_nMaxInc_C);

    #if (CRS_TOOTHAVRG_SY == 1)
    #if(ECU_GENR_SY == 6)
    EpmCrS_numTiIncPerAvrg = EpmCrS_numTiIncPerAvrg_CA[0];
    #else
    /* initialise PCP-variable and measurementpoint with value != 0 to avoid division by 0   */
    EpmHCrS_numTiIncPerAvrg = EpmCrS_numTiIncPerAvrg_CA[0];
    #endif
    EpmCrS_numTiIncPerAvrg_mp = EpmCrS_numTiIncPerAvrg_CA[0];
    #endif

    /***************************************************************************/
    /* For special KEEPDGISYNC mode, reset this mode in case of initialisation */
    /***************************************************************************/
    #if (EPM_KEEPDGISYNC_SC == 1)
    EpmHCrS_KeepDGISync(FALSE);
    EpmCrS_stKeepDGISync = EPMCRS_NORMALPLAUS;          /* reset state machine in case of Ini*/
    if (EpmRRS_AgDetect_RdPosDGI(&EpmCrS_phiEng))       /* copy current engine position */
    {
        EpmCrS_phiEngStop = EpmCrS_phiEng;                     /* stop angle for this start = engine position */
    }
    #endif

}


/*
 **************************************************************************************************
 * Processes
 *
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__NormalSpeed__START
void EpmCrS_AgClkPlaus_Proc_Ini(void)
{
    stRstReSyncAgClkDelta = FALSE;
    // Reset EpmCrS_ctReSyncAgClkDeltaTot if required
    EpmCrS_ClrCntReSyncAgClkDeltaTot();
}
__PRAGMA_USE__CODE__epm__NormalSpeed__END

__PRAGMA_USE__CODE__epm__HighSpeed__START
void EpmCrS_AgClkPlaus_Proc_SyncIni(void)
{
    EpmCrS_ctReSyncAgClkDelta_mp = EpmCrS_ctReSyncAgClkDelta;
    EpmCrS_ctReSyncAgClkDeltaTot_mp = EpmCrS_ctReSyncAgClkDeltaTot;

    /* Set the EpmCrS_stEnaAgClkPlausChk to FALSE during SyncIni.
       If the EpmCrS_stEnaAgClkPlausChk is FALSE then phiAgClkDelta
       is assigned value of zero */
    EpmCrS_stEnaAgClkPlausChk = FALSE;
}
__PRAGMA_USE__CODE__epm__HighSpeed__END

__PRAGMA_USE__CODE__epm__HighSpeed__START
void EpmCrS_AgClkPlaus_Proc(void)
{
    sint16 phiAgClkDelta;
    uint8 stSigMode;

    // Reset EpmCrS_ctReSyncAgClkDelta for the current driving cycle
    if (!stRstReSyncAgClkDelta)
    {
        EpmCrS_ctReSyncAgClkDelta = 0;
        stRstReSyncAgClkDelta = TRUE;
    }
    // Reset EpmCrS_ctReSyncAgClkDeltaTot if required
    EpmCrS_ClrCntReSyncAgClkDeltaTot();

    /*Make a copy of EpmHCrS_stSigMode into stSigMode to maintain consistency    */
    stSigMode = (uint8) EpmHCrS_stSigMode;

    /* When stSigMode changes to GAPFOUND, the missing ticks for the gap tooth would be generated with Maximum frequency. However it could so happen that
    if a presyn task is also activated at the same point, the Angle clock value captured in the driver at this point would be less, nearly 12 Degree lesser
    for 60-2 crank wheel. If the angle plausibility check is enabled at the this point, then a deviation of 12 degrees would be seen even though ANGLE clock
    is running as expected. To take care of this, angle plausibility check is DISABLED at "transistion to GAPFOUND point".
    From next presyn task onwards the functionality would be run.

    And also during KEEPDGISYNC state it is important to keep this plausibility check enabled. Ideally, no deviation at software reference mark during KEEPDGISYNC
    state is expected, because driver knows the GAP position and angle clock would be triggered accordingly. However, Angle plausibility check would be
    enabled from the second presyn task even during KEEPDGISYNC just to be consistent with the GAPFOUND case explained above.

    EpmCrS_stEnaAgClkPlausChk: FALSE => TRUE, indicates the plausibility check is enabled from next presyn task,
                                            phiAgClkDelta is calculated from EpmCrS_phiInc and EpmCrS_phiAgClk
                               Epm_stOpmode = EPM_MODE_WAIT, indicates the plausibility check is dis-abled,
                                               phiAgClkDelta is 0
    */

    if((EpmCrS_stEnaAgClkPlausChk == TRUE) && (Epm_stOpMode != EPM_MODE_WAIT))
    {
		// Diff. calcln between actual value (EpmCrS_phiAgClk) and setpoint value (EpmCrS_phiInc)
        phiAgClkDelta = EpmSrv_CalcAgDif(EpmCrS_phiAgClk, EpmCrS_phiInc);
    }
    else
    {
        phiAgClkDelta = 0;
    }
    if ((stSigMode == GAPFOUND) || (stSigMode == KEEPDGISYNC))
    {
        EpmCrS_stEnaAgClkPlausChk = TRUE;
    }
    else
    {
        EpmCrS_stEnaAgClkPlausChk = FALSE;
    }

    if ((phiAgClkDelta > EpmCrS_phiAgClkDeltaMax_C)
		|| (phiAgClkDelta < (-EpmCrS_phiAgClkDeltaMax_C)))
    {
        // increase counter for crossing of the bounds
        ctAgClkDeltaCrsv = 1 + ctAgClkDeltaCrsv;

        if (ctAgClkDeltaCrsv > EpmCrS_numAgClkDeltaCrsvMax_C)
        {
            // reset the counter for crossing of bounds
            ctAgClkDeltaCrsv = 0;
            // increase the counter for resynchronisations
            EpmCrS_ctReSyncAgClkDelta = 1 + EpmCrS_ctReSyncAgClkDelta;
            EpmCrS_ctReSyncAgClkDeltaTot = 1 + EpmCrS_ctReSyncAgClkDeltaTot;

            /* reset the Epm here to start a new synchronisation */
            Epm_ResetEpm((uint8)EPM_RESYNC_AGCLK_NOT_PLAUS);

        }
    }
    else
    {
        // reset counter for crossing of the bounds
        ctAgClkDeltaCrsv = 0;
    }

    EpmCrS_phiAgClkDelta_mp = phiAgClkDelta;
    EpmCrS_ctAgClkDeltaCrsv_mp = ctAgClkDeltaCrsv;
    EpmCrS_ctReSyncAgClkDelta_mp = EpmCrS_ctReSyncAgClkDelta;
    EpmCrS_ctReSyncAgClkDeltaTot_mp = EpmCrS_ctReSyncAgClkDeltaTot;
}
__PRAGMA_USE__CODE__epm__HighSpeed__END



/*
 **************************************************************************************************
 * Type: Process
 *
 * called in IniEnd Task
 *
 **************************************************************************************************
 */
void EpmCrS_Plaus_Proc_IniEnd(void)
{
    /* initialise message EpmCrS_tiIncPer with 0. EpmCrS_Plaus_Ini also called in Epm_OpMode and
     * would lead to send on different priority-levels in case that the message is written in
     * Ini-function */
    EpmCrS_tiIncPer = 0;    /* reset tooth increment time  */
    EpmCrS_Plaus_Ini();     /* call initialization routine */
#if (EPM_KEEPDGISYNC_SC == 1)
    EpmCrS_ctActive = 0;           /* reset activation counter */
#endif
}

/*
 **************************************************************************************************
 * Type: Process in 2ms task
 *
 * 1. The process sets the plaus window according to the current engine speed
 * 2. optionally (de)activate the KEEPDGISYNC mode in the EpmHCrS based on input values
 *
 **************************************************************************************************
 */
void EpmCrS_Plaus_2ms_Proc(void)
{
    uint8   ctRange     = 0;                    /*  / 1/ */
    bool    bRangeFnd   = FALSE;                /*  / 2/ */
#if (EPM_KEEPDGISYNC_SC == 1)
    sint32  phiStart     = 0;                   /* diff between curr angle and start angle */
#endif

    /* / 3/ keep initialization values for the plausibility windows until the signal is valid */
    if ((EpmCrS_stSigMode == GAPFOUND) || (EpmCrS_stSigMode == WAITGAP))
    {
        /* get the last measured toothtime */
        EpmCrS_tiIncPer = EpmHCrS_tiIncPer;
        do
        {
            /* detect the actual enginespeed-range by comparison of the actual toothtime with the
               toothtime of the enginespeed-thresholds */
            if (EpmCrS_tiIncPer >= EpmCrS_nThreshRange_CA[ctRange])
            {
                /*if the enginespeed range has changed, calculate the new corresponding filtertimes
                  and factors.*/
                if (EpmCrS_ctRange != ctRange)
                {
                    /*For MDG1 and MEDC17 Compatiblity  Arguments were encapsulated with System Condition.
                      ECU_GENR_SY == 6 ==> MDG1
                      ECU_GENR_SY != 6 ==> MEDC17 */
                    EpmHCrS_SetPlausWin(
                                         #if(ECU_GENR_SY == 6)
                                         EpmCrS_tiGlitchFilterActv_CA[ctRange],
                                         EpmCrS_tiGlitchFilterInActv_CA[ctRange],
                                         #else
                                         EpmCrS_tiGlitchFilter_CA[ctRange],
                                         #endif
                                         EpmCrS_facIncPlausLow_CA[ctRange],
                                         EpmCrS_facIncPlausHigh_CA[ctRange],
                                         EpmCrS_facGapPlausHigh_CA[ctRange]);

                    /* set the actual enginespeed-range to EpmCrS_ctRange. Next time the function
                       EpmCrS_Plaus_2ms_Proc() is called, this value is used as condition, if a new
                       calculation of the filtertime and factors is needed.*/
                    EpmCrS_ctRange = ctRange;
                }
                /* set condition to abort */
                bRangeFnd = TRUE;
            }
            /* if the engine speed-range didn't fit with the actual engine speed at this round, set
             * ctRange to next engine speed-range for the comparison in the next round */
            ctRange++;

            /* if all ranges have been checked set condition to abort loop */
            if (ctRange == EPMCRS_NRENGSPDSEGPLAUS_SC)
            {
                bRangeFnd = TRUE;
            }
        }
        while (bRangeFnd == FALSE);
    }
    else
    {
        /* set EpmCrS_tiIncPer to 0  */
        EpmCrS_tiIncPer = 0;
    }

#if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIPLSCORRNACTVD_SC != 0))
    EpmCrS_CalcnPlsRng(); /* to calculate the DGI Pulse range (forward and reverse) based on battery voltage */
#endif

#if (EPM_KEEPDGISYNC_SC == 1)
/***********************************************************************************/
/* KEEPDGISYNC functionality                                                       */
/***********************************************************************************/
    EpmCrS_ctActvKeepDGISync_mp = EpmCrS_ctActive; /* copy of internal activation counter */
    /* / 4/ functionality to keep sync via DGI stop position during start.  */
    /* The decision is done, when to switch on/off this mode in the EpmHCrS */
    /* initial state is EPMCRS_NORMALPLAUS, state machine with two states:   */
    switch (EpmCrS_stKeepDGISync)
    {
        /* standard mode with all plausibility checks */
        case EPMCRS_NORMALPLAUS:
        {
            /* condition to leave state and switch to KEEPDGISYNC mode */
            /* Only for testing purpose the condition EpmCrS_swtStaActv_C is enabled to */
               /* allow calibration of this mode in a non SLIPSTRT system */
            if ( (EpmRRS_AgDetect_RdPosDGI(&EpmCrS_phiEng)) &&  /* read engine angle first */
                  #if ((EPM_STRTSELECT_SC == 0) || (EPM_STRTSELECT_SC == 1))
                 (
				 #if (PTACTVN_SC==0)
				 (Strt_stStaActv == EpmCrS_numStaActv_C)
                 #elif (PTACTVN_SC==1)
				 ( (Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
				 #endif
				 || (EpmCrS_swtStaActv_C == EpmCrS_numStaActv_C)) &&
                  #else /* if (EPM_STRTSELECT_SC > 1) */
                 StrtSelect_KeepDGISync() &&
                  #endif
                 (Epm_nEng < EpmCrS_nDGISyncMax_C) && (EpmCrS_ctActive < EpmCrS_numActvKeepDGIMax_C ) &&
                 ( (EpmCrS_stSigMode != WAITGAP) && (EpmCrS_stSigMode != GAPFOUND) ) )
            {
                /* MISRA RULE 12.7 VIOLATION: angle is physically limited  */
                phiStart = (EpmCrS_phiEng - EpmCrS_phiEngStop) & (sint16) EPM_PHIMAXMSK; /* Get angle difference */
                /* Limit angle difference to angle range = 0...520°, 2 TDCs of a 3 cyl engine */
                if (phiStart > PHI(540)) /* > 520° e.g. if back rotating before start angle */
                {
                    phiStart = 0;                               /* then set to 0° */
                }
                EpmCrS_phiStart_mp = (sint16) phiStart ;        /* copy to measurement point */

                if(phiStart < EpmCrS_phiDGISyncMax_C)           /* switch on KEEPDGI mode for smaller angles */
                {
                    EpmHCrS_KeepDGISync(TRUE);                  /* activate state in driver */
                    EpmCrS_stKeepDGISync = EPMCRS_KEEPDGISYNC;  /* set state machine */
                    EpmCrS_ctActive = EpmCrS_ctActive + 1;                    /* counter of KEEPDGISYNC mode activations */
                }
                else  /* stay in normal state if angle already too big */
                {
                    EpmCrS_stKeepDGISync = EPMCRS_NORMALPLAUS;
                }
            }
            else  /* stay in NORMALPLAUS state if KEEPDGISYNC mode not necessary */
            {
                EpmCrS_stKeepDGISync = EPMCRS_NORMALPLAUS;
            }

            break;
        }
        /* special mode to keep DGI position w/o dynamic plausibility check and gap detection */
        case EPMCRS_KEEPDGISYNC:
        {
            /* action in this state: read current angle and calc difference since start */
            if (EpmRRS_AgDetect_RdPosDGI(&EpmCrS_phiEng))
            {
                /* Limit angle difference to angle range = +0...+520° (2 TDCs of a 3 cyl engine */
                /* MISRA RULE 12.7 VIOLATION: angle is physically limited  */
                phiStart = (EpmCrS_phiEng - EpmCrS_phiEngStop) & (sint16) EPM_PHIMAXMSK; /* Get angle difference */
                /* Limit angle difference to angle range = +0...+520° (2 TDCs of a 3 cyl engine */
                if (phiStart > PHI(540)) /* > 520° e.g. if back rotating before start angle */
                {
                    phiStart = 0; /* then set to 0° */
                }
                EpmCrS_phiStart_mp = (sint16) phiStart ;         /* copy to measurement point */

                /* conditions to leave state and switch back to normal mode */
                if( (phiStart >= EpmCrS_phiDGISyncMax_C) || (Epm_nEng >= EpmCrS_nDGISyncMax_C) )
                {
                    EpmHCrS_KeepDGISync(FALSE);
                    EpmCrS_stKeepDGISync = EPMCRS_NORMALPLAUS;
                }
                else /* stay in this state */
                {
                    EpmCrS_stKeepDGISync = EPMCRS_KEEPDGISYNC;
                }
            }
            else  /* could not read engine position -> de-activate KEEPDGISYNC mode!  */
            {
                EpmCrS_phiStart_mp = -10; /* -10: no angle in KEEPDGISYNC mode */
                EpmHCrS_KeepDGISync(FALSE);
                EpmCrS_stKeepDGISync = EPMCRS_NORMALPLAUS;
            }
            break;
        }
        /* default state */
        default:
        {
            break;
        }
    } /* end of switch */

    /* reset activation counter if starter not active and simulation also inactive */
    if (
    #if (PTACTVN_SC==0)
    (Strt_stStaActv == 0)
	#elif (PTACTVN_SC==1)
    (Strt_stStaActvTyp == 0)
    #endif
	&& (EpmCrS_swtStaActv_C == 0))
    {
        EpmCrS_ctActive = 0;             /* reset activation counter in case of inactive starter */
    }

#endif /* KEEPDGISYNC feature */
}


#if (CRS_TOOTHAVRG_SY == 1)
/**
 ***************************************************************************************************
 * Type: Process in 20ms task
 *
 * Get number increments for the calculation of the mean value for a toothtime
 * The process determines depending on the actual enginespeed a number of increments for the
 * calculation of the mean value for a toothtime
 *
 ***************************************************************************************************
 */

void EpmCrS_meanValInc_20ms_Proc(void)
{
    uint8 ctIdx = (uint8)(EPMCRS_NUMVAL - 1L);

    while ((Epm_nEng < EpmCrS_nTiIncPerAvrg_CA[ctIdx]) && (ctIdx > 0))
    {
        ctIdx--;
    }

    #if(ECU_GENR_SY == 6)
    EpmCrS_numTiIncPerAvrg = EpmCrS_numTiIncPerAvrg_CA[ctIdx];
    #else
    EpmHCrS_numTiIncPerAvrg = EpmCrS_numTiIncPerAvrg_CA[ctIdx];  /* copy to EpmHCrS variable  */
    #endif

    #if(ECU_GENR_SY == 6)
    EpmCrS_numTiIncPerAvrg_mp = EpmCrS_numTiIncPerAvrg;             /* copy to measurement point */
    #else
    EpmCrS_numTiIncPerAvrg_mp = EpmHCrS_numTiIncPerAvrg;
    #endif
}
#endif


#if ((EPM_KEEPDGISYNC_SC == 1) && (EPM_STRTSELECT_SC > 1))
/**
 ***************************************************************************************************
 * Type: Inline function
 *
 * Return TRUE : if one of the given application data EpmCrS_numStaActv_CA[] is same as
 *               either the currently active starter (Strt_stStaActv)
 *               or the SW-testing data (EpmCrS_swtStaActv_C)
 *
 ***************************************************************************************************
 */
static inline bool StrtSelect_KeepDGISync (void)
{
    uint8 i = 0;
    bool StaActvTmp = FALSE;

    while ( !StaActvTmp && (i < EPM_STRTSELECT_SC) )
    {
        if ( 
		#if (PTACTVN_SC == 0)
		(Strt_stStaActv == EpmCrS_numStaActv_CA[i])
		#elif (PTACTVN_SC == 1)
		( (Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
		#endif
		|| (EpmCrS_swtStaActv_C == EpmCrS_numStaActv_CA[i]) )
        {
            StaActvTmp = TRUE;
        }
        else
        {
            i++;
        }
    }

    EpmCrS_bStrtSelect_mp = StaActvTmp;

    return (StaActvTmp);
}
#endif

#if ((CRSSENSTYP_SY == 1) && (EPMCRS_DGIPLSCORRNACTVD_SC != 0))
/**
 ***************************************************************************************************
 * Type: static function
 *
 * Return VOID : to calculate the DGI Pulse length based on battery voltage and updating
                 Minimum and Maximum Tolerance for forward and reverse range
 *
 ***************************************************************************************************
 */
static void EpmCrS_CalcnPlsRng(void)
{

    uint16 tiPlsFwd;
    uint16 tiPlsRev;
    sint16 facIncPlsFwdTolc = 0;
    sint16 facIncPlsRevTolc = 0;
    sint16 tiPlsFwdCor = 0;
    sint16 tiPlsRevCor = 0;
    sint32 tiMinPF = 0;
    sint32 tiMaxPF = 0;
    sint32 tiMinPR = 0;
    sint32 tiMaxPR = 0;

    #if (EPMCRS_PLSWIDTHAPPLACTVD_SC == 1)
    tiPlsFwd = EpmCrS_tiPlsFwd_C;
    tiPlsRev = EpmCrS_tiPlsRvs_C;
    #else
    tiPlsFwd = EPMCRS_TIPLSFWD;
    tiPlsRev = EPMCRS_TIPLSREV;
    #endif /* EPMCRS_PLSWIDTHAPPLACTVD_SC */

    #if (EPMCRS_DGIPLSCORRNACTVD_SC == 1)
    facIncPlsFwdTolc = EpmCrS_facIncPlsFwdTolc_C;
    facIncPlsRevTolc = EpmCrS_facIncPlsRevTolc_C;

    /*For DGI sensor the pulse width of the sensor output is ideally fixed.But it is found that   */
    /*the pulse width varies with the Battery voltage. So this variation of the pulse width needs */
    /*to be taken care.Hence curves (function of Battery Voltage) are used to define tolerances and*/
    /*to correct the pulse widths */

    /*Copy the interpolated curve output for pulsewidth to local variables */
    tiPlsFwdCor = SrvX_IpoCurveS16(BattU_u, EpmCrS_tiPlsFwdUBattCor_CUR);
    tiPlsRevCor = SrvX_IpoCurveS16(BattU_u, EpmCrS_tiPlsRevUBattCor_CUR);

    /* Limit the output of the curves for pulsewidth  between -100us and 100us */
    tiPlsFwdCor = SrvB_RangeLimiter_S16(tiPlsFwdCor, TIPLSCORMIN, TIPLSCORMAX );
    tiPlsRevCor = SrvB_RangeLimiter_S16(tiPlsRevCor, TIPLSCORMIN, TIPLSCORMAX );
    #endif

    #if (EPMCRS_DGIPLSCORRNACTVD_SC == 2)
    /*For DGI sensor the pulse width of the sensor output is ideally fixed.But it is found that   */
    /*the pulse width varies with the Battery voltage. So this variation of the pulse width needs */
    /*to be taken care.Hence curves (function of Battery Voltage) are used to define tolerances and*/
    /*to correct the pulse width */

    /*Copy the interpolated curve output for tolerances to local variables */
    facIncPlsFwdTolc = SrvX_IpoCurveS16(BattU_u, EpmCrS_facIncPlsFwdTolc_CUR);
    facIncPlsRevTolc = SrvX_IpoCurveS16(BattU_u, EpmCrS_facIncPlsRevTolc_CUR);

    /* Limit the output of the curves for tolerances between 0% and 100% */
    facIncPlsFwdTolc = SrvB_RangeLimiter_S16(facIncPlsFwdTolc, PRC_ZERO, PRC_100);
    facIncPlsRevTolc = SrvB_RangeLimiter_S16(facIncPlsRevTolc, PRC_ZERO, PRC_100);
    #endif

    #if (EPMCRS_DGIPLSCORRNACTVD_SC ==3)
    /*Copy the interpolated curve output for tolerances to local variables */
    facIncPlsFwdTolc = SrvX_IpoCurveS16(BattU_u, EpmCrS_facIncPlsFwdTolc_CUR);
    facIncPlsRevTolc = SrvX_IpoCurveS16(BattU_u, EpmCrS_facIncPlsRevTolc_CUR);

    /* Limit the output of the curves for tolerances between 0% and 100% */
    facIncPlsFwdTolc = SrvB_RangeLimiter_S16(facIncPlsFwdTolc, PRC_ZERO, PRC_100);
    facIncPlsRevTolc = SrvB_RangeLimiter_S16(facIncPlsRevTolc, PRC_ZERO, PRC_100);

    /*Copy the interpolated curve output for pulsewidth to local variables */
    tiPlsFwdCor = SrvX_IpoCurveS16(BattU_u, EpmCrS_tiPlsFwdUBattCor_CUR);
    tiPlsRevCor = SrvX_IpoCurveS16(BattU_u, EpmCrS_tiPlsRevUBattCor_CUR);

    /* Limit the output of the curves for pulsewidth  between -100us and 100us */
    tiPlsFwdCor = SrvB_RangeLimiter_S16(tiPlsFwdCor, TIPLSCORMIN, TIPLSCORMAX );
    tiPlsRevCor = SrvB_RangeLimiter_S16(tiPlsRevCor, TIPLSCORMIN, TIPLSCORMAX );
    #endif

    /* Set compare windows for forward and reverse pulse detection */
    /* use system constants for forward and reverse pulse lengths EPMCRS_TIPLSFWD, EPMCRS_TIPLSREV*/
    /* use % calibration values for tolerances */

    tiMinPF = (tiPlsFwd + tiPlsFwdCor) - ((tiPlsFwd * facIncPlsFwdTolc)/ FACT_RES_REV);
    tiMaxPF = (tiPlsFwd + tiPlsFwdCor) + ((tiPlsFwd * facIncPlsFwdTolc)/ FACT_RES_REV);
    tiMinPR = (tiPlsRev + tiPlsRevCor) - ((tiPlsRev * facIncPlsRevTolc)/ FACT_RES_REV);
    tiMaxPR = (tiPlsRev + tiPlsRevCor) + ((tiPlsRev * facIncPlsRevTolc)/ FACT_RES_REV);

    /* Check the negative values of tiMinPF and timaxPF Range */
    tiMinPF = (tiMinPF <= (sint32)0) ? ((sint32)0) : (tiMinPF);
    tiMaxPF = (tiMaxPF <= tiMinPF) ? (tiMinPF + 1) : (tiMaxPF);

    /* Check the negative values of tiMinPR and tiMaxPR Range */
    tiMinPR = (tiMinPR <= (sint32)0) ? ((sint32)0) : (tiMinPR);
    tiMaxPR = (tiMaxPR <= tiMinPR) ? (tiMinPR + 1) : (tiMaxPR);

    /* update the interfaces */
    /* MISRA RULE 43 VIOLATION:int to unsigned int incase of MDG1*/
    EpmHCrS_tiMinPF = tiMinPF; /* Copy of minimum time forward pulsewidth */
    /* MISRA RULE 43 VIOLATION:int to unsigned int incase of MDG1*/
    EpmHCrS_tiMaxPF = tiMaxPF; /* Copy of maximum time forward pulsewidth */
    /* MISRA RULE 43 VIOLATION:int to unsigned int incase of MDG1*/
    EpmHCrS_tiMinPR = tiMinPR; /* Copy of minimum time reverse pulsewidth */
    /* MISRA RULE 43 VIOLATION:int to unsigned int incase of MDG1*/
    EpmHCrS_tiMaxPR = tiMaxPR; /* Copy of maximum time reverse pulsewidth */

    /* Measurement Points to update the Calibrated pulse  Details*/
    EpmHCrS_tiMinPF_mp = (sint16)tiMinPF;
    EpmHCrS_tiMaxPF_mp = (sint16)tiMaxPF;
    EpmHCrS_tiMinPR_mp = (sint16)tiMinPR;
    EpmHCrS_tiMaxPR_mp = (sint16)tiMaxPR;

}
#endif
