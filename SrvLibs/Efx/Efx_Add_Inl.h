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
 * $Name______:Efx_Add_Inl$
 * $Variant___:AR40.5.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_ADD_INL_H
#define EFX_ADD_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_Add_s64s32_s64_Inl
 * Efx_Prv_Add_s64s64_s64_Inl
 * Efx_Prv_Add_s64u32_s64_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE Efx_sint64 Efx_Prv_Add_s64s32_s64_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE Efx_sint64 Efx_Prv_Add_s64s64_s64_Inl(Efx_sint64 x_value, Efx_sint64 y_value);
LOCAL_INLINE Efx_sint64 Efx_Prv_Add_s64u32_s64_Inl(Efx_sint64 x_value, uint32 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */


/**
 **********************************************************************************************************************
 * This service makes an addition between the two arguments : Return value = x_value + y_value
 * The addition is not protected against the overflow.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \param   sint32 y_value                    32 bit input parameter
 * \return  Efx_sint64                        64 bit result of  x_value + y_value
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Add_s64s32_s64_Inl(Efx_sint64 x_value, sint32 y_value)
{
    return (Efx_Prv_Add_s64s64_s64_Inl(x_value, (Efx_sint64) y_value));
}


/**
 **********************************************************************************************************************
 * This service makes an addition between the two arguments : Return value = x_value + y_value
 * The addition is not protected against the overflow.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \param   Efx_sint64 y_value                64 bit input parameter
 * \return  Efx_sint64                        64 bit result of  x_value + y_value
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Add_s64s64_s64_Inl(Efx_sint64 x_value, Efx_sint64 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease. */
    Efx_sint64u tmp_s64u;
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease. */
    Efx_sint64u res_s64u;
    sint32 carry_s32 = 0L;

    tmp_s64u.s64 = x_value;
    res_s64u.s64 = y_value;

    /* Calculate the sum of the lower 32-bits. */
    res_s64u.s64s.l = tmp_s64u.s64s.l + res_s64u.s64s.l;

    /* Check for overflow of addition of lower bytes */
    if (res_s64u.s64s.l < tmp_s64u.s64s.l)
    {
        /* Set carry_s32 to 1 if there was an overflow. */
        carry_s32 = 1L;
    }

    /* Calculate the sum of the higher 32-bits along with carry_s32. */
    res_s64u.s64s.h = tmp_s64u.s64s.h + res_s64u.s64s.h + carry_s32;

    return (res_s64u.s64);
}


/**
 **********************************************************************************************************************
 * This service makes an addition between the two arguments : Return value = x_value + y_value
 * The addition is not protected against the overflow.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \param   uint32 y_value                    32 bit input parameter
 * \return  Efx_sint64                        64 bit result of  x_value + y_value
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Add_s64u32_s64_Inl(Efx_sint64 x_value, uint32 y_value)
{
    return (Efx_Prv_Add_s64s64_s64_Inl(x_value, (Efx_sint64) y_value));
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
 * End of header file: $Name______:Efx_Add_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_ADD_INL_H */
#endif
