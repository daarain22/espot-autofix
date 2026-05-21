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
 * Binary conversion of an internal value to it's external representation.
 *
 * Converts an internal value to it's external representation by extracting the bitfield that is
 * given by the start bit and bit length
 *
 * \param       Val         Value that is converted
 * \param       StrtPos     Start bit of the bit field that is extracted
 *                          StrtPos must be within [0...31]
 *                          0 means, the start position is the first bit, i.e. LSB
 *                          31 means, the startbit is the last bir, i.e. MSB
 * \param       BitLngth    Length of the bitfield in bits
 *                          BitLngth must be withn [0...32]
 *                          0 means, no information at all will be extracted
 *                          32 means, the whole 32Bit field will be extracted
 * \return      Returns the converted value if StrtPos and BitLngth are valid
 ***************************************************************************************************
 */
uint32 Signals_CnvFromIntBin(sint32 Val, uint8 StrtPos, uint8 BitLngth)
{
    uint32  Result;                     /* Result Value                                           */

    /* Check wether the values for startpos and bitlength are within their valid ranges           */
    if(((StrtPos <= 31) && (BitLngth <= 32)))
    {
        /* MISRA RULE 44 VIOLATION: Warning is due to SrvB macro... */
        Result = (uint32)SrvB_GetBitField(Val, StrtPos, BitLngth);
    }
    else
    {
        Result = Signals_SigNotSupported;
    }
    return Result;
}
