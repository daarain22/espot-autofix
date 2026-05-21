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
 * $Name______:rba_MfxMPCCommon_Div_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCOMMON_DIV_INL_H
#define RBA_MFXMPCCOMMON_DIV_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCommon_Prv_Div_s16s16_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_s16s16_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_s16s16_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_s16s16_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_s16u16_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_s16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_s32s16_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_s32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_Div_s32s32_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_s32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_s32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_Div_s32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_s32u16_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_s32u32_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_s32u32_s32_Inl
 * rba_MfxMPCCommon_Prv_Div_s32u32_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_s32u32_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_s32u32_u32_Inl
 * rba_MfxMPCCommon_Prv_Div_s32u32_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_s8s8_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_s8s8_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_s8u8_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_s8u8_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_u16s16_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_u16s16_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_u16u16_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_u32s32_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_u32s32_s32_Inl
 * rba_MfxMPCCommon_Prv_Div_u32s32_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_u32s32_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_u32s32_u32_Inl
 * rba_MfxMPCCommon_Prv_Div_u32s32_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u16_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u16_u32_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u32_s16_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u32_s32_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u32_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u32_u16_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u32_u32_Inl
 * rba_MfxMPCCommon_Prv_Div_u32u32_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_u8s8_s8_Inl
 * rba_MfxMPCCommon_Prv_Div_u8s8_u8_Inl
 * rba_MfxMPCCommon_Prv_Div_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s16u16_u16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s32s16_s16_Inl(sint32 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s32u16_u16_Inl(sint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s32u32_s16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_s32u32_s32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s32u32_s8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s32u32_u16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_s32u32_u32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s32u32_u8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s8u8_u8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u32u16_u16_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_u32u16_u32_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_u8s8_s8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s16u16_u16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s32s16_s16_Inl(sint32 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  mcrxr       cr4                 # clear XER[32-35]                  \n\
                    divwo.      %[t], %[x], %[y]    # t=x/y; affect OV SO flags         \n\
                    li          %[r], 0x00007fff    # load maxsint16 into variable r    \n\
                    bns         L1F_%=              # branch if no SO                   \n\
                    xor         %[t], %[x], %[y]    # xor signs to obtain result sign   \n\
                    srwi        %[t], %[t], 31      # fetch sign bit of result          \n\
                    add         %[r], %[r], %[t]    # saturate based on special case    \n\
                    b           L2F_%=              # exit                              \n\
            L1F_%=: li          %[y], 0xffff8000    # load minsint16 into variable y    \n\
                    cmpw        cr0, %[t], %[y]     # compare (signed) t with minsint16 \n\
                    isellt      %[t], %[y], %[t]    # t < 0x8000 ? 0x8000 : t           \n\
                    cmpw        cr0, %[t], %[r]     # compare (signed) t with maxsint16 \n\
                    iselgt      %[r],%[r],%[t]      # t > 0x7fff ? 0x7fff : t           \n\
            L2F_%=:                                                                     \n\
                    ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32), [y] "+b" (y_value)
                     : [x] "b" (x_value) : "cc", "xer" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("  mcrxr       cr4                 # clear XER[32-35]                  \n\
                    divwo.      %[r], %[x], %[y]    # r=x/y; affect OV SO flags         \n\
                    bns         L1F_%=              # exit if no SO                     \n\
                    cmpwi       cr0, %[y], -1       # check y = -1                      \n\
                    lis         %[r],0x7fff         # load high part of maxsint32       \n\
                    ori         %[r],%[r],0xffff    # load low part of maxsint32        \n\
                    xor         %[y], %[x], %[y]    # xor signs to obtain result sign   \n\
                    srwi        %[y], %[y], 31      # fetch sign bit of result          \n\
                    add         %[r], %[r], %[y]    # saturate based on special case    \n\
            L1F_%=: ": [r] "=&b" (res_s32), [y] "+b" (y_value) : [x] "b" (x_value) : "cc", "xer" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  mcrxr       cr4                 # clear XER[32-35]                  \n\
                    divwo.      %[t], %[x], %[y]    # t=x/y; affect OV SO flags         \n\
                    li          %[r], 0x0000007f    # load maxsint8 into variable r     \n\
                    bns         L1F_%=              # branch if no SO                   \n\
                    xor         %[t], %[x], %[y]    # xor signs to obtain result sign   \n\
                    srwi        %[t], %[t], 31      # fetch sign bit of result          \n\
                    add         %[r], %[r], %[t]    # saturate based on special case    \n\
                    b           L2F_%=              # exit                              \n\
            L1F_%=: li          %[y], 0xffffff80    # load minsint8 into variable y     \n\
                    cmpw        cr0, %[t], %[y]     # compare (signed) t with minsint8  \n\
                    isellt      %[t], %[y], %[t]    # t < 0x80 ? 0x80 : t               \n\
                    cmpw        cr0, %[t], %[r]     # compare (signed) t with maxsint8  \n\
                    iselgt      %[r],%[r],%[t]      # t > 0x7f ? 0x7f : t               \n\
            L2F_%=:                                                                     \n\
                    ": [r] "=&b" (res_s32), [t] "=&b" (temp_s32), [y] "+b" (y_value)
                     : [x] "b" (x_value) : "cc", "xer" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  xor.        %[r], %[x], %[y]    # xor inputs to obtain sign of result \n\
                    li          %[r],0              # load r with zero                    \n\
                    blt         L1F_%=              # exit if r < 0                       \n\
                    li          %[r],0xffff         # load maxuint16                      \n\
                    cmpwi       cr0, %[y],0         # signed logical compare              \n\
                    beq         L1F_%=              # exit if y is zero                   \n\
                    bgt         L2F_%=              # perform x/y if both x & y > 0       \n\
                    neg         %[x],%[x]           # negate x & y since x < 0 and y < 0  \n\
                    neg         %[y],%[y]           #                                     \n\
            L2F_%=: divwu       %[x], %[x], %[y]    # r = x/y;                            \n\
                    cmplwi      cr0, %[x], 0xffff   # unsigned logical compare            \n\
                    isellt      %[r],%[x],%[r]      # r = q < 0xffff ? q : 0xffff         \n\
            L1F_%=:                                                                       \n\
                  ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" ); 

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    /* 13 - 29 cycles */
    asm volatile("  xor.        %[r], %[x], %[y]    # xor inputs to obtain sign of result \n\
                    li          %[r],0              # load r with zero                    \n\
                    blt         L1F_%=              # exit if r < 0                       \n\
                    li          %[r],-1             # load r with maxuint32               \n\
                    cmpwi       cr0, %[y],0         # signed logical compare              \n\
                    beq         L1F_%=              # exit if y is zero                   \n\
                    bgt         L2F_%=              # exit if y is positive               \n\
                    neg         %[x],%[x]           # negate x & y since x < 0 and y < 0  \n\
                    neg         %[y],%[y]           #                                     \n\
            L2F_%=: divwu       %[r], %[x], %[y]    # q = x/y;                            \n\
            L1F_%=:                                                                       \n\
                  ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) 
                   : : "cc" ); 

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    /* 15 - 31 cycles */
    asm volatile("  xor.        %[r], %[x], %[y]    # xor inputs to obtain sign of result \n\
                    li          %[r],0              # load r with zero                    \n\
                    blt         L1F_%=              # exit if r < 0                       \n\
                    li          %[r],0xff           # load maxuint8                       \n\
                    cmpwi       cr0, %[y],0         # signed logical compare              \n\
                    beq         L1F_%=              # exit if y is zero                   \n\
                    bgt         L2F_%=              # perform x/y if both x & y > 0       \n\
                    neg         %[x],%[x]           # negate x & y since x < 0 and y < 0  \n\
                    neg         %[y],%[y]           #                                     \n\
            L2F_%=: divwu       %[x], %[x], %[y]    # r = x/y;                            \n\
                    cmplwi      cr0, %[x],0xff      # unsigned logical compare            \n\
                    isellt      %[r],%[x],%[r]      # r = q < 0xff ? q : 0xff             \n\
            L1F_%=:                                                                       \n\
                  ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) : : "cc" ); 

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s32u16_u16_Inl(sint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_s32u32_s16_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  li      %[r], 0x00007fff    # load maxsint16                    \n\
                    li      %[t], 0xffff8000    # load minsint16                    \n\
                    cmpwi   cr0, %[y], 0        # check the range of y              \n\
                    blt     L2F_%=              # branch since y < maxsint32        \n\
                    bgt     L1F_%=              # branch since y > maxsint32        \n\
                    cmpwi   cr0, %[x], 0        # y is zero                         \n\
                    isellt  %[r], %[t], %[r]    # x < 0 ? minsint16 ? : maxsint16   \n\
                    b       L3F_%=              # exit                              \n\
            L2F_%=: lis     %[t], 0x8000        # load minsint32  or maxsint32 + 1  \n\
                    li      %[r], 0             # load zero                         \n\
                    cmpw    cr0, %[x], %[t]     # check if x is minsint32           \n\
                    bne     L3F_%=              # if not exit since x/y is zero     \n\
                    li      %[t], -1            # load -1                           \n\
                    cmpw    cr0, %[y], %[x]     # check if y is maxsint32 + 1       \n\
                    iseleq  %[r], %[t], %[r]    # minsint32 / maxsint32+1 is -1     \n\
                    b       L3F_%=              # exit                              \n\
            L1F_%=: divw    %[y], %[x], %[y]    # signed division                   \n\
                    cmpw    cr0, %[y], %[r]     # check for overflow                \n\
                    iselgt  %[r], %[r], %[y]    # x/y > maxsint16 ? maxsint16 : x/y \n\
                    cmpw    cr0, %[r], %[t]     # check for underflow               \n\
                    isellt  %[r], %[t], %[r]    # x/y < minsint16 ? minsint16 : x/y \n\
            L3F_%=:                             #                                   \n\
                  ": [r]"=&b"(res_s32), [t] "=&b" (temp_u32), [y] "+b" (y_value) : [x] "b" (x_value)
                   : "cc" );
                   
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_s32u32_s32_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  lis     %[t], 0x8000        # load minsint32 into variable t    \n\
                    not     %[r], %[t]          # load maxsint32 into variable r    \n\
                    cmpwi   cr0, %[y], 0        # check the range of y              \n\
                    blt     L2F_%=              # branch since y <= maxsint32       \n\
                    bgt     L1F_%=              # branch since y > maxsint32        \n\
                    cmpwi   cr0, %[x], 0        # y is zero                         \n\
                    isellt  %[r], %[t], %[r]    # x < 0 ? minsint32 ? : maxsint32   \n\
                    b       L3F_%=              # exit                              \n\
            L2F_%=: li      %[r], 0             # load zero                         \n\
                    cmpw    cr0, %[x], %[t]     # check if x is minsint32           \n\
                    bne     L3F_%=              # if not exit since x/y is zero     \n\
                    li      %[t], -1            # load -1                           \n\
                    cmpw    cr0, %[y], %[x]     # check if y is maxsint32 + 1       \n\
                    iseleq  %[r], %[t], %[r]    # minsint32 / maxsint32+1 is -1     \n\
                    b       L3F_%=              # exit                              \n\
            L1F_%=: divw    %[r], %[x], %[y]    # signed division                   \n\
            L3F_%=:                             #                                   \n\
                  ": [r]"=&b"(res_s32), [t] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value) 
                   : "cc" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s32u32_s8_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  li      %[r], 0x0000007f    # load maxsint8                     \n\
                    li      %[t], 0xffffff80    # load minsint8                     \n\
                    cmpwi   cr0, %[y], 0        # check the range of y              \n\
                    blt     L2F_%=              # branch since y < 0                \n\
                    bgt     L1F_%=              # branch since y > 0                \n\
                    cmpwi   cr0, %[x], 0        # If x is zero                      \n\
                    isellt  %[r], %[t], %[r]    # x < 0 ? minsint8 ? : maxsint8     \n\
                    b       L3F_%=              # exit                              \n\
            L2F_%=: lis     %[t], 0x8000        # load minsint32 or maxsint32 + 1   \n\
                    li      %[r], 0             # load zero                         \n\
                    cmpw    cr0, %[x], %[t]     # check if x is minsint32           \n\
                    bne     L3F_%=              # if not exit since x/y is zero     \n\
                    li      %[t], -1            # load -1                           \n\
                    cmpw    cr0, %[y], %[x]     # check if y is maxsint32 + 1       \n\
                    iseleq  %[r], %[t], %[r]    # minsint32 / maxsint32+1 is -1     \n\
                    b       L3F_%=              # exit                              \n\
            L1F_%=: divw    %[y], %[x], %[y]    # signed division                   \n\
                    cmpw    cr0, %[y], %[r]     # check for overflow                \n\
                    iselgt  %[r], %[r], %[y]    # x/y > maxsint8 ? maxsint8 : x/y   \n\
                    cmpw    cr0, %[r], %[t]     # check for underflow               \n\
                    isellt  %[r], %[t], %[r]    # x/y < minsint8 ? minsint8 : x/y   \n\
            L3F_%=:                             #                                   \n\
                  ": [r]"=&b"(res_s32), [t] "=&b" (temp_u32), [y] "+b" (y_value) : [x] "b" (x_value)
                   : "cc" );
                   
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);                   
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_s32u32_u16_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0              # load r with zero                \n\
                    cmpwi       cr0, %[x], 0x0      # check if x is negative          \n\
                    blt         L1F_%=              # return minuint16                \n\
                    li          %[r],0xffff         # r = maxuint16                   \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is zero              \n\
                    beq         L1F_%=              # return maxuint16                \n\
                    divwu       %[x], %[x], %[y]    # x/y                             \n\
                    cmplwi      cr0, %[x], 0xffff   # check uint16 range              \n\
                    isellt      %[r],%[x],%[r]      # x/y < 0xffff ? x/y : 0xffff     \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_s32u32_u32_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0              # load r with zero                \n\
                    cmpwi       cr0, %[x], 0x0      # check if x is zero              \n\
                    blt         L1F_%=              # return minuint32                \n\
                    li          %[r], -1            # load maxuint32                  \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is zero              \n\
                    beq         L1F_%=              # return maxuint32                \n\
                    divwu       %[r], %[x], %[y]    # x/y                             \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s32u32_u8_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0              # load r with zero                \n\
                    cmpwi       cr0, %[x], 0x0      # check if x is negative          \n\
                    blt         L1F_%=              # return minuint8                 \n\
                    li          %[r],0xff           # r = maxuint8                    \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is zero              \n\
                    beq         L1F_%=              # return maxuint8                 \n\
                    divwu       %[x], %[x], %[y]    # x/y                             \n\
                    cmplwi      cr0, %[x],0xff      # check uint8 range               \n\
                    isellt      %[r],%[x],%[r]      # x/y < 0xff ? x/y : 0xff         \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_s8u8_u8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_u32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32  res_s32;
    sint32  temp_s32;

    asm volatile("  li          %[r],0x7fff         # load maxsint16                \n\
                    cmpwi       cr0, %[y], 0x0      # check the range of y          \n\
                    beq         L1F_%=              # return maxsint16              \n\
                    neg         %[t], %[y]          # negate y and keep it in r     \n\
                    isellt      %[y], %[t], %[y]    # select -y if y < 0            \n\
                    divwu       %[y], %[x], %[y]    # unsigned division x/y         \n\
                    bgt         L2F_%=              # branch since y > 0            \n\
                    li          %[t],0xffff8000     # load minsint16                \n\
                    cmplw       cr0, %[y], %[r]     # check if x / (-y) > maxsint16 \n\
                    iselgt      %[y],%[t],%[y]      # if yes then minsint16         \n\
                    neg         %[r], %[y]          # negate to obtain actual sign  \n\
                    b           L1F_%=              # exit                          \n\
            L2F_%=: cmplw       cr0, %[y], %[r]     # check if res > maxsint16      \n\
                    isellt      %[r],%[y], %[r]     # saturate if needed            \n\
            L1F_%=:                                                                 \n\
                  ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32), [y] "+b" (y_value) : [x] "b" (x_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  lis         %[t],0x8000         # load minsint32                            \n\
                    not         %[r],%[t]           # load maxsint32                            \n\
                    cmpwi       cr0, %[y], 0x0      # check the range of y                      \n\
                    beq         L1F_%=              # return maxsint32                          \n\
                    bgt         L2F_%=              # branch since y > 0                        \n\
                    neg         %[y], %[y]          # negate y to make it positive              \n\
                    divwu.      %[y], %[x], %[y]    # unsigned division                         \n\
                    isellt      %[y], %[t], %[y]    # if x / (-y) > maxsint32 then minsint32    \n\
                    neg         %[r], %[y]          # negate to obtain actual sign              \n\
                    b           L1F_%=              # exit                                      \n\
            L2F_%=: divwu.      %[y], %[x], %[y]    # unsigned division                         \n\
                    isellt      %[r],%[r], %[y]     # if x / y > maxsint32 then maxsint32       \n\
            L1F_%=:                                                                             \n\
                  ": [r]"=&b"(res_s32), [t] "=&b" (temp_s32), [y] "+b" (y_value) : [x] "b" (x_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32  res_s32;
    sint32  temp_s32;

    asm volatile("  li          %[r],0x7f           # load maxsint8                 \n\
                    cmpwi       cr0, %[y], 0x0      # check the range of y          \n\
                    beq         L1F_%=              # return maxsint8               \n\
                    neg         %[t], %[y]          # negate y and keep it in r     \n\
                    isellt      %[y], %[t], %[y]    # select -y if y < 0            \n\
                    divwu       %[y], %[x], %[y]    # unsigned division x/y         \n\
                    bgt         L2F_%=              # branch since y > 0            \n\
                    li          %[t],0xffffff80     # load minsint8                 \n\
                    cmplw       cr0, %[y], %[r]     # check if x / (-y) > maxsint8  \n\
                    iselgt      %[y],%[t],%[y]      # if yes then minsint8          \n\
                    neg         %[r], %[y]          # negate to obtain actual sign  \n\
                    b           L1F_%=              # exit                          \n\
            L2F_%=: cmplw       cr0, %[y], %[r]     # check if res > maxsint8       \n\
                    isellt      %[r],%[y], %[r]     # saturate if needed            \n\
            L1F_%=:                                                                 \n\
                  ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32), [y] "+b" (y_value) : [x] "b" (x_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0x0            # load r with minuint8            \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is negative          \n\
                    blt         L1F_%=              # exit since underflow            \n\
                    li          %[r],0xffff         # load r with maxuint16           \n\
                    beq         L1F_%=              # exit since division by zero     \n\
                    divwu       %[x], %[x], %[y]    # unsigned division x/y           \n\
                    cmplw       cr0, %[x], %[r]     # check result for overflow       \n\
                    isellt      %[r],%[x],%[r]      # saturate if overflow occurs     \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0x0            # load r with minuint32           \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is negative          \n\
                    blt         L1F_%=              # exit since underflow            \n\
                    li          %[r],-1             # load r with maxuint32           \n\
                    beq         L1F_%=              # exit since division by zero     \n\
                    divwu       %[r], %[x], %[y]    # unsigned division x/y           \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0x0            # load r with minuint8            \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is negative          \n\
                    blt         L1F_%=              # exit since underflow            \n\
                    li          %[r],0xff           # load r with maxuint8            \n\
                    beq         L1F_%=              # exit since division by zero     \n\
                    divwu       %[x], %[x], %[y]    # unsigned division x/y           \n\
                    cmplw       cr0, %[x], %[r]     # check result for overflow       \n\
                    isellt      %[r],%[x],%[r]      # saturate if overflow occurs     \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u32u16_u16_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_u32u16_u32_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_u32u32_u32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Div_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile("  li          %[r],0x7fff         # load maxsint16                  \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is zero              \n\
                    beq         L1F_%=              # return maxsint16 in case x/0    \n\
                    divwu       %[x], %[x], %[y]    # x/y                             \n\
                    cmplwi      cr0, %[x],0x7fff    # sint16 range limit              \n\
                    isellt      %[r],%[x],%[r]      # x/y < 0x7fff ? x/y : 0x7fff     \n\
            L1F_%=:                                                                   \n\
                 ": [r]"=&b"(res_s32), [x] "+b" (x_value)  : [y] "b" (y_value): "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Div_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    
    asm volatile("  lis         %[r],0x7fff         # load high part of maxsint32       \n\
                    ori         %[r],%[r],0xffff    # load low part of maxsint32        \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is zero                \n\
                    beq         L1F_%=              # return maxsint32 if x/0           \n\
                    divwu       %[x], %[x], %[y]    # x/y                               \n\
                    cmplw       cr0, %[x], %[r]     # compare with maxsint32            \n\
                    isellt      %[r], %[x], %[r]    # saturate if quotient > maxsint32  \n\
            L1F_%=:                                                                     \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile("  li          %[r],0x7f           # load maxsint8                   \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is zero              \n\
                    beq         L1F_%=              # return maxsint8 in case x/0     \n\
                    divwu       %[x], %[x], %[y]    # compute x/y                     \n\
                    cmplwi      cr0, %[x],0x7f      # sint8 range limit               \n\
                    isellt      %[r], %[x], %[r]    # x/y < 0x7f ? x/y : 0x7f         \n\
            L1F_%=:                                                                   \n\
                 ": [r] "=&b" (res_s32), [x] "+b" (x_value) : [y] "b" (y_value): "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Div_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r], 0x0000ffff        # load maxuint16              \n\
                    cmpwi       cr0, %[y], 0x0          # check if y is zero          \n\
                    beq         L1F_%=                  # return maxuint16 if x/0     \n\
                    divwu       %[x], %[x], %[y]        # x/y                         \n\
                    cmplwi      cr0, %[x], 0x0000ffff   # compare with maxuint16      \n\
                    isellt      %[r], %[x], %[r]        # r < 0xffff ? r : 0xffff     \n\
            L1F_%=:                                                                   \n\
                  ": [r] "=&b" (res_u32), [x] "+b" (x_value) :  [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Div_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li        %[r], -1              # load maxuint32                    \n\
                    cmpwi     cr0, %[y], 0x0        # check if y is zero                \n\
                    beq       L1F_%=                # exit in case of division by zero  \n\
                    divwu     %[r], %[x], %[y]      # x/y                               \n\
            L1F_%=:                                 #                                   \n\
                   ": [r] "=&b" (res_u32) :  [x] "b" (x_value), [y] "b" (y_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r], 0xff          # load maxuint8                     \n\
                    cmpwi       cr0, %[y],0x0       # check if y is zero                \n\
                    beq         L1F_%=              # return maxuint8 in case x/0       \n\
                    divwu       %[x], %[x], %[y]    # x/y                               \n\
                    cmplwi      cr0, %[x], 0xff     # check if x/y > 0xff               \n\
                    isellt      %[r], %[x], %[r]    # r > 0xff ? 0xff : r               \n\
            L1F_%=:                                                                     \n\
                  ": [r] "=&b" (res_u32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Div_u8s8_s8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_u32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Div_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCommon_Prv_Div_u32u32_u8_Inl(x_value, y_value));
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
 * End of header file: $Name______:rba_MfxMPCCommon_Div_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCOMMON_DIV_INL_H */
#endif
