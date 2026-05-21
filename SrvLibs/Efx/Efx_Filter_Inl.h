/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Efx$
 * $Class_____:H$
 * $Name______:Efx_Filter_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_FILTER_INL_H
#define EFX_FILTER_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_HpFilter_s16_s32_Inl
 * Efx_Prv_HpFilter_s8_s16_Inl
 * Efx_Prv_HpFilter_u16_s32_Inl
 * Efx_Prv_HpFilter_u8_s16_Inl
 * Efx_Prv_LpFilter_s32_s32_Inl
 * Efx_Prv_LpFilter_u32_u32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 Efx_Prv_HpFilter_s16_s32_Inl(sint32 Yn1, sint16 Xn, sint16 Xn1, uint16 K);
LOCAL_INLINE sint16 Efx_Prv_HpFilter_s8_s16_Inl(sint16 Yn1, sint8 Xn, sint8 Xn1, uint16 K);
LOCAL_INLINE sint32 Efx_Prv_HpFilter_u16_s32_Inl(sint32 Yn1, uint16 Xn, uint16 Xn1, uint16 K);
LOCAL_INLINE sint16 Efx_Prv_HpFilter_u8_s16_Inl(sint16 Yn1, uint8 Xn, uint8 Xn1, uint16 K);
LOCAL_INLINE sint16 Efx_Prv_LpFilterFac1_s16s16s16_s16_Inl(sint16 Yn1, sint16 Xn, sint16 fac);
LOCAL_INLINE sint16 Efx_Prv_LpFilterFac1_s16s16u16_s16_Inl(sint16 Yn1, sint16 Xn, uint16 fac);
LOCAL_INLINE sint32 Efx_Prv_LpFilterFac1_s32s32u16_s32_Inl(sint32 Yn1, sint32 Xn, uint16 fac);
LOCAL_INLINE uint16 Efx_Prv_LpFilterFac1_u16u16s16_u16_Inl(uint16 Yn1, uint16 Xn, sint16 fac);
LOCAL_INLINE uint16 Efx_Prv_LpFilterFac1_u16u16u16_u16_Inl(uint16 Yn1, uint16 Xn, uint16 fac);
LOCAL_INLINE uint8 Efx_Prv_LpFilterFac1_u8u8u8_u8_Inl(uint8 Yn1, uint8 Xn, uint8 fac);
LOCAL_INLINE uint32 Efx_Prv_LpFilterFac1_u32u32u32_u32_Inl(uint32 Yn1, uint32 Xn, uint32 fac);
LOCAL_INLINE uint32 Efx_Prv_LpFilterFac1_u32u16u16_u32_Inl(uint32 Yn1, uint16 Xn, uint16 fac);
LOCAL_INLINE sint32 Efx_Prv_LpFilterFac1_s32s16u16_s32_Inl(sint32 Yn1, sint16 Xn, uint16 fac);
LOCAL_INLINE uint32 Efx_Prv_LpFilterFac1_u32u32u16_u32_Inl(uint32 Yn1, uint32 Xn, uint16 fac);
LOCAL_INLINE sint32 Efx_Prv_LpFilter_s32_s32_Inl(sint32 input, sint32 old_output, uint32 tau_const, uint16 recurrence,
                                                 uint8 reset, sint32 init_val, uint8* started);
