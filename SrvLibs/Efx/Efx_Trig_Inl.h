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
 * $Name______:Efx_Trig_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef EFX_TRIG_INL_H
#define EFX_TRIG_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * Efx_Prv_Hypot_u16u16_u16_Inl
 * Efx_Prv_Hypot_u32u32_u32_Inl
 * Efx_Prv_Hypot_u8u8_u8_Inl
 *
 * Internal services:
 * Efx_Prv_RightShift_s64u8_s64_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 Efx_Prv_Hypot_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint32 Efx_Prv_Hypot_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 Efx_Prv_Hypot_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

extern void Efx_Prv_SinCos_s16(sint16 x_value, sint16* sin_s16, sint16* cos_s16);
extern void Efx_Prv_SinCos_s32(sint32 x_value, sint32* sin_s32, sint32* cos_s32);

/* Internal services */
LOCAL_INLINE Efx_sint64 Efx_Prv_RightShift_s64u8_s64_Inl(Efx_sint64 X_s64, uint8 Shift_u8);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */


/**
 ***********************************************************************************************************************
 * Efx_Prv_Hypot_u16u16_u16_Inl
 *
 * \brief This service computes the length of a vector :
 *           Result = sqrt(x_value * x_value/2 + y_value * y_value/2)
 *
 * \param    uint16  x_value    First input argument, whose physical range is [0, 1] and resolution : 1/2^16
 * \param    uint16  y_value    Second Input argument, whose physical range is [0, 1] and resolution : 1/2^16
 * \return   uint16             Result of calculation, whose physical range is [0, sqrt(2)] and 
                                resolution : sqrt(2)/2^16
 ***********************************************************************************************************************
 */ 
LOCAL_INLINE uint16 Efx_Prv_Hypot_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    uint32 tmp_u32;
    uint16 res_u16;
    uint16 mask_u16;
    uint16 tmp_u16;
    uint8 i_u8;
    
    /* (x_value^2 / 2) + (y_value^2 / 2) */
    tmp_u32 = (((uint32)x_value * (uint32)x_value) >> 1u) + (((uint32)y_value * (uint32)y_value) >> 1u);
    
    /* If a value is odd then its square will always be odd. So if either of the input value 
       or both is an odd number, then division of (x_value^2 / 2) + (y_value^2 / 2) will be 
       either 0.5 or 1 less than the ((x_value^2 y_value^2) / 2) respectively. This is 
       compensated by adding 1 to (x_value^2 / 2) + (y_value^2 / 2) */
    tmp_u32 = tmp_u32 + ((uint32)(x_value | y_value) & 0x01UL);
    
    /* Initialisation */
    res_u16   = 0x0000U;
    mask_u16  = 0x8000U;
    
    /* Square root of (x_value^2 / 2) + (y_value^2 / 2) */
    for (i_u8 = 0; i_u8 < 16u; i_u8++)
    {
        tmp_u16 = (res_u16 | mask_u16);

        if((((uint32) tmp_u16) * ((uint32) tmp_u16)) <= tmp_u32)
        {
             res_u16 = tmp_u16;
        }
        
        mask_u16 >>= 1u;
    }
    
    /* Rounded off mechanism */
    if(res_u16 < EFX_MAXUINT16_U)
    {
        tmp_u16 = res_u16 + 1u;

        if (((((uint32)tmp_u16) * ((uint32)tmp_u16)) - tmp_u32) <
           (tmp_u32 - (((uint32)res_u16) * ((uint32)res_u16))))
        {
            res_u16 = tmp_u16;
        }
    }
    
    return (res_u16);
}


/**
 ***********************************************************************************************************************
 * Efx_Prv_Hypot_u32u32_u32_Inl
 *
 * \brief This service computes the length of a vector :
 *           Result = sqrt(x_value * x_value/2 + y_value * y_value/2)
 *
 * \param    uint32  x_value    First input argument, whose physical range is [0, 1] and resolution : 1/2^32
 * \param    uint32  y_value    Second Input argument, whose physical range is [0, 1] and resolution : 1/2^32
 * \return   uint32             Result of calculation, whose physical range is [0, sqrt(2)] and 
                                resolution : sqrt(2)/2^32
 ***********************************************************************************************************************
 */ 
LOCAL_INLINE uint32 Efx_Prv_Hypot_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    Efx_uint64 tmp_u64;
    uint32 res_u32;
    uint32 mask_u32;
    uint32 tmp_u32;
    uint8 i_u8;
    
    /* (x_value^2 / 2) + (y_value^2 / 2) */
    tmp_u64 = (((Efx_uint64)x_value * (Efx_uint64)x_value) >> 1u) + (((Efx_uint64)y_value * (Efx_uint64)y_value) >> 1u);
    
    /* If a value is odd then its square will always be odd. So if either of the input value 
       or both is an odd number, then division of (x_value^2 / 2) + (y_value^2 / 2) will be 
       either 0.5 or 1 less than the ((x_value^2 y_value^2) / 2) respectively. This is 
       compensated by adding 1 to (x_value^2 / 2) + (y_value^2 / 2) */
    tmp_u64 = tmp_u64 + (Efx_uint64)((x_value | y_value) & 0x01UL);
    
    /* Initialisation */
    res_u32   = 0x00000000UL;
    mask_u32  = 0x80000000UL;
    
    /* Square root of (x_value^2 / 2) + (y_value^2 / 2) */
    for (i_u8 = 0; i_u8 < 32u; i_u8++)
    {
        tmp_u32 = (res_u32 | mask_u32);

        if((((Efx_uint64) tmp_u32) * ((Efx_uint64) tmp_u32)) <= tmp_u64)
        {
             res_u32 = tmp_u32;
        }
        
        mask_u32 >>= 1u;
    }
    
    if (res_u32 < EFX_MAXUINT32)
    {
        tmp_u32 = res_u32 + 1uL;

        if(((((Efx_uint64) tmp_u32) * ((Efx_uint64) tmp_u32)) - tmp_u64) <
          (tmp_u64 - (((Efx_uint64) res_u32) * ((Efx_uint64) res_u32))))
        {
            res_u32 = tmp_u32;
        }
    }
    
    return (res_u32);
}


