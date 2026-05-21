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
 *              DSM -  - Inhibit Handler: function which handles initialisation.
 *
 * \scope       INT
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
 * Get the permission status of an FID.
 *
 * \param            Fid_Name = name from defineFID
 * \return           permission status --> 0 = no permission, 1 = permission
 * \seealso          DSM API  description
 * \usedresources    none
 ***************************************************************************************************
 */
/* Get permission state of function identifier */
__PRAGMA_USE__CODE__dsm__HighSpeed__START
bool DSM_GetDscPermission(DSM_FIdType FId)
{
    uint16  numFId;
    uint16  stFId;
    bool    retVal;

    numFId = FId.id;                    /* Get the FId number */
    stFId = DINH_stFId[numFId];         /* Get the inhibit status */

    /* FId released only if both the trip bit and MSB of inhibit count are set */
    retVal = (bool)(stFId == (stFId | (DINH_TRIPPRM_MSK | DINH_CTINHSRCPRM_MSK)));

    /* Compare against DSCHED_numFIdMaxNoAckn since librariability is not supported */
    if(numFId < DSCHED_FID_MAX_NUM_NO_ACKN)  /* If scheduled FId */
    {
        /* Additionally consider the permission state as computed by the scheduler */
        retVal = (retVal && ((DSCHED_St[numFId] & DSCHED_SCD_MSK) > 0u));
    }

    return retVal;
}
__PRAGMA_USE__CODE__dsm__HighSpeed__END
