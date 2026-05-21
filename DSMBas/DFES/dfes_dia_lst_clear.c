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
 * Variables
 ***************************************************************************************************
 */

/* clear request is in protected ram to make it reset safe, together with the transition request */
MEMLAY_USE_PROTRAM(uint8, DFES_stClearDTCGroupMskOrder);
MEMLAY_USE_PROTRAM(uint8, DFES_stClearDTCOriginMskOrder);



/**
 ***************************************************************************************************
 * Adds the passed DFC to the clear list (to be cleared).
 *
 * The clear mode is set to list (DFES_CLEAR_LIST) and a sorted list of all DFCs to be cleared
 * DFES_ClrDFCList[0..DFES_ClrListCnt] is maintained, including the new one.
 *
 * NOTE: function is NOT REENTRANT!
 *      multiple parallel users will create a single inconsistent list!
 *      central list with multiple adding and no synchronization
 *      [DFES_ClrListCnt, multiple activation via DFES_ClearListedEntry ...]
 *
 * \param       idxDFC number of DFC to reset (to be cleared)
 * \return      0 if DFC could not be accepted (list overflow, already existing), else 1
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DFES_AddClrEntry(uint      idxDFC)
{
    uint stReturn;      /* return value                                                           */
    uint i;             /* running index                                                          */
    uint posNew;        /* insert index of new DFC in sorted list                                 */

    stReturn = 0;

    /* only for valid fault check numbers */
    if((idxDFC < (uint)DSM_ctCfgDFCMax) && (idxDFC > 0u))
    {
        /* only if clear task is idle or list*/
        DSM_LCK_START();
        if ((uint)DFES_stClearOrder == DFES_CLEAR_IDLE)
        {
            DFES_stClearOrder = DFES_CLEAR_LIST;
            DFES_ClrListCnt = 0;                /* late initialization (also reset at clear)      */
        }
        DSM_LCK_END();

        if((uint)DFES_stClearOrder == DFES_CLEAR_LIST)
        {
            /* simple list walk through perhaps easiest (and for small numbers faster)            */
            if ((DFES_ClrListCnt) < DFES_numEntries)
            {
                /* space for additional entry available  - now  default okay                      */
                stReturn = 1;
                posNew = DFES_ClrListCnt;   /* init: new position after all existing elements     */
                /* find entry position                                                            */
                for (i=0; i < (uint)DFES_ClrListCnt; i++) /* uint:  (0u < 0u) = ?? */
                {
                    if ((uint)DFES_ClrDFCList[i] == idxDFC)
                    {
                        /* DFC already in list - exit asap                                        */
                        stReturn = 0;
                        break;
                    }
                    if ((uint)DFES_ClrDFCList[i] > idxDFC)
                    {
                        /* insert position found (init value end of array)                        */
                        posNew = i;
                        /* MISRA RULE 14.6 VIOLATION: 2nd break optimizes runtime */
                        break;
                    }
                }
                if (stReturn > 0u)
                {
                    /* insert element and move all existing entries 1 up                          */
                    for (i=DFES_ClrListCnt; i>posNew; i--)
                    {
                        DFES_ClrDFCList[i] = DFES_ClrDFCList[i - 1u];   /* move upwards           */
                    }
                    DFES_ClrDFCList[posNew] = (uint16)idxDFC;           /* insert new element     */
                    DFES_ClrListCnt++;
                }
            }
        }
    }
    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * Clear all listed DFCs
 *
 * All <DFES_ClrListCnt> listed DFCs in DFES_ClrDFCList are cleared, the clear task is started.
 * Usage of this function set (in this file) must follow a protocol - single user assumed!
 *
 *
 * \param
 * \return      0 clear mode DFES_stClearOrder unexpected, else 1
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DFES_ClearListedEntry(void)
{
    uint stReturn;

    stReturn = 0;

    /* DFES_AddClrEntry() has set DFES_CLEAR_LIST before */
    if((uint)DFES_stClearOrder == DFES_CLEAR_LIST)
    {
        /* 2nd) add transition request */
        DSMAUX_AddTranReq(DSM_TRAN_CLEAR);

        stReturn = 1;
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * Clear all listed DFCs and all DFCs matching to DTCGroup
 *
 * All <DFES_ClrListCnt> listed DFCs in DFES_ClrDFCList are cleared, the clear task is started.
 * Usage of this function set (in this file) must follow a protocol - single user assumed!
 *
 *
 * \param
 * \return      0 clear mode DFES_stClearOrder unexpected, else 1
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DFES_ClearListedDTCGroup(uint8 DTCGroupMsk)
{
    uint stReturn;

    stReturn = 0;

    DSM_LCK_START();
    /* process DFES_CLEAR_LIST_DTCGROUP even with no DFES entry in list */
    /* 1st) reserve DFES_stClearOrder */
    if((uint)DFES_stClearOrder == DFES_CLEAR_IDLE)

    {
        DFES_stClearOrder = DFES_CLEAR_LIST;
    }

    if( (uint)DFES_stClearOrder == DFES_CLEAR_LIST)
    {
        DFES_stClearOrder = DFES_CLEAR_LIST_DTCGROUP;
        DFES_stClearDTCGroupMskOrder = DTCGroupMsk;
    }
    DSM_LCK_END();

    if( (uint)DFES_stClearOrder == DFES_CLEAR_LIST_DTCGROUP)
    {
        /* 2nd) add transition request */
        DSMAUX_AddTranReq(DSM_TRAN_CLEAR);

        stReturn = 1;
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * Clear all listed DFCs and all DFCs matching to DTCOrigin
 * - currently only used for secondary memory
 *
 * All <DFES_ClrListCnt> listed DFCs in DFES_ClrDFCList are cleared, the clear task is started.
 * Usage of this function set (in this file) must follow a protocol - single user assumed!
 *
 *
 * \param
 * \return      0 clear mode DFES_stClearOrder unexpected, else 1
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DFES_ClearListedDTCOrigin(uint8 DTCOriginMsk)
{
    uint stReturn;

    stReturn = 0;

    DSM_LCK_START();
    /* 1st) reserve DFES_stClearOrder */

    if(  ((uint)DFES_stClearOrder == DFES_CLEAR_LIST)
       ||((uint)DFES_stClearOrder == DFES_CLEAR_IDLE) )
    {
        DFES_stClearOrder = DFES_CLEAR_LIST_DTCORIGIN;

        DFES_stClearDTCOriginMskOrder = DTCOriginMsk;
    }
    DSM_LCK_END();

    if( (uint)DFES_stClearOrder == DFES_CLEAR_LIST_DTCORIGIN)
    {
        /* 2nd) add transition request */
        DSMAUX_AddTranReq(DSM_TRAN_CLEAR);

        stReturn = 1;
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * exists a clear request for a specific DFC?
 *
 * Is there clear request for a specific DFC ?
 * Depending of the clear mode DFES_stClearOrder
 *      all DFC            (DFES_stClearOrder == DFES_CLEAR_ALL)
 *      all listed DFC in  DFES_ClrDFCList[0 .. DFES_ClrListCnt]
 *      a single DFC       DFES_stClearOrder
 *  are requested to be cleared (request to reset state variables in diagnostic functions).
 *
 *
 * \param       DFC-Id (as uint)
 * \return      TRUE if clear requested, else FALSE
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START
bool DFES_DFCClrRequest(DSM_DFCType idDFC)
{
    return (DFES_DFCClrListEntry(idDFC.id));
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/*
 ***************************************************************************************************
 *
 * internal implementation of DFES_DFCClrRequest() with numeric input
 * (used internally too)
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START
bool DFES_DFCClrListEntry(uint numDFC)
{
    bool stReturn;      /* return value                                                           */
    uint stOrder;       /* copy of DFES_stClearOrder                                              */

    stReturn = FALSE;
    stOrder = DFES_stClearOrder;

    if(  (stOrder == DFES_CLEAR_LIST) /* slow search tested first                                 */
       ||(stOrder == DFES_CLEAR_LIST_DTCGROUP)
       ||(stOrder == DFES_CLEAR_LIST_DTCORIGIN))
    {
        /* binary search for numDFC within list DFES_ClrDFCList                                   */
        if (DFES_ClrListCnt > 0)
        {
            uint cur_entry;     /* current entry */
            uint cur_low;       /* current lower index of search intervall */
            uint cur_high;      /* current higher index of search intervall */

            cur_low = 0;        /* set minimum search interval boundary  */
            /* set maximal search interval boundary */
            cur_high = (uint)(DFES_ClrListCnt - 1);
            /* first guess - minimize next search interval */
            cur_entry = (cur_low + cur_high) / 2u;
            /* iterate to minimize search interval
               abort if (found   or   (interval_size == 0)) */
            while (((uint)DFES_ClrDFCList[cur_entry] != numDFC) && (cur_low < cur_high))
            {
                if ((uint)DFES_ClrDFCList[cur_entry] > numDFC)
                {
                    cur_high = cur_entry; /* signed! no (-1); since x/2 integer rounded down ok   */
                }
                else
                {
                    cur_low = cur_entry + 1u;       /* lower limit above tested index             */
                }
                cur_entry = (cur_low + cur_high)/2u;/* compute next index to test for key         */
            }
            stReturn = (bool)((uint)DFES_ClrDFCList[cur_entry] == numDFC);
        }

        if (  (stOrder == DFES_CLEAR_LIST_DTCGROUP)
            &&((DFES_stClearDTCGroupMskOrder & getDTCGroupMskOfEvent(numDFC)) > 0u ))
        {
            /* DFC belongs to cleared DTCGroup */
            stReturn = TRUE;
        }
        /* no else branch - stReturn = FALSE  */
    }
    else if ((stOrder == DFES_CLEAR_ALL) || (stOrder == DFES_CLEAR_ALL_INIT) )
    {
        stReturn = TRUE;
    }
    else if (stOrder < (uint)DSM_ctCfgDFCMax)
    {
        stReturn = (bool)(numDFC == stOrder);
    }
    else
    {
        ;
    }
    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
