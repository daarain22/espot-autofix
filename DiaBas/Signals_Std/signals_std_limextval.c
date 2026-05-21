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
 * Limiting of the converted external value in integer format based on the limits and support for
 * signed values.
 *
 * \param       Val         Value that is converted
 * \param       Lim         Length in Bits that the value will be limited to
 * \param       SignSupp    Support for the singed values in external representation
 * \return      Returns the limited value
 ***************************************************************************************************
 */

#if (SIGNALS_FLOAT_SUPPORTED == 1)

uint32 Signals_LimExtVal(sint64 Val, uint8 Lim, bool SignSupp)
{
    sint64  Temp;                               /* Storage of temporary result                    */
    sint64  UpLim;                              /* Upper limit value                              */
    sint64  LoLim;                              /* Lower limit value                              */
	sint64  LimVal;
    uint32  Result;                             /* Result Val                                     */

    if(Lim <= 32)
    {

        if(SignSupp != FALSE)
        {
            /* Calculate the limiting value from the bit length                                   */
            UpLim = (sint64)(uint32)((1UL << (Lim - 1)) - 1UL);
            LoLim = (sint64)(UpLim * -1) - 1L;

            /* Limit and assign result value                                                      */
            Temp = ((Val < LoLim) ? LoLim : ((Val > UpLim) ? UpLim: Val));
            Result = (uint32) (Temp);
        }
        else
        {
            LimVal = (sint64)(uint32)((1UL << Lim) - 1UL);
			Temp =  ( (Val < 0L) ? 0L : ((Val > LimVal) ? LimVal : Val));
			Result = (uint32) (Temp);
        }
    }
    else
    {
        Result = Signals_SigNotSupported;
    }
    return Result;
}

#endif

