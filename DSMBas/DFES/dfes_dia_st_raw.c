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
#include "dfes_inf.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Fetch the basic state variables and counters of an entry.
 *
 * A set of values is copied from the DFES entry to a structure
 *
 * \param       ptVis        = pointer to the decentral visibility buffer
 * \param       idxVisible = number of the entry within the visibility list
 * \return      0 if not available, 1 if successfully copied
 * \retval      *stEntry pointer to structure which contains all the results
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_VisGetAddEntryStatus(const DFES_VisType* ptVis
                           , uint      idxVisible
                           , DFES_stEntryType2 * stEntry)
{
    uint idx;      /* buffer for real entry index */
    uint stReturn; /* buffer for return value */

    stReturn = 0;
    if(idxVisible < DFES_VisGetCnt(ptVis))               /* valid index                                   */
    {
        /* convert index into the internal index */
        idx = DFES_VisGetEntry(ptVis,idxVisible);
        DFES_CopyIntEntryToStEntryType2(idx, stEntry);
        stReturn = 1;
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/**
 ***************************************************************************************************
 * Fetch the basic state variables and counters of an internal entry of the fault memory.
 *
 * A set of values is copied from the DFES entry to a structure
 *
 * \param       idxDFES = number of the entry within the internal DFES buffer
 * \return      void
 * \retval      *stEntry pointer to structure which contains all the results
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_CopyIntEntryToStEntryType2( uint      idxDFES
                                     , DFES_stEntryType2 * stEntry)
{
    /* No sanity checks for valid index and for pointer, since
     * this is a protected function and we (DSM-team) know what we do ;-)
     *
     * time consistency of all data is not guaranteed
     * (update of "legacy" DFES_stChk[] and DFES_stEntry[] is delayed)
     * DFES_OutLamps[] computed in separate polling process
     */
    stEntry->stCheck  = DFES_stChk[idxDFES] ;
    stEntry->stEntry  = DFES_stEntry[idxDFES]  ;
    stEntry->stVis    = DFES_StateVisibility[idxDFES]  ;
    stEntry->stLamp   = DFES_OutLamps[idxDFES]  ;
    stEntry->stCnt    = DFES_stCounters[idxDFES]  ;
    stEntry->ctFreq   = DFES_ctFrq[idxDFES]  ;
    stEntry->ctDel    = DFES_ctDel[idxDFES]  ;
    stEntry->ctFLC    = DFES_ctDef[idxDFES]  ;
    stEntry->ctHLC    = DFES_ctOk[idxDFES]  ;
    stEntry->ctFLCSvc = DFES_ctManuDef[idxDFES]  ;
    stEntry->ctHLCSvc = DFES_ctManuOk[idxDFES]  ;
    stEntry->ctAging  = DFES_GetAgingCtr(idxDFES) ;
    stEntry->stOBDCV  = 0u ;

    #if (DSM_FAILCNT_SY > 0)
    stEntry->ctFail   = DFES_ctFail[idxDFES];
    stEntry->ctPass   = DFES_ctPass[idxDFES];
    stEntry->ctNoTst  = DFES_ctNoTst[idxDFES];
    #else
    /* if failure record counters are not supported, return zero */
    stEntry->ctFail   = 0;
    stEntry->ctPass   = 0;
    stEntry->ctNoTst  = 0;
    #endif  /* DSM_FAILCNT_SY */

    #if (DSM_FAULTSEQ_SY > 0)
    /* If fault sequence counter feature is enabled then give the sequence number else
       give the invalid sequence number */
    stEntry->faultSeq  = DFES_faultSeq[idxDFES] ;
    #else
    stEntry->faultSeq  = DFES_IDX_SEQ_EMPTY ;
    #endif

    return;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
