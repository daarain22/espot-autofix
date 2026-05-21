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
static void DFES_SyncData2EntrySt(uint8 idxEntry,
                            uint8  oldStEntry,
                            uint8  stData,
                            uint16 curDfcId);

__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * DFES_InitSyncEntrySt() initializes and synchronizes entry state with data state
 *
 * After a new allocation of the entry initial "state" values are inserted.
 * As a special case the initialization of restored PDTC entries is handled.
 * The data state dependency/influence is merged into the entry state.
 * [The expanded state ("multiplication" of parallel states) includes data/freeze influence.]
 *  This dependency is accepted to include all potential priority changes in one state ...]
 * The [effective] previous state "bgnScanEntrySt" is returned to detect state transitions.
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DFES_InitSyncEntrySt(uint8  idxEntry,
                           uint8  curDataReqSt,
                           uint16 curDfcId,
                           uint16 curOrder)
{
    uint8  prevStEntry;

    if ((curOrder & DFES_ORD_INIT_MSK) > 0u)
    {
        /*
         * Initialize entry
         * in case of PDTC restoring of an existing entry the entry state is
         * adjusted in DFES_PdtcRead() (only new entries handled here)
         */
        if ((curOrder & DFES_ORD_RST_PDTC_MSK) == 0u)
        {
            /* RESTORE_PDTC and NEW_ENTRY are exclusive events ! */
            DFES_InitNewEntry(idxEntry, curDfcId);
            /* overwrite "old" entry state - in this case no previous entry state exists
             * ensures update of DLC with any reached entry state  */

#if (DSM_EVT_TYP_NEW_ENTRY_CALL > 0)
            {
/* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                           expression here  */
                DSMAUX_EvtType Event =
                {
                    DSM_EVT_TYP_NEW_ENTRY,
                    /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                             expression here  */
                    (uint8)  idxEntry,
                    /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                             expression here  */
                    (uint16) curDfcId
                };
                DSM_EVT_TYP_NEW_ENTRY_FNC(Event);
            }
#endif
        }
#if (DSM_EVT_TYP_RESTORE_PDTC_CALL > 0)
        else
        {
            /* in case of PDTC restoring - entry state and numDFC already stored
             * no action requested - execute ROE call back (if configured) */

            {
                /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                           expression here  */
                DSMAUX_EvtType  Event =
                {
                    DSM_EVT_TYP_RESTORE_PDTC,
                    /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                             expression here  */
                    (uint8)  idxEntry,
                    /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                             expression here  */
                    (uint16) curDfcId
                };
                DSM_EVT_TYP_RESTORE_PDTC_FNC(Event);
            }
        }
#endif

        /* ensure that FLC / HLC get initialized
         * Even in case of PDTC restoration this is the assumed previous state */
        prevStEntry = DFES_ENTRYST_ERASED;  /* an entry existed already */
    }
    else
    {
        /* store last entrySt to detect changes (--> FLC / HLC initialization) */
        prevStEntry = DFES_entrySt[idxEntry];
    }

    /* merge data state into entry state (copied under lock i.e. consistent ...)
     * in case of PDTC state change already occurred -
     *    DFES_entrySt[idxEntry] used instead of prevStEntry */
    DFES_SyncData2EntrySt( idxEntry,
                           DFES_entrySt[idxEntry],
                           curDataReqSt,
                           curDfcId);

    if ((curOrder & DFES_ORD_INTL_SHDW_MSK) > 0u)
    /* shadow was requested in last interval */
    {
       if (DFES_GET_DLC_ENTRYTYPE_ST(DFES_entrySt[idxEntry]) == DEL_TRIG_CUST)
       /* customer delete handling is active, a failed result within same interval will init
        * ctDel later again */
       {
            uint8  numClass;
            numClass = DFES_GetFltCls(curDfcId);
            DFES_ctDel[idxEntry] = DFES_GetDelCyclesCust(numClass);
            DFES_chkSt[idxEntry] |= DFES_CYC_DLCINIT_MSK;

           /* NOTE: In Mx17 reset of aging counter was coupled to ctFrq++.
            * Since Shadow does no longer increment ctFrq,
            * reset of aging counter is coupled to delete counter handling now.
            * We do not evaluate DFES_CYC_DLCINIT_MSK for aging counter.
            */
           DFES_ClrAgingCtr(idxEntry);
       }

#if (DSM_EVT_TYP_SHADOW_LIMIT_CALL > 0)
        if ((curOrder & DFES_ORD_INTL_FAILD_MSK) == 0u)
        /* exclude intervals with failed result, because DSM_EVT_TYP_SHADOW_LIMIT_CALL
         * should be exclusive to DSM_EVT_TYP_STCHK_ERRDEB
         */
        {
            /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                       expression here  */
            DSMAUX_EvtType  Event =
            {
                DSM_EVT_TYP_SHADOW_LIMIT,
                /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                         expression here  */
                (uint8)  idxEntry,
                /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                         expression here  */
                (uint16) curDfcId
            };
            DSM_EVT_TYP_SHADOW_LIMIT_FNC(Event);
        }
#endif
    }

    return prevStEntry;
}


