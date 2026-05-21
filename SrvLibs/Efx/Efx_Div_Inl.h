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
 * $Name______:Efx_Div_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_DIV_INL_H
#define EFX_DIV_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_Div_s64s32_s32_Inl
 * Efx_Prv_Div_s64s32_s64_Inl
 * Efx_Prv_Div_s64s32_u32_Inl
 * Efx_Prv_Div_s64u32_s32_Inl
 * Efx_Prv_Div_s64u32_s64_Inl
 * Efx_Prv_Div_s64u32_u32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 Efx_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE Efx_sint64 Efx_Prv_Div_s64s32_s64_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE uint32 Efx_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE sint32 Efx_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE Efx_sint64 Efx_Prv_Div_s64u32_s64_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE uint32 Efx_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE uint32 Efx_Div_u64u32_u32_Inl(Efx_uint64 x_value, uint32 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Efx_Div_s64s32_s32
 *
 * \brief Efx_sint64 sint32 division with sint32 saturation and check on divide by zero.
 *
 * Divide a signed 64-bit variable by a signed 32-bit variable and return the result as signed 32-bit variable.
 * The result is limited to EFX_MAXSINT32 (EFX_MINSINT32)  to prevent overflow (underflow).
 *
 * \param   Efx_sint64   x_value                Operand 1, signed   64-bit variable
 * \param   sint32       y_value                Operand 2, signed   32-bit variable
 * \return  sint32       (x_value / y_value)    Result, signed 32-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    Efx_uint64  tmp_u64;
    uint32  tmp_u32;
    uint32  div_u32;
    sint32  res_s32 = 1L;


    /* convert the dividend  to Efx_uint64,  calculate the sign of the result */
    if (x_value < 0LL)
    {
        tmp_u64   = ((x_value < - EFX_MAXSINT64) ?  0x8000000000000000ULL :  ((Efx_uint64) -x_value));
        res_s32   *= -1L;
    }
    else
    {
        tmp_u64  = ((Efx_uint64) (x_value));
    }

    /* convert the divisor to uint32, calculate the sign of the result */
    if (y_value < 0L)
    {
        div_u32   = ((y_value == EFX_MINSINT32) ? 0x80000000UL : ((uint32) -y_value));
        res_s32   *= -1L;
    }
    else
    {
        div_u32  = ((uint32) (y_value));
    }

    /* 64 bit  uint division, zero divisor is avoided by the Efx_Div_u64u32_u32_Inl routine  */
    tmp_u32 = Efx_Div_u64u32_u32_Inl(tmp_u64, div_u32);

    if (tmp_u32 > ((uint32) EFX_MAXSINT32))
    {
        res_s32  = ((res_s32 == -1L) ? EFX_MINSINT32 : EFX_MAXSINT32);
    }
    else
    {
        res_s32 *= ((sint32) (tmp_u32));
    }

    return(res_s32);
}