LOCAL_INLINE uint32 Efx_Prv_LpFilter_u32_u32_Inl(uint32 input, uint32 old_output, uint32 tau_const, uint16 recurrence,
                                                 uint8 reset, uint32 init_val, uint8* started);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Efx_HpFilter_s16_s32
 *
 * \brief Calculation service of signed highpass filter.
 *
 * Calculates the new internal state of signed highpass filter
 * Yn = Yn-1 - (K* Yn-1/2^16) + ((Xn- Xn-1)*2^15)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * scaled by the factor 2^15 and is hold by the parameter Yn1.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The state Xn-1
 * describes the input value one time step before the current time and is hold by parameter Xn1
 *
 * The parameter K
 * Constant uint16 multiplying factor, Physical range: [0, 0.99998], Resolution: 1/2^16
 * Is hold by parameter K.
 *
 * \param   sint32 Yn1      Previous sint32 output
 * \param   sint16 Xn       Present sint16 input
 * \param   sint16 Xn1      Previous sint16 input
 * \param   uint16 K        Constant uint16 multiplying factor
 * \return  sint32          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_HpFilter_s16_s32_Inl(sint32 Yn1, sint16 Xn, sint16 Xn1, uint16 K)
{
    sint32 tmp_s32;
    sint32 sign_s32;
    sint32 Yn;

    /* Fetch sign of Yn1 (previous output). */
    if (Yn1 > 0L)
    {
        sign_s32 = 1L;
    }
    else if (Yn1 < 0L)
    {
        sign_s32 = -1L;
    }
    else
    {
        sign_s32 = 0L;
    }

    /* 1.Step: Calculate (Yn-1 -(K* Yn-1/2^16)):                                            */
    /* (Yn-1 -(K* Yn-1/2^16)) = ((2^16 - K) * Yn-1)/2^16                                    */
    /* Yn, Yn-1 are scaled with 2^15                                                        */
    /* K is scaled with 2^16                                                                */
    /* Scaling factor of K (2^16) is shifted back                                           */
    /* Result of ((2^16 - K) * Yn-1)/2^16 is in range [0, Yn-1] which is in sint32 range    */

    
    tmp_s32 = (sign_s32 * Yn1);
    tmp_s32 = (sint32) Mfx_Prv_MulDiv_u32u32u32_u32_Inl((65536UL - (uint32) K), (uint32)tmp_s32 , 65536UL);
    tmp_s32 = sign_s32 * tmp_s32;

    /* 2.Step: Calculate tmp_s32 + ((Xn- Xn-1)*2^15):                     */
    Yn = Mfx_Prv_Add_s32s32_s32_Inl(tmp_s32, (((sint32) Xn - (sint32) Xn1) * 32768L));

    /* 3.Step: A saturation correction for converging output to zero is applied to the result:  */
    /* - If ((Yn equals Yn-1) and (Yn-1> 0)) decrement Yn by one                                */
    /* - If ((Yn equals Yn-1) and (Yn-1< 0)) increment Yn by one                                */
    if (Yn == Yn1)
    {
        Yn = Yn - sign_s32;
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_HpFilter_s8_s16
 *
 * \brief Calculation service of signed highpass filter.
 *
 * Calculates the new internal state of signed highpass filter
 * Yn = Yn-1 - (K* Yn-1 /216) + ((Xn - Xn-1)*2^7)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * scaled by the factor 2^7 and is hold by the parameter Yn1.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The state Xn-1
 * describes the input value one time step before the current time and is hold by parameter Xn1
 *
 * The parameter K
 * Constant uint16 multiplying factor, Physical range: [0, 0.99998], Resolution: 1/2^16
 * Is hold by parameter K.
 *
 * \param   sint16 Yn1      Previous sint16 output
 * \param   sint8  Xn       Present sint8 input
 * \param   sint8  Xn1      Previous sint8 input
 * \param   uint16 K        Constant uint16 multiplying factor
 * \return  sint16          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_HpFilter_s8_s16_Inl(sint16 Yn1, sint8 Xn, sint8 Xn1, uint16 K)
{
    sint16 tmp_s16;
    sint32 tmp_s32;
    sint16 sign_s16;
    sint16 Yn;

    /* Fetch sign of Yn1 (previous output). */
    if (Yn1 > 0)
    {
        sign_s16 = 1;
    }
    else if (Yn1 < 0)
    {
        sign_s16 = -1;
    }
    else
    {
        sign_s16 = 0;
    }

    /* 1.Step: Calculate (Yn-1 -(K* Yn-1/2^16)):                                            */
    /* (Yn-1 -(K* Yn-1/2^16)) = ((2^16 - K) * Yn-1)/2^16                                    */
    /* Yn, Yn-1 are scaled with 2^7                                                         */
    /* K is scaled with 2^16                                                                */
    /* Scaling factor of K (2^16) is shifted back                                           */
    /* Result of ((2^16 - K) * Yn-1)/2^16 is in range [0, Yn-1] which is in sint16 range    */

    tmp_s32 = (sign_s16 * Yn1);
    tmp_s16 = (sint16) Mfx_Prv_MulDiv_u32u32u32_u32_Inl((65536UL - (uint32) K), (uint32)tmp_s32 , 65536UL);
    tmp_s16 = sign_s16 * tmp_s16;

    /* 2.Step: Calculate tmp_s16 + ((Xn- Xn-1)*2^7)                     */
    Yn = Mfx_Prv_Add_s32s32_s16_Inl(((sint32) tmp_s16), (((sint32) Xn - (sint32) Xn1) * 128L));

    /* 3.Step: A saturation correction for converging output to zero is applied to the result:  */
    /* - If ((Yn equals Yn-1) and (Yn-1> 0)) decrement Yn by one                                */
    /* - If ((Yn equals Yn-1) and (Yn-1< 0)) increment Yn by one                                */
    if (Yn == Yn1)
    {
        Yn = Yn - sign_s16;
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_HpFilter_u16_s32
 *
 * \brief Calculation service of signed highpass filter.
 *
 * Calculates the new internal state of signed highpass filter
 * Yn = Yn-1 - (K* Yn-1 /2^16) + ((Xn - Xn-1)*2^15)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * scaled by the factor 2^15 and is hold by the parameter Yn1.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The state Xn-1
 * describes the input value one time step before the current time and is hold by parameter Xn1
 *
 * The parameter K
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter K.
 *
 * \param   sint32 Yn1      Previous sint32 output
 * \param   uint16 Xn       Present sint16 input
 * \param   uint16 Xn1      Previous sint16 input
 * \param   uint16 K        Constant uint16 multiplying factor
 * \return  sint32          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_HpFilter_u16_s32_Inl(sint32 Yn1, uint16 Xn, uint16 Xn1, uint16 K)
{
    sint32 tmp_s32;
    sint32 sign_s32;
    sint32 Yn;

    /* Fetch sign of Yn1 (previous output). */
    if (Yn1 > 0L)
    {
        sign_s32 = 1L;
    }
    else if (Yn1 < 0L)
    {
        sign_s32 = -1L;
    }
    else
    {
        sign_s32 = 0L;
    }

    /* 1.Step: Calculate (Yn-1 -(K* Yn-1/2^16))                                             */
    /* (Yn-1 -(K* Yn-1/2^16)) = ((2^16 - K) * Yn-1)/2^16                                    */
    /* Yn, Yn-1 are scaled with 2^15                                                        */
    /* K is scaled with 2^16                                                                */
    /* Scaling factor of K (2^16) is shifted back                                           */
    /* Result of ((2^16 - K) * Yn-1)/2^16 is in range [0, Yn-1] which is in sint32 range    */

    tmp_s32 = (sign_s32 * Yn1);
    tmp_s32 = (sint32) Mfx_Prv_MulDiv_u32u32u32_u32_Inl((65536UL - (uint32) K), (uint32)tmp_s32, 65536UL);

    tmp_s32 = sign_s32 * tmp_s32;

    /* 2.Step: Calculate tmp_s32 + ((Xn- Xn-1)*2^15)                     */
    Yn = Mfx_Prv_Add_s32s32_s32_Inl(tmp_s32, (((sint32) Xn - (sint32) Xn1) * 32768L));

    /* 3.Step: A saturation correction for converging output to zero is applied to the result:  */
    /* - If ((Yn equals Yn-1) and (Yn-1> 0)) decrement Yn by one                                */
    /* - If ((Yn equals Yn-1) and (Yn-1< 0)) increment Yn by one                                */
    if (Yn == Yn1)
    {
        Yn = Yn - sign_s32;
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_HpFilter_u8_s16
 *
 * \brief Calculation service of signed highpass filter.
 *
 * Calculates the new internal state of signed highpass filter
 * Yn = Yn-1 - (K * Yn-1 / 2^16) + ((Xn - Xn-1)*2^7)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn, Xn-1 and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * scaled by the factor 2^7 and is hold by the parameter Yn1.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The state Xn-1
 * describes the input value one time step before the current time and is hold by parameter Xn1
 *
 * The parameter K
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter K.
 *
 * \param   sint16 Yn1      Previous sint16 output
 * \param   uint8  Xn       Present sint8 input
 * \param   uint8  Xn1      Previous sint8 input
 * \param   uint16 K        Constant uint16 multiplying factor
 * \return  sint16          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_HpFilter_u8_s16_Inl(sint16 Yn1, uint8 Xn, uint8 Xn1, uint16 K)
{
    sint16 tmp_s16;
    sint32 tmp_s32;
    sint16 sign_s16;
    sint16 Yn;

    /* Fetch sign of Yn1 (previous output). */
    if (Yn1 > 0)
    {
        sign_s16 = 1;
    }
    else if (Yn1 < 0)
    {
        sign_s16 = -1;
    }
    else
    {
        sign_s16 = 0;
    }

    /* 1.Step: Calculate (Yn-1 -(K* Yn-1/2^16))                                             */
    /* (Yn-1 -(K* Yn-1/2^16)) = ((2^16 - K) * Yn-1)/2^16                                    */
    /* Yn, Yn-1 are scaled with 2^7                                                         */
    /* K is scaled with 2^16                                                                */
    /* Scaling factor of K (2^16) is shifted back                                           */
    /* Result of ((2^16 - K) * Yn-1)/2^16 is in range [0, Yn-1] which is in sint32 range    */


    tmp_s32 = (sign_s16 * Yn1);
    tmp_s16 = (sint16) Mfx_Prv_MulDiv_u32u32u32_u32_Inl((65536UL - (uint32) K),(uint32)tmp_s32 , 65536UL);

    tmp_s16 = sign_s16 * tmp_s16;

    /* 2.Step: Calculate tmp_s16 + ((Xn- Xn-1)*2^15)                     */
    Yn = Mfx_Prv_Add_s32s32_s16_Inl(((sint32) tmp_s16), (((sint32) Xn - (sint32) Xn1) * 128L));

    /* 3.Step: A saturation correction for converging output to zero is applied to the result:  */
    /* - If ((Yn equals Yn-1) and (Yn-1> 0)) decrement Yn by one                                */
    /* - If ((Yn equals Yn-1) and (Yn-1< 0)) increment Yn by one                                */
    if (Yn == Yn1)
    {
        Yn = Yn - sign_s16;
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_s16s16s16_s16
 *
 * \brief Calculation service of signed 16-bit lowpass filter.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant sint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^15
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 15
 *
 * \param   sint16 Yn1      Previous sint16 output
 * \param   sint16 Xn       Present sint16 input
 * \param   sint16 fac      Constant sint16 multiplying factor
 * \return  sint16          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_LpFilterFac1_s16s16s16_s16_Inl(sint16 Yn1, sint16 Xn, sint16 fac)
{
    sint16 Yn;
    sint32 tmp_s32;

    /* 1.Step : Calculate ((Xn - Yn-1) * fac) */
    tmp_s32 = ((sint32) Xn - (sint32) Yn1) * (sint32) fac;

    /* 2.Step : Calculate Yn-1 + (((Xn - Yn-1) * fac) >> n) and saturate the result
         The condition (Yn == Yn1 && (((Xn - Yn-1) * fac) < 0)) can be satisfied only
         when (((Xn - Yn-1) * fac) < 0) and (((Xn - Yn-1) * fac) >> 15) == 0
         But right shifting a negative value will never reach 0. Hence division is used in this step.
         Result of Yn-1 + (((Xn - Yn-1) * fac) >> n) is in range [2Yn-1 - Xn, Xn] which may exceed sint32 range.
         Hence, the result is saturated to sint32.                                                               */
    Yn = Mfx_Prv_Add_s32s32_s16_Inl((sint32) Yn1, (tmp_s32 / 0x8000L));

    /* 3.Step : A saturation correction for converging output to extreme is applied to the result:
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) > 0)) increment Yn by one
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) < 0)) decrement Yn by one                       */
    if (Yn == Yn1)
    {
        if ((tmp_s32 > 0L) && (Yn != EFX_MAXSINT16))
        {
            Yn++;
        }
        if ((tmp_s32 < 0L) && (Yn != EFX_MINSINT16))
        {
            Yn--;
        }
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_s16s16u16_s16
 *
 * \brief Calculation service of signed 16-bit lowpass filter with unsigned 16-bit multiplying factor.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 16
 *
 * \param   sint16 Yn1      Previous sint16 output
 * \param   sint16 Xn       Present sint16 input
 * \param   uint16 fac      Constant uint16 multiplying factor
 * \return  sint16          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_LpFilterFac1_s16s16u16_s16_Inl(sint16 Yn1, sint16 Xn, uint16 fac)
{
    return ((sint16) Efx_Prv_LpFilterFac1_s32s32u16_s32_Inl((sint32) Yn1, (sint32) Xn, fac));
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_s32s32u16_s32
 *
 * \brief Calculation service of signed 32-bit lowpass filter with unsigned 16-bit multiplying factor.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 16
 *
 * \param   sint32 Yn1      Previous sint32 output
 * \param   sint32 Xn       Present sint32 input
 * \param   uint16 fac      Constant uint16 multiplying factor
 * \return  sint32          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_LpFilterFac1_s32s32u16_s32_Inl(sint32 Yn1, sint32 Xn, uint16 fac)
{
    Efx_sint64 tmp_s64;
    sint32 Yn;

    /* 1.Step : Calculate ((Xn - Yn-1) * fac) */
    tmp_s64 = (((((Efx_sint64) Xn) - ((Efx_sint64) Yn1))) * (Efx_sint64) fac);

    /* 2.Step : Calculate Yn-1 + (((Xn - Yn-1) * fac) >> n)
         The condition (Yn == Yn1 && (((Xn - Yn-1) * fac) < 0)) can be satisfied only
         when (((Xn - Yn-1) * fac) < 0) and (((Xn - Yn-1) * fac) >> 16) == 0
         But right shifting a negative value will never reach 0. Hence division is used in this step.
         Result of Yn-1 + (((Xn - Yn-1) * fac) >> n) is in range [Yn-1, Xn] which is in sint32 range.   */
    Yn = (sint32)(((Efx_sint64)Yn1) + (tmp_s64 / 0x10000LL));

    /* 3.Step : A saturation correction for converging output to extreme is applied to the result:
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) > 0)) increment Yn by one
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) < 0)) decrement Yn by one                       */
    if (Yn == Yn1)
    {
        if (tmp_s64 > 0)
        {
            Yn++;
        }
        if (tmp_s64 < 0)
        {
            Yn--;
        }
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_u16u16s16_u16
 *
 * \brief Calculation service of unsigned 16-bit lowpass filter with signed 16-bit multiplying factor.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant sint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^15
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 15
 *
 * \param   uint16 Yn1      Previous uint16 output
 * \param   uint16 Xn       Present uint16 input
 * \param   sint16 fac      Constant sint16 multiplying factor
 * \return  uint16          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Efx_Prv_LpFilterFac1_u16u16s16_u16_Inl(uint16 Yn1, uint16 Xn, sint16 fac)
{
    uint16 Yn;
    sint32 tmp_s32;

    /* 1.Step : Calculate ((Xn - Yn-1) * fac) */
    tmp_s32 = ((sint32)Xn - (sint32)Yn1) * (sint32)fac;

    /* 2.Step : Calculate Yn-1 + (((Xn - Yn-1) * fac) >> n) and saturate the result
         The condition (Yn == Yn1 && (((Xn - Yn-1) * fac) < 0)) can be satisfied only
         when (((Xn - Yn-1) * fac) < 0) and (((Xn - Yn-1) * fac) >> 16) == 0
         But right shifting a negative value will never reach 0. Hence division is used in this step
         Result of Yn-1 + (((Xn - Yn-1) * fac) >> n) is in range [2Yn-1 - Xn, Xn] which may exceed uint16 range.
         Hence the result is saturated to uint16                                                                 */
    Yn = Mfx_Prv_Add_s32s32_u16_Inl((sint32)Yn1, (tmp_s32 / 0x8000L));

    /* 3.Step : A saturation correction for converging output to extreme is applied to the result:
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) > 0)) increment Yn by one
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) < 0)) decrement Yn by one                       */
    if (Yn == Yn1)
    {
        if ((tmp_s32 > 0L) && (Yn != EFX_MAXUINT16_U))
        {
            Yn++;
        }
        if ((tmp_s32 < 0L) && (Yn != EFX_MINUINT16_U))
        {
            Yn--;
        }
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_u16u16u16_u16
 *
 * \brief Calculation service of unsigned 16-bit lowpass filter.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 16
 *
 * \param   uint16 Yn1      Previous uint16 output
 * \param   uint16 Xn       Present uint16 input
 * \param   uint16 fac      Constant uint16 multiplying factor
 * \return  uint16          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Efx_Prv_LpFilterFac1_u16u16u16_u16_Inl(uint16 Yn1, uint16 Xn, uint16 fac)
{
    return ((uint16) Efx_Prv_LpFilterFac1_u32u32u32_u32_Inl((uint32) Yn1, (uint32) Xn, ((uint32) fac << 16u)));
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_u8u8u8_u8
 *
 * \brief Calculation service of unsigned 8-bit lowpass filter.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^8
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 8
 *
 * \param   uint8 Yn1      Previous uint8 output
 * \param   uint8 Xn       Present uint8 input
 * \param   uint8 fac      Constant uint8 multiplying factor
 * \return  uint8          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Efx_Prv_LpFilterFac1_u8u8u8_u8_Inl(uint8 Yn1, uint8 Xn, uint8 fac)
{
    return ((uint8) Efx_Prv_LpFilterFac1_u32u32u32_u32_Inl((uint32) Yn1, (uint32) Xn, ((uint32) fac << 24u)));
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_u32u32u32_u32
 *
 * \brief Calculation service of unsigned 32-bit lowpass filter.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^32
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 32
 *
 * \param   uint32 Yn1      Previous uint32 output
 * \param   uint32 Xn       Present uint32 input
 * \param   uint32 fac      Constant uint32 multiplying factor
 * \return  uint32          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_LpFilterFac1_u32u32u32_u32_Inl(uint32 Yn1, uint32 Xn, uint32 fac)
{
    uint32 Yn;
    uint32 tmp_u32;

    /* Calculte ((Xn - Yn-1) * fac)
     Result of ((Xn - Yn-1) * fac) cannot be stored in both uint64 and sint64
     Eg: when Yn1 = MAXUINT32, Xn = 0, fac = MAXUINT32,
     (((Xn - Yn-1) * fac)) = (-(0xFFFFFFFE00000001))which exceeds both sint64 and uint64.
     Hence a approach different from Efx_LpFilterFac1_s32s32u16_s32 is used                    */

    /* 1.Step : Calculte (Xn - Yn-1)
     - If Xn is less than Yn1, calculate (Yn1 - Xn)
     - If Xn is greater than or equal to Yn1, calculate (Xn - Yn1)           */
    if (Xn < Yn1)
    {
        tmp_u32 = (Yn1 - Xn);
    }
    else
    {
        tmp_u32 = (Xn - Yn1);
    }

    /* 2.Step : Calculate ((tmp_u32 * fac) >> n) */
    tmp_u32 = Mfx_Prv_MulShRight_u32u32u8_u32_Inl(tmp_u32, fac, 32);

    /* 3.Step : Calculate Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
       - If Xn is less than Yn1, tmp_u32 has to be subtracted from Yn1 to obtain Yn
       - If Xn is greater than or equal to Yn1, tmp_u32 has to be added to Yn1 to obtain Yn
       Result of Yn-1 + (((Xn - Yn-1) * fac) >> n) is in range [Yn-1, Xn] which is in uint32 range.    */
    if(Xn < Yn1)
    {
        Yn = Yn1 - tmp_u32;
    }
    else
    {
        /* The result of addition will not exceed uint32 range because the physical range of fac is [0 1] */
        Yn = Yn1 + tmp_u32;
    }

    /* 4.Step : A saturation correction for converging output to extreme is applied to the result:
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) > 0)) increment Yn by one
     - If ((Yn equals Yn-1) and (((Xn - Yn-1) * fac) < 0)) decrement Yn by one                       */
    if ((Yn == Yn1) && (fac != 0uL))
    {
        /* If Xn is greater than Yn-1, then (((Xn - Yn-1) * fac) > 0) */
        if (Xn > Yn1)
        {
            Yn++;
        }
        /* If Xn is less than Yn-1, then (((Xn - Yn-1) * fac) < 0) */
        if (Xn < Yn1)
        {
            Yn--;
        }
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_u32u32u16_u32
 *
 * \brief Calculation service of unsigned 32-bit lowpass filter with unsigned 16-bit multiplying factor.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + (((Xn - Yn-1) * fac) >> n)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter fac.
 *
 * The parameter n
 * describes the scaling factor of fac and n is 16
 *
 * \param   uint32 Yn1      Previous uint32 output
 * \param   uint32 Xn       Present uint32 input
 * \param   uint16 fac      Constant uint16 multiplying factor
 * \return  uint32          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_LpFilterFac1_u32u32u16_u32_Inl(uint32 Yn1, uint32 Xn, uint16 fac)
{
    return (Efx_Prv_LpFilterFac1_u32u32u32_u32_Inl(Yn1, Xn, ((uint32) fac << 16u)));
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_s32s16u16_s32
 *
 * \brief Calculation service of signed 32-bit lowpass filter with unsigned 16-bit multiplying factor.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + ((Xn - Yn-1.HIGH) * fac)
 * Rearranging, Yn = Yn-1 + (Xn * fac) - (Yn-1.HIGH * fac)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * Yn-1.HIGH represents the 16 high orders bits
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter fac.
 *
 *
 * \param   sint32 Yn1      Previous sint32 output
 * \param   sint16 Xn       Present sint16 input
 * \param   uint16 fac      Constant uint16 multiplying factor
 * \return  sint32          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_LpFilterFac1_s32s16u16_s32_Inl(sint32 Yn1, sint16 Xn, uint16 fac)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease.*/
    Efx_sint32u tmp_s32u;
    sint32 Yn;

    tmp_s32u.s32 = Yn1;

    /* Xn and highbyte of Yn-1 are not equal */
    if (Xn != tmp_s32u.s32s.h)
    {
        /* Calculating Yn-1 + ((Xn - Yn-1.HIGH) * fac)
         ((Xn - Yn-1.HIGH) * fac) may exceed sint32 range but when added with Yn-1
         it will come back to sint32 range. To avoid the use of 64-bit variable in
         calculating the ((Xn - Yn-1) * fac), the formula is rearranged as
         Yn = (Yn-1 - (Yn-1.HIGH * fac)) + (Xn * fac)                                  */
        Yn = (Yn1 - ((sint32) tmp_s32u.s32s.h * (sint32) fac)) + ((sint32) Xn * (sint32) fac);
    }
    /* Xn and highbyte of Yn-1 are equal */
    else
    {
        /* If ((Xn - Yn-1.HIGH) equals 0) assign the highbyte of Yn-1 to highbyte of Yn and
         assign the lowbyte of Yn to 8000H */
        Yn = (tmp_s32u.s32 - (sint32) tmp_s32u.s32s.l) + (0x8000L);
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilterFac1_u32u16u16_u32
 *
 * \brief Calculation service of unsigned 32-bit lowpass filter with unsigned 16-bit multiplying factor.
 *
 * Calculates the new internal state of lowpass filter
 * Yn = Yn-1 + ((Xn - Yn-1.HIGH) * fac)
 * Rearranging, Yn = Yn-1 + (Xn * fac) - (Yn-1.HIGH * fac)
 *
 * The states Xn and Yn-1 have an arbitrary physical unit.
 * But, the unit have to be identical for the states Xn and Yn-1.
 *
 * The state Yn
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state Yn-1
 * describes the output value, at one time step before the current time.
 * Yn-1.HIGH represents the 16 high orders bits
 *
 * The state Xn
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter fac
 * Constant uint16 multiplying factor, Physical range: [0,0.99998], Resolution: 1/2^16
 * Is hold by parameter fac.
 *
 *
 * \param   uint32 Yn1      Previous uint32 output
 * \param   uint16 Xn       Present uint16 input
 * \param   uint16 fac      Constant uint16 multiplying factor
 * \return  uint32          Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_LpFilterFac1_u32u16u16_u32_Inl(uint32 Yn1, uint16 Xn, uint16 fac)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease.*/
    Efx_uint32u tmp_u32u;
    uint32 Yn;

    tmp_u32u.u32 = Yn1;

    /* Xn and highbyte of Yn-1 are not equal */
    if (Xn != tmp_u32u.u32s.h)
    {
        /* Caculating Yn-1 + ((Xn - Yn-1.HIGH) * fac)
         ((Xn - Yn-1) * fac) may exceed uint32 range but when added with Yn-1
         it will come back to uint32 range. To avoid the use of sint variable in
         calculating the ((Xn - Yn-1) * fac), the formula is rearranged as
         Yn = (Yn-1 - (Yn-1.HIGH * fac)) + (Xn * fac)                                  */
        Yn = (Yn1 - ((uint32) tmp_u32u.u32s.h * (uint32) fac)) + ((uint32) Xn * (uint32) fac);
    }
    /* Xn and highbyte of Yn-1 are equal */
    else
    {
        /* If ((Xn - Yn-1.HIGH) equals 0) assign the highbyte of Yn-1 to highbyte of Yn and
         assign the lowbyte of Yn to 8000H */
        Yn = (tmp_u32u.u32 - (uint32) tmp_u32u.u32s.l) + (0x8000UL);
    }

    return (Yn);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilter_s32_s32
 *
 * \brief Calculation service of signed 32-bit lowpass filter.
 *
 * Calculates the new internal state of lowpass filter
 * output = (old_output * exp(-recurrence/tau_const)) + (input *(1 - (exp(-recurrence/tau_const))))
 *
 * Efx_LpFilter_s32_s32 depends on the mightyness of exponential function, which will be provided by
 * future version.
 *
 * The states old_output and input have an arbitrary physical unit.
 * But, the unit have to be identical for the states input and old_output.
 *
 * The state output
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state old_output
 * describes the output value, at one time step before the current time.
 *
 * The state input
 * describes the current input value and is hold by the parameter Xn.
 *
 * The parameter tau_const
 * describes the parameter Tau of filter: the time constant in seconds
 *
 * The parameter recurrence
 * describes the delta time between the two execution of the function
 *
 * The parameter reset
 * Flag to reset the filtered signal
 *
 * The parameter init_value
 * descibes the intial value of the filter
 *
 * The parameter *Started
 * pointer to the flag to describe the first call of the function
 *
 *
 * \param   sint32 input           Present sint32 input
 * \param   sint32 old_output      Previous sint32 output
 * \param   uint32 tau_const       uint32 time constant
 * \return  uint16 recurrence      uint16 delta time
 * \return  uint8 reset            uint8 reset flag
 * \return  sint32 init_val        sint32 intial value
 * \return  uint8* started         uint8 pointer to the first call
 * \return  sint32                 Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_LpFilter_s32_s32_Inl(sint32 input, sint32 old_output, uint32 tau_const, uint16 recurrence,
        uint8 reset, sint32 init_val, uint8* started)
{
    Efx_sint64 res_s64;
    sint32 tmp_s32;
    sint32 output;

    /* If reset is 1 or if the current call is the first call to the filter,
     init_value is assigned to the filter output. */
    if ((*started == 0) || (reset == 1))
    {
        output = init_val;

        /* starter = 0 indicates that the current call is the first call to the
         the filter. It is set to 1 to indicate that the next call won't be the
         the first call to the filter. */
        if (*started == 0)
        {
            *started = 1;
        }
    }
    /* If tau_const = 0, (recurrence << 16 / tau_const) will be infinity.
     Exponential of (-infinity) is zero. So, output equals input.    */
    else if (tau_const == 0uL)
    {
        output = input;
    }
    /* If recurrence = 0, (recurrence << 16 / tau_const) will be zero.
     Exponential of zero is 1. So, output equals old_output. */
    else if (recurrence == 0u)
    {
        output = old_output;
    }
    else
    {
        /* Calculate (recurrence << 16 / tau_const) and saturate the result to sint32 */
        tmp_s32 = Mfx_Prv_Div_u32u32_s32_Inl(((uint32) recurrence << 16u), tau_const);

        /* Calculate the exponential of (-(recurrence << 16)/tau_const)
         Input of exp function is scaled by 2^16
         Output of exp function is scaled by 2^16
         Type casted to uint16 to avoid MISRA warning                 */
        tmp_s32 = (sint32) ((uint16) Efx_Exp_s32_s32(tmp_s32));

        /* Calculate (input *(1 - (exp(-recurrence/tau_const))))
         1 corresponds to 65536 because of the scaling factor 2^16 */
        res_s64 = (0x10000LL - (Efx_sint64) tmp_s32) * (Efx_sint64) input;

        /* Calculate (old_output * exp(-recurrence/tau_const)) + (input *(1 - (exp(-recurrence/tau_const))))
           and rescale the result. For rescaling, division is used because right shifting a negative
           value is not equal to its division.
           As exp(-recurrence/tau_const) is in the range[0, 1] the result of the equation will be in the
           range [input, old_output] which is in sint32 range.                                                     */
        output = (sint32) ((res_s64 + ((Efx_sint64) tmp_s32 * (Efx_sint64) old_output)) / 65536LL);
    }

    return (output);
}


/**
 **********************************************************************************************************************
 * Efx_LpFilter_u32_u32
 *
 * \brief Calculation service of unsigned 32-bit lowpass filter.
 *
 * Calculates the new internal state of lowpass filter
 * output = (old_output * exp(-recurrence/tau_const)) + (input *(1 - (exp(-recurrence/tau_const))))
 *
 * The states old_output and input have an arbitrary physical unit.
 * But, the unit have to be identical for the states input and old_output.
 *
 * The state output
 * describes the current output value. This value has to be calculated by the differnce equation.
 *
 * The state old_output
 * describes the output value, at one time step before the current time.
 *
 * The state input
 * describes the current input value and is hold by the parameter input.
 *
 * The parameter tau_const
 * describes the parameter Tau of filter: the time constant in seconds
 *
 * The parameter recurrence
 * describes the delta time between the two execution of the function
 *
 * The parameter reset
 * Flag to reset the filtered signal
 *
 * The parameter init_value
 * descibes the intial value of the filter
 *
 * The parameter *Started
 * pointer to the flag to describe the first call of the function
 *
 *
 * \param   uint32 input           Present uint32 input
 * \param   uint32 old_output      Previous uint32 output
 * \param   uint32 tau_const       uint32 time constant
 * \return  uint16 recurrence      uint16 delta time
 * \return  uint8 reset            uint8 reset flag
 * \return  uint32 init_val        uint32 intial value
 * \return  uint8* started         uint8 pointer to the first call
 * \return  uint32                 Result of the calculation
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_LpFilter_u32_u32_Inl(uint32 input, uint32 old_output, uint32 tau_const, uint16 recurrence,
                                                 uint8 reset, uint32 init_val, uint8* started)
{
    Efx_sint64 res_s64;
    sint32 tmp_s32;
    uint32 output;

    /* If reset is 1 or if the current call is the first call to the filter,
     init_value is assigned to the filter output. */
    if ((*started == 0) || (reset == 1))
    {
        output = init_val;

        /* starter = 0 indicates that the current call is the first call to the
         the filter. It is set to 1 to indicate that the next call won't be the
         the first call to the filter. */
        if (*started == 0)
        {
            *started = 1;
        }
    }
    /* If tau_const = 0, (recurrence << 16 / tau_const) will be infinity.
     Exponential of (-infinity) is zero. So, output equals input.      */
    else if (tau_const == 0UL)
    {
        output = input;
    }
    /* If recurrence = 0, (recurrence << 16 / tau_const) will be zero.
     Exponential of zero is 1. So, output equals old_output.           */
    else if (recurrence == 0UL)
    {
        output = old_output;
    }
    else
    {
        /* Calculate (recurrence << 16 / tau_const) and saturate the result to sint32 */
        tmp_s32 = Mfx_Prv_Div_u32u32_s32_Inl(((uint32) recurrence << 16u), tau_const);

        /* Calculate the exponential of (-(recurrence << 16)/tau_const)
         Input of exp function is scaled by 2^16
         Output of exp function is scaled by 2^16
         Type casted to uint16 to avoid MISRA warning                 */
        tmp_s32 = (sint32) ((uint16) Efx_Exp_s32_s32(tmp_s32));

        /* Calculate (input *(1 - (exp(-recurrence/tau_const))))
         1 corresponds to 65536 because of the scaling factor 2^16 */
        res_s64 = (0x10000LL - (Efx_sint64) tmp_s32) * (Efx_sint64) input;

        /* Calculate (old_output * exp(-recurrence/tau_const)) + (input *(1 - (exp(-recurrence/tau_const))))
         and rescale the result by right shifting it by 16.
           As exp(-recurrence/tau_const) is in the range[0, 1] the result of the equation will be in the
           range [input, old_output] which is in uint32 range.*/
		/* MR12 RULE 10.8 VIOLATION : Result of the equation will be in Unit32 range */
        output = (uint32) ((res_s64 + ((Efx_sint64) tmp_s32 * (Efx_sint64) old_output)) / 65536LL);
    }

    return (output);
}


/**
 **********************************************************************************************************************
 * $History___:$
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Efx_Filter_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_FILTER_INL_H */
#endif
