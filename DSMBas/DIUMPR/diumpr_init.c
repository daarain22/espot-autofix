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

/* Maximum number of ratios to be processed in one lock */
#define DIUMPR_NUM_MAX_RATIO_LOCK 16u

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__dsm__20ms__RAM__x8__START
/* The consistency of DIUMPR_stClearReq is assured by request and confirm protocol */
static uint8 DIUMPR_stClearReq;
__PRAGMA_USE__dsm__20ms__RAM__x8__END

/**
 ***************************************************************************************************
 *
 * DIUMPR_Init -    Initial function of DIUMPR
 *
 *                  This function initilialze all values required by use monitor perforamce ratio
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param           void
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DIUMPR_Init(void)
{
#if (IUMPR_SY > 0)
    uint ctCtlInit;

    /* Check for programming event only during init and not during Reinit*/
    if((uint)DSM_stReInit == DSM_REINIT_IDLE)
    {
        /* call configuration function to check for reprogramming event */
        if((DSM_GetPrgEvt() > 0u) || (DFES_stPrgEvt != FALSE))
        {
            DIUMPR_Clear();
        }
    }

    /* reset enable status denominator */
    /* reset engine start finished, ignition cycle finished and time after engine start */
    DIUMPR_stEnaDenom = 0;

#if ((HEVPLINAVL_SC > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
    DIUMPR_tiFuEngIgn = 0;
#endif
/* Check if IUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
    /* reset cumulated engine running time */
    DIUMPR_tiVehSpdCum = 0;

    /* reset cumulated time since engine is in normal state */
    DIUMPR_tiEngOpCum = 0;

    /* reset continuous vehicle operation at idle */
    DIUMPR_tiIdl = 0;

#if ((HEVTYP_SY > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
    /* reset cumulative time with FlEngOp */
    DIUMPR_tiFuEngOpCum = 0;
#endif

#else
    DIUMPR_stEnaDenomOld = 0;
    DIUMPR_stGenDenomInhOld = 0;
#endif

    /* scan status of all ratios */
    DIUMPR_stScanRatios = 0;

#if (DIUMPR_NUMRATCLB > 0)
    /* initialization array of status information */
    if (DSMAUX_stDCy == DSMAUX_DCY_COMPLETE)
    {
        /* New driving cycle begins */
        for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCLB; ctCtlInit++)
        {
            DIUMPR_state[ctCtlInit] = DIUMPR_EMPTY;
        }

        /* reset bit arrays in ENVRam */
        for(ctCtlInit=0u; ctCtlInit < (uint)DIUMPR_BYTSIZECLB; ctCtlInit++)
        {
            DIUMPR_stNumCmplClb[ctCtlInit] = 0u;
            DIUMPR_stPhyActvnClb[ctCtlInit] = 0u;
        }
    }
    else
    {
        /* Current driving cycle continues*/
        if ((uint)DSM_stReInit == DSM_REINIT_IDLE)
        {
            /* Ini process */

            uint8 selectBit;
            bool stSaved;

            for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCLB; ctCtlInit++)
            {
                /* initilizaion of bits numerator release and physical activation status */
                stSaved = (DIUMPR_GetNumCmplClb(ctCtlInit) > 0u);
                selectBit = (uint8)(stSaved ? DIUMPR_RLS_NUM_MSK : 0u);
                DIUMPR_state[ctCtlInit] = selectBit;

                stSaved = (DIUMPR_GetPhyActvnClb(ctCtlInit) > 0u);
                selectBit = (uint8)(stSaved ? DIUMPR_ACTV_CON_MSK : 0u);
                DIUMPR_state[ctCtlInit] |= selectBit;
            }
        }
        else
        {
            /* reinitialization of DIUMPR_state[] */
            for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCLB; ctCtlInit++)
            {
                /* keep the two bits untouched and reset the other bits in the state array */
                DIUMPR_state[ctCtlInit] &= (DIUMPR_RLS_NUM_MSK | DIUMPR_ACTV_CON_MSK);
            }
        }
    }
