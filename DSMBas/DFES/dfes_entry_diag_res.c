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


/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - fault code memory (fcm) scan of all fcm entries and handling of trigger
 *                    conditions ==> handling of new released triggers.
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_Ord2CheckState(uint8 idxEntry, uint16 normOrder, uint16 numDfc);
static void DFES_OrdHandleTimeTrigger(uint8 idxEntry, uint16 numDfc, uint8 stTimeTrg);
static void DFES_OrdFlcMilCounting(uint8 idxEntry, uint16 numDfc, uint16 curOrder, uint8 numClass);
static void DFES_OrdFlcSvsCounting(uint8 idxEntry, uint16 numDfc, uint16 curOrder, uint8 numClass);
static void DFES_EnterConfirmed(uint8 idxEntry, uint16 numDfc);
static void DFES_ChkStTrgRoe(uint8 idxEntry, uint16 numDfc, uint16 checkStateOld,
                                uint16 checkStateNew, uint16 normOrder);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_UpdtEntryDiagRes()        merges intervals into current entry state
 *
 * All diagnostic result and all global trigger states are regarded to compute the resulting
 * entry state at the end of the regarded interval.
 * This includes all special cases like driving cycle change induced HLC counting ...
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_UpdtEntryDiagRes(  uint8  idxEntry,
                             uint8  stTimeTrg,
                             uint8  prevStEntry,
                             uint16 curDfcId,
                             uint16 curOrder)
{
    uint8  numClass;        /* calibrated fault class                                             */
    uint8  doFlcCnt;        /* local variable for performing FLC counting                         */
#if (DSMBAS_KEYONCYCFLCTRIG_SC > 0)
    uint8 trgId;            /* local variable for the trigger id                                  */
    uint8 trgIdManu;        /* local variable for the trigger id - Manu Fault                     */
#endif
    bool   enterPendTran;   /* transition into pending state takes place                          */
    uint16 locStCheck;      /* local copy of DFES_chkSt[]
                             * NOTE: some called sub-functions modify DFES_chkSt[] */

    /*
     * handles initialization of new entries and sets initial DFES_entrySt[] state
     * accumulates the result of last interval (cycle evaluation)
     *
     * similar conditions are computed here (and stored in DFES_chkSt[])
     */

    PARAM_UNUSED(prevStEntry);
    enterPendTran = FALSE;
    numClass = DFES_GetFltCls(curDfcId);

    /* handle check state - merge result of last [perhaps partial] interval
     * DFES_chkSt[idxEntry] contains updated results after execution
     */
    DFES_Ord2CheckState(idxEntry, curOrder, curDfcId);

    /* currently updated check state (from end of interval) is base for FLC/HLC counting */
    locStCheck = DFES_chkSt[idxEntry];

    /* at this position in code:
     *  - entry exists (at least initialized)
     *  - consistent result of regarded interval is available in curOrder
     *  - curDfcId and numClass are initialized
     */

    /*
     * reached scan processing stage:
     *   the order of the interval to be processed is available
     *   the reached driving cycle state is known (accumulated in   DFES_chkSt[idxEntry])
     * --> Event counting according driving cycle state is possible (FLC, HLCTime) */

    /* A failed interval result triggers "enterPending", because static evaluation of failed driving
     * cycle causes pending after timeMilOff in a failed cycle
     */
    if ((curOrder & DFES_ORD_INTL_FAILD_MSK) > 0u)
    {
        uint8 oldEntrySt;
        uint8 newEntrySt;

        oldEntrySt = DFES_entrySt[idxEntry];
        newEntrySt = DFES_ENTRY_TRANS_PEND(oldEntrySt);
        DFES_entrySt[idxEntry] = newEntrySt;

        if (newEntrySt != oldEntrySt)
        {
            enterPendTran = TRUE;
        }

        /* Each failed interval resets the DLC,
         * DFES_InitDlc() uses the new DFES_entrySt[] after pending transition */
        DFES_InitDlc(idxEntry, numClass);

        /* NOTE: In Mx17 reset of aging counter was coupled to ctFrq++.
         * Since Shadow does no longer increment ctFrq,
         * reset of aging counter is coupled to delete counter handling now.
         * We do not evaluate DFES_CYC_DLCINIT_MSK for aging counter.
         */
        DFES_ClrAgingCtr(idxEntry);
    }

    /* Handle counter FLC and HLC-time (and initialize FLC/HLC in service states)
       (only for speed up - avoid call if counting can be excluded)                    */
    if ((locStCheck & (DFES_CYC_CURLDF_MSK | DFES_CYC_OPPASSD_MSK)) > 0u)
    {
        /* handle  time trigger FLC and HLC  - if tested this operation cycle
         * DFES_CYC_OPFAILD_MSK does not imply tested bit of DFC_st!
         * assure tested for ok time debouncing inside DFES_OrdHandleTimeTrigger
         * In case of entering pending (start of confirmation) - treat as if time sampling was met
         * [adjustment sample jitter - and ensured handling of entry!] */
        if ((stTimeTrg > 0u) || (enterPendTran))
        {
            /* TrimeTrigger shall be handled and result available from this driving cycle
             * MIL and SVS debouncing handled - but for time trigger only */
            DFES_OrdHandleTimeTrigger(idxEntry, curDfcId, stTimeTrg);
        }
    }


    /*
     * Handle event trigger FLC counting
     * [DFES_CYC_DRVFAILD_MSK necessary instead of "interval - failed"
     * in order to avoid FSS problem: if fault vanishes before FLC trigger gets true ...
     * To reduce computation a reached counted prevents any further computation ...]
     *
     * try counting if
     * - failed this driving cycle (and trigger condition fulfilled)
     * - counter not already counted this driving cycle
     *
     * #if (DSMBAS_KEYONCYCFLCTRIG_SC > 0)
     * In case of DTRG_KeyOnCycleFLC, FLC counting(MIL/SVS) is based on DFES_CYC_OPFAILD_MSK
     * instead of DFES_CYC_DRVFAILD_MSK, to enable the counting of FLC once per Key-On cycle
     * #endif
     *
     */

    /* Initialize FLC counting status */
    doFlcCnt = 0;

    /* FLC counting for OBD counters(MIL) */
#if (DSMBAS_KEYONCYCFLCTRIG_SC > 0)
    /* Get the fault triggers for OBD counters(MIL) */
    trgId = DFES_GetFLCTrigger(numClass);

    /*If DTRG_KeyOnCycleFLC is the Fault trigger */
    if((trgId >= DSMAUX_CT_DTRG_DC) && (trgId < DSMAUX_CT_DTRG_KC))
    {
        if (((locStCheck & DFES_CYC_OPFAILD_MSK) > 0u) && ((locStCheck & DFES_CYC_FLCMILCNT_MSK) == 0u))
        {
            /* MIL counting */
            doFlcCnt |= (uint8) DFES_CNT_MIL_MSK;
        }

    }
    else
#endif
    {
        if (((locStCheck & DFES_CYC_DRVFAILD_MSK) > 0u) && ((locStCheck & DFES_CYC_FLCMILCNT_MSK) == 0u))
        {
            /* MIL counting */
            doFlcCnt |= (uint8) DFES_CNT_MIL_MSK;
        }
    }

    /* FLC counting for manufacturer counters(SVS) */
#if (DSMBAS_KEYONCYCFLCTRIG_SC > 0)
    /* Get the fault triggers for manufacturer counters(SVS) */
    trgIdManu = DFES_GetManuFLCTrigger(numClass);

    /*If DTRG_KeyOnCycleFLC is the Fault trigger */
    if((trgIdManu >= DSMAUX_CT_DTRG_DC) && (trgIdManu < DSMAUX_CT_DTRG_KC))
    {
        if (((locStCheck & DFES_CYC_OPFAILD_MSK) > 0u) && ((locStCheck & DFES_CYC_FLCSVSCNT_MSK) == 0u))
        {
            /* SVS counting */
            doFlcCnt |= (uint8) DFES_CNT_SVS_MSK;
        }

    }
    else
#endif
    {
        if (((locStCheck & DFES_CYC_DRVFAILD_MSK) > 0u) && ((locStCheck & DFES_CYC_FLCSVSCNT_MSK) == 0u))
        {
            /* SVS counting */
            doFlcCnt |= (uint8) DFES_CNT_SVS_MSK;
        }
    }

    /* Actual MIL/SVS FLC counting is done here */
    if((doFlcCnt & DFES_CNT_MIL_MSK) > 0)
    {
        /* Do the actual FLC MIL counting */
        DFES_OrdFlcMilCounting(idxEntry, curDfcId, curOrder, numClass);

    }

    if((doFlcCnt & DFES_CNT_SVS_MSK) > 0)
    {
        /* Do the actual FLC SVS counting */
        DFES_OrdFlcSvsCounting(idxEntry, curDfcId, curOrder, numClass);

    }

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_Ord2CheckState        accumulates scan intervals in operation- and driving cycle
 *
 * accumulates current interval results to key-on~ and driving cycle results
 * checks similar conditions (if interval passed && not already found)
 * executes ROE functionality (former check-state handled here; cycle evaluation)
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_Ord2CheckState(uint8 idxEntry, uint16 normOrder, uint16 numDfc)
{
    uint16 checkStateNew;
    uint16 checkStateOld;

    checkStateOld = DFES_chkSt[idxEntry];

    /* merge interval result to current checkState - contributing to current LDF,
     * operation cycle (failed, passed) and driving cycle (failed, passed) */

    /* clear current LDF state in order to update */
    checkStateNew  = (checkStateOld & (~DFES_CYC_CURLDF_MSK));
    checkStateNew |= (normOrder & DFES_ORD_INTL_LDF_MSK);    /* update LDF */
#if (DFES_ORD_INTL_LDF_MSK != DFES_CYC_CURLDF_MSK)
    #error >>>> current interval and checkstate bitpositions do not match!
#endif


    /* merge interval result to current operation- and driving- cycle */
    if ((normOrder & DFES_ORD_INTL_FAILD_MSK) > 0u)
    {
        checkStateNew |= (DFES_CYC_OPFAILD_MSK|DFES_CYC_DRVFAILD_MSK);

        if (normOrder & DFES_ORD_INTL_LDF_MSK)
        {
            checkStateNew |= DFES_CYC_LSTREPLDF_MSK;
        }
    }

    if ((normOrder & DFES_ORD_INTL_PASSD_MSK) > 0u)
    {
        checkStateNew |= (DFES_CYC_OPPASSD_MSK|DFES_CYC_DRVPASSD_MSK);

        if ((normOrder & DFES_ORD_INTL_LDF_MSK) == 0)
        {
            checkStateNew &= (~DFES_CYC_LSTREPLDF_MSK);
        }
    }

    /* handle similar conditions - unless already done */
    if ( ((checkStateNew & DFES_CYC_SIMCND_MSK) == 0) &&    /* still not set            */
         ((normOrder & DFES_ORD_INTL_PASSD_MSK) > 0u))      /* and passed this interval */
    {
        /* check for similar conditions only if not already reached this driving cycle -
         * and "passed" reported in last interval
         * store if positive result (to avoid further testing)
         * availability of freeze frame data checked in called function            */

        if (DFES_IsSimrCnd(idxEntry))
        {
            /* set marker if similar conditions reached */
            checkStateNew |= DFES_CYC_SIMCND_MSK;
        }
    }

#if (DSM_FAULTSEQ_SY > 0)
    if(  ((checkStateOld & DFES_CYC_CURLDF_MSK) == 0u)
       &&((checkStateNew & DFES_CYC_CURLDF_MSK) > 0u)
      )
    /* Rising edge of LDF detected, tested is not required.
     * Condition is equal to DSM_EVT_TYP_STCHNG_OK2ERR_CALL. */
    {
        DFES_SeqInsertNew(&DFES_faultSeq[0], idxEntry);
    }
#endif

    /* execute ROE callbacks before new DFES_chkSt[] is public */
    DFES_ChkStTrgRoe(idxEntry, numDfc, checkStateOld, checkStateNew, normOrder);

    /* update DFES_chkSt[idxEntry] with new interval results */
    DFES_chkSt[idxEntry] = checkStateNew;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * - DFES_OrdHandleTimeTrigger  executes time trigger (FLC and HLC) - no DLC time trigger!
 * Only called if DFC tested this operation cycle(!) [not driving cycle]
 *
 * The following constraints must be considered
 * - LDF change frequency must be slower than time trigger sampling frequency
 * - common MIL debouncing is not supported for time trigger (each DFC independently debounced)
 * - similar conditions are not supported for for healing with time trigger
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_OrdHandleTimeTrigger(uint8 idxEntry, uint16 numDfc, uint8 stTimeTrg)
{
    /* based on current LDF the trigger case is selected
     * common MIL debouncing is not considered for time trigger!
     * no special triggers (like similar conditions) are supported for time debouning
     * called only with passed/failed results but this does not always imply tested
     * */

    uint16 checkSt;
    uint8  numClass;

    checkSt = DFES_chkSt[idxEntry];
    numClass = DFES_GetFltCls(numDfc);

    /* currently faulty LDF leads to debouncing (event if not tested this key-on cycle)
     * [the "randomly" sampled LDF state is used for time debouncing;
     *  to get predictable results the LDF change frequency must be slower than the time trigger
     *  sampling frequency (--> Shannon: sampling frequency twice as fast as signal frequency)] */
    if ((checkSt & DFES_CYC_CURLDF_MSK) > 0u)
    {
        /* to implement "in a row" behavior the opposite counting result resets the counter
         * a healing time debouncing must get reset due to detected "time fault count event"
         * But don't reset if currently MIL is Off i.e. healing counter irrelevant */
        if ( ((uint) DFES_GetHLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
                 && (DFES_ctOk[idxEntry] > 0u))
        {
            /* Trigger condition state not regarded - in case of time feasible
             * updated only if "in a row" condition not already met */
            DFES_ctOk[idxEntry] = DFES_GetHealDebCycles(numClass);
        }

        /* faulty - FLC (MIL) might get decremented */
        if ( ((uint) DFES_GetFLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
             && DFES_stGetFLCTrigger(numClass)
           )
        {
            /* Only decrement counter if time trigger is set */
            if (stTimeTrg > 0u)
            {
                /* Decrement counter if not yet zero */
                if (DFES_ctDef[idxEntry] > 0u)
                {
                    DFES_ctDef[idxEntry]--;
                }
            }

            /* note: static evaluation; not only reaching zero but also initialized with 0 passes!
             * [only in case of time trigger] */
            if (DFES_ctDef[idxEntry] == 0u)
            {
                /* MIL-On state reached [or kept] - initialize MIL-Off counting
                 * independent which type of MIL healing debouncing is used! */
                DFES_EnterConfirmed(idxEntry, numDfc);
            }
        }

        /* faulty - FLC (SVS) might get decremented              */
        /* to implement "in a row" behavior the opposite counting result resets the counter
         * a healing time debouncing must get reset due to detected "time fault count event"
         * But don't reset if currently SVS is Off i.e. healing counter irrelevant */
        if ( ((uint) DFES_GetManuHLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
                 && (DFES_ctManuOk[idxEntry] > 0u))
        {
            /* Trigger condition state not regarded - in case of time feasible
             * updated only if "in a row" condition not already met */
            DFES_ctManuOk[idxEntry] = DFES_GetManuHealDebCycles(numClass);
        }

        if (    ((uint) DFES_GetManuFLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
             && DFES_stGetManuFLCTrigger(numClass)
           )
        {
            /* Only decrement counter if time trigger is set */
            if (stTimeTrg > 0u)
            {
                /* Decrement counter if not yet zero */
                if (DFES_ctManuDef[idxEntry] > 0u)
                {
                    DFES_ctManuDef[idxEntry]--;
                }
            }

            if (DFES_ctManuDef[idxEntry] == 0u)
            {
                /* SVS-On state reached [or kept] - initialize SVS-Off counting
                 * independent which type of SVS healing debouncing is used! */
                DFES_ctManuOk[idxEntry] = DFES_GetManuHealDebCycles(numClass);
            }
        }
    }
    else if ((checkSt & DFES_CYC_OPPASSD_MSK) > 0u)
    /* LDF == 0 i.e. Ok Event
     * explicitly check here for DFES_CYC_OPPASSD_MSK to assure ok result with DFC_st.tested
     */
    {
        /* to implement "in a row" behavior the opposite counting result resets the counter
         * a fault time debouncing must get reset due to detected "time healing count event"
         * But don't reset if currently MIL is On i.e. fault counter irrelevant */
        if ( ((uint) DFES_GetFLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
                 && (DFES_ctDef[idxEntry] > 0u))
        {
            /* Trigger condition state not regarded - in case of time feasible
             * updated only if "in a row" condition not already met */
            DFES_ctDef[idxEntry] = DFES_GetDefectDebCycles(numClass);
        }
       /* LDF not set - ok state gets time-counted [if calibrated this way...] */
        if (   ((uint) DFES_GetHLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
                /* time trigger */
                && DFES_stGetHLCTrigger(numClass)
                /* trigger fulfilled (currently always true) */
           )
        {
            /* do switching to service/healing state - from any pending state */
            DFES_entrySt[idxEntry] = DFES_ENTRY_TRANS_HEAL(DFES_entrySt[idxEntry]);
            if (DFES_ctOk[idxEntry] > 0u)
            {
                DFES_ctOk[idxEntry]--;
            }
            if (DFES_ctOk[idxEntry] == 0u)
            {
                /* MIL-Off reached - or
                 *
                 * initialize MIL-On counting
                 * independent which type of defect MIL debouncing is used! */
                DFES_ctDef[idxEntry] = DFES_GetDefectDebCycles(numClass);
                /* in case of counting the entry state already changed (see above) */
                DFES_entrySt[idxEntry] = DFES_ENTRY_TRANS_MOFF(DFES_entrySt[idxEntry]);
                /* in case of Event-MIL-ON trigger - allow re-computation of MIL-On
                 * i.e. "re-counting" of DFES_ctDef[] - event if event based!
                 * (if time-based MIL-On no harm done)
                 * --> local copies of DFES_chkSt[] in calling functions get invalid! */
                DFES_chkSt[idxEntry] &= (uint16) (~DFES_CYC_FLCMILCNT_MSK);
            }
        }

        /* to implement "in a row" behavior the opposite counting result resets the counter
         * a fault time debouncing must get reset due to detected "time healing count event"
         * But don't reset if currently SVS is On i.e. fault counter irrelevant */
        if ( ((uint) DFES_GetManuFLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
                 && (DFES_ctManuDef[idxEntry] > 0u))
        {
            /* Trigger condition state not regarded - in case of time feasible
             * updated only if "in a row" condition not already met */
            DFES_ctManuDef[idxEntry] = DFES_GetManuDefectDebCycles(numClass);
        }
        if (   ((uint) DFES_GetManuHLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)
                /* time trigger */
            && DFES_stGetManuHLCTrigger(numClass)
                /* trigger fulfilled (currently always true) */
           )
        {
            if (DFES_ctManuOk[idxEntry] > 0u)
            {
                DFES_ctManuOk[idxEntry]--;
            }
            if (DFES_ctManuOk[idxEntry] == 0u)
            {
                /* SVS Off reached - initialize SVS On counting
                 * independent which type of defect SVS debouncing is used! */
                DFES_ctManuDef[idxEntry] = DFES_GetManuDefectDebCycles(numClass);
                /* in case of Event-SVS-ON trigger - allow re-computation of SVS-On
                 * i.e. "re-counting" of DFES_ctManuDef[]; if time-based no harm done
                 * --> local copies of DFES_chlSt[] in calling functions get invalid! */
                DFES_chkSt[idxEntry] &= (uint16) (~DFES_CYC_FLCSVSCNT_MSK);
            }
        }
    }
    else
    {
        ;
    }

    /* update of entry state distributed - even called function  "DFES_EnterConfirmed()" */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_OrdFlcMilCounting      executes event FLC trigger counting (including common MIL debouncing)
 *
 * Event based counting limited to one count per driving cycle
 * Counting stored in DFES_chkSt to prevented multiple counting  (legacy DFES_stCounters[])
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_OrdFlcMilCounting(uint8 idxEntry, uint16 numDfc, uint16 curOrder, uint8 numClass)
{
    /* called when handling a "failed" interval (for robustness failed DCY) only
     * not called if already counted this driving cycle - checked by calling function!
     * decrement FLC unless already counted this driving cycle
     *
     * #if (DFES_COMMILDEB_SY == 1) the decrement continues from the minimum value of a group
     * [group: DFCs with the same representing DFC-Id (!= DFC_UNUSED/0)
     *  minimum: the most "advanced FLC of the group; the FLC value gets normalized -
     *           i.e. as if not counted this driving cycle]
     *  All DFCs in one group should have the same fault class - at least the same
     *  trigger and maximum FLC value.                                           */
    uint8 curCtDef;            /* current FLC counter [reused for ManuFLC]      */

    #if (DFES_COMMILDEB_SY > 0)
    uint8 idxGroupEntry;    /* iterator over all DFES entries for search     */
    uint16 groupDfc;        /* DFC associated with common MIL DFC group      */
    #endif

    /* determine whether FLC should be decremented
     *
     *      not counted this driving cycle      (evaluated in calling function)
     *      not already 0
     *      "Worst"/minimal FLC of DFCs with common MIL as FLC base [conditional]
     *
     *  execute for FLC (for OBD visible entries) and SVS (for all active entries)
     * */

    /* handle MIL debouncing FLC [OBD]
     *
     * basically:
     *         if event trigger [not time trigger] and
     *         this event trigger is set
     *
     * If HLC (healing counter) is time-based the strange state can occur that both counters
     * FLC and HLC try counting ("failed this cycle" - currently ok tested)
     * To ensure counting even if the failed result and the trigger do not overlap the counting based on
     * "failed this cycle" must be supported.
     * But in case of time based HLC this storing feature (FSS) together with time healing is not supported!
     * In case of time based HLC a failed result in the evaluated interval && trigger condition is
     * necessary for counting  */


    if(     (((uint) DFES_GetFLCTrigger(numClass) >= DSMAUX_CT_DTRG_TIME)     /* FLC Event Trigger - not time */
             && (DFES_stGetFLCTrigger(numClass)))                             /* and Trigger set to true  */

          &&(  ((uint)  DFES_GetHLCTrigger(numClass) >= DSMAUX_CT_DTRG_TIME)  /* HLC Event Trigger */
             ||(((uint) DFES_GetHLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)   /* HLC Time Trigger and */
                  &&((curOrder & DFES_ORD_INTL_LDF_MSK) > 0u))
                   /* counts if LDF set (DFES_OrdFlcMilCounting() called only if failed this cycle)
                    * such that no LDF from previous cycle causes FLC counting.
                    * [since dfes report without change is not reported the condition
                    *  "DFES_ORD_INTL_FAILD_MSK" can not be used;
                    *  "DFES_ORD_INTL_FAILD_MSK" as only condition doesn't cover a
                    *      single fault detection at start before trigger condition met.
                    *  Using DFES_ORD_INTL_FAILD_MSK | DFES_ORD_INTL_LDF_MSK is not exclusive to
                    *  time healing condition; therefore LDF "spikes" which are never sampled/scanned
                    *  will not lead to FLC counting!]
                    * Any LDF set during this cycle must be regarded if trigger condition set
                    * Any overlap with time triggered healing condition must be excluded   */
            )
      )
    {
        curCtDef = DFES_ctDef[idxEntry];
        if (curCtDef > 0u)
        {
    #if (DFES_COMMILDEB_SY > 0)
            /* initialize/overwrite  curCtDef  with the lowest DFES_ctDef[] value of all entries
             * which have the same representing DFC                                  */
            groupDfc = DFES_GetGrpRpr(numDfc);
            if (groupDfc > 0u) /* DFC_unused ignored              */
            {
                for (idxGroupEntry = 0u; idxGroupEntry < DFES_numEntries; idxGroupEntry++)
                {
/* MISRA RULE 12.4 VIOLATION: The right hand operand DFES_GetGrpRpr delivers a return value without side effects */
                    if(  (idxGroupEntry != idxEntry)                              /* not the current entry       */
                       &&(groupDfc == DFES_GetGrpRpr(DFES_numDFC[idxGroupEntry])) /* and same representative DFC */
                       &&(DFES_IS_PENDING_MILOFF_ENTRY_ST(DFES_entrySt[idxGroupEntry])) /* and in pending too    */
                      )
                    {
                        /* find lowest FLC -
                         * adjust if already counted and use this as start for decrement */
                        uint8 cmpCtDef;
                        cmpCtDef = DFES_ctDef[idxGroupEntry];

                        if ((DFES_chkSt[idxGroupEntry] & DFES_CYC_FLCMILCNT_MSK) != 0u)
                        {
                            /* entry was already decremented - correct by adding 1 for comparison */
                            cmpCtDef = cmpCtDef + 1u;
                        }
                        if (cmpCtDef < curCtDef)
                        {
                            curCtDef = cmpCtDef;
                        }
                    }
                }
                /* if 0 already reached - increment such that no additional check in case
                 * of  DFES_COMMILDEB_SY == 0  is necessary  outside of #if .. #endif    */
                if (curCtDef == 0u)
                {
                    curCtDef++;
                }
            }
    #endif
            /* avoid further counting attempts - remember counting */
            DFES_chkSt[idxEntry] |= DFES_CYC_FLCMILCNT_MSK;
            curCtDef--;
            DFES_ctDef[idxEntry] = curCtDef;
            /* legacy only - functional not necessary */
            DFES_stCounters[idxEntry] = DFES_FLCMIL_CT_DONE(idxEntry);
        }

        /* static 0 will also reach this state [but trigger condition is set] */
        if (DFES_ctDef[idxEntry] == 0u)
        {
            /* MIL-On state reached [or kept] - initialize MIL-Off counting
             * (independent of counting type)
             * this transition is activated only once per driving cycle because of DFES_CYC_FLCMILCNT_MSK */

            DFES_EnterConfirmed(idxEntry, numDfc);
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_OrdFlcSvsCounting      executes event FLC trigger counting (including common MIL debouncing)
 *
 * Event based counting limited to one count per driving cycle
 * Counting stored in DFES_chkSt to prevented multiple counting  (legacy DFES_stCounters[])
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_OrdFlcSvsCounting(uint8 idxEntry, uint16 numDfc, uint16 curOrder, uint8 numClass)
{
    /* called when handling a "failed" interval (for robustness failed DCY) only
     * not called if already counted this driving cycle- checked by calling function!
     *
     * #if (DFES_COMMILDEB_SY == 1) the decrement continues from the minimum value of a group
     * [group: DFCs with the same representing DFC-Id (!= DFC_UNUSED/0)
     *  minimum: the most "advanced FLC of the group; the FLC value gets normalized -
     *           i.e. as if not counted this driving cycle]
     *  All DFCs in one group should have the same fault class - at least the same
     *  trigger and maximum FLC value.                                           */
    uint8 curCtDef;            /* current FLC counter [reused for ManuFLC]      */

    #if (DFES_COMMILDEB_SY > 0)
    uint8 idxGroupEntry;    /* iterator over all DFES entries for search     */
    uint16 groupDfc;        /* DFC associated with common MIL DFC group      */
    #endif

    PARAM_UNUSED(numDfc); /* unused if (DFES_COMMILDEB_SY == 0) */

    /* determine whether FLC should be decremented
     *
     *      not counted this driving cycle
     *      not already 0
     *      "Worst"/minimal FLC of DFCs with common MIL as FLC base [conditional]
     *
     *  execute for FLC (for OBD visible entries) and SVS (for all active entries)
     * */

    /* equivalent handling for SVS as for MIL */
    if(     (((uint) DFES_GetManuFLCTrigger(numClass) >= DSMAUX_CT_DTRG_TIME)      /* FLC Event Trigger - not time */
             && (DFES_stGetManuFLCTrigger(numClass)))                               /* and Trigger set to true  */

          &&(  ((uint)  DFES_GetManuHLCTrigger(numClass) >= DSMAUX_CT_DTRG_TIME)  /* HLC Event Trigger */
             ||(((uint) DFES_GetManuHLCTrigger(numClass) < DSMAUX_CT_DTRG_TIME)   /* HLC Time Trigger and */
                     &&((curOrder & DFES_ORD_INTL_LDF_MSK) > 0u))
                     /* counts if LDF set (DFES_OrdFlcSvsCounting() called only if failed this cycle)
                      * such that no LDF from previous cycle causes ManuFLC counting.
                      * [since dfes report without change is not reported the condition
                      *  "DFES_ORD_INTL_FAILD_MSK" can not be used;
                      *  "DFES_ORD_INTL_FAILD_MSK" as only condition doesn't cover a
                      *      single fault detection at start before trigger condition met.
                      *  Using DFES_ORD_INTL_FAILD_MSK | DFES_ORD_INTL_LDF_MSK is not exclusive to
                      *  time healing condition; therefore LDF "spikes" which are never sampled/scanned
                      *  will not lead to FLC counting!]
                      * Any LDF set during this cycle must be regarded if trigger condition set
                      * Any overlap with time triggered healing condition must be excluded   */
            )
      )
    {
        curCtDef = DFES_ctManuDef[idxEntry];
        if (curCtDef > 0u)
        {
#if (DFES_COMMILDEB_SY > 0)
            /* initialize  curCtDef  with the lowest DFES_ctManuDef[] of all entries
             * which have the same representing DFC
             * [theoretically OBD might use time trigger, such that not initialized ...   */
            groupDfc = DFES_GetGrpRpr(numDfc);
            if (groupDfc > 0u) /* DFC_unused ignored              */
            {
                for (idxGroupEntry = 0u; idxGroupEntry < DFES_numEntries; idxGroupEntry++)
                {
                    /* MISRA RULE 12.4 VIOLATION: The right hand operand DFES_GetGrpRpr delivers
                       a return value without side effects                                                       */
                    if(  (idxGroupEntry != idxEntry)                              /* not the current entry       */
                       &&(groupDfc == DFES_GetGrpRpr(DFES_numDFC[idxGroupEntry])) /* and same representative DFC */
                       &&(DFES_entrySt[idxGroupEntry] >= DFES_ENTRY_IS_ACTIVE)    /* and active entry            */
                      )
                    {
                        /* find lowest Manufacturer  FLC -
                         * adjust if already counted and use this as start for decrement  */
                        uint8 cmpCtDef;
                        cmpCtDef = DFES_ctManuDef[idxGroupEntry];

                        if ((DFES_chkSt[idxGroupEntry] & DFES_CYC_FLCSVSCNT_MSK) != 0u)
                        {
                            /* entry was already decremented - correct by adding 1 for comparison */
                            cmpCtDef = cmpCtDef + 1u;
                        }
                        if (cmpCtDef < curCtDef)
                        {
                            curCtDef = cmpCtDef;
                        }
                    }
                }
                /* if 0 already reached - increment such that no additional check in case
                 * of DFES_COMMILDEB_SY == 0  is necessary; decrement can be executed */
                if (curCtDef == 0u)
                {
                    curCtDef++;
                }
            }
#endif
            /* avoid further counting attempts - remember counting */
            DFES_chkSt[idxEntry] |= DFES_CYC_FLCSVSCNT_MSK;
            curCtDef--;
            DFES_ctManuDef[idxEntry] = curCtDef;
            /* legacy only - functional not necessary */
            DFES_stCounters[idxEntry] = DFES_FLCSVS_CT_DONE(idxEntry);
        }
        if (DFES_ctManuDef[idxEntry] == 0u)
        {
            /* SVS-On state reached [or kept] - initialize SVS-Off counting */
            DFES_ctManuOk[idxEntry] = DFES_GetManuHealDebCycles(numClass);
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_EnterConfirmed() executes entrySt change due to ctDef==0
 *
 *
 * \param
 * \param
 * \param
 * \return
 * \retval
 * \seealso
 * \usedresources
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_EnterConfirmed(uint8 idxEntry, uint16 numDfc)
{
    uint8 numClass;
    uint8 oldEntrySt;
    uint8 newEntrySt;

    numClass = DFES_GetFltCls(numDfc);

    /* MIL-On state reached [or kept] - initialize MIL-Off counting
     * independent which type of MIL healing debouncing is used! */
    DFES_ctOk[idxEntry] = DFES_GetHealDebCycles(numClass);

    oldEntrySt = DFES_entrySt[idxEntry];
    newEntrySt = DFES_ENTRY_TRANS_CONF(oldEntrySt);
    DFES_entrySt[idxEntry] = newEntrySt;

    if (    DFES_IS_CONF_ENTRY_ST(newEntrySt)       /* reaching confirmed state */
        && (! DFES_IS_CONF_ENTRY_ST(oldEntrySt)))   /* from non confirmed state */
    {
        /* Filter fault class zero(0), Tester invisible, static disabled  */
        /* UDS.DTC = 0(when DSM2AUTOSAR_DCMIF_SC = 1) DFCs                */
#if((DSM2AUTOSAR_DCMIF_SC == 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
        if(isDTCfiltered(numDfc) == FALSE)
#endif
        {
            DFES_ISORcntCnfDFC = numDfc;
            if (DFES_ISOFrstCnfDFC == DFC_UNUSED)
            {
                DFES_ISOFrstCnfDFC = numDfc;
            }
        }

        #if (DSM_EVT_TYP_STENTRY_CONFIRMED_CALL > 0)
        {
            /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                       expression here  */
            DSMAUX_EvtType  Event =
            {
                DSM_EVT_TYP_STENTRY_CONFIRMED,
                /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                             expression here  */
                (uint8)idxEntry,
                /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                             expression here  */
                (uint16)numDfc
            };
            DSM_EVT_TYP_STENTRY_CONFIRMED_FNC(Event);
        }
        #endif
    }

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_ChkStTrgRoe() calls response on event callbacks based on checkstate transitions.
 *
 * \param   idxEntry; entry index for DSMAUX_EvtType
 * \param   numDfc; because DFES_numDFC[] is not yet updated
 * \param   checkStateOld; previous checkSt (edge detection)
 * \param   checkStateNew; next checkSt (edge detection)
 *
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_ChkStTrgRoe(uint8 idxEntry, uint16 numDfc, uint16 checkStateOld,
                               uint16 checkStateNew, uint16 normOrder)
{
    /* usage of parameters depends on responseOnEvent configuration */
    PARAM_UNUSED(idxEntry);
    PARAM_UNUSED(numDfc);
    PARAM_UNUSED(checkStateOld);
    PARAM_UNUSED(checkStateNew);
    PARAM_UNUSED(normOrder);

#if (DSM_EVT_TYP_TSTFLAG_ERR_CALL > 0)
    if(  ((checkStateOld & (DFES_CYC_OPFAILD_MSK | DFES_CYC_OPPASSD_MSK)) == 0u)
       &&((checkStateNew & DFES_CYC_OPFAILD_MSK) > 0u)
      )
    /* rising edge at failed this operation cycle - supposed not tested previously
     * checkstate initialized as 0 - therefore entering DFES is regarded as rising tested too */
    {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_TSTFLAG_ERR,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            (uint16)numDfc
        };
        DSM_EVT_TYP_TSTFLAG_ERR_FNC(Event);
    }
#endif

#if (DSM_EVT_TYP_TSTFLAG_OK_CALL > 0)
    if(  ((checkStateOld & (DFES_CYC_OPFAILD_MSK | DFES_CYC_OPPASSD_MSK)) == 0u)
       &&((checkStateNew & (DFES_CYC_OPFAILD_MSK | DFES_CYC_OPPASSD_MSK)) == DFES_CYC_OPPASSD_MSK)
      )
    /* rising edge at passed this operation cycle - supposed not failed up to now
     * [in case of passed and failed in last interval the ERR event will be reported]
     * checkstate initialized as 0 - therefore entering DFES is regarded as rising tested too
     * Entering a suspected freezeframe or shadow event will create this report (if tested) */
    {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_TSTFLAG_OK,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            (uint16)numDfc
        };
        DSM_EVT_TYP_TSTFLAG_OK_FNC(Event);
    }
#endif

#if (DSM_EVT_TYP_STCHNG_OK2ERR_CALL > 0)
    if(  ((checkStateOld & DFES_CYC_CURLDF_MSK) == 0u)
       &&((checkStateNew & DFES_CYC_CURLDF_MSK) > 0u)
      )
    /* rising edge at LDF */
    {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_STCHNG_OK2ERR,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            (uint16)numDfc
        };
        DSM_EVT_TYP_STCHNG_OK2ERR_FNC(Event);
    }
#endif

#if (DSM_EVT_TYP_STCHNG_ERR2OK_CALL > 0) || (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
    if(   (  ((checkStateOld & DFES_CYC_CURLDF_MSK) > 0u)
           &&((checkStateNew & DFES_CYC_CURLDF_MSK) == 0u)
           /* and not ok due to clear request
            * no transition or (no global clear and no API clear request) */
           &&(((normOrder & DFES_ORD_TRAN_MSK) == 0u)
               || ((DSMAUX_stTranGlbJob != DSM_TRAN_CLEAR) &&
                  ((normOrder & DFES_ORD_CLR_IND_MSK) == 0u))
             )
          )
      )
    {

#if (DSM_EVT_TYP_STCHNG_ERR2OK_CALL > 0)
        {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_STCHNG_ERR2OK,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            (uint16)numDfc
        };
        DSM_EVT_TYP_STCHNG_ERR2OK_FNC(Event);
        }
#endif

#if (DSM_EVT_TYP_STCHNG_ERR2OK_ACT_CALL > 0)
        {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_STCHNG_ERR2OK_ACT,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                         expression here  */
            (uint16)numDfc
        };
        DSM_EVT_TYP_STCHNG_ERR2OK_ACT_FNC(Event);
        }
#endif

    }
#endif

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

