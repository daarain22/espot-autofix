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
#include "srvf_inf.h"


/**
 ***************************************************************************************************
 * real32 value is given as input
 * RealValueClassify tells which of the following ten classes x falls into:
 * signalingNaN
 * quietNaN
 * negativeInfinity
 * negativeNormal
 * negativeSubnormal
 * negativeZero
 * positiveZero
 * positiveSubnormal
 * positiveNormal
 * positiveInfinity.
 *
 *
 *\param   X_r32  floating poing input value 
 *\Returns a uint8 value as a result of comparision
 ***************************************************************************************************
 */
uint8 SrvF_RealValueClassify_U8(real32 X_r32)
{
    uint32   bits_u32;
    uint32   bits_SignBit_u32;  
    uint8    res_u8;
    
    
    /* Get the bit pattern of the input X_r32 */
    bits_u32 = SrvF_FloatBitPatternExtract_U32_inline(X_r32);  
    
    /* Discard sign bit as sign bit has no impact on NaN Pattern */
    bits_SignBit_u32 = bits_u32 & 0x7FFFFFFFUL;
    
    /* Check for positive infinity 
       The bit pattern for the Positive infinity  is 0 11111111 00000000000000000000000.
       which is 0x7F800000UL in hex */         
    if(bits_u32 == 0x7F800000UL)
    {
        res_u8 = SRVF_PLUS_INFINITY;
    }    
    /* Check for Negative infinity 
       The bit pattern for the Negative infinity  is  1 11111111 00000000000000000000000.
       which is 0xFF800000UL in hex */  
	else if((bits_u32 == 0xFF800000UL))
	{
		res_u8 = SRVF_MINUS_INFINITY;
	}		
	/* Check for Positive Zero
	   The bit pattern for the Positive zero  is  0 00000000 00000000000000000000000.
       which is 0x00000000UL in hex */
	else if(bits_u32 == 0x00000000UL)
	{
		res_u8 = SRVF_POSITIVE_ZERO;
	}
	/* Check for Negative Zero
	   The bit pattern for the Negative zero  is  1 00000000 00000000000000000000000.
       which is 0x80000000UL in hex */
	else if(bits_u32 == 0x80000000UL)
	{
		res_u8 = SRVF_NEGATIVE_ZERO;
	}	
	/* Check for Positive Denormalised value 
       The range for positive denormal value as per ieee754 standard is +(2^-149) to +((1- (2^-23)) × 2^ -126)
	   0x00000001UL represents +(2^ -149)
 	   0x007FFFFFUL represents +((1- (2^-23)) × 2^ -126) */
	else if((bits_u32 >= 0x00000001UL) && (bits_u32 <= 0x007FFFFFUL))
	{
		res_u8 = SRVF_POSITIVE_DENORMAL_VALUE;
	}
	
	/* Check for Negative Denormalised value 
       The range for Negative denormal value as per ieee754 standard is -(2^-149) to -((1- (2^-23)) × 2^-126)
	   0x80000001UL represents -(2^-149)
 	   0x807FFFFFUL represents -((1- (2^-23)) × 2^ -126) */	
	else if((bits_u32 >= 0x80000001UL) && (bits_u32 <= 0x807FFFFFUL))
	{
		res_u8 = SRVF_NEGATIVE_DENORMAL_VALUE;
	}
	
	/* Check for Positive normalised value 
       The range for positive normal value as per ieee754 standard is +(2^-126) to +((2- (2^-23)) × 2^-127)
	   0x00800000UL represents +(2^-126) which is MINREAL32
 	   0x7F7FFFFFUL represents +((2- (2^-23)) × 2^127) which is MAXREAL32 */ 	
	else if((bits_u32 >= 0x00800000UL) && (bits_u32 <= 0x7F7FFFFFUL))
	{
		res_u8 = SRVF_POSITIVE_NORMAL_VALUE;
	}
	
	/* Check for Negative normalised value 
       The range for Negative normal value as per ieee754 standard is -(2^-126) to -((2- (2^-23)) × 2^-127)
	   0x80800000UL represents -(2^-126) which is (-MINREAL32)
 	   0xFF7FFFFFUL represents -((2- (2^-23)) × 2^127) which is (-MAXREAL32) */ 		
	else if((bits_u32 >= 0x80800000UL) && (bits_u32 <= 0xFF7FFFFFUL))
	{
		res_u8 = SRVF_NEGATIVE_NORMAL_VALUE;
	}
	
	/* Check for Signaling NaN
	   The bit pattern for the Signaling NaN  is  1 11111111 0xxxxxxxxxxxxxxxxxx. x can be 0 or 1
       which ranges from 0x7F800001UL to  0x7FBFFFFFUL in hex */
	else if((bits_SignBit_u32 >= 0x7F800001UL) && (bits_SignBit_u32 <= 0x7FBFFFFFUL))
	{
		res_u8 = SRVF_SIGNALING_NAN;
	}
	
	/* Check for Quiet NaN
	   The bit pattern for the Quiet NaN  is  1 11111111 1xxxxxxxxxxxxxxxxxx. x can be 0 or 1
       which ranges from 0x7FC00000UL to  0x7FF00000UL in hex */
	else 
	{
		res_u8 = SRVF_QUIET_NAN;
	}

    return(res_u8);
}    




