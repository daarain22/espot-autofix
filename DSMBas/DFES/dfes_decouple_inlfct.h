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


#ifndef _DFES_DECOUPLE_INLFCT_H
#define _DFES_DECOUPLE_INLFCT_H

#ifndef DSM_DOBD_SC
    #error >>>> 'DSM_DOBD_SC' undefined!
#endif

#ifndef DSM2AUTOSAR_DCMIF_SC
    #error >>>> 'DSM2AUTOSAR_DCMIF_SC' undefined!
#endif

/* include sequence constrains documented in dfes_inf.h */

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

/*
 * DFES must handle order data immediately and consistently under lock.
 * Macro implementation is runtime efficient and more reliable than inline keyword, but has functional limitations.
 * LOCAL_INLINE will always inline according coding guideline, so we start with LOCAL_INLINE
 */

/**
 ***************************************************************************************************
 * DFES_GetOrdEntry searches for entry assigned to DFC at order level.
 * If you call this function under lock,
 * the entry assignment / return values is stable for the locked sequence.
 * If you call this function without lock,
 * the return value can be invalidated any time!
 *
 * \param      numDfc; search entry for this DFC
 * \return     index of DFC's entry or IDX_NOT_VALID
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint8 DFES_GetOrdEntry(uint16 numDfc);
LOCAL_INLINE uint8 DFES_GetOrdEntry(uint16 numDfc)
{
    uint8 retEntry = IDX_NOT_VALID;
    uint8 idxEntry;

    if (DFC_GetStMem(numDfc) > 0)
    {
        for (idxEntry=0; idxEntry < DFES_numEntries; idxEntry++)
        {
            /* erased entries show 0 in DFES_numDFCImdt[idxEntry]
             * unless numDfc == 0 a unique return value is expected! */
            if (DFES_numDFCImdt[idxEntry] == numDfc)
            {
                return (idxEntry);
            }
        }
    }
    return (retEntry);
}


 /**
  ***************************************************************************************************
  * DFES_GetOrdValidEntry searches for entry assigned to DFC at order level.
  * You calls the function under lock, and you give suggested entry to reduce the runtime under lock.
  * You search the suggested entry without lock, and you do the validation under lock afterwards.
  *
  * \param      numDfc; search entry for this DFC
  * \param      idxSuggEntry; DFC's entry evaluated before without using lock
  * \return     index of DFC's entry or IDX_NOT_VALID
  * \seealso
  * \usedresources
  ***************************************************************************************************
  */
LOCAL_INLINE uint8 DFES_GetOrdValidEntry(uint16 numDfc, uint8 idxSuggEntry);
LOCAL_INLINE uint8 DFES_GetOrdValidEntry(uint16 numDfc, uint8 idxSuggEntry)
{
   uint8 validEntry = (uint8)idxSuggEntry;

   /* optimized via short circuit evaluation */
   if ((validEntry == IDX_NOT_VALID) || (DFES_numDFCImdt[validEntry] != numDfc))
   {
       validEntry = DFES_GetOrdEntry(numDfc);
   }
   return (validEntry);
}


