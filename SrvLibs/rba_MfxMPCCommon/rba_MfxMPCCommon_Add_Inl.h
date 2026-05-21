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
 * $Name______:rba_MfxMPCCommon_Add_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCOMMON_ADD_INL_H
#define RBA_MFXMPCCOMMON_ADD_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
*
 * rba_MfxMPCCommon_Prv_Add_s16s16_s16_Inl
* rba_MfxMPCCommon_Prv_Add_s16s16_s8_Inl
* rba_MfxMPCCommon_Prv_Add_s16s16_u16_Inl
* rba_MfxMPCCommon_Prv_Add_s16s16_u8_Inl
* rba_MfxMPCCommon_Prv_Add_s32s32_s16_Inl
* rba_MfxMPCCommon_Prv_Add_s32s32_s32_Inl
* rba_MfxMPCCommon_Prv_Add_s32s32_s8_Inl
* rba_MfxMPCCommon_Prv_Add_s32s32_u16_Inl
* rba_MfxMPCCommon_Prv_Add_s32s32_u32_Inl
* rba_MfxMPCCommon_Prv_Add_s32s32_u8_Inl
* rba_MfxMPCCommon_Prv_Add_s8s8_s8_Inl
* rba_MfxMPCCommon_Prv_Add_s8s8_u8_Inl
* rba_MfxMPCCommon_Prv_Add_u16s16_s16_Inl
* rba_MfxMPCCommon_Prv_Add_u16s16_u16_Inl
* rba_MfxMPCCommon_Prv_Add_u16u16_u16_Inl
* rba_MfxMPCCommon_Prv_Add_u32s32_s16_Inl
* rba_MfxMPCCommon_Prv_Add_u32s32_s32_Inl
* rba_MfxMPCCommon_Prv_Add_u32s32_s8_Inl
* rba_MfxMPCCommon_Prv_Add_u32s32_u16_Inl
* rba_MfxMPCCommon_Prv_Add_u32s32_u32_Inl
* rba_MfxMPCCommon_Prv_Add_u32s32_u8_Inl
* rba_MfxMPCCommon_Prv_Add_u32u32_s16_Inl
* rba_MfxMPCCommon_Prv_Add_u32u32_s32_Inl
* rba_MfxMPCCommon_Prv_Add_u32u32_s8_Inl
* rba_MfxMPCCommon_Prv_Add_u32u32_u16_Inl
* rba_MfxMPCCommon_Prv_Add_u32u32_u32_Inl
* rba_MfxMPCCommon_Prv_Add_u32u32_u8_Inl
* rba_MfxMPCCommon_Prv_Add_u8s8_s8_Inl
* rba_MfxMPCCommon_Prv_Add_u8s8_u8_Inl
* rba_MfxMPCCommon_Prv_Add_u8u8_u8_Inl
*
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Add_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Add_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Add_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Add_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Add_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Add_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_u8s8_s8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  mcrxr       cr4                 # clear xer register                \n\
                    addco.      %[t], %[x], %[y]    # t=x+y; update OV SO and CR0       \n\
                    li          %[x], 0x7fff        # load maxsint16 in variable x      \n\
                    li          %[y], 0xffff8000    # load minsint16 in variable y      \n\
                    isellt      %[r], %[x], %[y]    # r = t < 0 ? maxsint16 : minsint16 \n\
                    bso         cr0, L1F_%=         # exit if summary overflow          \n\
                    cmpw        cr0, %[t], %[y]     # compare (signed) t with minsint16 \n\
                    isellt      %[t], %[y], %[t]    # t = t < 0x8000 ? 0x8000 : t       \n\
                    cmpw        cr0, %[t], %[x]     # compare (signed) t with maxsint16 \n\
                    iselgt     %[r], %[x], %[t]     # r = t > 0x7fff ? 0x7fff : t       \n\
            L1F_%=:                                                                     \n\
                ": [r]"=b"(res_s32), [y] "+b" (y_value), [x] "+b" (x_value), [t] "=b" (temp_u32)
                 : : "cc" , "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}


