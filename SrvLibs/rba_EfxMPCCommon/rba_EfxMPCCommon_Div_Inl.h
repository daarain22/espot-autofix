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
 * $Namespace_:\Comp\rba_EfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_EfxMPCCommon_Div_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXMPCCOMMON_DIV_INL_H
#define RBA_EFXMPCCOMMON_DIV_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxMPCCommon_Prv_Div_s64s32_s32_Inl
 * rba_EfxMPCCommon_Prv_Div_s64s32_u32_Inl
 * rba_EfxMPCCommon_Prv_Div_s64u32_s32_Inl
 * rba_EfxMPCCommon_Prv_Div_s64u32_u32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 
/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    Efx_sint64u temp_s64_un;
    sint32 res_s32;
    uint32 i_u32;
    uint32 sign_u32;
    uint32 t1_u32;
    uint32 t2_u32;

    temp_s64_un.s64 = x_value;

    asm volatile("  xor     %[sign], %H[X_s64], %[Y_s32]# XOR Opern to get the resultant sign               \n\
                    srwi    %[sign], %[sign], 31        # fetch sign bit                                    \n\
                    cmpwi   cr0, %[Y_s32],0             # check if y is zero                                \n\
                    beq     L4F_%=                      # return max/minsint32                              \n\
                    neg     %[t1], %[Y_s32]             # negate y                                          \n\
                    isellt  %[Y_s32], %[t1], %[Y_s32]   # negate y                                          \n\
                    cmpwi   cr0, %H[X_s64], 0           # check if x is negative                            \n\
                    beq     L2F_%=                      # x is zero                                         \n\
                    bgt     L1F_%=                      # x is positive                                     \n\
                    subfic  %L[X_s64], %L[X_s64], 0     # since x < 0, take 2's complement to make x +ve    \n\
                    subfze  %H[X_s64], %H[X_s64]        #                                                   \n\
            L1F_%=: cmpl    cr0, %H[X_s64], %[Y_s32]    # high word > y -> maxuint32                        \n\
                    bge     cr0, L4F_%=                 # exit                                              \n\
                    li      %[i],32                     # load 32 for max # iterations                      \n\
                    li      %[res],0                    # result = 0                                        \n\
                    b       L3FB_%=                     # perform 64 bit division                           \n\
            L2F_%=: divwu   %[res], %L[X_s64],%[Y_s32]  # perform 32 bit division                           \n\
                    b       L6F_%=                      # exit                                              \n\
            L3FB_%=: cntlzw  %[t1], %H[X_s64]           # leading zeroes of high word of dividend           \n\
                    cmplw   cr0, %[t1], %[i]            # compare with #bits of dividend to be processed    \n\
                    iselgt  %[t1], %[i], %[t1]          # to guarantee only dividend bits to be processed   \n\
                    subf    %[i], %[t1], %[i]           # adjust remaining dividend bits                    \n\
                    slw     %H[X_s64],%H[X_s64],%[t1]   # shift high part left                              \n\
                    subfic  %[t2], %[t1], 32            # t2 = 32 - clz                                     \n\
                    srw     %[t2], %L[X_s64], %[t2]     # shift low part right                              \n\
                    slw     %L[X_s64], %L[X_s64], %[t1] # keep remaining bits of low part of dividend       \n\
                    or      %H[X_s64], %H[X_s64], %[t2] # put new dividend together                         \n\
                    slw     %[res],%[res],%[t1]         # shift result accordingly                          \n\
                    divwu   %[t2], %H[X_s64], %[Y_s32]  # perform the division                              \n\
                    or      %[res],%[res],%[t2]         # append new result                                 \n\
                    mullw   %[t2],%[t2], %[Y_s32]       # compute the rest by modulo                        \n\
                    subfc   %H[X_s64],%[t2],%H[X_s64]   # compute the dividend for next iteration           \n\
                    cmpwi   %[i], 0                     # check if dividend is already processed            \n\
                    bne     L3FB_%=                     # if not loop                                       \n\
            L6F_%=: cmpwi   %[res], 0                   # check if result > maxsint32                       \n\
                    blt     L4F_%=                      # branch to saturate the result based on sign       \n\
                    neg     %[t1],%[res]                # t1 = -result                                      \n\
                    cmpwi   %[sign], 1                  # check sign of result                              \n\
                    iseleq  %[res],%[t1],%[res]         # sign == 1 ? -result : result                      \n\
                    b       L5F_%=                      # exit                                              \n\
            L4F_%=: lis     %[res], 0x7fff              # load minsint32 in t1                              \n\
                    ori     %[res],%[res],0xffff        # has to be done in 2 steps                         \n\
                    add     %[res],%[res], %[sign]      # load maxsint32 in t2                              \n\
            L5F_%=:                                                                                         \n\
            ":  [res] "=b"(res_s32), [X_s64] "+b"(temp_s64_un.s64), [Y_s32] "+b"(y_value),
                [sign] "=b"(sign_u32), [t1] "=b"(t1_u32), [t2] "=b"(t2_u32), [i] "=b" (i_u32)
                :  : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    Efx_sint64u temp_s64_un;
    uint32  res_u32;
    uint32  i_u32;
    uint32  t1_u32;
    uint32  t2_u32;

    temp_s64_un.s64 = x_value;

    asm volatile("  li          %[res], 0                   # result = 0                                        \n\
                    xor.        %[t1], %H[X_s64], %[Y_s32]  # set LT if result < 0                              \n\
                    blt         L1F_%=                      # exit if result < 0                                \n\
                    li          %[res], -1                  # result = maxuint32                                \n\
                    cmpwi       cr0, %[Y_s32], 0            # if divisor is zero, return maxuint32              \n\
                    beq         L1F_%=                      # exit                                              \n\
                    bgt         L4F_%=                      # branch if divisor > 0                             \n\
                    neg         %[Y_s32], %[Y_s32]          # since y < 0, negate y to make it positive         \n\
                    subfic      %L[X_s64], %L[X_s64], 0     # since x < 0, take 2's complement to make x +ve    \n\
                    subfze      %H[X_s64], %H[X_s64]        #                                                   \n\
            L4F_%=: cmpl        cr0, %H[X_s64], %[Y_s32]    # if high word is greater than y, return maxuint32  \n\
                    bge         cr0, L1F_%=                 # exit                                              \n\
                    cmplwi      cr0, %H[X_s64], 0           # check if high word is filled                      \n\
                    bne         L3F_%=                      # perform 64 bit division                           \n\
                    divwu       %[res], %L[X_s64], %[Y_s32] # perform 32 bit division                           \n\
                    b           L1F_%=                      # exit                                              \n\
            L3F_%=: li          %[res], 0                   # result = 0                                        \n\
                    li          %[i],32                     # load 32 for maximal number of loop iterations     \n\
            L2B_%=: cntlzw      %[t1], %H[X_s64]            # leading zeroes of high word of dividend           \n\
                    cmplw       cr0, %[t1], %[i]            # compare with #bits of dividend to be processed    \n\
                    iselgt      %[t1], %[i], %[t1]          # to guarantee only dividend bits to be processed   \n\
                    subf        %[i], %[t1], %[i]           # adjust remaining dividend bits                    \n\
                    slw         %H[X_s64],%H[X_s64],%[t1]   # shift high part left                              \n\
                    subfic      %[t2], %[t1], 32            # t2 = 32 - clz                                     \n\
                    srw         %[t2], %L[X_s64], %[t2]     # shift low part right                              \n\
                    slw         %L[X_s64], %L[X_s64], %[t1] # keep remaining bits of low part of dividend       \n\
                    or          %H[X_s64], %H[X_s64], %[t2] # put new dividend together                         \n\
                    slw         %[res],%[res],%[t1]         # shift result accordingly                          \n\
                    divwu       %[t2], %H[X_s64], %[Y_s32]  # perform the division                              \n\
                    or          %[res],%[res],%[t2]         # append new result                                 \n\
                    mullw       %[t2],%[t2], %[Y_s32]       # compute the rest by modulo                        \n\
                    subfc       %H[X_s64],%[t2],%H[X_s64]   # compute the dividend for next iteration           \n\
                    cmpwi       %[i], 0                     # check if dividend is already processed            \n\
                    bne         L2B_%=                      # if not loop                                       \n\
            L1F_%=:                                                                                             \n\
                    ":  [res] "=b"(res_u32), [X_s64] "+b"(temp_s64_un.s64), [Y_s32] "+b"(y_value),
                        [t1] "=b"(t1_u32), [t2] "=b"(t2_u32), [i] "=b" (i_u32): : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return  (res_u32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    Efx_sint64u temp_s64_un;
    sint32  res_s32;
    uint32  i_u32;
    uint32  t1_u32;
    uint32  t2_u32;
    uint32  sign_u32;

    temp_s64_un.s64 = x_value;

    asm volatile("  srwi        %[sign], %H[X_s64], 31      # fetch sign bit of result                          \n\
                    cmpwi       cr0, %[Y_s32], 0            # if divisor is zero, saturate based on sign        \n\
                    beq         cr0, L1F_%=                 # branch                                            \n\
                    cmpwi       cr0, %H[X_s64], 0           # check sign of x                                   \n\
                    beq         L3F_%=                      # x is zero                                         \n\
                    bge         L2F_%=                      # branch if x >= 0                                  \n\
                    subfic      %L[X_s64], %L[X_s64], 0     # since x < 0, take 2's complement to make x +ve    \n\
                    subfze      %H[X_s64], %H[X_s64]        #                                                   \n\
            L2F_%=: cmpl        cr0, %H[X_s64], %[Y_s32]    # if high word is greater than y, saturate          \n\
                    bge         cr0, L1F_%=                 # branch                                            \n\
                    li          %[res], 0                   # result = 0                                        \n\
                    li          %[i],32                     # load 32 for maximal number of loop iterations     \n\
                    b           L7FB_%=                     # perform 64 bit division                           \n\
            L3F_%=: divwu       %[res], %L[X_s64], %[Y_s32] # perform 32 bit division                           \n\
                    b           L5F_%=                      # branch to validate result                         \n\
            L7FB_%=: cntlzw      %[t1], %H[X_s64]           # leading zeroes of high word of dividend           \n\
                    cmplw       cr0, %[t1], %[i]            # compare with #bits of dividend to be processed    \n\
                    iselgt      %[t1], %[i], %[t1]          # to guarantee only dividend bits to be processed   \n\
                    subf        %[i], %[t1], %[i]           # adjust remaining dividend bits                    \n\
                    slw         %H[X_s64],%H[X_s64],%[t1]   # shift high part left                              \n\
                    subfic      %[t2], %[t1], 32            # t2 = 32- clz                                      \n\
                    srw         %[t2], %L[X_s64], %[t2]     # shift low part right                              \n\
                    slw         %L[X_s64], %L[X_s64], %[t1] # keep remaining bits of low part of dividend       \n\
                    or          %H[X_s64], %H[X_s64], %[t2] # put new dividend together                         \n\
                    slw         %[res],%[res],%[t1]         # shift result accordingly                          \n\
                    cmplw       %H[X_s64],%[Y_s32]          # compare hp of x & divisor                         \n\
                    bge         L4F_%=                      # branch if hp of x >= divisor                      \n\
                    cmpwi       %[i], 0                     # check if dividend is already processed            \n\
                    beq         L5F_%=                      # branch  to validate result                        \n\
                    slwi        %[res],%[res],1             # shift result by 1                                 \n\
                    addi        %[res],%[res],1             # add 1 to result                                   \n\
                    slwi        %H[X_s64],%H[X_s64],1       # shift the 64-bit dividend left by 1               \n\
                    srwi        %[t2],%L[X_s64],31                                                              \n\
                    or          %H[X_s64],%H[X_s64],%[t2]                                                       \n\
                    subf        %H[X_s64],%[Y_s32],%H[X_s64]# compute hp of dividend for next iteration         \n\
                    slwi        %L[X_s64], %L[X_s64], 1                                                         \n\
                    subi        %[i],%[i],1                 # i = i -1                                          \n\
                    b           L6F_%=                      # check if dividend is already processed            \n\
            L4F_%=: divwu       %[t2], %H[X_s64], %[Y_s32]  # perform the division                              \n\
                    or          %[res],%[res],%[t2]         # append new result                                 \n\
                    mullw       %[t2],%[t2], %[Y_s32]       # compute the rest by modulo                        \n\
                    subfc       %H[X_s64],%[t2],%H[X_s64]   # compute the dividend for next iteration           \n\
            L6F_%=: cmpwi       %[i], 0                     # check if dividend is already processed            \n\
                    bne         L7FB_%=                     # if not loop                                       \n\
            L5F_%=: cmpwi       %[res], 0                   # check if result > maxsint32                       \n\
                    blt         L1F_%=                      # branch to saturate the result based on sign       \n\
                    neg         %[t1],%[res]                # t1 = -result                                      \n\
                    cmpwi       %[sign], 1                  # check sign of result                              \n\
                    iseleq      %[res],%[t1],%[res]         # sign == 1 ? -result : result                      \n\
                    b           L8F_%=                      # exit                                              \n\
            L1F_%=: lis         %[res], 0x7fff              # load minsint32 in t1                              \n\
                    ori         %[res],%[res],0xffff        # has to be done in 2 steps                         \n\
                    add         %[res],%[res], %[sign]      # load maxsint32 in t2                              \n\
            L8F_%=:                                                                                             \n\
                ":  [res] "=&b"(res_s32), [X_s64] "+b"(temp_s64_un.s64), [sign] "=&b"(sign_u32),
                    [t1] "=&b"(t1_u32), [t2] "=&b"(t2_u32), [i] "=&b" (i_u32) : [Y_s32] "b"(y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return  (res_s32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    Efx_sint64u temp_s64_un;
    uint32  res_u32;
    uint32  i_u32;
    uint32  t1_u32;
    uint32  t2_u32;


    temp_s64_un.s64 = x_value;

    asm volatile("  li          %[res], 0                   # result = 0                                        \n\
                    cmpwi       cr0, %H[X_s64], 0           # if x < 0, return minuint32                        \n\
                    blt         L1F_%=                      # exit                                              \n\
                    li          %[res], -1                  # load maxuint32                                    \n\
                    cmpl        cr0, %H[X_s64], %[Y_s32]    # if high word is greater than y, return maxuint32  \n\
                    bge         cr0, L1F_%=                 # exit                                              \n\
                    cmplwi      cr0, %H[X_s64], 0           # check if high word is filled                      \n\
                    bne         cr0, L2F_%=                 # perform 64 bit division                           \n\
                    divwu       %[res], %L[X_s64], %[Y_s32] # perform 32 bit division                           \n\
                    b           L1F_%=                      # exit                                              \n\
            L2F_%=: li          %[res], 0                   # result = 0                                        \n\
                    li          %[i],32                     # load 32 for maximal number of loop iterations     \n\
            L5B_%=: cntlzw      %[t1], %H[X_s64]            # leading zeroes of high word of dividend           \n\
                    cmplw       cr0, %[t1], %[i]            # compare with #bits of dividend to be processed    \n\
                    iselgt      %[t1], %[i], %[t1]          # to guarantee only dividend bits to be processed   \n\
                    subf        %[i], %[t1], %[i]           # adjust remaining dividend bits                    \n\
                    slw         %H[X_s64],%H[X_s64],%[t1]   # shift high part left                              \n\
                    subfic      %[t2], %[t1], 32            # t2 = 32- clz                                      \n\
                    srw         %[t2], %L[X_s64], %[t2]     # shift low part right                              \n\
                    slw         %L[X_s64], %L[X_s64], %[t1] # keep remaining bits of low part of dividend       \n\
                    or          %H[X_s64], %H[X_s64], %[t2] # put new dividend together                         \n\
                    slw         %[res],%[res],%[t1]         # shift result accordingly                          \n\
                    cmplw       %H[X_s64],%[Y_s32]          # compare hp of x & divisor                         \n\
                    bge         L3F_%=                      # branch if hp of x >= divisor                      \n\
                    cmpwi       %[i], 0                     # check if dividend is already processed            \n\
                    beq         L1F_%=                      # exit if yes                                       \n\
                    slwi        %[res],%[res],1             # shift result by 1                                 \n\
                    addi        %[res],%[res],1             # add 1 to result                                   \n\
                    slwi        %H[X_s64],%H[X_s64],1       # shift the 64-bit dividend left by 1               \n\
                    srwi        %[t2],%L[X_s64],31                                                              \n\
                    or          %H[X_s64], %H[X_s64], %[t2]                                                     \n\
                    subf        %H[X_s64], %[Y_s32], %H[X_s64]# compute hp of dividend for next iteration       \n\
                    slwi        %L[X_s64], %L[X_s64], 1                                                         \n\
                    subi        %[i],%[i],1                 # i = i -1                                          \n\
                    b           L4F_%=                      # check if dividend is already processed            \n\
            L3F_%=: divwu       %[t2], %H[X_s64], %[Y_s32]  # perform the division                              \n\
                    or          %[res],%[res],%[t2]         # append new result                                 \n\
                    mullw       %[t2],%[t2], %[Y_s32]       # compute the rest by modulo                        \n\
                    subfc       %H[X_s64],%[t2],%H[X_s64]   # compute the dividend for next iteration           \n\
            L4F_%=: cmpwi       %[i], 0                     # check if dividend is already processed            \n\
                    bne         L5B_%=                      # if not loop                                       \n\
            L1F_%=:                                                                                             \n\
                    ":  [res] "=&b"(res_u32), [X_s64] "+b"(temp_s64_un.s64), [t1] "=&b"(t1_u32), 
                        [t2] "=&b"(t2_u32), [i] "=&b" (i_u32) : [Y_s32] "b"(y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return  (res_u32);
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
 * AR40.6.0.0; 0     17.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     09.01.2013 VKA2FE
 *   Common MPC specific implementations for Efx (Extended Fixed Point Routines 
 *   Library)
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library common MPC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxMPCCommon_Div_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXMPCCOMMON_DIV_INL_H */
#endif
