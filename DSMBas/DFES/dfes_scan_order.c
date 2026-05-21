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
 *              DSM - fault event storage (DFES) scan order buffers of all DFES entries and
 *                    calls processing functions if something has changed.
 *                    Trigger changes as well as transition phases (clear, re-init) are
 *                    treated.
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


/* local defines */
/* determines scan frequency versus computation time */
#define DFES_SCANS_PER_CALL     (4u)


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__dsm__20ms__RAM__x8__START
static uint8 DFES_ctScanEntries; /* used to detect a complete scan pass over all entries       */
static uint8 DFES_ctScanOrder;   /* iterator over all entries - currently scanned              */
static uint8 DFES_ctTimeTrig;    /* counts time trigger evaluation - to handle all entries     */
__PRAGMA_USE__dsm__20ms__RAM__x8__END


#if (DFES_PDTC_SY > 0)
__PRAGMA_USE__dsm__20ms__RAM__x8__START
/* Flag to detect if any entry did an OBD-DCY transition (following an Init or ReInit) */
static bool DFES_anyEntryInNewDCy;
__PRAGMA_USE__dsm__20ms__RAM__x8__END

/* Variable to "remember" the status of PDTC-MinTrip condition from the current driving cycle at
 * least until all the DFES entries are evaluated at the start of the next DCY. The original
 * variable computed in DIUMPR i.e. DIUMPR_stEnaPDTC is stored in RAM and hence, the status from
 * current cycle would not survive until the information is consumed to update the DFES entries in
 * the next cycle. So, a private, non-volatile copy is necessary/used. */
MEMLAY_USE_ENVRAM(static bool, DFES_stMinTrip);
#endif


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static bool DFES_TakeOrderInterval(uint8 idxEntry,
                            uint8  stCenInit,
                            uint16 * PtrDfcId,
                            uint16 * PtrOrder,
                            uint8  * PtrDataReqSt);

static void DFES_UpdtOrderState(uint8  idxEntry,
                                uint8  bgnScanEntrySt,
                                uint8  curDataReqSt,
                                uint16 curOrder,
                                uint16 curDfcId);

static void DFES_OrdHlcCounting(uint8 idxEntry, uint8 numClass);
static void DFES_CycleTransDlc(uint8 idxEntry, uint16 numDfc);
static void DFES_HandleEntryStTrans(uint8 idxEntry, uint16 numDfc, uint8 oldEntrySt);
#if (DFES_PDTC_SY > 0)
static void DFES_UpdtEntryMinTrip(uint8 idxEntry);
#endif
static void DFES_UpdLegacyStates(uint8 idxEntry);
static void DFES_CycleTransCheckSt(uint8 idxEntry, uint8 numClass);
static void DFES_HandleClearReq(uint8 idxEntry, uint8* clearROETrig);

__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/*
 * general remarks:
 *
 * Naming should follow camel notation except module name DFES_ as prefix.
 *
 * The general "scan task" is treated here with all special cases; in order to
 * get some structure into this lengthy task "only once called" subroutines are used.
 * Instead of using parameter passed by reference global variables are used.
 * (Since all these variables are only written by this "DSM thread" no conflict is possible.)
 * In order to allow a top level overview the functionality and the accessed variable are mentioned
 * at each calling (functions called only once...)
 *
 * During execution bit masks are heavily used (allowing parallel evaluation of multiple conditions).
 * For each type of information a bit encoded macros are defined (and used)
 *   DFES_ORD_* encoding of order info     DFES_stOrdImdt[]
 *   DFES_CYC_* encoding of cycle state    DFES_chkSt[]
 * In case of bit combinations each single bits shall be mentioned within the code,
 * such that a fast lookup for bit usage can be done.
 * (Defined combinations leads to nested searches ...)
 *
 * constraints between bit encoding of different information types are checked below:
 * (or in dfes_prot.h)
 * */
#if (DFES_ORD_INTL_LDF_MSK != DFES_CYC_CURLDF_MSK)
/* for easy copy both should use the same bit position (bit 0 for easy UDS encoding) */
#error " encoding mismatch of LDF in DFES_stOrdImdt[] versus DFES_chkSt[]"
#endif


/**
 ***************************************************************************************************
 * This function is scheduled periodically.
 * 20ms scheduling is arbitrary, but must be serialized to monitoring and DFES_100ms().
 * It determines the priority sampling/evaluation frequency.
 *
 * If DFES_PDTC_SY > 0: Then this process must be serialized also to DSMAux postdrv handling process
 * and must be scheduled fast enough to execute at least once before postdrive handling is left,
 * either due to ReInit or due to shutdown.
 *
 * This function scans through the DFES order buffers. If an order buffer is found which contains
 * changes this will be processed and the order task is cleared.
 *
 * A static loop variable assures that in case of multiple active orders
 * one entry after the other is processed.
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources    Order buffer (atomic protected) all other things are only cooperative processed
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_Proc_Orders(void)
{
    /* controls the execution of  "single DFES entry scan"
     * during predrive, drive and postdrive
     * [case re-init, init and clear (in communication with DSMAux) supported]
     * */
    __PRAGMA_USE__dsm__20ms__RAM__x8__START
    static uint8 DFES_idxCompress; /* entry for which DFES_idxSequence[] might get decremented
                                      [if predecessor number not used]                      */
    __PRAGMA_USE__dsm__20ms__RAM__x8__END

    uint8 calls;    /* iterator over all DFES_ScanOrder() invocations */

#if (DFES_PDTC_SY > 0)
    /* If postdrive is in progress, then remember "MinTrip condition achieved" status for the current
     * DCY in non-volatile variable so that it can be used also at the start of the next DCY to update
     * the DFES entries. In case of FCM clear, DIUMPR_stEnaPDTC would be already reset, so it can be
     * used to update DFES_stMinTrip directly without any special handling */
    if((DSM_stPostDrive != DSM_PSTDRV_IDLE) && (DSM_stPostDrive != DSM_PSTDRV_BLOCKED))
    {
        if((DIUMPR_stEnaPDTC & DIUMPR_DENOM_MSK) > 0U)
        {
            DFES_stMinTrip = TRUE;
        }
        else
        {
            DFES_stMinTrip = FALSE;
        }
    }

    /* If ALL entries have gone through the new driving cycle transition (i.e., OKCyc and MinTrip condition evaluated
     * for all relevant(i.e., "erased PDTC) entries AND any retriggering of "missed" clear requests or reprogramming
     * handling are completed, then trigger one more storage to EEP so that the entries which were healed recently can
     * be updated immediately in the EEP as well. The condition ((DSM_stPostDrive == DSM_PSTDRV_IDLE) &&
     * (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)) ensures that no central transitions are currently in progress, either
     * triggered in a usual way or due to the earlier mentioned retriggered clear requests/reprogramming.
     * Note: The flag DFES_anyEntryInNewDCy is set as soon as one DFES entry is through a new DCY transition. But this
     * combined with (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE) ensures that all DFES entries have been processed for the
     * DCY transition after a re-init. In case of Init, the very execution of this cyclic process is proof enough that
     * all entries are handled. */
    if(    (DFES_anyEntryInNewDCy != FALSE)
        && ((DSM_stPostDrive == DSM_PSTDRV_IDLE) && (DSMAUX_stTranGlbJob == DSM_TRAN_IDLE))
        && (DFES_stRepClrDtcOriginAftPwrFail == 0U)
        && (DFES_stRepClrAftPwrFail == FALSE)
        && (DFES_stPrgEvt == FALSE)
#if (DSM2SG_EXCH_SC > 0)
        && (DFES_stECUExch == FALSE)
#endif
      )
    {
        /* Set flag to indicate EEP storage is required */
        DFES_PDTCStore = 1U;

        /* Reset the flag so that the EEP update trigger due to erased PDTCs is set only once per DCY => Measure
         * to protect against EEP write requests continuously */
        DFES_anyEntryInNewDCy = FALSE;

        /* Not necessary to reset here since it will not be used anymore in this DCY and will be updated at post drive
         * later. Reset it nevertheless just to feel safe */
        DFES_stMinTrip = FALSE;
    }
#endif

    DFES_idxCompress++;
    if (DFES_idxCompress >= DFES_numEntries)
    {
        DFES_idxCompress = 0;
    }
    DFES_SeqTryCompress(&DFES_idxSequence[0], DFES_idxCompress);

#if (DSM_FAULTSEQ_SY > 0)
    DFES_SeqTryCompress(&DFES_faultSeq[0], DFES_idxCompress);
