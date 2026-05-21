/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGADC_PRV_INL_H
#define RBA_IOSIGADC_PRV_INL_H

#if (RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY == RBA_IOSIGADC_OLD)

//-------------------------------------------------------------------------------------------------------------------
// Private functions - only for internal usage
//-------------------------------------------------------------------------------------------------------------------

LOCAL_INLINE rba_IoSigAdc_stSignal_ts16 rba_IoSigAdc_Prv_Reg2Ratio(uint32 regResult_u32, uint8 xResolution_u8);

/*!
 * \brief internal function for converting the (device-dependent) resultant register value
 *  into a (device-independent) ratio.
 *
 * The functionality implemented by this function includes the following steps.
 *
 *  - The digital equivalent of the analog input will occupy the 0-12 bit positions
 *    inside the 32bit resultant register. Strip away every bits other than the bits
 *    where the result is stored.
 *  - The resultant register value will depend on the resolution. Pack the resultant
 *    register value to 15bits irrespective of the resolution value. As the resolution
 *    is MSB/left aligned, shift the resultant value 3 bits to the left. The rightmost
 *    bits will be filled with zero.
 *  - Fill the effective value that could replace the zero filled rightmost bits.
 *    The effective value can be obtained by shifting the result register value
 *    to the right based on the resolution. ORing the effective value with the result
 *    register will give the exact value of the result register in the range 0..0x7FFF
 *
 * \param [in]  regResult_u32  Result register contents.
 * \param [in]  xResolution_u8 Resolution of the result.
 *
 * \retval rba_IoSigAdc_stSignal_ts16  The return value represents the normalized signal voltage, i.e. the ADC input
 *                 voltage divided by the corresponding ADC reference voltage.
 */
LOCAL_INLINE rba_IoSigAdc_stSignal_ts16 rba_IoSigAdc_Prv_Reg2Ratio(uint32 regResult_u32, uint8 xResolution_u8)
{
    // Strip away everything but the actual result
    regResult_u32 &= 0x00000FFFul;

    // Shift the result three bits to the left resulting in (almost) the desired
    // output range of 0x0000..0x7FFx (x depends on the channel's resolution)
    regResult_u32 <<= 3;

    // Fill the (15 - xResolution_u8) rightmost bits which are now 0 with the leftmost
    // part of the result by OR'ing it with the result right-shifted by (xResolution_u8)
    // bits
    regResult_u32 |= (regResult_u32 >> xResolution_u8);

    // Now we always have an output range of 0..0x7FFF regardless of the resolution
    // -> cast it to sint16 and return it
    return ((sint16) regResult_u32);
}

#endif

#endif // #ifndef RBA_IOSIGADC_PRV_INL_H
