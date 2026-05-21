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
 * $Namespace_:\Comp\rba_MfxMPCCut2$
 * $Class_____:H$
 * $Name______:rba_MfxMPCCut2_Mul_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:1$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCUT2_MUL_INL_H
#define RBA_MFXMPCCUT2_MUL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCut2_Prv_Mul_s16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Mul_s16s16_s8_Inl
 * rba_MfxMPCCut2_Prv_Mul_s16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Mul_s16s16_u8_Inl
 * rba_MfxMPCCut2_Prv_Mul_s16u16_s16_Inl
 * rba_MfxMPCCut2_Prv_Mul_s16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Mul_s32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Mul_s32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Mul_s32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Mul_s32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Mul_s32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Mul_s32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Mul_s32u16_s32_Inl
 * rba_MfxMPCCut2_Prv_Mul_s8s8_s8_Inl
 * rba_MfxMPCCut2_Prv_Mul_s8s8_u8_Inl
 * rba_MfxMPCCut2_Prv_Mul_s8u8_s8_Inl
 * rba_MfxMPCCut2_Prv_Mul_s8u8_u8_Inl
 * rba_MfxMPCCut2_Prv_Mul_u16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32u16_u32_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32u32_s16_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32u32_s32_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32u32_s8_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_Mul_u32u32_u8_Inl
 * rba_MfxMPCCut2_Prv_Mul_u8u8_u8_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s16s16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s16s16u16_s16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s16u16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s16u16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s16u16u16_s16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s16u16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s32s32s16_s16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_u16u16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_u32u32u16_u16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_s16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_s8_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_u16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_u8_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s32_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s8_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_u16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_u8_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s32_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s8_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_u16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_u8_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_s16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_s8_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_u16_Inl
 * rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_s16u16_u16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_s32u16_s32_Inl(sint32 x_value, uint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s8u8_u8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_u32u16_u32_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_u8u8_u8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16s16s16_s16_Inl(sint16 x_value, sint16 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16s16u16_s16_Inl(sint16 x_value, sint16 y_value, uint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16s16_s16_Inl(sint16 x_value, uint16 y_value, sint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16s16_u16_Inl(sint16 x_value, uint16 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16u16_s16_Inl(sint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16u16_u16_Inl(sint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s32s32s16_s16_Inl(sint32 x_value, sint32 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s32_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_u16_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_u16u16u16_u16_Inl(uint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_u32u32u16_u16_Inl(uint32 x_value, uint32 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u16_Inl(uint32 x_value, uint32 y_value, uint32 z_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u32_Inl(uint32 x_value, uint32 y_value, uint32 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_s16_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_s8_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_u16_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_u8_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s16_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s32_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s8_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_u16_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_u8_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s16_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s32_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s8_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_u16_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_u8_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_s16_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_s8_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_u16_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_u8_Inl(uint32 x_value, uint32 y_value, uint8 shift);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{

    #ifdef __PPC_SAT__
    
        return __builtin_vle_mul_sat_sint16(x_value, y_value);
        
    #else
    
        sint32 res_s32;
        asm volatile("  mulhss      %[r], %[x], %[y]    # multiplication saturated to sint16 range  \n\
                    ": [r]"=b"(res_s32) : [x] "b" ((sint32)x_value), [y] "b" ((sint32)y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_s16u16_u16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{

    #ifdef __PPC_SAT__
    
        return __builtin_vle_sat_sint16_signed(__builtin_vle_mul_sat_sint32(x_value, y_value));
        
    #else
    
        sint32 res_s32;
        asm volatile("  mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range  \n\
                        satshs      %[r], %[r]          # sint16 saturation                         \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
   
    #ifdef __PPC_SAT__
    
        return __builtin_vle_mul_sat_sint32(x_value, y_value);
        
    #else
        sint32 res_s32;
        asm volatile("  mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range  \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer");
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{

    #ifdef __PPC_SAT__
    
        return __builtin_vle_sat_sint8_signed(__builtin_vle_mul_sat_sint32(x_value, y_value));
        
    #else
    
        sint32 res_s32;
        asm volatile("  mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range  \n\
                        satsbs      %[r], %[r]          # sint8 saturation                          \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
                     
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint16_signed(__builtin_vle_mul_sat_sint32(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range  \n\
                        satuhs      %[r], %[r]          # uint16 saturation                         \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  xor.        %[r], %[x], %[y]    # xor inputs to obtain sign of result       \n\
                    li          %[r], 0             # load r with zero                          \n\
                    blt         L1F_%=              # exit if r < 0                             \n\
                    absuw       %[x],%[x]           # absolute value of x                       \n\
                    absuw       %[y],%[y]           # absolute value of y                       \n\
                    mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
            L1F_%=:                                                                             \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) 
                   : : "xer" );  
                   
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint8_signed(__builtin_vle_mul_sat_sint32(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range  \n\
                        satubs      %[r], %[r]          # uint8 saturation                          \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_s32u16_s32_Inl(sint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_s32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_s8u8_u8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_mul_sat_uint16(x_value, y_value);
    #else
        uint32 res_u32;
        
        asm volatile("  mulhus      %[r], %[x], %[y]    # multiplication saturated to uint16 range  \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  srwi        %[t], %[y], 31      # extract sign bit                                  \n\
                    li          %[r], 0x7fff        # load maxsint16                                    \n\
                    cmplw       cr0, %[x], %[r]     # check range of x                                  \n\
                    add         %[r], %[r], %[t]    # saturation based on sign                          \n\
                    bgt         L1F_%=              # branch since x > MAX                              \n\
                    mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range          \n\
                    satshs      %[r], %[r]          # sint16 saturation                                 \n\
            L1F_%=:                                                                                     \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value) 
                  : "cc", "xer" );
                     
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  srwi        %[t], %[y], 31      # extract sign bit                                  \n\
                    lis         %[r], 0x7fff        # load maxsint32                                    \n\
                    ori         %[r], %[r], 0xffff  # load maxsint32                                    \n\
                    cmplw       cr0, %[x], %[r]     # check range of x                                  \n\
                    add         %[r], %[r], %[t]    # saturation based on sign                          \n\
                    bgt         L1F_%=              # branch since y > 0                                \n\
                    mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range          \n\
            L1F_%=:                                                                                     \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value) 
                  : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    
    asm volatile("  srwi        %[t], %[y], 31      # extract sign bit                                  \n\
                    li          %[r], 0x7f          # load maxsint8                                     \n\
                    cmplw       cr0, %[x], %[r]     # check range of x                                  \n\
                    add         %[r], %[r], %[t]    # saturation based on sign                          \n\
                    bgt         L1F_%=              # branch since x > MAX                              \n\
                    mulwss      %[r], %[x], %[y]    # multiplication saturated to sint32 range          \n\
                    satsbs      %[r], %[r]          # sint8 saturation                                  \n\
            L1F_%=:                                                                                     \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value) 
                  : "cc", "xer" );                               
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  li          %[r], 0x0           # load minuint32                            \n\
                    cmpwi       %[y], 0             # check  y <= 0                             \n\
                    ble         L1F_%=              # exit since underflow                      \n\
                    mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
            L1F_%=:                                 #                                           \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    #ifdef __PPC_SAT__ 
     
        return __builtin_vle_sat_uint16_unsigned(res_u32);
    #else
        asm volatile(" satuhu      %[r], %[r]          # uint16 saturation                         \n\
                     ": [r]"+b"(res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r], 0x0           # load minuint32                            \n\
                    cmpwi       %[y], 0             # check  y <= 0                             \n\
                    ble         L1F_%=              # exit since underflow                      \n\
                    mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
            L1F_%=:                                 #                                           \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r], 0x0           # load minuint32                            \n\
                    cmpwi       %[y], 0             # check  y <= 0                             \n\
                    ble         L1F_%=              # exit since underflow                      \n\
                    mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
            L1F_%=:                                 #                                           \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_uint8_unsigned(res_u32);
    #else
        asm volatile("  satubu      %[r], %[r]          # uint8 saturation                          \n\
                     ": [r]"+b"(res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_u32u16_u32_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_u32u32_u32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Mul_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_unsigned(__builtin_vle_mul_sat_uint32(x_value, y_value));
    #else
        sint32 res_s32;
        
        asm volatile("  mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
                        satshu      %[r], %[r]          # sint16 saturation                         \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Mul_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint32_unsigned(__builtin_vle_mul_sat_uint32(x_value, y_value));
    #else
        sint32 res_s32;
        
        asm volatile("  mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
                        satswu      %[r], %[r]          # sint32 saturation                         \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Mul_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint8_unsigned(__builtin_vle_mul_sat_uint32(x_value, y_value));
    #else
        sint32 res_s32;
        
        asm volatile("  mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
                        satsbu      %[r], %[r]          # sint8 saturation                          \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Mul_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint16_unsigned(__builtin_vle_mul_sat_uint32(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
                        satuhu      %[r], %[r]          # uint16 saturation                         \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Mul_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_mul_sat_uint32(x_value, y_value);
    #else
        uint32 res_u32;
        
        asm volatile("  mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint8_unsigned(__builtin_vle_mul_sat_uint32(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  mulwus      %[r], %[x], %[y]    # multiplication saturated to uint32 range  \n\
                        satubu      %[r], %[r]          # uint8 saturation                          \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Mul_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Mul_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16s16s16_s16_Inl(sint16 x_value, sint16 y_value, sint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16s16u16_s16_Inl(sint16 x_value, sint16 y_value, uint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl(x_value, y_value, (sint32) z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16s16_s16_Inl(sint16 x_value, uint16 y_value, sint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl(x_value, (sint32) y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16s16_u16_Inl(sint16 x_value, uint16 y_value, sint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_u16_Inl(x_value, (sint32) y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16u16_s16_Inl(sint16 x_value, uint16 y_value, uint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl(x_value, (sint32) y_value, (sint32) z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_s16u16u16_u16_Inl(sint16 x_value, uint16 y_value, uint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_u16_Inl(x_value, (sint32) y_value, (sint32) z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s32s32s16_s16_Inl(sint32 x_value, sint32 y_value, sint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s16_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    sint32 res_s32;
    sint32 tmp_s32;
    
    asm volatile("  mulhw       %[res], %[x], %[y]  # compute high word of  multiplication              \n\
                    mullw       %[t], %[x], %[y]    # compute low word of  multiplication               \n\
                ": [res] "=&b"(res_s32), [t] "=b" (tmp_s32) : [x] "b" (x_value), [y] "b" (y_value) : );
             
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_sint16_signed(__builtin_vle_div_sat_sint64(res_s32, tmp_s32, z_value));
    #else
        asm volatile("  divdwo      %[res], %[t], %[z]  # signed 64 bit saturated division                  \n\
                        satshs      %[res], %[res]      # sint16 saturation                                 \n\
                    ":  [res] "+b"(res_s32) : [t] "b" (tmp_s32), [z] "b" (z_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_s32_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    sint32 res_s32;
    sint32 tmp_s32;

    asm volatile("  mulhw       %[res], %[x], %[y]  # compute high word of  multiplication              \n\
                    mullw       %[t], %[x], %[y]    # compute low word of  multiplication               \n\
                ": [res] "=&b"(res_s32), [t] "=b" (tmp_s32) : [x] "b" (x_value), [y] "b" (y_value) : );
    
    #ifdef __PPC_SAT__
        return  __builtin_vle_div_sat_sint64(res_s32, tmp_s32, z_value);
    #else
        asm volatile("  divdwo      %[res], %[t], %[z]  # signed 64 bit saturated division                  \n\
                    ":  [res] "+b"(res_s32) : [t] "b" (tmp_s32), [z] "b" (z_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);    
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_s32s32s32_u16_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    uint32 res_u32;
    sint32 tmp_s32;

    asm volatile("  mulhw       %[res], %[x], %[y]  # compute high word of  multiplication              \n\
                    mullw       %[t], %[x], %[y]    # compute low word of  multiplication               \n\
                 ": [res] "=&b"(res_u32), [t] "=b" (tmp_s32) : [x] "b" (x_value), [y] "b" (y_value) : );

    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_uint16_signed(__builtin_vle_div_sat_sint64(res_u32, tmp_s32, z_value));
    #else
        asm volatile("  divdwo      %[res], %[t], %[z]  # signed 64 bit saturated division                  \n\
                        satuhs      %[res], %[res]      # uint16 saturation                                 \n\
                    ":  [res] "+b"(res_u32) : [t] "b" (tmp_s32), [z] "b" (z_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_u16u16u16_u16_Inl(uint16 x_value, uint16 y_value, uint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_u32u32u16_u16_Inl(uint32 x_value, uint32 y_value, uint16 z_value)
{
    return (rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u16_Inl(uint32 x_value, uint32 y_value, uint32 z_value)
{
    uint32 res_u32;
    uint32 tmp_u32;

    asm volatile("  mulhwu      %[res], %[x], %[y]  # compute high word of unsigned multiplication      \n\
                    mullw       %[t], %[x], %[y]    # compute low word of  multiplication               \n\
                 ": [res] "=&b"(res_u32), [t] "=b" (tmp_u32) : [x] "b" (x_value), [y] "b" (y_value) : );
                 
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_uint16_unsigned(__builtin_vle_div_sat_uint64(res_u32, tmp_u32, z_value));
    #else
        asm volatile("  divdwuo     %[res], %[t], %[z]  # unsigned 64 bit saturated division                \n\
                        satuhu      %[res], %[res]      # uint16 saturation                                 \n\
                    ":  [res] "+b"(res_u32) : [t] "b" (tmp_u32), [z] "b" (z_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_MulDiv_u32u32u32_u32_Inl(uint32 x_value, uint32 y_value, uint32 z_value)
{
    uint32 res_u32;
    uint32 tmp_u32;

    asm volatile("  mulhwu      %[res], %[x], %[y]  # compute high word of unsigned multiplication      \n\
                    mullw       %[t], %[x], %[y]    # compute low word of  multiplication               \n\
                 ": [res] "=&b"(res_u32), [t] "=b" (tmp_u32) : [x] "b" (x_value), [y] "b" (y_value) : );
    
    #ifdef __PPC_SAT__
        return  __builtin_vle_div_sat_uint64(res_u32, tmp_u32, z_value);
    #else
        asm volatile("  divdwuo     %[res], %[t], %[z]  # unsigned 64 bit saturated division                \n\
                 ": [res] "+b"(res_u32) : [t] "b" (tmp_u32), [z] "b" (z_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_s16_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  extsh       %[t], %[x]              # extend sign bit to make sint32    \n\
                    extsh       %[r], %[y]              # extend sign bit to make sint32    \n\
                    mullw       %[r], %[r], %[t]        # compute r = x * y                 \n\
                    sraw        %[r], %[r], %[s]        # compute r >> s                    \n\
                   ": [r]"=&b"(res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), [s] "b" (shift) : );
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_signed(res_s32);
    #else
        asm volatile("  satshs      %[r], %[r]              # sint16 saturation                 \n\
                       ": [r]"+b"(res_s32) : : "xer");
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_s8_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  extsh       %[t], %[x]              # extend sign bit to make sint32    \n\
                    extsh       %[r], %[y]              # extend sign bit to make sint32    \n\
                    mullw       %[r], %[r], %[t]        # compute r = x * y                 \n\
                    sraw        %[r],%[r],%[s]          # compute r >> s                    \n\
                   ": [r]"=&b"(res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), [s] "b" (shift) : );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_sint8_signed(res_s32);
    #else
        asm volatile("  satsbs      %[r], %[r]              # sint8 saturation                  \n\
                       ": [r]"+b"(res_s32) : : "xer");
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_u16_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 temp_s32;

    asm volatile("  extsh       %[t], %[x]          # extend sign bit to make sint32      \n\
                    extsh       %[r], %[y]          # extend sign bit to make sint32      \n\
                    mullw       %[r], %[t], %[r]    # compute r = x * y                   \n\
                    sraw        %[r],%[r],%[s]      # compute r >> s                      \n\
                   ": [r]"=&b"(res_u32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), [s] "b" (shift) : );
    
    #ifdef __PPC_SAT__
        /* res_u32 holds value in sint32 range and hence it is typecasted  */
        return __builtin_vle_sat_uint16_signed((sint32)res_u32);
    #else
        asm volatile("  satuhs      %[r], %[r]          # uint16 saturation                   \n\
                       ": [r]"+b"(res_u32) : : "xer");
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_s16s16u8_u8_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 temp_s32;
    
    asm volatile("  extsh       %[t], %[x]          # extend sign bit to make sint32      \n\
                    extsh       %[r], %[y]          # extend sign bit to make sint32      \n\
                    mullw       %[r], %[t], %[r]    # compute r = x * y                   \n\
                    sraw        %[r],%[r],%[s]      # compute r >> s                      \n\
                   ": [r]"=&b"(res_u32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), [s] "b" (shift) : );
    #ifdef __PPC_SAT__    
        /* res_u32 holds value in sint32 range and hence it is typecasted  */
        return __builtin_vle_sat_uint8_signed((sint32)res_u32);
    #else
        asm volatile("  satubs      %[r], %[r]          # uint8 saturation                    \n\
                       ": [r]"+b"(res_u32) : : "xer");
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s16_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  mulhw       %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L4F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L2F_%=                  # jump to perform saturation                \n\
            L4F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[l],%[l],%[y]          # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    li          %[t1], 0x00007fff       # load maxsint16 in variable t1             \n\
                    li          %[t2], 0xffff8000       # load minsint16 in variable t2             \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsint16     \n\
                    satshu      %[res], %[l]            # sint16 saturation                         \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint16     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[l], 0            # compare if result is also negative        \n\
                    isellt      %[res], %[l], %[t2]     # take minsint16 or result                  \n\
            L2F_%=:                                     #                                           \n\
                  ": [res]"=&b"(res_s32),  [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=b" (t1_s32), 
                     [t2] "=b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift)
                   : "cc", "xer" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_sint16_signed(res_s32);
    #else
        asm volatile("  satshs      %[res], %[res]          # sint16 saturation                         \n\
                      ": [res]"+b"(res_s32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s32_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  mulhw       %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L4F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L2F_%=                  # exit                                      \n\
            L4F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[l],%[l],%[y]          # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    lis         %[t2], 0x8000           # load minsint32                            \n\
                    not         %[t1], %[t2]            # obtain maxsint32                          \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsini32     \n\
                    satswu      %[res], %[l]            # sint32 saturation                         \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint32     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[l], 0            # compare if result is also negative        \n\
                    isellt      %[res], %[l], %[t2]     # take minsint32 or result                  \n\
            L2F_%=:                                                                                 \n\
                 ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=b" (t1_s32), 
                    [t2] "=b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_s8_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  mulhw       %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L4F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L2F_%=                  # jump to perform saturation                \n\
            L4F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[l],%[l],%[y]          # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    li          %[t1], 0x0000007f       # load maxsint8 in variable t1              \n\
                    li          %[t2], 0xffffff80       # load minsint8 in variable t2              \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsint8      \n\
                    satsbu      %[res], %[l]            # sint8 saturation                          \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint8      \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[l], 0            # compare if result is also negative        \n\
                    isellt      %[res], %[l], %[t2]     # take minsint8 or result                   \n\
            L2F_%=:                                     #                                           \n\
                  ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=b" (t1_s32), 
                     [t2] "=b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc", "xer" );
    #ifdef __PPC_SAT__   
        return __builtin_vle_sat_sint8_signed(res_s32);
    #else
        asm volatile("  satsbs      %[res], %[res]          # sint8 saturation                          \n\
                      ": [res]"+b"(res_s32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_u16_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 hw_s32;
    uint32 lw_u32;

    asm volatile("  li          %[res], 0x0             # set result as zero                        \n\
                    mulhw.      %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    blt         L1F_%=                  # exit if output is negative                \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L2F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    srw         %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L1F_%=                  # jump to perform saturation                \n\
            L2F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    srw.        %[h],%[h],%[s]          # shift the high part right                 \n\
                    li          %[y], 0xffff            # load maxuint16 in variable y              \n\
                    iseleq      %[res], %[res], %[y]    # if h != 0 then overflow                   \n\
            L1F_%=:                                                                                 \n\
                ": [res]"=&b"(res_u32), [l] "=&b" (lw_u32), [h] "=&b" (hw_s32), [x] "+b" (x_value), [y] "+b" (y_value)
                 : [s] "b" (shift) : "cc" );
    #ifdef __PPC_SAT__   
        return __builtin_vle_sat_uint16_unsigned(res_u32);
    #else
        asm volatile("  satuhu      %[res], %[res]          # uint16 saturation                         \n\
                    ": [res]"+b"(res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_s32s32u8_u8_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 hw_s32;
    uint32 lw_u32;

    asm volatile("  li          %[res], 0x0             # set result as zero                        \n\
                    mulhw.      %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    blt         L1F_%=                  # exit if output is negative                \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L2F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    srw         %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L1F_%=                  # jump to perform saturation                \n\
            L2F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    srw.        %[h],%[h],%[s]          # shift the high part right                 \n\
                    li          %[y], 0x00ff            # load maxuint8 in variable y               \n\
                    iseleq      %[res], %[res], %[y]    # if h != 0 then overflow                   \n\
            L1F_%=:                                                                                 \n\
                ": [res]"=&b"(res_u32), [l] "=&b" (lw_u32), [h] "=&b" (hw_s32), [x] "+b" (x_value), [y] "+b" (y_value)
                 : [s] "b" (shift) : "cc" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_uint8_unsigned(res_u32);
    #else
        asm volatile("  satubu      %[res], %[res]          # uint8 saturation                          \n\
                    ": [res]"+b"(res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s16_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  absuw       %[t1], %[y]             # absolute value of y                       \n\
                    mulhwu      %[h], %[x], %[t1]       # compute high word of multiplication       \n\
                    mullw       %[l], %[x], %[t1]       # compute low word of multiplication        \n\
                    cmpwi       cr0, %[y], 0            # compare if result is also negative        \n\
                    bge         L4F_%=                  # branch if y >= 0 else negate result       \n\
                    subfic      %[l],%[l], 0            # 2s complement of low word                 \n\
                    subfze      %[h], %[h]              # 2s complement of high word                \n\
            L4F_%=: cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L5F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L2F_%=                  # jump to perform saturation                \n\
            L5F_%=: srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    li          %[t1], 0x7fff           # load high part of maxsint32: 0x7fff       \n\
                    li          %[t2], 0xffff8000       # load high part of maxsint32: 0x7fff       \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsini32     \n\
                    satshu      %[res], %[res]          # sint16 saturation                         \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint32     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint32 or result                  \n\
            L2F_%=:                                                                                 \n\
                 ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=&b" (t1_s32), 
                    [t2] "=b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc", "xer" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_sint16_signed(res_s32);
    #else
        asm volatile("  satshs      %[res], %[res]          # sint16 saturation                         \n\
                     ": [res]"+b"(res_s32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s32_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  absuw       %[t1], %[y]             # absolute value of y                       \n\
                    mulhwu      %[h], %[x], %[t1]       # compute high word of multiplication       \n\
                    mullw       %[l], %[x], %[t1]       # compute low word of multiplication        \n\
                    cmpwi       cr0, %[y], 0            # compare if result is also negative        \n\
                    bge         L4F_%=                  # branch if y >= 0 else negate result       \n\
                    subfic      %[l],%[l], 0            # 2s complement of low word                 \n\
                    subfze      %[h], %[h]              # 2s complement of high word                \n\
            L4F_%=: cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L5F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L2F_%=                  # exit                                      \n\
            L5F_%=: srw        %[l],%[l],%[s]           # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    lis         %[t2], 0x8000           # load minsint32                            \n\
                    not         %[t1], %[t2]            # load maxsint32                            \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsini32     \n\
                    satswu      %[res], %[res]          # sint32 saturation                         \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint32     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint32 or result                  \n\
            L2F_%=:                                                                                 \n\
                 ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=&b" (t1_s32), 
                    [t2] "=b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_s8_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  absuw       %[t1], %[y]             # absolute value of y                       \n\
                    mulhwu      %[h], %[x], %[t1]       # compute high word of multiplication       \n\
                    mullw       %[l], %[x], %[t1]       # compute low word of multiplication        \n\
                    cmpwi       cr0, %[y], 0            # compare if result is also negative        \n\
                    bge         L4F_%=                  # branch if y >= 0 else negate result       \n\
                    subfic      %[l],%[l], 0            # 2s complement of low word                 \n\
                    subfze      %[h], %[h]              # 2s complement of high word                \n\
            L4F_%=: cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L5F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L2F_%=                  # jump to perform saturation                \n\
            L5F_%=: srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    li          %[t1], 0x7f             # load high part of maxsint32: 0x7fff       \n\
                    li          %[t2], 0xffffff80       # load high part of maxsint32: 0x7fff       \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsini32     \n\
                    satsbu      %[res], %[res]          # sint8 saturation                          \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint32     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint32 or result                  \n\
            L2F_%=:                                                                                 \n\
                 ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=&b" (t1_s32), 
                    [t2] "=b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc", "xer" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_sint8_signed(res_s32);
    #else
        asm volatile("  satsbs      %[res], %[res]          # sint8 saturation                          \n\
                     ": [res]"+b"(res_s32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_u16_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  li          %[r],0              # load minuint16                                    \n\
                    cmpwi       %[y], 0             # check if y <= 0                                   \n\
                    ble         L1F_%=              # exit since result will underflow                  \n\
                    mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L3F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L1F_%=              # jump to perform saturation                        \n\
            L3F_%=: mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    subfic      %[r],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[r],%[h],%[r]      # shift high part left                              \n\
                    or          %[r],%[l],%[r]      # bring high and low part together                  \n\
                    li          %[x], 0xffff        # load maxuint16: 0xffff                            \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[x]    # h == 0 ? res : maxuint16                          \n\
            L1F_%=:                                                                                     \n\
                 ": [r] "=&b" (res_u32) , [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) , [x] "+b" (x_value)
                  : [s] "b" (shift), [y] "b" (y_value) : "cc" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_uint16_unsigned(res_u32);
    #else
        asm volatile("  satuhu      %[r], %[r]          # uint16 saturation                                 \n\
                     ": [r] "+b" (res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_u32s32u8_u8_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  li          %[r],0              # load minuint8                                     \n\
                    cmpwi       %[y], 0             # check if y less than zero                         \n\
                    ble         L1F_%=              # exit since result will underflow                  \n\
                    mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L3F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L1F_%=              # jump to perform saturation                        \n\
            L3F_%=: mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    subfic      %[r],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[r],%[h],%[r]      # shift high part left                              \n\
                    or          %[r],%[l],%[r]      # bring high and low part together                  \n\
                    li          %[x], 0xff          # load maxuint8: 0xff                               \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[x]    # h == 0 ? res : maxuint8                           \n\
            L1F_%=:                                                                                     \n\
                   ": [r] "=&b" (res_u32) , [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) , [x] "+b" (x_value)
                    : [s] "b" (shift), [y] "b" (y_value) : "cc" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_uint8_unsigned(res_u32);
    #else
        asm volatile("  satubu      %[r], %[r]          # uint8 saturation                                  \n\
                       ": [r] "+b" (res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_s16_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    sint32 res_s32;
    uint32 hw_u32;
    uint32 lw_u32;
                      
    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L1F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[y],%[h],%[x]      # shift high part left                              \n\
                    or          %[r],%[l],%[y]      # bring high and low part together                  \n\
                    li          %[y], 0x7fff        # load maxsint16: 0x7fff                            \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[y]    # h == 0 ? res : maxsint16                          \n\
            L2F_%=:                                                                                     \n\
                   ": [r]"=&b"(res_s32), [l] "=&b" (lw_u32), [h] "=&b" (hw_u32), [x] "+b" (x_value), [y] "+b" (y_value)
                    : [s] "b" (shift) : "cc" );                      
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_unsigned((uint32)res_s32);
    #else                  
        asm volatile("  satshu      %[r], %[r]          # sint16 saturation                                 \n\
                       ": [r]"+b"(res_s32) : : "xer" );                      
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_s8_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    sint32 res_s32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L1F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[y],%[h],%[x]      # shift high part left                              \n\
                    or          %[r],%[l],%[y]      # bring high and low part together                  \n\
                    li          %[y], 0x7f          # load maxsint8: 0x7f                               \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[y]    # h == 0 ? res : maxsint8                           \n\
            L2F_%=:                                                                                     \n\
                   ": [r]"=&b"(res_s32), [l] "=&b" (lw_u32), [h] "=&b" (hw_u32), [x] "+b" (x_value), [y] "+b" (y_value)
                    : [s] "b" (shift) : "cc" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_sint8_unsigned((uint32)res_s32);
    #else
        asm volatile("  satsbu      %[r], %[r]          # sint8 saturation                                  \n\
                       ": [r]"+b"(res_s32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_u16_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;
   
    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         cr0, L1F_%=         # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[res],%[h],%[x]    # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[y],%[h],%[x]      # shift high part left                              \n\
                    or          %[y],%[l],%[y]      # bring high and low part together                  \n\
                    srw.        %[h],%[h],%[s]      # shift out corresponding part of high value        \n\
                    li          %[l], 0x0000ffff    # load maxuint16                                    \n\
                    iseleq      %[res], %[y], %[l]  # h==0 ? res : maxuint16                            \n\
            L2F_%=:                                                                                     \n\
                  ": [res]"=&b"(res_u32), [l] "=&b" (lw_u32), [h] "=&b" (hw_u32), [x] "+b" (x_value), 
                     [y] "+b" (y_value) : [s] "b" (shift) : "cc" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_uint16_unsigned(res_u32);
    #else
        asm volatile("  satuhu      %[res], %[res]      # uint16 saturation                                 \n\
                      ": [res]"+b"(res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_MulShRight_u32u32u8_u8_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L1F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[res],%[h],%[x]    # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[y],%[h],%[x]      # shift high part left                              \n\
                    or          %[y],%[l],%[y]      # bring high and low part together                  \n\
                    srw.        %[h],%[h],%[s]      # shift out corresponding part of high value        \n\
                    li          %[l], 0x000000ff    # load maxuint8                                     \n\
                    iseleq      %[res], %[y], %[l]  # h==0 ? res : maxuint8                             \n\
            L2F_%=:                                                                                     \n\
                  ": [res]"=&b"(res_u32),  [l] "=&b" (lw_u32), [h] "=&b" (hw_u32), [x] "+b" (x_value), 
                     [y] "+b" (y_value) : [s] "b" (shift) : "cc" );
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_uint8_unsigned(res_u32);
    #else
        asm volatile("  satubu      %[res], %[res]      # uint8 saturation                                  \n\
                      ": [res]"+b"(res_u32) : : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 1     27.07.2015 NDI1COB
 *   updated for MISRA 2012 warnings
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   Hightec review findings correction
 * 
 * AR40.8.1.0; 1     28.08.2014 MRE1COB
 *   ReviewPointsCorrected
 * 
 * AR40.8.1.0; 0     25.08.2014 MRE1COB
 *   BMW request for shift upto 64 for MulshRight Services
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.7.3.0; 0     20.06.2014 MRE1COB
 *   MPCCommon and MPCCut2 Implementation
 *   added for 8 and 16 bit variants.
 * 
 * AR40.7.0.0; 2     10.01.2014 MRE1COB
 *   Corrected some errors
 * 
 * AR40.7.0.0; 1     10.01.2014 MRE1COB
 *   Modified as per review comments
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxMPCCut2_Mul_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCUT2_MUL_INL_H */
#endif

