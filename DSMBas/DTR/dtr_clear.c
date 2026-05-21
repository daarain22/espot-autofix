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
#include "dtr_inf.h"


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
 * Clear all DTR results on tester request.
 *
 * This function simply assigns 0 to all currently visible results and limits. This is the value which
 * is expected from a Tester after clearing the diagnostic results.
 *
 * \param       void
 * \return      void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DTR_Clear(void)
{
    uint16  idx;             /* loop variable */
    uint16  int_DsblUpLim;   /* calculated disable value of upper limit thresholds                */
    uint16  int_DsblLoLim;   /* calculated disable value of lower limit thresholds                */

    /* for all defined test results */
    for(idx = 0; idx < DTR_numElements ; idx++)
    {
        /* fetch special values to mark element as invisible, return value not required */
        (void)DTR_SetLimits(  idx
                            , &int_DsblUpLim
                            , &int_DsblLoLim);

        /* begin atomic  - To reduce the overhead associated with acquiring of the lock, the whole
        loop might be made atomic (under the lock). But that may cause runtime jitters. So, take
        separate lock for each DTR in the first implementation */
        DSM_LCK_START();

        /* check if DTR element is not marked as invisible. If it is invisible currently, it shall
         * continue to remain invisible after clear too */
        if ( (DTR_valUpLim[idx] != int_DsblUpLim) ||
             (DTR_valLoLim[idx] != int_DsblLoLim) )
        {
            /* Assign 0 to value and limits */
            DTR_valTst[idx]   = 0;
            DTR_valUpLim[idx] = 0;
            DTR_valLoLim[idx] = 0;
        }

        /* end atomic */
        DSM_LCK_END();
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
