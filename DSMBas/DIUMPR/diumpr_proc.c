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
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#include "common.h" /* Project definitions                                                      */
#include "diumpr_inf.h"


/* check for system constants (and unsupported system conditions) */
#ifndef IUMPR_SY
  #error >>>> 'IUMPR_SY' undefined!
#endif
#ifndef DFES_PDTC_SY
  #error >>>> 'DFES_PDTC_SY' undefined!
#endif
#ifndef DIUMPR_500MD_SY
  #error >>>> 'DIUMPR_500MD_SY' undefined!
#endif
#if ((IUMPR_SY == 0) && (DFES_PDTC_SY > 0))
  #error >>>> PDTC feature without active IUMPR not supported
#endif
#ifndef DIUMPR_NUMDENOMIDXGRP_SY
  #error >>>> 'DIUMPR_NUMDENOMIDXGRP_SY' undefined!
#endif
#ifndef DSMBAS_CENSUPPDIUMPR_SC
  #error >>>> 'DSMBAS_CENSUPPDIUMPR_SC' undefined!
#endif


/* the generated defines should be available */
#ifndef DIUMPR_NUMRATCLB
  #error >>>> 'DIUMPR_NUMRATCLB' undefined! check dsm_process script
#endif
#ifndef DIUMPR_NUMRATCFG
  #error >>>> 'DIUMPR_NUMRATCFG' undefined! check dsm_process script
#endif
#ifndef DIUMPR_NUMSIGCLB
  #error >>>> 'DIUMPR_NUMSIGCLB' undefined! check dsm_process script
#endif
#ifndef DIUMPR_NUMMSGGRPS
  #error >>>> 'DIUMPR_NUMMSGGRPS' undefined! check dsm_process script
#endif

#ifndef DIUMPR_EVAPDEN_SY
  #error >>>> 'DIUMPR_EVAPDEN_SY' undefined!
#endif

#ifndef DIUMPR_COLDSTARTDEN_SC
  #error >>>> 'DIUMPR_COLDSTARTDEN_SC' undefined!
#endif

#ifndef HEVTYP_SY
  #error >>>> 'HEVTYP_SY' undefined!
#endif

#ifndef HEVPLINAVL_SC
  #error >>>> 'HEVPLINAVL_SC' undefined!
#endif

#ifndef DIUMPR_FUENGOPERTI_SC
  #error >>>> 'DIUMPR_FUENGOPERTI_SC' undefined!
#endif

#ifndef DIUMPR_DSTTRVLDSNCERST_SC
  #error >>>> 'DIUMPR_DSTTRVLDSNCERST_SC' undefined!
#endif

#ifndef DIUMPR_DATAFROMCAN_SC
  #error >>>> 'DIUMPR_DATAFROMCAN_SC' undefined!
#endif

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */

#if ((HEVTYP_SY == 0) || (DIUMPR_FUENGOPERTI_SC == 0))
    #define DIUMPR_COND_MSK  DIUMPR_COND_WO_FUENGOP_MSK
#else
    #define DIUMPR_COND_MSK  DIUMPR_COND_WITH_FUENGOP_MSK
#endif



/*
 *************************************************************************************************
 * Variables
 *************************************************************************************************
 */


#if (IUMPR_SY > 0)

__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
/* enable status denominator */
uint32 DIUMPR_stEnaDenom;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

/* Check if IUMPR data is received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 1)

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
bool   DIUMPR_stEnaDenomOld;
bool   DIUMPR_stGenDenomInhOld;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

#else

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* cumulative engine running time */
uint16 DIUMPR_tiVehSpdCum;

/* cumulative time since engine is in normal state */
uint16 DIUMPR_tiEngOpCum;

/* continuous vehicle operation at idle */
uint16 DIUMPR_tiIdl;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
/* endif of (DIUMPR_DATAFROMCAN_SC == 1) */
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
#if ((HEVTYP_SY > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
/* cumulative fueled engine operation time */
uint16 DIUMPR_tiFuEngOpCum;
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
#if ((HEVPLINAVL_SC > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
uint8 DIUMPR_tiFuEngIgn;
#endif

/* scan status of all ratios */
uint8  DIUMPR_stScanRatios;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END


#if (DFES_PDTC_SY > 0)

/* Check if IUMPR data is received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 1)

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
bool DIUMPR_stPDTCDrvgCycOld;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

#else

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* cumulative engine running time */
uint16 DIUMPR_tiVehSpdCumPDTC;

/* cumulative time since engine is in normal state */
uint16 DIUMPR_tiEngOpCumPDTC;

/* continuous vehicle operation at idle */
uint16 DIUMPR_tiIdlPDTC;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
/* endif of (DIUMPR_DATAFROMCAN_SC == 1) */
#endif

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8  DIUMPR_stEnaPDTC;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
#endif

#endif


/**
 ***************************************************************************************************
 *
 * DIUMPR_Proc - Process of DIUMPR
 *
 *                  This process calculates the general denominator, the ignition counter
 *                  and the individual ratio of all monitored diagnostics
 *                  required by in use monitor performance ratio.
 *                  (DT is regarded as proper input to integrate time!
 *                    "Rasteraufweitung" is not considered here!).
 *
 * !!! DIUMPR_Proc must run in context of central cooperative DSM actor at multicore !!!
 *
 * \param           void
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

void DIUMPR_Proc(void)
{
#if (IUMPR_SY > 0)
    uint   tiDT;                  /* local variable for difference time of time slice             */
    uint   stInhGenDenom;         /* local buffer for inhibit status of general denominator       */
    uint   ctCtlRatInd;           /* loop variable for searching the lowest ratio                 */
    uint   idxGroup;              /* local variable                                               */
    uint   ctDeNom;               /* local variable                                               */
    uint   ctNum;                 /* local variable                                               */
    uint   idxRatio;              /* local variable                                               */
    uint   loopStrt;              /* local variable                                               */
    uint   loopEnd;               /* local variable                                               */
    uint   loopIdx;               /* local variable                                               */
    uint32 stEnaDenom;            /* status for enabling ignition cycle counter and denominator   */
#if (DIUMPR_NUMMSGGRPS > 0)
    uint   idxMsgGrp;             /* local variable                                               */
#endif
#if (DIUMPR_NUMSIGCLB > 0)
    sint32 valSignal;             /* temporary variable for signal value                          */
#endif
#if (DIUMPR_NUMRATCLB > 0)
    uint   ctRatioLoop;           /* loopcounter for ctRatio - needed in loops even with no SIGCLB*/
#endif
#if (DSMBAS_CENSUPPDIUMPR_SC == 1)
    uint numDFC;
#endif

/* Local variables are needed only if IUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
    sint16 tEnv;                  /* variable to store the ambient air temperature                */
    sint16 pEnv;                  /* variable to store the ambient air pressure                   */
    sint16 vVeh;                  /* variable to store the actual vehicle speed                   */
    sint16 rAPP;                  /* variable to store the current accelerator pedal position     */
#endif

    uint16 rTmpRatCalc;           /* temporary variable for calculated ratio                      */

    bool addNumLockCondition;     /* variable to calc. add. lock condition for numerator          */
    bool addNumIncrCondition;     /* variable to calc. add. increment condition for numerator     */
    bool addDenLockCondition;     /* variable to calc. add. lock condition for denominator        */
    bool addDenIncrCondition;     /* variable to calc. add. increment condition for denominator   */

    static uint8  ctCtlRatio;     /* static loop variable for handling each ratio                 */

#if ( (DIUMPR_500MD_SY == 1) || (DIUMPR_DSTTRVLDSNCERST_SC == 1) )
    sint32       actDist;         /* buffer for actual kilometer reading                          */
#endif

#if (DIUMPR_EVAPDEN_SY == 1)
    uint8 stInhEvapDenom;          /* local buffer for inhibit status of evap denominator          */
    bool stEvapDenom;             /* local buffer for release status of evap denominator          */
#endif

#if (DIUMPR_COLDSTARTDEN_SC == 1)
    uint8 stInhCldStrtDenom;       /* local buffer for inhibit status of cold start denominator    */
    bool stCldStrtDenom;          /* local buffer for release status of cold start denominator    */
#endif

#if (DIUMPR_NUMRATCLB > 0)
#if (DIUMPR_NUMSIGCLB > 0)
    uint8 tiContActv;
#endif
#endif

#if ((DIUMPR_NUMRATCLB == 0) && (DIUMPR_NUMRATCFG == 0))
/* if no IUMPR records at all exists some local vaiables are unused; to prevent warnings          */
    PARAM_UNUSED(ctCtlRatInd);
    PARAM_UNUSED(ctDeNom);
    PARAM_UNUSED(loopStrt);
    PARAM_UNUSED(loopEnd);
    PARAM_UNUSED(loopIdx);
    PARAM_UNUSED(rTmpRatCalc);
#if (DIUMPR_NUMMSGGRPS > 0)
    PARAM_UNUSED(idxMsgGrp);