#endif

    /* scan (DFES_SCANS_PER_CALL) entries per call (see #define above)
     * [if requested a better measurement of computational effort could be used
     *  like {active entries treated | entries depending on change ...}
     *  */
    for (calls = DFES_SCANS_PER_CALL; calls > 0u; calls--)
    {
        /* iterate over entries - ensure feasible index
         *    DFES_ctScanOrder      selected DFES entry to be handled
         *    TIME_TRIGGER_EXECUTE  will return true if time trigger has to be executed
         * */
         /* after calling this function the iterator DFES_ctScanOrder is a feasible entry index
         * after power-on the iterator starts with 0 [see function DFES_OrderIterateEnd()]
         * all entries are scanned with same frequency (no jump of DFES_ctScanOrder allowed!)  */
        if (DFES_ctScanOrder >= DFES_numEntries)
        {
            DFES_ctScanOrder = 0u;
        }


        /* iterate over all entries;
         * add time trigger request if necessary (all 200ms derived from calling 20ms task)
         * Central initialization is not considered here - last parameter is 0
         */
        DFES_ScanOrder(DFES_ctScanOrder, DFES_ctTimeTrig, 0u );

        /* if timer trigger reached - scan all entries once with "time trigger" equals TRUE
         * i.e. condition  (DFES_ctTimeTrig > 0)
         * [DFES_ctTimeTrig is initialized with  DFES_numEntries
         *  when a 200ms delay finishes;
         *  DFES_ctTimeTrig ensures that each entry is scanned once.] */
        if (DFES_ctTimeTrig > 0u)
        {
            DFES_ctTimeTrig--;
        }

        /* iterate - executed after scanning in order to start with 1st entry [index 0]
         * overflow not expected and harmless - feasible range ensured at start of scanning  */
        DFES_ctScanOrder++;
        if (DFES_ctScanEntries < DFES_numEntries)
        {
            DFES_ctScanEntries++;
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Each DFES_ScanOrder() evaluates one interval considering all diagnostic changes
 * within this interval (even only changes on triggers).
 * All relevant properties - especially the entry state is computed based on this interval.
 * Cycle transition and clear requests are executed logically at the end of the interval.
 *
 * \param            uint8 idxEntry     determines the entry to be handled
 * \param            uint8 stTimeTrg    indicates that a time trigger shall be executed
 *                                          (if calibrated for the handled entry)
 * \param            uint8 stCenInit    indicates that a cycle transition shall be executed
 * \return           void               result consists in global changes (entry processed)
 * \seealso
 * \usedresources    Order buffer (atomic protected) all other things are only cooperative processed
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_ScanOrder(uint8 idxEntry, uint8 stTimeTrg, uint8 stCenInit)
{
    uint16 curDfcId;     /* DFC-Id of regarded DFC (entry might preemptive replaced during call) */
    uint16 curOrder;     /* current order                                                        */
    uint8  curDataReqSt; /* [time consistent] copy of data state within order                    */
    uint8  clearROETrig; /* control byte for ROEs concerning FCM clear which shall be triggered  */
    bool   stProcOrd;    /* order processing is allowed */

    /* Initialize values (just to avoid compiler warning about potentially uninitialized values) */
    curDfcId = 0u;
    curOrder = 0u;
    curDataReqSt = 0u;
    clearROETrig = 0u;

    /*
     * Overview:
     *
     * One accumulated interval is evaluated at each invocation.
     * DFC reports accumulate passed and failed reports into the interval.
     * This interval may be a subset of the last scan period in case of an "transition" event:
     *  An artificial time event at which "something" happened with the reporting DFC.
     *  These special events in time are clear requests or cycle transition events.
     *  Using this approach the DFC reports can be uniquely mapped to a cycle, differentiating
     *  reports before or after clearing. So a consistent DFES and DFC state
     *  will be reached after all events are scanned (synchronized with external event).
     * The context must ensures that globals inputs are valid during the scan computation.
     * [Trigger events, transition states, clear intentions and driving cycle state]
     *
     * Detailed overview
     * merge last interval [including global trigger input]
     *
     * consistent order is taken from order buffer
     *
     *  I)      If necessary a new entry is initialized
     *
     *  II)     The result[s] of last interval are accumulated in the check state
     *
     *  III)    indicator debounce counter (FLC, HLC) are updated
     *          [if requested via DCY transition: execute event HLC update]
     *
     *  IV)     Entry state is updated according these results/inputs
     *
     *  V)      If requested [transition] execute requested order (cycle transition, clear req.)
     *          [transition leads via DLC handling to clear requests too]
     *          accumulate delete request [immediate delete, no clear due to trigger calibration]
     *
     *  Feedback to order buffer
     *  (new results during computation or 2nd part of interval might lead to immediate "re-entering")
     *
     * Information about current entry handling is immediately entered by the sub modules.
     * The changes between the old state and the new one are analyzed and feed back to the order.
     * [including entry erasing]
     *
     * The global states can always be accessed via index idxEntry (iterator).
     * The iterator must scan all entries without any exception.
     * (Even inactive entries are handled for executing ClearAllAndInit requests...)
     * */

    /* Take order from order buffer (and remove order from global state)
     * In case of a split interval only the "normalized" interval (i.e. the 1st part) is returned.
     * If no scan is possible - no evaluation [0u returned].
     */
    stProcOrd = DFES_TakeOrderInterval( idxEntry,
                                        stCenInit,
                                        &curDfcId,
                                        &curOrder,
                                        &curDataReqSt);

    /* During active transition (ReInit|Clear) only one single transition of active
     * entries is scanned.
     * To enable resetting/clearing of unused erased entries the "else" action must be executed.
     * Therefore the unused entries are handled even during transition execution.
     * (In order to catch the DFES_CLEAR_ALL_INIT case ...)                   */
    if (curDfcId != DFC_UNUSED)     /* active entry                           */
    {
        if (stProcOrd)              /* order processing is allowed            */
        {
            uint8  bgnScanEntrySt;  /* entry state at the start of scanning   */
            uint8  numClass;        /* fault class of regarded DFC            */


            numClass = DFES_GetFltCls(curDfcId);

            /* Execute initialization (remaining code assumed existing states/values
             * which includes
             *      - initialization of state variables in case of newly allocated entry
             *      - initialization of restored PDTCs
             *      - merging of [independent] data state into DFES_entrySt[]
             *
             * returns the starting/previous entry state for transition detection
             */
            bgnScanEntrySt = DFES_InitSyncEntrySt( idxEntry,
                                                      curDataReqSt,
                                                      curDfcId,
                                                      curOrder);

            /* Update entry state according diagnostic results of last interval.
             * Regard global trigger condition for counting/debouncing warning indicator.
             * Assure initialization of FLC and HLC counters.
             *
             * After execution of this function the DFES entry reflects
             * the state which is reached at the end of the observed interval.
             * FLC and HLC are updated and the reached entry state is set.
             */
            DFES_UpdtEntryDiagRes(  idxEntry,
                                      stTimeTrg,
                                      bgnScanEntrySt,
                                      curDfcId,
                                      curOrder);

            /* Handle clear --> do not evaluate entrySt transition due to FLC/HLC counters afterwards.
             * --> but entry cannot immediately reach PDTC due to selection at DFES_PDCWrite().
             *
             * HLC-cycle is exclusive to clear handling, so API clear can enter
             * PDTC before HLC-cycle leaves milOn
             *
             * API clear and DFES_stClearOrder might happen together.
             */
            if(  ((curOrder & DFES_ORD_TRAN_MSK) > 0u)
                 /* in transition */
               &&((DSMAUX_stTranGlbJob == DSM_TRAN_CLEAR) || ((curOrder & DFES_ORD_CLR_IND_MSK) > 0u))
                 /* AND clear Request (central or API) */
              )
            {
                /* handle API clear request */
                if ((curOrder & DFES_ORD_CLR_IND_MSK) > 0u)
                {
                    /* request erasing of entry */
                    DFES_entrySt[idxEntry] = DFES_ENTRYST_EMPTY;
                    clearROETrig |= DFES_CLEAR_ROE_DFC_MSK;
                    clearROETrig |= DFES_CLEAR_ROE_ENTRY_MSK;
                }

                /* handle clear requests derived from DFES_stClearOrder */
                DFES_HandleClearReq(idxEntry, &clearROETrig);
            }
            else
            {
                /* handle general book keeping --> DFES_HandleEntryStTrans() and
                 * handle ReInit/Cycle transition                         */


                if(  (((curOrder & DFES_ORD_TRAN_MSK) > 0u) || (stCenInit > 0u))
                     /* in transition (distributed or central)*/
                   &&((DSMAUX_stTranGlbJob == DSM_TRAN_REINI) || (stCenInit > 0u))
                     /* AND initialization request (reinit OR central init) */
                   &&(DSMAUX_stDCy == DSMAUX_DCY_COMPLETE)
                     /* AND an evaluation cycle [OBD driving cycle] has ended */
                  )
                {
                    /* handle [re] initialization of driving cycle
                     * PDTC ok cycle and event healing are limited to driving cycle! */

                    /* aging counter counts driving cycles
                     * with at least one passed but no failed results */
                    if ((DFES_chkSt[idxEntry] & (DFES_CYC_DRVFAILD_MSK | DFES_CYC_DRVPASSD_MSK)) ==
                                                            (DFES_CYC_DRVPASSD_MSK))
                    {
                        DFES_IncAgingCtr(idxEntry);
                    }

                    /* event HLC and the "OKCyc" condition for erasing the PDTCs from Srv$0A after FCM clear are handled
                     * (DCY transitional counting, since information is only available at end of cycle).
                     * handle event trigger HLC counting */
                    DFES_OrdHlcCounting(idxEntry, numClass);

#if (DFES_PDTC_SY > 0)
                    /* Check for the minimum trip condition for "erased" PDTCs and do the entry state transition if
                     * needed */
                    DFES_UpdtEntryMinTrip(idxEntry);

                    /* At least one DFES entry was affected by a new DCY transition => A potential healing of an
                     * existing PDTC in the new DCY which needs to be updated also in EEPROM */
                    DFES_anyEntryInNewDCy = TRUE;
#endif
                }

                /* entry handling (state EntrySt adjusted ...) */

                /* Now all events/evaluations of the last interval are considered.
                 * The indicator (MIL, SVS) debouncing has been done.
                 *
                 * Execute final entry state transitions based on the collected data.
                 * Initialize delete counter on entry state change DFES_entrySt[] != bgnScanEntrySt
                 * Note: if there is a clear transition, the results of the last interval before clear
                 * are not evaluated at DFES_HandleEntryStTrans() - the last interval has not yet triggered PDTC state.
                 * In case of driving cycle transition, we evaluate the pretransition interval and transition event together
                 * as one entry state transition at DFES_HandleEntryStTrans(). The potential intermediate state
                 * (after interval before transition) is not handled by DFES_HandleEntryStTrans().
                 * [No deviation expected, but in case of change to be checked.]
                 */

                /* handle continuous checks/transitions */
                DFES_HandleEntryStTrans(idxEntry, curDfcId, bgnScanEntrySt);


                /* Handle delete counter
                 * Since entry state is already initialized (MilOff state is already reached)
                 * "one off" compared with previous result of the DLC might occur:
                 * If MIL-Off is reached in a driving cycle in which WUC satisfied the delete
                 * counter is immediately decremented by one.
                 * [counting legal from detecting healed i.e. even during MIL-Off debouncing]
                 *
                 * For legacy reasons executed even at operation cycle switch
                 */
                if(  (((curOrder & DFES_ORD_TRAN_MSK) > 0u) || (stCenInit > 0u))
                     /* in transition */
                   &&((DSMAUX_stTranGlbJob == DSM_TRAN_REINI) || (stCenInit > 0u))
                     /* AND initialization request (reinit OR central init) */
                   &&(DSMAUX_stDCy >= DSMAUX_DCY_OPCYC)
                     /* AND at least an operation cycle (requiring entering afterrun) */
                  )
                {
                    /* handle delete counter
                     * in case of DLC == 0 and no erased state is reached --> update EntrySt
                     * [if Service$03 self erasing due to DLC == 0 during pending in service 3
                     *  we will enter the "real" pending state] */

                    DFES_CycleTransDlc(idxEntry, curDfcId);

                    /* initialize check state for new cycle (new evaluation cycle)
                     * store characteristic values of old cycle ... */
                    DFES_CycleTransCheckSt(idxEntry, numClass);

#if (DSM_EVT_TYP_NEW_CYCLE_OBD_CALL > 0)
                    if (DSMAUX_stDCy == DSMAUX_DCY_COMPLETE)
                    {
                        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                                   expression here  */
                        DSMAUX_EvtType  Event =
                        {
                            DSM_EVT_TYP_NEW_CYCLE_OBD,
                        /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
                            (uint8)  idxEntry,
                        /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
                            (uint16) curDfcId
                        };
                        DSM_EVT_TYP_NEW_CYCLE_OBD_FNC(Event);
                    }
#endif

#if (DSM_EVT_TYP_NEW_CYCLE_KEYON_CALL > 0)
                    {
                        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                                   expression here  */
                        DSMAUX_EvtType  Event =
                        {
                            DSM_EVT_TYP_NEW_CYCLE_KEYON,
                        /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
                            (uint8)  idxEntry,
                        /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
                            (uint16) curDfcId
                        };
                        DSM_EVT_TYP_NEW_CYCLE_KEYON_FNC(Event);
                    }
#endif
                }
            }

            /* feed back to order state according valuation time (end of interval)
             *
             * Here a DFC might get erased
             * [DFES entry mapping might get deleted (MEM flag erased)],
             *  but in case of new results (diagnostic reports after considered interval)
             *  an immediate initialization request is generated...]
             */
            DFES_UpdtOrderState(  idxEntry,
                                  bgnScanEntrySt,
                                  curDataReqSt,
                                  curOrder,
                                  curDfcId);

            if (DFES_entrySt[idxEntry] == DFES_ENTRYST_EMPTY)
            {
                DFES_InitNewEntry(idxEntry, (uint16) 0u);
            }
        } /* no order could be scanned - nothing to do */
    }
    else /* not active i.e. empty or erased entry */
    {
        /* in case of clearing/reset - execute inactive line too
         * monitor: limit priority of empty entries to ensure availability of entry
         * [priority of unused entry must be below threshold  DFES_EMPTY_PRIORITY ] */
        uint8  prioCorrection = 0u;     /* stores monitoring condition during lock  */

        /* handle CLEAR_ALL_INIT */
        if ((DSMAUX_stTranGlbJob == DSM_TRAN_CLEAR) && (DFES_stClearOrder == DFES_CLEAR_ALL_INIT))
        {
            /* clear the whole entry [selected parts]
             * Update of legacy data  DFES_UpdLegacyStates() is executed later
             */
            DFES_InitNewEntry(idxEntry, (uint16) 0u);

            /* Move entries in state erased to state empty within DFES_prioEntryImdt */
            if(  (DFES_prioEntryImdt[idxEntry] == DFES_PRIO_ENTRY_ERASED)
               &&(DFES_numDFCImdt[idxEntry] == DFC_UNUSED)
              )
            {
                DSM_LCK_START();
                if(  (DFES_prioEntryImdt[idxEntry] == DFES_PRIO_ENTRY_ERASED)
                   &&(DFES_numDFCImdt[idxEntry] == DFC_UNUSED)
                  )
                {
                    DFES_prioEntryImdt[idxEntry] = DFES_PRIO_ENTRY_EMTPY;
                }
                DSM_LCK_END();
            }
        }

        if (DFES_prioEntryImdt[idxEntry] > DFES_PRIO_ENTRY_ERASED)
        {
            /* monitor occurrence  - and correct under lock        */
            DSM_LCK_START();
                if (DFES_numDFCImdt[idxEntry] == DFC_UNUSED)
                {
                    DFES_prioEntryImdt[idxEntry] = DFES_PRIO_ENTRY_ERASED;
                    prioCorrection = 1u;
                }
            DSM_LCK_END();
            if (prioCorrection > 0u)
            {
                DFES_MonitoringEntry(DFES_ORD_EMPTPRIO, idxEntry,
                        (uint16) DFES_prioEntryImdt[idxEntry]);
            }

            /* since entry unused and low priority it will be completely overwritten/reused
             * additional resets of some DFES entry values possible (cooperative handled variables)
             * [if necessary for better RAM reading/measurement]
             */
        }
    }

    /* always update legacy states (including DFES_entrySt[] => DFES_stEntry[] */
    DFES_UpdLegacyStates(idxEntry);

#if ((DSM_EVT_TYP_PASSED_REPORT_CALL > 0) && (DSM_EVT_TYP_FAILED_REPORT_CALL > 0))
    /* Check if the interval contained Failed or Passed reports */
    if((curOrder & (DFES_ORD_INTL_PASSD_MSK | DFES_ORD_INTL_FAILD_MSK)) > 0)
    {
        /* Prepare Passed Event */
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant expression here  */
        DSMAUX_EvtType  PassedEvent =
        {
            DSM_EVT_TYP_PASSED_REPORT,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint8)  idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint16) DFES_numDFC[idxEntry]
        };

        /* Prepare Failed Event */
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant expression here  */
        DSMAUX_EvtType  FailedEvent =
        {
            DSM_EVT_TYP_FAILED_REPORT,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint8)  idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint16) DFES_numDFC[idxEntry]
        };

        /* Check last LDF status to determine the order of the ROEs to be triggered */
        if ((curOrder & DFES_ORD_INTL_LDF_MSK) > 0)
        {
            /* DFC of this entry is currently in fault state. So trigger first PASSED, then FAILED ROE */
            if ((curOrder & DFES_ORD_INTL_PASSD_MSK) > 0)
            {
                DSM_EVT_TYP_PASSED_REPORT_FNC(PassedEvent);
            }
            if ((curOrder & DFES_ORD_INTL_FAILD_MSK) > 0)
            {
                DSM_EVT_TYP_FAILED_REPORT_FNC(FailedEvent);
            }
        }
        else
        {
            /* DFC of this entry is currently in OK state. So trigger first FAILED, then PASSED ROE */
            if ((curOrder & DFES_ORD_INTL_FAILD_MSK) > 0)
            {
                DSM_EVT_TYP_FAILED_REPORT_FNC(FailedEvent);
            }
            if ((curOrder & DFES_ORD_INTL_PASSD_MSK) > 0)
            {
                DSM_EVT_TYP_PASSED_REPORT_FNC(PassedEvent);
            }
        }
    }