#endif

#if (DIUMPR_NUMSIGCLB > 0)
    /* initialization array of status information */
    for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMSIGCLB; ctCtlInit++)
    {
        /* store in each array element nul */
        DIUMPR_tiSigActv[ctCtlInit] = 0;

        /* Initialise the array used for 2sec continuous signal activity */
        DIUMPR_tiContActv[ctCtlInit] = 0;

    }
#endif

#if (DIUMPR_NUMRATCFG > 0)
    /* initialization index array with Value unused and ratio array with max value */

    /* DIUMPR_St[] reset requires lock, otherwise the state of last DCY can survive
     * in local buffer of APIs in case of reInit */
    if (DSMAUX_stDCy == DSMAUX_DCY_COMPLETE)
    {
        /* New driving cycle begins */
        for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCFG; )  // increment is at inner loop
        {
            uint16 idxLck;

            /* do a limited number of actions per lock */
            DSM_LCK_START();
            for (idxLck = 0; ((idxLck < DIUMPR_NUM_MAX_RATIO_LOCK)&&(ctCtlInit < (uint)DIUMPR_NUMRATCFG)); idxLck++)
            {
                /* check if physical release by API is required */
                if ((DIUMPR_GetDIUMPR_Ctl(ctCtlInit) & (DIUMPR_RLS_PHY_BY_API_MSK | DIUMPR_RLS_PHY_EXCL_MSK)) == 0u)
                {
                    /* release not required, set bit immediately */
                    DIUMPR_St[ctCtlInit] = DIUMPR_ACTV_CON_MSK;
                }
                else
                {
                    /* release required, set bit not immediately */
                    DIUMPR_St[ctCtlInit] = DIUMPR_EMPTY;
                }
                /* increment outer loop index */
                /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
                ctCtlInit++;
            }
            DSM_LCK_END();
        }

        /* reset bit arrays in ENVRam */
        for(ctCtlInit=0u; ctCtlInit < (uint)DIUMPR_BYTSIZECFG; ctCtlInit++)
        {
            DIUMPR_stNumCmplCfg[ctCtlInit] = 0u;
            DIUMPR_stPhyActvnCfg[ctCtlInit] = 0u;
        }
    }
    else
    {
        /* Current driving cycle continues*/
        if ((uint)DSM_stReInit == DSM_REINIT_IDLE)
        {
            /* Ini process */
            uint8 selectBit;
            bool stSaved;

            for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCFG; ctCtlInit++)
            {
                /* initilizaion of bits numerator release and physical activation status */
                stSaved = (DIUMPR_GetNumCmplCfg(ctCtlInit) > 0u);
                selectBit = (uint8)(stSaved ? DIUMPR_RLS_NUM_MSK : 0u);
                DIUMPR_St[ctCtlInit] = selectBit;

                /* check if physical release by API is required */
                if ((DIUMPR_GetDIUMPR_Ctl(ctCtlInit) & (DIUMPR_RLS_PHY_BY_API_MSK | DIUMPR_RLS_PHY_EXCL_MSK)) == 0u)
                {
                    /* release not required, set bit immediately */
                    DIUMPR_St[ctCtlInit] |= DIUMPR_ACTV_CON_MSK;
                }
                else
                {
                    /* release required, set bit not immediately, but dependant on
                     * the status saved in the previous key-on cycle */
                    stSaved = (DIUMPR_GetPhyActvnCfg(ctCtlInit) > 0u);
                    selectBit = (uint8)(stSaved ? DIUMPR_ACTV_CON_MSK : 0u);
                    DIUMPR_St[ctCtlInit] |= selectBit;
                }
            }
        }
        else
        {
            /* reinitialization of DIUMPR_St[] */
            for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCFG; )  // increment is at inner loop
            {
                uint16 idxLck;

                /* do a limited number of actions per lock */
                DSM_LCK_START();
                for (idxLck = 0; ((idxLck < DIUMPR_NUM_MAX_RATIO_LOCK)&&(ctCtlInit < (uint)DIUMPR_NUMRATCFG)); idxLck++)
                {
                    if ((DIUMPR_GetDIUMPR_Ctl(ctCtlInit) & (DIUMPR_RLS_PHY_BY_API_MSK | DIUMPR_RLS_PHY_EXCL_MSK)) == 0u)
                    {
                        /* set bit PhyActv immediately (since release not required) and keep the bit NumRls untouched
                         * and reset the other bits in the state array */
                        DIUMPR_St[ctCtlInit] |= DIUMPR_ACTV_CON_MSK;
                        DIUMPR_St[ctCtlInit] &= (DIUMPR_RLS_NUM_MSK | DIUMPR_ACTV_CON_MSK);
                    }
                    else
                    {
                        /* if release required, set bit PhyActv not immediately, like bit NumRel, dependant on
                         * the status in the previous key-on cycle */
                        DIUMPR_St[ctCtlInit] &= (DIUMPR_RLS_NUM_MSK | DIUMPR_ACTV_CON_MSK);
                    }
                    /* increment outer loop index */
                    /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
                    ctCtlInit++;
                }
                DSM_LCK_END();
            }
        }
    }
