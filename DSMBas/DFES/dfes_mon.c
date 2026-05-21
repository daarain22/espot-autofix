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
 *              DSM - fault code memory (fcm)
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
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */



/**
 ***************************************************************************************************
 * Consitency checks of dfes
 *
 * checks in the background consistency of entries and does repair if necessary.
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_MonitorDFES( void )
{
    __PRAGMA_USE__dsm__20ms__RAM__x8__START
    static uint8 DFES_idxMonEntry;  /* Index of dfes entry to check */
    __PRAGMA_USE__dsm__20ms__RAM__x8__END

    uint16 numCheck;            /* buffer for check number (cooperative handling)                  */
    uint16 numCheckImdt;        /* buffer for check number (handled under lock)                    */
    uint16 monClrEvent;         /* 0 if plausible - else monitoring/event ID [and abort condition] */
    uint8  stEntry;             /* buffer for entry state                                          */
    uint8  idxEntry;            /* local copy of entry index for quicker access                    */

    monClrEvent = 0u;           /* initial no entry correction to do                               */

    /* increment scan index later - overflow handling && uint8 guarantees that no
       values outside the range of DFES entries is used                                            */
    if(DFES_idxMonEntry >= DFES_numEntries)
    {
        DFES_idxMonEntry = 0;
    }

    idxEntry = DFES_idxMonEntry;
    numCheck = DFES_numDFC[idxEntry];
    numCheckImdt = DFES_numDFCImdt[idxEntry];

    /* 1) Mem-Flag missing for active DFES entry
     *                  --> LDF == 1:   set MEM flag
     *                  --> LDF == 0:   erase entry (without transition/ROE events...)  */
    if (numCheckImdt > DFC_UNUSED)     /* check only DFES entries assigned to real DFCs */
    {
        if (DFC_GetStMem(numCheckImdt) == 0u)
        {
            /* re-check DFES_numDFCImdt entry without mem flag under lock               */
            uint8 stDFC;

            DSM_LCK_START();
            /* repeat check with lock-consistent data */
            numCheckImdt = DFES_numDFCImdt[idxEntry];
            if (DFC_GetStMem(numCheckImdt) == 0u)
            {
                monClrEvent = DFES_MISMEM_DFC_LINE;
                stDFC = DFC_st[numCheckImdt];

                /* Dependent from the current error state - LDF
                 *  the MEM flag is restored/corrected or the entry gets erased */
                if((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
                {
                    /* dfc is faulty, assign fault entry */
                    DFC_setStMem(numCheckImdt);

                    /* Synchronize DFES entry to DFC_st via interval result */
                    /*  LDF==1 */
                    DFES_stOrdImdt[idxEntry] |= DFES_ORD_INTL_LDF_MSK;

                    if((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u)
                    {
                        /* LDF==1 AND TESTED ==1  repeat the "failed" of this driving cycle
                         * (timing not realistic, but the entry state is consistent
                         *  otherwise the FLC counting might not be executed - unexpected!)*/
                        DFES_stOrdImdt[idxEntry] |= DFES_ORD_INTL_FAILD_MSK;
                    }
                }
                else
                {
                    /* erase the miss-addressed/incomplete entry */
                    /* there is no transition handling, because there is no DFC_st transition */
                    DFES_numDFCImdt[idxEntry] = DFC_UNUSED;
                    DFES_prioEntryImdt[idxEntry] = DFES_PRIO_ENTRY_EMTPY;
                    DFES_entrySt[idxEntry] = DFES_ENTRYST_ERASED;
                }
            }
            DSM_LCK_END();

            if (monClrEvent != 0u)
            {
                DFES_MON(monClrEvent, numCheckImdt, idxEntry);
            }
        }


        /* 2) lookup for multiple active DFES entries for same DFC
         *                  --> erase entry with higher index (without transition/ROE events...)  */
        /* search for further entries with same DFC-Id with higher entry index,
         * (therefore - search only if current entry is not the last one) */
        if ((idxEntry < (DFES_numEntries - 1u)) && (monClrEvent == 0u))
        {
            uint8  idx;

            for(idx = (idxEntry +1u); idx < DFES_numEntries; idx++)
            {
                if (DFES_numDFCImdt[idx] == numCheckImdt)
                {
                    /* check again and fix under lock
                     * store result to report monitoring report outside of lock                     */

                    DSM_LCK_START();
                    if (DFES_numDFCImdt[idxEntry] == DFES_numDFCImdt[idx])
                    {
                        monClrEvent = DFES_DBLENTRY_DFC_LINE;
                        /* remove the higher-index entry, because the lower-index entry overlays it.
                         * See search algorithm at DFES_GetOrdEntry()
                         */
                        DFES_numDFCImdt[idx] = DFC_UNUSED;
                        DFES_prioEntryImdt[idx] = DFES_PRIO_ENTRY_EMTPY;
                        DFES_entrySt[idx] = DFES_ENTRYST_ERASED;
                    }
                    DSM_LCK_END();
                    if (monClrEvent != 0u)
                    {
                        DFES_MON(monClrEvent, idxEntry, idx);
                        /* current entry not touched - further monitoring possible and required
                         * therefore reset monitoring id variable monClrEvent to continue           */
                        monClrEvent = 0u;
                    }
                }
            }
        }
    }

    stEntry = SrvB_GetBitFieldU8(DFES_stEntry[idxEntry]
                              ,DFES_ST_ENTRY_POS
                              ,DFES_ST_ENTRY_LEN);


    /* 3) Plausibility DFC_st.LDF  DFES_stOrdImdt[].LDF
     *                  --> update DFES_stOrdImdt[].LDF based on DFC_st.LDF
     *
     * 4) Check for implausible values compared with current calibration
     *    (cooperative checking feasible - values handled in scan order
     *     most frequent root cause - calibration change of fault class or fault class contents ...)
     *
     * 4a) Check DFES_ct[Manu|][Ok|Def] versus initial values (which get decremented only)
     * 4b) Check DFES_ctDel in service state versus initial value
     * 4c) Check DFES_ctDel in pending state versus initial value
     * 4d) Check DFES_ctDel in confirmed state versus initial value
     *                  --> erase entry (without transition/ROE events...)
     */
    /* only if Entry is used and already scanned (and still existing) */
    if ((stEntry > (uint) DFES_ST_ENTRY_PRIV_ALLOC_FRZ)  && (monClrEvent == 0u))
    {
        uint8  stDFC;

        /* 3) Check DFC_st.LDF against DFES_stOrdImdt.LDF     */
        if (numCheck == numCheckImdt)
        {
            stDFC = DFC_st[numCheck];

            if (    ((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
                 != ((DFES_stOrdImdt[idxEntry] & DFES_ORD_INTL_LDF_MSK) > 0u )
               )
            {
                /* check again and fix under lock
                 * store result to report monitoring report outside of lock */

                DSM_LCK_START();
                numCheck = DFES_numDFC[idxEntry];
                numCheckImdt = DFES_numDFCImdt[idxEntry];

                if (numCheck == numCheckImdt)
                {
                    stDFC = DFC_st[numCheck];

                    /* to reduce if-nesting depth cases separated */
                    if (    ((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
                         && ((DFES_stOrdImdt[idxEntry] & DFES_ORD_INTL_LDF_MSK) == 0u )
                       )
                    {
                        monClrEvent = DFES_DEFMISLDFORD_DFC_LINE;

                        /* adapt DFES_stOrdImdt to DFC_st */
                        DFES_stOrdImdt[idxEntry] |= DFES_ORD_INTL_LDF_MSK;

                        if((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u)
                        {
                            /* LDF==1 AND TESTED ==1  repeat the "failed" of this driving cycle
                             * (timing not realistic, but the entry state is consistent
                             *  otherwise the FLC counting might not be executed - unexpected!)*/
                            DFES_stOrdImdt[idxEntry] |= DFES_ORD_INTL_FAILD_MSK;
                        }

                    }

                    else if (    ((stDFC & DSM_ST_CHECK_INT_LDF_MSK) == 0u)
                         && ((DFES_stOrdImdt[idxEntry] & DFES_ORD_INTL_LDF_MSK) > 0u )
                       )
                    {
                        monClrEvent = DFES_DEFMISLDFORD_DFC_LINE;
                        /* adapt DFES_stOrdImdt to current DFC_st */
                        DFES_stOrdImdt[idxEntry] &= (uint16)(~(uint16)DFES_ORD_INTL_LDF_MSK);
                    }
                    else
                    {
                        ;
                    }
                }
                DSM_LCK_END();

                if (monClrEvent != 0u)
                {
                    DFES_MON(monClrEvent, numCheck, DFES_idxMonEntry);
                    /* inconsistent LDF - order versus DFC_st corrected
                     *     continue monitoring of entry */
                    monClrEvent = 0;
                }
            }
        }


        /*********************************************************/
        /* 4a) Check entry values against calibration parameters */
        /*     (check not under lock)                            */
        /*********************************************************/

        /* ensure that entry got already scanned (re-entering erased entry slot with same DFC is OK too) */
        if (numCheckImdt == numCheck)
        {
            uint16 numDelTrg;
            uint8  numClass;

            /* get reference to calibration parameters = state fault class */
            numClass = DFES_GetFltCls(numCheck);

            /*
             * fault and healing counters */
            if(   (DFES_ctDef[idxEntry]      > DFES_GetDefectDebCycles(numClass))
                ||(DFES_ctOk[idxEntry]       > DFES_GetHealDebCycles(numClass))
                ||(DFES_ctManuDef[idxEntry]  > DFES_GetManuDefectDebCycles(numClass))
                ||(DFES_ctManuOk[idxEntry]   > DFES_GetManuHealDebCycles(numClass)))
            {
                /* not allowed counter value, set entrySt to erased, remove the entry addressing            */
                monClrEvent = DFES_MXLMPCNT_DFC_LINE;
                /*  no further monitoring necessary encoded in numDelTrg - not in abortMon since last check */
                numDelTrg = DEL_TRIG_NONE;  /* no further monitoring - pretend no delete classification     */
            }
            else
            {
                /* get delete class according to current entry state */
                numDelTrg = DFES_GET_DLC_ENTRYTYPE_ST(DFES_entrySt[idxEntry]);
            }

            /* 4b, 4c, 4d)
             * check max. violation of delete counter (depends on current entry state)
               get the correct trigger type, use the same selection as in the DLC initialization and compare
               [executed only if not already selected for erasing due to fault/healing counters ...]
             */
            switch (numDelTrg)
            {
                case DEL_TRIG_CUST:
                if(DFES_ctDel[idxEntry] > DFES_GetDelCyclesCust(numClass))
                {
                    /* not allowed counter value, set entrySt to erased, remove the entry addressing */
                    monClrEvent = DFES_MXDELCNTS_DFC_LINE;
                }
                break;

                case DEL_TRIG_PEN:
                if(DFES_ctDel[idxEntry] > DFES_GetDelCyclesPend(numClass))
                {
                    /* not allowed counter value, set entrySt to erased, remove the entry addressing */
                    monClrEvent = DFES_MXDELCNTP_DFC_LINE;
                }
                break;

                case DEL_TRIG_OBD:
                if(DFES_ctDel[idxEntry] > DFES_GetDelCyclesValid(numClass))
                {
                    /* not allowed counter value, set entrySt to erased, remove the entry addressing */
                    monClrEvent = DFES_MXDELCNTO_DFC_LINE;
                }
                break;

                default:
                    /* DEL_TRIG_NONE - will lead to no [additional] plausibility checking            */
                break;
            }

            if (monClrEvent != 0u)
            {
                /* at least one of the current data is out of the expected range -
                 * erase entry after checking that entry still occupied by same DFC
                 * store erasing event in monitoring labels                         */
                DSM_LCK_START();
                numCheckImdt = DFES_numDFCImdt[idxEntry];
                if (numCheckImdt == numCheck)
                {
                    DFC_clrStMem(numCheckImdt);

                    DFES_numDFCImdt[idxEntry] = DFC_UNUSED;
                    DFES_prioEntryImdt[idxEntry] = DFES_PRIO_ENTRY_EMTPY;
                    DFES_entrySt[idxEntry] = DFES_ENTRYST_ERASED;
                }
                DSM_LCK_END();

                /* monitoring reported since implausibility found (even if entry got preempted ...) */
                DFES_MON(monClrEvent, numCheck, DFES_idxMonEntry);
            }
        }
    }
    DFES_idxMonEntry ++;
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * Consistency checks of DFCs versus to DFES entries
 *
 * checks in the background consistency of DFCs and does repair if necessary.
 * Iterates over all DFCs via DFES_idxMonDFC.
 *
 * \param            void
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_MonitorDFC( void )
{
    uint16 numCheck;
    uint8  stDFC;
    uint8  stMem;

    __PRAGMA_USE__dsm__20ms__RAM__x16__START
    static uint16 DFES_idxMonDFC;   /* Index of DFC entry to check */
    __PRAGMA_USE__dsm__20ms__RAM__x16__END


    /*********************************************************************************************/
    /* increment scan index first. Together with overflow handling this guarantees that no
       values outside the range are occurring due to missing initialization */

    /* check 0 should be skipped, because it is only a dummy */
    DFES_idxMonDFC ++;
    if(DFES_idxMonDFC >= DSM_ctCfgDFCMax)
    {
        DFES_idxMonDFC = 1;
    }

    /* Monitoring based on DFC
     *
     * 1) Check missing surplus MEM (without matching DFES entry)
     *                  --> clear Mem flag; [in case of LDF==1 a retry may create a complete entry]
     *
     * 2) Check plausibility of DFC_st
     *    2a  DFC_st.TST == 1 && DFC_st.DA = 0 && DFC_st.LDF == 1 && DFC_st.faultLevel < 50%
     *                  --> clear LDF (without further notification, ROE ...)
     *    2b  DFC_st.TST == 1 && DFC_st.DA = 0 && DFC_st.LDF == 0 && DFC_st.faultLevel >= 50%
     *                  --> set LDF (without ROE...)
     *                      in case of missing Mem-flag (and feasible entry)
     *                      [re] enter DFC in DFES via usual DFES-report including all notifications
     */

    numCheck = DFES_idxMonDFC;

    DSM_LCK_START();
    /* (stDFC + stMem) consistency is necessary for consistency checks */
    stDFC = DFC_st[numCheck];
    stMem = (uint8)DFC_GetStMem(numCheck);
    DSM_LCK_END();

    if(stMem > 0u)
    {
        /* verify stMem against DFES_numDFCImdt */
        uint8 foundEntry = IDX_NOT_VALID;
        uint8 idxEntry;

        for (idxEntry=0;   (idxEntry < DFES_numEntries)
                         &&(foundEntry == IDX_NOT_VALID); idxEntry++)
        {
            if (DFES_numDFCImdt[idxEntry] == numCheck)
            {
                foundEntry = idxEntry;
            }
        }

        if (foundEntry == IDX_NOT_VALID)
        {
            /* no entry found, verify again and fix under lock
             * store result to report monitoring report outside of lock */
            bool stRepMon = FALSE;

            DSM_LCK_START();

            for (idxEntry=0;   (idxEntry < DFES_numEntries)
                             &&(foundEntry == IDX_NOT_VALID); idxEntry++)
            {
                if (DFES_numDFCImdt[idxEntry] == numCheck)
                {
                    foundEntry = idxEntry;
                }
            }

            if(  (foundEntry == IDX_NOT_VALID)
               &&(DFC_GetStMem(numCheck) > 0)
               )
            {
                DFC_clrStMem(numCheck);
                stRepMon = TRUE;
            }

            DSM_LCK_END();

            if (stRepMon)
            {
                DFES_MON(DFES_MEMNOENTR_DFC_LINE, DFES_idxMonDFC, stDFC);
            }
        }

    }


    /*********************************************************************************************/
    /* check the last debounced fault state. Check can be only done if no debouncing in progress */
    if((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u)
    {
        /* check for last debounced state                   */
        if((stDFC & DSM_ST_CHECK_INT_FAULT_MSK) < DSM_FAULT_INT_PERCENT_50)
        {
            /* debounce not active */
            if((stDFC & DSM_ST_CHECK_INT_DA_MSK) == 0u )
            {
                if((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
                {
                    /* not compatible to satellite serialization concept: reset LDF flag */
                    DSM_LCK_START();
                    /* check if correction decision is still valid */
                    if (DFC_st[numCheck] == stDFC)
                    {
                        DFC_st[numCheck] &= (DSM_SFCInt_t)(~(DSM_ST_CHECK_INT_LDF_MSK));
                    }
                    DSM_LCK_END();

                    DFES_MON(DFES_DEBOKMISS_DFC_STATE, DFES_idxMonDFC, stDFC);
                }
            }
        }
        /* if checkstate is faulty */
        else
        {
            /* debounce not active */
            if((stDFC & DSM_ST_CHECK_INT_DA_MSK) == 0u )
            {
                if((stDFC & DSM_ST_CHECK_INT_LDF_MSK) == 0u)
                {
                    /* not compatible to satellite serialization concept: set LDF */
                    DSM_LCK_START();
                    /* check if correction decision is still valid */
                    if (DFC_st[numCheck] == stDFC)
                    {
                        /* set LDF flag in DFC state */
                        DFC_st[numCheck] |= (DSM_SFCInt_t)(DSM_ST_CHECK_INT_LDF_MSK);
                    }
                    DSM_LCK_END();

                    DFES_MON(DFES_DEBDEFMISS_DFC_STATE, DFES_idxMonDFC, stDFC);

                }
                /**********************************************************************************/
                /* Check if there is no Mem flag but error present and memory available
                   (a possible replacement is not checked up to now, also only 100% debouncing
                   is checked)                                                                    */

                /* MISRA RULE 33 VIOLATION: no side effects by inline function */
                if(   (stMem == 0u)                           /* no memory flag set               */
                    &&(DFES_ctEntryUsed < DFES_numEntries)    /* not all entries occupied         */
                    /* Note:
                     * the central actor causes a delay to DFES_ctEntry so DFES might already be full,
                     * but we accept those additional retries to enter DFES until this update occurred
                     */
                    &&(DFES_stOutstate > 0)               /* and outstate valid                   */
                    &&(DFES_GetFltCls(numCheck) > 0u)     /* and class not blocked                */
                    /* and DFC independent from ECU Id or current ECU Id selected                 */
                    && (   (DFC_GetCtlMSSelect(numCheck) == 0)
                        || (DFC_GetCtlMSECUId(numCheck) == DFC_GetECUId()) )
                                                          /* and DFES not blocked                 */
                    &&((DFES_stDTCStorage & getDTCGroupMskOfEvent(numCheck))  == 0u)
#if (DSM_DOBD_SC > 0)
                /*  Additional condition for new DOBD entries: not reaching the defined limit     */
                    &&((!DFESObsvr_disblDOBDEntry) || (DFES_FltPara_DOBD(DFES_GetFltCls(numCheck) ) == 0))
#endif
                )
                {
                    /* Entry is missing. It may be possible that the dfes is already full, because
                       the counter value is generated with a delay. But the DFC is clearly not
                       contained within the dfes, because this would have set the mem flag immediately.
                       To reset the dfc status (like in EDC16) is no good idea, because the
                       inhibit reaction is influenced and it is not sure that this dfc is
                       recognized again. So another report is triggered. This produces of course
                       wrong environment conditions. */

                    DFES_stPrepRprtType stDfesRprt;
                    bool                stRepMon = FALSE; /* is a monitoring report necessary */

                    /* prepare input result for fault code memory
                     * (the Result may be 50% (0b10) or 100% (0b11) is derived from stDFC) */
                    stDfesRprt = DFES_PrepRprtUnLockd(numCheck,                             /*DFC-Id   */
                                                      (stDFC & DSM_ST_CHECK_INT_FAULT_MSK), /*Result   */
                                                      TRUE,                                 /*Tested   */
                                                      DSM_DEBOUNCE_PERCENT_100);            /*Debounced*/

                    DSM_LCK_START();
                    /* check if inconsistent state is still present under lock
                     * and re-trigger DFES report                     */
                    /* MISRA RULE 12.4 VIOLATION: The right hand operand contains no side effects, only status query */
                    if(  (stDFC == DFC_st[numCheck])
                       &&(stMem == DFC_GetStMem(numCheck))
                       &&(stDfesRprt.stResTrig > DFES_RPRT_NO)
                    )
                    {
                        DFES_ReportLocked(numCheck,
                                          stDfesRprt);
                        stRepMon = TRUE;
                    }
                    DSM_LCK_END();

                    if (stRepMon)
                    {
                        DFES_MON(DFES_RETRYENTRY_DFC_STATE, DFES_idxMonDFC, stDFC);
                    }
                }
            }
        }
    }

    /* Set DFC_st of static unused DFCs cyclically
     * to react faster on calibration changes.
     * no locking is required because static unused DFCs have a stable state
     *
     * Inhibit adjustment according calibrated disable (change of disable mask)
     * is only executed via inhibit monitoring since no report is called here - the DFC_st gets set only
     */
    if ((DFC_GetCtlDisableMsk(numCheck) & (uint32)DSM_SetZDisblMsk) > 0)
    {
        uint32 stBuf; /* buffer for DDRC_st value */

        /* set tested and tested since clear flag for readiness calculation */
        DFC_st[numCheck] = (DSM_SFCInt_t) (  DSM_ST_CHECK_INT_TSC_MSK /* tested since clear*/
                                           | DSM_ST_CHECK_INT_TST_MSK /* tested flag       */
        );

        /* Also write initial values to DDRC_st and set TST-flag in DDRC_st */
        if(numCheck < DSM_ctCfgPreDebEvntUDMax) /* 32 bit Ram access */
        {
            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = DSM_CHECK_DEB_TI_MAX;

            /* set tested flag */
            SetDebTst(stBuf);

            /* Write local copy of DDRC status back to global variable */
            ctPreDeb(numCheck) = stBuf;
        }
        else if(numCheck < DSM_ctCfgPreDebEvntSmMax) /* 16 bit Ram access */
        {
            /* set all timer bits in the debounce ram = timer inactive */
            stBuf = (uint32) DSM_CHECK_DEBSM_TI_MAX;

            /* set tested flag */
            SetDebSmTst(stBuf);

            /* Write local copy of DDRC status back to global variable */
            ctPreDebSmall(numCheck) = (uint16) stBuf;
        }
        else
        {
            /* Satisfy MISRA */
        }

        #if (DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC > 0)
        
        DSM_LCK_START();
        /* Clear Unconfirmed This KeyOn-Cycle flag in case the DFC is statically disabled */
        DFC_clrStUnCfmdThisKeyOnCyc(numCheck);
        DSM_LCK_END();
        
        #endif
    }
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
