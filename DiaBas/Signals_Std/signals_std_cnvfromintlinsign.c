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
 * Linear conversion of an internal value to it's external representation supporting signed values.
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
uint32 Signals_CnvFromIntLinSign(sint32 Val, sint32 Fac, sint16 Ofs, uint8 Norm, uint8 Lim)
{
    uint32  Result;                             /* Result Val                                     */
    sint32  Temp;                               /* Storage of temporary result                    */
    sint32  UpLim;                              /* Upper limit value                              */
    sint32  LoLim;                              /* Lower limit value                              */

    if(Fac != 0L)
    {
        /* Calculate ((Val * Fac ) >> Norm ) * Ofs                                                */
        Temp = SrvB_Add32(SrvB_MulShRight32(Val, Fac, (sint32)Norm), Ofs);

        if(Lim < 32)
        {
            /* Calculate the limiting value from the bit length                                   */
            UpLim = (sint32)((1UL << (Lim - 1)) - 1UL);
            LoLim = (UpLim * -1) - 1L;

            /* Limit and assign result value                                                      */
            Result = (uint32) ((Temp < LoLim) ? LoLim : ((Temp > UpLim) ? UpLim: Temp));
        }
        else
        {
            Result = Signals_SigNotSupported;
        }
    }
    else
    {
        Result = Signals_SigNotSupported;
    }
    return Result;
}
