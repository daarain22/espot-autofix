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
 *             DSM - Inhibit Handler: function which handles the event that state of a
 *                                     quality changes
 *
 * \scope      INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h" /* Project definitions                                                      */
#include "dinh_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Check whether inhibit condition has changed and update the inhibit status and counter array.
 *
 *  This function is called by the signal quality report function if the signal quality has changed
 *  Each FId assigned the the handled signal quality must be checked separate because
 *  they may have different limit levels.
 *
 *
 * \param            SQName = Name of fault check = reference constant of DSM_DFCType
 * \param            stQualityNew Statusword with new Result.
 * \param            stQualityOld Statusword with old Result.
 * \param            ScannedByMon = TRUE if the DSQ is already scanned by the DINH monitoring in the
 *                                  current run/cycle of the monitoring
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources   fid status and counter array, conflicts are locked by interrupt disable
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_UdtDSQInh
    (
        uint16   idxDSQ         /* Reference for Check or signal quality                           */
      , uint8    stQualityNew   /* new signal quality                                              */
      , uint8    stQualityOld   /* old signal quality                                              */
      , bool     ScndByMon      /* Is this DSQ already been scanned by DINH Monitoring in this run */
    )
{
    uint16  idx;            /* loop index                                                          */
    uint16  numFId;         /* buffer for assigned Fid number                                      */
    uint16  stFId;          /* Temporary variable to hold FID status                               */
    uint16  mask;           /* Mask to be used for updating the FID state with minimal lock time   */
    uint8   stLimit;        /* buffer for limit value                                              */
    uint8   stInhNew;       /* bool new enable status                                              */
    uint8   stInhOld;       /* bool old enable status                                              */


    /* Get from the inhibit pointer array the start and end value of the loop based on the
      check name (signal quality). The check/qual. number can be used direct for addressing
      because the inhibit pointers contain a fill element at the begin  */
    for
    (
        idx = DINH_numOffset[idxDSQ]         /* from start of actual check/qual */
      ; idx < DINH_numOffset[idxDSQ + 1u]    /* to start of next check/qual.    */
      ; idx++
    )
    {
        /* get the number of the assigned FId */
        numFId = DINH_adFId[idx];

        /* if a Fid is assigned (!= unassigned) */
        if(numFId > 0u)
        {
            /* get calibrated limit for this link */
            stLimit = DINH_GetInhLimits(idx);

            /* evaluate old and new status */
            stInhOld = ((stLimit <= stQualityOld) ? 1u : 0u);
            stInhNew = ((stLimit <= stQualityNew) ? 1u : 0u);

            /* check whether status has changed, only then an action is necessary */
            if(stInhOld != stInhNew)
            {
                mask = 0xFFFF;   /* Init with 0xFFFF to avoid any undesired side effects */

                /* Set the dirty flag only if the DSQ was already scanned by the monitoring
                   so that the "old" state is not used by monitoring for correcting the
                   FID status */
                if(ScndByMon != FALSE)
                {
                    /* indicate the change for the background monitoring by marking as dirty */
                    mask &= (uint16)(~DINH_MON_UNCHG_MSK);
                }

                if(stInhOld > 0u)   /* remove inhibit */
                {
                    /* begin atomic!!!! make access to fid status array and counter array atomic */
                    DSM_LCK_START();

                    stFId = DINH_stFId[numFId];     /* Take a copy of the FId status */

                    /* decrement number of checks/qual. inhibiting this FId if not saturated */
                    if(     ((stFId & DINH_CTINHSRC_MSK) != DINH_MIN_INHSRC) /* No Min saturation */
                         && ((stFId & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC) /* No Max saturation */
                      )
                    {
                        DINH_DecInhCt(stFId);
                    }

                    /*
                    if((stFId & DINH_CTINHSRC_MSK) > DINH_CTINHSRC_OFFSET)
                    {
                        Negative inhibit count, possibly violation of transition concept
                        which resulted in over taking of a faulty report by an Ok report
                        --> Trigger a monitoring event??
                    }
                    */

                    /* Update the dirty flag based on precomputed mask value */
                    stFId &= mask;

                    DINH_stFId[numFId] = stFId; /* Update the status with locally computed value */

                    /* end atomic */
                    DSM_LCK_END();
                }
                else    /* start inhibit */
                {
                    /* begin atomic!!!! make access to fid status array and counter arry atomic */
                    DSM_LCK_START();

                    stFId = DINH_stFId[numFId];     /* Take a copy of the FId status */

                    /* increment number of checks/qual. inhibiting this FId if not saturated */
                    if((stFId & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC)
                    {
                        DINH_IncInhCt(stFId);
                    }

                    /* Update the dirty flag based on precomputed mask value */
                    stFId &= mask;

                    DINH_stFId[numFId] = stFId; /* Update the status with locally computed value */

                    /* end atomic */
                    DSM_LCK_END();
                }
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
