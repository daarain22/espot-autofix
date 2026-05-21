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


#ifndef _DINH_INLFCT_H
#define _DINH_INLFCT_H


/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

/*
 * increment of the central "active inhibit update" counter are handled (called!) under lock.
 * Macro implementation is runtime efficient and more reliable than inline keyword, but has functional limitations.
 * LOCAL_INLINE will always inline according coding guideline, so we start with LOCAL_INLINE
 */

/**
 ***************************************************************************************************
 * DINH_InctFidUpds increments the current "active inhibit update" counter and
 * returns an index to this counter (to be stored for later decrement).
 * This inline function must be called under lock to ensure consistency!
 *
 * \param      void
 * \return     uint8 index  (of counter which got incremented)
 * \seealso
 * \usedresources DINH_cntrRunngFidUpds[] - array of incremented counters
 ***************************************************************************************************
 */

 /* Increments the current counter (of active inhibit updates) and returns the index of this counter */
LOCAL_INLINE uint8 DINH_InctFidUpds( void);
LOCAL_INLINE uint8 DINH_InctFidUpds( void)
{
    uint8 locIdx;

    /* the whole sequence must be executed under lock since the update counters
     * are increment/decrement from different tasks                              */
    locIdx = DINH_idxCurrFidUpds;
    DINH_cntrRunngFidUpds[locIdx] = DINH_cntrRunngFidUpds[locIdx] + 1u;
    return (locIdx);
}

#endif