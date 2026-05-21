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
 *              DSM - fault code memory (fcm) - creation of a new fcm entry
 *                                              and delete to shadow
 *
 * \scope       INT
 ***************************************************************************************************
 */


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


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Interface functions to DFES sequence handling
 * The relative sequence of the entries is tracked (at reaching certain states)
 * permanently stored variables
 *  DFES_idxSequence[]      tracks entering/reaching tester visibility sequence
 *  DFES_faultSeq[]         (DSM_FAULTSEQ_SY > 0) tracks LDF 0->1 transition sequence
 *
 * The time resolution is limited by the scanning of orders -> entries created in the
 * same interval get a unique but random sequence (based on the scanning sequence).
 * This approach avoids CPU-locks at the cost of this coarse timing resolution.
 * If the upper limit (DFES_IDXSEQ_LATEST = 254) is reached no further resolution is possible.
 * Sorting of entries which have the same sequence number is not possible -> treated as "same time".
 *
 * To reuse the functionality for both type of information the array is passed by reference.
 * The following functions support this feature
 *      DFES_SeqResetAll(&SeqArray)                    clear all entries, reset global counter
 *
 *      DFES_SeqInsertNew(&SeqArray, entryIdx)         add a new entry to sequence management
 *
 *     [DFES_SeqInsertPos(&SeqArray, entryIdx, Pos)    enforce entry at a specific sequence position
 *                                                     never used - not implemented]
 *
 *      DFES_SeqTryCompress(&SeqArray, entryIdx)       monitoring and removing unused sequence numbers
 *
 *      DFES_SeqInvalidate(&SeqArray, entryIdx)        removes entry from sequence handling
 *
 *      DFES_SeqMonMax(&SeqArray)                      enforces the topArray index to the max sequence number
 *
 * Only cooperative (serialized central DSM actor) calls are allowed.
 * No checking is done, such that feasible parameter must be passed! (locally used only)
 * passed entryIdx must be within range 0 .. (DFES_CNF_NUM_ENTRIES - 1)
 * index position [DFES_CNF_NUM_ENTRIES] is reserved for topCounter, i.e. the next free sequence number
 *
 * DFES_IDX_SEQ_EMPTY (255) encodes an invalid entry
 * DFES_IDXSEQ_LATEST (254) encodes the latest possible occurrence code
 *                          (this code might be used for several entries - due to byte range limitation
 *                           but only if event occur much more frequently than scan frees numbers...)
 *
 * The sequence array must have DFES_CNF_NUM_ENTRIES elements;
 * the last [DFES_CNF_NUM_ENTRIES] contains the next sequence number to be used
 * unless the limit DFES_IDXSEQ_LATEST is reached; then no functional sequence resolution is possible
 * unless DFES_SeqTryCompress() will free unused sequence numbers.
 * Since only DFES_CNF_NUM_ENTRIES number can be active, the limit should not be reached if
 * DFES_SeqTryCompress() is called frequently enough...]
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_SeqInsertNew(uint8 *seqArray, uint8 idxEntry)
{
    /* Enter the topSeqNr (latest sequence number from last array element)
     * into seqArray[] of current entry and increase top value if possible
     * */
    uint8 topSeqNr = seqArray[DFES_CNF_NUM_ENTRIES];

    seqArray[idxEntry] = topSeqNr;

    if (topSeqNr < DFES_IDXSEQ_LATEST)
    {
        topSeqNr++;
        seqArray[DFES_CNF_NUM_ENTRIES] = topSeqNr;
    }
    /* no else action - in limit state too many events occurred before compressing;
     * any time resolution between new entries is not possible.
     * (not expected since DFES_CNF_NUM_ENTRIES << DFES_IDXSEQ_LATEST) */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_SeqInvalidate(uint8* seqArray, uint8 idxEntry)
{
    /* Enter invalid number (DFES_IDX_SEQ_EMPTY) into specified entry.
     * if topSeqNr is not DFES_IDXSEQ_LATEST:
     *   if topSeqNr [last array entry] is direct successor decrement top value.
     *
     * In case of a limit situation (DFES_IDXSEQ_LATEST reached) only the monitoring of the
     * max sequence value DFES_SeqMonMax(&SeqArray) will lead to functional time sequence again.
     *
     */
    uint8 topSeqNr = seqArray[DFES_CNF_NUM_ENTRIES];

    if (  (topSeqNr < DFES_IDXSEQ_LATEST) /* "latest" means unique latest entry, no overflow */
        &&(topSeqNr > 0u)                 /* avoid underflow */
        &&(seqArray[idxEntry] == (topSeqNr -1u)) /* specified entry is latest (=one below topCount) */
       )
    {
        /* update sequence number for new entries, too */
        seqArray[DFES_CNF_NUM_ENTRIES]--;
    }
    seqArray[idxEntry] = DFES_IDX_SEQ_EMPTY;
    /* no else action -
     * if limit was reached other entries might have DFES_IDXSEQ_LATEST as sequence number.
     * Decrementing the topSeqNr would give a new entry
     *  (DFES_IDXSEQ_LATEST - 1) as sequence number - less than the elder existing entry...
     *
     * [limit not expected since DFES_CNF_NUM_ENTRIES << DFES_IDXSEQ_LATEST] */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_SeqTryCompress(uint8* seqArray, uint8 idxEntry)
{
    uint8 mySeqNbr = seqArray[idxEntry];

    /* check if entry is subject to sequence gap handling
     * DFES_IDXSEQ_LATEST entries are handled */
    if(  (mySeqNbr > 0u)
       &&(mySeqNbr < DFES_IDX_SEQ_EMPTY)
      )
    {
        /* check if direct predecessor entry with sequence number of reference entry -1 exists,
         * if no predecessor exists close this gap to defrag */
        uint8 index;
        uint8 preSeq;
        bool preFound = FALSE;

        preSeq = (mySeqNbr - 1u); /* sequence number of direct predecessor */

        for (index = 0; index < DFES_CNF_NUM_ENTRIES; index++ )
        {
            uint8 cmpSeq = seqArray[index];

            if (cmpSeq == preSeq)
            {
                /* no compression for this entry sequence number is possible
                 * the entry specified by idxEntry is compared too, but this does not
                 * invalidates the result.
                 * */
                preFound = TRUE;
                break;
            }
        }

        if (preFound == FALSE)
        {
            /* no direct sequence predecessor entry found -> close the gap.
             * lower sequence number of all besides topSeqNr.
             * This holds even if several entries had been at the limit value DFES_IDXSEQ_LATEST;
             * they are not distinguishable, but they are elder than any following entry.
             * But topSeqNr cannot not be lowered here if it is at DFES_IDXSEQ_LATEST.
             */
            for (index = 0u; index < DFES_CNF_NUM_ENTRIES; index++ )
            {
                /* decrement entry, preSeq can be 0 at this time */
                if(  (seqArray[index] > preSeq)
                   &&(seqArray[index] < DFES_IDX_SEQ_EMPTY)
                  )
                {
                    seqArray[index]--;
                }
            }

            /* try to decrement topSeq here? --> no we need DFES_SeqMonMax() anyway in case of
             * topSeq == DFES_IDXSEQ_LATEST
             */
        }
    }

    /* correct the topSeqNr */
    DFES_SeqMonMax(seqArray);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_SeqMonMax(uint8* seqArray)
{
    /* The internal consistency is checked:
     * seqArray[DFES_CNF_NUM_ENTRIES] / topSeqNr must be the unique maximum value
     * unless DFES_IDXSEQ_LATEST (254) is reached
     * */
    uint8 index;
    uint8 maxFound = 0u; /* last active sequence number found */

    for (index = 0; index < DFES_CNF_NUM_ENTRIES; index++)
    {
        uint8 cmpVal; /* sequence number to be compared */

        cmpVal = seqArray[index];
        if (cmpVal < DFES_IDX_SEQ_EMPTY)
        {
            /* according sequence number active entry are scanned only */
            if (cmpVal > maxFound)
            {
                /* remember highest (latest) active sequence number */
                maxFound = cmpVal;
            }
        }
    }

    /* unconditional "correction"
     * only for monitoring unexpected states a comparison is needed */
    if (maxFound < DFES_IDXSEQ_LATEST)
    {
        /* can reach at most DFES_IDXSEQ_LATEST (which is correct) */
        seqArray[DFES_CNF_NUM_ENTRIES] = maxFound + 1u;
    }
    else
    {
        /* limit is currently reached - no sequence resolution possible */
        seqArray[DFES_CNF_NUM_ENTRIES] = DFES_IDXSEQ_LATEST;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