/**
 ***************************************************************************************************
 * DFES_CreatOrdEntry creates a new entry for DFC and sets a initialization requests.
 * You must call this function under lock, and you must have already assured that there is no entry
 * under the same lock!
 *
 * To avoid unnecessary changes any new entry must have a higher priority to
 * preempt an existing entry.
 *
 *
 * \param      numDfc; create entry for this DFC
 * \param      newEntryPrio; priority for new created entry
 *
 * \return     index of DFC's entry or IDX_NOT_VALID
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint8 DFES_CreatOrdEntry(uint16 numDfc, uint8 newEntryPrio);
LOCAL_INLINE uint8 DFES_CreatOrdEntry(uint16 numDfc, uint8 newEntryPrio)
{
    uint16  lowestEntryPrio;
    uint8   idxLowestPrio;
    uint8   idxEntry;

    newEntryPrio = newEntryPrio - 1u;    /* see comment below about tie rule and idxSequence... */

    /* incoming entry has no sequence part, so it must displace with own higher priority part */
    lowestEntryPrio = ((uint16)newEntryPrio << 8);  /* comparison priority of new entry */
    idxLowestPrio   = IDX_NOT_VALID;          /* no feasible entry index found - initialization */

    for (idxEntry=0; idxEntry < DFES_numEntries; idxEntry++)
    {
        uint16 entryPrio;

        /* encode sequence priority in lower byte,
         * complement of DFES_idxSequence assigns to oldest entries = lowest DFES_idxSequence the highest priority
         *
         *  Using the cooperatively handled idxSequence in a preemptive decision needs additional justification:
         *  If the new entry is compared with already scanned entries the idxSequence value is valid
         *  (any racing dependencies faster than the scan frequency are not deterministic...)
         *  If the new entry gets compared with a just preempted, still not scanned entry the read idxSequence
         *  does not match to the entry. When selecting a new "preemption candidate" this just entered entry
         *  should be selected (youngest entry ...). Comparisons between several not scanned entries are random,
         *  but according to the scanning frequency resolution the entries happened "at the same time".
         *  Therefore the priority for a new entry is lowered by one (less than the estimated value - replacing idxSequence).
         *
         *  In order to get a fair competition between newly (not scanned) stored entries and the just regarded entry
         *  the comparison value must already be diminished by one - and needs a  "greater" priority
         *  to replace an existing entry. Therefore the (-1) at initialization of  "lowestEntryPrio" above. */
        entryPrio = ((uint16)DFES_prioEntryImdt[idxEntry] << 8) + (uint8)(~(DFES_idxSequence[idxEntry]));

        /* a check for difference > 1 can avoid that DFCs with same incoming priority replace each other
         * until the entry priority has been updated!
         */
        if (entryPrio < lowestEntryPrio)
        {
            /* an entry with lower priority was found */
            idxLowestPrio   = idxEntry;
            lowestEntryPrio = entryPrio;
        }
    }

    if(idxLowestPrio != IDX_NOT_VALID)
    {
       /* displace the lowest entry */
        DFC_clrStMem(DFES_numDFCImdt[idxLowestPrio]);
        DFES_numDFCImdt[idxLowestPrio]    = numDfc;
        /* We give new entries a priority penalty of -1 to extend the TIE RULE between existing entries
         * to new not scanned entries (as long as DFES_idxSequence[] is not updated)
         * assumptions newEntryPrio-dfcPart <=127 (level distance >1)
         *             newEntryPrio-targetStatePart <= 127 (level distance >1)
         *             so the sum is <= 254
         *             newEntryPrio is > 0 because it had really higher priority than idxLowestPrio
         */
        DFES_prioEntryImdt[idxLowestPrio] = newEntryPrio;
        DFES_stOrdImdt[idxLowestPrio]     = DFES_ORD_INIT_VAL;
        DFES_stDataImdt[idxLowestPrio]    = DFES_ST_DATA_INIT_VAL;
        DFC_setStMem(numDfc);
        /* We do not update DFES_idxSequence[idxLowestPrio], central actor does this later
         * DFES_idxSequence[] stays unlocked. If it changes while we use (and locally store) it
         * as TIE RULE here, we will accept it.
         *  Addendum we could lock the 2 central actor write accesses to DFES_idxSequence[]
         *  - writing at scan order could be under lock together with priority update
         *  - writing at defragmentation under lock
         */
    }
    return (idxLowestPrio);
}


/**
 ***************************************************************************************************
 * DFES_UpdDataSt does a data state update, including alternative data state if necessary.
 * You must call this function under the lock which assures the entry assignment!
 *
 * \param      idxStableEntry; an outside lock must guarantee the stability of this input parameter
 * \param      dataInput; input trigger for the environment data state machine
 *
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE void DFES_UpdDataSt(uint8 idxStableEntry, uint8 dataInput);
LOCAL_INLINE void DFES_UpdDataSt(uint8 idxStableEntry, uint8 dataInput)
{
    uint8 stData;

    /* handle always the current data state */
    stData = DFES_stDataImdt[idxStableEntry];
    stData = DFES_stMacData[  (stData * DFES_DATA_NR_TRIGGER)
                            + (DFES_CNV_RPRT_TO_DATA_TRIG(dataInput))
                           ];
    DFES_stDataImdt[idxStableEntry] = stData;


    /* check if alternative data state handling is necessary */
    if ((DFES_stOrdImdt[idxStableEntry] & DFES_ORD_TRAN_MSK) > 0)
    {
        stData = DFES_stDataImdtTrans[idxStableEntry];
        stData = DFES_stMacData[  (stData * DFES_DATA_NR_TRIGGER)
                                + (DFES_CNV_RPRT_TO_DATA_TRIG(dataInput))
                               ];
        DFES_stDataImdtTrans[idxStableEntry] = stData;
    }
}


