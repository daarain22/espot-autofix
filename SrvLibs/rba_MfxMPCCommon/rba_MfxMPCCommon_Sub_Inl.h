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
 * $Name______:rba_MfxMPCCommon_Sub_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCOMMON_SUB_INL_H
#define RBA_MFXMPCCOMMON_SUB_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCommon_Prv_AbsDiff_s16s16_u16_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_s16s16_u8_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s8_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u16_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u32_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u8_Inl
 * rba_MfxMPCCommon_Prv_AbsDiff_u8u8_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s16s16_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_s16s16_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s16s16_u16_Inl
 * rba_MfxMPCCommon_Prv_Sub_s16s16_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s16u16_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32s32_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32u32_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32u32_s32_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32u32_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32u32_u16_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32u32_u32_Inl
 * rba_MfxMPCCommon_Prv_Sub_s32u32_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s8s8_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_s8u8_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u16s16_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u16s16_u16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u16u16_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u16u16_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u16u16_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32s32_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32u32_s16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32u32_s32_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32u32_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32u32_u16_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32u32_u32_Inl
 * rba_MfxMPCCommon_Prv_Sub_u32u32_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u8s8_u8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u8u8_s8_Inl
 * rba_MfxMPCCommon_Prv_Sub_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_u8u8_u8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s32u32_s16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_s32u32_s32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s32u32_s8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_s32u32_u16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_s32u32_u32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_s32u32_u8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u16u16_s16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u16u16_s8_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u16u16_u8_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u8u8_s8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" cmp     cr0, %[x], %[y]      # signed comparison of x & y    \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x       \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x       \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                   \n\
                   li       %[x],0x7fff         # load maxsint16                \n\
                   cmplw    cr0, %[r], %[x]     # check if result is negative   \n\
                   iselgt   %[r], %[x], %[r]    # take maxsint16 otherwise      \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" cmp      cr0, %[x], %[y]     # signed comparison of x & y    \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x       \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x       \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                   \n\
                   lis      %[x],0x7fff         # load high part of maxsint32   \n\
                   ori      %[x],%[x],0xffff    # load low part of maxsint32    \n\
                   cmplw    cr0, %[r], %[x]     # check if result is negative   \n\
                   iselgt   %[r], %[x], %[r]    # take maxsint32 otherwise      \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" cmp      cr0, %[x], %[y]     # signed comparison of x & y    \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x       \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x       \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                   \n\
                   li       %[x], 0x7f          # load maxsint8                 \n\
                   cmplw    cr0, %[r], %[x]     # check if result is negative   \n\
                   iselgt   %[r], %[x], %[r]    # take maxsint8 otherwise       \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile(" cmp      cr0, %[x], %[y]      # signed comparison of x & y       \n\
                   isellt   %[r], %[y], %[x]     # x < y ? r <- y : r <- x          \n\
                   iselgt   %[x], %[y], %[x]     # x > y ? x <- y : x <- x          \n\
                   subf.    %[r], %[x], %[r]     #     |x - y|                      \n\
                   cmplwi    cr0,  %[r], 0xFFFF  # compare result for saturation    \n\
                   li       %[x], 0xFFFF         # load maxu16: 0xffff              \n\
                   isellt   %[r], %[r], %[x]     # r > maxu16 : maxu16 : r          \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile(" cmp      cr0, %[x], %[y]     # signed comparison of x & y    \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x       \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x       \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                   \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile(" cmp      cr0, %[x], %[y]     # signed comparison of x & y                  \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x                     \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x                     \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                                 \n\
                   cmplwi    cr0,  %[r], 0xFF   # compare result for saturation               \n\
                   li       %[x], 0xFF          # load maxu8: 0xff                            \n\
                   isellt   %[r], %[r], %[x]    # r > maxu8 : maxu8 : r                       \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
       uint32 res_u32;
       uint32 temp_u32;
       
       asm volatile("     li       %[t], 0xffff        # load temp_u32 with Maxuint16                                             \n\
                          cmpwi    cr0,  %[y],   0     # y is Negative?                                                           \n\
                          blt      cr0, L1F_%=         # Exit if y is Positive                                                    \n\
                          cmplw    cr0,  %[x], %[y]    # y is Negative?                                                           \n\
                          iselgt   %[r], %[x], %[y]    # x < y ? r <- t : r <- r                                                  \n\
                          iselgt   %[x], %[y], %[x]    # x < y ? r <- t : r <- r                                                  \n\
                          subf     %[r], %[x], %[r]    # x - y                                                                    \n\
                          b        L2F_%=              # branch to saturation                                                     \n\
        L1F_%=:           subf     %[r], %[y], %[x]    # x - y                                                                    \n\
                          cmplw    cr0, %[x], %[r]     # compare the result with anyone of the inputs to check to detect overflow \n\
                          iselgt   %[r], %[t], %[r]    # load maxu32: 0xffff if overflow occurs                                   \n\
        L2F_%=:           cmplw    cr0, %[t], %[r]     # compare the result with Maxuint16                                        \n\
                          iselgt   %[r], %[r], %[t]    # Saturate to Maxuint16 if the result is greater than Maxuint16            \n\
                   ": [r]"=b"(res_u32), [t]"=&b"(temp_u32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
     return ((uint16)res_u32);
}


/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
       uint32 res_u32;
       asm volatile("     cmpwi    cr0,  %[y],   0     # y is Negative?                                                           \n\
                          blt      cr0, L1F_%=         # Exit if y is Positive                                                    \n\
                          cmplw    cr0,  %[x], %[y]    # y is Negative?                                                           \n\
                          iselgt   %[r], %[x], %[y]    # x < y ? r <- t : r <- r                                                  \n\
                          iselgt   %[x], %[y], %[x]    # x < y ? r <- t : r <- r                                                  \n\
                          subf    %[r], %[x], %[r]     # x - y                                                                    \n\
                          b       L2F_%=               # branch to end                                                            \n\
        L1F_%=:           subf    %[r], %[y], %[x]     # x - y                                                                    \n\
                          li       %[y], -1            # load Maxuint32                                                           \n\
                          cmplw    cr0, %[x], %[r]     # compare the result with anyone of the inputs to check to detect overflow \n\
                          iselgt   %[r], %[y], %[r]    # load Maxuint32: 0xffffffff if overflow occurs                            \n\
        L2F_%=:                                                                                                                   \n\
                   ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
     return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
       uint32 res_u32;
       uint32 temp_u32;
       
       asm volatile("     li       %[t], 0xff           # load temp_u32 with Maxuint16                                              \n\
                          cmpwi    cr0,  %[y],   0      # y is Negative?                                                            \n\
                          blt      cr0, L1F_%=          # Exit if y is Positive                                                     \n\
                          cmplw    cr0,  %[x], %[y]     # y is Negative?                                                            \n\
                          iselgt   %[r], %[x], %[y]     # x < y ? r <- t : r <- r                                                   \n\
                          iselgt   %[x], %[y], %[x]     # x < y ? r <- t : r <- r                                                   \n\
                          subf     %[r], %[x], %[r]     # x - y                                                                     \n\
                          b        L2F_%=               # branch to saturation                                                      \n\
        L1F_%=:           subf     %[r], %[y], %[x]     # x - y                                                                     \n\
                          cmplw    cr0,  %[x], %[r]     # compare the result with anyone of the inputs to check to detect overflow  \n\
                          iselgt   %[r], %[t], %[r]     # load maxu32: 0xffff if overflow occurs                                    \n\
        L2F_%=:           cmplw    cr0,  %[t], %[r]     # compare the result with Maxuint8                                          \n\
                          iselgt   %[r], %[r], %[t]     # Saturate to Maxuint8  if the result is greater than Maxuint16             \n\
                   ": [r]"=&b"(res_u32), [t]"=&b"(temp_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
     return ((uint8)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" cmpl     cr0, %[x], %[y]     # unsigned comparison of x & y  \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x       \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x       \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                   \n\
                   li       %[x],0xffff         # load maxuint16                \n\
                   cmpli    cr0,%[r],0xffff     # unsigned logical compare      \n\
                   isellt   %[r],%[r],%[x]      # r > 0xffff ? 0xffff : r       \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" cmpl     cr0, %[x], %[y]     # unsigned comparison of x & y  \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x       \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x       \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                   \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" cmpl     cr0, %[x], %[y]     # unsigned comparison of x & y  \n\
                   isellt   %[r], %[y], %[x]    # x < y ? r <- y : r <- x       \n\
                   iselgt   %[x], %[y], %[x]    # x > y ? x <- y : x <- x       \n\
                   subf     %[r], %[x], %[r]    #     |x - y|                   \n\
                   li       %[x], 0xff          # load maxuint8                 \n\
                   cmpli    cr0, %[r], 0xff     # unsigned logical compare      \n\
                   isellt   %[r], %[r], %[x]    # r > 0xff ? 0xff : r           \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_AbsDiff_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_AbsDiff_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/


LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_s16_Inl(x_value, y_value));
}



/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile(" mcrxr      cr4                 # clear content of XER                          \n\
                   subfo.     %[t], %[y], %[x]    # t = x-y; update OV SO and CR0                 \n\
                   li         %[y], 0x7fff        # load maxsint16 in variable y                  \n\
                   li         %[x], 0xffff8000    # load minsint16 in variable x                  \n\
                   isellt     %[r], %[y], %[x]    # r = t < 0 ? maxsint16 : minsint16             \n\
                   bso        L1F_%=              # branch if summary overflow                    \n\
                   cmpw       %[t], %[x]          # compare (signed)t with minsint16              \n\
                   isellt     %[t], %[x], %[t]    # t = t < 0x8000 ? 0x8000 : t                   \n\
                   cmpw       %[t], %[y]          # compare (signed)t with maxsint16              \n\
                   iselgt     %[r], %[y], %[t]    # r = t > 0x7fff ? 0x7fff : t                   \n\
          L1F_%=: ": [r]"=b"(res_s32), [t]"=b"(temp_s32), [x] "+b" (x_value), [y] "+b" (y_value) 
                 : : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("  mcrxr       cr4                 # clear content of XER                          \n\
                    subfo.      %[r], %[y], %[x]    # x-y; set overflow flag & CR0                  \n\
                    lis         %[x], 0x8000        # load x with minsint32: 0x8000 0000            \n\
                    not         %[y], %[x]          # load y with maxsint32: 0x7fff ffff            \n\
                    isellt      %[x], %[y], %[x]    # r < 0 ? maxsint32 : minsint32                 \n\
                    isel        %[r], %[x], %[r], 3 # select r or x based on summary overflow flag  \n\
                    ": [r]"=b" (res_s32), [x] "+b" (x_value), [y] "+b" (y_value) 
                    : : "cc", "xer");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_s32;

    asm volatile(" mcrxr      cr4                 # clear content of XER                     \n\
                   subfo.     %[t], %[y], %[x]    # t = x-y; update OV SO and CR0            \n\
                   li         %[y],0x7f           # load maxsint8 in variable y              \n\
                   li         %[x], 0xffffff80    # load minsint8 in variable x              \n\
                   isellt     %[r], %[y], %[x]    # r = t < 0 ? maxsint8 : minsint8          \n\
                   bso        L1F_%=              # branch if summary overflow               \n\
                   cmpw       %[t], %[x]          # compare (signed)t with minsint8          \n\
                   isellt     %[t], %[x], %[t]    # t = t < 0x80 ? 0x80 : t                  \n\
                   cmpw       %[t], %[y]          # compare (signed)t with maxsint8          \n\
                   iselgt     %[r], %[y], %[t]    # r = t > 0x7f ? 0x7f : t                  \n\
          L1F_%= : ": [r]"=b"(res_s32), [t]"=b"(temp_s32), [x] "+b" (x_value), [y] "+b" (y_value)
                  : : "cc", "xer");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}
/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subf     %[r], %[y], %[x]    # r = x - y                 \n\
                   cmpw     cr0, %[x], %[y]     # detect underflow (x < y)  \n\
                   li       %[x],0x0            # load minuint16            \n\
                   isellt   %[r], %[x], %[r]    # x < y ? 0 : r             \n\
                   li       %[x], 0xffff        # load maxuint16            \n\
                   cmpli    cr0,%[r],0xffff     # unsigned logical cmp      \n\
                   iselgt   %[r],%[x],%[r]      # r > 0xffff ? 0xffff : r   \n\
                 ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value): "cc" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subf     %[r], %[y], %[x]    # r = x - y                 \n\
                   cmpw     cr0, %[x], %[y]     # detect underflow (x < y)  \n\
                   li       %[x],0x0            # load minuint32            \n\
                   iselgt   %[r], %[r], %[x]    # x > y ? r : 0             \n\
               ": [r]"=&b"(res_u32), [x] "+b" (x_value) :  [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subf     %[r], %[y], %[x]    # r = x - y                 \n\
                   cmpw     cr0, %[x], %[y]     # detect underflow (x < y)  \n\
                   li       %[x],0x0            # load minuint8             \n\
                   isellt   %[r], %[x], %[r]    # x < y ? 0 : r             \n\
                   li       %[x], 0xff          # load maxuint8             \n\
                   cmpli    cr0,%[r],0xff       # unsigned logical cmp      \n\
                   iselgt   %[r],%[x],%[r]      # r > 0xff ? 0xff : r       \n\
                 ": [r]"=&b"(res_u32), [x] "+b" (x_value) :  [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_s32u32_s16_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp1_u32;
    uint32 temp2_u32;
    
    asm volatile(" li       %[t1],0xffff8000    # load minsint16                        \n\
                   sub      %[r], %[x], %[y]    # r = x - y                             \n\
                   cmpwi    cr0, %[x], 0        # check the range of x                  \n\
                   bge      L1F_%=              # branch if x >= 0                      \n\
                   cmpw     cr0, %[r], %[x]     # detect underflow (r > x)              \n\
                   iselgt   %[r], %[t1], %[r]   # underflow saturation                  \n\
                   b        L3F_%=              # branch                                \n\
            L1F_%=: cmplw     cr0, %[y], %[x]   # check if (y > x)                      \n\
                   ble      L2F_%=              #                                       \n\
                   cmpwi     cr0, %[r], 0       # Check if r > 0                        \n\
                   iselgt   %[r], %[t1], %[r]   # if true then saturate to minsint16    \n\
            L2F_%=: li       %[t2], 0x7fff      # load maxsint16                        \n\
                   cmpw     cr0, %[r], %[t2]    # check if r > maxsint16                \n\
                   iselgt   %[r], %[t2], %[r]   # if true then saturate to maxsint16    \n\
            L3F_%=: cmpw     cr0, %[r], %[t1]   # check if res < minsint16              \n\
                   isellt   %[r], %[t1], %[r]   # underflow saturation                  \n\
                 ": [r]"=&b"(res_s32), [t1]"=&b"(temp1_u32), [t2]"=b"(temp2_u32) : [x] "b" (x_value), [y] "b" (y_value)
                  : "cc" );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_s32u32_s32_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;
        
    asm volatile(" lis      %[t],0x8000         # load minsint32                        \n\
                   sub      %[r], %[x], %[y]    # r = x - y                             \n\
                   cmpwi    cr0, %[x], 0        # check the range of x                  \n\
                   bge      L1F_%=              # branch if x >= 0                      \n\
                   cmpw     cr0, %[r], %[x]     # detect underflow (r > x)              \n\
                   iselgt   %[r], %[t], %[r]    # underflow saturation                  \n\
                   b        L3F_%=              # exit                                  \n\
            L1F_%=: cmplw     cr0, %[y], %[x]   # check if (y > x) and r > 0            \n\
                   ble      L3F_%=              #                                       \n\
                   cmpwi     cr0, %[r], 0       #                                       \n\
                   iselgt   %[r], %[t], %[r]    # if true then saturate to minsint32    \n\
            L3F_%=:                                                                     \n\
                 ": [r]"=&b"(res_s32), [t]"=&b"(temp_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s32u32_s8_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp1_u32;
    uint32 temp2_u32;
    
    asm volatile(" li       %[t1],0xffffff80    # load minsint8                         \n\
                   sub      %[r], %[x], %[y]    # r = x - y                             \n\
                   cmpwi    cr0, %[x], 0        # check the range of x                  \n\
                   bge      L1F_%=              # branch if x >= 0                      \n\
                   cmpw     cr0, %[r], %[x]     # detect underflow (r > x)              \n\
                   iselgt   %[r], %[t1], %[r]   # underflow saturation                  \n\
                   b        L3F_%=              # branch                                \n\
           L1F_%=: cmplw    cr0, %[y], %[x]     # check if (y > x) and r > 0            \n\
                   ble      L2F_%=              #                                       \n\
                   cmpwi    cr0, %[r], 0        #                                       \n\
                   iselgt   %[r], %[t1], %[r]   # if true then saturate to minsint8     \n\
           L2F_%=: li       %[t2], 0x7f         # load maxsint8                         \n\
                   cmpw     cr0, %[r], %[t2]    # check if r > maxsint8                 \n\
                   iselgt   %[r], %[t2], %[r]   # if true then saturate to maxsint8     \n\
           L3F_%=: cmpw     cr0, %[r], %[t1]    # check if res < minsint8               \n\
                   isellt   %[r], %[t1], %[r]   # underflow saturation                  \n\
                 ": [r]"=&b"(res_s32), [t1]"=&b"(temp1_u32), [t2]"=b"(temp2_u32) : [x] "b" (x_value), [y] "b" (y_value)
                  : "cc" );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_s32u32_u16_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;
    
    asm volatile(" li       %[r],0x0            # load minuint16                    \n\
                   cmpwi    cr0, %[x], 0        # check the range of x              \n\
                   ble      L1F_%=              # exit since underflow              \n\
                   cmplw    cr0, %[x], %[y]     # check if x <= y                   \n\
                   ble      L1F_%=              # exit since underflow              \n\
                   sub      %[r], %[x], %[y]    # r = x - y                         \n\
                   li       %[t],0xffff         # load maxuint16                    \n\
                   cmplw    cr0, %[r], %[t]     # overflow check (x > maxuint16)    \n\
                   isellt   %[r], %[r], %[t]    # saturate if needed                \n\
            L1F_%=:                                                                 \n\
                 ": [r]"=&b"(res_u32), [t]"=b"(temp_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_s32u32_u32_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    
    asm volatile(" li       %[r],0x0            # load minuint32            \n\
                   cmpwi    cr0, %[x], 0        # check the range of x      \n\
                   ble      L1F_%=              # exit since underflow      \n\
                   cmplw    cr0, %[x], %[y]     # check if x <= y           \n\
                   ble      L1F_%=              # exit since underflow      \n\
                   sub      %[r], %[x], %[y]    # r = x - y                 \n\
            L1F_%=:                                                         \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_s32u32_u8_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;
        
    asm volatile(" li       %[r],0x0            # load minuint8                     \n\
                   cmpwi    cr0, %[x], 0        # check the range of x              \n\
                   ble      L1F_%=              # exit since underflow              \n\
                   cmplw    cr0, %[x], %[y]     # check if x <= y                   \n\
                   ble      L1F_%=              # exit since underflow              \n\
                   sub      %[r], %[x], %[y]    # r = x - y                         \n\
                   li       %[t],0xff           # load maxuint8                     \n\
                   cmplw    cr0, %[r], %[t]     # overflow check (x > maxuint8)     \n\
                   isellt   %[r], %[r], %[t]    # saturate if needed                \n\
            L1F_%=:                                                                 \n\
                 ": [r]"=&b"(res_u32), [t]"=b"(temp_u32): [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}


/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}
/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}
/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_u32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u16u16_s16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_u32u32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u16u16_s8_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_u32u32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u16u16_u8_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;
        
    asm volatile("  li       %[t],0x7fff        # load maxsint16                    \n\
                    sub      %[r], %[x], %[y]   # r = x - y                         \n\
                    cmpwi    cr0, %[y], 0       # check the range of y              \n\
                    bge      L1F_%=             # branch if y >= 0                  \n\
                    cmplw    cr0, %[r], %[x]    # detect overflow (r < x)           \n\
                    isellt   %[r], %[t], %[r]   # overflow saturation               \n\
                    b        L2F_%=             # branch to check overflow          \n\
            L1F_%=:  cmplw   cr0, %[x], %[y]    # check if x >= y                   \n\
                    bge      L2F_%=             # branch                            \n\
                    li       %[t],0xffff8000    # load minsint16                    \n\
                    cmpw     cr0, %[r], %[t]    # detect underflow (r < minsint16)  \n\
                    isellt   %[r], %[t], %[r]   # underflow saturation              \n\
                    b        L3F_%=             # exit                              \n\
            L2F_%=:  cmplw   cr0, %[r], %[t]    # detect overflow (r > maxsint16)   \n\
                    iselgt   %[r], %[t], %[r]   # overflow saturation               \n\
            L3F_%=:                                                                 \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_u32)
                  : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
    
    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;
        
    asm volatile("  lis      %[t],0x8000        # load minsint32                    \n\
                    not      %[t], %[t]         # obtain maxsint32                  \n\
                    sub      %[r], %[x], %[y]   # r = x - y                         \n\
                    cmpwi    cr0, %[y], 0       # check the range of y              \n\
                    bge      L1F_%=             # branch if y >= 0                  \n\
                    cmplw    cr0, %[r], %[x]    # detect overflow (r < x)           \n\
                    isellt   %[r], %[t], %[r]   # overflow saturation               \n\
                    b        L2F_%=             # branch to check overflow          \n\
            L1F_%=: cmplw    cr0, %[x], %[y]    # check if x > y                    \n\
                    ble      L3F_%=             # if not exit                       \n\
            L2F_%=: cmplw    cr0, %[r], %[t]    # detect overflow (r > maxsint16)   \n\
                    iselgt   %[r], %[t], %[r]   # overflow saturation               \n\
            L3F_%=:                                                                 \n\
                 ": [r]"=&b"(res_s32), [t]"=&b"(temp_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;
        
    asm volatile("  li       %[t],0x7f          # load maxsint8                     \n\
                    sub      %[r], %[x], %[y]   # r = x - y                         \n\
                    cmpwi    cr0, %[y], 0       # check the range of y              \n\
                    bge      L1F_%=             # branch if y >= 0                  \n\
                    cmplw    cr0, %[r], %[x]    # detect overflow (r < x)           \n\
                    isellt   %[r], %[t], %[r]   # overflow saturation               \n\
                    b        L2F_%=             # branch to check overflow          \n\
            L1F_%=: cmplw    cr0, %[x], %[y]    # check if x >= y                   \n\
                    bge      L2F_%=             # branch                            \n\
                    li       %[t],0xffffff80    # load minsint8                     \n\
                    cmpw     cr0, %[r], %[t]    # detect underflow (r < minsint8)   \n\
                    isellt   %[r], %[t], %[r]   # underflow saturation              \n\
                    b       L3F_%=              # exit                              \n\
            L2F_%=: cmplw    cr0, %[r], %[t]    # detect overflow (r > maxsint8)    \n\
                    iselgt   %[r], %[t], %[r]   # overflow saturation               \n\
            L3F_%=:                                                                 \n\
                 ": [r] "=&b" (res_s32), [t] "=&b" (temp_u32)
                  : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;
        
    asm volatile("  li       %[t],0xffff        # load maxuint16                    \n\
                    sub      %[r], %[x], %[y]   # r = x - y                         \n\
                    cmpwi    cr0, %[y], 0       # check the range of y              \n\
                    bge      L1F_%=             # branch if y >= 0                  \n\
                    cmplw    cr0, %[r], %[x]    # detect overflow (r < x)           \n\
                    isellt   %[r], %[t], %[r]   # overflow saturation               \n\
                    b        L2F_%=             # branch to check overflow          \n\
            L1F_%=: cmplw    cr0, %[r], %[x]    # detect underflow (r > x)          \n\
                    iselgt   %[r], %%r0, %[r]   # return zero if underflow occurs   \n\
            L2F_%=: cmplw    cr0, %[r], %[t]    # detect overflow (r > maxuint16)   \n\
                    iselgt   %[r], %[t], %[r]   # overflow saturation               \n\
                 ": [r]"=&b"(res_u32), [t]"=&b"(temp_u32): [x] "b" (x_value), [y] "b" (y_value) : "cc", "r0" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;
        
    asm volatile("  sub      %[r], %[x], %[y]   # r = x - y                         \n\
                    cmpwi    cr0, %[y], 0       # check the range of y              \n\
                    bge      L1F_%=             # branch if y >= 0                  \n\
                    li       %[t],-1            # load maxuint32                    \n\
                    cmplw    cr0, %[r], %[x]    # detect overflow (r < x)           \n\
                    isellt   %[r], %[t], %[r]   # overflow saturation               \n\
                    b        L2F_%=             # exit                              \n\
            L1F_%=: cmplw    cr0, %[r], %[x]    # detect underflow (r > x)          \n\
                    iselgt   %[r], %%r0, %[r]   # return zero if underflow occurs   \n\
            L2F_%=:                                                                 \n\
                 ": [r]"=&b"(res_u32), [t]"=&b"(temp_u32): [x] "b" (x_value), [y] "b" (y_value) : "cc", "r0" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;
        
    asm volatile("  li       %[t],0xff          # load maxuint8                     \n\
                    sub      %[r], %[x], %[y]   # r = x - y                         \n\
                    cmpwi    cr0, %[y], 0       # check the range of y              \n\
                    bge      L1F_%=             # branch if y >= 0                  \n\
                    cmplw    cr0, %[r], %[x]    # detect overflow (r < x)           \n\
                    isellt   %[r], %[t], %[r]   # overflow saturation               \n\
                    b        L2F_%=             # branch to check overflow          \n\
            L1F_%=:  cmplw    cr0, %[r], %[x]   # detect underflow (r > x)          \n\
                    iselgt   %[r], %%r0, %[r]   # return zero if underflow occurs   \n\
            L2F_%=:  cmplw    cr0, %[r], %[t]   # detect overflow (r > maxuint8)    \n\
                    iselgt   %[r], %[t], %[r]   # overflow saturation               \n\
                 ": [r]"=&b"(res_u32), [t]"=&b"(temp_u32): [x] "b" (x_value), [y] "b" (y_value) : "cc", "r0" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Sub_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile(" cmplw    %[x], %[y]          # compare x with y                  \n\
                   bgt      L1F_%=              # branch if x > y                   \n\
                   subf.    %[x], %[x], %[y]    # sub = y - x, since y > x          \n\
                   neg      %[y],%[x]           # res = -sub                        \n\
                   li       %[r], 0x8000        # load minsint16                    \n\
                   cmplwi   cr0,%[x],0x8000     # set LT if sub > maxsint16         \n\
                   isellt   %[r], %[y], %[r]    # sub < maxsint16 ? res : minsint16 \n\
                   b        L2F_%=              # exit                              \n\
           L1F_%=: li       %[r], 0x7fff        # load maxsint16                    \n\
                   subf     %[x], %[y], %[x]    # res = x - y                       \n\
                   cmplwi   cr0,%[x],0x7fff     # unsigned logical compare          \n\
                   isellt   %[r], %[x], %[r]    # res < maxsint16 ? res : maxsint16 \n\
           L2F_%=:                                                                  \n\
               ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Sub_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile(" cmplw    %[x], %[y]          # compare x with y                      \n\
                   lis      %[r], 0x8000        # load minsint32                        \n\
                   bgt      L1F_%=              # branch if x > y                       \n\
                   subf.    %[x], %[x], %[y]    # sub = y-x; set LT,if y-x > maxsint32  \n\
                   neg      %[y],%[x]           # res = -sub                            \n\
                   isellt   %[r], %[r], %[y]    # sub > maxsint32 ? minsint32 : res     \n\
                   b        L2F_%=              # exit                                  \n\
           L1F_%=: not      %[r],%[r]           # load maxsint32                        \n\
                   subf.    %[x], %[y], %[x]    # sub = x-y                             \n\
                   isellt   %[r], %[r], %[x]    # sub > 0x7fff ffff ? maxsint32 : sub   \n\
           L2F_%=:                                                                      \n\
               ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile(" cmplw    %[x], %[y]          # compare x with y                  \n\
                   bgt      L1F_%=              # branch if x > y                   \n\
                   subf.    %[x], %[x], %[y]    # sub = y - x, since y > x          \n\
                   neg      %[y],%[x]           # res = -sub                        \n\
                   li       %[r], 0x80          # load minsint8                     \n\
                   cmplwi   cr0,%[x],0x80       # set LT if x < minsint8            \n\
                   isellt   %[r], %[y], %[r]    # sub < minsint8 ? res : minsint8   \n\
                   b        L2F_%=              # exit                              \n\
           L1F_%=: li       %[r], 0x7f          # load maxsint8                     \n\
                   subf     %[x], %[y], %[x]    # res = x - y                       \n\
                   cmplwi   cr0,%[x],0x7f       # unsigned logical compare          \n\
                   isellt   %[r], %[x], %[r]    # res < maxsint8 ? res : maxsint8   \n\
           L2F_%=:                                                                  \n\
               ": [r]"=b"(res_s32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Sub_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subf     %[r], %[y], %[x]    # x-y                       \n\
                   cmpl     cr0, %[x], %[y]     # detect underflow          \n\
                   li       %[x], 0             # load minuint16            \n\
                   isellt   %[r], %[x], %[r]    # r < 0 ? 0 : r             \n\
                   li       %[x], 0xffff        # load maxuint16            \n\
                   cmpli    cr0,%[r],0xffff     # unsigned logical cmp      \n\
                   iselgt   %[r],%[x],%[r]      # r > 0xffff ? 0xffff : r   \n\
                ": [r]"=&b"(res_u32), [x] "+b" (x_value) :  [y] "b" (y_value): "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Sub_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subf     %[r], %[y], %[x]    # x-y               \n\
                   cmpl     cr0, %[x], %[y]     # detect underflow  \n\
                   isellt   %[r], %%r0, %[r]      # r < 0 ? 0 : r     \n\
                  ": [r]"=&b"(res_u32) :  [x] "b" (x_value), [y] "b" (y_value) : "cc", "r0" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subf     %[r], %[y], %[x]    # x-y                  \n\
                   cmpl     cr0, %[x], %[y]     # detect underflow     \n\
                   li       %[x], 0             # load minuint8        \n\
                   isellt   %[r], %[x], %[r]    # r < 0 ? 0 : r        \n\
                   li       %[x],0xff           # load maxuint8        \n\
                   cmpli    cr0,%[r],0xff       # unsigned logical cmp \n\
                   iselgt   %[r],%[x],%[r]      # r > 0xff ? 0xff : r  \n\
                ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Sub_u8u8_s8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_u32u32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Sub_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Sub_u32u32_u8_Inl(x_value, y_value));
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
 * AR40.7.3.0; 0     20.06.2014 MRE1COB
 *   MPCCommon implementation for 
 *   16-bit & 8-bit variants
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
 * AR40.5.0.0; 1     09.01.2013 VKA2FE
 *   Common MPC specific implementations for Mfx (Fixed Point Math Routines 
 *   Library)
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxMPCCommon_Sub_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCOMMON_SUB_INL_H */
#endif