#endif

    /* initialize index array with value/record index "unused" - unless ReInit case
         DSM_REINIT_IDLE [= 0u]  - fulfilled at start by reset of DSM_stReInit
         DSM_stReInit == DSM_REINIT_DIUMPR [= 10u]  when called from dsmaux_syc_reinit:DSM_ReInit */
    if ((uint)DSM_stReInit == DSM_REINIT_IDLE)
    {
        for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUM_GROUPS_SY; ctCtlInit++)
        {
            /* store in each index array element unused */
            DIUMPR_numIndGrp[ctCtlInit] = DIUMPR_NOTUSED;

            /* init of DIUMPR_rValRatMin[]=DIUMPR_RAT_MAX_VAL is not necessary
               because value not used when DIUMPR_numIndGrp[] = DIUMPR_NOTUSED */
        }
    }

#if (DFES_PDTC_SY > 0)
    /* especially during reinit - ensure, that states for PDTC driving cycle condition are reset  */
    DIUMPR_stEnaPDTC = 0;
/* Check if IUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
    DIUMPR_tiEngOpCumPDTC = 0;
    DIUMPR_tiVehSpdCumPDTC = 0;
    DIUMPR_tiIdlPDTC = 0;
#else
    DIUMPR_stPDTCDrvgCycOld = 0;
#endif
#endif

#if (DIUMPR_EVAPDEN_SY > 0)
    /* reset all evap denominator relevant variables */
    CLR_DIUMPR_stEvapDenCmpl;
/* Check if IUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
    DIUMPR_stEvapDen = FALSE;
    DIUMPR_stEvapMon = 0;
    DIUMPR_tiEngStrtCum = 0;
    DIUMPR_tiEvapDenEngStrtDelay = 0;
#else
    DIUMPR_stEvapDenCmplInh = 0;
    DIUMPR_stEvapDenCmplOld = 0;
    DIUMPR_stEvapDenCmplInhOld = 0;
    DIUMPR_stEvapMonCmpl = 0;
#endif /* (DIUMPR_DATAFROMCAN_SC == 0) */
#endif /* (DIUMPR_EVAPDEN_SY > 0) */

#if (DIUMPR_COLDSTARTDEN_SC > 0)
    /* reset all cold start denominator relevant variables */
    CLR_DIUMPR_stCldStrtDenCmpl;
/* Check if IUMPR data is not received from CAN */
#if (DIUMPR_DATAFROMCAN_SC == 0)
    DIUMPR_stCldStrtDen = FALSE;
    DIUMPR_stCldStrtMon = 0;
    DIUMPR_tiCldStrtDenEngStrtDelay = 0;
