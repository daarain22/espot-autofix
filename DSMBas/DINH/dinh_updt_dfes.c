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
 *             DSM - Inhibit Handler: function which handles the event that there is an inhibitor
 * relevant change in the error memory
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
 *  This function is called by the fault memory handler (DFES) whenever there is any change for
 *  an error entry that is relevant for the inhibitor. Currently, only one of the inhibit limits
 *  is related to DFES, namely, InhLimit_Def50_Deb100_MILOn. Accordingly, this function must be
 *  called by DFES whenever there is any change that is relevant for handling(releasing or locking)
 *  this inhibit limit.
 *
 * \param            idxCheck = DFC number that experienced a change
 * \param            stCheckOld = Status word with old status
 * \param            stCheckNew = Statusword with new Result.
 *
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources   fid status and counter array, conflicts are solved by interrupt disable
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_UdtDFESInh
    (
        uint16  idxCheck       /* Reference for Check or signal quality                            */
      , uint32  stCheckOld     /* old status word of check                                         */
      , uint32  stCheckNew     /* new status word of check                                         */
    )
{
    uint16  stFId;          /* Buffer for FId status */
    uint16  numFId;         /* FId number */
    uint16  idx;            /* Loop iterator */
    uint8   inhLim;         /* Inhibit limit calibration */
    uint8   stInhOld;       /* Inhibit activation condition - old */
    uint8   stInhNew;       /* Inhibit activation condition - new/current */

    stInhOld = (((stCheckOld & DINH_INHLIM_MILON_ACTV_MSK) == DINH_INHLIM_MILON_ACTV_MSK) ? 1u : 0u);
    stInhNew = (((stCheckNew & DINH_INHLIM_MILON_ACTV_MSK) == DINH_INHLIM_MILON_ACTV_MSK) ? 1u : 0u);

    /* If there is a change in the inhibit status  */
    if(stInhOld != stInhNew)
    {
        /* Get from the inhibit pointer array the start and end value of the loop based on the
          check name. The check number can be used direct for addressing
          because the inhibit pointers contain a fill element at the beginning and at the end */
        for
        (
            /* from start of current check up to start of next check */
            idx = DINH_numOffset[idxCheck];
            idx < DINH_numOffset[idxCheck + 1u];
            idx++
        )
        {

            /* Get the calibrated inhibit limit */
            inhLim = DINH_GetInhLimits(idx);

            /* If DFES relevant inhibit limit */
            if(inhLim == InhLimit_Def50_Deb100_MILOn)
            {
                /* get the number of the assigned FId */
                numFId = DINH_adFId[idx];

                /* If FId was assigned */
                if(numFId > 0u)
                {
                    /* If inhibit was active previously*/
                    if(stInhOld > 0u)
                    {

                        /* Release inhibit now */

                        /* begin atomic!!!! make access to fid status array and counter
                           array atomic */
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

                        /* Mark as dirty always */
                        stFId &= (uint16)(~DINH_MON_UNCHG_MSK);

                        DINH_stFId[numFId] = stFId; /* Update the status with locally computed value */

                        /* end atomic */
                        DSM_LCK_END();

                    }
                    else    /* if inhibit was not active previously*/
                    {

                        /* activate inhibit now */
                        /* begin atomic */
                        DSM_LCK_START();

                        stFId = DINH_stFId[numFId];     /* Take a copy of the FId status */

                        /* increment number of checks/qual. inhibiting this FId if not saturated */
                        if((stFId & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC)
                        {
                            DINH_IncInhCt(stFId);
                        }

                        /* Mark as dirty always */
                        stFId &= (uint16)(~DINH_MON_UNCHG_MSK);

                        DINH_stFId[numFId] = stFId; /* Update the status with locally computed value */

                        /* end atomic */
                        DSM_LCK_END();
                    }
                }
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