#else

#if (DSM_EVT_TYP_PASSED_REPORT_CALL > 0)
    /* Trigger this ROE always when a passed report was processed in this interval */
    if((curOrder & DFES_ORD_INTL_PASSD_MSK) > 0u)
    {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_PASSED_REPORT,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint8)  idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint16) DFES_numDFC[idxEntry]
        };
        DSM_EVT_TYP_PASSED_REPORT_FNC(Event);
    }
#endif

#if (DSM_EVT_TYP_FAILED_REPORT_CALL > 0)
    /* Trigger this ROE always when a failed report was processed in this interval */
    if((curOrder & DFES_ORD_INTL_FAILD_MSK) > 0u)
    {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                       expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_FAILED_REPORT,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint8)  idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint16) DFES_numDFC[idxEntry]
        };
        DSM_EVT_TYP_FAILED_REPORT_FNC(Event);
    }
#endif

#endif


#if (DSM_EVT_TYP_CLEAR_ENTRY_CALL > 0)
    /* Trigger this ROE always when a clear request (central or via API) was processed in this interval */
    /* and the entry was really cleared (depends on visibility filter settings and clear mode)          */
    if ((clearROETrig & DFES_CLEAR_ROE_ENTRY_MSK) > 0u)
            /* AND clear Request (central or API) */
    {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_CLEAR_ENTRY,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint8)  idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint16) DFES_numDFC[idxEntry]
        };
        DSM_EVT_TYP_CLEAR_ENTRY_FNC(Event);
    }
#endif

