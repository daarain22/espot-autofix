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
 * Fetch the current state of a fault event storage entry.
 * The caller is responsible to provide the memory for the out parameters.
 *
 * \param       idxDFES    in:  internal DFES-entry index (NOT from visibility list)
 *                              for which the internal status is requested
 * \param      *DFCId      out: pointer to variable for the DFC-Id of the
 *                              requested DFES entry on return
 * \param      *stEntry    out: pointer to structure which contains all the status
 *                              items of the requested DFES entry on return
 * \return                      Success status of the function
 * \retval                 0    if DFES-entry empty or invalid
 * \retval                 1    if DFES-entry valid
 *
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetStEntryIntIdx2(uint idxDFES, uint * DFCId, DFES_stEntryType2 * stEntry)
{
    uint stReturn = 0;

    if (((NULL) != DFCId) &&
        ((NULL) != stEntry) &&
        (idxDFES < (uint) DFES_numEntries)
       ) /* Sanity check */
    {
        /* Retrieve the DFC-ID ... */
        (*DFCId) = DFES_numDFC[idxDFES];

        /* ... and now copy all status elements for this entry */
        DFES_CopyIntEntryToStEntryType2(idxDFES, stEntry);
        stReturn = 1;
    }

    return(stReturn);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
