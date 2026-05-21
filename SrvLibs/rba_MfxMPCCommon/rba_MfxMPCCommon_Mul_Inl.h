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
 * $Namespace_:\Comp\rba_MfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_MfxMPCCommon_Mul_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCOMMON_MUL_INL_H
#define RBA_MFXMPCCOMMON_MUL_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCommon_Prv_Mul_s16s16_s16_Inl
 * rba_MfxMPCCommon_Prv_Mul_s16s16_s8_Inl
 * rba_MfxMPCCommon_Prv_Mul_s16s16_u16_Inl
 * rba_MfxMPCCommon_Prv_Mul_s16s16_u8_Inl
 * rba_MfxMPCCommon_Prv_Mul_s16u16_s16_Inl
 * rba_MfxMPCCommon_Prv_Mul_s16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_Mul_s32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_Mul_s32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_Mul_s32s32_s8_Inl
 * rba_MfxMPCCommon_Prv_Mul_s32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_Mul_s32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_Mul_s32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_Mul_s32u16_s32_Inl
 * rba_MfxMPCCommon_Prv_Mul_s8s8_s8_Inl
 * rba_MfxMPCCommon_Prv_Mul_s8s8_u8_Inl
 * rba_MfxMPCCommon_Prv_Mul_s8u8_s8_Inl
 * rba_MfxMPCCommon_Prv_Mul_s8u8_u8_Inl
 * rba_MfxMPCCommon_Prv_Mul_u16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32s32_s8_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32u16_u32_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32u32_s16_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32u32_s32_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32u32_s8_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32u32_u16_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32u32_u32_Inl
 * rba_MfxMPCCommon_Prv_Mul_u32u32_u8_Inl
 * rba_MfxMPCCommon_Prv_Mul_u8u8_u8_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s16s16s16_s16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s16s16u16_s16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s16u16s16_s16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s16u16s16_u16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s16u16u16_s16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s16u16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s32s32s16_s16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_u16u16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_u32u32u16_u16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u16_Inl
 * rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u32_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_s16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_s8_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_u16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_u8_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s32_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s8_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u32_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u8_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s32_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s8_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u32_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u8_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s32_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s8_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u16_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u32_Inl
 * rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_s16u16_u16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_s32u16_s32_Inl(sint32 x_value, uint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s8u8_u8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_u32u16_u32_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_u8u8_u8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16s16s16_s16_Inl(sint16 x_value, sint16 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16s16u16_s16_Inl(sint16 x_value, sint16 y_value, uint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16s16_s16_Inl(sint16 x_value, uint16 y_value, sint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16s16_u16_Inl(sint16 x_value, uint16 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16u16_s16_Inl(sint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16u16_u16_Inl(sint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s32s32s16_s16_Inl(sint32 x_value, sint32 y_value, sint16 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s16_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s32_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_u16_Inl(sint32 x_value, sint32 y_value, sint32 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_u16u16u16_u16_Inl(uint16 x_value, uint16 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_u32u32u16_u16_Inl(uint32 x_value, uint32 y_value, uint16 z_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u16_Inl(uint32 x_value, uint32 y_value, uint32 z_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u32_Inl(uint32 x_value, uint32 y_value, uint32 z_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_s16_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_s8_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_u16_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_u8_Inl(sint16 x_value, sint16 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s16_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s32_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s8_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u16_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u32_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u8_Inl(sint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s16_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s32_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s8_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u16_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u32_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u8_Inl(uint32 x_value, sint32 y_value, uint8 shift);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s16_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s32_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s8_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u16_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u32_Inl(uint32 x_value, uint32 y_value, uint8 shift);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u8_Inl(uint32 x_value, uint32 y_value, uint8 shift);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_s16u16_u16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  mcrxr       cr4                 # clear content of XER                          \n\
                    mullwo.     %[t], %[x], %[y]    # x * y; set overflow flag                      \n\
                    mulhw.      %[y], %[x], %[y]    # x * y; set LT, GT, EQ flag                    \n\
                    li          %[x], 0xffff8000    # load minsint16 in variable x                  \n\
                    li          %[y], 0x7fff        # load maxsint16 in variable t                  \n\
                    isellt      %[r], %[x], %[y]    # hw < 0 ? 0x8000: 0x7fff                       \n\
                    bso         L1F_%=              # Branch if summary overflow                    \n\
                    cmpw        %[t], %[x]          # compare (signed) t with minsint16             \n\
                    isellt      %[t], %[x], %[t]    # t < 0x8000 ? 0x8000 : t                       \n\
                    cmpw        %[t], %[y]          # compare (signed) r with maxsint16             \n\
                    isellt      %[r], %[t], %[y]    # t < 0x7fff ? t : 0x7fff                       \n\
            L1F_%=: ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value), [t] "=b" (temp_s32)
                    : : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("  mcrxr       cr4                 # clear content of XER                          \n\
                    mullwo.     %[r], %[x], %[y]    # x * y; set overflow flag                      \n\
                    xor         %[x], %[x], %[y]    # 1 if operands have unequal signs              \n\
                    lis         %[y], 0x7fff        # load high part of maxsint32: 0x7fff           \n\
                    ori         %[y], %[y], 0xffff  # load low part of maxsint32:  0xffff           \n\
                    srwi        %[x], %[x], 31      # fetch sign bit of x                           \n\
                    add         %[y], %[y], %[x]    # unequal signs -> return minsint32             \n\
                    isel        %[r], %[y], %[r], 3 # select r or o based on summary overflow flag  \n\
                 ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc", "xer");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  mcrxr       cr4                 # clear content of XER                \n\
                    mullwo.     %[t], %[x], %[y]    # x * y; set overflow flag            \n\
                    mulhw.      %[y], %[x], %[y]    # x * y; set LT, GT, EQ flag          \n\
                    li          %[x], 0xffffff80    # load minsint8 in variable x         \n\
                    li          %[y], 0x7f          # load maxsint8 in variable t         \n\
                    isellt      %[r], %[x], %[y]    # hw < 0 ? 0x80 : 0x7f                \n\
                    bso         L1F_%=              # Branch if summary overflow          \n\
                    cmpw        %[t], %[x]          # compare (signed) t with minsint8    \n\
                    isellt      %[t], %[x], %[t]    # t < 0x80 ? 0x80 : t                 \n\
                    cmpw        %[t], %[y]          # compare (signed) r with maxsint8    \n\
                    isellt      %[r], %[t], %[y]    # t < 0x7f ? r : 0x7f                 \n\
           L1F_%=:  ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value), [t] "=b" (temp_s32)
                    : : "cc", "xer");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile("  mulhw.      %[r], %[x], %[y]    # compute hw of product     \n\
                    li          %[r], 0             # load minuint16            \n\
                    blt         L1F_%=              # exit                      \n\
                    li          %[r], 0xffff        # load maxuint16            \n\
                    bgt         L1F_%=              # exit                      \n\
                    mullw       %[t], %[x], %[y]    # t = x * y;                \n\
                    cmplw       cr0,%[t],%[r]       # unsigned logical compare  \n\
                    iselgt      %[r],%[r],%[t]      # t > 0xffff ? 0xffff : t   \n\
            L1F_%=:                                                             \n\
                 ": [r] "=&b" (res_u32), [t] "=b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value) 
                  : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  mulhw.      %[r], %[x], %[y]    # compute hw of product     \n\
                    li          %[r], 0             # load minuint16            \n\
                    blt         L1F_%=              # exit                      \n\
                    li          %[r], -1            # load maxuint32            \n\
                    bgt         L1F_%=              # exit                      \n\
                    mullw       %[r], %[x], %[y]    # r = x * y;                \n\
            L1F_%=:                                                             \n\
                 ": [r] "=&b" (res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32; 

    asm volatile("  mulhw.      %[r], %[x], %[y]    # compute hw of product     \n\
                    li          %[r], 0             # load minuint8             \n\
                    blt         L1F_%=              # exit                      \n\
                    li          %[r], 0xff          # load maxuint8             \n\
                    bgt         L1F_%=              # exit                      \n\
                    mullw       %[t], %[x], %[y]    # t = x * y;                \n\
                    cmplw       cr0,%[t],%[r]       # unsigned logical compare  \n\
                    iselgt      %[r],%[r],%[t]      # t > 0xff ? 0xff : t       \n\
            L1F_%=:                                                             \n\
                 ": [r] "=&b" (res_u32), [t] "=b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value) 
                  : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_s32u16_s32_Inl(sint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_s32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_s8u8_u8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_u32u32_u16_Inl(x_value, y_value));
}
/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    sint32 sign_s32;

    asm volatile("  mcrxr       cr4                 # clear XER[32-35]              \n\
                    srwi        %[sign], %[y],31    # extract sign bit              \n\
                    li          %[r], 0x7fff        # load maxsint16                \n\
                    cmplw       cr0, %[x], %[r]     # check range of x              \n\
                    add         %[r], %[r], %[sign] # saturation based on sign      \n\
                    bgt         L1F_%=              # branch since x > MAX          \n\
                    mullwo.     %[t], %[x], %[y]    # t = x * y;                    \n\
                    isel        %[t], %[r], %[t], 3 # Saturation based on SO        \n\
                    sub         %[r], %[r], %[sign] # check for range of t          \n\
                    cmpw        cr0, %[t], %[r]     # check for overflow            \n\
                    iselgt      %[t], %[r], %[t]    # saturation                    \n\
                    not         %[r], %[r]          # MINSINT16                     \n\
                    cmpw        cr0, %[t], %[r]     # check for underflow           \n\
                    isellt      %[r], %[r], %[t]    # saturation                    \n\
            L1F_%=:                                                                 \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32), [sign] "=&b" (sign_s32) 
                 : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
                     
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  mcrxr       cr4                 # clear XER[32-35]              \n\
                    srwi        %[t], %[y],31       # extract sign bit              \n\
                    lis         %[r], 0x7fff        # load maxsint32                \n\
                    ori         %[r], %[r], 0xffff  # load maxsint32                \n\
                    cmplw       cr0, %[x], %[r]     # check range of x              \n\
                    add         %[r], %[r], %[t]    # saturation based on sign      \n\
                    bgt         L1F_%=              # branch since y > 0            \n\
                    mullwo.     %[t], %[x], %[y]    # t = x * y;                    \n\
                    isel        %[r], %[r], %[t], 3 # saturation if SO              \n\
            L1F_%=:                                                                 \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value),  
                    [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    sint32 sign_s32;

    asm volatile("  mcrxr       cr4                 # clear XER[32-35]              \n\
                    srwi        %[sign], %[y],31    # extract sign bit              \n\
                    li          %[r], 0x7f          # load maxsint8                 \n\
                    cmplw       cr0, %[x], %[r]     # check range of x              \n\
                    add         %[r], %[r], %[sign] # saturation based on sign      \n\
                    bgt         L1F_%=              # branch since x > MAX          \n\
                    mullwo.     %[t], %[x], %[y]    # t = x * y;                    \n\
                    isel        %[t], %[r], %[t], 3 # Saturation based on SO        \n\
                    sub         %[r], %[r], %[sign] # check for range of t          \n\
                    cmpw        cr0, %[t], %[r]     # check for overflow            \n\
                    iselgt      %[t], %[r], %[t]    # saturation                    \n\
                    not         %[r], %[r]          # MINSINT16                     \n\
                    cmpw        cr0, %[t], %[r]     # check for underflow           \n\
                    isellt      %[r], %[r], %[t]    # saturation                    \n\
            L1F_%=:                                                                 \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32), [sign] "=&b" (sign_s32)
                 : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );                               

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile("  li          %[r], 0x0           # load minuint16                \n\
                    cmpwi       %[y], 0             # check  y <= 0                 \n\
                    ble         L1F_%=              # exit since underflow          \n\
                    mulhwu.     %[r], %[x], %[y]    # compute hw of product         \n\
                    li          %[r], 0xffff        # load maxuint16                \n\
                    bne         L1F_%=              # exit since overflow           \n\
                    mullw       %[t], %[x], %[y]    # t = x * y;                    \n\
                    cmplw       cr0, %[t], %[r]     # check if t > maxuint16        \n\
                    iselgt      %[r],%[r],%[t]      # t > maxuint16 ? maxuint16 : t \n\
            L1F_%=:                                                                 \n\
                 ": [r] "=&b" (res_u32), [t] "=b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value) 
                  : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r], 0x0           # load minuint32            \n\
                    cmpwi       %[y], 0             # check  y <= 0             \n\
                    ble         L1F_%=              # exit since underflow      \n\
                    mulhwu.     %[r], %[x], %[y]    # compute hw of product     \n\
                    li          %[r], -1            # load maxuint32            \n\
                    bne         L1F_%=              # exit since overflow       \n\
                    mullw       %[r], %[x], %[y]    # r = x * y;                \n\
            L1F_%=:                                                             \n\
                 ": [r] "=&b" (res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile("  li          %[r], 0             # load minuint16                    \n\
                    cmpwi       %[y], 0             # check if y <= 0                   \n\
                    ble         L1F_%=              # exit since result will underflow  \n\
                    mulhwu.     %[r], %[x], %[y]    # compute hw of product             \n\
                    li          %[r], 0xff          # load maxuint8                     \n\
                    bne         L1F_%=              # exit since overflow               \n\
                    mullw       %[t], %[x], %[y]    # t = x * y;                        \n\
                    cmplw       cr0,%[t],%[r]       # check if t > maxuint8             \n\
                    iselgt      %[r],%[r],%[t]      # t > maxuint8 ? maxuint8 : t       \n\
            L1F_%=:                                                                     \n\
                 ": [r] "=&b" (res_u32), [t] "=b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value) 
                  : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_u32u16_u32_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_u32u32_u32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Mul_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    /* 8 cycles 22 bytes */
    asm volatile("  mullw       %[r], %[x], %[y]    # r = x * y;                \n\
                    mulhwu.     %[x], %[x], %[y]    # compute hw of product     \n\
                    li          %[y], 0x7fff        # load maxsint16            \n\
                    iseleq      %[r], %[r], %[y]    # hw > 0 ? maxsint16 : r    \n\
                    cmplwi      cr0,%[r],0x7fff     # unsigned logical compare  \n\
                    iselgt      %[r],%[y],%[r]      # r > 0x7fff ? 0x7fff : r   \n\
                    ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Mul_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;

    /* 8  cycles , 24 bytes  */
    asm volatile("  mullw.      %[r], %[x], %[y]    # r = x * y;                           \n\
                    lis         %[t], 0x7fff        # load high part of maxsint32: 0x7fff  \n\
                    ori         %[t], %[t], 0xffff  # load low part of maxsint32:  0xffff  \n\
                    isellt      %[r], %[t], %[r]    # r > 0x7fff ffff ? maxsint32 : r      \n\
                    mulhwu.     %[x], %[x], %[y]    # compute hw of product                \n\
                    iseleq      %[r], %[r], %[t]    # hw == 0 ? r : maxsint32              \n\
                   ": [r]"=&b"(res_s32), [t]"=&b"(tmp_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Mul_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    /* 8 cycles 22 bytes*/
    asm volatile("  mullw       %[r], %[x], %[y]    # r = x * y;                \n\
                    mulhwu.     %[x], %[x], %[y]    # compute hw of product     \n\
                    li          %[y], 0x007f        # load maxsint8             \n\
                    iseleq      %[r], %[r], %[y]    # hw > 0 ? maxsint8 : r     \n\
                    cmplwi      cr0,%[r],0x007f     # unsigned logical compare  \n\
                    iselgt      %[r],%[y],%[r]      # r > 0x7f ? 0x7f : r       \n\
                   ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Mul_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

     /* 8 cycles 22 bytes*/
    asm volatile("  mullw       %[r], %[x], %[y]    # r =x * y;                 \n\
                    mulhwu.     %[x], %[x], %[y]    # detect overflow           \n\
                    li          %[y], 0x0000ffff    # load maxuint32            \n\
                    iseleq      %[r], %[r], %[y]    # hw == 0 ? r : maxuint32   \n\
                    cmplwi      cr0,%[r],0x0000ffff # unsigned logical compare  \n\
                    iselgt      %[r],%[y],%[r]      # r > 0xffff ? 0xffff : r   \n\
                   ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Mul_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    /* 6 cycles , 14 bytes  */
    asm volatile("  mullw       %[r], %[x], %[y]    # r =x * y;                 \n\
                    mulhwu.     %[x], %[x], %[y]    # detect overflow           \n\
                    li          %[y], -1            # load maxuint32            \n\
                    iseleq      %[r], %[r], %[y]    # hw =/ 0 ? maxuint32 : r   \n\
                   ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

     /* 8 cycles 22 bytes*/
    asm volatile("  mullw       %[r], %[x], %[y]    # r =x * y;                 \n\
                    mulhwu.     %[x], %[x], %[y]    # detect overflow           \n\
                    li          %[y], 0x000000ff    # load maxuint8             \n\
                    iseleq      %[r], %[r], %[y]    # hw == 0 ? maxuint8 : r    \n\
                    cmplwi      cr0,%[r],0x000000ff # unsigned logical compare  \n\
                    iselgt      %[r],%[y],%[r]      # r > 0xff ? 0xff : r       \n\
                   ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Mul_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Mul_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16s16s16_s16_Inl(sint16 x_value, sint16 y_value, sint16 z_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    
    sint32 x_s32 = (sint32)x_value;
    sint32 y_s32 = (sint32)y_value;
    sint32 z_s32 = (sint32)z_value;

    asm volatile("  mullw       %[r], %[x], %[y]        # compute r = x * y                 \n\
                    divw        %[r], %[r], %[z]        # calculate r / z                   \n\
                    li          %[t], 0xffff8000        # load minsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with minsint16 \n\
                    isellt      %[r], %[t], %[r]        # r < 0x8000 ? 0x8000 : r           \n\
                    li          %[t], 0x7fff            # load maxsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with maxsint16 \n\
                    iselgt      %[r], %[t], %[r]        # r > 0x7fff ? 0x7fff : r           \n\
                   ": [r]"=&b"(res_s32), [t] "=b" (temp_s32) 
                    : [x] "b" (x_s32), [y] "b" (y_s32), [z] "b" (z_s32) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16s16u16_s16_Inl(sint16 x_value, sint16 y_value, uint16 z_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    
    sint32 x_s32 = (sint32)x_value;
    sint32 y_s32 = (sint32)y_value;
    uint32 z_u32 = (uint32)z_value;
    
    asm volatile("  mullw       %[r], %[x], %[y]        # compute r = x * y                 \n\
                    divw        %[r], %[r], %[z]        # calculate r / z                   \n\
                    li          %[t], 0xffff8000        # load minsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with minsint16 \n\
                    isellt      %[r], %[t], %[r]        # r < 0x8000 ? 0x8000 : r           \n\
                    li          %[t], 0x7fff            # load maxsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with maxsint16 \n\
                    iselgt      %[r], %[t], %[r]        # r > 0x7fff ? 0x7fff : r           \n\
                   ": [r]"=&b"(res_s32), [t] "=b" (temp_s32) 
                    : [x] "b" (x_s32), [y] "b" (y_s32), [z] "b" (z_u32) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16s16_s16_Inl(sint16 x_value, uint16 y_value, sint16 z_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    
    sint32 x_s32 = (sint32)x_value;
    uint32 y_u32 = (uint32)y_value;
    sint32 z_s32 = (sint32)z_value;

    asm volatile("  mullw       %[r], %[x], %[y]        # compute r = x * y                 \n\
                    divw        %[r], %[r], %[z]        # calculate r / z                   \n\
                    li          %[t], 0xffff8000        # load minsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with minsint16 \n\
                    isellt      %[r], %[t], %[r]        # r < 0x8000 ? 0x8000 : r           \n\
                    li          %[t], 0x7fff            # load maxsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with maxsint16 \n\
                    iselgt      %[r], %[t], %[r]        # r > 0x7fff ? 0x7fff : r           \n\
                   ": [r]"=&b"(res_s32), [t] "=b" (temp_s32) 
                    : [x] "b" (x_s32), [y] "b" (y_u32), [z] "b" (z_s32) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16s16_u16_Inl(sint16 x_value, uint16 y_value, sint16 z_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    sint32 x_s32 = (sint32)x_value;
    uint32 y_u32 = (uint32)y_value;
    sint32 z_s32 = (sint32)z_value;
    
    asm volatile("  mullw       %[r], %[x], %[y]        # compute r = x * y                   \n\
                    divw.       %[t], %[r], %[z]        # calculate r / z                     \n\
                    li          %[r], 0                 # load minuint16                      \n\
                    ble         L1f_%=                  # exit if result <= 0                 \n\
                    li          %[r], 0xffff            # load maxuint16                      \n\
                    cmplw       cr0, %[t], %[r]         # compare (unsigned) r with maxuint16 \n\
                    iselgt      %[r], %[r], %[t]        # r > 0xffff ? 0xffff : r             \n\
            L1f_%=:                                                                           \n\
                   ": [r]"=&b"(res_u32), [t] "=b" (temp_u32) 
                    : [x] "b" (x_s32), [y] "b" (y_u32), [z] "b" (z_s32) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16u16_s16_Inl(sint16 x_value, uint16 y_value, uint16 z_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    
    sint32 x_s32 = (sint32)x_value;
    uint32 y_u32 = (uint32)y_value;
    uint32 z_u32 = (uint32)z_value;

    asm volatile("  mullw       %[r], %[x], %[y]        # compute r = x * y                 \n\
                    divw        %[r], %[r], %[z]        # calculate r / z                   \n\
                    li          %[t], 0xffff8000        # load minsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with minsint16 \n\
                    isellt      %[r], %[t], %[r]        # r < 0x8000 ? 0x8000 : r           \n\
                    li          %[t], 0x7fff            # load maxsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with maxsint16 \n\
                    iselgt      %[r], %[t], %[r]        # r > 0x7fff ? 0x7fff : r           \n\
                   ": [r]"=&b"(res_s32), [t] "=b" (temp_s32) 
                    : [x] "b" (x_s32), [y] "b" (y_u32), [z] "b" (z_u32) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_s16u16u16_u16_Inl(sint16 x_value, uint16 y_value, uint16 z_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    sint32 x_s32 = (sint32)x_value;
    uint32 y_u32 = (uint32)y_value;
    uint32 z_u32 = (uint32)z_value;
    
    asm volatile("  li          %[r], 0                 # load minuint16                      \n\
                    cmpwi       cr0, %[x], 0            # compare (signed) x with minuint16   \n\
                    blt         L1f_%=                  # exit with r = 0, if x < 0           \n\
                    mullw       %[r], %[x], %[y]        # compute r = x * y                   \n\
                    divwu       %[r], %[r], %[z]        # calculate r / z                     \n\
                    li          %[t], 0xffff            # load maxuint16                      \n\
                    cmplw       cr0, %[r], %[t]         # compare (unsigned) r with maxuint16 \n\
                    iselgt      %[r], %[t], %[r]        # r > 0xffff ? 0xffff : r             \n\
            L1f_%=:                                                                           \n\
                   ": [r]"=&b"(res_u32), [t] "=b" (temp_u32) 
                    : [x] "b" (x_s32), [y] "b" (y_u32), [z] "b" (z_u32) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s32s32s16_s16_Inl(sint32 x_value, sint32 y_value, sint16 z_value)
{
    return (rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s16_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    sint32 res_s32;
    res_s32 = rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s32_Inl(x_value, y_value, z_value);

    return ((sint16) (
           (res_s32 <= (sint32) MFX_MINSINT16) ? MFX_MINSINT16 :
                   ((res_s32 >= (sint32) MFX_MAXSINT16) ? MFX_MAXSINT16 : res_s32)));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_s32_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    sint32 res_s32;
    uint32 hw_u32;
    uint32 lw_u32;
    uint32 i_u32;
    uint32 scale_u32;
    uint32 sign_u32;
    uint32 t1_u32;
    uint32 t2_u32;

    uint32 xp_u32;
    uint32 yp_u32;
    uint32 zp_u32;
    xp_u32 = rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(x_value);
    yp_u32 = rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(y_value);
    zp_u32 = rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(z_value);

    /* 54 - 87 cycles , 176 bytes */
    asm volatile("     mulhw       %[sign], %[x], %[y] # compute high word of multiplication               \n\
                       xor         %[sign],%[sign],%[z]# get sign of result                                \n\
                       srwi        %[sign], %[sign],31 # get sign bit                                      \n\
                       lis         %[res], 0x7fff      # load high part of maxsint32: 0x7fff               \n\
                       ori         %[res],%[res],0xffff# load low part of maxsint32:  0xffff               \n\
                       cmplwi      cr0, %[z], 0        # if divisor is zero, return max/minsint32          \n\
                       bne         cr0, L5F_%=         # exit                                              \n\
            L4B_%=:    add         %[res],%[res],%[sign]#get minsint32                                     \n\
                       b           L6F_%=              # and exit                                          \n\
            L5F_%=:    mulhwu      %[h], %[xp], %[yp]  # compute high word of unsigned multiplication      \n\
                       mullw       %[l], %[xp], %[yp]  # compute low word of multiplication                \n\
                       cmpl        cr0, %[h], %[zp]    # if high word is greater than z, return maxuint32  \n\
                       bge         cr0, L4B_%=         # exit                                              \n\
                       cmplwi      cr0, %[h], 0        # check if high word is filled                      \n\
                       bne         cr0, L2F_%=         # perform 64 bit division                           \n\
                       divwu       %[res], %[l], %[zp] # perform 32 bit division                           \n\
                       b           L1F_%=              # exit                                              \n\
            L2F_%=:    li          %[s], 0             #                                                   \n\
                       li          %[i],32             # load 32 for maximal number of loop iterations     \n\
                       cntlzw      %[t2], %[zp]        # scale the divisor if the highest bit is filled    \n\
                       cmplwi      %[t2], 0            # check if highest bit is filled                    \n\
                       bne         L3FB_%=             # if not continue with label L3FB_%=                \n\
                       addi        %[s], %[s], 1       # scale factor for final result                     \n\
                       srw         %[zp], %[zp], %[s]  # scale the divisor by 2                            \n\
            L3FB_%=:   cntlzw      %[t1], %[h]         # leading zeroes of high word of dividend           \n\
                       cmplw       cr0, %[t1], %[i]    # compare with #bits of dividend to be processed    \n\
                       iselgt      %[t1], %[i], %[t1]  # to guarantee only dividend bits to be processed   \n\
                       subf        %[i], %[t1], %[i]   # adjust remaining dividend bits                    \n\
                       slw         %[h],%[h],%[t1]     # shift high part left                              \n\
                       subfic      %[t2], %[t1], 32    # t2 = 32- clz                                      \n\
                       srw         %[t2], %[l], %[t2]  # shift low part right                              \n\
                       slw         %[l], %[l], %[t1]   # keep remaining bits of low part of dividend       \n\
                       or          %[h], %[h], %[t2]   # put new dividend together                         \n\
                       divwu       %[t2], %[h], %[zp]  # perform the division                              \n\
                       slw         %[res],%[res],%[t1] # shift result accordingly                          \n\
                       or          %[res],%[res],%[t2] # append new result                                 \n\
                       mullw       %[t2],%[t2], %[zp]  # compute the rest by modulo                        \n\
                       subfc       %[h],%[t2],%[h]     #                                                   \n\
                       cmpwi       %[i], 0             # check if dividend is already processed            \n\
                       bne         L3FB_%=             # if not loop                                       \n\
                       srw         %[res],%[res],%[s]  # adjust result if divisor was initially scaled     \n\
            L1F_%=:    cmpwi       cr0,%[sign],0       # check if bit is set                               \n\
                       neg         %[t1], %[res]       # change sign of result to negative value           \n\
                       iseleq      %[res],%[res],%[t1] # select res or -res                                \n\
            L6F_%=:                                                                                        \n\
                   ": [res]"=&b"(res_s32), [t1] "=b" (t1_u32), [t2] "=b" (t2_u32), [i] "=b" (i_u32),
                      [l] "=b" (lw_u32), [h] "=&b" (hw_u32), [s] "=b" (scale_u32), [sign] "=&b" (sign_u32),
                      [zp] "+b" (zp_u32)
                    : [x] "b" (x_value), [y] "b" (y_value), [z] "b" (z_value), [xp] "b" (xp_u32), [yp] "b" (yp_u32)
                    : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_s32s32s32_u16_Inl(sint32 x_value, sint32 y_value, sint32 z_value)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;
    uint32 i_u32;
    uint32 scale_u32;
    uint32 t1_u32;
    uint32 t2_u32;

    uint32 xp_u32;
    uint32 yp_u32;
    uint32 zp_u32;
    xp_u32 = rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(x_value);
    yp_u32 = rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(y_value);
    zp_u32 = rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(z_value);

    /* 55 - 86 cycles , 180 bytes */
    asm volatile("      mulhw       %[t1], %[x], %[y]   # compute high word of multiplication               \n\
                        xor.        %[t1],%[t1],%[z]    # get sign of result                                \n\
                        li          %[res], 0xffff      # load maxuint16                                    \n\
                        li          %[h], 0             # load minuint16                                    \n\
                        isellt      %[res], %[h], %[res]# select minuint16 or maxuint16                     \n\
                        blt         L6F_%=              # and exit                                          \n\
                        cmplwi      cr0, %[z], 0        # if divisor is zero, return maxu16                 \n\
                        beq         L6F_%=              # and exit                                          \n\
                        mulhwu      %[h], %[xp], %[yp]  # compute high word of unsigned multiplication      \n\
                        mullw       %[l], %[xp], %[yp]  # compute low word of multiplication                \n\
                        cmpl        cr0, %[h], %[zp]    # if high word is greater than z, return maxuint32  \n\
                        bge         cr0, L6F_%=         # exit                                              \n\
                        cmplwi      cr0, %[h], 0        # check if high word is filled                      \n\
                        bne         cr0, L2F_%=         # perform 64 bit division                           \n\
                        divwu       %[res], %[l], %[zp] # perform 32 bit division                           \n\
                        b           L1F_%=              # exit                                              \n\
                L2F_%=: li          %[i],32             # load 32 for maximal number of loop iterations     \n\
                        li          %[s], 0             #                                                   \n\
                        cntlzw      %[t2], %[zp]        # scale the divisor if the highest bit is filled    \n\
                        cmplwi      %[t2], 0            # check if highest bit is filled                    \n\
                        bne         L3FB_%=             # if not continue with label L3FB_%=                      \n\
                        addi        %[s], %[s], 1       # scale factor for final result                     \n\
                        srw         %[zp], %[zp], %[s]  # scale the divisor by 2                            \n\
                L3FB_%=:cntlzw      %[t1], %[h]         # leading zeroes of high word of dividend           \n\
                        cmplw       cr0, %[t1], %[i]    # compare with #bits of dividend to be processed    \n\
                        iselgt      %[t1], %[i], %[t1]  # to guarantee only dividend bits to be processed   \n\
                        subf        %[i], %[t1], %[i]   # adjust remaining dividend bits                    \n\
                        slw         %[h],%[h],%[t1]     # shift high part left                              \n\
                        subfic      %[t2], %[t1], 32    # t2 = 32- clz                                      \n\
                        srw         %[t2], %[l], %[t2]  # shift low part right                              \n\
                        slw         %[l], %[l], %[t1]   # keep remaining bits of low part of divident       \n\
                        or          %[h], %[h], %[t2]   # put new dividend together                         \n\
                        divwu       %[t2], %[h], %[zp]  # perform the division                              \n\
                        slw         %[res],%[res],%[t1] # shift result accordingly                          \n\
                        or          %[res],%[res],%[t2] # append new result                                 \n\
                        mullw       %[t2],%[t2], %[zp]  # compute the rest by modulo                        \n\
                        subfc       %[h],%[t2],%[h]     #                                                   \n\
                        cmpwi       %[i], 0             # check if dividend is already processed            \n\
                        bne         L3FB_%=             # if not loop                                       \n\
                        srw         %[res],%[res],%[s]  # adjust result if divisor was initially scaled     \n\
                L1F_%=: li          %[t1],0xffff        # load maxuint16                                    \n\
                        cmplwi      cr0, %[res],0xffff  # unsigned logical compare; result in cr0           \n\
                        iselgt      %[res],%[t1],%[res] # res > 0xffff ? 0xffff : res                    \n\
                L6F_%=:                                                                                     \n\
                    ": [res]"=&b"(res_u32), [t1] "=&b" (t1_u32), [t2] "=b" (t2_u32), [i] "=b" (i_u32), 
                       [l] "=b" (lw_u32), [h] "=&b" (hw_u32), [s] "=b" (scale_u32), [zp] "+b" (zp_u32) 
                     : [x] "b" (x_value), [y] "b" (y_value), [z] "b" (z_value), [xp] "b" (xp_u32), 
                       [yp] "b" (yp_u32) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_u16u16u16_u16_Inl(uint16 x_value, uint16 y_value, uint16 z_value)
{
    uint32 res_u32;
    uint32 temp_u32;
    
    uint32 x_u32 = (uint32)x_value;
    uint32 y_u32 = (uint32)y_value;
    uint32 z_u32 = (uint32)z_value;

    asm volatile("  mullw       %[r], %[x], %[y]    # compute r = x * y                   \n\
                    divwu       %[r], %[r], %[z]    # calculate r / z                     \n\
                    li          %[t], 0xffff        # load maxuint16                      \n\
                    cmplw       cr0,%[r],%[t]       # compare (unsigned) r with maxuint16 \n\
                    iselgt      %[r],%[t],%[r]      # r > 0xffff ? 0xffff : r             \n\
                   ": [r]"=&b"(res_u32), [t] "=b" (temp_u32) : [x] "b" (x_u32), [y] "b" (y_u32), 
                      [z] "b" (z_u32) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_u32u32u16_u16_Inl(uint32 x_value, uint32 y_value, uint16 z_value)
{
    return (rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u16_Inl(x_value, y_value, z_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u16_Inl(uint32 x_value, uint32 y_value, uint32 z_value)
{
    uint32 res_u32;
    res_u32 = rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u32_Inl(x_value, y_value, z_value);

    return ((uint16) ((res_u32 >= (uint32) MFX_MAXUINT16) ? MFX_MAXUINT16_U : res_u32));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulDiv_u32u32u32_u32_Inl(uint32 x_value, uint32 y_value, uint32 z_value)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;
    uint32 i_u32;
    uint32 scale_u32;
    uint32 t1_u32;
    uint32 t2_u32;

    /* 46 - 79 cycles , 148 bytes */
    asm volatile("      li          %[res], -1          # load maxuint32 into res                           \n\
                        cmplwi      cr0, %[z], 0        # if divisor is zero, return maxuint32              \n\
                        beq         cr0, L1F_%=         # exit                                              \n\
                        mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                        mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                        cmpl        cr0, %[h], %[z]     # if high word is greater than z, return maxuint32  \n\
                        bge         cr0, L1F_%=         # exit                                              \n\
                        cmplwi      cr0, %[h], 0        # check if high word is filled                      \n\
                        bne         cr0, L2F_%=         # perform 64 bit division                           \n\
                        divwu       %[res], %[l], %[z]  # perform 32 bit division                           \n\
                        b           L1F_%=              # exit                                              \n\
                L2F_%=: li          %[s], 0             #                                                   \n\
                        li          %[i],32             # load 32 for maximal number of loop iterations     \n\
                        li          %[res], 0           # reset variable res                                \n\
                        cntlzw      %[t2], %[z]         # scale the divisor if the highest bit is filled    \n\
                        cmplwi      %[t2], 0            # check if highest bit is filled                    \n\
                        bne         L3FB_%=             # if not continue with label L3FB_%=                \n\
                        addi        %[s], %[s], 1       # scale factor for final result                     \n\
                        srw         %[z], %[z], %[s]    # scale the divisor by 2                            \n\
                L3FB_%=:cntlzw      %[t1], %[h]         # leading zeroes of high word of dividend           \n\
                        cmplw       cr0, %[t1], %[i]    # compare with #bits of dividend to be processed    \n\
                        iselgt      %[t1], %[i], %[t1]  # to guarantee only dividend bits to be processed   \n\
                        subf        %[i], %[t1], %[i]   # adjust remaining dividend bits                    \n\
                        slw         %[h],%[h],%[t1]     # shift high part left                              \n\
                        subfic      %[t2], %[t1], 32    # t2 = 32- clz                                      \n\
                        srw         %[t2], %[l], %[t2]  # shift low part right                              \n\
                        slw         %[l], %[l], %[t1]   # keep remaining bits of low part of dividend       \n\
                        srw         %[l], %[l], %[t1]   #                                                   \n\
                        or          %[h], %[h], %[t2]   # put new dividend together                         \n\
                        divwu       %[t2], %[h], %[z]   # perform the division                              \n\
                        slw         %[res],%[res],%[t1] # shift result accordingly                          \n\
                        or          %[res],%[res],%[t2] # append new result                                 \n\
                        mullw       %[t2],%[t2], %[z]   # compute the rest by modulo                        \n\
                        subfc       %[h],%[t2],%[h]     #                                                   \n\
                        cmpwi       %[i], 0             # check if dividend is already processed            \n\
                        bne         L3FB_%=             # if not loop                                       \n\
                        srw         %[res],%[res],%[s]  # adjust result if divisor was initially scaled     \n\
                L1F_%=:                                                                                     \n\
                    ": [res] "=&b" (res_u32), [t1] "=b" (t1_u32), [t2] "=b" (t2_u32), [i] "=b" (i_u32), 
                       [l] "=b" (lw_u32), [h] "=&b" (hw_u32), [s] "=b" (scale_u32), [z] "+b" (z_value)
                     : [x] "b" (x_value), [y] "b" (y_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_s16_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  extsh       %[t], %[x]              # extend sign bit to make sint32    \n\
                    extsh       %[r], %[y]              # extend sign bit to make sint32    \n\
                    mullw       %[r], %[r], %[t]        # compute r = x * y                 \n\
                    sraw        %[r], %[r], %[s]        # compute r >> s                    \n\
                    li          %[t], 0xffff8000        # load minsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with minsint16 \n\
                    isellt      %[r], %[t], %[r]        # r < 0x8000 ? 0x8000 : r           \n\
                    li          %[t], 0x7fff            # load maxsint16                    \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with maxsint16 \n\
                    iselgt      %[r], %[t], %[r]        # r > 0x7fff ? 0x7fff : r           \n\
                   ": [r]"=&b"(res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), 
                      [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_s8_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  extsh       %[t], %[x]              # extend sign bit to make sint32    \n\
                    extsh       %[r], %[y]              # extend sign bit to make sint32    \n\
                    mullw       %[r], %[r], %[t]        # compute r = x * y                 \n\
                    sraw        %[r], %[r], %[s]        # compute r >> s                    \n\
                    li          %[t], 0xffffff80        # load minsint8                     \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with minsint8  \n\
                    isellt      %[r], %[t], %[r]        # r < minsint8 ? minsint8 : r       \n\
                    li          %[t], 0x7f              # load maxsint8                     \n\
                    cmpw        cr0, %[r], %[t]         # compare (signed) r with maxsint8  \n\
                    iselgt      %[r], %[t], %[r]        # r > maxsint8 ? maxsint8 : r       \n\
                   ": [r]"=&b"(res_s32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), 
                      [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_u16_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 temp_s32;

    asm volatile("  extsh       %[t], %[x]          # extend sign bit to make sint32      \n\
                    extsh       %[r], %[y]          # extend sign bit to make sint32      \n\
                    mullw.      %[t], %[r], %[t]    # compute r = x * y                   \n\
                    li          %[r], 0             # load minuint16                      \n\
                    ble         L1f_%=              # exit with r as zero if x * y <= 0   \n\
                    srw         %[r], %[t], %[s]    # compute t >> s                      \n\
                    li          %[t], 0xffff        # load maxuint16                      \n\
                    cmpw        cr0, %[r], %[t]     # compare (unsigned) r with maxuint16 \n\
                    iselgt      %[r], %[t], %[r]    # r > 0xffff ? 0xffff : r             \n\
                L1f_%=:                             #                                     \n\
                   ": [r]"=&b"(res_u32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), 
                      [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_s16s16u8_u8_Inl(sint16 x_value, sint16 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 temp_s32;

    asm volatile("  extsh       %[t], %[x]          # extend sign bit to make sint32      \n\
                    extsh       %[r], %[y]          # extend sign bit to make sint32      \n\
                    mullw.      %[t], %[r], %[t]    # compute r = x * y                   \n\
                    li          %[r], 0             # load minuint8                       \n\
                    ble         L1f_%=              # exit with r as zero if x * y <= 0   \n\
                    srw         %[r], %[t], %[s]    # compute t >> s                      \n\
                    li          %[t], 0xff          # load maxuint8                       \n\
                    cmpw        cr0, %[r], %[t]     # compare (unsigned) r with maxuint8  \n\
                    iselgt      %[r], %[t], %[r]    # r > 0xff ? 0xff : r                 \n\
                L1f_%=:                             #                                     \n\
                   ": [r]"=&b"(res_u32), [t] "=&b" (temp_s32) : [x] "b" (x_value), [y] "b" (y_value), 
                      [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s16_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  li          %[t1], 0x00007fff       # load maxsint16 in variable t1             \n\
                    li          %[t2], 0xffff8000       # load minsint16 in variable t2             \n\
                    mulhw       %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L4F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    cmpw        cr0, %[res], %[t1]      # compare (signed) res with minsint16       \n\
                    iselgt      %[res], %[t1], %[res]   # res > 0x7fff ? 0x7fff : res               \n\
                    b           L3F_%=                  # jump to perform saturation                \n\
            L4F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          # shift the high part right                 \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsint16     \n\
                    cmplw       cr0, %[res], %[t1]      # compare (unsigned) res with maxsint16     \n\
                    iselgt      %[res],%[t1],%[res]     #  res > 0x7fff ? 0x7fff : res              \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint16     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint16 or result                  \n\
            L3F_%=: cmpw        cr0, %[res], %[t2]      # compare (signed) res with minsint16       \n\
                    isellt      %[res], %[t2], %[res]   # res < 0x8000 ? 0x8000 : res               \n\
            L2F_%=:                                     #                                           \n\
                  ": [res]"=&b"(res_s32),  [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=&b" (t1_s32), 
                     [t2] "=&b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift)
                   : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s32_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  mulhw       %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L3F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L2F_%=                  # jump to perform saturation                \n\
            L3F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          # shift the high part right                 \n\
                    lis         %[t2], 0x8000           # load minsint32: 0x8000 0000               \n\
                    not         %[t1], %[t2]            # load maxsint32: 0x7fff ffff               \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsinit32    \n\
                    cmpwi       cr0, %[res], 0          # if res is negative but should be positive \n\
                    isellt      %[res], %[t1], %[res]   # then return maxsint32                     \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint32     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint32 or result                  \n\
            L2F_%=:                                                                                 \n\
                 ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=b" (t1_s32), 
                    [t2] "=&b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_s8_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  li          %[t1], 0x0000007f       # load maxsint8 in variable t1              \n\
                    li          %[t2], 0xffffff80       # load minsint8 in variable t2              \n\
                    mulhw       %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L4F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    cmpw        cr0, %[res], %[t1]      # compare (signed) res with minsint8        \n\
                    iselgt      %[res], %[t1], %[res]   # res > 0x7f ? 0x7f : res                   \n\
                    b           L3F_%=                  # jump to perform saturation                \n\
            L4F_%=: mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          # shift the high part right                 \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsint8      \n\
                    cmplw       cr0, %[res], %[t1]      # compare (unsigned) res with maxsint8      \n\
                    iselgt      %[res],%[t1],%[res]     # res > 0x7f ? 0x7f : res                   \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint8      \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint8 or result                   \n\
            L3F_%=: cmpw        cr0, %[res], %[t2]      # compare (signed) res with minsint8        \n\
                    isellt      %[res], %[t2], %[res]   # res < 0x80 ? 0x80 : res                   \n\
            L2F_%=:                                     #                                           \n\
                  ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=&b" (t1_s32), 
                     [t2] "=&b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u16_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 hw_s32;
    uint32 lw_u32;

    asm volatile("  li          %[res], 0x0             # set result as zero                        \n\
                    mulhw.      %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    blt         L1F_%=                  # exit if output is negative                \n\
                    mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    li          %[y], 0xffff            # load maxuint16 in variable y              \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L2F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    srw         %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L3F_%=                  # jump to perform saturation                \n\
            L2F_%=: srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[x],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[x]        # bring high and low part together          \n\
                    srw.        %[h],%[h],%[s]          # shift the high part right                 \n\
                    iselgt      %[res], %[y], %[res]    # if h > 0 then overflow                    \n\
            L3F_%=: cmplw       cr0, %[res], %[y]       # compare (unsigned) res with maxuint16     \n\
                    iselgt      %[res], %[y], %[res]    # res > maxuint16 ? maxuint16 : res         \n\
            L1F_%=:                                                                                 \n\
                ": [res]"=&b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value),
                     [l] "=&b" (lw_u32), [h] "=&b" (hw_s32) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u32_Inl(sint32 x_value, sint32 y_value, uint8 shift)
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
                    or          %[res],%[l],%[y]        # bring high and low part togther           \n\
                    srw.        %[h],%[h],%[s]          # shift the high part right                 \n\
                    li          %[y], -1                # load maxuint32 into y                     \n\
                    iselgt      %[res], %[y], %[res]    # if h > 0 then overflow                    \n\
            L1F_%=:                                                                                 \n\
                ": [res]"=&b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value), 
                     [l] "=&b" (lw_u32), [h] "=&b" (hw_s32) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_s32s32u8_u8_Inl(sint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    sint32 hw_s32;
    uint32 lw_u32;

    asm volatile("  li          %[res], 0x0             # set result as zero                        \n\
                    mulhw.      %[h], %[x], %[y]        # compute high word of multiplication       \n\
                    blt         L1F_%=                  # exit if output is negative                \n\
                    mullw       %[l], %[x], %[y]        # compute low word of multiplication        \n\
                    li          %[y], 0x00ff            # load maxuint8 in variable y               \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L2F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    srw         %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    b           L3F_%=                  # jump to perform saturation                \n\
            L2F_%=: srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[x],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[x]        # bring high and low part togther           \n\
                    srw.        %[h],%[h],%[s]          # shift the high part right                 \n\
                    iselgt      %[res], %[y], %[res]    # if h > 0 then overflow                    \n\
            L3F_%=: cmplw       cr0, %[res], %[y]       # compare (unsigned) res with maxuint8      \n\
                    iselgt      %[res], %[y], %[res]    # res > maxuint8 ? maxuint8 : res           \n\
            L1F_%=:                                                                                 \n\
                ": [res]"=&b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value), 
                     [l] "=&b" (lw_u32), [h] "=&b" (hw_s32) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s16_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  neg.        %[t1], %[y]             # negate y                                  \n\
                    iselgt      %[t1], %[t1], %[y]      # choose y or -y                            \n\
                    mulhwu      %[h], %[x], %[t1]       # compute high word of multiplication       \n\
                    mullw       %[l], %[x], %[t1]       # compute low word of multiplication        \n\
                    cmpwi       cr0, %[y], 0            # compare if result is also negative        \n\
                    bge         L4F_%=                  # branch if y >= 0 else negate result       \n\
                    subfic      %[l],%[l], 0            # 2s complement of low word                 \n\
                    subfze      %[h], %[h]              # 2s complement of high word                \n\
            L4F_%=: li          %[t1], 0x7fff           # load high part of maxsint32: 0x7fff       \n\
                    li          %[t2], 0xffff8000       # load high part of maxsint32: 0x7fff       \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L5F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    cmpw        cr0, %[res], %[t1]      # compare (signed) res with minsint16       \n\
                    iselgt      %[res], %[t1], %[res]   # res > 0x7fff ? 0x7fff : res               \n\
                    b           L3F_%=                  # jump to perform saturation                \n\
            L5F_%=: srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsini32     \n\
                    cmplw       cr0, %[res], %[t1]      # compare (unsigned) res with maxsint16     \n\
                    iselgt      %[res],%[t1],%[res]     #  res > 0x7fff ? 0x7fff : res              \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint32     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint32 or result                  \n\
            L3F_%=: cmpw        cr0, %[res], %[t2]      # compare if result is also negative        \n\
                    isellt      %[res], %[t2], %[res]   # take minsint32 or result                  \n\
            L2F_%=:                                                                                 \n\
                 ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=&b" (t1_s32), 
                    [t2] "=&b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s32_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  neg.        %[t1], %[y]             # negate y                                  \n\
                    iselgt      %[t1], %[t1], %[y]      # choose y or -y                            \n\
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
                    lis         %[t2], 0x8000           # load minsint32                            \n\
                    not         %[t1], %[t2]            # load maxsint32                            \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsini32     \n\
                    cmpwi       cr0, %[res], 0          # if res is negative but should be positive \n\
                    isellt      %[res], %[t1], %[res]   # then return maxsint32                     \n\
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
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_s8_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    sint32 res_s32;
    sint32 hw_s32;
    sint32 lw_s32;
    sint32 t1_s32;
    sint32 t2_s32;

    asm volatile("  neg.        %[t1], %[y]             # negate y                                  \n\
                    iselgt      %[t1], %[t1], %[y]      # choose y or -y                            \n\
                    mulhwu      %[h], %[x], %[t1]       # compute high word of multiplication       \n\
                    mullw       %[l], %[x], %[t1]       # compute low word of multiplication        \n\
                    cmpwi       cr0, %[y], 0            # compare if result is also negative        \n\
                    bge         L4F_%=                  # branch if y >= 0 else negate result       \n\
                    subfic      %[l],%[l], 0            # 2s complement of low word                 \n\
                    subfze      %[h], %[h]              # 2s complement of high word                \n\
            L4F_%=: li          %[t1], 0x7f             # load maxsint8                             \n\
                    li          %[t2], 0xffffff80       # load minsint8                             \n\
                    cmplwi      cr0, %[s], 32           # check the range of shift                  \n\
                    blt         L5F_%=                  # jump if shift < 32                        \n\
                    subi        %[x],%[s],32            # adjust shift value to discard low part    \n\
                    sraw        %[res],%[h],%[x]        # perform shift on the intermediate product \n\
                    cmpw        cr0, %[res], %[t1]      # compare (signed) res with minsint16       \n\
                    iselgt      %[res], %[t1], %[res]   # res > 0x7f ? 0x7f : res                   \n\
                    b           L3F_%=                  # jump to perform saturation                \n\
            L5F_%=: srw         %[l],%[l],%[s]          # shift low part right                      \n\
                    subfic      %[x],%[s],32            # adjust shift value                        \n\
                    slw         %[y],%[h],%[x]          # shift high part left                      \n\
                    or          %[res],%[l],%[y]        # bring high and low part together          \n\
                    sraw        %[h],%[h],%[s]          #                                           \n\
                    cmpwi       cr0, %[h], -1           # check if high word only filled with 1s    \n\
                    beq         L1F_%=                  # if result is too big return minsini32     \n\
                    cmplw       cr0, %[res], %[t1]      # compare (unsigned) res with maxsint8      \n\
                    iselgt      %[res],%[t1],%[res]     # res > 0x7f ? 0x7f : res                   \n\
                    cmpwi       cr0, %[h], 0            # check if high word only filled with 0s    \n\
                    beq         L2F_%=                  # if result is too big return maxsint32     \n\
                    iselgt      %[res], %[t1], %[t2]    # h > 0 ? t1 : t2                           \n\
                    b           L2F_%=                  # exit                                      \n\
            L1F_%=: cmpwi       cr0, %[res], 0          # compare if result is also negative        \n\
                    isellt      %[res], %[res], %[t2]   # take minsint32 or result                  \n\
            L3F_%=: cmpw        cr0, %[res], %[t2]      # compare if result is also negative        \n\
                    isellt      %[res], %[t2], %[res]   # take minsint32 or result                  \n\
            L2F_%=:                                                                                 \n\
                 ": [res]"=&b"(res_s32), [l] "=&b" (lw_s32), [h] "=&b" (hw_s32), [t1] "=&b" (t1_s32), 
                    [t2] "=&b" (t2_s32), [x] "+b" (x_value), [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u16_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;
    
    asm volatile("  li          %[r],0              # load minuint16                                    \n\
                    cmpwi       %[y], 0             # check if y <= 0                                   \n\
                    ble         L1F_%=              # exit since result will underflow                  \n\
                    mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    li          %[y], 0xffff        # load maxuint16: 0xffff                            \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L3F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L3F_%=: subfic      %[r],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[r],%[h],%[r]      # shift high part left                              \n\
                    or          %[r],%[l],%[r]      # bring high and low part togther                   \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[y]    # h == 0 ? res : maxuint16                          \n\
            L2F_%=: cmplw       cr0, %[r], %[y]     # unsigned comparison of res with maxuint16         \n\
                    iselgt      %[r], %[y], %[r]    # res > maxuint16 ? maxuint16 : res                 \n\
            L1F_%=:                                                                                     \n\
                 ": [r] "=&b" (res_u32) , [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) , [y] "+b" (y_value),
                    [x] "+b" (x_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u32_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;
    
    asm volatile("  li          %[r],0              # load minuint32                                    \n\
                    cmpwi       %[y], 0             # check if y <= 0                                   \n\
                    ble         L1F_%=              # exit since result will underflow                  \n\
                    mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L2F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L1F_%=              # jump to perform saturation                        \n\
            L2F_%=: mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    subfic      %[r],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[r],%[h],%[r]      # shift high part left                              \n\
                    or          %[r],%[l],%[r]      # bring high and low part togther                   \n\
                    li          %[x], -1            # load maxuint32                                    \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[x]    # h == 0 ? res : maxuint32                          \n\
            L1F_%=:                                                                                     \n\
                   ": [r] "=&b" (res_u32) , [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) , [x] "+b" (x_value)
                    : [s] "b" (shift), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_u32s32u8_u8_Inl(uint32 x_value, sint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;
    
    asm volatile("  li          %[r],0              # load minuint8                                     \n\
                    cmpwi       %[y], 0             # check if y less than zero                         \n\
                    ble         L1F_%=              # exit since result will underflow                  \n\
                    mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    li          %[y], 0xff          # load maxuint8: 0xff                               \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L3F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L3F_%=: subfic      %[r],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[r],%[h],%[r]      # shift high part left                              \n\
                    or          %[r],%[l],%[r]      # bring high and low part together                  \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[y]    # h == 0 ? res : maxuint8                           \n\
            L2F_%=: cmplw       cr0, %[r], %[y]     # unsigned comparison of res with maxuint16         \n\
                    iselgt      %[r], %[y], %[r]    # res > maxuint8 ? maxuint8 : res                   \n\
            L1F_%=:                                                                                     \n\
                   ": [r] "=&b" (res_u32) , [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) , [y] "+b" (y_value),
                    [x] "+b" (x_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s16_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    sint32 res_s32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    li          %[y], 0x7fff        # load maxsint16: 0x7fff                            \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L1F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[x],%[h],%[x]      # shift high part left                              \n\
                    or          %[r],%[l],%[x]      # bring high and low part together                  \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[y]    # h == 0 ? res : maxsint16                          \n\
            L2F_%=: cmplw       cr0, %[r], %[y]     # unsigned comparison of res with maxsint16         \n\
                    iselgt      %[r], %[y], %[r]    # res > maxsint16 ? maxsint16 : res                 \n\
                   ": [r]"=&b"(res_s32) , [x] "+b" (x_value), [y] "+b" (y_value), 
                      [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) : [s] "b" (shift) : "cc", "r0" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s32_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    sint32 res_s32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication         \n\
                    mullw       %[l], %[x], %[y]    # compute low word of multiplication                   \n\
                    lis         %[y], 0x7fff        # load high part of maxsint32: 0x7fff                  \n\
                    ori         %[y], %[y], 0xffff  # load low part of maxsint32:  0xffff                  \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                             \n\
                    blt         L1F_%=              # jump if shift < 32                                   \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part               \n\
                    srw.        %[r],%[h],%[x]      # perform shift on the intermediate product            \n\
                    isellt      %[r], %[y], %[r]    # r > maxsint32 ? maxsint32 : res                      \n\
                    b           L2F_%=              # jump to perform saturation                           \n\
            L1F_%=: subfic      %[x],%[s],32        # adjust shift value                                   \n\
                    srw         %[l],%[l],%[s]      # shift low part right                                 \n\
                    slw         %[x],%[h],%[x]      # shift high part left                                 \n\
                    or.         %[r],%[l],%[x]      # bring high & low part together.set lt if res > maxs32\n\
                    isellt      %[r], %[y], %[r]    # res > 0x7fff ffff ? maxsint32 : res                  \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                            \n\
                    iseleq      %[r], %[r], %[y]    # h == 0 ? res : maxsint32                             \n\
            L2F_%=:                                                                                        \n\
                   ": [r]"=&b"(res_s32) , [x] "+b" (x_value), [y] "+b" (y_value), 
                      [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) : [s] "b" (shift) : "cc", "r0" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_s8_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    sint32 res_s32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    li          %[y], 0x7f          # load maxsint8: 0x7f                               \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L1F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[r],%[h],%[x]      # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[x],%[h],%[x]      # shift high part left                              \n\
                    or          %[r],%[l],%[x]      # bring high and low part togther                   \n\
                    srw.        %[h],%[h],%[s]      # shift the high part right                         \n\
                    iseleq      %[r], %[r], %[y]    # h == 0 ? res : maxsint8                           \n\
            L2F_%=: cmplw       cr0, %[r], %[y]     # unsigned comparison of res with maxsint8          \n\
                    iselgt      %[r], %[y], %[r]    # res > maxsint8 ? maxsint8 : res                   \n\
                   ": [r]"=&b"(res_s32) , [x] "+b" (x_value), [y] "+b" (y_value), 
                      [l] "=&b" (lw_u32), [h] "=&b" (hw_u32) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u16_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    li          %[y], 0x0000ffff    # load maxuint16                                    \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L1F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[res],%[h],%[x]    # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[x],%[h],%[x]      # shift high part left                              \n\
                    or          %[x],%[l],%[x]      # bring high and low part togther                   \n\
                    srw.        %[h],%[h],%[s]      # shift out corresponding part of high value        \n\
                    iseleq      %[res], %[x], %[y]  # h==0 ? res : maxuint16                            \n\
            L2F_%=: cmplwi      cr0, %[res],0xffff  # unsigned logical compare; result in cr0           \n\
                    isellt      %[res],%[res],%[y]  # res > 0xffff ? 0xffff : res                       \n\
                  ": [res]"=&b"(res_u32), [l] "=&b" (lw_u32), [h] "=&b" (hw_u32), [x] "+b" (x_value), 
                     [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u32_Inl(uint32 x_value, uint32 y_value, uint8 shift)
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
                    li          %[x], -1            # load maxuint32                                    \n\
                    iseleq      %[res], %[y], %[x]  # h==0 ? res : maxuint32                            \n\
            L2F_%=:                                 #                                                   \n\
            ": [res]"=&b"(res_u32), [l] "=&b" (lw_u32), [h] "=&b" (hw_u32), [x] "+b" (x_value), 
                      [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_MulShRight_u32u32u8_u8_Inl(uint32 x_value, uint32 y_value, uint8 shift)
{
    uint32 res_u32;
    uint32 hw_u32;
    uint32 lw_u32;

    asm volatile("  mulhwu      %[h], %[x], %[y]    # compute high word of unsigned multiplication      \n\
                    mullw       %[l], %[x], %[y]    # compute low word of multiplication                \n\
                    li          %[y], 0x000000ff    # load maxuint8                                     \n\
                    cmplwi      cr0, %[s], 32       # check the range of shift                          \n\
                    blt         L1F_%=              # jump if shift < 32                                \n\
                    subi        %[x],%[s],32        # adjust shift value to discard low part            \n\
                    srw         %[res],%[h],%[x]    # perform shift on the intermediate product         \n\
                    b           L2F_%=              # jump to perform saturation                        \n\
            L1F_%=: subfic      %[x],%[s],32        # adjust shift value                                \n\
                    srw         %[l],%[l],%[s]      # shift low part right                              \n\
                    slw         %[x],%[h],%[x]      # shift high part left                              \n\
                    or          %[x],%[l],%[x]      # bring high and low part together                  \n\
                    srw.        %[h],%[h],%[s]      # shift out corresponding part of high value        \n\
                    iseleq      %[res], %[x], %[y]  # h==0 ? res : maxuint8                             \n\
            L2F_%=: cmplwi      cr0, %[res],0xff    # unsigned logical compare; result in cr0           \n\
                    isellt      %[res],%[res],%[y]  # res < 0xff ? res : 0xff                           \n\
                  ": [res]"=&b"(res_u32),  [l] "=&b" (lw_u32), [h] "=&b" (hw_u32), [x] "+b" (x_value), 
                     [y] "+b" (y_value) : [s] "b" (shift) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 1     30.04.2015 NDI1COB
 *   constraint r changed to b
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   Hightec review findings correction
 * 
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Fix for Errata4461
 * 
 * AR40.8.1.0; 1     28.08.2014 MRE1COB
 *   ReviewPointsCorrected
 * 
 * AR40.8.1.0; 0     25.08.2014 MRE1COB
 *   BMW_Request for shift upto 64 for MulShiftRight services
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.7.3.0; 1     20.06.2014 MRE1COB
 *   corrected for wrong return value
 * 
 * AR40.7.3.0; 0     20.06.2014 MRE1COB
 *   MPCCommon implementation for 
 *   16-bit & 8-bit variants
 * 
 * AR40.7.0.0; 0     15.01.2014 MRE1COB
 *   Correction for Errata 3828
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxMPCCommon_Mul_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCOMMON_MUL_INL_H */
#endif
