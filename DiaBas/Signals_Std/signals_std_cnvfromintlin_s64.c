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
uint32 Signals_CnvFromIntLin_s64(sint64 Val, sint32 Fac, sint16 Ofs, uint8 Norm, uint8 Lim)
{
    sint64  Temp;                               /* Storage of temporary result                    */
    sint64  LimVal;                             /* Value that the result is going to be limited to*/
    uint32  Result;                             /* Result Val                                     */

    if(Fac != 0L)
    {
        /* Calculate ((Val * Fac ) >> Norm ) + Ofs                                                */
        Temp = ((Val * (sint64)Fac) >> Norm) + Ofs;

        if(Lim <= 32)
        {
            /* Calculate the limiting value from the bit length                                   */
            LimVal = (sint64)(uint32)((1UL << Lim) - 1UL);

            /* Limit and assign result value                                                      */
            Temp =  ( (Temp < 0L) ? 0L : ((Temp > LimVal) ? LimVal : Temp));
            Result = (uint32) (Temp);
        }
        else
        {
            /* Signal length > 32 bits aren't supported                                           */
            Result = Signals_SigNotSupported;
        }
    }
    else
    {
        /* A slope equal zero is not supported                                                    */
        Result = Signals_SigNotSupported;
    }
    return Result;
}
