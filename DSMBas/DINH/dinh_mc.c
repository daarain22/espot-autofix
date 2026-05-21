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
 *
 * DSM - Inhibit Handler: This file contains the implementation that is necessitated purely because
 * of the multicore hardware and nothing directly related to the actual DINH functionality
 *
 * \scope      INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "dinh_inf.h"


/* The following mechanism counts the currently active inhibit update functions.
 * (After setting the DFC/DSQ state the it might take a while until the "changed" bit in the FId
 *  gets set. For monitoring correction - based on the published DFC/DSQ state -
 *  it must be certain, that no correction is done until all started updates are finished.
 *
 *  All related variables are in [initialized/reset] RAM; since each reset will interrupt all functions
 *  too the counter value 0 as initial value is correct.
 *  No explicit initialization with index 0 as initial counter is necessary!
 */

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* array of "currently running update inhibit function" counters
 * at least 3 counters necessary:
 * (inhibit monitoring, re-init) - 4 counters are currently allocated    */
uint16 DINH_cntrRunngFidUpds[DINH_RUNCNTUPDS];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* index of currently used counter for "number of active inhibit updates" (atomic data!)
   Not static since all inhibit source reporting/changing functions need access. */
uint8  DINH_idxCurrFidUpds;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/**
 ***************************************************************************************************
 * DINH_DecFidUpds() decrements the global "active inhibit updates" counter
 * [which had been incremented by the calling function before -
 *  see inline function DINH_InctFidUpds() in "dinh_inlfct.h"] .
 *
 * \param            index of incremented inhibit counter
 *
 * \return           void
 * \usedresources
 ***************************************************************************************************
 */
/* called DSM internally only, but within an public API.
 * Decrements the index addressed counter
 * (Unless a reset occurs for each increment the matching decrement is executed too;
 *  in case of reset all counters are set to 0, such that no cumulative error can occur.)
 */
void DINH_DecFidUpds(uint8 locCntIdx)
{
    if (DINH_cntrRunngFidUpds[locCntIdx] == 0u)
    {
        /* monitoring - unexpected 0 before decrementing
         * (perhaps in case of forceful counter reset to 0 see DINH_SetFidUpdIntl()?)
         *
         * decrement only if same counter got incremented! */
        DFES_MON(DSM_INHACT_NEG, 0u, (uint16) locCntIdx);
    }
    else
    {
        DSM_MEAS_LCK_START( DINH_MC_1);
        DINH_cntrRunngFidUpds[locCntIdx] = DINH_cntrRunngFidUpds[locCntIdx] - 1u;
        DSM_MEAS_LCK_END( DINH_MC_1);
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/**
 ***************************************************************************************************
 * DINH_SetFidUpdIntl() starts measurement of still active inhibit-updates
 *
 * If a [later] call of DINH_IsFidUpdIntlFinshd() returns TRUE all update-inhibit calls started
 * before calling DINH_SetFidUpdIntl() are finished. This information is needed to cover the
 * inhibit-monitoring re-computation consistency against the only partially locked inhibit update.
 * [For example DFC_st is updated under lock, but each FId inhibit update is executed under a
 *  separate lock; any value change is visible within the FId as "dirty/changed" flag.
 *  This mechanism ensures that inhibit evaluation is either still pending (then the old value
 *  must be visible and "correctable") or the dirty flag is set].
 *
 * \param            void
 *
 * \return           void
 * \usedresources    DINH_idxCurrFidUpds
 *                    (index of current counter in array DINH_cntrRunngFidUpds[])
 ***************************************************************************************************
 */
/* called in DSM context (cooperative) only
 * (serialized with DINH_IsFidUpdIntlFinshd()  )
 * switch to next "active counter" by updating the global visible index */
void DINH_SetFidUpdIntl( void)
{
    uint8  i_nxtCntr;

    i_nxtCntr = DINH_idxCurrFidUpds + 1u;
    if (i_nxtCntr >= DINH_RUNCNTUPDS)
    {
        i_nxtCntr = 0u;
    }

    if (DINH_cntrRunngFidUpds[i_nxtCntr] != 0u)
    {
        /* monitoring if counter not already 0
         * counter change frequency is not expected to be so fast, that this case would occur
         * called by (cooperative!) DSM-Actor such that lock not necessary in single core!
         * (due to Multicore environment lock introduced to ensure reset of counter value)  */
        DFES_MON(DSM_INHACT_OVR, DINH_cntrRunngFidUpds[i_nxtCntr], (uint16)(DINH_idxCurrFidUpds));

        /* in this [very improbable] case
           ensure that the counter is set to 0 even if other function accesses it
           therefore the questionable lock  (now serialized to any update)                  */
        DSM_MEAS_LCK_START( DINH_MC_2);
        DINH_cntrRunngFidUpds[i_nxtCntr] = 0u;
        DSM_MEAS_LCK_END( DINH_MC_2);
    }
    /* update/publish the new "active counter index"                                        */
    DINH_idxCurrFidUpds = i_nxtCntr;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
/**
 ***************************************************************************************************
 * DINH_IsFidUpdIntlFinshd returns true if all previously* started updates are finished
 * [*previously: started before latest DINH_SetFidUpdIntl() got called]
 *
 * returns TRUE if sum of all "old" active-inhibit counters equals 0
 * must not be interrupted by a counter switch request
 * called in DSM context (cooperative) only (serialized with DINH_SetFidUpdIntl()  ).
 *
 * \param            void
 *
 * \return           bool
 * \usedresources
 ***************************************************************************************************
 */
bool DINH_IsFidUpdIntlFinshd( void)
{
    uint16  sumCnt;     /* number of still running inhibit updates after last counter change */
    uint8   curCnt;     /* iterator in for loop                                              */
    uint8   curIdx;     /* index of current active inhibit update counter                    */

    sumCnt = 0u;
    curIdx = DINH_idxCurrFidUpds; /* stable since call serialized with DINH_SetFidUpdIntl()  */

    /* active counting does not change validity of the functions result!
     * new increments only into ignored (current) counter
     * decrementing might be late such that the 0 detection gets delayed (racing)
     * A faulty sum of 0 [while active updates still running] can not occur! */

    for (curCnt=0;curCnt < DINH_RUNCNTUPDS; curCnt++)
    {
        if (curCnt != curIdx)
        {
            /* exclude updated started after counter switching -
             * sum up all counters except the current one  */
            sumCnt += DINH_cntrRunngFidUpds[curCnt];
        }
    }
    return (bool)(sumCnt == 0u);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