#else
    DIUMPR_stCldStrtDenCmplInh = 0;
    DIUMPR_stCldStrtDenCmplOld = 0;
    DIUMPR_stCldStrtDenCmplInhOld = 0;
    DIUMPR_stCldStrtMonCmpl = 0;
#endif /* (DIUMPR_DATAFROMCAN_SC == 0) */
#endif /* (DIUMPR_COLDSTARTDEN_SC > 0) */

#if (DIUMPR_DSTTRVLDSNCERST_SC == 1 )
    /* set the counter reference values to invalid */
    DIUMPR_lRef10m = DSMDUR_CTR_INVLD;
    DIUMPR_dstSnceDIUMPRRst = DIUMPR_dstSnceDIUMPRRstInt;
#endif /* (DIUMPR_DSTTRVLDSNCERST_SC == 1 ) */

#endif                        /* without functional IUMPR IUMPR_SY==0 - only empty call supported */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * DIUMPR_Clear() allows external users to trigger DIUMPR_ClearInt(). The real processing
 * takes place asynchronously in context of central cooperative DSM actor.
 *
 * \param
 *
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DIUMPR_Clear(void)
{
    /* a DAMOS bit variable is impossible
     * because we do not know the calling places of DIUMPR_Clear() */
    DIUMPR_stClearReq = 1;
}


/**
 ***************************************************************************************************
 * DIUMPR_Clear_Proc() processes DIUMPR_Clear()
 * This function clears all nonvolatile values calculated by DIUMPR
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param
 *
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void DIUMPR_Clear_Proc(void)
{
    if (DIUMPR_stClearReq != 0u)
    {
#if (IUMPR_SY > 0)
#if ((DIUMPR_NUMRATCLB > 0) || (DIUMPR_NUMRATCFG > 0))
    uint ctCtlInit;
#endif

    /* clear general denominator */
    DIUMPR_ctGenDenom = 0;

    /* clear ignition counter */
    DIUMPR_ctIgn = 0;
#if ((HEVPLINAVL_SC > 0) && (DIUMPR_FUENGOPERTI_SC > 0))
    DIUMPR_ctIgnFuEng = 0;
#endif

#if (DIUMPR_NUMRATCLB > 0)
    /* initialize all ratios of variant I */

    /* each IUMPR ratio is one logical unit (numerator+denominator)
     * and ratio clear must be consistent */
    for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCLB; ) // increment is at inner loop
    {
        uint16 idxLck;

        /* do a limited number of actions per lock */
        DSM_LCK_START();
        for (idxLck = 0; ((idxLck < DIUMPR_NUM_MAX_RATIO_LOCK)&&(ctCtlInit < (uint)DIUMPR_NUMRATCLB)); idxLck++)
        {
            /* clear numerator and denominator of IUMPR record */
            DIUMPR_ctNum[ctCtlInit] = 0;
            DIUMPR_ctDenom[ctCtlInit] = 0;

            /* increment outer loop index */
            /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
            ctCtlInit++;
        }
        DSM_LCK_END();
    }

#endif

#if (DIUMPR_NUMRATCFG > 0)
    /* initialize all ratios of variant II */

    /* each IUMPR ratio is one logical unit (numerator+denominator)
     * and ratio clear must be consistent */
    for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCFG; ) // increment is at inner loop
    {
        uint16 idxLck;

        /* do a limited number of actions per lock */
        DSM_LCK_START();
        for (idxLck = 0; ((idxLck < DIUMPR_NUM_MAX_RATIO_LOCK)&&(ctCtlInit < (uint)DIUMPR_NUMRATCFG)); idxLck++)
        {
            /* clear numerator and denominator of IUMPR record */
            DIUMPR_Num[ctCtlInit] = 0;
            DIUMPR_Den[ctCtlInit] = 0;

            /* increment outer loop index */
            /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
            ctCtlInit++;
        }
        DSM_LCK_END();
    }

#endif

#if (DIUMPR_500MD_SY == 1)
#if (DIUMPR_NUMSIGCLB > 0)
    /* initialize status of special 500 miles denominator */
    for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMSIGCLB; ctCtlInit++)
    {
        DIUMPR_st500MD[ctCtlInit] = 0;
    }
