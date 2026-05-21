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
 * $Name______:Efx_Mul_Inl$
 * $Variant___:AR40.5.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_MUL_INL_H
#define EFX_MUL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_Mul_s64s32_s64_Inl
 * Efx_Prv_Mul_s64s64_s64_Inl
 * Efx_Prv_Mul_s64u32_s64_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE Efx_sint64 Efx_Prv_Mul_s64s32_s64_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE Efx_sint64 Efx_Prv_Mul_s64s64_s64_Inl(Efx_sint64 x_value, Efx_sint64 y_value);
LOCAL_INLINE Efx_sint64 Efx_Prv_Mul_s64u32_s64_Inl(Efx_sint64 x_value, uint32 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * This service makes a multiplication between the two arguments : Return value = x_value * y_value
 * The multiplication is not protected against the overflow.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \param   sint32 y_value                    32 bit input parameter
 * \return  Efx_sint64                        64 bit result of  x_value * y_value
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Mul_s64s32_s64_Inl(Efx_sint64 x_value, sint32 y_value)
{
    return (Efx_Prv_Mul_s64s64_s64_Inl(x_value, y_value));
}


/**
 **********************************************************************************************************************
 * This service makes a multiplication between the two arguments : Return value = x_value * y_value
 * The multiplication is not protected against the overflow.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \param   Efx_sint64 y_value                64 bit input parameter
 * \return  Efx_sint64                        64 bit result of  x_value * y_value
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Mul_s64s64_s64_Inl(Efx_sint64 x_value, Efx_sint64 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease. */
    Efx_sint64u tmp1_s64u;
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease. */
    Efx_sint64u tmp2_s64u;
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease. */
    Efx_sint64u res_s64u;

    tmp1_s64u.s64 = x_value;
    tmp2_s64u.s64 = y_value;

    /* To get lower 32-bits of the result
     Multiply the lower 32-bits of x_value and y_value and store it in res_s64.
     Ex: Consider x_value as 0x59FC8F09978EA20 and y_value as 0x79FF369DAE219B7
     Multiplying the lower bytes of inputs will give 0x9978EA20 * 0xDAE219B7 = 0x83388388748C7CE0
     Here the lower 32-bits of the result 0x748C7CE0 gives the lower 32-bits of x_value * y_value */
    res_s64u.s64 = ((Efx_sint64) tmp1_s64u.s64s.l * (Efx_sint64) tmp2_s64u.s64s.l);

    /* To get upper 32-bits of the result
     Multiply the upper 32-bits and lower 32-bits of x_value, y_value and vice versa
     Calculate the sum of the products and upper 32-bits of res_s64 and store the
     result in upper 32-bits of res_s64.
     Ex: x_value.upper * y_value.lower = 0x59FC8F0 * 0xDAE219B7 = 0x4CF08BC63B81390
     x_value.lower * y_value.upper = 0x9978EA20 * 0x79FF369 = 0x492326D02B46720
     The sum of these two product is 0x9613B29666C7AB0. The sum of lower byte
     0x9613B29666C7AB0 and upper byte of 0x83388388748C7CE0 will give the upper
     bytes of result. (0x666C7AB0 + 0x83388388 = 0xE9A4FE38)                        */
    res_s64u.s64s.h = (res_s64u.s64s.h) + (tmp1_s64u.s64s.h * (sint32) tmp2_s64u.s64s.l)
            + ((sint32) tmp1_s64u.s64s.l * tmp2_s64u.s64s.h);

    return (res_s64u.s64);
}


/**
 **********************************************************************************************************************
 * This service makes a multiplication between the two arguments : Return value = x_value * y_value
 * The multiplication is not protected against the overflow.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \param   uint32 y_value                    32 bit input parameter
 * \return  Efx_sint64                        64 bit result of  x_value * y_value
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Mul_s64u32_s64_Inl(Efx_sint64 x_value, uint32 y_value)
{
    return (Efx_Prv_Mul_s64s64_s64_Inl(x_value, y_value));
}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.5.0.0; 1     07.01.2013 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Efx_Mul_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_MUL_INL_H */
#endif