/**
 ***************************************************************************************************
 * DFES_InitNewEntry initializes data of an entry
 * Common MIL debouncing regarded at FLC decrement only
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_InitNewEntry(uint8 idxEntry, uint16 numDfc)
{

    if (numDfc != 0u)
    {
        uint8 numClass;
        /* initialze all DFC / fault class specific data */
        numClass = DFES_GetFltCls(numDfc);
        DFES_ctDef[idxEntry] = DFES_GetDefectDebCycles(numClass);
        DFES_ctManuDef[idxEntry] = DFES_GetManuDefectDebCycles(numClass);
        /* preliminary initialization of delete counter - depends on currently unknown entry state */
        DFES_ctDel[idxEntry] = DFES_GetDelCyclesSdw(numClass);
        /* remember entry sequence (for priority and tester output sorting) */
        DFES_SeqInsertNew(&DFES_idxSequence[0], idxEntry);

#if (DSM_FAULTSEQ_SY > 0)
        /* fault sequence is handled at check state, the init value of
         * shadow or suspected freeze frames is the invalid sequence number */
        DFES_faultSeq[idxEntry] = DFES_IDX_SEQ_EMPTY;
#endif
    }
    else
    {
        /* erase entry data - if no feasible DFC-Id passed */
        DFES_ctDef[idxEntry] = 0u;
        DFES_ctManuDef[idxEntry] = 0u;
        /* preliminary initialization of delete counter - depends on currently unknown entry state */
        DFES_ctDel[idxEntry] = 0u;
        /* remove the entry sequence */
        DFES_SeqInvalidate(&DFES_idxSequence[0], idxEntry);

    #if (DSM_FAULTSEQ_SY > 0)
        DFES_SeqInvalidate(&DFES_faultSeq[0], idxEntry);
    #endif
    }

    /* preliminary entry might get updated in two stages
     *  failed result triggers entrySt transition to pending
     *  data state adjusts the entrySt
     *  monitoring sets INIT_MSK possibly without following entrySt update,
     *  DFES_UpdtOrderState() will remove the entry due to DFES_ENTRYST_EMPTY
     */

    DFES_entrySt[idxEntry] = DFES_ENTRYST_EMPTY;
    /* to indicate valid data for any reader the DfcId is updated at the end only   */
    DFES_numDFC[idxEntry] = 0u;
    DFES_chkSt[idxEntry] = 0u;          /* initial value */

    /* initialize counters FLC, HLC ... */
    DFES_ctOk[idxEntry] = 0u;                    /* initialized in MIL Off state */
    DFES_ctManuOk[idxEntry] = 0u;
    /* reset the legacy counter state for MIL and SVS (to "not counted")*/
    DFES_stCounters[idxEntry] = DFES_CNT_NONE;   /* 0 for both counters ... */


    /* initialize failure record counters if available */
#if (DSM_FAILCNT_SY > 0)
    /* cycles in which a failure/fault reported */
    DFES_ctFail[idxEntry] = 0;
    /* cycles in which a pass reported and no failures/faults reported */
    DFES_ctPass[idxEntry] = 0;
    /* cycles in which no pass or failure/fault reported */
    DFES_ctNoTst[idxEntry] = 0;
#endif  /* DSM_FAILCNT_SY */

#if (DFES_EXTDFLT_SY > 0)
    /* initialize extended filter mask (visible) */
    DFES_stFltr[idxEntry] = 0;
#endif

    DFES_OutLamps[idxEntry] = 0;
    DFES_StateVisibility[idxEntry] = 0;

    /* initialize the aging counter, if present */
    DFES_ClrAgingCtr(idxEntry);

    /* reset configured duration counters  */
    DSMDur_RstDFESCntSel( (uint)idxEntry);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * DFES_SyncData2EntrySt()        synchronizes entry state with data state
 *
 * The expanded state ("multiplication" of parallel states) includes data/freeze influence.
 * This entry must exist (regarded as initialized); to include all potential priority changes
 * this function must be executed after taking the "bgnScanEntrySt".
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_SyncData2EntrySt(uint8 idxEntry,
                            uint8  oldStEntry,
                            uint8  stData,
                            uint16 curDfcId)
{
    /* synchronize Entry-State with latest data state
     * (important in case of "non_service_3_7_visible" entry states)
     *
     * After this exchange the entry state mirrors the requested data state
     * (the latest currently known state - at feedback lock see --> DFES_UpdtOrderState()
     *  a 2nd synchronization takes place)
     */

    if (oldStEntry < DFES_ENTRYST_PENDING)
    {
        /* if entry only exists due to freeze frame request here the entry could get deleted!
         */
        DFES_entrySt[idxEntry] = DFES_GetEntryStFromData(stData, oldStEntry);

#if (DSM_EVT_TYP_STCHNG_HEAL2DLT_CALL > 0)
        if(  (oldStEntry == DFES_ENTRYST_FRZONLY)               /* generalize to entry class! */
           &&(DFES_entrySt[idxEntry] == DFES_ENTRYST_ERASED)
        )
        {
            /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                       expression here  */
            DSMAUX_EvtType  Event =
            {
                DSM_EVT_TYP_STCHNG_HEAL2DLT,
                /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                             expression here  */
                (uint8)idxEntry,
                /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                                             expression here  */
                (uint16)curDfcId
            };
            DSM_EVT_TYP_STCHNG_HEAL2DLT_FNC(Event);
        }
#else
        PARAM_UNUSED(curDfcId);
#endif
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
