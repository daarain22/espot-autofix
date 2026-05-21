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
 * Binary conversion of an external value to it's internal representation.
 *
 * Converts an external value to it's internal representation by masking a bitfield from the
 * external value and shifting it to the correct position
 *
 * \param       Val         Value that is converted
 * \param       StrtPos     Start bit of the bit field
 * \param       BitLngth    Length of the bitfield in bits
 * \return      Returns the converted value
 ***************************************************************************************************
 */
sint32 Signals_CnvToIntBin(sint32 Val,uint8 StrtPos, uint8 BitLngth)
{
    sint32  Result;    /* Result Value                                           */
    /* Check wether the values for startpos and bitlength are within their valid ranges           */
    if(((StrtPos <= 31) && (BitLngth <= 32)))
    {
        Result = (sint32)(((uint32)Val & ((1ULL << (BitLngth)) - 1ULL)) << StrtPos);
    }
    else
    {
        Result = SIGNALS_DFLVAL;
    }
    return Result;
}