#endif
#endif


    /*--------------------------------------------------------------------------------------------*/
    /* disable further numerator counting if external test activation used                        */
    /*   (no swift test / short test shall be counted for IUMPR)                                  */
    /*--------------------------------------------------------------------------------------------*/
    if ( (DSCHED_GetStFuncTst() != 0u) && ((DIUMPR_stEnaDenom & DIUMPR_ST_FUNCTSTACTV_MSK) == 0uL) )
    {
        /* any active Function Test locks all numerators (until next driving cycle) */
#if (DIUMPR_NUMRATCLB > 0)
        for (loopIdx = 0; loopIdx < DIUMPR_NUMRATCLB; loopIdx++)
        {
            DIUMPR_state[loopIdx] |= DIUMPR_NUMERATOR_INC_LCK_MSK;
        }
#endif
#if (DIUMPR_NUMRATCFG > 0)
        DSM_LCK_START();
        /* DIUMPR_St[] write requires lock,
         * an outer lock is more runtime efficient */
        for (loopIdx = 0; loopIdx < DIUMPR_NUMRATCFG; loopIdx++)
        {
            DIUMPR_St[loopIdx] |= DIUMPR_NUMERATOR_INC_LCK_MSK;
        }
        DSM_LCK_END();
#endif
        /* do lock only once */
        DIUMPR_stEnaDenom |= DIUMPR_ST_FUNCTSTACTV_MSK;
    }



    /* stop process during DSM system state transition {clear, reInit} or
     * if the first calcualtion of mode7 visibility after (Re-)Init is not yet finished
     * unless the post drive phase is reached */
    if ((DSMAUX_stTranGlbJob == DSM_TRAN_IDLE) &&
        (DINH_stMod7VisyCmpl || (DSM_stPostDrive != DSM_PSTDRV_IDLE)))
    {
        /* copy static variable in local buffer */
        stEnaDenom = DIUMPR_stEnaDenom;

        /* get DT of time slice in specific conversion (1 bit = 100ms) */
        tiDT = (uint)DIUMPR_CnvUS2Res((uint32)DT);

        /*******************************************************************************************
         *
         * Description   : Calculate ignition cycle counter.
         *                 =================================
         *                 This functionality delivers the ignition cycle counter.
         *                 The ignition cycle counter will be incremented once a driving cycle if
         *                 no error in the engine speed and start is detected for an applicated time.
         *
         * Remarks       : The overflow of the counter are not intercepted.
         *
         *******************************************************************************************
         */

        /* Get Permission of FID (ignition computation possible) */
        if(DINH_GetFIdSrv7Visibility(FId_DIUMPRIgn.id) > 0u)
        {
            /* if FID is inhibited lock calculate enable condition
               for ignition cycle counter for the rest of the driving cycle */
            stEnaDenom |= (DIUMPR_IGN_MSK | DIUMPR_INHIGN_MSK);
        }

        /* engine start evaluation not finished - evaluation necessary:
           inhibit condition intentionally not regarded - should not stop general denominator ...*/
        if((stEnaDenom & (DIUMPR_STRTEND_MSK)) == 0uL)
        {
            /* Engine Start detected?*/
            if(DSMAUX_stStrtEnd != FALSE)
            {
                /* increment ignition cycle counter only once a driving cycle */
                /* save value in the ram mirror and in the afterrun in the EEPROM */
                /* if ignition cycle counter not incremented in this driving cycle
                   or locked through FID */
                if((stEnaDenom & DIUMPR_IGN_MSK) == 0uL)
                {
                    DIUMPR_ctIgn++; /* The overflow of the counter is not considered */
                    /* lock for the rest of the driving cycle */
                    stEnaDenom |= (DIUMPR_IGN_MSK | DIUMPR_CNTIGN_MSK);
                }
                /* start has been finished and normal engine operation mode has been entered */
                stEnaDenom |= DIUMPR_STRTEND_MSK;
#if (DFES_PDTC_SY > 0)
                /* to show all relevant information for PDTC trigger in one state variable */
                DIUMPR_stEnaPDTC |= (uint8)DIUMPR_STRTEND_MSK;
#endif
            }
        }


#if ((HEVTYP_SY > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
        /* check for fueled engine operation status for generalDenominator calculation of hybrid
         * and additional ignitionCycleCounter of plugIn hybrid */
        if (DSM_GetFuEngOp())
        {
            stEnaDenom |= DIUMPR_ST_FUENGOP_MSK;
        }
        else
        {
            stEnaDenom &= (uint32)~DIUMPR_ST_FUENGOP_MSK;
        }
#endif

#if ((HEVPLINAVL_SC > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
        /* calculate ignitionCycleCounterFueledEngine of plugIn hybrid */
        if(DINH_GetFIdSrv7Visibility(FId_DIUMPRIgnFuEng.id) > 0u)
        {
            /* lock ignitionCycleCounter2 for the rest for DC */
            stEnaDenom |= (DIUMPR_ST_INHIGNFUENG_MSK);
        }

        /*  ignitionCycleCounterFueledEngine is not inhibited and not yet counted */
        if((stEnaDenom & (DIUMPR_ST_INHIGNFUENG_MSK|DIUMPR_ST_CNTIGNFUENG_MSK)) == 0uL)
        {
            if ((stEnaDenom & DIUMPR_ST_FUENGOP_MSK) > 0uL)
            {
                /* increment continuous (uninterrupted) timer [no overflow] */
                DIUMPR_tiFuEngIgn = (uint8) DSM_MinU((uint32)DIUMPR_tiFuEngIgn + (uint32)tiDT,
                                                (uint32)DIUMPR_CNT_8_FUL);
            }
            else
            {
                /* reset counter, interrupted */
                DIUMPR_tiFuEngIgn = 0;
            }

            /* separate evaluation[not in last then clause] allows immediate setting by limit 0 */
            if(DIUMPR_tiFuEngIgn >= DIUMPR_ctGen.tiIgnMin_C)
            {
                DIUMPR_ctIgnFuEng++; /* The overflow of the counter is not considered */
                stEnaDenom |= (DIUMPR_ST_CNTIGNFUENG_MSK);
            }
        }
#endif

        /*******************************************************************************************
         * Description   : Calculate enable condition for general denominator.
         *                 ===================================================
         *                 calculate the enable condition for general denominator only if
         *                 not already done (once a driving cycle), fid not inhibited and
         *                 engine in state normal
         *
         * Remarks       : Calculate enable condition for general denom. only once a driving cycle.
         *******************************************************************************************
         */

        /* Initialize to the state "general denominator is not locked" */
        stInhGenDenom = 0;
        
        /* Get Permission of FIDs */
        if(((DINH_GetFIdSrv7Visibility(FId_DIUMPRGenDenom1.id) > 0u) ||
        
/* Check if IUMPR data is not received from CAN i.e. DIUMPR_DATAFROMCAN_SC == 0 */
#if (DIUMPR_DATAFROMCAN_SC == 0)        
        ((DINH_GetFIdSrv7Visibility(FId_DIUMPRGenDenom2.id) > 0u) &&
          (DINH_GetFIdSrv7Visibility(FId_DIUMPRGenDenom3.id) > 0u)) 
          
/* If IUMPR data is received from CAN i.e. DIUMPR_DATAFROMCAN_SC == 1 */
#else
       /* Detection of edge rising condition for locking of General denominator 
          for the current Dcy*/
        (SrvB_EdgeRising_B(DSM_GetStGenDenomInh(), &DIUMPR_stGenDenomInhOld))       
#endif 
        ) != FALSE) 
        {
            /* lock calculate enable condition for general denominator for the rest of the DC */
            stEnaDenom |= (DIUMPR_DENOM_MSK | DIUMPR_INHGEN_MSK);
            /* store inhibit status for general denominator in local buffer */
            stInhGenDenom = 1;
        }

        /* copy actual inhibit status to measuring point */
        DIUMPR_stFIdGenDenom_mp = (uint8)stInhGenDenom;

        if(
           /* not already done[or inhibited] && engine start finished && postdrive not reached */
           ((stEnaDenom & DIUMPR_DENOM_MSK ) == 0uL) &&
           ((stEnaDenom & DIUMPR_STRTEND_MSK) > 0uL) &&
           ((uint)DSM_stPostDrive == DSM_PSTDRV_IDLE)
          )

/* Check if IUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
        {
           /****************************************************************************************
            * Calculate enable condition for general denominator.
            ****************************************************************************************
            */

            /* general condition
               vehicle is not higher above sea level as an applicable value and
               environment temperature is higher as an applicable value

               caution important hint!!! the air pressure will be smaller when you are getting
               higher so the APSCD_pVal have to be greater than DIUMPR_pMin_C when you will be
               under a determined value of sea level */


            /* get the ambient air temperature */
            tEnv = DSM_GetTEnv();
            if (tEnv >= DIUMPR_ctGen.tEnvMin_C)
            {
                stEnaDenom |= DIUMPR_COND4_MSK;
            }
            else
            {
                stEnaDenom &= (uint32) ~DIUMPR_COND4_MSK;
            }

            /* get the ambient air pressure */
            pEnv = DSM_GetPEnv();
            if (pEnv >= DIUMPR_ctGen.pEnvMin_C)
            {
                stEnaDenom |= DIUMPR_COND5_MSK;
            }
            else
            {
                stEnaDenom &= (uint32) ~DIUMPR_COND5_MSK;
            }

            /* timers only run if ambient air temperature / pressure conditions fulfilled */
            if(
               (stEnaDenom & (DIUMPR_COND4_MSK | DIUMPR_COND5_MSK))
                               == (DIUMPR_COND4_MSK | DIUMPR_COND5_MSK)
              )
            {
                /* get the actual vehicle speed */
                vVeh = DSM_GetVVeh();

                /* condition 1:  operating time (while Engine in Normal state) */
                /* Cumulative time since engine start   is greater than or equal to  600 seconds
                   while
                        elevation of less than 8,000 feet above sea level and
                        ambient temperature of greater than or equal to 20 degrees Fahrenheit; */

                /* condition 1 not fulfilled - evaluation necessary:*/
                if ((stEnaDenom & DIUMPR_COND1_MSK) == 0uL)
                {
                    /* counting only if general conditions (temp, pressure) fulfilled */
                    DIUMPR_tiEngOpCum = (uint16) DSM_MinU((uint32)DIUMPR_tiEngOpCum + (uint32)tiDT,
                                                          (uint32)DIUMPR_CNT_16_FUL);
                    /* operating time counter reaches limit */
                    if(DIUMPR_tiEngOpCum >= DIUMPR_ctGen.tiOpMin_C)
                    {
                        /* set a bit in a status word condition 1 fulfilled */
                        stEnaDenom |= DIUMPR_COND1_MSK;
                    }
                }


                /* condition 2
                   while vehicle speed is greater than an applicable value [25 miles per hour] the
                   accumulated engine running time gets longer as a calibrated value [300 seconds] */

                /* condition 2 not fulfilled - evaluation necessary:*/
                if ((stEnaDenom & DIUMPR_COND2_MSK) == 0uL)
                {
                        /* vehicle speed higher as calibrated value */
                        if(vVeh >= DIUMPR_ctGen.vVehMin_C)
                        {
                            DIUMPR_tiVehSpdCum = (uint16) DSM_MinU((uint32)DIUMPR_tiVehSpdCum + (uint32)tiDT,
                                                                   (uint32)DIUMPR_CNT_16_FUL);
                            /* active higher speed time counter larger as a limit */
                            if(DIUMPR_tiVehSpdCum >= DIUMPR_ctGen.tiVehSpdMin_C)
                            {
                                /* set a bit in a status word */
                                stEnaDenom |= DIUMPR_COND2_MSK;
                        }
                    }
                }

                /* condition 3
                  OBDII idle interpretation: "accelerator pedal released by driver
                                              and vehicle speed less than or equal to one mile per hour" */

                /* condition 3 not fulfilled - evaluation necessary:*/
                if ((stEnaDenom & DIUMPR_COND3_MSK) == 0uL)
                {

                    /* get the current accelerator pedal position */
                    rAPP = DSM_GetRAPP();

                    /* idle is active if vehicle speed is less than 1 mile/hr and pwg is null */
                    if((vVeh <= DIUMPR_ctGen.vVehIdlMax_C) && (rAPP <= DIUMPR_ctGen.rAPPMax_C ))
                    {
                        /* idle is active - accumulate counters */
                        DIUMPR_tiIdl = (uint16) DSM_MinU((uint32)DIUMPR_tiIdl + (uint32)tiDT,
                                                         (uint32)DIUMPR_CNT_16_FUL);
                        /* active idle time reaches limit */
                        if(DIUMPR_tiIdl >= DIUMPR_ctGen.tiIdlMin_C)
                        {
                            /* set a bit in a status word condition 3 fulfilled */
                            stEnaDenom |= DIUMPR_COND3_MSK;
                        }
                    }
                    else
                    {
                        /* feasible idle phase interrupted */
                        DIUMPR_tiIdl = 0;
                    }
                }

/* Same piece of code also present in the #else part of #if(DIUMPR_DATAFROMCAN_SC == 0)
   So care should be taken such that any change here should also be done in the #else part */
#if ((HEVTYP_SY > 0) && (DIUMPR_FUENGOPERTI_SC > 0))

            /* timers only run if ambient air temperature / pressure conditions fulfilled */
                /* additional hybrid condition
                 * cumulative time with FlEngOp */
                if ((stEnaDenom & DIUMPR_ST_FUENGOP_TI_COND_MSK) == 0uL)
                {
                    if ((stEnaDenom & DIUMPR_ST_FUENGOP_MSK) > 0uL)
                    {
                        /* accumulate counter */
                        DIUMPR_tiFuEngOpCum = (uint16) DSM_MinU((uint32)DIUMPR_tiFuEngOpCum + (uint32)tiDT,
                                                         (uint32)DIUMPR_CNT_16_FUL);
                    }

                    /* cumulative fueled engine operation time reaches limit */
                    if(DIUMPR_tiFuEngOpCum >= DIUMPR_ctGen.tiFuEngOpMin_C)
                    {
                        stEnaDenom |= DIUMPR_ST_FUENGOP_TI_COND_MSK;
                    }
                }
#endif

            }
            else
            {
                /* general conditions not fulfilled - reset idle timer */
                DIUMPR_tiIdl = 0;
            }
        }

/* If IUMPR data is received from CAN */
#else
    {

      /* Check if the General denominator condition is satisfied, based on the data through CAN */
            if(SrvB_EdgeRising_B(DSM_GetStGenDenom(), &DIUMPR_stEnaDenomOld))
            {
        /* Set all the bits(enable conditions) needed for General denominator increment */
                stEnaDenom |= DIUMPR_COND1_MSK | DIUMPR_COND2_MSK | DIUMPR_COND3_MSK | DIUMPR_COND4_MSK | DIUMPR_COND5_MSK;

/* Same piece of code also present in the #if part of #if(DIUMPR_DATAFROMCAN_SC == 0)
   So care should be taken such that any change here should also be done in the #if part */
#if ((HEVTYP_SY > 0) && (DIUMPR_FUENGOPERTI_SC > 0))

                /* timers only run if ambient air temperature / pressure conditions fulfilled */
                /* additional hybrid condition cumulative time with FlEngOp */
                if ((stEnaDenom & DIUMPR_ST_FUENGOP_TI_COND_MSK) == 0uL)
                {
                    if ((stEnaDenom & DIUMPR_ST_FUENGOP_MSK) > 0uL)
                    {
                        /* accumulate counter */
                        DIUMPR_tiFuEngOpCum = (uint16) DSM_MinU((uint32)DIUMPR_tiFuEngOpCum + (uint32)tiDT,
                                                         (uint32)DIUMPR_CNT_16_FUL);
                    }

                    /* cumulative fueled engine operation time reaches limit */
                    if(DIUMPR_tiFuEngOpCum >= DIUMPR_ctGen.tiFuEngOpMin_C)
                    {
                        stEnaDenom |= DIUMPR_ST_FUENGOP_TI_COND_MSK;
                    }
                }
#endif
      }

    }

/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif

