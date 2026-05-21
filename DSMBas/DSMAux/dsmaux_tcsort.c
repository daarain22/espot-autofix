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
 *              DSM - Auxiliary
 *              extended filtering for fault entries (TCSORT)
 *
 * \scope       CONF
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"             /* Project definitions                                          */
#include "dsmaux_inf.h"




#if (DSMAUX_TCSORT_SY > 0)


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* decode set of misfire DFCs depending of system constants to local #define TCSORT_DFCSET */
#ifdef DMDMIL_DFCINF_SY
   #ifdef DMDMIL_DFCINF_PLV_SY
      #error PLV and PLS DMDMIL DFCs specified - misfire DFCs not selectable
      #define TCSORT_DFCSET   100u
   #else
      #if (DMDMIL_DFCINF_SY < 4)
         #define TCSORT_DFCSET (DMDMIL_DFCINF_SY)
      #else
         #error "unknown value of DMDMIL DFC identification DMDMIL_DFCINF_SY (needs new TCSORT)"
         #define TCSORT_DFCSET   100u
      #endif
   #endif
#else
   #ifdef DMDMIL_DFCINF_PLV_SY
      #define TCSORT_DFCSET   4u
   #else
      #ifdef SY_MDMXEXC
         #if SY_MDMXEXC != 0
            #define TCSORT_DFCSET   1u
         #else
            #define TCSORT_DFCSET   0u
         #endif
      #else
         #define TCSORT_DFCSET   0u
      #endif
   #endif
#endif

/* define TCSORT data for each known system
   0   old - 3 fault types
   1   old - 1 fault type
   2   CNG
   3   restructured DFCs (arrays)
   4   PLV version (encoding 4 must change if additional PLS versions are created)
   100 fault condition (supported to minimize secondary fault messages */


#if TCSORT_DFCSET == 0
/* old - 3 fault types */
/* number of fault types */
#define TCSORT_REF_TYPS   3u
/* stepsize between DFCs of same type */
#define TCSORT_NUM_MISF_TYPS   3u
/* data structure to access general faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfDFCs[] =
{
    (&DFC_MDmax),
    (&DFC_MDmin),
    (&DFC_MDnpl)
};
/* data structure to access cylinder specific faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfBaseDFCs[] =
{
    (&DFC_MD00max),
    (&DFC_MD00min),
    (&DFC_MD00npl)
};
#endif

#if TCSORT_DFCSET == 1
/* old - 1 fault type */
/* number of fault types */
#define TCSORT_REF_TYPS   1u
/* stepsize between DFCs of same type */
#define TCSORT_NUM_MISF_TYPS   1u
/* data structure to access general faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfDFCs[] =
{
    (&DFC_MDmax)
};
/* data structure to access cylinder specific faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfBaseDFCs[] =
{
    (&DFC_MD00max)
};
#endif

#if TCSORT_DFCSET == 2
/* CNG version */
/* number of fault types */
#define TCSORT_REF_TYPS   2u
/* stepsize between DFCs of same type */
#define TCSORT_NUM_MISF_TYPS   1u
/* data structure to access general faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfDFCs[] =
{
    (&DFC_MDBZ),
    (&DFC_MDG)
};
/* data structure to access cylinder specific faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfBaseDFCs[] =
{
    (&DFC_MDBZCyl),
    (&DFC_MDGCyl)
};
#endif

#if TCSORT_DFCSET == 3
/* restructured version using DFC arrays */
/* number of fault types */
#define TCSORT_REF_TYPS   1u
/* stepsize between DFCs of same type */
#define TCSORT_NUM_MISF_TYPS   1u
/* data structure to access general faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfDFCs[] =
{
    (&DFC_MD)
};
/* data structure to access cylinder specific faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfBaseDFCs[] =
{
    (&DFC_MDCyl)
};
#endif

/*  -- insert new PLS versions here; change internal encoding of PLV versions -- */

#if TCSORT_DFCSET == 4
/* PLV version */
/* number of fault types */
#define TCSORT_REF_TYPS   1u
/* stepsize between DFCs of same type */
#define TCSORT_NUM_MISF_TYPS   1u
/* data structure to access general faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfDFCs[] =
{
    (&DFC_MD)
};
/* data structure to access cylinder specific faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfBaseDFCs[] =
{
    (&DFC_MD00)
};
#endif

#if TCSORT_DFCSET == 100
/* fault condition - suppress additional error messages */
/* number of fault types */
#define TCSORT_REF_TYPS   1u
/* stepsize between DFCs of same type */
#define TCSORT_NUM_MISF_TYPS   1u
/* data structure to access general faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfDFCs[] = {};
/* data structure to access cylinder specific faults */
/* MISRA RULE 8.4 VIOLATION: for update and overview this data should stay directly in the tcsort code */
const DSM_DFCType * DSMAUX_msfBaseDFCs[] = {};
#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* general extended filtering mechanism, DFES_stFltr is allocated in dfes_conf.c */

