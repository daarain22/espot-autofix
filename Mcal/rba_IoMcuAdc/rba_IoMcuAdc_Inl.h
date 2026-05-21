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
</RBHead>*/

#ifndef RBA_IOMCUADC_INL_H
#define RBA_IOMCUADC_INL_H

#if (RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY == RBA_IOMCUADC_NEW)

LOCAL_INLINE Std_ReturnType rba_IoMcuAdc_Reg2Ratio(uint32 regResult_u32, uint8 xResolution_u8,
                                                         rba_IoMcuAdc_stSignal_ts16 *stRetVal_ps16);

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
 * \param [out] strVal_ps16    Pointer to the variable which contains the Normalised Voltage Value.i.e. the ADC input
 *                             voltage divided by the corresponding ADC reference voltage.
 *
 * \retval    Std_ReturnType   E_OK
 */
LOCAL_INLINE Std_ReturnType rba_IoMcuAdc_Reg2Ratio(uint32 regResult_u32, uint8 xResolution_u8,
                                                          rba_IoMcuAdc_stSignal_ts16 *stRetVal_ps16)
{
    // Strip away everything but the actual result
    regResult_u32 &= 0x00000FFFuL;

    // Shift the result three bits to the left resulting in (almost) the desired
    // output range of 0x0000..0x7FFx (x depends on the channel's resolution)
    regResult_u32 <<= 3u;

    // Fill the (15 - xResolution_u8) rightmost bits which are now 0 with the leftmost
    // part of the result by OR'ing it with the result right-shifted by (xResolution_u8)
    // bits
    regResult_u32 |= (regResult_u32 >> xResolution_u8);

    // Now we always have an output range of 0..0x7FFF regardless of the resolution
    // -> cast it to sint16 and store it in resultant address
    *stRetVal_ps16 = ((sint16) regResult_u32);

    // Return E_OK
    return E_OK;
}

#endif

#endif // #ifndef RBA_IOMCUADC_INL_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