#if (DFES_PDTC_SY > 0)
        /*******************************************************************************************
         * Description   : Calculate similar condition equivalent for PDTC (driving cycle condition)
         *                 ===================================================
         *                 calculate the condition for PDTC similar conditions only if
         *                 not already done (once a driving cycle), fid not inhibited and
         *                 engine in state normal
         *
         * Remarks       : Calculate enable condition only until reached (or inhibited)
         *******************************************************************************************
         */

        /* Get Permission of FIDs (without general conditions) */
        if( (DINH_GetFIdSrv7Visibility(FId_DIUMPRGenDenom1PDTC.id) > 0u)
        
/* Check If IUMPR data is not received from CAN */
 #if (DIUMPR_DATAFROMCAN_SC == 0)
        || ( (DINH_GetFIdSrv7Visibility(FId_DIUMPRGenDenom2.id) > 0u) &&
             (DINH_GetFIdSrv7Visibility(FId_DIUMPRGenDenom3.id) > 0u) )
#endif
        )
        {
            /* if FID is inhibited */
            DIUMPR_stEnaPDTC |= (uint8)DIUMPR_INHGENPDTC_MSK;
        }
        else
        {
            /* compute conditions for PDTC driving cycle */
            if(
               /* not already done[or inhibited] && engine start finished && postdrive not reached */
               ((DIUMPR_stEnaPDTC & (uint8)DIUMPR_DENOM_MSK ) == 0u) &&
               ((DIUMPR_stEnaPDTC & (uint8)DIUMPR_STRTEND_MSK) > 0u) &&
               ((uint)DSM_stPostDrive == DSM_PSTDRV_IDLE)
              )
            {

/* Check If IUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)

                /* due to different enable condition this variables might be uninitialized
                   dynamic book keeping which values already stored seems too complicated */
                vVeh = DSM_GetVVeh();

                /* condition 1 not fulfilled - evaluation necessary:*/
                if ((DIUMPR_stEnaPDTC & (uint8)DIUMPR_COND1_MSK) == 0u)
                {
                    DIUMPR_tiEngOpCumPDTC = (uint16) DSM_MinU((uint32)DIUMPR_tiEngOpCumPDTC + (uint32)tiDT,
                                                              (uint32)DIUMPR_CNT_16_FUL);
                    /* operating time counter larger as a limit */
                    if(DIUMPR_tiEngOpCumPDTC >= DIUMPR_ctGen.tiOpMin_C)
                    {
                        /* set a bit in a status word */
                        DIUMPR_stEnaPDTC |= (uint8)DIUMPR_COND1_MSK;
                    }
                }

                /* condition 2 not fulfilled - evaluation necessary:*/
                if ((DIUMPR_stEnaPDTC & (uint8)DIUMPR_COND2_MSK) == 0u)
                {
                        /* vehicle speed higher as calibrated value */
                        if(vVeh >= DIUMPR_ctGen.vVehMin_C)
                        {
                            DIUMPR_tiVehSpdCumPDTC = (uint16) DSM_MinU((uint32)DIUMPR_tiVehSpdCumPDTC + (uint32)tiDT,
                                                                       (uint32)DIUMPR_CNT_16_FUL);
                            /* active higher speed time counter larger as a limit */
                            if(DIUMPR_tiVehSpdCumPDTC >= DIUMPR_ctGen.tiVehSpdMin_C)
                            {
                                /* set a bit in a status word */
                                DIUMPR_stEnaPDTC |= (uint8)DIUMPR_COND2_MSK;
                        }
                    }
                }

                /* condition 3 not fulfilled - evaluation necessary:*/
                if ((DIUMPR_stEnaPDTC & (uint8)DIUMPR_COND3_MSK) == 0u)
                {
                    /* get the current accelerator pedal position */
                    rAPP = DSM_GetRAPP();

                    /* idle is active if vehicle speed is less than 1 mile/hr and pwg is null */
                    if((vVeh <= DIUMPR_ctGen.vVehIdlMax_C) && (rAPP <= DIUMPR_ctGen.rAPPMax_C ))
                    {
                        /* idle is active - accumulate counters */
                        DIUMPR_tiIdlPDTC = (uint16) DSM_MinU((uint32)DIUMPR_tiIdlPDTC + (uint32)tiDT,
                                                             (uint32)DIUMPR_CNT_16_FUL);
                        /* active idle time reached limit */
                        if(DIUMPR_tiIdlPDTC >= DIUMPR_ctGen.tiIdlMin_C)
                        {
                            /* set a bit in a status word */
                            DIUMPR_stEnaPDTC |= (uint8)DIUMPR_COND3_MSK;
                        }
                    }
                    else
                    {
                        /* no idle state - reset idle counter (continuous idle time!) */
                        DIUMPR_tiIdlPDTC = 0;
                    }
                }

/* If IUMPR data is received from CAN */
#else
                if(SrvB_EdgeRising_B(DSM_GetStPDTCDrvgCyc(), &DIUMPR_stPDTCDrvgCycOld))
                {
                    DIUMPR_stEnaPDTC |= (uint8)DIUMPR_COND1_MSK | (uint8)DIUMPR_COND2_MSK | (uint8)DIUMPR_COND3_MSK;
                }
/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif

                /* check if similar condition for PDTC driving cycle condition fulfilled */
                if ((DIUMPR_stEnaPDTC & ((uint8)DIUMPR_COND1_MSK | (uint8)DIUMPR_COND2_MSK | (uint8)DIUMPR_COND3_MSK ))
                    == ((uint8)DIUMPR_COND1_MSK | (uint8)DIUMPR_COND2_MSK | (uint8)DIUMPR_COND3_MSK ))
                {
                    /* driving cycle condition met - no further computation necessary */
                    DIUMPR_stEnaPDTC |= (uint8)DIUMPR_DENOM_MSK;
                }
            }

        }


/* endif of (DFES_PDTC_SY > 0) */
#endif

#if ( (DIUMPR_500MD_SY == 1) || (DIUMPR_DSTTRVLDSNCERST_SC == 1) )
    actDist = DSMDur_GetDist();  /* Get the actual distance travelled from DSM configuration*/
#endif

        /*******************************************************************************************
         *
         * Description   : Calculate enable condition for special 500 miles denominator.
         *                 ===================================================
         *                 calculate the enable condition for specific denominator only if
         *                 general denominator not inhibited and distance information valid
         *
         *******************************************************************************************
         */
        /* #defines allow central 500 miles processing without any enabling signal */
#if DIUMPR_500MD_SY == 1

        /* check if current value is valid */
        if (actDist < DSMDUR_CTR_INVLD)
        {
            /* check for initialization of reference value */
            if (DIUMPR_500MDlRef == 0)
            {
                /* set the counter reference values to the actual values + one increment step */
                DIUMPR_500MDlRef = SrvB_Add_S32S32_S32(actDist,(sint32)DIUMPR_ctGen.l500MDInc_C);
            }
            else
            {
                /* if actual value is greater than next limit to increment 500 miles denom. */
                if(actDist >= DIUMPR_500MDlRef)
                {
#if (DIUMPR_NUMSIGCLB > 0)
                    /* increment specific 500 miles counter of relevant records */
                    for(idxRatio = 0; idxRatio < (uint)DIUMPR_NUMSIGCLB; idxRatio++)
                    {
                        /* check Permission of FID only if FID is not unused */
                        /* check if calibration limit for counter not already reached */
                        if ( ((DIUMPR_FID_CA[idxRatio] == DIUMPR_FID_UNUSED) ||
                              (DINH_GetFIdSrv7Visibility(DIUMPR_FID_CA[idxRatio]) == 0u)) &&
                             ( (DIUMPR_st500MD[idxRatio] & DIUMPR_500MD_CTR_MSK) < DIUMPR_ctGen.l500MD_C))
                        {
                            /* increment counter of record specific 500 miles counter */
                            DIUMPR_st500MD[idxRatio]++;
                        }
                    }
#endif
#if (DIUMPR_NUMRATCFG > 0)
                    /* increment specific 500 miles counter of configured records - Variant 2 */
                    for(idxRatio = 0; idxRatio < (uint)DIUMPR_NUMRATCFG; idxRatio++)
                    {
                        /* check Permission of Variant 2 configured FID*/
                        if ( (DINH_GetFIdSrv7Visibility(DIUMPR_idxRID2FID[idxRatio]) == 0u) &&
                             ( (DIUMPR_state500MD[idxRatio] & DIUMPR_500MD_CTR_MSK) < DIUMPR_ctGen.l500MD_C))
                        {
                            /* increment counter of record specific 500 miles counter */
                            DIUMPR_state500MD[idxRatio]++;
                        }
                    }
#endif

                    /* set the counter reference values to the actual values + one increment step */
                    DIUMPR_500MDlRef = SrvB_Add_S32S32_S32(actDist,(sint32)DIUMPR_ctGen.l500MDInc_C);
                }
                else if (SrvB_Add_S32S32_S32(actDist,(sint32)DIUMPR_ctGen.l500MDInc_C) < DIUMPR_500MDlRef)
                {
                    /* this should not happen, kilometer reading manipulated ? */
                    /* set the counter reference values to the actual values + one increment step */
                    DIUMPR_500MDlRef = SrvB_Add_S32S32_S32(actDist,(sint32)DIUMPR_ctGen.l500MDInc_C);
                }
                else
                {
                    /* greetings to MISRA */
                    ;
                }
            }
        }
#endif

        /*******************************************************************************************
         *
         * Description   : Calculate distance travelled since last IUMPR reset
         *                 ===================================================
         *                 Get the distance travelled
         *                 Update the counter for every 10m of distance travelled
         *
         *******************************************************************************************
         */

#if (DIUMPR_DSTTRVLDSNCERST_SC == 1)

        /******************************************************************************************/
        /* Calculation of DIUMPR_dstSnceDIUMPRRst (Driven kilometer since reset of IUMPR counter)*/
        if (actDist < DSMDUR_CTR_INVLD)
        {
            /* check for initialisation of reference value */
            if (DIUMPR_lRef10m < DSMDUR_CTR_INVLD)
            {
                /* if actual value is greater than next limit */
                if(actDist >= DIUMPR_lRef10m)
                {
                    /* set limit to next increment    */
                    DIUMPR_lRef10m = SrvB_Add_S32S32_S32(DIUMPR_lRef10m,10);
                    /* Increment the counter*/
                    DIUMPR_dstSnceDIUMPRRstInt ++;
                }
            }
            else
            {
                /* set the counter reference values to the actual values + one increment step */
                DIUMPR_lRef10m = SrvB_Add_S32S32_S32(actDist,10);
            }
        }
    /* Update the message with the value in the ENVRAM variable */
    DIUMPR_dstSnceDIUMPRRst = DIUMPR_dstSnceDIUMPRRstInt;
#endif


        /*******************************************************************************************
         *
         * Description   : Get status of Evap Denominator.
         *                 ===================================================
         *                 Enable condition of Evap Denominator is calculated in different process.
         *                 To be consistent in this process, copy values of global variables to
         *                 local status.
         *
         *******************************************************************************************
         */
#if (DIUMPR_EVAPDEN_SY == 1)
/* Check If IUMPR data is not received from CAN */
#if(DIUMPR_DATAFROMCAN_SC == 0)
        /* Get service07 visibility information of EvapDenom FId */
        stInhEvapDenom = (uint8)DINH_GetFIdSrv7Visibility(FId_DIUMPREvapMon.id);
#if ((HEVPLINAVL_SC > 0) && (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC > 0))
            if (DIUMPR_cwEvapDenTiPrpSysOff_C == 1u)
            {
                /* merge additional possible inhibit reason */
                stInhEvapDenom |= (uint8)DINH_GetFIdSrv7Visibility(FId_DIUMPREvapMonTiPrpSysOff.id);
            }
#endif

        /* Publish inhibit status in measuring point */
        DIUMPR_stFIdEvapDenom_mp = stInhEvapDenom;

        /* Get release information of Evap Denominator */
        stEvapDenom = DIUMPR_stEvapDen;
/* If IUMPR data is received from CAN */
#else
        stInhEvapDenom = (DIUMPR_stEvapDenCmplInh ? 1u : 0u);
        /* Publish inhibit status in measuring point */
        DIUMPR_stFIdEvapDenom_mp = stInhEvapDenom;

        /* Get release information of Evap Denominator */
        stEvapDenom = DIUMPR_stEvapDenCmpl;
/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif



#endif

        /*******************************************************************************************
         *
         * Description   : Get status of Cold Start Denominator.
         *                 ===================================================
         *                 Enable condition of Cold Start Denominator is calculated in different process.
         *                 To be consistent in this process, copy values of global variables to
         *                 local status.
         *
         *******************************************************************************************
         */
#if (DIUMPR_COLDSTARTDEN_SC == 1)
/* Check If IUMPR data is not received from CAN */
#if(DIUMPR_DATAFROMCAN_SC == 0)

        /* Get service07 visibility information of Cold Start Denom FId */
        stInhCldStrtDenom = (uint8)DINH_GetFIdSrv7Visibility(FId_DIUMPRCldStrtMon.id);

        /* Publish inhibit status in measuring point */
        DIUMPR_stFIdCldStrtDenom_mp = stInhCldStrtDenom;

        /* Get release information of Cold Start Denominator */
        stCldStrtDenom = DIUMPR_stCldStrtDen;
/* If IUMPR data is received from CAN */
#else

        stInhCldStrtDenom = (DIUMPR_stCldStrtDenCmplInh ? 1u : 0u);
        /* Publish inhibit status in measuring point */
        DIUMPR_stFIdCldStrtDenom_mp = stInhCldStrtDenom;

        /* Get release information of ColdStart Denominator */
        stCldStrtDenom = DIUMPR_stCldStrtDenCmpl;
/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif

#endif


        /*******************************************************************************************
         *
         * Description   : Handle enable for calibrated records (DS solution)
         *                 ==================================================
         *                 This functionality delivers the enable condition for calibrated Records.
         *
         * Remarks       :
         *
         *******************************************************************************************
         */

        /* scan all calibrated entries  */
#if (DIUMPR_NUMRATCLB > 0)
        /* two for loop IUMPR records with activation signals then without signal */