/**
 ***************************************************************************************************
 * DFES_UpdIntlRes updates the result of the current interval.
 * You must call this function under the lock which assures the entry assignment!
 *
 * \param      idxStableEntry; an outside lock must guarantee the stability of this input parameter
 * \param      keepOrdMsk; keep / erase bits
 * \param      setOrdMsk;  set bits
 *
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE void DFES_UpdIntlRes(uint8 idxStableEntry, uint16 keepOrdMsk, uint16 setOrdMsk);
LOCAL_INLINE void DFES_UpdIntlRes(uint8 idxStableEntry, uint16 keepOrdMsk, uint16 setOrdMsk)
{
    /* update current interval result */
    DFES_stOrdImdt[idxStableEntry] &= keepOrdMsk;
    DFES_stOrdImdt[idxStableEntry] |= setOrdMsk;
}

/**
 ***************************************************************************************************
 * DFES_SetOrdTran sets the order of entry into transition mode.
 * You must call this function under the lock which assures the entry assignment!
 *
 * \param      idxStableEntry; an outside lock must guarantee the stability of this input parameter
 * \param      stLdfNew; LDF initial value for new current order
 * \return
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE void DFES_SetOrdTran(uint8 idxStableEntry, bool stLdfNew);
LOCAL_INLINE void DFES_SetOrdTran(uint8 idxStableEntry, bool stLdfNew)
{
    uint16 currOrd;

    /* copy current order to preTran order (the logical interval to be handled first) */
    currOrd = SrvB_GetBitFieldU16(DFES_stOrdImdt[idxStableEntry],
                                    DFES_ORD_CURR_INTL_POS,
                                    DFES_ORD_INTL_LEN);
    SrvB_PutBitFieldU16(&(DFES_stOrdImdt[idxStableEntry]),
            DFES_ORD_PRETRAN_INTL_POS,
            DFES_ORD_INTL_LEN,
            currOrd);

    /* clear current order, update LDF next (start from scratch with new logical interval)
     * [clearing the 3 bits of the buffer (all except LDF) would be an other approach;
     *  but due to "reset at init" the LDF value after transition may vary ...]  */
    SrvB_PutBitFieldU16(&(DFES_stOrdImdt[idxStableEntry]),
            DFES_ORD_CURR_INTL_POS,
            DFES_ORD_INTL_LEN,
            DFES_ORD_INTL_EMPTY_VAL);
    /* update current order LDF */
    SrvB_PutBitU16(&(DFES_stOrdImdt[idxStableEntry]), DFES_ORD_INTL_LDF_POS, stLdfNew );

    /* set transition */
    DFES_stOrdImdt[idxStableEntry] |= DFES_ORD_TRAN_MSK;

    /* init alternative data handling */
    /* as long as DFES_ST_DATA_ALTV_STRT_VAL is an fixed value, we could do the initialization for transition
     * at another place with less lock time, e.g. at transition processing because alternative data handling is only relevant
     * during transition.
     */
    DFES_stDataImdtTrans[idxStableEntry] = DFES_ST_DATA_ALTV_STRT_VAL;
}