#if (DSM_EVT_TYP_CLEAR_ENTRY_DFC_CALL > 0)
    /* Trigger this ROE always when a clear request (central or via API) was processed in this interval */
    /* and the DFC connected with this entry was cleared                                                */
    if ((clearROETrig & DFES_CLEAR_ROE_DFC_MSK) > 0u)
            /* AND clear Request (central or API) */
    {
        /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                   expression here  */
        DSMAUX_EvtType  Event =
        {
            DSM_EVT_TYP_CLEAR_ENTRY_DFC,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint8)  idxEntry,
            /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                     expression here  */
            (uint16) DFES_numDFC[idxEntry]
        };
        DSM_EVT_TYP_CLEAR_ENTRY_DFC_FNC(Event);
    }
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_TakeOrderInterval()
 * Copies and clears data of dedicated order.
 *
 * the return value indicates whether scanning was successful
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static bool DFES_TakeOrderInterval(uint8 idxEntry,
                            uint8  stCenInit,
                            uint16 * PtrDfcId,
                            uint16 * PtrOrder,
                            uint8  * PtrDataReqSt)
{
    uint16 curDfcId;
    uint16 curOrder;
    uint8  curDataReqSt;

    bool retState = TRUE;
    /* report if no scanning was possible
     * [only DFES_stOrdImdt[idxEntry] could change during execution -
     * query without lock is ok since single atomic contribution used]
     */
    if (  (DSMAUX_stTranGlbJob != DSM_TRAN_REINI)
          /* Normal operation means TRAN_IDLE
           * TRAN_REINI forbids evaluation of triggers.
           * We process orders during TRAN_CLEAR to avoid missing of time triggers */
        ||((DFES_stOrdImdt[idxEntry] & DFES_ORD_TRAN_MSK) > 0u)
          /* OR individual transition to handle */
        ||(stCenInit > 0u)
          /* OR central initialization request */
        )
    {
        /* preliminary initialization of data not under lock
         *  [in case lock is not necessary data is available] */
        curDfcId = DFES_numDFCImdt[idxEntry];
        curOrder = DFES_stOrdImdt[idxEntry];
        curDataReqSt = DFES_stDataImdt[idxEntry];

        /* check if new result is available -
         * otherwise no lock necessary - unless trigger changed no state change expected...
         */
        if(  ((curOrder & ( DFES_ORD_INTL_FAILD_MSK
                           |DFES_ORD_INTL_PASSD_MSK
                           |DFES_ORD_INTL_SHDW_MSK
                           |DFES_ORD_TRAN_MSK
                           |DFES_ORD_INIT_MSK)) > 0u)

           ||((curOrder & DFES_ORD_INTL_LDF_MSK) !=
                  (DFES_chkSt[idxEntry] & DFES_CYC_CURLDF_MSK))
        )
        {
            /* order is polled (and content deleted from order buffer)
             * any change of order must be executed under lock
             * copied data stored as local (lock consistent) copy
             */
            DSM_LCK_START();

            curDfcId = DFES_numDFCImdt[idxEntry];
            curOrder = DFES_stOrdImdt[idxEntry];
            curDataReqSt = DFES_stDataImdt[idxEntry];
            /* clear interval results
             *  - except TRANS bit which is cleared at feedback only
             *    (to prevent data update in case of downgraded state)                     */
            if ((curOrder & DFES_ORD_TRAN_MSK) == 0u)
            {
                /* no transition - reset full interval result since everything(!) is handled now
                 * keep the current state of LDF only
                 * name the bits explicitly to avoid unintended clear of further bits
                 * There is no transition event, so the related bits are reset for robustness.
                 *
                 * Easy reading:
                 *   DFES_stOrdImdt[idxEntry] &= DFES_ORD_INTL_LDF_MSK - keep only LDF
                 */
                DFES_stOrdImdt[idxEntry]
                 = curOrder & ((uint16) ~( DFES_ORD_INTL_FAILD_MSK
                                          |DFES_ORD_INTL_PASSD_MSK
                                          |DFES_ORD_INTL_SHDW_MSK
                                          |(DFES_ORD_INTL_LDF_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)
                                          |(DFES_ORD_INTL_FAILD_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)
                                          |(DFES_ORD_INTL_PASSD_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)
                                          |(DFES_ORD_INTL_SHDW_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)

                                          |DFES_ORD_TRAN_MSK        /* == 0 according to if above! */
                                          |DFES_ORD_INIT_MSK
                                          |DFES_ORD_CLR_CTRCLD_MSK
                                          |DFES_ORD_CLR_IND_MSK
                                          |DFES_ORD_RST_PDTC_MSK)
                                         );
            }
            else
            {
                /* only pre-transition part of interval gets handled =>
                 *  only this buffer is processed and therefore
                 *  only this pre-transition interval is reset.
                 * The bits related to the transition event get handled and reset as well.
                 * TRANS bit is preserved to suppress data scanning until new state is known
                 *
                 * replacing interval result by buffer content outside LOCK ...
                 *
                 * Easy reading:
                 *   DFES_stOrdImdt[idxEntry] = DFES_stOrdImdt[idxEntry] & (current_buffer)
                 *                              current buffer = (LDF|Failed|Passed|Shdw)
                 *
                 *                              keep only current buffer (next cycle)
                 */
                DFES_stOrdImdt[idxEntry]
                 = curOrder & ((uint16) ~( (DFES_ORD_INTL_LDF_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)
                                          |(DFES_ORD_INTL_FAILD_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)
                                          |(DFES_ORD_INTL_PASSD_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)
                                          |(DFES_ORD_INTL_SHDW_MSK << DFES_ORD_CURR2PRETRAN_OFFSET)
                                          |DFES_ORD_INIT_MSK
                                          |DFES_ORD_CLR_CTRCLD_MSK
                                          |DFES_ORD_CLR_IND_MSK
                                          |DFES_ORD_RST_PDTC_MSK)
                                         );
            }

            DSM_LCK_END();

            /* replace local interval result by 2nd buffer - in case of transition
             *  (The 1st part of the interval was pushed to the 2nd buffer)
             *
             * At central initialization scan_order() is executed twice;
             * first time executing potential trans states and a  second time with (stCenInit == 1)
             * ensuring the transition.
             * Therefore at central cycle transition the 2nd buffer is definitely cleared and
             * needs no special handling.
             *
             * after this "normalization" no special counter/state handling necessary
             * [only for feedback the transition case must be handled separately]          */
            if ((curOrder & DFES_ORD_TRAN_MSK) > 0u)
            {
                /* in transition case - replace interval result with 2nd buffer
                 * [the result of the interval before transition/new cycle]                */
                curOrder &= (uint16) ~DFES_ORD_INTL_RSLT_MSK; /* clear interval result     */
                curOrder |= (uint16) ((curOrder >> DFES_ORD_CURR2PRETRAN_OFFSET)
                                   & DFES_ORD_INTL_RSLT_MSK); /* move 2nd buffer to result */
            }

            /* robustness - ensure INIT bit set if DFC-ID changed [necessity unclear]
             * [unused entries not considered - "history" numDFCs in state still stored    */
            if (curDfcId != DFES_numDFC[idxEntry])
            {
                curOrder |= DFES_ORD_INIT_MSK;
            }
        }
        /*
         * NOTE:
         *   Any bit/message/state which is handled in DFES_stOrdImdt[] but
         *   not reset under Lock (i.e. "not existing else part" of relevant change)
         *   will get executed/handled at each call ...
         *   ==> be sure, that all relevant changes are listed in if !      */

        /* copy local buffer to passed locations/pointers */
        *PtrDfcId = curDfcId;
        *PtrOrder = curOrder;
        *PtrDataReqSt = curDataReqSt;
    }
    else
    {
        /* no scanning possible - prevent any trigger evaluation */
        retState = FALSE;
    }

    return (retState);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_UpdtOrderState finally the updates order state based on changes under lock
 *
 * Priority changes due to entry state transitions.
 * Erasing of entries (mapping DFC to DFES entry and MEM flag reset)
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_UpdtOrderState(uint8  idxEntry,
                                uint8  bgnScanEntrySt,
                                uint8  curDataReqSt,
                                uint16 curOrder,
                                uint16 curDfcId)
{
    uint16 newOrderSt;  /* order state to be stored in order buffer DFES_stOrdImdt[] */
    uint8  newEntrySt;  /* currently reached entry state - after scan                */
    uint8  basePrio;    /* DFC class priority - used for speed up within lock        */
    bool   stAltData;   /* use of alternative data state (after transition)          */

    /*
     * During computation of the last order new results might have occurred.
     * If the regarded DFC was displaced in entry -> no feed back is possible -> return
     * If the regarded DFC submitted a new order the prepared feed back might be changed.
     *
     * If the trans bit was set at order extraction it is kept until here (preventing new data captures).
     * Therefore a new transition order can not be detected (trans was set)
     * Due to transition coordination no second trans bit can be set.
     * [At reset/recovery scan order is executed twice, such that any pending trans bit
     * will be executed before the central initialization executes.]
     *
     * A requested API erasing can be detected by the additional bit DFES_ORD_CLR_IND_MSK.
     * In this case the trans bit must not be cleared;
     * the scan order result will be stored and the API clearing request will be executed
     * during the next scan.
     *
     * If there is a downgrade of the entry's visibility (entering empty, erased
     * or any service state starting from a tester visible state),
     * the date state must switch to the 2nd buffer.
     *
     * In case of erased/empty and new requests existing, we do not remove the entry assignment.
     * We generate an initialization order to ensure that a
     * new entry is handled and a priority matching to the init request is entered.
     * [The last entry is formally erased; the new one is created at the same position].
     *
     */

    newEntrySt = DFES_entrySt[idxEntry];
    basePrio = DFES_GetPrio(DFES_GetFltCls((uint)curDfcId));    /* DFES_GetPrioDfcCls() static */
    stAltData = FALSE;

    /* The entry specific trans request has NOT been reset when reading the input order at begin. */

    /* Check whether order feedback is allowed / required */
    if (  (curDfcId == DFES_numDFCImdt[idxEntry])   /* DFC is not displaced    */
        &&(  (newEntrySt != bgnScanEntrySt)         /* prio might change   */
           ||((curOrder & DFES_ORD_TRAN_MSK) > 0u)  /* finish transition, select data state after transition */
           ||(newEntrySt <= DFES_ENTRYST_ERASED)    /* finish erasing, remove entry assignment */
           )
       )
    {
        /* order feedback is necessary and feasible (re-check DFC-Id under lock)  */

        uint8  newPrio;

        newPrio = DFES_GetPrioDfcEntrySt(curDfcId, newEntrySt);

        /* shall the data state be "downgraded"? i.e. did service 3/7 visibility vanish due transition   or
         * got the entry [tester] erased*/
        if(  ((curOrder & DFES_ORD_TRAN_MSK) > 0u)       /* after transition the data order must be selected */
           &&(
                (  (DFES_IS_OBD_3_7_VIS_ST(bgnScanEntrySt) != FALSE) /* was OBD visible */
                 &&(DFES_IS_OBD_3_7_VIS_ST(newEntrySt) == FALSE))    /* but is no longer OBD visible */
              ||(  (newEntrySt <= DFES_ENTRYST_ERASED)               /* got erased */
                 ||(newEntrySt == DFES_ENTRYST_PE_NON))              /* got erased in PDTC state */
             )
          )
        {
            /* Leaving OBD visibility (service 03 or 07) will cause a visibility downgrade (depending on property table)
             * Functional background: if service 03 or service 07 visibility is left any new data freeze requests
             *                        are executed; otherwise the [tester visible!] data must be kept.
             *                        in case of tester clearing the new requests (after transition) will determine the
             *                        data state
             *                        After clear all new - and only the new - the data request must be considered.
             *
             * visibility downgrade due to transition handling leads to use of alternative data state */
            stAltData = TRUE;
        }

        DSM_LCK_START();
        /* re-check DFC-Id under LOCK - do feedback only if entry is still assigned to regarded DFC */
        if (curDfcId == DFES_numDFCImdt[idxEntry])
        {
            newOrderSt = DFES_stOrdImdt[idxEntry];

            /* if a new API clear is requested, the current result will be cleared anyway
             * the new interval is already partitioned (for the second time!) -> skip current feedback
             * [the TRANS bit remains preserved in this case!]
             * next scan will execute the API clear request. */
            if ((newOrderSt & DFES_ORD_CLR_IND_MSK) == 0u)
            {
                /* feedback is possible */
                if (stAltData != FALSE)
                {
                    /* Only possibility to escape the "error-locked" data state!
                     * In case of delete via (init DLC == 0) or via qualification of PDTCs
                     * no trans bit is set!
                     * Data state then resets via erasing of whole entry only */
                    DFES_stDataImdt[idxEntry] = DFES_stDataImdtTrans[idxEntry];
                }

                if ((curOrder & DFES_ORD_TRAN_MSK) > 0u)
                {
                    newOrderSt &= (uint16) ~DFES_ORD_TRAN_MSK;
                    /* Reset takes also place with setting of DFES_ORD_TRAN_MSK,
                     * This reset supports measurement and traceability.
                     */
                    DFES_stDataImdtTrans[idxEntry] = DFES_ST_DATA_ALTV_STRT_VAL;
                }

                if ((newEntrySt <= DFES_ENTRYST_ERASED))
                {
                /* according entry state -> remove the entry assignment! */

                    if ((newOrderSt & DFES_ORD_INTL_FAILD_MSK) == 0u)
                    {
                    /* there is no new failed result for entry to remove */

                        if (
                                (DFES_stDataImdt[idxEntry] == DFES_ST_DATA_ERASED)
                                /* selected data state is also in erased state */
                             ||
                                (   (stAltData == FALSE)
                                 && (curDataReqSt == DFES_stDataImdt[idxEntry])
                                 && (DFES_cnvDataStToAct[DFES_stDataImdt[idxEntry]]
                                     == DFES_DATA_ACTN_NONE)
                                )
                                /* The data state has not changed since order extraction so it complies to remove request,
                                 * and there are no pending data actions -> remove entry.
                                 * Otherwise next interval result will check if entry remove is possible, e.g. after data actions
                                 * have been processed
                                 */
                        )
                        {
                            DFC_clrStMem(curDfcId);
                            DFES_numDFCImdt[idxEntry] = DFC_UNUSED;
                        }
                        else
                        {
                            /* even changes to "less data priority" - like DelFrzReq will delay erasing to next scan.
                             * a "babbling idiot" might prevent erasing since stable state is necessary to remove the allocation.
                             * But entries with higher priority may always displace such an entry.
                             *
                             * enter priority based on data state (priority is less than fault entry)
                             * fake a new entry based on data state
                             */
                            newPrio = basePrio & DFES_GetStatePrioMsk(
                                               DFES_GetEntryStFromData(DFES_stDataImdt[idxEntry], DFES_ENTRYST_ERASED));
                            newOrderSt |= DFES_ORD_INIT_MSK;
                        }
                    }
                    else
                    {
                        /* new diagnostic result prohibits erasing of entry
                         * fake a new allocation by setting Init request and adjust priority according class */
                        newPrio = basePrio & DFES_GetStatePrioMsk(DFES_ENTRYST_PENDING);
                        newOrderSt |= DFES_ORD_INIT_MSK;
                    }
                }

                /* update stOrd and prioEntry unconditionally */
                DFES_stOrdImdt[idxEntry]    = newOrderSt;
                DFES_prioEntryImdt[idxEntry]= newPrio;
            }
        }
        DSM_LCK_END();
    }

    DFES_numDFC[idxEntry] = curDfcId;  /* late update to indicate valid data  */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * - DFES_OrdHlcCounting()       executes HLC counting and pending to service transition
 * executed at driving cycle end transition only
 *
 * Immediate state change in case of erased PDTC (Ok condition met) and
 * leaving pending to service
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_OrdHlcCounting(uint8 idxEntry, uint8 numClass)
{
    /* executes healing counter [only at end of driving cycle]
     * and pending --> service transition                     */
    uint16 checkSt;
    uint8  TrigId;

    /* trigger Id relevant:
     *    - don't handle time trigger (but execute pending -> service transition)
     *    - special case (similar condition) encoded via specific trigger
     */
    checkSt = DFES_chkSt[idxEntry];
    TrigId = DFES_GetHLCTrigger(numClass);

    /* healed cycle: never failed this DCY, but [at least once] passed ...*/
    if (((checkSt & (DFES_CYC_DRVFAILD_MSK | DFES_CYC_DRVPASSD_MSK)) ==
                                            (DFES_CYC_DRVPASSD_MSK))
            /* not failed this driving cycle but passed (at least once ==> Ok Cycle) */
          )
    {
        uint8  cur_ctOk;
        uint8  stTrig;

        stTrig = DSM_GetTrgInt(TrigId);             /* get current trigger state    */

        cur_ctOk = DFES_ctOk[idxEntry];   /* copy healing counter in local variable */
        /* healed cycle - independent from trigger condition and similar condition
         * the OK Cycle is sufficient as an OK state for an erased PDTC
         * The transition is immediately executed - called only at start of the next driving cycle.
         * This is the only position in code where the PDTC-Ok condition is evaluated */
        DFES_entrySt[idxEntry] = DFES_ENTRY_TRANS_HPDTC(DFES_entrySt[idxEntry]);

        /* special cases handled via trigger
         * Support of healing under similar conditions
         */
        if (TrigId >= DSMAUX_CT_DTRG_TIME)
        {
            if ((TrigId == DTRG_SimilarCondHLC.id) &&
                ((DFES_chkSt[idxEntry] & DFES_CYC_SIMCND_MSK) == 0u))
            {
                /* without requested similar conditions - reset trigger; avoid counting
                 * now an "equivantent trigger condition (including similar condition) computed */
                stTrig = 0u;
            }

            if (stTrig > 0u)        /* if Trigger fulfilled   */
            {
                /* do switching to service/healing state from any pending state */
                DFES_entrySt[idxEntry] = DFES_ENTRY_TRANS_HEAL(DFES_entrySt[idxEntry]);
                /* do HLC counting */
                if (cur_ctOk > 0u)
                {
                    cur_ctOk--;
                }
            }
        }
        /* time HLC entries will also reach this code position too!
         * Handle MIL-Off and FLC reset if counting was possible */
        if (cur_ctOk == 0u)
        {
            if (stTrig > 0u)        /* if Trigger fulfilled   */
            {
                /* Trigger qualified healing occurred
                 * - reset MIL-On debouncing counter to max if MIL is Off */
                DFES_ctDef[idxEntry] = DFES_GetDefectDebCycles(numClass);
            }
            /* MIL Off condition reached - (but also true in case of pending, any non MIL state...)
             * Ensure that entry state is in "Non-MIL" state */
            DFES_entrySt[idxEntry] = DFES_ENTRY_TRANS_MOFF(DFES_entrySt[idxEntry]);
        }
        DFES_ctOk[idxEntry] = cur_ctOk;
    }

    /* handle SVS counting in similar way - except of state transitions  */
    TrigId = DFES_GetManuHLCTrigger(numClass);

    /* healed: never failed this DCY, but [at least once] passed ...*/
    if (((checkSt & (DFES_CYC_DRVFAILD_MSK | DFES_CYC_DRVPASSD_MSK)) ==
                                            (DFES_CYC_DRVPASSD_MSK))
            /* not failed this driving cycle but passed (at least once ==> Ok Cycle) */
          && (TrigId >= DSMAUX_CT_DTRG_TIME)
            /* and no time trigger - i.e. event trigger */
          )
    {
        uint8  stTrig;
        uint8  cur_ctOk;
        /* same evaluation for 2nd counter (SVS)
         * special cases handled via trigger
         */
        stTrig = DSM_GetTrgInt(TrigId);
        if ((TrigId == DTRG_SimilarCondHLC.id) &&
            ((DFES_chkSt[idxEntry] & DFES_CYC_SIMCND_MSK) == 0u))
        {
            /* without similar conditions - reset trigger; avoid counting */
            stTrig = 0u;
        }


        if ((TrigId >= DSMAUX_CT_DTRG_TIME) && /* Event Trigger - not time */
                (stTrig > 0u)                  /* and Trigger set to true  */
           )
        {
            cur_ctOk = DFES_ctManuOk[idxEntry];
            if (cur_ctOk > 0u)
            {
                cur_ctOk--;
            }
            if (cur_ctOk == 0u)
            {
                /* SVS Off reached - or was not On
                 * initialize SVS On counting since SVS off and Ok counting condition fulfilled */
                DFES_ctManuDef[idxEntry] = DFES_GetManuDefectDebCycles(numClass);
            }
            DFES_ctManuOk[idxEntry] = cur_ctOk;
        }
    }

    /* new cycle resets "counted" information for both counter types
     * legacy state only - functional not used
     * since exported needs update ... */
    DFES_stCounters[idxEntry] = 0u;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_UpdtEntryMinTrip() checks for PDTC qualification and executes actions according entry state
 * change.
 *
 * \param   idxEntry;   addressed dfes entry
 * \return
 * \retval
 * \seealso
 * \usedresources   read{DFES_entrySt[]}
 *                  write{DFES_entrySt[]}
 ***************************************************************************************************
 */
#if (DFES_PDTC_SY > 0)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_UpdtEntryMinTrip(uint8 idxEntry)
{
    /* if needed qualification is computed, and state transition is done.
     * NOTE: if ERASED is reached the mem flag must be cleared, DFES_UpdtOrderState will update the
     * entry assignment */
    /* DFES_NEEDS_QLF_ST() is a redundant condition since DFES_ENTRY_PDTC_QUALIF() does no state
     * change when DFES_NEEDS_QLF_ST() is returning false
     * CAVEAT: If ENVRAM did not get stored in last cycle, we may use an arbitrary status of MinTrip
     * from a previous successfully stored cycle. But in this case, the whole DFES entry, incl. OKCyc
     * condition, is from the same point of time. So, we can live with this behaviour. */
    if(   (DFES_NEEDS_QLF_ST(DFES_entrySt[idxEntry]))
       && (DFES_stMinTrip != FALSE)
       && ((DFES_chkSt[idxEntry] & DFES_CYC_DRVFAILD_MSK) == 0u)
    )
    {
        DFES_entrySt[idxEntry] = DFES_ENTRY_PDTC_QUALIF(DFES_entrySt[idxEntry]);
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 * DFES_HandleEntryStTrans() derives actions from changes of DFES_entrySt[].
 * initializes and checks for reset of dlc
 * checks for assignment of new sequence number
 *
 * \param   idxEntry; addressed dfes entry
 * \param   numDfc; dfc assigned to dfes entry
 * \param   oldEntrySt; entrySt before transition, newEntrySt is already written to DFES_entrySt[]
 * \return
 * \retval
 * \seealso
 * \usedresources   read{DFES_entrySt[], DFES_chkSt[], DFES_stMacEntryPpty[]}
 *                  write{DFES_entrySt[]} via calltree:
 *                      DFES_InitDlc(), DFES_SeqInsertNew()
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_HandleEntryStTrans(uint8 idxEntry, uint16 numDfc, uint8 oldEntrySt)
{
    uint8 numClass;
    uint8 curEntrySt;

    numClass = DFES_GetFltCls(numDfc);
    curEntrySt = DFES_entrySt[idxEntry];

    /* on state change of EntrySt[]  - initialize DLC */
    if (DFES_GET_DLC_ENTRYTYPE_ST(curEntrySt) != DFES_GET_DLC_ENTRYTYPE_ST(oldEntrySt))
    {
        /* initialize delete counter DLC on entering new state class */
        DFES_InitDlc(idxEntry, numClass);
    }

    /* check for value zero of ctDel (init or via decrementing with LDF == 1 ...)
     * - on any entry state change i.e. call of this function */
    if(  (DFES_ctDel[idxEntry] == 0u)
       &&((DFES_chkSt[idxEntry] & DFES_CYC_CURLDF_MSK) == 0u)
       /* do not remove entries with LDF==1 because monitoring will try to reenter the dfc */
      )
    {
        uint8 nxtEntrySt;

        /*
         * special case where delete counter leads to a transition not to state "erased":
         * If a confirmed and already healed entry is currently in state pending -
         * and the 40 WUC finish:
         * Instead of getting erased the entry is initialized in state pending again
         * (only the confirmed state gets erased - the pending state is kept)
         */

        nxtEntrySt = DFES_ENTRY_SELF_ERASED(curEntrySt);
        DFES_entrySt[idxEntry] = nxtEntrySt;

#if (DSM_EVT_TYP_STCHNG_HEAL2DLT_CALL > 0)
        /* transition into erased */
        if(  (curEntrySt != DFES_ENTRYST_ERASED)
           &&(nxtEntrySt == DFES_ENTRYST_ERASED)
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
                (uint16)numDfc
            };
            DSM_EVT_TYP_STCHNG_HEAL2DLT_FNC(Event);
        }
#endif
    }


    /* If we enter OBD visibility from a not OBD visible state
     * we will assign a new sequence number (entry is now visible ...)
     * Exception: existing entry if forced to PDTC due to EEPROM content
     * */
    /* NOTE: Mx17 did not update sequence when reentering OBD visibility */
    if(  (  (DFES_IS_OBD_3_7_VIS_ST(oldEntrySt) == FALSE)
          &&(DFES_IS_OBD_3_7_VIS_ST(curEntrySt) != FALSE)
         )
      )
    {
        /* entering visibility - remember sequence */
        /* Visibility of entry changed
         *   service --> OBD 03, 07 Visible
         *   priority effect of sequence replaced by state change
         *   for selected visibility class the entry is now priority relevant
         *
         * [special case - deleting confirmed entry in state pending
         *                 and jump to pending
         *  not handled with this generic approach
         *  but this behavior is intentional - freeze data matches old idxSequence!] */
        DFES_SeqInsertNew(&DFES_idxSequence[0], idxEntry);
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_InitDlc() resets the delete counter to starting value
 *
 * \param   idxEntry; addressed dfes entry
 * \param   numClass; class calibration of dfc assigned to dfes entry
 * \return
 * \retval
 * \seealso
 * \usedresources   read{DFES_entrySt[], DFES_stMacEntryPpty[]}
 *                  write{DFES_ctDel[]}
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_InitDlc(uint8 idxEntry, uint8 numClass)
{
    uint8 curEntrySt = DFES_entrySt[idxEntry];

    switch (DFES_GET_DLC_ENTRYTYPE_ST(curEntrySt))
    {
        case DEL_TRIG_CUST:
            DFES_ctDel[idxEntry] = DFES_GetDelCyclesCust(numClass);
        break;

        case DEL_TRIG_PEN:
            DFES_ctDel[idxEntry] = DFES_GetDelCyclesPend(numClass);
        break;

        case DEL_TRIG_OBD:
            DFES_ctDel[idxEntry] = DFES_GetDelCyclesValid(numClass);
        break;

        default:
        /* do nothing at the moment */
        break;
    }
    /* remember initialization of DLC - don't count this cycle */
    DFES_chkSt[idxEntry] |= DFES_CYC_DLCINIT_MSK;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 * functions called only by cycle transition
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_CycleTransDlc(uint8 idxEntry, uint16 numDfc)
{
    /* executes/decrements delete counter [at end of driving cycle]  */
    uint8  prevEntrySt;                 /* local copy of entry state */
    uint8  TrigId;                      /* ID of relevant trigger    */
    uint8  ctDel;                       /* local copy of DLC counter */
    uint8  numClass;                    /* fault class of DFC        */
    uint8  stTrig = 0;                  /* delete trigger state - default 0    */

    numClass = DFES_GetFltCls(numDfc);

    prevEntrySt = DFES_entrySt[idxEntry];
    /* decrement DLC according current state (not if MIL on)
     * and according calibrated trigger and its condition
     * [unless newly initialized ...]
     */
    if (DFES_DLC_DECR_ST(prevEntrySt))
    {
        /* In case of any fault the DLC got initialized - DFES_CYC_DLCINIT_MSK was set.
         * If the entry state allows - decrement
         *
         * In order to introduce/override special trigger behavior (like similarConditions)
         * different stages are executed
         *   1) get type of trigger {NONE|CUST|PEN|OBD}
         *   2) get DTRG value of trigger
         *   3) modify if requested ...
         */

        switch (DFES_GET_DLC_ENTRYTYPE_ST(prevEntrySt))
        {
            case DEL_TRIG_CUST:
                TrigId = DFES_GetDLCManuTrigger(numClass);
            break;

            case DEL_TRIG_PEN:
                TrigId = DFES_GetDLCPendTrigger(numClass);
            break;

            case DEL_TRIG_OBD:
                TrigId = DFES_GetDLCOBDTrigger(numClass);
            break;

            default:
                TrigId = DSMAUX_NON_DTRG_ID;
            break;
        }

        /* default case - use trigger value of selected / calibrated trigger if given  */
        if (TrigId != DSMAUX_NON_DTRG_ID)
        {
            stTrig = DSM_GetTrgInt(TrigId);
            /* insert algorithmic override for special cases here
             * for example decrement only if similar conditions not met ... */
        }

        /* get actual delete counter value */
        ctDel = DFES_ctDel[idxEntry];

        /* now do the real counter handling */
        if(  ((DFES_chkSt[idxEntry] & DFES_CYC_DLCINIT_MSK) == 0u) /* not just initialized*/
            &&(stTrig > 0u) /* if decrement necessary   */
            &&(ctDel > 0u)) /* and counter not yet 0    */
        {
            ctDel--;
            DFES_ctDel[idxEntry] = ctDel;
        }

        /* condition for erasing of DFES_CYC_DLCINIT_MSK checked */
        if  (   ((DFES_chkSt[idxEntry] & DFES_CYC_DLCINIT_MSK) != 0u)   /* flag still set  */
             && (   (stTrig > 0u)                                       /* DLC would have counted */
                 || DSM_GetTrgInt(DTRG_DrivingCycleFLC.id))             /* or DCY passed */
            )
        {
            /* erase Initial-DLC-Not-Counted flag DFES_CYC_DLCINIT_MSK in DFES_chkSt */
            DFES_chkSt[idxEntry] &= (uint16) ~DFES_CYC_DLCINIT_MSK;
        }

        /* Delete entry if delete counter gets 0 independent from stTrig.
         * update of new delete counter due to entry state change already occurred
         * - checking ctDel sufficient
         * This check init value zero of ctDel at cycle change, too */
        if(  (ctDel == 0u)
           &&((DFES_chkSt[idxEntry] & DFES_CYC_CURLDF_MSK) == 0u)
           /* do not remove entries with LDF==1 because monitoring will try to reenter the dfc */
          )
        {
            /*
             * special case where delete counter leads to a transition not to state "erased":
             * If a confirmed and already healed entry is currently in state pending -
             * and the 40 WUC finish:
             * Instead of getting erased the entry is initialized in state pending again
             * (only the confirmed state gets erased - the pending state is kept)
             */
            uint8 newEntrySt;

            newEntrySt = DFES_ENTRY_SELF_ERASED(prevEntrySt);
            DFES_entrySt[idxEntry] = newEntrySt;

#if (DSM_EVT_TYP_STCHNG_HEAL2DLT_CALL > 0)
            /* transition into erased */
            if(  (prevEntrySt != DFES_ENTRYST_ERASED)
               &&(newEntrySt == DFES_ENTRYST_ERASED)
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
                    (uint16)numDfc
                };
                DSM_EVT_TYP_STCHNG_HEAL2DLT_FNC(Event);
            }
#endif
            DFES_HandleEntryStTrans(idxEntry, numDfc, prevEntrySt);
        }
    }
    else
    {
        ;/* in this state no DLC counting allowed */
    }

    /* Executed at cycle transition
     * the DFES_chkSt[] initialization could be executed here too.
     *
     * Due to name of the function it seems unexpected.
     * From this initialization on the DFES_chkSt[] does not hold the result from the end
     * of the interval but a new initialized value.
     *
     * To make this visible at a higher level an own function is used
     * DFES_CycleTransCheckSt()  */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * - DFES_CycleTransCheckSt       initializes check state (cycle evaluation)
 * called at cycle transition only (operation or driving cycle transition)
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_CycleTransCheckSt(uint8 idxEntry, uint8 numClass)
{
    /* executes the check state initialization for the next cycle
     *
     * [Note:
     *  After executing this function DFES_chkSt[] does no longer reflect
     *  the result of the previous/old cycle!
     * ]
     */
    uint16  checkStOld;
    uint16  checkStNew = 0u;
#if (DSMBAS_KEYONCYCFLCTRIG_SC > 0)
    uint8 trgId;              /* local variable for the trigger id                                */
    uint8 trgIdManu;          /* local variable for the trigger id - Manu Fault                   */
#else
    PARAM_UNUSED(numClass);
#endif

    checkStOld = DFES_chkSt[idxEntry];

    if (DSMAUX_stDCy == DSMAUX_DCY_COMPLETE)
    {
        /* new driving cycle assumed since after run had been entered -->DSMAUX_DCY_COMPLETE
         * save result of last driving cycle
         *      failed last driving cycle replaced by result of current driving cycle
         *      passed last driving cycle replaced by result of current driving cycle
         *      last detected(!) LDF
         *          cleared if (current LDF == 0) && ( passed this driving cycle)
         *          set     if (current LDF == 1) && ( failed this driving cycle)
         *          -       else stored value is kept
         *               or :overwrite only if tested (implemented!)
         * initialize new driving cycle - i.e. clear
         *      failed this driving cycle
         *      passed this driving cycle
         *      "similar condition passed" occurred this driving cycle
         *      MIL debounce counter counted this driving cycle
         *      SVS debounce counter counted this driving cycle
         *
         * Note: In case of clearing via tester the "last detected LDF" might still show the
         *       LDF (until a passed result occurs)
         *       same behavior as for "reset-at-init" but perhaps unexpected...
         *       Intended for usage in "similar condition" context -
         *         requested behavior depends on clear->new driving cycle decision
         */

#if (DSM_FAILCNT_SY > 0)
        /* counters are based on OBD driving cycles */
        if ((checkStOld & DFES_CYC_DRVFAILD_MSK) > 0u)
        {
            /* cycles in which failed has been reported */
            if (DFES_ctFail[idxEntry] < DFES_FAIL_REC_CNTR_MAX )
            {
                DFES_ctFail[idxEntry]++;
            }
        }
        else
        {
            /* ctPass and ctNoTst require DFES_ctFail > 0 to exclude counting
             * in shadow state.
             */
            if (DFES_ctFail[idxEntry] > 0u)
            {
                if ((checkStOld & DFES_CYC_DRVPASSD_MSK) > 0u)
                {
                   /* cycles in which pass but no failed has been reported */
                   if (DFES_ctPass[idxEntry] < DFES_FAIL_REC_CNTR_MAX )
                    {
                        DFES_ctPass[idxEntry]++;
                    }
                }
                else
                {
                    /* cycles in which neither pass nor failed has been reported */
                    if (DFES_ctNoTst[idxEntry] < DFES_FAIL_REC_CNTR_MAX )
                    {
                        DFES_ctNoTst[idxEntry]++;
                    }
                }
            }
        }
#endif  /* DSM_FAILCNT_SY */


        /* result of current driving cycle is kept as last driving cycle - except LDF */
        checkStNew = (checkStOld & ( DFES_CYC_DRVFAILD_MSK
                                    |DFES_CYC_DRVPASSD_MSK)) << DFES_CYC_CURDRV2LSTDRV_DIF;

        if ((checkStOld & (DFES_CYC_DRVFAILD_MSK|DFES_CYC_DRVPASSD_MSK)) == 0u) /* not tested */
        {
            /* preserve
             *   - DLC just initialized   (-->DFES_CYC_DLCINIT_MSK)
             * from previous driving cycle */
            checkStNew |= checkStOld & (DFES_CYC_DLCINIT_MSK);
        }

        /* reset/clear bits which belong to specific driving cycle in checkStOld
         * because otherwise the following operation cycle transition will revert the update */
        checkStOld &= (uint16) ~( DFES_CYC_DRVFAILD_MSK
                                 |DFES_CYC_DRVPASSD_MSK
                                 |DFES_CYC_LSTDRVFAILD_MSK
                                 |DFES_CYC_LSTDRVPASSD_MSK
                                 |DFES_CYC_SIMCND_MSK
                                 |DFES_CYC_FLCMILCNT_MSK
                                 |DFES_CYC_FLCSVSCNT_MSK);
    }

#if (DSMBAS_KEYONCYCFLCTRIG_SC > 0)
        /* Get the fault triggers for both OBD and manufacturer counters */
        trgId = DFES_GetFLCTrigger(numClass);
        trgIdManu = DFES_GetManuFLCTrigger(numClass);

        /* Reset of CYC_FLC[MIL/SVS]CNT bits for DTRG_KeyOnCycleFLC  also in the general
         * operation cycle transition part. FLC counting for these triggers are
         * based on DFES_CYC_OPFAILD_MSK (instead of DFES_CYC_DRVFAILD_MSK) */
        if((trgId >= DSMAUX_CT_DTRG_DC) && (trgId < DSMAUX_CT_DTRG_KC))
        {
            checkStOld &= (uint16) ~( DFES_CYC_FLCMILCNT_MSK);
        }
        if((trgIdManu >= DSMAUX_CT_DTRG_DC) && (trgIdManu < DSMAUX_CT_DTRG_KC))
        {
            checkStOld &= (uint16) ~( DFES_CYC_FLCSVSCNT_MSK);
        }

#endif

    /* operation cycle occurs at each transition - unconditional executed
     *
     * Keep last detected(!) LDF of previous key-on cycle (definition see above)
     * Initialize new key-on cycle
     */

    /* pass all relevant bits from old operation cycle to new one
     * (last driving cycle related and LDF last key-on cycle) */
    checkStNew |= (checkStOld & ( DFES_CYC_CURLDF_MSK
                                 |DFES_CYC_LSTREPLDF_MSK
                                 |DFES_CYC_DRVFAILD_MSK
                                 |DFES_CYC_DRVPASSD_MSK
                                 |DFES_CYC_LSTDRVFAILD_MSK
                                 |DFES_CYC_LSTDRVPASSD_MSK
                                 |DFES_CYC_SIMCND_MSK
                                 |DFES_CYC_FLCMILCNT_MSK
                                 |DFES_CYC_FLCSVSCNT_MSK
                                 |DFES_CYC_DLCINIT_MSK));

    DFES_chkSt[idxEntry] = checkStNew;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * DFES_HandleClearReq executes transition controlled erasing
 * Tester clear requests are handled here (API clear requests are handled separately...)
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_HandleClearReq(uint8 idxEntry, uint8* clearROETrig)
{
    /* called during transition clearing only
     *
     * The different clear order must be handled for the selected entry
     *
     */
    uint8  newEntrySt  = 0u;     /* only used if initCounter != 0   */
    uint8  initCounter = 0u;     /* default - nothing to initialize */
    uint8  locClearRoeTrig = 0u;

    if (DFES_stClearOrder == DFES_CLEAR_ALL_INIT)
    {
        /* independent from PDTC state - clear all entries
         * With initialization all data */
        newEntrySt = DFES_ENTRYST_EMPTY;
        initCounter = 1;
        locClearRoeTrig |= DFES_CLEAR_ROE_DFC_MSK;
        locClearRoeTrig |= DFES_CLEAR_ROE_ENTRY_MSK;
    }
    else if (DFES_stClearOrder == DFES_CLEAR_ALL)
    {
        /* clear - only if filter matches entry and
         * entry not in PDTC state - otherwise --> PDTC state
         *
         * The looked up states might be not updated (inevitable racing conditions) */

        /* DFES_CLEAR_ALL clears all DFC_st but only the entries addressed by visibility filter */
        locClearRoeTrig |= DFES_CLEAR_ROE_DFC_MSK;

        if (DFES_IsVisible(idxEntry, DFES_mskClrClsVis, DFES_mskClrStVis, DFES_VIS_FLT_ALL))
        {
            /* EntrySt[] is updated to current interval result at this point in time,
             * but DFES_StateVisibility[] handling is delayed.
             * Timing/racing condition might lead to delayed filter visibility!
             * e.g. If the current entry has init order and CLEAR_ALL transition,
             * the clear will not happen because DFES_StateVisibility is still 0.
             */

            /* will end in DFES_ENTRYST_ERASED - unless PDTC ... */
            newEntrySt = DFES_ENTRY_TSTR_ERASED(DFES_entrySt[idxEntry]);
            initCounter = 1;
            locClearRoeTrig |= DFES_CLEAR_ROE_ENTRY_MSK;
        }
    }
    else if (DFES_stClearOrder != DFES_CLEAR_IDLE)
    {
        /* in all other cases DFES_CLEAR_LIST, DFES_CLEAR_LIST_DTCGROUP,
         * DFES_CLEAR_LIST_DTCORIGIN or DFC-Id
         * it is assumed, that the request was checked/filtered before the order was given */
        newEntrySt = DFES_ENTRY_TSTR_ERASED(DFES_entrySt[idxEntry]);
        initCounter = 1;
        locClearRoeTrig |= DFES_CLEAR_ROE_DFC_MSK;
        locClearRoeTrig |= DFES_CLEAR_ROE_ENTRY_MSK;
    }
    else
    {
        ;
        /* DFES_stClearOrder is IDLE */
    }

    /* If clear is requested - execute */
    if (initCounter > 0u)
    {
        DFES_entrySt[idxEntry] = newEntrySt;

        /* if entry gets re-used without complete initialization - MEM-Flag not erased:
         * execute necessary initialization i.e. FLC, HLC ...
         * (DLC, idxSeq updated on transition - in DFES_HandleEntryStTrans()) */
        if (newEntrySt == DFES_ENTRYST_PE_NON)
        {
            uint8  numClass;
            numClass = DFES_GetFltCls(DFES_numDFC[idxEntry]);

            /* similar code as in initialization
             * --> dfes_entry_init_sync.c DFES_InitNewEntry() */
            DFES_chkSt[idxEntry] = 0u;          /* initial value */

            /* initialize counters FLC, HLC ... */
            DFES_ctDef[idxEntry] = DFES_GetDefectDebCycles(numClass);
            DFES_ctOk[idxEntry] = 0u;                    /* initialized in MIL Off state */
            DFES_ctManuDef[idxEntry] = DFES_GetManuDefectDebCycles(numClass);
            DFES_ctManuOk[idxEntry] = 0u;
            /* reset the legacy counter state for MIL and SVS (to "not counted")*/
            DFES_stCounters[idxEntry] = DFES_CNT_NONE;   /* 0 for both counters ... */
        }
    }

    /* Return ROE trigger variable */
    (*clearROETrig) |= locClearRoeTrig;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * - DFES_UpdLegacyStates       handles old states (for legacy reasons)
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static void DFES_UpdLegacyStates(uint8 idxEntry)
{
    uint8 stChkOld; /* conditionally needed */
    uint8 stChkNew;

    stChkOld = DFES_stChk[idxEntry];
    stChkNew = DFES_GetMx17stChk(idxEntry);

    PARAM_UNUSED(stChkOld); /* to avoid compiler warning if not used later */
    DFES_stChk[idxEntry] = stChkNew;

    /* trigger ResponseOnEvent handling after new DFES_stChk has been set */
#if (  (DSM_EVT_TYP_STCHK_OK_CALL > 0)\
      ||(DSM_EVT_TYP_STCHK_ERR_CALL > 0)\
      ||(DSM_EVT_TYP_STCHK_OKHEALED_2_ERRDEB_CALL > 0)\
      ||(DSM_EVT_TYP_STCHK_ERRDEB_CALL > 0)\
      ||(DSM_EVT_TYP_STCHK_OKHEALED_CALL > 0)\
     )

     if (stChkNew != stChkOld)
     {
         uint16 numCheck;

         /* cooperative DFES_numDFC is available since DFES_UpdtOrderState() */
         numCheck = DFES_numDFC[idxEntry];

         #if (DSM_EVT_TYP_STCHK_OK_CALL > 0)
         if (stChkNew == DFES_ST_CHECK_OK)
         {
         /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                    expression here  */
             DSMAUX_EvtType  Event =
             {
                 DSM_EVT_TYP_STCHK_OK,
                 /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                              expression here  */
                 (uint8)idxEntry,
                 /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                              expression here  */
                 (uint16)numCheck
             };
             DSM_EVT_TYP_STCHK_OK_FNC(Event);
         }
         #endif

         #if (DSM_EVT_TYP_STCHK_ERR_CALL > 0)
         if (stChkNew == DFES_ST_CHECK_ERR)
         {
         /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                    expression here  */
             DSMAUX_EvtType  Event =
             {
                 DSM_EVT_TYP_STCHK_ERR,
                 /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                              expression here  */
                 (uint8)idxEntry,
                 /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                              expression here  */
                 (uint16)numCheck
             };
             DSM_EVT_TYP_STCHK_ERR_FNC(Event);
         }
         #endif

         if (stChkNew == DFES_ST_CHECK_ERR_DEB)
         {
             if (stChkOld != DFES_ST_CHECK_OK_HEALED)
             {
                 #if (DSM_EVT_TYP_STCHK_ERR_CALL > 0)
                 if (stChkOld != DFES_ST_CHECK_ERR)
                 /* falled through state ERR */
                 {
             /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                        expression here  */
                     DSMAUX_EvtType  Event =
                     {
                         DSM_EVT_TYP_STCHK_ERR,
                         /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                      expression here  */
                         (uint8)idxEntry,
                         /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                      expression here  */
                         (uint16)numCheck
                     };
                     DSM_EVT_TYP_STCHK_ERR_FNC(Event);
                 }
                 #endif
             }
             else
             {
                 /* from OKHEALED to ERRDEB */
                 #if (DSM_EVT_TYP_STCHK_OKHEALED_2_ERRDEB_CALL > 0)
                 {
             /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                        expression here  */
                     DSMAUX_EvtType  Event =
                     {
                         DSM_EVT_TYP_STCHK_OKHEALED_2_ERRDEB,
                         /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                      expression here  */
                         (uint8)idxEntry,
                         /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                      expression here  */
                         (uint16)numCheck
                     };
                     DSM_EVT_TYP_STCHK_OKHEALED_2_ERRDEB_FNC(Event);
                 }
                 #endif
             }

             #if (DSM_EVT_TYP_STCHK_ERRDEB_CALL > 0)
             {
             /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                        expression here  */
                 DSMAUX_EvtType  Event =
                 {
                     DSM_EVT_TYP_STCHK_ERRDEB,
                     /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                  expression here  */
                     (uint8)idxEntry,
                     /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                                  expression here  */
                     (uint16)numCheck
                 };
                 DSM_EVT_TYP_STCHK_ERRDEB_FNC(Event);
             }
             #endif
         }

         #if (DSM_EVT_TYP_STCHK_OKHEALED_CALL > 0)
         if (stChkNew == DFES_ST_CHECK_OK_HEALED)
         {
             /* MISRA RULE 1 VIOLATION: Structure Event can't be initialized with a constant
                                        expression here  */
             DSMAUX_EvtType  Event =
             {
                 DSM_EVT_TYP_STCHK_OKHEALED,
                 /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                              expression here  */
                 (uint8)idxEntry,
                 /* MISRA RULE 1.1 VIOLATION: Structure Event can't be initialized with a constant
                                              expression here  */
                 (uint16)numCheck
             };
             DSM_EVT_TYP_STCHK_OKHEALED_FNC(Event);
         }
         #endif
     }
#endif

    DFES_stEntry[idxEntry] = DFES_GetMx17stEntry(idxEntry);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Interface functions to DFES transition handling at each DFES entry
 * only cooperative (serialized central DSM actor) calls are allowed
 * [global variable - can be used for one purpose only.]
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_SetTimeAllEntriesReq(void)
{
    if (DFES_ctTimeTrig > 0)
    {
        /* previous time trigger not completed - scanning too slow
         *    => monitoring entry generated
         */
        DFES_MON(DFES_SCANORD_OVERRUN, 0u, (uint16) DFES_ctTimeTrig );
    }
    DFES_ctTimeTrig = DFES_numEntries;
    /* execute time trigger for #[number of entries] - if iteration sequential equals all entries -
     * start each 200ms a new complete pass;
     * decremented at end of scan in  DFES_OrderIterateEnd(),
     * such that loading with DFES_numEntries means just one complete pass over all entries
     */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_SetScanAllEntriesReq(void)
{
    DFES_ctScanEntries = 0u;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
bool DFES_IsScanAllEntriesReqFinshd(void)
{
    /* in case of transition only the first part of the interval was handled
     * otherwise the condition ensures, that all actions before calling
     *  DFES_SetScanAllEntriesReq()
     * are processed by scan order.
     * */
    return (DFES_ctScanEntries >= DFES_numEntries);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
