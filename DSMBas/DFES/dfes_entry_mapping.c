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
 *              DSM - fault code memory (DFES) access
 *              get DFES index via given DFC-Id/check number
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Get DFES index for a given fault check number (DFC_Id).
 * If no corresponding entry exists return not valid.
 * The implementation has changed to a linear search within serial updated DFES_numDFC[],
 * but the immediate (lock handled) memflag is evaluated before.
 * No locking/consistency guarantee can be given - at execution time the entry was present.
 *
 *
 * \param            fault check number                    [range checked in function]
 * \return           index of assigned DFES entry or
 *                   if check number not found:            IDX_NOT_VALID
 * \retval
 * \seealso
 * \usedresources    fcm entries
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_ConvChkNum2Idx( uint numCheck )
{
    uint8 retEntry = IDX_NOT_VALID;
    uint8 idxEntry;

    if (numCheck < DSM_NUM_DFC_MAX)                 /* feasible DFC-Id            */
    {
        if (DFC_GetStMem(numCheck) > 0)             /* entry for DFC-Id exists    */
        {
            for (idxEntry=0; idxEntry < DFES_numEntries; idxEntry++)
            {
                if(  (DFES_numDFC[idxEntry] == numCheck)
                   &&(DFES_entrySt[idxEntry] > DFES_ENTRYST_ERASED)
                  )
                /* entry must have an active state at central actor
                 * in case of new entry allocation DFES_numDFC[] is updated at the end of scanOrder
                 * in case of entry erase DFES_entrySt[] is changed during scanOrder
                 * as soon as valid entry found - immediate return to speed up search */
                {
                    return (idxEntry);
                }
            }
        }
    }
    return (retEntry);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
