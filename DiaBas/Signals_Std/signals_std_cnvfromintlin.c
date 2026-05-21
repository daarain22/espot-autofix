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
#include "signals_inf.h"


/**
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
 * \param       Lim     Length in Bits that the value will be limited to
 * \return      Returns the converted value
 ***************************************************************************************************
 */
uint32 Signals_CnvFromIntLin(sint32 Val, sint32 Fac, sint16 Ofs, uint8 Norm, uint8 Lim)
{
    uint32  Result;                             /* Result Val                                     */
    sint32  LimVal;                             /* Value that the result is going to be limited to*/
    sint32  Temp;                               /* Storage of temporary result                    */

    if(Fac != 0L)
    {
        /* Calculate ((Val * Fac ) >> Norm ) * Ofs                                                */
        Temp = SrvB_Add32(SrvB_MulShRight32(Val, Fac, (sint32)Norm), Ofs);

        if(Lim < 32)
        {
            /* Calculate the limiting value from the bit length                                   */
            LimVal = (sint32)((1UL << Lim) - 1UL);

            /* Limit and assign result value                                                      */
            Result = (uint32) ( (Temp < 0L) ? 0L : ((Temp > LimVal) ? LimVal : Temp));
        }
        else
        {
            /* Lim >= 32 -> No maximum limitation of result value necessary... */
            Result = (uint32)( (Temp < 0L) ? 0L : Temp);
        }
    }
    else
    {
        Result = Signals_SigNotSupported;
    }
    return Result;
}
