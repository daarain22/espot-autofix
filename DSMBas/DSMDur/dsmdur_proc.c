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
#include "dsmdur_inf.h"

#ifndef DSMDUR_MIL_GLB_SY
  #error >>>> 'DSMDUR_MIL_GLB_SY' undefined!
#endif

#ifndef DSMDUR_SUPPID4D_SC
  #error >>>> 'DSMDUR_SUPPID4D_SC' undefined!
#endif

#ifndef DSMDUR_SUPPID4E_SC
  #error >>>> 'DSMDUR_SUPPID4E_SC' undefined!
#endif

/* the generated defines should be available */
#ifndef DSMDUR_GLB_CNT_ENBL
  #error >>>> 'DSMDUR_GLB_CNT_ENBL' undefined! check dsmbas_out_pl script
#endif

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
uint8 DSMDur_stWUCLst;     /* last status of warm up cycle for edge detection          */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

#if (DSMDUR_MIL_GLB_SY > 0)
MEMLAY_USE_ENVRAM (uint8, DSMDur_ct40WUC); /* counter for 40 WUC after external MIL-ON requests */

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
bool DSMDur_st40WUCLck;   /* lock the 40 WUC counter for this drive */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
#endif


/* this Variables are defined in the configuration. To make the code fit for library this
   external defintions must be coded fix here to be independent from generated files */
#ifdef _LIBRARYABILITY_H
__PRAGMA_USE__dsm__1_5ms__constant__s16__START
extern const DSM_TRGType  DTRG_WarmUpCycle;
__PRAGMA_USE__dsm__1_5ms__constant__s16__END
#endif