/**
 ***************************************************************************************************
 * This function implements the TCSORT functionality (suppress multiple cylinder misfire entry
 * if only one cylinder with misfire was detected).
 *
 * Scan all entries
 * for each misfire fault type
 *     check all cylinder specific misfire faults
 *          if there is exactly one specific fault matching the tester visibility of the generic misfire entry
 *              --> hide (filter) the generic entry
 *
 * Each DSMAUX_TCSort call evaluates one fault type.
 * At init we compute all entries once (--> DFES_IniOutState()).
 * We set "done" information after all fault types are scanned.
 * Scheduling in a slower task is suggested.
 *
 * DSMAUX_TCSort() write to DFES variables of extended filtering, so you must schedule it inside
 * the cooperative central actor!
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_TCSort(void)
{
    uint    DSMAUX_mltLine;     /* entry index of multiple cylinder fault  */
    uint    found_cyli;         /* number of cylinder individual entries of same relevance */
    uint    idxEntry;           /* current DFES line index */
    uint    upLimMD;            /* upper limit of DFC-ID/number in for loop over cyl. spec. DFCs */
    uint    lineSingle = 0;     /* line in DFES used by (one) single cylinder fault; initialized to prevent warning */
    uint    dfcSingle = 0;      /* DFC-Id of (one) single cylinder fault; initialized to prevent warning */
    uint    dfcMultip;          /* DFC-Id of general misfire type */
    uint    i;                  /* variable in for loop */
    uint    frzSourcePtr;       /* index in freezeframe array - source (multiple misfire) */
    uint    frzTargetPtr;       /* index in freezeframe array - target (multiple misfire) */
    uint    need_cp;            /* copy necessary? */
    uint16  cur_dfc;            /* current dfc number  - loop variable*/
    uint8   stEntryM;           /* line state of general (multiple) fault entry */
    uint8   stEntry = 0;        /* line state of single cylinder fault entry */

    /* fault type index (currently max, min, npl fault types considered - as 0, 1, 2 encoded)     */
    static uint8 DSMAUX_FltTyp;
    /* scans all entries to erase TCSORT marking of any entry except listed in DSMAUX_msfDFCs     */
    static uint8 idxEntryErase;


    /* iterate over all misfire fault types (max [CAT], min[Exhaust], npl[Start]) */
    if (DSMAUX_FltTyp >= TCSORT_REF_TYPS)
    {
        DSMAUX_FltTyp = 0u;  /* make sure to start with 0 - increment at the end  */
    }

    /* does a generic misfire entry (multiple cylinder) of the selected type exist? */
    dfcMultip = (*DSMAUX_msfDFCs[DSMAUX_FltTyp]).id;
    if (DFC_GetStMem(dfcMultip) > 0u)
    {
        DSMAUX_mltLine = DFES_ConvChkNum2Idx(dfcMultip);
        if (DSMAUX_mltLine != IDX_NOT_VALID)
        {
            /* an active multiple cylinder misfire entry exists */
            stEntryM = (uint8)SrvB_GetBitFieldU8(DFES_stEntry[DSMAUX_mltLine]
                                      ,DFES_ST_ENTRY_POS
                                      ,DFES_ST_ENTRY_LEN);

            if (stEntryM >= DFES_ST_ENTRY_LEG_PEN)
            {
/* multiple entry is pending or confirmed (mode$07/03 visible)
 * if just one corresponding cylinder individual entry is tester visible (mode$07/03)
 * --> hide the multiple cylinder entry */
                found_cyli = 0u;
                upLimMD = ((uint)(*DSMAUX_msfBaseDFCs[DSMAUX_FltTyp]).id +
                                    (uint)(SY_ZYLZG * TCSORT_NUM_MISF_TYPS));
                for(cur_dfc = (*DSMAUX_msfBaseDFCs[DSMAUX_FltTyp]).id;
                        cur_dfc < upLimMD;
                        cur_dfc += TCSORT_NUM_MISF_TYPS)
                {
                    if (DFC_GetStMem(cur_dfc) > 0u)
                    {
                        idxEntry = DFES_ConvChkNum2Idx(cur_dfc);
                        if (idxEntry != IDX_NOT_VALID)
                        {
                            /* single cylinder misfire entry of same type exists */
                            stEntry = (uint8)SrvB_GetBitFieldU8(DFES_stEntry[idxEntry]
                                                      ,DFES_ST_ENTRY_POS
                                                      ,DFES_ST_ENTRY_LEN);
                            if (stEntry >= DFES_ST_ENTRY_LEG_PEN)
                            {
                                /* entry is tester visible (mode$03/7 visible) */
                                found_cyli++;
                                lineSingle = idxEntry;
                                dfcSingle = cur_dfc;
                            }
                        }
                    }
                }
/* stEntry initialized and unique if found_cyli == 1 (one cylinder entry found)!    */
/* to avoid compiler warning initialization added                                   */
/* hide if only one cylinder specific fault with same (or better) visibility        */
                if ((found_cyli == 1u) &&
                     (! ((stEntry == DFES_ST_ENTRY_LEG_PEN) && (stEntryM > DFES_ST_ENTRY_LEG_PEN)))
                   )
                {
                    /* hide multiple misfire fault for scann tool */
                    DFES_stFltr[DSMAUX_mltLine] |= (uint8) DFES_TCSORT_MSK;
/* prepare copy request of multiple misfire entry's freeze frame data to single cylinder entry
 * copy is only necessary if environment data differ (means not yet copied)
 * the freeze frame data could change due to parallel acting DFES_Proc_Data() but this is ok
 *   if freeze frame data get equal in parallel the copy job will not harm
 *   if freeze frame data get unequal in parallel we will find the difference next time
 *    */
                    frzSourcePtr = DSMAUX_mltLine * (DFES_CNF_NUM_FRZFR_BYTES + DFES_CNF_NUM_EFFR_BYTES);
                    frzTargetPtr = lineSingle * (DFES_CNF_NUM_FRZFR_BYTES + DFES_CNF_NUM_EFFR_BYTES);
                    need_cp = 0; /* copy only needed if values are not identical */
                    for (i = 0;
                        i < DFES_CNF_NUM_FRZFR_BYTES;
                        i++)
                    {
                        if (DFES_FrzFrVal[frzTargetPtr + i] != DFES_FrzFrVal[frzSourcePtr + i])
                        {
                            need_cp = 1;
                            break;
                        }
                    }
                    if (need_cp > 0u)
                    {
/* copy handler at DFES_Proc_Data() will check whether DFES entries have been reassigned to other DFCs */
                        DFES_SetCopyFrzDataReq((uint8)DSMAUX_mltLine, (uint16)dfcMultip, (uint8)lineSingle, (uint16)dfcSingle);
                    }
                }
                else
                {
                    /* don't hide multiple misfire fault for scann tool */
                    DFES_stFltr[DSMAUX_mltLine] &= (uint8) ~DFES_TCSORT_MSK;
                }
            }
        }
    }
    /* increment fault type (next call - next fault type considered) */
    DSMAUX_FltTyp++;
    if (DSMAUX_FltTyp >= TCSORT_REF_TYPS)
    {
        /* publish the TCSORT-"done" information as soon as possible */
        DFES_stExtdFltr = (uint8) (DFES_stExtdFltr | (uint8)DFES_TCSORT_MSK);
        DSMAUX_FltTyp = 0u;
    }

    /* remove TCSORT filter marker of all entries assigned to other DFCs */
    /* backup system - init action for new entries clears this, too  */
    if (idxEntryErase >= DFES_numEntries)
    {
        idxEntryErase = 0;
    }

    if ( (DFES_numDFC[idxEntryErase] != (*DSMAUX_msfDFCs[0]).id )
#if (TCSORT_REF_TYPS > 1)
         && (DFES_numDFC[idxEntryErase] != (*DSMAUX_msfDFCs[1]).id )
#endif
#if (TCSORT_REF_TYPS > 2)
         && (DFES_numDFC[idxEntryErase] != (*DSMAUX_msfDFCs[2]).id )
#endif
        )
    {
        /* entry contains no multiple misfire DFC -> TCSORT extended filtering must not be set */
        DFES_stFltr[idxEntryErase] &= (uint8) ~DFES_TCSORT_MSK;
    }
    idxEntryErase++;    /* check next line at next call */

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_TCSortInit(void)
{
    uint i;
    for (i = 0;i < TCSORT_REF_TYPS; i++)
    {
        DSMAUX_TCSort();
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/* end of then-part #if (DSMAUX_TCSORT_SY > 0): */
#else
#if ((DFES_EXTDFLT_SY > 0) && (((DFES_EXTD_FLTR_MSK) & (DFES_TCSORT_MSK)) != 0))
  #error >>>> 'DFES_EXTDFLT_SY' > 0 but not filter criteria (TCSORT) is set - set 'DFES_EXTDFLT_SY' to 0
  /* Each filter criteria (like TCSORT) reports the first completed filter scan
     unless all filter criteria are fulfilled the tester visibility can not be executed
     therefore
       - extended filtering must be skipped (most efficient) or
       - only active filters must be represented in mask DFES_EXTD_FLTR_MSK */
#endif
#endif
