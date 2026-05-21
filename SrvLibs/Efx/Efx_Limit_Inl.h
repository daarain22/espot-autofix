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
 * $Name______:Efx_Limit_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:2$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_LIMIT_INL_H
#define EFX_LIMIT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_Cast_s64_s32_Inl
 * Efx_Prv_Cast_s64_u32_Inl
 * Efx_Prv_Cast_u32_s64_Inl
 * Efx_Prv_Gt_s64s32_u8_Inl
 * Efx_Prv_Gt_s64u32_u8_Inl
 * Efx_Prv_IntervalClosed_s32_u8_Inl
 * Efx_Prv_IntervalClosed_u32_u8_Inl
 * Efx_Prv_IntervalLeftOpen_s32_u8_Inl
 * Efx_Prv_IntervalLeftOpen_u32_u8_Inl
 * Efx_Prv_IntervalOpen_s32_u8_Inl
 * Efx_Prv_IntervalOpen_u32_u8_Inl
 * Efx_Prv_IntervalRightOpen_s32_u8_Inl
 * Efx_Prv_IntervalRightOpen_u32_u8_Inl
 * Efx_Prv_TypeLimiter_s32_s16_Inl
 * Efx_Prv_TypeLimiter_s32_s8_Inl
 * Efx_Prv_TypeLimiter_s32_u16_Inl
 * Efx_Prv_TypeLimiter_s32_u32_Inl
 * Efx_Prv_TypeLimiter_s32_u8_Inl
 * Efx_Prv_TypeLimiter_u32_s16_Inl
 * Efx_Prv_TypeLimiter_u32_s32_Inl
 * Efx_Prv_TypeLimiter_u32_s8_Inl
 * Efx_Prv_TypeLimiter_u32_u16_Inl
 * Efx_Prv_TypeLimiter_u32_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 Efx_Prv_Cast_s64_s32_Inl(Efx_sint64 x_value);
LOCAL_INLINE uint32 Efx_Prv_Cast_s64_u32_Inl(Efx_sint64 x_value);
LOCAL_INLINE Efx_sint64 Efx_Prv_Cast_u32_s64_Inl(uint32 x_value);
LOCAL_INLINE boolean Efx_Prv_Gt_s64s32_u8_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE boolean Efx_Prv_Gt_s64u32_u8_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE boolean Efx_Prv_IntervalClosed_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
LOCAL_INLINE boolean Efx_Prv_IntervalClosed_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
LOCAL_INLINE boolean Efx_Prv_IntervalLeftOpen_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
LOCAL_INLINE boolean Efx_Prv_IntervalLeftOpen_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
LOCAL_INLINE boolean Efx_Prv_IntervalOpen_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
LOCAL_INLINE boolean Efx_Prv_IntervalOpen_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
LOCAL_INLINE boolean Efx_Prv_IntervalRightOpen_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
LOCAL_INLINE boolean Efx_Prv_IntervalRightOpen_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
LOCAL_INLINE sint16 Efx_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val);
LOCAL_INLINE sint8 Efx_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val);
LOCAL_INLINE uint16 Efx_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val);
LOCAL_INLINE uint32 Efx_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val);
LOCAL_INLINE uint8 Efx_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val);
LOCAL_INLINE sint16 Efx_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val);
LOCAL_INLINE sint32 Efx_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val);
LOCAL_INLINE sint8 Efx_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val);
LOCAL_INLINE uint16 Efx_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val);
LOCAL_INLINE uint8 Efx_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/**
 **********************************************************************************************************************
 * Convert Efx_sint64 value into sint32 value.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \return  sint32                            32 bit signed output
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_Cast_s64_s32_Inl(Efx_sint64 x_value)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease.*/
    Efx_sint64u res_s64u;

    /* Assign x_value to 64 bit union and return the lower bytes after typecasting it to sint32. */
    res_s64u.s64 = x_value;

    return ((sint32) res_s64u.s64s.l);
}


/**
 **********************************************************************************************************************
 * Convert Efx_sint64 value into uint32 value.
 *
 * \param   Efx_sint64 x_value                64 bit input parameter
 * \return  uint32                            32 bit unsigned output
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_Cast_s64_u32_Inl(Efx_sint64 x_value)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease.*/
    Efx_sint64u res_s64u;

    /* Assign x_value to 64 bit union and return the lower bytes. */
    res_s64u.s64 = x_value;

    return (res_s64u.s64s.l);
}