/**
 ***********************************************************************************************************************
 * Efx_Prv_Hypot_u8u8_u8_Inl
 *
 * \brief This service computes the length of a vector :
 *           Result = sqrt(x_value * x_value/2 + y_value * y_value/2)
 *
 * \param    uint8  x_value    First input argument, whose physical range is [0, 1] and resolution : 1/2^8
 * \param    uint8  y_value    Second Input argument, whose physical range is [0, 1] and resolution : 1/2^8
 * \return   uint8             Result of calculation, whose physical range is [0, sqrt(2)] and 
                                resolution : sqrt(2)/2^8
 ***********************************************************************************************************************
 */ 
LOCAL_INLINE uint8 Efx_Prv_Hypot_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    uint16 tmp_u16;
    uint8 res_u8;
    uint8 mask_u8;
    uint8 tmp_u8;
    uint8 i_u8;
    
    /* (x_value^2 / 2) + (y_value^2 / 2) */
    tmp_u16 = (((uint16)x_value * (uint16)x_value) >> 1u) + (((uint16)y_value * (uint16)y_value) >> 1u);
    
    /* If a value is odd then its square will always be odd. So if either of the input value 
       or both is an odd number, then division of (x_value^2 / 2) + (y_value^2 / 2) will be 
       either 0.5 or 1 less than the ((x_value^2 y_value^2) / 2) respectively. This is 
       compensated by adding 1 to (x_value^2 / 2) + (y_value^2 / 2) */
    tmp_u16 = tmp_u16 + ((uint16)(x_value | y_value) & 0x01U);
    
    /* Initialisation */
    res_u8    = 0x00U;
    mask_u8   = 0x80U;
    
    /* Square root of (x_value^2 / 2) + (y_value^2 / 2) */
    for (i_u8 = 0; i_u8 < 8u; i_u8++)
    {
        tmp_u8 = (res_u8 | mask_u8);

        if((((uint16) tmp_u8) * ((uint16) tmp_u8)) <= tmp_u16)
        {
             res_u8 = tmp_u8;
        }
        
        mask_u8 >>= 1u;
    }
    
    /* Rounded off mechanism */
    if (res_u8 < EFX_MAXUINT8_U)
    {
        tmp_u8 = res_u8 + 1u;

        if (((((uint16)tmp_u8) * ((uint16)tmp_u8)) - tmp_u16) <
           (tmp_u16 - (((uint16)res_u8) * ((uint16)res_u8))))
        {
            res_u8 = tmp_u8;
        }
    }
    
    return (res_u8);
}

/*
 **********************************************************************************************************************
 * Efx_Prv_RightShift_s64u8_s64 !This service is only internally used!
 *
 * \brief 
 * Right Shift a signed 64-bit variable by an unsigned 8-bit variable and return the result as signed 64-bit varaible.
 *
 * \param   Efx_sint64     X_s64               Operand 1, signed 64-bit variable
 * \param   uint8          Shift_u8            Operand 2, unsigned 8-bit variable
 * \return  Efx_sint64    (X_s64 >> Shift_u8)  Result,   signed 64-bit variable
 **********************************************************************************************************************
 */
LOCAL_INLINE Efx_sint64 Efx_Prv_RightShift_s64u8_s64_Inl(Efx_sint64 X_s64, uint8 Shift_u8)
{
    Efx_sint64u Res_Temp;
    uint32 tmp_u32;
    
    Res_Temp.s64 = X_s64;
    
    if (Shift_u8 > 31U)
    {
        Shift_u8 = Shift_u8 - 32U;
        Res_Temp.s64s.l = (uint32)Res_Temp.s64s.h;
        
        if(Res_Temp.s64s.h < 0L)
        {
            Res_Temp.s64s.h = -1L;
        }
        else
        {
            Res_Temp.s64s.h = 0L;
        }
    }
    
    if (Shift_u8 > 0U)
    {
        /* Right shifting the 64-bit result (as a combination of two 32-bit words) */
        Res_Temp.s64s.l = (((uint32) Res_Temp.s64s.h << (32UL - Shift_u8)) | (Res_Temp.s64s.l >> Shift_u8));
        
        tmp_u32 = ((uint32) Res_Temp.s64s.h >> (uint32)Shift_u8);
        
        if(Res_Temp.s64s.h < 0L)
        {
            /* Patch in the sign bits */
            tmp_u32 = tmp_u32 | (0xFFFFFFFFUL << (32U - (uint32)Shift_u8));
        }
        
        Res_Temp.s64s.h = (sint32) tmp_u32;
    }
    
    return Res_Temp.s64;
}


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Efx_Trig_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* EFX_TRIG_INL_H */
#endif