#if (DIUMPR_NUMSIGCLB > 0)
        for(ctRatioLoop=0; ctRatioLoop < (uint)DIUMPR_NUMSIGCLB; ctRatioLoop++)
        {
            /* up to now activation condition fulfilled flag for this ratio not yet set */
            if((DIUMPR_state[ctRatioLoop] & DIUMPR_ACTV_CON_MSK) == 0u)
            {
                if(DIUMPR_numSigActv_CA[ctRatioLoop] == DIUMPR_SIG_UNUSED)
                {
                    /* set activation condition fulfilled flag - default */
                    DIUMPR_state[ctRatioLoop] |= DIUMPR_ACTV_CON_MSK;
                }
                else
                {

                   /********************************************************************************
                    * ascertain activation via signal
                    ********************************************************************************
                    */

                    /* get internal value of assigned signals */
                    valSignal = Signals_GetInt(DIUMPR_numSigActv_CA[ctRatioLoop]);

                    /* assigned signal within range */
                    if(
                       /* signal greater than lower limit */
                       (valSignal >= (sint32)DIUMPR_valSigActvMin_CA[ctRatioLoop]) &&

                       /* signal lower than upper limit */
                       (valSignal <= (sint32)DIUMPR_valSigActvMax_CA[ctRatioLoop])
                      )
                    {
                        if ((DIUMPR_stSigActv_CA[ctRatioLoop] & DIUMPR_PHY_ACTV_TYP_ONCE_MSK) > 0u)
                        {
                            /* set activation condition fulfilled flag */
                            DIUMPR_state[ctRatioLoop] |= DIUMPR_ACTV_CON_MSK;
                        }
                        else
                        {
                            /* if continuous activation condition is required */
                            if((DIUMPR_stSigActv_CA[ctRatioLoop] & DIUMPR_PHY_ACTV_TYP_NO_CONT_TI_MSK) == 0u)
                            {
                               /********************************************************************
                                * uninterrupted time longer calibrated limit
                                ********************************************************************
                                */

                                /* Extract only the 5 bit timer from the array */
                                tiContActv = (DIUMPR_tiContActv[ctRatioLoop] & DIUMPR_CNT_5_FUL);

                                if(tiContActv <= DIUMPR_ctGen.tiSigContActv_C )
                                {
                                    /* add elapsed time since last call (without overflow) */
                                    tiContActv = (uint8) DSM_MinU((uint32)tiContActv + tiDT,
                                                                  (uint32) DIUMPR_CNT_5_FUL);

                                    /* Copy back the calculated time without modifying the upper
                                       3 bits */
                                    DIUMPR_tiContActv[ctRatioLoop] =
                                           ((DIUMPR_tiContActv[ctRatioLoop] & (uint8)~(DIUMPR_CNT_5_FUL))
                                          | (tiContActv & DIUMPR_CNT_5_FUL));
                                }

                                /* up to now no first activation flag set for this ratio */
                                if(
                                   !((DIUMPR_state[ctRatioLoop] & DIUMPR_FIRST_ACTV_MSK)
                                   == DIUMPR_FIRST_ACTV_MSK)
                                  )
                                {
                                    if(tiContActv > DIUMPR_ctGen.tiSigContActv_C)
                                    {
                                        /* set first activation flag */
                                        DIUMPR_state[ctRatioLoop] |= DIUMPR_FIRST_ACTV_MSK;
                                    }
                                }
                                /* first activation flag already set for this ratio */
                                else if(
                                        ((DIUMPR_tiContActv[ctRatioLoop] &
                                          DIUMPR_TICONT_FIRSTACTV) == DIUMPR_TICONT_FIRSTACTV)
                                       )
                                {

                                    if(tiContActv > DIUMPR_ctGen.tiSigContActv_C)
                                    {
                                        /* set activation condition fulfilled flag */
                                        DIUMPR_state[ctRatioLoop] |= DIUMPR_ACTV_CON_MSK;
                                    }
                                }
                                else
                                {
                                    /* satisfy MISRA */
                                }
                            } /* End if continuous activation condition is required */


                            /* add elapsed time since last call (without overflow) */
                            DIUMPR_tiSigActv[ctRatioLoop] = (uint8) DSM_MinU((uint32)DIUMPR_tiSigActv[ctRatioLoop] + (uint32)tiDT,
                                                                             (uint32)DIUMPR_CNT_8_FUL);

                            /* uninterrupted time longer than limit */
                            if(DIUMPR_tiSigActv[ctRatioLoop] > DIUMPR_ctGen.tiActrMin_C)
                            {
                                /* set activation condition fulfilled flag */
                                DIUMPR_state[ctRatioLoop] |= DIUMPR_ACTV_CON_MSK;
                            }
                        }
                    }
                    else /* signal not within limits */
                    {
                        /* Continuous activation time is considered only if bit 2 is not set */
                        if((DIUMPR_stSigActv_CA[ctRatioLoop] & DIUMPR_PHY_ACTV_TYP_NO_CONT_TI_MSK) == 0u)
                        {
                            if((DIUMPR_state[ctRatioLoop] & DIUMPR_FIRST_ACTV_MSK) == DIUMPR_FIRST_ACTV_MSK)
                            {
                                /* Reset the time used for continuous signal activity detection. Since
                                   first activity is completed set the condition to activate the
                                   second activation when the signal falls within the activity range */
                                DIUMPR_tiContActv[ctRatioLoop] = DIUMPR_TICONT_FIRSTACTV;
                            }
                            else
                            {
                                /* Reset the time used for continuous signal activity detection. Reset
                                   to zero as the first activation is still not completed  */
                                DIUMPR_tiContActv[ctRatioLoop] = 0;
                            }
                        }
                    }
                } /* valid signal calibrated to consider the physical activity */

            } /* end if up to now active flag not yet set */

        } /* end for loop */
#endif      /* (DIUMPR_NUMSIGCLB > 0) */
        /* IUMPR records without activation signals -> always activated */
#if (DIUMPR_NUMSIGCLB < DIUMPR_NUMRATCLB)
        /* (unnecessarily) repeated during each pass - but code simple and robust */
        for(ctRatioLoop=DIUMPR_NUMSIGCLB; ctRatioLoop < (uint)DIUMPR_NUMRATCLB; ctRatioLoop++)
        {
            /* set activation condition fulfilled flag - unconditionally */
            DIUMPR_state[ctRatioLoop] |= DIUMPR_ACTV_CON_MSK;
        } /* end for loop  (calibrated IUMPR records without activation signal  */
#endif
#endif      /*  (DIUMPR_NUMRATCLB > 0) */

    /***********************************************************************************************
     *
     * Description   : scan all ratios
     *                 ===============
     *
     *
     * Remarks       : Demand of time.
     *
     *                 The increment of the counter should take place within 10 seconds after
     *                 identification of the conditions.
     *                 Each 100ms task three counter will be calculated (except end of range).
     *
     *                 Since only 254 ratios are supported the counter will update within 10 sec.
     *
     ***********************************************************************************************
     */

    /***********************************************************************************************
     * begin scan all calibrated ratios (if existent ...)
     ***********************************************************************************************
     */