/**
 **********************************************************************************************************************
 * Convert uint32 value into Efx_sint64 value.
 *
 * \param   uint32 x_value                32 bit unsigned input parameter
 * \return  Efx_sint64                    64 bit signed output
 *
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_Cast_u32_s64_Inl(uint32 x_value)
{
    return ((Efx_sint64) x_value);
}


/**
 **********************************************************************************************************************
 * Efx_Gt_s64s32_u8
 *
 * \brief Compares x_value and y_value
 *
 * Return value is TRUE if x_value is greater than y_value.
 * Return value is FALSE if x_value is less than or equals y_value.
 *
 * \param  Efx_sint64   x_value        Operand 1, signed   64-bit variable
 * \param  sint32       y_value        Operand 2, signed   32-bit variable
 * \return boolean                     TRUE (if x_value > y_value), FALSE otherwise
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_Gt_s64s32_u8_Inl(Efx_sint64 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease.*/
    Efx_sint64u tmp_s64u;
    sint32 tmp_s32 = 0L;

    tmp_s64u.s64 = x_value;

    /* Higher 32-bits of y_value */
	if(y_value < 0L)
	{
		tmp_s32 = (sint32)0xFFFFFFFFUL;
	}
    /* Compare the highbytes and lowbytes
     - If highbytes of x_value is greater than highbytes of y_value return 1
     - If highbytes of x_value is less than highbytes of y_value return 0
     - If highbytes are equal compare the lowbytes and return 1 if lowbytes of x_value is
     greater than y_value else return 0                                                        */
    return ((boolean) (
            ((tmp_s64u.s64s.h > tmp_s32) || ((tmp_s64u.s64s.h == tmp_s32) && (tmp_s64u.s64s.l > (uint32) y_value)))
              ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_Gt_s64u32_u8
 *
 * \brief Compares x_value and y_value
 *
 * Return value is TRUE if x_value is greater than y_value.
 * Return value is FALSE if x_value is less than or equals y_value.
 *
 * \param  Efx_sint64   x_value        Operand 1, signed   64-bit variable
 * \param  uint32       y_value        Operand 2, unsigned   32-bit variable
 * \return boolean                     TRUE (if x_value > y_value), FALSE otherwise
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_Gt_s64u32_u8_Inl(Efx_sint64 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: A union is used, without usage of union speed will decrease.*/
    Efx_sint64u tmp_s64u;

    tmp_s64u.s64 = x_value;

    /*
     - If highbytes of x_value are greater than 0, return 1
     - If highbytes of x_value are zero, than compare lowbytes of x_value with y_value
     - Otherwise, return 0
     */
    return ((boolean) (
            ((tmp_s64u.s64s.h > 0L) || ((tmp_s64u.s64s.h == 0L) && (tmp_s64u.s64s.l > y_value))) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalClosed_s32_u8
 *
 * \brief Comparator 32bit with left and right border (min <= x => max)
 *
 * Return value is TRUE if input is between or equal min, max.
 * Return value is FALSE if input is greater than min, max.
 *
 * \param  sint32 X_s32        Input value
 * \param  sint32 Limit_cpst   Lower border
 * \param  sint32 Limit_cpst   Higher border
 * \return boolean             TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalClosed_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
{
    return ((boolean)(((InpVal >= MinVal) && (InpVal <= MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalClosed_u32_u8
 *
 * \brief Comparator 32bit with left and right border (min <= x => max)
 *
 * Return value is TRUE if input is between or equal min, max.
 * Return value is FALSE if input is greater than min, max.
 *
 * \param  uint32 Input_Val    Input value
 * \param  uint32 MinVal       Lower border
 * \param  uint32 MaxVal       Higher border
 * \return boolean             TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalClosed_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
{
    return ((boolean)(((InpVal >= MinVal) && (InpVal <= MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalLeftOpen_s32_u8
 *
 * \brief Comparator 32bit with left and right border (min < x >= max)
 *
 * Return value is TRUE if input is bigger than min and smaler or equal max.
 * Return value is FALSE if input is smaler or equal min.
 * Return value is FALSE if input is bigger than max.
 *
 * \param  sint32 X_s32        Input value
 * \param  sint32 Limit_cpst   Lower border
 * \param  sint32 Limit_cpst   Higher border
 * \return boolean             TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalLeftOpen_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
{
    return ((boolean)(((InpVal > MinVal) && (InpVal <= MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalLeftOpen_u32_u8
 *
 * \brief Comparator 32bit with left and right border (min < x >= max)
 *
 * Return value is TRUE if input is bigger than min and smaler or equal max.
 * Return value is FALSE if input is smaler or equal min.
 * Return value is FALSE if input is bigger than max.
 *
 * \param  uint32 Input_Val    Input value
 * \param  uint32 MinVal       Lower border
 * \param  uint32 MaxVal       Higher border
 * \return boolean             TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalLeftOpen_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
{
    return ((boolean)(((InpVal > MinVal) && (InpVal <= MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalOpen_s32_u8
 *
 * \brief Comparator 32bit with left and right border (min < x > max)
 *
 * Return value is TRUE if input is between min, max.
 * Return value is FALSE if input is greater or equal than min, max.
 *
 * \param  sint32 X_s32       Input value
 * \param  sint32 Limit_cpst  Lower border
 * \param  sint32 Limit_cpst  Higher border
 * \return boolean            TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalOpen_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
{
    return ((boolean)(((InpVal > MinVal) && (InpVal < MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalOpen_u32_u8
 *
 * \brief Comparator 32bit with left and right border (min < x > max)
 *
 * Return value is TRUE if input is between min, max.
 * Return value is FALSE if input is greater or equal than min, max.
 *
 * \param  uint32 Input_Val    Input value
 * \param  uint32 MinVal       Lower border
 * \param  uint32 MaxVal       Higher border
 * \return boolean             TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalOpen_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
{
    return ((boolean)( ((InpVal > MinVal) && (InpVal < MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalRightOpen_s32_u8
 *
 * \brief Comparator with left and right border (min <= x > max)
 *
 * Return value is TRUE if input is bigger or equal min and smaler than max.
 * Return value is FALSE if input is smaler than min.
 * Return value is FALSE if input is bigger or equal max.
 *
 * \param  sint32 X_s32        Input value
 * \param  sint32 Limit_cpst   Lower border
 * \param  sint32 Limit_cpst   Higher border
 * \return boolean             TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalRightOpen_s32_u8_Inl(sint32 MinVal, sint32 InpVal, sint32 MaxVal)
{
    return ((boolean)(((InpVal >= MinVal) && (InpVal < MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_IntervalRightOpen_u32_u8
 *
 * \brief Comparator with left and right border (min <= x > max)
 *
 * Return value is TRUE if input is bigger or equal min and smaler than max.
 * Return value is FALSE if input is smaler than min.
 * Return value is FALSE if input is bigger or equal max.
 *
 * \param  uint32 Input_Val     Input value
 * \param  uint32 MinVal        Lower border
 * \param  uint32 MaxVal        Higher border
 * \return boolean              TRUE or FALSE depending on inpup value.
 **********************************************************************************************************************
 */
LOCAL_INLINE boolean Efx_Prv_IntervalRightOpen_u32_u8_Inl(uint32 MinVal, uint32 InpVal, uint32 MaxVal)
{
    return ((boolean)(((InpVal >= MinVal) && (InpVal < MaxVal)) ? (TRUE) : (FALSE)));
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_s32_s16
 *
 * \brief Limitation of a sint32 value to sint16.
 *
 * The input variable is limited thus the return value is between EFX_MINSINT16 and EFX_MAXSINT16.
 *
 * \param    sint32  X_s32   Value to be limited
 * \return   sint16          The value of X_s32 limited to sint16 range
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val)
{
    return ( (sint16) ( (Input_Val <= (sint32) EFX_MINSINT16) ? (EFX_MINSINT16) : (
                        (Input_Val >= (sint32) EFX_MAXSINT16) ? (EFX_MAXSINT16) : (Input_Val)
                                                                        ) ) );
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_s32_s8
 *
 * \brief Limitation of a sint32 value to sint8.
 *
 * The input variable is limited thus the return value is between EFX_MINSINT8 and EFX_MAXSINT8.
 *
 * \param   sint32 X_s32   Value to be limited
 * \return  sint8          The value of X_s32 limited to sint8 range
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val)
{
    return ( (sint8) ( (Input_Val <= (sint32) EFX_MINSINT8) ? (EFX_MINSINT8) : (
                       (Input_Val >= (sint32) EFX_MAXSINT8) ? (EFX_MAXSINT8) : (Input_Val)
                                                                    ) ) );
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_s32_u16
 *
 * \brief Limitation of a sint32 value to uint16.
 *
 * The input variable is limited thus the return value is between EFX_MINUINT16 and EFX_MAXUINT16.
 *
 * \param    sint32 X_s32   Value to be limited
 * \return   uint16         The value of X_s32 limited to uint16 range
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Efx_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val)
{
    return ( ( (Input_Val <= (sint32) EFX_MINUINT16) ? (EFX_MINUINT16_U) : (
                        (Input_Val >= (sint32) EFX_MAXUINT16) ? (EFX_MAXUINT16_U) :(uint16)(Input_Val)
                                                                        ) ) );
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_s32_u32
 *
 * \brief Limitation of a sint32 value to uint32.
 *
 * The input variable is limited thus the return value is not smaller than EFX_MINUINT32.
 *
 * \param    sint32  X_s32   Value to be limited
 * \return   uint32          The limited value of X_s32
 **********************************************************************************************************************
 */
LOCAL_INLINE uint32 Efx_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val)
{
    return ( (Input_Val <= (sint32) EFX_MINUINT32) ? (EFX_MINUINT32) : ((uint32)Input_Val));
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_s32_u8
 *
 * \brief Limitation of a sint32 value to uint8.
 *
 * The input variable is limited thus the return value is between EFX_MINUINT8 and EFX_MAXUINT8.
 *
 * \param   sint32  X_s32   Value to be limited
 * \return  uint8           The value of X_s32 limited to uint8 range
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Efx_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val)
{
    return ( ( (Input_Val <= (sint32) EFX_MINUINT8) ? (EFX_MINUINT8_U) : (
                       (Input_Val >= (sint32) EFX_MAXUINT8) ? (EFX_MAXUINT8_U) : (uint8)(Input_Val)
                                                                    ) ) );
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_u32_s16
 *
 * \brief Limitation of a uint32 value to sint16.
 *
 * The input variable is limited thus the return value is not greater than EFX_MAXSINT16.
 *
 * \param   uint32  Input_Val   Value to be limited
 * \return  sint16              The value of Input_Val limited to sint16 range
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 Efx_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val)
{
    return ((Input_Val >= (uint32) EFX_MAXSINT16) ? (EFX_MAXSINT16) : (sint16)(Input_Val));
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_u32_s32
 *
 * \brief Limitation of a uint32 value to sint32.
 *
 * The input variable is limited thus the return value is not greater than EFX_MAXSINT32.
 *
 * \param    uint32   Input_Val   Value to be limited
 * \return   sint32               The value of Input_Val limited to sint32 range
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 Efx_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val)
{
    return ((Input_Val >= (uint32) EFX_MAXSINT32) ? (EFX_MAXSINT32) : (sint32)(Input_Val));
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_u32_s8
 *
 * \brief Limitation of a uint32 value to sint8.
 *
 * The input variable is limited thus the return value is not greater than EFX_MAXSINT8.
 *
 * \param    uint32 Input_Val   Value to be limited
 * \return   sint8              The value of Input_Val limited to sint8 range
 **********************************************************************************************************************
 */
LOCAL_INLINE sint8 Efx_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val)
{
    return ((sint8)( (Input_Val >= (uint32) EFX_MAXSINT8) ? (EFX_MAXSINT8) : (Input_Val)));
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_u32_u16
 *
 * \brief Limitation of a uint32 value to uint16.
 *
 * The input variable is limited thus the return value is not greater than EFX_MAXUINT16.
 *
 * \param    uint32  Input_Val   Value to be limited
 * \return   uint16             The value of Input_Val limited to uint16 range
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 Efx_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val)
{
    return ((uint16)((Input_Val >= (uint32) EFX_MAXUINT16) ? (EFX_MAXUINT16_U) : (Input_Val)));
}


/**
 **********************************************************************************************************************
 * Efx_TypeLimiter_u32_u8
 *
 * \brief Limitation of a uint32 value to uint8.
 *
 * The input variable is limited thus the return value is not greater than EFX_MAXUINT8.
 *
 * \param    uint32 Input_Val   Value to be limited
 * \return   uint8              The value of Input_Val limited to uint8 range
 **********************************************************************************************************************
 */
LOCAL_INLINE uint8 Efx_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val)
{
    return ((uint8)((Input_Val >= (uint32) EFX_MAXUINT8) ? (EFX_MAXUINT8_U) : (Input_Val)));
}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 2     27.07.2015 NDI1COB
 *   updated for MISRA 2012 warnings
 * 
 * AR40.10.0.0; 1     27.07.2015 NDI1COB
 *   updated for Misra 2012 warnings
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.7.0.0; 0     10.01.2014 MRE1COB
 *   AR412 DeltaChanges in Efx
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
 * End of header file: $Name______:Efx_Limit_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_LIMIT_INL_H */
#endif