/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Add_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("  mcrxr       cr4                  # clear xer                                           \n\
                    addco.      %[r], %[x], %[y]     # x+y; set overflow flag & CR0                        \n\
                    lis         %[x], 0x8000         # load x with minsint32: 0x8000 0000                  \n\
                    not         %[y], %[x]           # load y with maxsint32: 0x7fff ffff                  \n\
                    isellt      %[x], %[y], %[x]     # r < 0 ? maxsint32 : minsint32                       \n\
                    isel        %[r], %[x], %[r], 3  # if summary overflow flag is set select [x] else [r] \n\
                ": [r]"=b"(res_s32), [y] "+b" (y_value), [x] "+b" (x_value)
                 : : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  mcrxr       cr4                 # clear xer register                \n\
                    addco.      %[t], %[x], %[y]    # t=x+y; update OV SO and CR0       \n\
                    li          %[x], 0x7f          # load maxsint8  in variable x      \n\
                    li          %[y], 0xffffff80    # load minsint8  in variable y      \n\
                    isellt      %[r], %[x], %[y]    # r = t < 0 ? maxsint8  : minsint8  \n\
                    bso         cr0, L1F_%=         # exit if summary overflow          \n\
                    cmpw        cr0, %[t], %[y]     # compare (signed) t with minsint8  \n\
                    isellt      %[t], %[y], %[t]    # t = t < 0x80   ? 0x80 : t         \n\
                    cmpw        cr0, %[t], %[x]     # compare (signed) t with maxsint8  \n\
                    iselgt     %[r], %[x], %[t]     # r = t > 0x7f ? 0x7f : t           \n\
            L1F_%=:                                                                     \n\
                 ": [r]"=b"(res_s32), [y] "+b" (y_value), [x] "+b" (x_value), [t] "=b" (temp_u32) 
                  : : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 tmp_u32;

    asm volatile("  mcrxr       cr4                 # clear xer register                    \n\
                    addco.      %[t], %[x], %[y]    # t=x+y; update OV SO and CR0           \n\
                    li          %[x], 0xffff        # load maxuint16                        \n\
                    li          %[y], 0             # load minuint16                        \n\
                    isellt      %[r], %[x], %[y]    # r=t>maxsint32 ? maxuint16 : minuint16 \n\
                    bso         cr0, L1F_%=         # exit if summary overflow              \n\
                    isellt      %[t], %[y], %[t]    # t = t < 0 ? 0 : t                     \n\
                    cmpw        cr0, %[t], %[x]     # compare (signed) r with maxuint16     \n\
                    iselgt      %[r], %[x], %[t]    # r = t > 0xffff ? 0xffff : t           \n\
            L1F_%=:                                                                         \n\
                ": [r]"=b"(res_u32), [t]"=b"(tmp_u32), [y] "+b" (y_value), [x] "+b" (x_value)
                 : : "cc" , "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Add_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  mcrxr       cr4                 # clear xer register                    \n\
                    addco.      %[r], %[x], %[y]    # x+y; set overflow flag,update CR0     \n\
                    li          %[y], 0             # load minuint32                        \n\
                    isellt      %[x], %[y], %[r]    # SO = 0, LT = 1, then x = 0            \n\
                    iselgt      %[y], %[y], %[r]    # SO = 1, GT = 1 then y = 0             \n\
                    isel        %[r], %[y], %[x], 3 # choose the result based on SO         \n\
                 ": [r]"=b"(res_u32), [y] "+b" (y_value), [x] "+b" (x_value)
                  : : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 tmp_u32;

    asm volatile("  mcrxr       cr4                 # clear xer register                    \n\
                    addco.      %[t], %[x], %[y]    # t=x+y; update OV SO and CR0           \n\
                    li          %[x], 0xff          # load maxuint8                         \n\
                    li          %[y], 0             # load minuint8                         \n\
                    isellt      %[r], %[x], %[y]    # r=t>maxsint32 ? maxuint8 : minuint8   \n\
                    bso         cr0, L1F_%=         # branch if summary overflow            \n\
                    isellt      %[t], %[y], %[t]    # t = t < 0 ? 0 : t                     \n\
                    cmpw        cr0, %[t], %[x]     # compare (signed) t with maxuint8      \n\
                    iselgt      %[r], %[x], %[t]    # r = t > 0xff ? 0xff : t               \n\
            L1F_%=:                                                                         \n\
                ": [r]"=b"(res_u32), [t]"=b"(tmp_u32), [y] "+b" (y_value), [x] "+b" (x_value): : "cc", "xer"  );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_u32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_u32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  add         %[r], %[x], %[y]       # x+y                    \n\
                    li          %[temp], 0x7fff        # load maxsint16         \n\
                    cmpw        cr0, %[r], %[y]        # detect overflow        \n\
                    isellt      %[r], %[temp], %[r]    # res < y ? Max : res    \n\
                    cmpwi       cr0, %[r], 0x7fff      # detect overflow        \n\
                    iselgt      %[r], %[temp], %[r]    # res > max ? max : res  \n\
                    li          %[temp], 0xffff8000    # load minsint16         \n\
                    cmpwi       cr0, %[r], 0xffff8000  # detect underflow       \n\
                    isellt      %[r], %[temp], %[r]    # res < min ? min : res  \n\
                ": [r]"=&b"(res_s32), [temp] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                 : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Add_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  add         %[r], %[x], %[y]      # x+y                         \n\
                    li          %[temp], -1           # load maxuint32              \n\
                    srwi        %[temp], %[temp], 1   # load maxsint32              \n\
                    cmpw        cr0, %[r], %[y]       # detect overflow (r < y)     \n\
                    isellt      %[r], %[temp], %[r]   # res < y ? Max : res         \n\
                ": [r]"=&b"(res_s32), [temp] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                 : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  add         %[r], %[x], %[y]      # x+y                     \n\
                    li          %[temp], 0x7f         # load maxsint8           \n\
                    cmpw        cr0, %[r], %[y]       # detect overflow (r < y) \n\
                    isellt      %[r], %[temp], %[r]   # res < y ? Max : res     \n\
                    cmpwi       cr0, %[r], 0x7f       # detect overflow         \n\
                    iselgt      %[r], %[temp], %[r]   # res > max ? max : res   \n\
                    li          %[temp], 0xffffff80   # load minsint8           \n\
                    cmpwi       cr0, %[r], 0xffffff80 # detect underflow        \n\
                    isellt      %[r], %[temp], %[r]   # res < min ? min : res   \n\
                ": [r]"=&b"(res_s32), [temp] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                 : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile("  add         %[r], %[x], %[y]    # x+y                           \n\
                    li          %[temp], 0xffff     # load maxuint16                \n\
                    cmpwi       cr0, %[y], 0        # check sign of y               \n\
                    blt         cr0, L1F_%=         # branch if negative            \n\
                    cmplw       cr0, %[r], %[x]     # detect overflow               \n\
                    isellt      %[r], %[temp], %[r] # res < x ? maxuint16 : res     \n\
                    b           L2F_%=              # branch for OV                 \n\
            L1F_%=: neg         %[y], %[y]          # find -y                       \n\
                    cmplw       cr0, %[x], %[y]     # detect underflow (x < y)      \n\
                    bgt         cr0, L2F_%=         # branch for OV                 \n\
                    li          %[r], 0             # load minuint16                \n\
            L2F_%=: cmplwi      cr0, %[r], 0xffff   # Compare with Max              \n\
                    iselgt      %[r], %[temp], %[r] # res < Max ? res : Max         \n\
                ": [r]"=&b"(res_u32), [y] "+b" (y_value), [temp] "=&b" (temp_u32) : [x] "b" (x_value)
                 : "cc" );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Add_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile("  add         %[r], %[x], %[y]       # x+y                        \n\
                    cmpwi       cr0, %[y], 0           # check sign of y            \n\
                    blt         cr0, L1F_%=            # branch if negative         \n\
                    cmplw       cr0, %[r], %[x]        # detect underflow           \n\
                    li          %[temp], -1            # load maxuint32             \n\
                    isellt      %[r], %[temp], %[r]    # res < x ? maxuint32 : res  \n\
                    b           L2F_%=                 # exit                       \n\
            L1F_%=: neg         %[y], %[y]             # find -y                    \n\
                    cmplw       cr0, %[x], %[y]        # detect underflow (x < y)   \n\
                    bgt         cr0, L2F_%=            # branch for OV              \n\
                    li          %[r], 0                # load minuint16             \n\
            L2F_%=:                                    # Next Instruction           \n\
                ": [r]"=&b"(res_u32), [y] "+b" (y_value), [temp] "=&b" (temp_u32) :  [x] "b" (x_value)
                 : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile("  add         %[r], %[x], %[y]    # x+y                       \n\
                    li          %[temp], 0xff       # load maxuint8             \n\
                    cmpwi       cr0, %[y], 0        # check sign of y           \n\
                    blt         cr0, L1F_%=         # branch if negative        \n\
                    cmplw       cr0, %[r], %[x]     # detect underflow          \n\
                    isellt      %[r], %[temp], %[r] # res < x ? maxuint8 : res  \n\
                    b           L2F_%=              # branch for OV             \n\
            L1F_%=: neg         %[y], %[y]          # find -y                   \n\
                    cmplw       cr0, %[x], %[y]     # detect underflow (x < y)  \n\
                    bgt         cr0, L2F_%=         # branch for OV             \n\
                    li          %[r], 0             # load minuint8             \n\
            L2F_%=: cmplwi      cr0, %[r], 0xff     # Compare with Max          \n\
                    iselgt      %[r], %[temp], %[r] # res < Max ? res : Max     \n\
                ": [r]"=&b"(res_u32), [y] "+b" (y_value), [temp] "=&b" (temp_u32) : [x] "b" (x_value)
                 : "cc" );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Add_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile("  add         %[r], %[x], %[y]    # x+y                           \n\
                    cmpl        cr0, %[r], %[y]     # detect overflow               \n\
                    li          %[x], 0x7fff        # load maxsint16                \n\
                    isellt      %[r], %[x], %[r]    # r < y ? maxsint16 : r         \n\
                    cmplwi      cr0, %[r],0x7fff    # compare r with maxsint16      \n\
                    iselgt      %[r],%[x],%[r]      # r > maxsint16 ? maxsint16 : r \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value): "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Add_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile("  add         %[r], %[x], %[y]    # x+y                           \n\
                    lis         %[y], 0x7fff        # load high part of maxsint32   \n\
                    ori         %[y], %[y], 0xffff  # load low part of maxsint32    \n\
                    cmpl        cr0, %[r], %[x]     # detect overflow               \n\
                    isellt      %[r], %[y], %[r]    # r < x ? maxsint32 : r         \n\
                    cmplw       cr0, %[r],%[y]      # compare r with maxsint32      \n\
                    isellt      %[r],%[r],%[y]      # r < maxsint32 ? r : maxsint32 \n\
                  ": [r]"=&b"(res_s32), [y] "+b" (y_value) : [x] "b" (x_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile("  add         %[r], %[x], %[y]    # x+y                           \n\
                    cmpl        cr0, %[r], %[y]     # detect overflow               \n\
                    li          %[x], 0x7f          # load maxsint8                 \n\
                    isellt      %[r], %[x], %[r]    # r < y ? maxsint8 : r          \n\
                    cmplwi      cr0, %[r],0x7f      # compare r with maxsint8       \n\
                    iselgt      %[r],%[x],%[r]      # r > maxsint8 ? maxsint8 : r   \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Add_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile("  add         %[r], %[x], %[y]    # x+y                       \n\
                    cmpl        cr0, %[x], %[r]     # detect underflow          \n\
                    li          %[t], 0xffff        # load maxuint16            \n\
                    iselgt      %[r], %[t], %[r]    # res > 0 ? res : 0         \n\
                    cmplwi      cr0, %[r],0xffff    # result in cr0             \n\
                    iselgt      %[r],%[t],%[r]      # r > 0xffff ? 0xffff : r   \n\
                  ": [r]"=&b"(res_u32), [t] "=b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Add_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  add         %[r], %[x], %[y]    # x+y                   \n\
                    cmpl        cr0, %[x], %[r]     # detect overflow       \n\
                    li          %[x], -1            # load maxuint32        \n\
                    iselgt      %[r], %[x], %[r]    # res > 0 ? res : 0     \n\
                 ": [r]"=b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;

    asm volatile(" add         %[r], %[x], %[y]    # x+y                   \n\
                   cmpl        cr0, %[x], %[r]     # detect Overflow       \n\
                   li          %[t], 0xff          # load maxuint8         \n\
                   iselgt      %[r], %[t], %[r]    # res > 0 ? res : 0     \n\
                   cmplwi      cr0, %[r],0xff      # unsigned compare      \n\
                   iselgt      %[r],%[t],%[r]      # r > 0xff ? 0xff : r   \n\
                   ": [r]"=&b"(res_u32), [t] "=b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Add_u8s8_s8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_u32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_u32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Add_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Add_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   Hightec review findings correction
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.7.2.0; 1     28.05.2014 MRE1COB
 *   BMW_Phase2 Delivery
 * 
 * AR40.7.2.0; 0     28.05.2014 MRE1COB
 *   Mfx_Sources_BMW_Phase2
 * 
 * AR40.6.1.0; 1     28.10.2013 MRE1COB
 *   Final Sources
 * 
 * AR40.6.1.0; 0     28.10.2013 MRE1COB
 *   Sources for Review
 * 
 * AR40.6.0.0; 0     17.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.1; 0     08.07.2013 MRE1COB
 *   Correction for Errata 3565
 * 
 * AR40.5.0.0; 1     09.01.2013 VKA2FE
 *   Common MPC specific implementations for Mfx (Fixed Point Math Routines 
 *   Library)
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxMPCCommon_Add_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCOMMON_ADD_INL_H */
#endif