/**
 ***************************************************************************************************
 * Periodical update of duration counters in the background task.
 *
 * This process consists out of following task:
 *  - detect counter events
 *  - evaluate enable status
 *  - evaluate reset status
 *  - update counters
 *  - call update of DFES counters
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param
 * \return
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_Proc (void)
{
    #if (DSMDUR_GLB_CNT_ENBL > 0)
    uint         idx;                 /* loop variable                                            */
    #endif
    uint         stCntEvnt;           /* status of counter events                                 */
    uint         stEnCond;            /* status of enable conditions                              */
    uint         stRstCond;           /* buffer for reset conditions                              */
    uint         stRstCondTmp;        /* temperorary loop buffer for reset conditions             */
    uint         stEn;                /* buffer for new enable status                             */
    uint         stEnLst;             /* buffer for last enable status                            */
    uint         stRst;               /* buffer for actual rest status                            */
    sint32       actDist;             /* buffer for actual kilometer reading                      */
    sint32       actDist10m;          /* buffer for actual kilometer reading for 10m event        */
    sint32       actTi;               /* buffer for actual operation time                         */
    sint32       tiTemp;



    /* Evaluation happens only if valid information from dfes_outstate is available and
       not during DSM system state transition {clear, reInit}*/
    if( (DFES_stOutstate > 0u) &&
        (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE) )
    {
        /******************************************************************************************/
        /* Detect counter events                                                                  */

        stCntEvnt = 0;
        /* get actual travelled distance from DSM configuration */
        actDist = DSMDur_GetDist();

        /* check if current value is valid */
        if (actDist < DSMDUR_CTR_INVLD)
        {
            /* check for initialisation of reference value */
            if (DSMDur_lRef < DSMDUR_CTR_INVLD)
            {
                /* if actual value is greater than next limit */
                if(actDist >= DSMDur_lRef)
                {
                    /* set limit to next increment    */
                    DSMDur_lRef = SrvB_Add32((sint32)DSMDur_GetDistInc(), DSMDur_lRef);
                    /* memorize event                 */
                    stCntEvnt |= (uint16) DSMDUR_DIST_EVNT;
                }
            }
            else
            {
                /* set the counter reference values to the actual values + one increment step */
                DSMDur_lRef = SrvB_Add32(actDist,(sint32)DSMDur_GetDistInc());
            }
        }

        /* calculate the 10m distance event for OBDII relevant PIDs */
        /* get actual travelled distance from DSM configuration */
        actDist10m = DSMDur_GetDist();

        /* check if current value is valid */
        if (actDist10m < DSMDUR_CTR_INVLD)
        {
            /* check for initialisation of reference value */
            if (DSMDur_lRef10m < DSMDUR_CTR_INVLD)
            {
                /* if actual value is greater than next limit */
                if(actDist10m >= DSMDur_lRef10m)
                {
                    /* set limit to next increment    */
                    DSMDur_lRef10m = SrvB_Add32(DSMDur_lRef10m,10);
                    /* memorize event                 */
                    stCntEvnt |= (uint16) DSMDUR_DIST_10M_EVNT;
                }
            }
            else
            {
                /* set the counter reference values to the actual values + one increment step */
                DSMDur_lRef10m = SrvB_Add32(actDist10m,10);
            }
        }

        /************************************************************************
        * Compute the cumulative operating time in all cycles                   *
        ************************************************************************/
        tiTemp = DSMDur_GetTi();  /* Get the time since engine operation in this cycle */

        if(tiTemp < DSMDUR_CTR_INVLD)
        {
            if(SrvB_Add32(DSMDur_tiCumCpy, tiTemp) < DSMDur_tiCum)
            {
                /* Update the copy if the elapsed time in this cycle is less than the accumulated
                   time across all cycles */
                DSMDur_tiCumCpy = DSMDur_tiCum;
            }

            /* Update the cumulative operating time in all driving cycles */
            DSMDur_tiCum = SrvB_Add32(DSMDur_tiCumCpy, tiTemp);
        }


        /* Detect time events */
        actTi = DSMDur_tiCum;

        /* check if current value is valid */
        if (actTi < DSMDUR_CTR_INVLD)
        {
            /* check for initialisation of reference value */
            if (DSMDur_tiRef < DSMDUR_CTR_INVLD)
            {
                /* if actual value is greater than next limit */
                if(actTi >= DSMDur_tiRef)
                {
                    /* set limit to next increment    */
                    DSMDur_tiRef = SrvB_Add32((sint32)DSMDur_GetTiInc(),DSMDur_tiRef);
                    /* memorize event                 */
                    stCntEvnt |= (uint16) DSMDUR_TI_EVNT;
                }
            }
            else
            {
                /* set the counter reference values to the actual values + one increment step */
                DSMDur_tiRef = SrvB_Add32(actTi,(sint32)DSMDur_GetTiInc());
            }

            #if((DSMDUR_SUPPID4D_SC > 0) ||(DSMDUR_SUPPID4E_SC >0))
            /* Evaluate the 1minute(60s) time event for OBDII relevant PIDs $4D/$4E */
            /* check for initialisation of reference value */
            if (DSMDur_tiRef60s < DSMDUR_CTR_INVLD)
            {
                /* if actual value is greater than next limit */
                if(actTi >= DSMDur_tiRef60s)
                {
                    /* set limit to next increment which is 60seconds higher */
                    DSMDur_tiRef60s = SrvB_Add32(DSMDur_tiRef60s, 60);
                    /* memorize event                 */
                    stCntEvnt |= (uint16) DSMDUR_TI_60SEC_EVNT;
                }
            }
            else
            {
                /* set the counter reference values to the actual values + one increment step */
                DSMDur_tiRef60s = SrvB_Add32(actTi,60);
            }
            #endif
        }


        /* warm up cycle event */

        if(  DSM_GetTrigger(DTRG_WarmUpCycle) && (DSMDur_stWUCLst == 0u))
        {
            DSMDur_stWUCLst   =   1;                            /* set to processed               */
            stCntEvnt        |=   (uint16) DSMDUR_WUC_EVNT;     /* memorize event                 */
        }


        /******************************************************************************************/
        /* evaluate global part of enable and reset conditions                                    */
        /* basically this means building a status word with the bits assigned according to the    */
        /* calibration word. This means merge the two summary outstates from DFES and ext.request */

        /* copy Tester visibility summary into lower byte */
        stEnCond =   DFES_stErrDia;
        /* copy the lamp status into upper byte */
        stEnCond |= (uint)(DFES_stErrLamp) << 8u;
#if (DSMDUR_MIL_GLB_SY > 0)
        /* consider external MIL on requests */
        if (DSMDur_GetExtMILOnRequ() != 0u)
        {
            /* set the MIL on bit */
            stEnCond |= DSMDUR_COND_MIL_ON_MSK;
            /* initialize the 40 WUC counter to calculate the Mode3 info of external ECUs */
            DSMDur_ct40WUC = 40;
            /* don't decrement the counter at end of this drive,
               because the MIL was activated in this drive */
            DSMDur_st40WUCLck = TRUE;
        }
#endif
        /* merge eventual external requests */
        stEnCond |= (DSMDur_GetExtRequ() << 14u);
        /* merge always true condition */
        stEnCond |= (uint) DSMDUR_COND_ALWAYS_MSK;

        /* The reset conditions must be created bit for bit (at least the not counter individual
           part) */

        stRstCond = 0;


        /* Handle no entry in mode 3 present */
        if(   (DFES_ctOBD == 0u)
#if (DSMDUR_MIL_GLB_SY > 0)
            /* no external mode 3 entry present */
            && (DSMDur_ct40WUC == 0u)
#endif
           )
        {
            stRstCond |=  (uint) DSMDUR_RST_NO_MODE3;
        }

        /* External project specific reset request */
        stRstCond |= ((DSMDur_GetExtRstRequ() << 6u) & DSMDUR_EXT_RST_REQU_MSK);

        #if (DSMDUR_GLB_CNT_ENBL > 0)

        /******************************************************************************************/
        /* Loop over all global counters                                                          */

        for(idx = 0; idx < (uint) DSMDur_numGlbCnt ; idx++)
        {
            /* evaluate the new enable status */
            stEn      =  (((stEnCond & DSMDur_GetGlbEnaCal(idx)) > 0u) ? 1u : 0u);
            /* copy last status into local */
            stEnLst   =  DSMDur_stGlb[idx];

            /* evaluate the counter specific reset conditions */
            stRstCondTmp = stRstCond;
            /* condition not enabled */
            if(stEn == 0u)
            {
                stRstCondTmp      |= (uint) DSMDUR_RST_NO_ENA;
                stEnLst  = DSMDUR_ST_PASSIV;
            }
            else
            {
                /* check if new enabled */
                if(stEnLst == (uint) DSMDUR_ST_PASSIV)
                {
                    stRstCondTmp   |= (uint) DSMDUR_RST_TRAN_TO_ENA;
                }
                stEnLst         = DSMDUR_ST_ENABLED;
            }
            stRst = (((stRstCondTmp & DSMDur_GetGlbRstCal(idx)) > 0u) ? 1u : 0u);

            /* now handle evaluated status and count events */
            if(stRst > 0u)
            {
                /* reset of counter necessary */
                stEnLst             = DSMDUR_ST_RESET;
                DSMDur_ctGlb[idx]   = 0;
            }
            else if(  (stEn > 0u)                                      /* if enabled              */
                    &&((stCntEvnt & DSMDur_GetGlbEvntCal(idx)) > 0u))  /* and counter event       */
            {
                /* counter increment, check overflow (not very likely with sint32) */
                if(  DSMDur_ctGlb[idx] < DSMDUR_LIM_GLB)
                {
                    DSMDur_ctGlb[idx] ++;
                }
            }
            else
            {
                /* greetings to misra */
                ;
            }
            DSMDur_stGlb[idx]  = (uint8) stEnLst;
        }
        #endif

        /******************************************************************************************/
        /* Calculation of PID21h (Distance Travelled While MIL is Activated)                      */

        /* evaluate the new enable status */
        stEn      =  (((stEnCond & DSMDUR_PID21H_ENA_MSK) > 0u) ? 1u : 0u);
        /* copy last status into local */
        stEnLst   =  DSMDur_stPID21h;

        /* evaluate the counter specific reset conditions */
        stRstCondTmp = stRstCond;
        /* condition not enabled */
        if(stEn == 0u)
        {
            stRstCondTmp      |= (uint) DSMDUR_RST_NO_ENA;
            stEnLst  = DSMDUR_ST_PASSIV;
        }
        else
        {
            /* check if new enabled */
            if(stEnLst == (uint) DSMDUR_ST_PASSIV)
            {
                stRstCondTmp   |= (uint) DSMDUR_RST_TRAN_TO_ENA;
            }
            stEnLst         = DSMDUR_ST_ENABLED;
        }
        stRst = (((stRstCondTmp & DSMDUR_PID21H_RST_MSK) > 0u) ? 1u : 0u);

        /* now handle evaluated status and count events */
        if(stRst > 0u)
        {
            /* reset of counter necessary */
            stEnLst             = DSMDUR_ST_RESET;
            DSMDur_ctPID21h     = 0;
            #if(DSMDUR_SUPPID4D_SC > 0)
            DSMDur_cntrPID4Dh   = 0;
            #endif
        }
        else if(stEn > 0u)                                      /* if enabled              */
        {
            /* distance counter event set
               && check overflow (not very likely with sint32) */
            if( ((stCntEvnt & DSMDUR_PID21H_EVNT_MSK) > 0u) && (DSMDur_ctPID21h < DSMDUR_LIM_GLB) )
            {
                /* increment distance counter */
                DSMDur_ctPID21h ++;
            }
            #if(DSMDUR_SUPPID4D_SC > 0)
            /* time counter event set */
            if ( (stCntEvnt & DSMDUR_PID4DH_EVNT_MSK) > 0u )
            {
                /* increment time counter */
                DSMDur_cntrPID4Dh = SrvB_AddU16((sint32)DSMDur_cntrPID4Dh, 1);
            }
            #endif
        }
        else
        {
            /* greetings to misra */
            ;
        }
        DSMDur_stPID21h  = (uint8) stEnLst;

        /******************************************************************************************/
        /* Calculation of PID31h (Distance since diagnostic trouble codes cleared)                */

        /* no enable or reset condition needed */
        if (   ((stCntEvnt & DSMDUR_PID31H_EVNT_MSK) > 0u)
            && (DSMDur_ctPID31h < DSMDUR_LIM_GLB) )
        {
            DSMDur_ctPID31h ++;
        }

        #if(DSMDUR_SUPPID4E_SC > 0)
        /******************************************************************************************/
        /* Calculation of PID4Eh (Egnine operation time since diagnostic trouble codes cleared)                */

        /* no enable or reset condition needed */
        if ( (stCntEvnt & DSMDUR_PID4EH_EVNT_MSK) > 0u )
        {
            DSMDur_cntrPID4Eh = SrvB_AddU16((sint32)DSMDur_cntrPID4Eh, 1);
        }
        #endif

        /******************************************************************************************/
        /* Call DFES counters via configuration for update                                        */
        DSMDur_CallDFESCnt(stCntEvnt);

    } /* end if valid outstate information available */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Update of duration counters during the postdrive task. Called by the DSM postdrive handler within
 * DSMAux
 *
 * This process updates the 40WUC counter for external ECUs in postdrive.
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param
 * \return
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_Postdrive(void)
{
    #if (DSMDUR_MIL_GLB_SY > 0)
    /* decrement counter once if no external MIL-On request in this drive AND WUC */
    if (   (DSMDur_st40WUCLck == FALSE)
        && (DSMDur_ct40WUC > 0u)
        && (DSM_GetTrigger(DTRG_WarmUpCycle))  )
    {
        DSMDur_ct40WUC -= 1u;
        DSMDur_st40WUCLck = TRUE;
    }
    #endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

