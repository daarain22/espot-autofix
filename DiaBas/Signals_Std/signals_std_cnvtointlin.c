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
 * Linear conversion of an external value to it's internal representation.
 *
 * Converts an external value to it's internal representation by using the formula:
 * internal = (external - Ofs) << Norm / Fac
 *
 * \param       Val     Value that is converted
 * \param       Fac     Multiplicative factor
 * \param       Ofs     Offset factor
 * \param       Norm    Normalization value for Fac
 * \return      Returns the converted value
 ***************************************************************************************************
 */
sint32 Signals_CnvToIntLin(sint32 Val, Signals_Num_t SigNum_t, sint32 Fac, sint16 Ofs, uint8 Norm)
{
    sint32  Result;                         /* Result Value                                       */

    if(Fac != 0L)
    {
        /* Check if the signal supports signed external values */
        if(Signals_SuppSignVals_Int(SigNum_t))
        {
            /* If the signal has a signed external value, then a cast to sint64 can be done after
             * the subtraction without any problem. */
            Result = SrvB_Div64((sint64)(((uint64)((sint64)SrvB_Sub32(Val, Ofs))) << Norm) , Fac);
        }
        else
        {
            /* If the signal has an unsigned external value, then a cast to sint64 should not be
             * done as then the max value would be limited
             * This workaround is needed for cases when the external value is uint32 as the max
             * value would be limited to 0x7fffffff without this workaround after the function call
             * to SrvB_Sub32 and the subsequent cast to sint64 as the signed bit will be extended
             * in this case. */
            Result = (sint32)Efx_Div_s64s32_u32((sint64)(((uint64)(Mfx_Sub_u32s32_u32((uint32)Val, (sint32)Ofs))) << Norm) , Fac);
        }
    }
    else
    {
        Result = (sint32)SIGNALS_DFLVAL;
    }
    return Result;
}
