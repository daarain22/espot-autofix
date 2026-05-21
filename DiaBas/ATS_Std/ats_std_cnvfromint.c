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



/*
 ***************************************************************************************************
 * Linear conversion of an internal value to it's external representation.
 *
 * Converts an internal value to it's external representation by using the formula:
 * external = (internal * Fac) >> Norm + Ofs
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
bool ATS_CnvFromInt(sint16 Val, sint32 Fac, sint16 Ofs, uint8 Norm, sint16* ConvVal)
{
    bool Result;                                                                  /* Result Value */

    if(Fac != 0L)
    {
        /*  MISRA RULE 37 VIOLATION:
            Right shift on signed value is necessary and the compiler does handle it
            correct by using an arithmetic shift.
            Replacing the shift by division is not possible for runtime reasons. */
        /* Calculate result value */
        *ConvVal = (sint16)(((Val * Fac ) >> Norm) + Ofs);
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