/**
 **********************************************************************************************************************
 * Efx_Div_s64s32_s64
 *
 * \brief Efx_sint64 sint32 division with sint64 saturation and check on divide by zero.
 *
 * Divide a signed 64-bit variable by a signed 32-bit variable and return the result as signed 64-bit varaible.
 * The result is limited to EFX_MAXSINT64 (EFX_MINSINT64) to prevent overflow (underflow).
 *
 * \param   Efx_sint64   x_value                 Operand 1, signed 64-bit variable
 * \param   sint32       y_value                 Operand 2, signed 32-bit variable
 * \return  Efx_sint64   (x_value / y_value)     Result,  signed 64-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Div_s64s32_s64_Inl(Efx_sint64 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. */
    Efx_uint64u  tmp_u64s;
    Efx_uint64  res_u64 = 0ULL;
    Efx_sint64  res_s64;
    uint32  tmp_u32;
    uint32  div_u32;
    sint32  res_s32 = 1L;
    uint8_least i = 0;


    /* zero divisor */
    if(y_value == 0L)
    {
        /* limitation of result in case of a zero divisor */
        res_s64 = ((x_value < 0LL) ?  (EFX_MINSINT64) : (EFX_MAXSINT64));
    }
    else
    {
        /* convert the dividend  to Efx_uint64,  calculate the sign of the result */
        if (x_value < 0LL)
        {
            tmp_u64s.u64 = ((x_value < - EFX_MAXSINT64) ?  0x8000000000000000ULL :  ((Efx_uint64) -x_value));
            res_s32   *= -1L;
        }
        else
        {
            tmp_u64s.u64 = ((Efx_uint64) (x_value));
        }

        /* convert the divisor to uint32, calculate the sign of the result */
        if (y_value < 0L)
        {
            div_u32   = ((y_value == EFX_MINSINT32) ? 0x80000000UL : ((uint32) -y_value));
            res_s32   *= -1L;
        }
        else
        {
            div_u32  = ((uint32) (y_value));
        }
        
        /* 64 bit  uint division  */
        if (div_u32 > 0x7FFFFFFFuL)
        {
            /* calculate the interim result */
            tmp_u32 = tmp_u64s.u64s.h;
            res_u64 = ((Efx_uint64) tmp_u32);

            /* calculate the rest */
            tmp_u64s.u64 -= ((Efx_uint64) tmp_u32) * ((Efx_uint64) div_u32);

            /* as long as the high Bytes are filled */
            while (tmp_u64s.u64s.h > 0uL)
            {
                /* calculate the interim result */
                tmp_u32 = tmp_u64s.u64s.h;
                res_u64 += ((Efx_uint64) tmp_u32);

                /* calculate the rest */
                tmp_u64s.u64 -= ((Efx_uint64) tmp_u32) * ((Efx_uint64) div_u32);
            }
            tmp_u32 = tmp_u64s.u64s.l / div_u32;
            res_u64 += ((Efx_uint64) tmp_u32);
            
        }
        else
        {
            /* divide the high bytes */
            tmp_u32 = tmp_u64s.u64s.h / div_u32;

            /* calculate the interim result */
            res_u64 = res_u64 + tmp_u32;

            /* calculate the rest */
            tmp_u64s.u64s.h -= tmp_u32 * div_u32;

            if (res_u64 < ((Efx_uint64)EFX_MAXUINT32))
            {
                while (i < 32u)
                {
                    /* go just one bit to the right */
                    res_u64      <<= 1u;
                    tmp_u64s.u64 <<= 1u;

                    /* modulo */
                    tmp_u32  = tmp_u64s.u64s.h / div_u32;

                    /*  oddment  */
                    tmp_u64s.u64s.h -= tmp_u32 * div_u32;

                    /* new interim result */
                    res_u64  = res_u64 + ((Efx_uint64)tmp_u32);

                    i++;
                }
            }
        }
        
        /* Applying sign of the result */
        res_s64 = ((res_s32 == -1L ) ?  (-((Efx_sint64) res_u64)) : ((Efx_sint64) res_u64));
    }
    return(res_s64);
}   


/**
 **********************************************************************************************************************
 * Efx_Div_s64s32_u32
 *
 * \brief Efx_sint64 sint32 division with uint32 saturation and check on divide by zero.
 *
 * Divide a signed 64-bit variable by a signed 32-bit variable and return the result as unsigned 32-bit. variable
 * The result is limited to EFX_MAXUINT32  (EFX_MINUINT32) to  prevent overflow (underflow).
 *
 * \param   Efx_sint64   x_value                Operand 1, signed 64-bit variable
 * \param   sint32       y_value                Operand 2, signed 32-bit variable
 * \return  uint32       (x_value / y_value)    Result,  unsigned 32-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    Efx_uint64  tmp_u64;
    uint32  div_u32;
    uint32  res_u32;


    /* calculate if the result will be  < 0 => EFX_MINUINT32 = 0 */
    if(((x_value < 0) && (y_value >= 0)) || ((x_value >= 0) && (y_value < 0)))
    {
        res_u32 = EFX_MINUINT32;
    }
    /* avoid zero divisor is not required, it is done by the  Efx_Div_u64u32_u32_Inl service */
    else
    {
        /* convert the dividend  to Efx_uint64  */
        if (x_value <= -1LL)
        {
            tmp_u64   = ((x_value < - EFX_MAXSINT64) ?  0x8000000000000000ULL :  ((Efx_uint64) -x_value));
        }
        else
        {
            tmp_u64  = ((Efx_uint64) (x_value));
        }
        /* convert the divisor to uint32, calculate the sign of the result */
        if (y_value <= -1L)
        {
            div_u32   = ((y_value == EFX_MINSINT32) ? 0x80000000UL : ((uint32) -y_value));
        }
        else
        {
            div_u32  = ((uint32) y_value);
        }

        /* 64 bit  uint division  */
        res_u32 = Efx_Div_u64u32_u32_Inl(tmp_u64, div_u32);
    }

    return(res_u32);
}