/**
 ***************************************************************************************************
 * DFES_PrepRprtUnLockd prepares a potential DFES report, based on DFC result and calibration.
 * Dfc to dfes_entry relation is not necessary, so the function does not require an outside lock.
 * DFES_PrepRprtUnLockd is reversible in means of DFC_st rollback.
 *
 * \param            numDfc (number of the check which should be entered into the DFES)
 * \param            stResult (fault level)
 * \param            stTst (tested flag of check)
 * \param            stDeb (debounce status )
 * \return           DFES_stPrepRprtType; prepared result to report under lock
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE DFES_stPrepRprtType DFES_PrepRprtUnLockd(uint16 numDfc
                , uint                  stResult
                , uint                  stTst
                , uint                  stDeb);
LOCAL_INLINE DFES_stPrepRprtType DFES_PrepRprtUnLockd(uint16 numDfc
                , uint                  stResult
                , uint                  stTst
                , uint                  stDeb)
{
    DFES_stPrepRprtType retVal;
    uint   numClass;
    uint   stWiggle;
    uint16 keepOrdMsk;
    uint16 setOrdMsk;
    uint8  stResTrig;    /* result of report */
    uint8  newEntryPrio; /* priority of new assigned entry */
    uint8  idxSuggEntry; /* search DFC's entry without lock to speed up search within lock */
    bool   allwNewEntry; /* is new entry allowed */

    keepOrdMsk   = MAXUINT16; /* neutral value */
    setOrdMsk    = 0x00;      /* neutral value */
    newEntryPrio = 0u;
    stResTrig    = DFES_RPRT_NO; /* default result is no trigger */
    idxSuggEntry = IDX_NOT_VALID;
    allwNewEntry = FALSE;

    numClass = DFES_GetFltCls(numDfc); /* only real DFCs are passed as parameter !*/

    /* MISRA RULE 33 VIOLATION: caused by library  */
    if(    (numClass > 0u)                                      /* fault class is not 0           */
        && (   (DFC_GetCtlMSSelect(numDfc) == 0)                /* DFC independent from ECU Id or */
            || (DFC_GetCtlMSECUId(numDfc) == DFC_GetECUId()) )  /* current ECU Id selected        */
            )
    {
        /* first of all limit the input values to the allowed value range */
        stResult = (uint)DSM_MinU((uint32)stResult,(uint32)DSM_FAULT_INT_PERCENT_100);
        stDeb    = (uint)DSM_MinU((uint32)stDeb,(uint32)DSM_DEBOUNCE_PERCENT_100);

        stWiggle =    (DFES_GetStWiggle() > 0u)             /* wiggle test active              */
                   && (DFC_GetCtlWiggleSup(numDfc) > 0);    /* wiggle test calib. for this DFC */

        /******************************************************************************************/
        /* Generate input for interval result and data state                                      */
        /******************************************************************************************/

        /* check if fault level >= 50% */
        if (stResult >= DSM_FAULT_INT_PERCENT_50)
        {
            if((stDeb >= DFES_GetSdwDebLimit(numDfc))   /* if shadow limit is reached             */
               || (stWiggle > 0u))                      /* or wiggle test active                  */
            {
                if((stDeb == DSM_DEBOUNCE_PERCENT_100)  /* if debouncing has elapsed              */
                   || (stWiggle > 0u))                  /* or wiggle test active                  */

                {
                    /* Legacy behavior from Mx17
                     * redundancy from "debounced" (stDeb == DSM_DEBOUNCE_PERCENT_100) versus
                     * "tested" information (stTst > 0u) leads to
                     * "failed" DFES entry even without tested i.e. (stTst == 0)! */
                    stResTrig = DFES_RPRT_FAILED;

                    /* handle ISO14229 first/most recent failed DTC */
                    if ((stTst > 0u))
                    {
                        /* Filter fault class zero(0), Tester invisible, static disabled  */
                        /* UDS.DTC = 0(when DSM2AUTOSAR_DCMIF_SC = 1) DFCs                */
#if((DSM2AUTOSAR_DCMIF_SC == 0) || (DSM2AUTOSAR_DCMIF_SC == 1))
                        if(isDTCfiltered(numDfc) == FALSE)
#endif
                        {
                            /* lock would be necessary if uint16 access was not atomic */
                            DFES_ISORcntFailDFC = (uint16)numDfc;
                            if (DFES_ISOFrstFailDFC == DFC_UNUSED)
                            {
                                /* do not care if FrstFailDFC != DFC_UNUSED in between */
                                DFES_ISOFrstFailDFC = (uint16)numDfc;
                            }
                        }
                    }
                }
                else
                {
                    stResTrig = DFES_RPRT_SHADOW;
                }
            }
        }
        else
        {
            /* check for healing event */
            if(   (stDeb == DSM_DEBOUNCE_PERCENT_00)  /* if debounce level is 0                   */
               && (stTst > 0u))                       /* and tested flag set                      */
            {
                stResTrig = DFES_RPRT_PASSED;
            }
        }


        if(stResTrig > DFES_RPRT_DLTSUSFRZ) /* is equal to > DFES_RPRT_NO in this context */
        {
            /*  prepare interval order and data update */
            if (stResTrig == DFES_RPRT_PASSED)
            {
                /* clear LDF */
                keepOrdMsk = ~((uint16)(DFES_ORD_INTL_LDF_MSK));
                /* set passed */
                setOrdMsk = (uint16) DFES_ORD_INTL_PASSD_MSK;
            }
            else /* implies (stResTrig > DFES_RPRT_PASSED), so here SHADOW / FAILED, */
            {
                if (stResTrig == DFES_RPRT_FAILED)
                {
                    /* set LDF and failed */
                    setOrdMsk = (uint16) (DFES_ORD_INTL_LDF_MSK | DFES_ORD_INTL_FAILD_MSK);
                }
                else    /* i.e. SHADOW request */
                {
                    setOrdMsk = (uint16) (DFES_ORD_INTL_SHDW_MSK);
                }

                /* AUTOSAR feature - always fulfilled in DGS context only */
                if(  ((DFES_stDTCStorage & getDTCGroupMskOfEvent(numDfc))  == 0u)
                )
                {
                    allwNewEntry = TRUE;
                }

#if (DSM_DOBD_SC > 0)
                /*  Reaching the defined limit prohibits new DOBD entries */
                if ( (DFES_FltPara_DOBD(DFES_GetFltCls(numDfc) ) > 0) && DFESObsvr_disblDOBDEntry)
                {
                    allwNewEntry = FALSE;
                }
#endif

                if (allwNewEntry)
                {
                    if (stResTrig == DFES_RPRT_SHADOW)
                    {
                        /* lower priority for new shadow entries */
                        newEntryPrio = DFES_GetPrioDfcEntrySt(numDfc, DFES_ENTRYST_SHADOW);

                    }
                    else /* implies (stResTrig == DFES_RPRT_FAILED) */
                    {
                        newEntryPrio = DFES_GetPrioDfcEntrySt(numDfc, DFES_ENTRYST_PENDING);
                    }
                }
            }

            /* search for entry before lock */
            idxSuggEntry = DFES_GetOrdEntry(numDfc);
        }
    }

    retVal.keepOrdMsk   = keepOrdMsk;
    retVal.setOrdMsk    = setOrdMsk;
    retVal.stResTrig    = stResTrig;
    retVal.newEntryPrio = newEntryPrio;
    retVal.idxSuggEntry = idxSuggEntry;
    retVal.allwNewEntry = allwNewEntry;

    return (retVal);
}


