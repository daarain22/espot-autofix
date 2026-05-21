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

#include "common.h"
#include "dfes_inf.h"

/* Scans all DFES entries
 * DFES_GetNxtInhbRlv - get next inhibit relevant entry state
 *  */

/**
 ***************************************************************************************************
 * This function is called from the inhibit monitoring for recalculation of the FId states
 *
 * DFES_GetNxtInhbRlv - get next inhibit relevant entry state
 *
 * The next active entry and the according inhibit state of this entry is passed to the caller.
 *
 * The search state "idxLine" provided by the caller stores the seach progress. Initialized with 0
 * the search starts from scratch. The next entry (DFES index) to be searched is stored in idxLine.
 * After scanning the whole DFES no feasible line index will be found in idxLine.
 * If the return value is true an active entry (mem flag set) is found and passed into the referenced
 * parameter set. The content of *idxDFC and *stInh are only valid if TRUE is returned.
 *
 * Initializing idxLine with 0 and executing this function in a while loop will return (at least) all
 * inhibit relevant entries.
 *
 *
 * \param            uint16* idxLine  - index after last FOUND position;
 *                                      0 indicates a new search; incrementing is done in this function
 * \param            uint16* idxDFC   - DFC of the active entry
 * \param            uint32* stInh    - DFES inhibit state of the found entry
 * \return           bool             - valid entry returned in referenced variables
 ***************************************************************************************************
 */
bool DFES_GetNxtInhbRlv(uint16* idxLine, uint16* idxDFC, uint32* stInh)
{
    uint16 idx = *idxLine ;
    bool found = FALSE;

    while (idx < DFES_numEntries)
    {
        /* To support DINH observer - especially the MIL-On limit - all active entries
         * are passed to the inhibit monitoring (the suspected caller of this function).
         * All acknowledged DFCs with mem flag set are considered as active.
         *
         * The "real" inhibit relevance is checked/determined by the inhibiter itself
         * based on the passed data.
         *  DFC_unused not considered as entry */
        if ((DFES_numDFCAck[idx] > 0u)
            && (DFC_GetStMem(DFES_numDFCAck[idx]) > 0))
        {
            /* active inhibit found - return value set for monitoring */
            *stInh = (uint32)DFES_stInh[idx];
            *idxDFC = DFES_numDFCAck[idx];
            idx++;                  /* next invocation continues search at next position */
            found = TRUE;
            break;
        }
        idx++;
    }
    *idxLine = idx;                 /* not feasible index DFES_numEntries might get returned  */
    return (found);
}

/**
 ***************************************************************************************************
 * This function is called to maintain the inhibit relevant DFES state DFES_stInh[]
 * including the dynamic reporting to DINH on a relevant DFES state change.
 * The function is called from the scanning DFES_100ms() - at each 2nd invocation -
 * same actor which means no racing or concurrent state changes are expected.
 *
 * DFES_HandleInhOnChng() - handles inhibit relevant changes
 *
 *
 * \param            uint8 idxLine  - line to be observed (potential inhibit source)
 ***************************************************************************************************
 */