#endif
#if (DIUMPR_NUMRATCFG > 0)
    /* initialize status of special 500 miles denominator */
    for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCFG; ctCtlInit++)
    {
        DIUMPR_state500MD[ctCtlInit] = 0;
    }
#endif
    /* reset reference odometer value for next counter increment */
    DIUMPR_500MDlRef = 0;
#endif          /*  end 500MD condition (DIUMPR_500MD_SY == 1)*/

#if (DIUMPR_DSTTRVLDSNCERST_SC == 1 )
    /* set the counter reference values to invalid */
    DIUMPR_lRef10m = DSMDUR_CTR_INVLD;
    /* reset the IUMPR distance travelled */
    DIUMPR_dstSnceDIUMPRRstInt = 0;
    DIUMPR_dstSnceDIUMPRRst = DIUMPR_dstSnceDIUMPRRstInt;
#endif /* (DIUMPR_DSTTRVLDSNCERST_SC == 1 ) */

#endif          /* without functional IUMPR (IUMPR_SY==0) - only empty call supported */

        /* another request before resetting DIUMPR_stClearReq, is merged and regarded as processed */
        DIUMPR_stClearReq = 0;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *
 * DIUMPR_FcmClear -   Tester - Clear function of DIUMPR
 *
 *                  This function clears resets the counter for permanent DTCs
 *                  (to ensure, that after mode$04 request no immediate erasing takes place).
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param           void
 * \return          void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DIUMPR_FcmClear(void)
{
#if (IUMPR_SY > 0)

#if ((DIUMPR_NUMRATCLB > 0) || (DIUMPR_NUMRATCFG > 0))
    uint ctCtlInit;
#endif


    /* remove locks of ignition cycle counter and general denominator if not yet counted */
    if ((DIUMPR_stEnaDenom & DIUMPR_CNTIGN_MSK) == 0u)
    {
        DIUMPR_stEnaDenom &=(uint32)(~(DIUMPR_IGN_MSK | DIUMPR_INHIGN_MSK));
    }
    if ((DIUMPR_stEnaDenom & DIUMPR_CNTGEN_MSK) == 0u)
    {
        DIUMPR_stEnaDenom &=(uint32)(~(DIUMPR_DENOM_MSK | DIUMPR_INHGEN_MSK));
#if (DIUMPR_DATAFROMCAN_SC == 1)
        DIUMPR_stGenDenomInhOld = 0;
#endif
    }

#if ((HEVPLINAVL_SC > 0) && (DIUMPR_FUENGOPERTI_SC > 0)) /* remove lock of ignition cycle fueled engine counter */
    DIUMPR_stEnaDenom &=(uint32)(~DIUMPR_ST_INHIGNFUENG_MSK);
#endif

    /* remove locks due to mode07 visibility of EvapDenom, ColdStartDenom */
#if (DIUMPR_EVAPDEN_SY > 0)
#if (DIUMPR_DATAFROMCAN_SC == 0)
    DIUMPR_stEvapMon    &= (uint8)(~(DIUMPR_LCK_EVAPMON_MSK));
#else
    DIUMPR_stEvapMonCmpl    &= (~(DIUMPR_LCK_EVAPMON_CAN_MSK));
    DIUMPR_stEvapDenCmplInh = 0;
    DIUMPR_stEvapDenCmplInhOld = 0;
#endif
#endif

#if (DIUMPR_COLDSTARTDEN_SC > 0)
#if (DIUMPR_DATAFROMCAN_SC == 0)
    DIUMPR_stCldStrtMon &= (uint8)(~(DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_MSK));
#else
    DIUMPR_stCldStrtMonCmpl    &= (~(DIUMPR_CLDSTRTDEN_LCK_CLDSTRTMON_CAN_MSK));
    DIUMPR_stCldStrtDenCmplInh = 0;
    DIUMPR_stCldStrtDenCmplInhOld = 0;
#endif
#endif

#if (DIUMPR_NUMRATCLB > 0)
    for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCLB; ctCtlInit++)
    {
        /* if not yet counted remove locks derived from mode07 visibility,
           lock is stored with general xxx_INC_LCK_MSK for calibrated ratios */
        if ((DIUMPR_state[ctCtlInit] & DIUMPR_NUM_COUNTED_MSK) == 0u)
        {
            DIUMPR_state[ctCtlInit] &=(uint8)(~DIUMPR_NUMERATOR_INC_LCK_MSK);
        }
        if ((DIUMPR_state[ctCtlInit] & DIUMPR_DENOM_COUNTED_MSK) == 0u)
        {
            DIUMPR_state[ctCtlInit] &=(uint8)(~DIUMPR_DENOM_INC_LCK_MSK);
        }
    }