/**
 ***************************************************************************************************
 * DFES_ReportLocked must run completely under outside lock, which protects the DFC_st update.
 * It uses a pre-calculated result from DFES_PrepRprtUnLockd to reduce the runtime.
 *
 * \param            numDfc; number of the check which should be entered into the DFES
 * \param            dfesRprt; pre-calculated result
 * \return           void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE void DFES_ReportLocked(uint16              numDfc,
                       DFES_stPrepRprtType dfesRprt);
LOCAL_INLINE void DFES_ReportLocked(uint16              numDfc,
                       DFES_stPrepRprtType dfesRprt)
{
    uint8 stResTrig = dfesRprt.stResTrig;

    if(stResTrig > DFES_RPRT_NO) /* already checked at calling place */
    {
        uint8 idxSuggEntry = dfesRprt.idxSuggEntry;
        uint8 idxDfesLck; /* valid entry under lock */

        /* validate suggested entry */
        idxDfesLck = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);

        /* create and delete freeze frame requests are not handled in this call! */
        if(  (stResTrig > DFES_RPRT_PASSED)
           &&(dfesRprt.allwNewEntry)
           &&(idxDfesLck == IDX_NOT_VALID)
        )
        {
            /* try to create a new entry */
            idxDfesLck = DFES_CreatOrdEntry(numDfc, dfesRprt.newEntryPrio);
        }

        if (idxDfesLck != IDX_NOT_VALID)
        {
            /* entry exists - either new or previously allocated
             * - now merge new order information to current order state */
            DFES_UpdIntlRes(idxDfesLck, dfesRprt.keepOrdMsk, dfesRprt.setOrdMsk);
            DFES_UpdDataSt(idxDfesLck, stResTrig);
        }
    }
}
#endif