void DFES_HandleInhOnChng(uint8 idxLine)
{
    /* compute DFES/DFC specific inhibit relevant state
     * report any change to inhibiter. */
    uint8   stInh;              /* local copy of inhibit relevant DFES state  */
    uint8   stEntry;            /* stEntry of regarded line */
    uint16  newDFCnum;          /* current DFC number of entry */

    /* computation of relevant information: */
    stInh = 0u;          /* initial state for "not existing" entries */
    newDFCnum = DFES_numDFC[idxLine];
    stEntry = (uint8) SrvB_GetBitField(DFES_stEntry[idxLine]
                              ,DFES_ST_ENTRY_POS
                              ,DFES_ST_ENTRY_LEN);

    if (newDFCnum != DFES_numDFCAck[idxLine])
    {
        /* Handle new entry (new or preemption - DFC Id of line changed)
         * in case of erased entry (DFES_numDFCAck[idxLine] == 0 encoded) avoid
         * activation even if MEM flag of DFC set due to other entry line ...
         *
         * erase any active inhibit states/traces from old numDFC
         * set DFES_numDFCAck[] to new DFC unless in erased state  */
        if (DFES_stInh[idxLine] != 0u)
        {
            if (DFES_numDFCAck[idxLine] > 0u)
            {
                DINH_UdtDFESInh(DFES_numDFCAck[idxLine], (uint32)DFES_stInh[idxLine], (uint32) stInh );
            }
            DFES_stInh[idxLine] = 0u;
        }
        /* all active inhibit influence due to old DFC deleted
         *
         * now acknowledge new DFC if entry is really active
         * (due to permanent DFC active state detection not simple) */

        if ((stEntry > DFES_ST_ENTRY_PRIV_HISTORY)  ||
                ((stEntry == DFES_ST_ENTRY_PRIV_HISTORY) &&
                        ((DFES_stEntry[idxLine] & DFES_ST_ENTRY_PDTC) != 0)))
        {
            /* entry is really active due to stEntry (stEntry > DFES_ST_ENTRY_PRIV_HISTORY) or
             * due to permanent DTC
             * MEM flag could not be used since several erased lines of this DFC might exist ...
             *
             * insert active DFC into DFES_numDFCAck[] such that next time the else part == DFC stable
             * adds the fitting DFES_stInh[] state   */
            DFES_numDFCAck[idxLine] = newDFCnum;
        }
        else
        {
            /* in case of complete erasing DSMAUX_xClearTrg_C == 255 the reset of DFES_numDFCAck[idxLine]
             * must be executed here (not included in condition above!).
             * Note that (DFES_stInh[idxLine] == 0u) is assured some lines above */
            DFES_numDFCAck[idxLine] = 0u;
        }
    }
    else
    {
        /* DFES state change handled only in case of stable DFCs!
         * Since MIL debouncing delays MIL-On the additional delay of 200ms is not regarded as problem. */
        if ((newDFCnum > 0u) && (newDFCnum < DSM_ctCfgDFCMax))  /* only feasible DFCs considered */
        {
            /* handle DFES state change for external~ and "self"- erasing
             * (DSMAUX_xClearTrg_C == 255 erasing handled in then part)
             * compute current DFES_stInh[] state and report any change to inhibiter */
            if ((stEntry <= DFES_ST_ENTRY_PRIV_HISTORY)   &&
                      ((DFES_stEntry[idxLine] & DFES_ST_ENTRY_PDTC) == 0))
            {
                /* entry got erased - numDFC and DFES_numDFCAck[] == 0 is no feasible DFC
                 *
                 * ensure that no inhibit influence and set DFES_numDFCAck[] to 0 */
                if (DFES_stInh[idxLine] != 0u)
                {
                    if (DFES_numDFCAck[idxLine] > 0u)
                    {
                        DINH_UdtDFESInh(DFES_numDFCAck[idxLine], (uint32)DFES_stInh[idxLine], (uint32) stInh );
                    }
                    DFES_stInh[idxLine] = 0u;
                }
                DFES_numDFCAck[idxLine] = 0u;
            }
            else
            {
                /* stable DFCnum - update inhibit state if necessary
                 *
                 * first compute current stInh state - on change update */
                if (stEntry == DFES_ST_ENTRY_LEG_CONF)
                {
                    /* entry reached confirmed
                     * due to specification:
                     *  in DFES_ST_ENTRY_LEG_CONF_HEAL MIL on is possible, but LDF is ok
                     *  therefore no inhibit ...*/
                    stInh |= DFES_STINH_ENTRY_DEBOUNCED_MSK;
                }
                if ((DFES_chkSt[idxLine] & DFES_CYC_CURLDF_MSK) > 0u)
                {
                    /* inhibit due to check state in order to get sampled/consistent data. */
                    stInh |= DFES_STINH_CHK_FLT_MSK;
                }
                if (DFES_stInh[idxLine] != stInh)
                {
                    /* inform DINH that state has changed
                     * DINH-update called before update of values just to use old state
                     * (in other reports state change and updated call reversed
                     *  - no behavioral change for inhibit monitoring!) */
                    DINH_UdtDFESInh(newDFCnum, (uint32)DFES_stInh[idxLine], (uint32) stInh );
                    DFES_stInh[idxLine] = stInh;
                }
            }
        } /* no feasible numDFC - probably numDFC[] and DFCAck[] are 0;  */
    }
}