#if (DIUMPR_NUMRATCLB > 0)
        /* check for postdrive state - during postdrive ensure, that all ratios scanned */
        if (  ((uint)DSM_stPostDrive != DSM_PSTDRV_END_DIUMPR) )
        {
            /* scan only 3 ratios during normal engine state (not afterrun wrap up)
               3 to ensure 10 sec max. update delay for maximum records (=254)          */
            if(ctCtlRatio < DIUMPR_NUMRATCLB)
            {
                loopStrt = (uint)ctCtlRatio;
                loopEnd  = (uint)DSM_MinU((uint32)loopStrt + (uint32)3u, (uint32)DIUMPR_NUMRATCLB);
                ctCtlRatio = (uint8)loopEnd;
            }
            else
            {
                loopStrt = 0u;
                loopEnd  = 0u;
            }
        }
        else
        {
            /* scan all ratios at the end of the postdrive */
            loopStrt = 0u;
            loopEnd  =  DIUMPR_NUMRATCLB;
        }

        /* scan for all selected calibrated IUMPR records*/
        for (loopIdx = loopStrt; loopIdx < loopEnd ; loopIdx++ )
        {
            if(SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(DIUMPR_Check_CA[loopIdx]))
                                        ,DFC_DISBL_MSK_DFC_UNUSED_POS))
            {
                /* freeze ratio because DFC is static disabled */
                /* DIUMPR_state[] write does not require lock,
                 * there is no need to reevaluate the preceding DIUMPR_state[] condition */
                DIUMPR_state[loopIdx] |= DIUMPR_NUMERATOR_INC_LCK_MSK;
                DIUMPR_state[loopIdx] |= DIUMPR_DENOM_INC_LCK_MSK;
                /* static disabled DFCs are always reevaluated, overhead is accepted
                  otherwise need to change outer if condition */

            }
            else
            {
                /* check if numerator release already released  */
                if( (DIUMPR_state[loopIdx] & DIUMPR_RLS_NUM_MSK) == 0u)
                {
                    /* set numerator complete bit if the DFC calibrated to the record is tested */
                    bool stTested = ((DFC_st[DIUMPR_Check_CA[loopIdx]] & DSM_ST_CHECK_INT_TST_MSK) > 0u);
                    uint8 numCompl = (uint8)(stTested ? DIUMPR_RLS_NUM_MSK : 0u);

                    DIUMPR_state[loopIdx] |= numCompl;
                }
            }

            /****************************************************************************************
            *
            * Description   : Check for additional denominator condition.
            *                 ====================
            *                 It is possible to choose an additional denominator condition for each
            *                 record which has a slot in DIUMPR_stSigActv_CA. Currently the
            *                 following additional denominator conditions are possible:
            *                  - no additional condition
            *                  - physical activity condition
            *                  - 500 mile counter condition
            *                  - Evap Denominator condition
            *                  - Cold Start Denominator condition
            *                 The possible values are alternatives. It is not possible to use more
            *                 than one additional condition for one record. Since it can not be
            *                 prevented to set more than one bit in the calibration parameter,
            *                 the following code fragment will ensure that only one condition will
            *                 be active.
            *                 The order of the following lines of code is responsible which
            *                 condition will win, if more than one is selected. All condition checks
            *                 write to the same local variables and may overwrite an earlier selected
            *                 condition.
            *                 The current order is:
            *                  => PHYSICAL ACTIVITY has lowest priority
            *                  => activated 500 MILE CONDITION overwrites PHYSICAL ACTIVITY
            *                  => activated EVAP CONDITION overwrites 500 MILE CONDITION and
            *                     PHYSICAL ACTIVITY
            *                  => activated COLDSTART CONDITION overwrites EVAP CONDITION,
            *                     500 MILE CONDITION and PHYSICAL ACTIVITY and thus has the
            *                     highest priority.
            *
            * Remarks       : This will be done for each record.
            *
            ****************************************************************************************
            */

            /* initialize additional Numerator and Denominator conditions with neutral values */
            addNumLockCondition = FALSE;
            addNumIncrCondition = TRUE;
            addDenLockCondition = FALSE;
            addDenIncrCondition = TRUE;

            /*
             * initialize with physical activity condition
             * This is the default value for all records even if they do not have any physical
             * activation condition. Records without physical activation condition are marked
             * as active per default earlier in this function.
             */

            /* up to now numerator for this record not incremented in this DCY */
            /* if numerator is incremented already, checks are not required anymore */
            if((DIUMPR_state[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
            {
                /* No additional numerator lock condition required in this case */
                addNumLockCondition = FALSE;
                /* No additional numerator increment condition required in this case */
                addNumIncrCondition = TRUE;
            }

            /* up to now denominator for this record not incremented in this DCY */
            /* if denominator is incremented already, checks are not required anymore */
            if((DIUMPR_state[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
            {
                /* No additional denominator lock condition required in this case */
                addDenLockCondition = FALSE;
                /* Set additional denominator increment condition for physical activity */
                addDenIncrCondition = (bool)
                                      /* physical activity detected ? */
                                      (((DIUMPR_state[loopIdx] & DIUMPR_ACTV_CON_MSK) > 0u) &&
                                      /* general denominator released ? */
                                      ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
            }


/* is 500 mile counter feature activated by system constant */
#if ((DIUMPR_500MD_SY == 1) && (DIUMPR_NUMSIGCLB > 0))

            /* check for specific 500 miles denominator */
            if ((loopIdx < (uint)DIUMPR_NUMSIGCLB) &&
               ((DIUMPR_stSigActv_CA[loopIdx] & DIUMPR_ENABLE_500D_MSK) > 0))
            {
                /* overwrite additional lock and increment conditions for numerator and denominator */

                /* up to now numerator for this record not incremented in this DCY */
                /* if numerator is incremented already, checks are not required anymore */
                if((DIUMPR_state[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0)
                {
                    /* No additional numerator lock condition required in this case */
                    addNumLockCondition = FALSE;
                    /* No additional numerator increment condition required in this case */
                    addNumIncrCondition = TRUE;
                }

                /* up to now denominator for this record not incremented in this DCY */
                /* if denominator is incremented already, checks are not required anymore */
                if((DIUMPR_state[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0)
                {
                    /* No additional denominator lock condition required in this case */
                    addDenLockCondition = FALSE;
                    /* Set additional denominator increment condition for 500 mile counter */
                    addDenIncrCondition = /* distance limit reached and flag for General Denominator increment set */
                                          (DIUMPR_st500MD[loopIdx] >=
                                          (DIUMPR_ctGen.l500MD_C | DIUMPR_500MD_GDINC_MSK));
                }
            }

#endif

/* is Evap Denominator feature activated by system constant */
#if ((DIUMPR_EVAPDEN_SY == 1) && (DIUMPR_NUMSIGCLB > 0))

            /* check for Evap denominator */
            if ((loopIdx < (uint)DIUMPR_NUMSIGCLB) &&
               ((DIUMPR_stSigActv_CA[loopIdx] & DIUMPR_ENABLE_EVAPDEN_MSK) > 0u))
            {
                /* overwrite additional lock and increment conditions for numerator and denominator */

                /* up to now numerator for this record not incremented in this DCY */
                /* if numerator is incremented already, checks are not required anymore */
                if((DIUMPR_state[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
                {
                    /* Set additional numerator lock condition for Evap Denominator */
                    addNumLockCondition = (stInhEvapDenom > 0u);
                                          /* is the fid for Evap Denominator inhibited ? */
                                          
                    /* No additional numerator increment condition required in this case */
                    addNumIncrCondition = TRUE;
                }

                /* up to now denominator for this record not incremented in this DCY */
                /* if denominator is incremented already, checks are not required anymore */
                if((DIUMPR_state[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
                {
                    /* Set additional denominator lock condition for Evap Denominator */
                    addDenLockCondition = (stInhEvapDenom > 0u);
                                          /* fid for Evap Denominator inhibited */
                                          

/* Check if DIUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
                        /* Set additional denominator increment condition for EvapDenominator */
#if ((HEVPLINAVL_SC == 0) || (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC ==0))
                    addDenIncrCondition = (bool)
                                          /* Evap Denominator incremented ? */
                                          ((stEvapDenom) &&
                                          /* general denominator released ? */
                                          ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                    if (DIUMPR_cwEvapDenTiPrpSysOff_C == 0u)
                    {
                        addDenIncrCondition = (bool)
                                              /* Evap Denominator incremented ? */
                                              ((stEvapDenom) &&
                                              /* general denominator released ? */
                                              ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
                    }
                    else
                    {
                        /* special OBD regulation: EvapDenom for plugIn hybrid with time propulsion
                         * system off condition, does not use fueled engine operation condition of
                         * general denominator
                         */
                        addDenIncrCondition = (bool)
                                              /* Evap Denominator incremented ? */
                                              ((stEvapDenom) &&
                                              /* general denominator released ? */
                                              ((stEnaDenom & DIUMPR_COND_WO_FUENGOP_MSK) ==
                                                      DIUMPR_COND_WO_FUENGOP_MSK));

                    }
#endif
/* If DIUMPR data is received from CAN */
#else

                    addDenIncrCondition = (bool)stEvapDenom;  /* Evap Denominator incremented ? */

/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif

                }
            }

#endif

            /* is ColdStart Denominator feature activated by system constant */
#if ((DIUMPR_COLDSTARTDEN_SC == 1) && (DIUMPR_NUMSIGCLB > 0))

                        /* check for ColdStart denominator */
                        if ((loopIdx < (uint)DIUMPR_NUMSIGCLB) &&
                           ((DIUMPR_stSigActv_CA[loopIdx] & DIUMPR_ENABLE_CLDSTRTDEN_MSK) > 0u))
                        {

                            /* overwrite additional lock and increment conditions for numerator and denominator */

/* if EVAPDEN is activated, ColdStart denominator can be switched to Evap denominator by calibration */
#if (DIUMPR_EVAPDEN_SY == 1)

                            /* up to now numerator for this record not incremented in this DCY */
                            /* if numerator is incremented already, checks are not required anymore */
                            if((DIUMPR_state[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
                            {
                                /* Set additional numerator lock condition for ColdStart Denominator */
                                if (DIUMPR_CldStrtDenCldStrtTyp_C == DIUMPR_CLDSTRTDEN_TYP_EOBD)
                                {
                                    addNumLockCondition = (stInhCldStrtDenom > 0u);
                                                          /* is the fid for ColdStart Denominator inhibited ? */
                                                          
                                }
                                else
                                {
                                    addNumLockCondition = (stInhEvapDenom > 0u);
                                                          /* fid for Evap Denominator inhibited */
                                                          
                                }
                                /* No additional numerator increment condition required in this case */
                                addNumIncrCondition = TRUE;
                            }

                            /* up to now denominator for this record not incremented in this DCY */
                            /* if denominator is incremented already, checks are not required anymore */
                            if((DIUMPR_state[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
                            {
                                /* Set additional denominator lock condition for ColdStart Denominator */
                                if (DIUMPR_CldStrtDenCldStrtTyp_C == DIUMPR_CLDSTRTDEN_TYP_EOBD)
                                {
                                    addDenLockCondition = (stInhCldStrtDenom > 0u);
                                                          /* fid for ColdStart Denominator inhibited */
                                                          
#if(DIUMPR_DATAFROMCAN_SC == 0)
                                    /* Set additional denominator increment condition for ColdStartDenominator */
                                    addDenIncrCondition = (bool)
                                                          /* ColdStart Denominator incremented ? */
                                                          ((stCldStrtDenom) &&
                                                          /* general denominator released ? */
                                                          ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                                    /* Set additional denominator increment condition for ColdStartDenominator */
                                    addDenIncrCondition = (bool)stCldStrtDenom; /* ColdStart Denominator incremented ? */
#endif
                                }
                                else
                                {
                                    addDenLockCondition = (stInhEvapDenom > 0u);
                                                          /* fid for Evap Denominator inhibited */
                                                          
/* Check if DIUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
                                    /* Set additional denominator increment condition for EvapDenominator */
#if ((HEVPLINAVL_SC == 0) || (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC == 0))
                                    addDenIncrCondition = (bool)
                                                          /* Evap Denominator incremented ? */
                                                          ((stEvapDenom) &&
                                                          /* general denominator released ? */
                                                          ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                                    if (DIUMPR_cwEvapDenTiPrpSysOff_C == 0u)
                                    {
                                        addDenIncrCondition = (bool)
                                                              /* Evap Denominator incremented ? */
                                                              ((stEvapDenom) &&
                                                              /* general denominator released ? */
                                                              ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
                                    }
                                    else
                                    {
                                        /* special OBD regulation: EvapDenom for plugIn hybrid with time propulsion
                                         * system off condition, does not use fueled engine operation condition of
                                         * general denominator
                                         */
                                        addDenIncrCondition = (bool)
                                                              /* Evap Denominator incremented ? */
                                                              ((stEvapDenom) &&
                                                              /* general denominator released ? */
                                                              ((stEnaDenom & DIUMPR_COND_WO_FUENGOP_MSK) ==
                                                                      DIUMPR_COND_WO_FUENGOP_MSK));

                                    }
#endif
/* If DIUMPR data is received from CAN */
#else

                                    addDenIncrCondition = (bool)stEvapDenom;  /* Evap Denominator incremented ? */

/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif

                                }
                            }

#else

                            /* up to now numerator for this record not incremented in this DCY */
                            /* if numerator is incremented already, checks are not required anymore */
                            if((DIUMPR_state[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0)
                            {
                                /* Set additional numerator lock condition for ColdStart Denominator */
                                addNumLockCondition = (stInhCldStrtDenom > 0u);
                                                      /* is the fid for ColdStart Denominator inhibited ? */
                                                      
                                /* No additional numerator increment condition required in this case */
                                addNumIncrCondition = TRUE;
                            }

                            /* up to now denominator for this record not incremented in this DCY */
                            /* if denominator is incremented already, checks are not required anymore */
                            if((DIUMPR_state[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0)
                            {
                                /* Set additional denominator lock condition for ColdStart Denominator */
                                addDenLockCondition = (stInhCldStrtDenom > 0u);
                                                      /* fid for ColdStart Denominator inhibited */
                                                      
#if(DIUMPR_DATAFROMCAN_SC == 0)
                                    /* Set additional denominator increment condition for ColdStartDenominator */
                                    addDenIncrCondition = (bool)
                                                          /* ColdStart Denominator incremented ? */
                                                          ((stCldStrtDenom) &&
                                                          /* general denominator released ? */
                                                          ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                                    /* Set additional denominator increment condition for ColdStartDenominator */
                                    addDenIncrCondition = (bool)stCldStrtDenom; /* ColdStart Denominator incremented ? */
#endif
                            }
#endif

                        }

#endif

            /****************************************************************************************
            *
            * Description   : Calculate numerator (for calibrated IUMPR records).
            *                 ====================
            *                 Based on the tested flag of the calibrated DFC (and the inhibit-
            *                 state of the calibrated FId) the numerator is computed.
            *
            * Remarks       : This will be calculate for each ratio.
            *
            ****************************************************************************************
            */

            /* up to now numerator for this ratio not incremented for this DC */
            if((DIUMPR_state[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
            {
                if(
                    /* DFC is static disabled */
                    (SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(DIUMPR_Check_CA[loopIdx]))
                      ,DFC_DISBL_MSK_DFC_UNUSED_POS)) ||
                    /* if assigned dfc is unused */
                    (DIUMPR_Check_CA[loopIdx] == DIUMPR_DFC_UNUSED) ||
                    /* fid for general denominator inhibited */
                    (stInhGenDenom > 0u) ||
                    (
                        /* check Permission of FID only if FID is not unused */
                        (DIUMPR_FID_CA[loopIdx] != DIUMPR_FID_UNUSED) &&
                        /* on account of verbal conversion unmask highest nibble */
                        (DINH_GetFIdSrv7Visibility(DIUMPR_FID_CA[loopIdx]) > 0u)
                    ) ||
                    /* additional lock condition for numerator */
                    addNumLockCondition
                  )
                {
                    /* lock increment of numerator for this ratio for the rest for DC */
                    DIUMPR_state[loopIdx] |= DIUMPR_NUMERATOR_INC_LCK_MSK;
                }
                else if (
                    /* if the assigned dfc is tested during the current DCY including
                     * the belonging preceding key-on cycles */
                    ((DIUMPR_state[loopIdx] & DIUMPR_RLS_NUM_MSK) > 0u)  &&
                    /* if motor start is finished */
                    ((stEnaDenom & DIUMPR_STRTEND_MSK) > 0uL) &&
                    /* additional increment condition for numerator */
                    addNumIncrCondition
                  )
                {
                    {
                        /* numerator counter for this ratio is full */
                        if(DIUMPR_ctNum[loopIdx] == DIUMPR_RAT_MAX_VAL)
                        {
                            DSM_LCK_START();
                            /* each IUMPR ratio is one logical unit (numerator+denominator)
                             * and the reduce of ratio fraction must be consistent */
                            /* divide DIUMPR_ctNum by factor 2 */
                            DIUMPR_ctNum[loopIdx] >>= DIUMPR_SHFT;
                            /* divide DIUMPR_ctDenom by factor 2 */
                            DIUMPR_ctDenom[loopIdx] >>= DIUMPR_SHFT;
                            DSM_LCK_END();
                        }

                        /* increment numerator for this ratio */
                        DIUMPR_ctNum[loopIdx]++;

                        /* lock increment of numerator for this ratio for the rest for DC */
                        DIUMPR_state[loopIdx] |= (uint8)(DIUMPR_NUMERATOR_INC_LCK_MSK
                                                   | DIUMPR_NUM_COUNTED_MSK);
                    }
                }
                else
                {
                    /* satisfy MISRA */
                }
            }

            /****************************************************************************************
            *
            * Description   : Calculate denominator (for calibrated IUMPR records).
            *                 ======================
            *                 This functionality delivers
            *                 the denominator
            *
            * Remarks       : This will be calculate for each ratio.
            *
            ****************************************************************************************
            */

            /* up to now flag not set for this ratio */
            if((DIUMPR_state[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
            {
                /* fid inhibited */
                if(
                    /* DFC is static disabled */
                    (SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(DIUMPR_Check_CA[loopIdx]))
                      ,DFC_DISBL_MSK_DFC_UNUSED_POS)) ||
					/* if assigned DFC is unused */
                    (DIUMPR_Check_CA[loopIdx] == DIUMPR_DFC_UNUSED) ||
                    /* fid for general denominator inhibited */
                    (stInhGenDenom > 0u) ||
                    (
                        /* check Permission of FID only if FID is not unused */
                        (DIUMPR_FID_CA[loopIdx] != DIUMPR_FID_UNUSED)&&
                        /* on account of verbal conversion unmask highest nibble */
                        (DINH_GetFIdSrv7Visibility(DIUMPR_FID_CA[loopIdx])> 0u)
                    ) ||
                    /* additional lock condition for denominator */
                    addDenLockCondition
                  )
                {
                    /* lock increment of denominator for this ratio for the rest for DC */
                    DIUMPR_state[loopIdx] |= DIUMPR_DENOM_INC_LCK_MSK;
                    /* could be done with numerator - but else path */
                }
                else if(
                    /* Conditions for incrementing the denominator. Since currently no
                     * common parts exist, all conditions are included in the addIncrCondition
                     * flag which is computed earlier in this code.
                     */
                    addDenIncrCondition
                  )
                {
                    {
                        /* denominator counter for this ratio is full */
                        if(DIUMPR_ctDenom[loopIdx] == DIUMPR_RAT_MAX_VAL)
                        {
                            DSM_LCK_START();
                            /* each IUMPR ratio is one logical unit (numerator+denominator)
                             * and the reduce of ratio fraction must be consistent */
                            /* divide DIUMPR_ctNum by factor 2 */
                            DIUMPR_ctNum[loopIdx] >>= DIUMPR_SHFT;
                            /* divide DIUMPR_ctDenom by factor 2 */
                            DIUMPR_ctDenom[loopIdx] >>= DIUMPR_SHFT;
                            DSM_LCK_END();
                        }

                        /* increment denominator for this ratio */
                        DIUMPR_ctDenom[loopIdx]++;

                        /* lock increment of denominator for this ratio for the rest for DC */
                        DIUMPR_state[loopIdx] |= (uint8)(DIUMPR_DENOM_INC_LCK_MSK |
                                                 DIUMPR_DENOM_COUNTED_MSK);
                    }

#if ((DIUMPR_500MD_SY == 1) && (DIUMPR_NUMSIGCLB > 0))
                    /* reset status of 500 miles denominator */
                    if (loopIdx < (uint)DIUMPR_NUMSIGCLB)
                    {
                        DIUMPR_st500MD[loopIdx] = 0;
                    }
#endif
                }
                else
                {
                    /* satisfy MISRA */
                }
            }
        } /* end scan all calibrated ratios */
#endif          /* (DIUMPR_NUMRATCLB > 0) */

        /*******************************************************************************************
         * begin scan all configured ratios  (if existent...)
         *******************************************************************************************
         */
#if (DIUMPR_NUMRATCFG > 0)

        if (    /* check for postdrive state */
                ((uint)DSM_stPostDrive != DSM_PSTDRV_END_DIUMPR) )
        {
            /* scan only 3 ratios during normal engine state (not afterrun wrap up)
               3 to ensure 10 sec max. update delay for maximum records (=254)          */

            /* in mixed systems (calibrated and configured IUMPR records) during one invocation
               of DIUMPR_Proc up to 6 records could be treated, since the marker ctCtlRatio gets
               immediately gets updated (end of calibrated + start of configured).
               By reverting the scanning of the calibrated and configured records this could be
               avoided. Since mixed systems are not expected the code similarity is considered
               as more important (ClearCase merge option).  */
            if(
#if (DIUMPR_NUMRATCLB > 0)
                 (ctCtlRatio >= DIUMPR_NUMRATCLB) &&     /* avoid warning if DIUMPR_NUMRATCLB==0 */
#endif
                 (ctCtlRatio < (DIUMPR_NUMRATCLB + DIUMPR_NUMRATCFG))  )
            {
                loopStrt = (uint)(ctCtlRatio - DIUMPR_NUMRATCLB);
                loopEnd  = (uint)DSM_MinU((uint32)loopStrt + (uint32)3u, (uint32)DIUMPR_NUMRATCFG);
                ctCtlRatio = (uint8)(loopEnd + DIUMPR_NUMRATCLB);
            }
            else
            {
                /* currently regarded  ratio not a configured one - passed */
                loopStrt = 0u;
                loopEnd  = 0u;
            }
        }
        else
        {
            /* scan all ratios at the end of the postdrive */
            loopStrt = 0u;
            loopEnd  = (uint)DIUMPR_NUMRATCFG;
        }

        for (loopIdx = loopStrt; loopIdx < loopEnd ; loopIdx++ )
        {
            /* check if observed DFC is static disabled */
            if(SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(DIUMPR_GetDIUMPR_DFC(loopIdx)))
                            ,DFC_DISBL_MSK_DFC_UNUSED_POS))
            {
                /* freeze ratio because DFC is static disabled */
                DSM_LCK_START();
                /* DIUMPR_St[] write requires lock,
                 * there is no need to reevaluate the preceding DIUMPR_St[] condition */
                DIUMPR_St[loopIdx] |= DIUMPR_NUMERATOR_INC_LCK_MSK;
                DIUMPR_St[loopIdx] |= DIUMPR_DENOM_INC_LCK_MSK;
                /* static disabled DFCs are always reevaluated, overhead is accepted
                otherwise need to change outer if condition */
                DSM_LCK_END();
            }
            else
            {
                /* check if numerator release controlled by cycle flag, or already released  */
                if( ((DIUMPR_St[loopIdx] & DIUMPR_RLS_NUM_MSK) == 0u) &&
                    ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_RLS_NUM_BY_API_MSK) == 0u))
                {
                    /* release numerator dependent on tested flag of assigned DFC */
                    if ((DFC_st[DIUMPR_GetDIUMPR_DFC(loopIdx)] & DSM_ST_CHECK_INT_TST_MSK) > 0u)
                    {
                        /* set numerator release bit record status */
                        DSM_LCK_START();
                        /* DIUMPR_St[] write requires lock,
                         * there is no need to reevaluate the preceding DIUMPR_St[] condition */
                        DIUMPR_St[loopIdx] |= DIUMPR_RLS_NUM_MSK;
                        DSM_LCK_END();
                    }
                    else
                    {}
                }
            }

            /* check if denominator lock controlled by Mode7Visibility of FID, or already locked  */
            if((DIUMPR_St[loopIdx] & DIUMPR_LCK_DENOM_MSK) == 0u)
            {
                /* lock denominator dependent on Mode 7 Visibility of assigned FID */
                if (DINH_GetFIdSrv7Visibility(DIUMPR_idxRID2FID[loopIdx]) != 0u)
                {
                    /* lock denominator for mode 7 visible error */
                    DSM_LCK_START();
                    /* DIUMPR_St[] write requires lock,
                     * there is no need to reevaluate the preceding DIUMPR_St[] condition */
                    DIUMPR_St[loopIdx] |= DIUMPR_LCK_DENOM_MSK;
                    DSM_LCK_END();
                }
            }

            /****************************************************************************************
            *
            * Description   : Check for additional denominator conditions.
            *                 ====================
            *                 It is possible to choose multiple additional denominator condition for each
            *                 record currently the following additional denominator conditions
            *                 are possible:
            *                  [- no additional condition]
            *                  - physical activity condition (immediate release by API call)
            *                  - 500 Miles Denominator condition
            *                  - Evap Denominator condition
            *                  - ColdStart Denominator condition
            *
            *                 logical evaluation
            *                 addNumLockCondition, addDenLockCondition init with FALSE
            *                 add each LockCondition by logical OR
            *
            *                 addNumIncrCondition, addDenIncrCondition init with TRUE
            *                 add each IncrCondition by logical AND
            *
            *
            * Remarks       : This will be done for each record.
            *
            ****************************************************************************************
            */

            /* initialize additional Numerator and Denominator conditions with neutral values */
            addNumLockCondition = FALSE;
            addNumIncrCondition = TRUE;
            addDenLockCondition = FALSE;
            addDenIncrCondition = TRUE;

            /* since no additional condition and physical activity condition (immediate release by
             * API call) require the same values (for legacy reasons), these values are set by
             * default. */

            /* up to now numerator for this record not incremented in this DCY */
            /* if numerator is incremented already, checks are not required anymore */
            if((DIUMPR_St[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
            {
                /* No additional numerator lock condition required in this case */
                /* No additional numerator increment condition required in this case */
            }

            /* up to now denominator for this record not incremented in this DCY */
            /* if denominator is incremented already, checks are not required anymore */
            if((DIUMPR_St[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
            {
                /* No additional denominator lock condition required in this case */
                /* Set additional denominator increment condition for physical activity */
                addDenIncrCondition = addDenIncrCondition && (bool)
                                      /* physical activity detected ? */
                                      (((DIUMPR_St[loopIdx] & DIUMPR_ACTV_CON_MSK) > 0u));

                /* consider general denominator only if physical exclusive release is not selected */
                if ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_RLS_PHY_EXCL_MSK) == 0u)
                {
#if (DIUMPR_EVAPDEN_SY == 0) && (DIUMPR_COLDSTARTDEN_SC == 0) && (DIUMPR_500MD_SY == 0)
                                          /* general denominator released ? */
                    addDenIncrCondition = addDenIncrCondition && (bool)((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK);
#else
                    /* EvapDenom, CldStrtDenom have their own evaluation of GeneralDenominator conditions applied later */
                    if (  ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_CFG_ENABLE_EVAPDEN_MSK) == 0u)
                        &&(((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_CFG_ENABLE_CLDSTRTDEN_MSK) == 0u))
                    &&(((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_CFG_ENABLE_500MD_MSK) == 0u))
                        )
                    {
                        /* usual GeneralDenominator evaluation */
                        addDenIncrCondition = addDenIncrCondition && (bool)((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK);
                    }
#endif
                }
            }

            /* consider Evap / ColdStart denominator only if physical exclusive release is not active */
            if ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_RLS_PHY_EXCL_MSK) == 0u)
            {
#if ((DIUMPR_500MD_SY == 1) && (DIUMPR_NUMRATCFG > 0))

            /* check for specific 500 miles denominator */
            if ((loopIdx < (uint)DIUMPR_NUMRATCFG) &&
               ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_CFG_ENABLE_500MD_MSK) > 0u))
            {
                /* overwrite additional lock and increment conditions for numerator and denominator */
                /* up to now numerator for this record not incremented in this DCY */
                /* if numerator is incremented already, checks are not required anymore */
                if((DIUMPR_St[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
                {
                    /* No additional numerator lock condition required in this case */

                    /* No additional numerator increment condition required in this case */
                }

                /* up to now denominator for this record not incremented in this DCY */
                /* if denominator is incremented already, checks are not required anymore */
                if((DIUMPR_St[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
                {
                    /* No additional denominator lock condition required in this case */

                    /* Set additional denominator increment condition for 500 mile counter */
                    addDenIncrCondition = addDenIncrCondition &&/* distance limit reached and flag for General Denominator increment set */
                                          (DIUMPR_state500MD[loopIdx] >=
                                          (DIUMPR_ctGen.l500MD_C | DIUMPR_500MD_GDINC_MSK));
                }
            }
#endif
/* is Evap Denominator feature activated by system constant */
#if (DIUMPR_EVAPDEN_SY == 1)

                /* check for Evap denominator */
                if ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_CFG_ENABLE_EVAPDEN_MSK) > 0u)
                {

                    /* up to now numerator for this record not incremented in this DCY */
                    /* if numerator is incremented already, checks are not required anymore */
                    if((DIUMPR_St[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
                    {
                        /* Set additional numerator lock condition for Evap Denominator */
                        addNumLockCondition = addNumLockCondition || 
                                              /* is the fid for Evap Denominator inhibited ? */
                                              (stInhEvapDenom > 0u);
                        /* No additional numerator increment condition required in this case */
                    }

                    /* up to now denominator for this record not incremented in this DCY */
                    /* if denominator is incremented already, checks are not required anymore */
                    if((DIUMPR_St[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
                    {
                        /* Set additional denominator lock condition for Evap Denominator */
                        addDenLockCondition = addDenLockCondition || 
                                              /* fid for Evap Denominator inhibited */
                                              (stInhEvapDenom > 0u);
/* Check if DIUMPR data is not received from CAN */
#if(DIUMPR_DATAFROMCAN_SC == 0)
                        /* Set additional denominator increment condition for EvapDenominator */
#if ((HEVPLINAVL_SC == 0) || (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC == 0))
                        addDenIncrCondition = addDenIncrCondition && (bool)
                                              /* Evap Denominator incremented ? */
                                              ((stEvapDenom) &&
                                              /* general denominator released ? */
                                              ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                        if (DIUMPR_cwEvapDenTiPrpSysOff_C == 0u)
                        {
                            addDenIncrCondition = addDenIncrCondition && (bool)
                                                  /* Evap Denominator incremented ? */
                                                  ((stEvapDenom) &&
                                                  /* general denominator released ? */
                                                  ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
                        }
                        else
                        {
                            /* special OBD regulation: EvapDenom for plugIn hybrid with time propulsion
                             * system off condition, does not use fueled engine operation condition of
                             * general denominator
                             */
                            addDenIncrCondition = addDenIncrCondition && (bool)
                                                  /* Evap Denominator incremented ? */
                                                  ((stEvapDenom) &&
                                                  /* general denominator released ? */
                                                  ((stEnaDenom & DIUMPR_COND_WO_FUENGOP_MSK) ==
                                                          DIUMPR_COND_WO_FUENGOP_MSK));

                        }
#endif
/* If DIUMPR data is received from CAN */
#else

                    addDenIncrCondition = addDenIncrCondition && (bool)stEvapDenom;  /* Evap Denominator incremented ? */

/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif
                    }
                }

#endif

    /* is ColdStart Denominator feature activated by system constant */
#if (DIUMPR_COLDSTARTDEN_SC == 1)

                /* check for ColdStart denominator */
                if ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_CFG_ENABLE_CLDSTRTDEN_MSK) > 0u)
                {

/* if EVAPDEN is activated, ColdStart denominator can be switched to Evap denominator by calibration */
#if (DIUMPR_EVAPDEN_SY == 1)

                    /* up to now numerator for this record not incremented in this DCY */
                    /* if numerator is incremented already, checks are not required anymore */
                    if((DIUMPR_St[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
                    {
                        /* Set additional numerator lock condition for ColdStart Denominator */
                        if (DIUMPR_CldStrtDenCldStrtTyp_C == DIUMPR_CLDSTRTDEN_TYP_EOBD)
                        {
                            addNumLockCondition = addNumLockCondition || 
                                                  /* is the fid for ColdStart Denominator inhibited ? */
                                                  (stInhCldStrtDenom > 0u);
                        }
                        else
                        {
                            addNumLockCondition = addNumLockCondition || 
                                                  /* fid for Evap Denominator inhibited */
                                                  (stInhEvapDenom > 0u);
                        }
                        /* No additional numerator increment condition required in this case */
                    }

                    /* up to now denominator for this record not incremented in this DCY */
                    /* if denominator is incremented already, checks are not required anymore */
                    if((DIUMPR_St[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
                    {
                        /* Set additional denominator lock condition for ColdStart Denominator */
                        if (DIUMPR_CldStrtDenCldStrtTyp_C == DIUMPR_CLDSTRTDEN_TYP_EOBD)
                        {
                            addDenLockCondition = addDenLockCondition || 
                                                  /* fid for ColdStart Denominator inhibited */
                                                  (stInhCldStrtDenom > 0u);
#if(DIUMPR_DATAFROMCAN_SC == 0)
                            /* Set additional denominator increment condition for ColdStartDenominator */
                            addDenIncrCondition = addDenIncrCondition && (bool)
                                                  /* ColdStart Denominator incremented ? */
                                                  ((stCldStrtDenom) &&
                                                  /* general denominator released ? */
                                                  ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                            /* Set additional denominator increment condition for ColdStartDenominator */
                            addDenIncrCondition = addDenIncrCondition && (bool)stCldStrtDenom; /* ColdStart Denominator incremented ? */
#endif
                        }
                        else
                        {
                            addDenLockCondition = addDenLockCondition || 
                                                  /* fid for Evap Denominator inhibited */
                                                  (stInhEvapDenom > 0u);
/* Check if DIUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
                            /* Set additional denominator increment condition for EvapDenominator */
#if ((HEVPLINAVL_SC == 0) || (DIUMPR_EVAPDENOMTIPRPSYSOFF_SC == 0))
                            addDenIncrCondition = addDenIncrCondition && (bool)
                                                  /* Evap Denominator incremented ? */
                                                  ((stEvapDenom) &&
                                                  /* general denominator released ? */
                                                  ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                            if (DIUMPR_cwEvapDenTiPrpSysOff_C == 0u)
                            {
                                addDenIncrCondition = addDenIncrCondition && (bool)
                                                      /* Evap Denominator incremented ? */
                                                      ((stEvapDenom) &&
                                                      /* general denominator released ? */
                                                      ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
                            }
                            else
                            {
                                /* special OBD regulation: EvapDenom for plugIn hybrid with time propulsion
                                 * system off condition, does not use fueled engine operation condition of
                                 * general denominator
                                 */
                                addDenIncrCondition = addDenIncrCondition && (bool)
                                                      /* Evap Denominator incremented ? */
                                                      ((stEvapDenom) &&
                                                      /* general denominator released ? */
                                                      ((stEnaDenom & DIUMPR_COND_WO_FUENGOP_MSK) ==
                                                              DIUMPR_COND_WO_FUENGOP_MSK));

                            }
#endif
/* If DIUMPR data is received from CAN */
#else

                            addDenIncrCondition = addDenIncrCondition && (bool)stEvapDenom;  /* Evap Denominator incremented ? */

/* endif of (DIUMPR_DATAFROMCAN_SC == 0) */
#endif
                        }
                    }

#else

                    /* up to now numerator for this record not incremented in this DCY */
                    /* if numerator is incremented already, checks are not required anymore */
                    if((DIUMPR_St[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0)
                    {
                        /* Set additional numerator lock condition for ColdStart Denominator */
                        addNumLockCondition = addNumLockCondition || 
                                              /* is the fid for ColdStart Denominator inhibited ? */
                                              (stInhCldStrtDenom > 0u);
                        /* No additional numerator increment condition required in this case */
                    }

                    /* up to now denominator for this record not incremented in this DCY */
                    /* if denominator is incremented already, checks are not required anymore */
                    if((DIUMPR_St[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0)
                    {
                        /* Set additional denominator lock condition for ColdStart Denominator */
                        addDenLockCondition = addDenLockCondition || 
                                              /* fid for ColdStart Denominator inhibited */
                                              (stInhCldStrtDenom > 0u);
#if(DIUMPR_DATAFROMCAN_SC == 0)
                                    /* Set additional denominator increment condition for ColdStartDenominator */
                                    addDenIncrCondition = addDenIncrCondition && (bool)
                                                          /* ColdStart Denominator incremented ? */
                                                          ((stCldStrtDenom) &&
                                                          /* general denominator released ? */
                                                          ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK));
#else
                                    /* Set additional denominator increment condition for ColdStartDenominator */
                                    addDenIncrCondition = addDenIncrCondition && (bool)stCldStrtDenom; /* ColdStart Denominator incremented ? */
#endif
                    }

#endif

                }

#endif
            }

            /***************************************************************************************
             *
             * Description   : Calculate numerator for configured ratios
             ***************************************************************************************
             */

            /* up to now numerator for this ratio not incremented for this DC */
            if((DIUMPR_St[loopIdx] & DIUMPR_NUMERATOR_INC_LCK_MSK) == 0u)
            {
                if(
                    /* fid for general denominator inhibited */
                    ( (stInhGenDenom > 0u) &&
                        /* consider inhibits of general denominator only
                         * if physical exclusive release is not active */
                        ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_RLS_PHY_EXCL_MSK) == 0u)) ||
                    /* denominator locked */
                    ((DIUMPR_St[loopIdx] & DIUMPR_LCK_DENOM_MSK) > 0u) ||
                    /* additional lock condition for numerator */
                    addNumLockCondition
                  )
                {
                    /* lock increment of numerator for this ratio for the rest for DC */
                    DSM_LCK_START();
                    /* DIUMPR_St[] write requires lock,
                     * there is no need to reevaluate the preceding DIUMPR_St[] condition */
                    DIUMPR_St[loopIdx] |= DIUMPR_NUMERATOR_INC_LCK_MSK;
                    DSM_LCK_END();
                }
                /*  else if the numerator is released and motor start finished */
                else if (
                         /* numerator released in the current DCY including
                          * the belonging preceding key-on cycles */
                         ((DIUMPR_St[loopIdx] & DIUMPR_RLS_NUM_MSK) > 0u)  &&
                         /* engine start detected ? */
                         ((stEnaDenom & DIUMPR_STRTEND_MSK) > 0uL) &&
                         /* additional increment condition for numerator */
                         addNumIncrCondition
                        )
                {
                    {
                        /* numerator counter for this ratio is full */
                        if(DIUMPR_Num[loopIdx] == DIUMPR_RAT_MAX_VAL)
                        {
                            DSM_LCK_START();
                            /* each IUMPR ratio is one logical unit (numerator+denominator)
                             * and the reduce of ratio fraction must be consistent */
                            /* divide DIUMPR_Num by factor 2 */
                            DIUMPR_Num[loopIdx] >>= DIUMPR_SHFT;
                            /* divide DIUMPR_Den by factor 2 */
                            DIUMPR_Den[loopIdx] >>= DIUMPR_SHFT;
                            DSM_LCK_END();
                        }

                        /* increment numerator for this ratio */
                        DIUMPR_Num[loopIdx]++;

                        /* lock increment of numerator for this ratio for the rest for DC */
                        DSM_LCK_START();
                        /* DIUMPR_St[] write requires lock,
                         * there is no need to reevaluate the preceding DIUMPR_St[] condition */
                        DIUMPR_St[loopIdx] |= (uint8)(DIUMPR_NUMERATOR_INC_LCK_MSK | DIUMPR_NUM_COUNTED_MSK);
                        DSM_LCK_END();
                    }
                }
                else
                {
                    /* satisfy MISRA */
                }
            }


            /***************************************************************************************
             *
             * Description   : Calculate denominator for configured ratios
             *
             ***************************************************************************************
             */


            /* up to now flag not set for this ratio */
            if((DIUMPR_St[loopIdx] & DIUMPR_DENOM_INC_LCK_MSK) == 0u)
            {
                if(
                    /* fid for general denominator inhibited */
                    ( (stInhGenDenom > 0u) &&
                        /* consider inhibits of general denominator only
                         * if physical exclusive release is not active */
                        ((DIUMPR_GetDIUMPR_Ctl(loopIdx) & DIUMPR_RLS_PHY_EXCL_MSK) == 0u)) ||
                    /* denominator locked */
                    ((DIUMPR_St[loopIdx] & DIUMPR_LCK_DENOM_MSK) > 0u) ||
                    /* additional lock condition for denominator */
                    addDenLockCondition
                  )
                {
                    /* lock increment of denominator for this ratio for the rest for DC */
                    DSM_LCK_START();
                    /* DIUMPR_St[] write requires lock,
                     * there is no need to reevaluate the preceding DIUMPR_St[] condition */
                    DIUMPR_St[loopIdx] |= DIUMPR_DENOM_INC_LCK_MSK;
                    DSM_LCK_END();
                }
                else if(
                        /* Conditions for incrementing the denominator. Since currently no
                         * common parts exist, all conditions are included in the addIncrCondition
                         * flag which is computed earlier in this code.
                         */
                        addDenIncrCondition
                       )
                {
                    {
                        /* denominator counter for this ratio is full */
                        if(DIUMPR_Den[loopIdx] == DIUMPR_RAT_MAX_VAL)
                        {
                            DSM_LCK_START();
                            /* each IUMPR ratio is one logical unit (numerator+denominator)
                             * and the reduce of ratio fraction must be consistent */
                            /* divide DIUMPR_Num by factor 2 */
                            DIUMPR_Num[loopIdx] >>= DIUMPR_SHFT;
                            /* divide DIUMPR_Den by factor 2 */
                            DIUMPR_Den[loopIdx] >>= DIUMPR_SHFT;
                            DSM_LCK_END();
                        }

                        /* increment denominator for this ratio */
                        DIUMPR_Den[loopIdx]++;

                        /* lock increment of denominator for this ratio for the rest for DC */
                        DSM_LCK_START();
                        /* DIUMPR_St[] write requires lock,
                         * there is no need to reevaluate the preceding DIUMPR_St[] condition */
                        DIUMPR_St[loopIdx] |= (uint8)(DIUMPR_DENOM_INC_LCK_MSK | DIUMPR_DENOM_COUNTED_MSK);
                        DSM_LCK_END();
                    }
#if ((DIUMPR_500MD_SY == 1) && (DIUMPR_NUMRATCFG > 0))
                    /* reset status of 500 miles denominator */
                    if (loopIdx < (uint)DIUMPR_NUMRATCFG)
                    {
                        DIUMPR_state500MD[loopIdx] = 0;
                    }
#endif
                }
                else
                {
                    /* satisfy MISRA */
                }
            }
        }
#endif          /* (DIUMPR_NUMRATCFG > 0) */

        /*******************************************************************************************
         *
         * Description   : Calculate general denominator.
         *                 ==============================
         *                 This functionality delivers the general denominator.
         *
         * Remarks       : The Denominator will be calculated for all ratios together.
         *                 The overflow of the counter are not intercepted.
         *
         *******************************************************************************************
         */

        /* all condition are fulfilled */
        if(
           ((stEnaDenom & DIUMPR_DENOM_MSK) != DIUMPR_DENOM_MSK) &&         /* not yet enable */
           ((stEnaDenom & DIUMPR_COND_MSK) == DIUMPR_COND_MSK)  /* all condition are fulfilled */
          )
        {
            /* increment general denominator only once a driving cycle -> DIUMPR_CNTGEN_MSK    */
            /* save value in the ram mirror and in the afterrun in the EEPROM */
            DIUMPR_ctGenDenom++; /* The overflow of the counter is not intercepted */

#if ((DIUMPR_500MD_SY == 1) && (DIUMPR_NUMSIGCLB > 0))
            /* set marker for general denominator increment in all 500 miles denominator status */
            for(idxRatio = 0; idxRatio < (uint)DIUMPR_NUMSIGCLB; idxRatio++)
            {
                /* check Permission of FID only if FID is not unused */
                /* check if calibration limit for counter not already reached */
                if ( (DIUMPR_FID_CA[idxRatio] == DIUMPR_FID_UNUSED) ||
                     (DINH_GetFIdSrv7Visibility(DIUMPR_FID_CA[idxRatio]) == 0u) )
                {
                    /* set marker for general denominator increment */
                    DIUMPR_st500MD[idxRatio] |= DIUMPR_500MD_GDINC_MSK;
                }
            }
#endif
#if ((DIUMPR_500MD_SY == 1) && (DIUMPR_NUMRATCFG > 0))
            /* set marker for general denominator increment in all 500 miles denominator status */
            for(idxRatio = 0; idxRatio < (uint)DIUMPR_NUMRATCFG; idxRatio++)
            {
                /* check Permission of FID */
                if (DINH_GetFIdSrv7Visibility(DIUMPR_idxRID2FID[idxRatio]) == 0u)
                {
                    /* set marker for general denominator increment */
                    DIUMPR_state500MD[idxRatio] |= DIUMPR_500MD_GDINC_MSK;
                }
            }
#endif

            /* lock for the rest of the driving cycle */
            stEnaDenom |= (DIUMPR_DENOM_MSK | DIUMPR_CNTGEN_MSK);
        }


       /********************************************************************************************
        * handle scheduling all ratios
        ********************************************************************************************
        */

        /* increment ratio counter done at scan loop determination      */
        /* limit to record range here (common for both kind of records) */
        if (ctCtlRatio >=  (DIUMPR_NUMRATCLB + DIUMPR_NUMRATCFG))
        {
            ctCtlRatio = 0;

            /* all ratios calculated, set result state to available */
            stEnaDenom |= DIUMPR_RSLTAVL_MSK;

        }



    /***********************************************************************************************
     *
     * Description   : calculate for each group the lowest ratio.
     *                 ==========================================
     *
     *
     * Remarks       : each ratio can be assign to a group.
     *                 For all ratios of a group the lowest ratio will be calculated.
     *
     ***********************************************************************************************
     */

        /* first initialization of index array with value unused is done at DIUMPR_ini
           now prepare lowest ratio calculation */
        for(idxGroup=0; idxGroup < (uint)DIUMPR_NUM_GROUPS_SY; idxGroup++)
        {
            /* buffer record-id with lowest ratio of current group  idxGroup */
            idxRatio = DIUMPR_numIndGrp[idxGroup];

            if (idxRatio != DIUMPR_NOTUSED)
            {
                /* check if (last) lowest ratio of group still belongs to group
                   to make calibration more comfortable */

                /* calibrated ratio? */
#if (DIUMPR_NUMRATCLB > 0)
                if (idxRatio < (uint)DIUMPR_NUMRATCLB)
                {
                    if ( (uint)DIUMPR_Group_CA[idxRatio] == idxGroup )
                    {
                        /* no change -> update referenced lowest ratio value for Min-search */
                        /* calculate ratio: division by zero is protected by MulDiv */
                        /* limitation to MAXUINT16, corresponds with 8.0 */
                        rTmpRatCalc  = (uint16)DSM_MinU(
                                          (SrvB_MulDiv_U32U32U32_U32(DIUMPR_ctNum[idxRatio],
                                                                   DIUMPR_FACT_RES_REV,
                                                                   DIUMPR_ctDenom[idxRatio])),
                                           (uint32) MAXUINT16);

                        DIUMPR_rValRatMin[idxGroup] = rTmpRatCalc;
                    }
                    else
                    {
                        /* calibration change -> reset entry, set to unused */
                        /* init of DIUMPR_rValRatMin[]=DIUMPR_RAT_MAX_VAL is not necessary
                           because value not used when DIUMPR_numIndGrp[] = DIUMPR_NOTUSED */
                        DIUMPR_numIndGrp[idxGroup] = DIUMPR_NOTUSED;
                    }
                }
#if (DIUMPR_NUMRATCFG > 0)
                else
                {
                /* configurated ratio - offset to get index of configured IUMPR records */
                    idxRatio -= (uint)DIUMPR_NUMRATCLB;
#endif
#else
                {           /* inserted to preserve indentation -> MISRA */
#endif
#if (DIUMPR_NUMRATCFG > 0)
                    if ( (uint)DIUMPR_GetDIUMPR_Grp(idxRatio) == idxGroup )
                    {
                        /* no change -> update referenced lowest ratio value for Min-search */
                        /* calculate ratio: division by zero is protected by MulDiv */
                        /* limitation to MAXUINT16, corresponds with 8.0 */
                        rTmpRatCalc  = (uint16)DSM_MinU(
                                          (SrvB_MulDiv_U32U32U32_U32(DIUMPR_Num[idxRatio],
                                                                   DIUMPR_FACT_RES_REV,
                                                                   DIUMPR_Den[idxRatio])),
                                           (uint32) MAXUINT16);

                        DIUMPR_rValRatMin[idxGroup] = rTmpRatCalc;
                    }
                    else
                    {
                        /* calibration change -> reset entry, set to unused */
                        /* init of DIUMPR_rValRatMin[]=DIUMPR_RAT_MAX_VAL is not necessary
                           because value not used when DIUMPR_numIndGrp[] = DIUMPR_NOTUSED */
                        DIUMPR_numIndGrp[idxGroup] = DIUMPR_NOTUSED;
                    }
#endif          /*  (DIUMPR_NUMRATCFG > 0) */
#if (DIUMPR_NUMRATCLB > 0)
#if (DIUMPR_NUMRATCFG > 0)
                }       /* inserted to help editor counting parentheses */
#endif
#else
                    ;
                }
#endif
            }
        }
        /* Now it is ensured, that either
            - the empty IUMPR record is assigned to an IUMPR group    DIUMPR_numIndGrp[idxGroup]  or
            - the current ratio of the chosen group is stored in      DIUMPR_rValRatMin[idxGroup] */


#if (DIUMPR_NUMMSGGRPS > 0)
        /* initialization index array with Value unused and ratio array with max value */
        for(ctCtlRatInd=0; ctCtlRatInd < (uint)DIUMPR_NUMMSGGRPS; ctCtlRatInd++)
        {
            /* store in each ratio array element max value */
            DIUMPR_rMBGrp[ctCtlRatInd] = DIUMPR_RAT_MAX_VAL;
#if (DIUMPR_NUMDENOMIDXGRP_SY > 0)
            /* set optional numerator and denominator to required initial value */
            DIUMPR_ctNumMBGrp[ctCtlRatInd] = DIUMPR_CNT_16_FUL ;
            DIUMPR_ctDenomMBGrp[ctCtlRatInd] = 0 ;
#endif
        }
#endif
#if (DIUMPR_NUMRATCLB > 0)
        /* scan all entries in application array */
        for(ctCtlRatInd = 0; ctCtlRatInd < (uint)DIUMPR_NUMRATCLB; ctCtlRatInd++)
        {
            /****************************
             * calculate and store ratio
             ****************************
             */
            /* calculate ratio
               division by zero and limitation to MAXUINT16 is protected by MulDiv */
            /* limitation to MAXUINT16, corresponds with 8.0 */
            rTmpRatCalc  = (uint16)DSM_MinU(
                             (SrvB_MulDiv_U32U32U32_U32(DIUMPR_ctNum[ctCtlRatInd],
                                                     DIUMPR_FACT_RES_REV,
                                                     DIUMPR_ctDenom[ctCtlRatInd]) ) ,
                              (uint32) MAXUINT16);

            /* get component group of the current IUMPR record (== ctCtlRatInd) */
            idxGroup = (uint)DIUMPR_Group_CA[ctCtlRatInd];
            /* only the supported group (0..DIUMPR_numGroups - 1) are regarded
                      -> "unused" as group name ignored
                      but "private" handled                                    */
#if (DSMBAS_CENSUPPDIUMPR_SC == 1)
            numDFC = DIUMPR_Check_CA[ctCtlRatInd];
#endif

            if((idxGroup < (uint)DIUMPR_NUM_GROUPS_SY)
#if (DSMBAS_CENSUPPDIUMPR_SC == 1)
/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
                    && (DFES_GetOBDRelevance(numDFC) > 0u)
#endif
            )
            {

                /* if that ratio is the first in the group we simply take it to avoid
                   problems following a division by zero. ||
                   new lowest ratio of this group */
                if( (DIUMPR_numIndGrp[idxGroup] == DIUMPR_NOTUSED) ||
                    (rTmpRatCalc < DIUMPR_rValRatMin[idxGroup])
                  )
                {
                    DIUMPR_rValRatMin[idxGroup] = rTmpRatCalc;
                    DIUMPR_numIndGrp[idxGroup] = (uint8)ctCtlRatInd;
                }

                /* if both ratio have the same value -> tie rule larger numbers in denominator */
                else if(rTmpRatCalc == DIUMPR_rValRatMin[idxGroup])
                {
                    /* check which Denominator is greater */
                    idxRatio = DIUMPR_numIndGrp[idxGroup];
#if (DIUMPR_NUMRATCFG > 0)
                    if (idxRatio < (uint)DIUMPR_NUMRATCLB)
                    {
                        /* minimum ratio from application array of IUMPR records */
                        ctDeNom =  DIUMPR_ctDenom[idxRatio];
                        ctNum = DIUMPR_ctNum[idxRatio];
                    }
                    else
                    {
                        /* minimum ratio from configured IUMPR records */
                        ctDeNom =  DIUMPR_Den[idxRatio - (uint)DIUMPR_NUMRATCLB];
                        ctNum = DIUMPR_Num[idxRatio - (uint)DIUMPR_NUMRATCLB];
                    }
#else
                    ctDeNom = DIUMPR_ctDenom[idxRatio];
                    ctNum = DIUMPR_ctNum[idxRatio];
#endif
                    /* check if value of actual denominator greater than denominator of lowest ratio */
                    if((uint)DIUMPR_ctDenom[ctCtlRatInd] > ctDeNom)
                    {
                        /* store index of lowest ratio; with highest Numerator or Denominator */
                        DIUMPR_numIndGrp[idxGroup] = (uint8)ctCtlRatInd;
                    }
                    /* check if both denominators are zero */
                    else if (((uint)DIUMPR_ctDenom[ctCtlRatInd] == 0u) &&
                             (ctDeNom == 0u))
                    {
                        /* current record indexed by ctCtlRatInd is a calibrated ratio with a
                         * DFC as its central element. Check if this DFC is not DFC_Unused AND
                         * not disabled statically */
                        if(( /* DFC is not static disabled */
                           (!(SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(DIUMPR_Check_CA[ctCtlRatInd]))
                                  ,DFC_DISBL_MSK_DFC_UNUSED_POS))) &&
							/* if assigned dfc is not DFC_Unused */
                           (DIUMPR_Check_CA[ctCtlRatInd] != DIUMPR_DFC_UNUSED)
                            
                           )
                           &&
                             ( (uint)DIUMPR_ctNum[ctCtlRatInd] < ctNum )
                           )
                        {
                            /* current ratio is even worse than stored ratio (because both
                             * denominators are equally zero but current numerator is smaller
                             * than stored numerator. => Store current record as the one
                             * responsible for lowest ratio in this group. */
                            DIUMPR_numIndGrp[idxGroup] = (uint8)ctCtlRatInd;
                        }
                    }
                    else
                    {
                        /* satisfy MISRA */
                    }
                }
                else
                {
                    /* satisfy MISRA */
                    /* current IUMPR record has better ratio than the stored - no action taken */
                }

            } /* end if in a supported group */

#if (DIUMPR_NUMMSGGRPS > 0)
            /* copy the assigned message group into a local variable */
            idxMsgGrp = DIUMPR_ctRatioIdx_CA[ctCtlRatInd];

            /* calculate the lowest ratio from the message bank */
            if(idxMsgGrp <  (uint)DIUMPR_NUMMSGGRPS)
            {
                /* check if new ratio is smaller than the stored */
                if( rTmpRatCalc < DIUMPR_rMBGrp[idxMsgGrp] )
                {
                    DIUMPR_rMBGrp[idxMsgGrp] = rTmpRatCalc ;
#if (DIUMPR_NUMDENOMIDXGRP_SY > 0)
                    /* set optional numerator and denominator */
                    DIUMPR_ctNumMBGrp[idxMsgGrp] = DIUMPR_ctNum[ctCtlRatInd] ;
                    DIUMPR_ctDenomMBGrp[idxMsgGrp] = DIUMPR_ctDenom[ctCtlRatInd] ;
#endif
                }
            }
#endif
        } /* end for scan all entries in application array */
#endif          /* (DIUMPR_NUMRATCLB > 0) */
#if (DIUMPR_NUMRATCFG > 0)
        /* scan all configured IUMPR records */
        for(ctCtlRatInd = 0; ctCtlRatInd < (uint)DIUMPR_NUMRATCFG; ctCtlRatInd++)
        {
            /****************************
             * calculate and store ratio
             ****************************
             */
            /* calculate ratio
               division by zero and limitation to MAXUINT16 is protected by MulDiv */
            /* limitation to MAXUINT16, corresponds with 8.0 */
            rTmpRatCalc  = (uint16)DSM_MinU(
                             (SrvB_MulDiv_U32U32U32_U32(DIUMPR_Num[ctCtlRatInd],
                                                     DIUMPR_FACT_RES_REV,
                                                     DIUMPR_Den[ctCtlRatInd]) ) ,
                              (uint32) MAXUINT16);

            /* get component group of IUMPR record */
            idxGroup = (uint)DIUMPR_GetDIUMPR_Grp(ctCtlRatInd);
            /* only the supported group (0..DIUMPR_numGroups - 1) are regarded
                      -> "unused" as group name ignored
                      but "private" handled                                    */
#if (DSMBAS_CENSUPPDIUMPR_SC == 1)
            numDFC = DIUMPR_GetDIUMPR_DFC(ctCtlRatInd);
#endif

            if((idxGroup < (uint)DIUMPR_NUM_GROUPS_SY)
#if (DSMBAS_CENSUPPDIUMPR_SC == 1)
/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects */
                    && (DFES_GetOBDRelevance(numDFC) > 0u)
#endif
              )
            {
                /* if that ratio is the first in the group we simply take it to avoid
                   problems following a division by zero. ||
                   new lowest ratio of this group */
                if( (DIUMPR_numIndGrp[idxGroup] == DIUMPR_NOTUSED) ||
                    (rTmpRatCalc < DIUMPR_rValRatMin[idxGroup])
                  )
                {
                    DIUMPR_rValRatMin[idxGroup] = rTmpRatCalc;
                    DIUMPR_numIndGrp[idxGroup] = (uint8)(ctCtlRatInd + DIUMPR_NUMRATCLB);
                }

                /* if both ratios have the same value */
                else if(rTmpRatCalc == DIUMPR_rValRatMin[idxGroup])
                {
                   /* check which Denominator is greater */
                    idxRatio = DIUMPR_numIndGrp[idxGroup];
#if (DIUMPR_NUMRATCLB > 0)
                    /* get denominator of currently selected record (independent of CLB/CFG)      */
                    if (idxRatio < (uint)DIUMPR_NUMRATCLB)
                    {
                        /* denominator of   minimum ratio from application array of IUMPR records */
                        ctDeNom = DIUMPR_ctDenom[idxRatio];
                        ctNum = DIUMPR_ctNum[idxRatio];
                    }
                    else
                    {
                        /* denominator of   minimum ratio from configured IUMPR records */
                        ctDeNom = DIUMPR_Den[idxRatio - (uint)DIUMPR_NUMRATCLB];
                        ctNum = DIUMPR_Num[idxRatio - (uint)DIUMPR_NUMRATCLB];
                    }
#else
                    /* since  DIUMPR_NUMRATCLB == 0 (#else) simpler version possible: */
                    ctDeNom =  DIUMPR_Den[idxRatio];
                    ctNum = DIUMPR_Num[idxRatio];
#endif
                    /* check if value of actual denominator greater than denominator of lowest ratio  */
                    if((uint)DIUMPR_Den[ctCtlRatInd] > ctDeNom)
                    {
                        /* store lowest ratio; with highest Numerator or Denominator  ratio equal */
                        /* DIUMPR_rValRatMin[idxGroup] = rTmpRatCalc;therefore assignment skipped */

                        /* store index of lowest ratio; with highest denominator     */
                        DIUMPR_numIndGrp[idxGroup] = (uint8)(ctCtlRatInd  + DIUMPR_NUMRATCLB);
                    }
                    /* check if both denominators are zero */
                    else if (((uint)DIUMPR_Den[ctCtlRatInd] == 0u) &&
                             (ctDeNom == 0u))
                    {
                        /* current record indexed by ctCtlRatInd is a configured ratio with a
                         * FId as its central element. A calibration array where DFCs can be
                         * mapped to a record for tester output is existing, but entering the
                         * DFC in this array is optional and not done by every customer. If no
                         * DFC is entered during calibration, DFC_Unused is entered in this array.
                         *
                         * Thus we will use the current record for sorting by numerator if
                         *  - the DFC in this array DFC_Unused
                         *  OR
                         *  - the DFC is NOT DFC_Unused AND this DFC is NOT disabled statically */

                        if (( /* is DFC NOT disabled statically */
                             (!(SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(DIUMPR_GetDIUMPR_DFC(ctCtlRatInd)))
                                    ,DFC_DISBL_MSK_DFC_UNUSED_POS))) ||
							/* is DFC_Unused entered in DFC-Array ? */
                             (DIUMPR_GetDIUMPR_DFC(ctCtlRatInd) == DIUMPR_DFC_UNUSED)
                             
                           )
                           &&
                           /* Check if numerator of current record is smaller than stored
                             * numerator of record responsible for lowest ratio in this group */
                           ((uint)DIUMPR_Num[ctCtlRatInd] < ctNum))
                        {
                                /* current ratio is even worse than stored ratio (because both
                                 * denominators are equally zero but current numerator is smaller
                                 * than stored numerator. => Store current record as the one
                                 * responsible for lowest ratio in this group. */
                                DIUMPR_numIndGrp[idxGroup] = (uint8)(ctCtlRatInd  + DIUMPR_NUMRATCLB);
                        }
                    }
                    else
                    {
                        /* satisfy MISRA */
                    }
                }
                else
                {
                    /* satisfy MISRA */
                }

            } /* end if in a supported group */
#if (DIUMPR_NUMMSGGRPS > 0)
            /* copy the assigned message group into a local variable */
            idxMsgGrp = DIUMPR_GetDIUMPR_idx(ctCtlRatInd);

            /* calculate the lowest ratio from the message bank */
            if(idxMsgGrp <  (uint)DIUMPR_NUMMSGGRPS)
            {
                /* check if new ratio is smaller than the stored */
                if( rTmpRatCalc < DIUMPR_rMBGrp[idxMsgGrp] )
                {
                    DIUMPR_rMBGrp[idxMsgGrp] = rTmpRatCalc ;
#if (DIUMPR_NUMDENOMIDXGRP_SY > 0)
                    /* set optional numerator and denominator */
                    DIUMPR_ctNumMBGrp[idxMsgGrp]   = DIUMPR_Num[ctCtlRatInd];
                    DIUMPR_ctDenomMBGrp[idxMsgGrp] = DIUMPR_Den[ctCtlRatInd];
#endif
                }
            }
#endif
        } /* end for scan all entries */
/* #endif matching to (DIUMPR_NUMRATCFG > 0) */
#endif
        /* copy local buffer back to static variable */
        DIUMPR_stEnaDenom = stEnaDenom;

        if ( (uint)DSM_stPostDrive == DSM_PSTDRV_END_DIUMPR)
        {
            DIUMPR_stScanRatios = 1;
        }
    }
/* end of the (IUMPR_SY > 0) case - i.e. normal functionality */
#endif
/* DIUMPR_Proc exists always - empty if (IUMPR_SY == 0) for universal scheduling OS_SCHED.XML */
    ;
}