#endif

#if (DIUMPR_NUMRATCFG > 0)
    /* DIUMPR_St[] reset requires lock, otherwise the state of last DCY can survive
     * in local buffer of APIs */
    for(ctCtlInit=0; ctCtlInit < (uint)DIUMPR_NUMRATCFG; ) // increment is at inner loop
    {
        uint16 idxLck;

        /* do a limited number of actions per lock */
        DSM_LCK_START();
        for (idxLck = 0; ((idxLck < DIUMPR_NUM_MAX_RATIO_LOCK)&&(ctCtlInit < (uint)DIUMPR_NUMRATCFG)); idxLck++)
        {
            /* always reset pure mode07 lock information */
            DIUMPR_St[ctCtlInit] &=(uint8)(~(DIUMPR_LCK_DENOM_MSK));

            /* if not yet counted remove locks derived from mode07 visibility
               lock is stored with DIUMPR_LCK_DENOM_MSK - can also be set by API
               and then transferred to general xxx_INC_LCK_MSK
               NUM release from API reseted because tested flag is deleted by clear, too */
            if ((DIUMPR_St[ctCtlInit] & DIUMPR_NUM_COUNTED_MSK) == 0u)
            {
                /* reset mode07 lock stored in DIUMPR_st */
                /* reset numerator release stored in DIUMPR_st because lock might be caused by tester*/
                DIUMPR_St[ctCtlInit] &=(uint8)(~( DIUMPR_LCK_DENOM_MSK
                                                 |DIUMPR_NUMERATOR_INC_LCK_MSK
                                                 |DIUMPR_RLS_NUM_MSK));
            }
            if ((DIUMPR_St[ctCtlInit] & DIUMPR_DENOM_COUNTED_MSK) == 0u)
            {
                DIUMPR_St[ctCtlInit] &=(uint8)(~(DIUMPR_LCK_DENOM_MSK|DIUMPR_DENOM_INC_LCK_MSK));
            }

            /* increment outer loop index */
            /* MISRA RULE 14.2 VIOLATION: loop in loop structure to minimize lock time */
            ctCtlInit++;
        }
        DSM_LCK_END();
    }

#endif


#if (DFES_PDTC_SY > 0)
    /* clear "general denominator for permanent DTCs" state and counter. Retain the End of
       start condition. This condition will not be computed after a clear as the End of
       start condition for the General denom condition is not cleared. A T15 off
       will be required for the computation to start again. Hence, this bit is not
       reset on a clear request. An Engine start before clear will be used to compute
       the other conditions as this is more possible in a normal operation */
    DIUMPR_stEnaPDTC &= (uint8)DIUMPR_STRTEND_MSK;

#if (DIUMPR_DATAFROMCAN_SC == 0)
    DIUMPR_tiEngOpCumPDTC = 0;
    DIUMPR_tiVehSpdCumPDTC = 0;
    DIUMPR_tiIdlPDTC = 0;
#else
    DIUMPR_stPDTCDrvgCycOld = 0;
#endif
#endif

#endif /*(IUMPR_SY > 0)*/
/* empty call supported to make dfes_clear.c:DFES_Clear independent from IUMPR */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
