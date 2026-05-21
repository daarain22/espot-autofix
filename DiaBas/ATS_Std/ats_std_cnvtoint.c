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
#include "ats_inf.h"
#include "ats_priv.h"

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
 * Linear conversion of an external value to it's internal representation.
 *
 * Converts an external value to it's internal representation by using the formula:
 * internal = (external - Ofs) << Norm / Fac
 *
 * \param       Val     Value that is converted
 * \param       Fac     Multiplicative factor
 * \param       Ofs     Offset factor
 * \param       Norm    Normalization value for Fac
 * \param       ConvVal Converted value
 * \return      Returns the status of conversion
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
bool ATS_CnvToInt(sint16 Val, sint32 Fac, sint16 Ofs, uint8 Norm, sint16* ConvVal)
{
    bool Result;                                                                  /* Result Value */

    if(Fac != 0L)
    {	/* Fix for losing the negative value's sign */
		*ConvVal = (sint16)((sint32)(((uint32)(Val - Ofs)) << Norm)/Fac);
        Result = TRUE;
    }
    else
    {
        /* divison by zero */
        Result = FALSE;
    }

    return Result;
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