/**
 **********************************************************************************************************************
 * Efx_Div_s64u32_s32
 *
 * \brief Efx_sint64 uint32 division with sint32 saturation and check on divide by zero.
 *
 * Divide a signed 64-bit variable by a unsigned 32-bit variable and return the result as signed 32-bit varaible.
 * The result is limited to EFX_MAXSINT32 (EFX_MINSINT32) to  prevent overflow (underflow).
 *
 * \param   Efx_sint64   x_value               Operand 1, signed 64-bit variable
 * \param   sint32       y_value               Operand 2, unsigned 32-bit variable
 * \return  sint32       (x_value / y_value)   Result,  signed 32-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    Efx_uint64  tmp_u64;
    uint32  tmp_u32;
    sint32  res_s32 = 1L;

    /* convert the dividend  to Efx_uint64,  calculate the sign of the result */
    if (x_value <= -1)
    {
        tmp_u64   = ((x_value < (- EFX_MAXSINT64)) ?  0x8000000000000000ULL :  ((Efx_uint64) -x_value));
        res_s32   *= -1L;
    }
    else
    {
        tmp_u64  = ((Efx_uint64) (x_value));
    }

    /* 64 bit uint division, zero divisor protection is done by Efx_Div_u64u32_u32_Inl */
    tmp_u32 = Efx_Div_u64u32_u32_Inl(tmp_u64, y_value);

    if (tmp_u32 > ((uint32) EFX_MAXSINT32))
    {
        res_s32  = ((res_s32 == -1L) ? EFX_MINSINT32 : EFX_MAXSINT32) ;
    }
    else
    {
        res_s32 *= ((sint32) tmp_u32);
    }

    return(res_s32);
}


/**
 **********************************************************************************************************************
 * Efx_Div_s64u32_u32
 *
 * \brief Efx_sint64 uint32 division with uint32 saturation and check on divide by zero.
 *
 * Divide a signed 64-bit variable by a unsigned 32-bit variable and return the result as unsigned 32-bit varaible.
 * The result is limited to EFX_MAXUINT32 (EFX_MINUINT32) to prevent overflow (underflow).
 *
 * \param   Efx_sint64   x_value                 Operand 1, signed 64-bit variable
 * \param   sint32       y_value                 Operand 2, unsigned 32-bit variable
 * \return  uint32       (x_value / y_value)     Result,  unsigned 32-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    uint32  res_u32;


    /* calculate if the result will be  > EFX_MAXUINT321 = 0 */
    if(x_value < 0LL)
    {
        res_u32 = EFX_MINUINT32;
    }
    /* avoid zero divisor is not required, it is done by the  Efx_Div_u64u32_u32_Inl service */
    else
    {
        /* 64 bit  uint division */
        res_u32 = Efx_Div_u64u32_u32_Inl((Efx_uint64) x_value, y_value);
    }

    return(res_u32);
}


/**
 **********************************************************************************************************************
 * Efx_Div_s64u32_s64
 *
 * \brief Efx_sint64 uint32 division with sint64 saturation and check on divide by zero.
 *
 * Divide a signed 64-bit variable by a unsigned 32-bit variable and return the result as signed 64-bit varaible.
 * The result is limited to EFX_MAXSINT64 (EFX_MINSINT64) to prevent overflow (underflow).
 *
 * \param   Efx_sint64   x_value                 Operand 1, signed 64-bit variable
 * \param   uint32       y_value                 Operand 2, unsigned 32-bit variable
 * \return  Efx_sint64   (x_value / y_value)     Result,  signed 64-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Div_s64u32_s64_Inl(Efx_sint64 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. */
    Efx_uint64u  tmp_u64s;
    Efx_uint64  res_u64 = 0ULL;
    Efx_sint64  res_s64;
    uint32  tmp_u32;
    sint32  res_s32 = 1L;
    uint8_least i = 0;

    /* zero divisor */
    if(y_value == 0uL)
    {
        /* limitation of result in case of a zero divisor */
        res_s64 = ((x_value < 0LL) ?  (EFX_MINSINT64) : (EFX_MAXSINT64));
    }
    else
    {
        /* convert the dividend  to Efx_uint64,  calculate the sign of the result */
        if (x_value < 0LL)
        {
            tmp_u64s.u64 = ((x_value < - EFX_MAXSINT64) ?  0x8000000000000000ULL :  ((Efx_uint64) -x_value));
            res_s32   *= -1L;
        }
        else
        {
            tmp_u64s.u64 = ((Efx_uint64) (x_value));
        }
        
        /* 64 bit  uint division  */
        if (y_value > 0x7FFFFFFFuL)
        {
            /* calculate the interim result */
            tmp_u32 = tmp_u64s.u64s.h;
            res_u64 = ((Efx_uint64) tmp_u32);

            /* calculate the rest */
            tmp_u64s.u64 -= ((Efx_uint64) tmp_u32) * ((Efx_uint64) y_value);

            /* as long as the high Bytes are filled */
            while (tmp_u64s.u64s.h > 0uL)
            {
                /* calculate the interim result */
                tmp_u32 = tmp_u64s.u64s.h;
                res_u64 += ((Efx_uint64) tmp_u32);

                /* calculate the rest */
                tmp_u64s.u64 -= ((Efx_uint64) tmp_u32) * ((Efx_uint64) y_value);
            }
            tmp_u32 = tmp_u64s.u64s.l / y_value;
            res_u64 += ((Efx_uint64) tmp_u32);
        }
        else
        {
            /* divide the high bytes */
            tmp_u32 = tmp_u64s.u64s.h / y_value;

            /* calculate the interim result */
            res_u64 = res_u64 + tmp_u32;

            /* calculate the rest */
            tmp_u64s.u64s.h -= tmp_u32 * y_value;

            if (res_u64 < ((Efx_uint64)EFX_MAXUINT32))
            {
                while (i < 32u)
                {
                    /* go just one bit to the right */
                    res_u64      <<= 1u;
                    tmp_u64s.u64 <<= 1u;

                    /* modulo */
                    tmp_u32  = tmp_u64s.u64s.h / y_value;

                    /*  oddment  */
                    tmp_u64s.u64s.h -= tmp_u32 * y_value;

                    /* new interim result */
                    res_u64  = res_u64 + ((Efx_uint64)tmp_u32);

                    i++;
                }
            }
        }
        
        /* Applying sign of the result */
        res_s64 = ((res_s32 == -1L ) ?  (-((Efx_sint64) res_u64)) : ((Efx_sint64) res_u64));
    }
    return(res_s64);
}


/**
 **********************************************************************************************************************
 * Efx_Div_u64u32_u32
 *
 * \brief Efx_uint64 uint32 division with uint32 saturation and check on divide by zero.
 *
 * Divide an unsigned 64-bit variable by a unsigned 32-bit variable and return the result as unsigned 32-bit varaible.
 * The result is limited to EFX_MAXUINT32 (EFX_MINUINT32) to prevent overflow (underflow).
 * Note, this function is used in all other 64bit divisor variants.
 *
 * \param   Efx_uint64   x_value               Operand 1, unsigned 64-bit variable
 * \param   sint32       y_value               Operand 2, unsigned 32-bit variable
 * \return  uint32       (x_value / y_value)   Result,  unsigned 32-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Div_u64u32_u32_Inl(Efx_uint64 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements. This code will be reworked at
                                  a later moment. */
    Efx_uint64u tmp_u64s;
    Efx_uint64  res_u64 = 0;
    uint32      tmp_u32;
    uint8_least i = 0;

    /* create union */
    tmp_u64s.u64 = x_value;


    /* avoid zero divisor  */
    if(y_value == 0uL)
    {
        /* limitation of result in case of a zero divisor */
        res_u64 = EFX_MAXUINT32;
    }
    else if (y_value > 0x7FFFFFFFuL)
    {
        /* calculate the interim result */
        tmp_u32 = tmp_u64s.u64s.h;
        res_u64 = ((Efx_uint64) tmp_u32);

        /* calculate the rest */
        tmp_u64s.u64 -= ((Efx_uint64) tmp_u32) * ((Efx_uint64) y_value);

        /* as long as the high Bytes are filled */
        while (tmp_u64s.u64s.h > 0uL)
        {
            /* calculate the interim result */
            tmp_u32 = tmp_u64s.u64s.h;
            res_u64 += ((Efx_uint64) tmp_u32);

            /* calculate the rest */
            tmp_u64s.u64 -= ((Efx_uint64) tmp_u32) * ((Efx_uint64) y_value);
        }
        tmp_u32 = tmp_u64s.u64s.l / y_value;
        res_u64 += ((Efx_uint64) tmp_u32);

        /* limitation  */
        res_u64 = ((res_u64 > ((Efx_uint64)EFX_MAXUINT32)) ? ((Efx_uint64)EFX_MAXUINT32) : res_u64);
    }
    else
    {
        /* divide the high bytes */
        tmp_u32 = tmp_u64s.u64s.h / y_value;

        /* calculate the interim result */
        res_u64 = res_u64 + tmp_u32;

        /* calculate the rest */
        tmp_u64s.u64s.h -= tmp_u32 * y_value;

        if (res_u64 < ((Efx_uint64)EFX_MAXUINT32))
        {
            while (i < 32u)
            {
                /* go just one bit to the right */
                res_u64      <<= 1u;
                tmp_u64s.u64 <<= 1u;

                /* modulo */
                tmp_u32  = tmp_u64s.u64s.h / y_value;

                /*  oddment  */
                tmp_u64s.u64s.h -= tmp_u32 * y_value;

                /* new interim result */
                res_u64  = res_u64 + ((Efx_uint64)tmp_u32);

                /* limit your further efforts in case of maximum value */
                if (res_u64 >= ((Efx_uint64)EFX_MAXUINT32))
                {
                    i = 32;
                }
                i++;
            }
        }
        /* limitation  */
        res_u64 = ((res_u64 > ((Efx_uint64)EFX_MAXUINT32)) ? ((Efx_uint64)EFX_MAXUINT32) : res_u64);
    }

    return((uint32) res_u64);
}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.5.0.0; 1     07.01.2013 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Extended Fixed Point Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Efx_Div_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_DIV_INL_H */
#endif
