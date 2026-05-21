/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef SRVB_JDPCUT2_ASM_INL_H_
#define SRVB_JDPCUT2_ASM_INL_H_

LOCAL_INLINE sint32 SrvB_JDPCut2Asm_Neg_S32_S32_inline(sint32 Xi_s32)
{
    sint32 res_s32;
    
           asm volatile(" li       %[r], 0                 # load zero                       \n\
                          subfwss  %[r], %[x], %[r]        # Negate with saturation          \n\
                       "
                       : [r]"=&b"(res_s32) : [x] "b" (Xi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */            
    return (res_s32);
}

/********************************* MulAdd *********************************************/

LOCAL_INLINE sint32 SrvB_JDPCut2Asm_MulAdd_S32S32S32_S32_inline(sint32 Xi_s32, sint32 Yi_s32, sint32 Zi_s32)
{
    sint32 res_s32;
    sint32 tmp_s32;
    sint32 tmp1_s32;
    
        asm volatile(" mulhw   %[r], %[x], %[y]          # Multiply the high word of x, y            \n\
                       mullw   %[tmp], %[x], %[y]        # Multiply the low word of x, y             \n\
                       srwi    %[tmp1], %[z], 31         # sign extension                            \n\
                       neg     %[tmp1], %[tmp1]          #                                           \n\
                       add     %[tmp], %[tmp], %[z]      # add the low word of result, z             \n\
                       add     %[r], %[r], %[tmp1]       # add the low word of result, z             \n\
                       cmplw   cr0, %[tmp], %[z]         # check for overflow                        \n\
                       addi    %[tmp1], %[r], 0x1        # move overflown bit to y                   \n\
                       isellt  %[r], %[tmp1], %[r]       # if overflow move 1 to high word of result \n\
                       li      %[tmp1], 1                # divisor is 1                              \n\
                       divdwo  %[r], %[tmp], %[tmp1]     # 64-bit division saturated to sint32       \n\
                 "
               : [r]"=&b"(res_s32), [tmp] "=&b" (tmp_s32), [tmp1] "=&b" (tmp1_s32) 
               : [x] "b" (Xi_s32), [y] "b" (Yi_s32), [z] "b" (Zi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_s32);
}

LOCAL_INLINE uint32 SrvB_JDPCut2Asm_MulAdd_U32U32U32_U32_inline(uint32 Xi_u32, uint32 Yi_u32, uint32 Zi_u32)
{
    uint32 res_u32;
    uint32 tmp_u32;

    asm volatile("  li      %[r], -1                # MAXUINT32                                            \n\
                    mulhwu. %[tmp], %[x], %[y]      # Multiply the high word of x, y                       \n\
                    bne     1f                      # exit                                                 \n\
                    mullw   %[tmp], %[x], %[y]      # Multiply the low word of x, y                        \n\
                    addwus  %[r], %[tmp], %[z]      # add the low word of result, z and saturate to uint32 \n\
                 1:                                 #                                                      \n\
                 "
               : [r]"=&b"(res_u32), [tmp] "=&b" (tmp_u32): [x] "b" (Xi_u32), [y] "b" (Yi_u32), 
                 [z] "b" (Zi_u32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_u32);
}

LOCAL_INLINE sint16 SrvB_JDPCut2Asm_MulAdd_S32S32S32_S16_inline(sint32 Xi_s32, sint32 Yi_s32, sint32 Zi_s32)
{
    sint32 res_s32;
    
    res_s32 = SrvB_JDPCut2Asm_MulAdd_S32S32S32_S32_inline(Xi_s32, Yi_s32, Zi_s32);
    
    asm volatile(" satshs %[r], %[r]  # sint16 saturation   \n\
                 ": [r]"+b"(res_s32) : : "cc" );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */             
    return((sint16)res_s32);
}

LOCAL_INLINE uint16 SrvB_JDPCut2Asm_MulAdd_U32U32U32_U16_inline(uint32 Xi_u32, uint32 Yi_u32, uint32 Zi_u32)
{
    uint32 res_u32;
    
    res_u32 = SrvB_JDPCut2Asm_MulAdd_U32U32U32_U32_inline(Xi_u32, Yi_u32, Zi_u32);
    
    asm volatile(" satuhu %[r], %[r]  # uint16 saturation   \n\
                 ": [r]"+b"(res_u32) : : "cc" );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return ((uint16)res_u32);
}

LOCAL_INLINE sint64u SrvB_JDPCut2Asm_DivMod_S32S32_S64_inline(sint32 Xi_s32, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    sint64u res_s64u; /* quotient and remainder */

    asm volatile("  divw        %L[r], %[x], %[y]   # x/y; saturate to sint32         \n\
                 1: cmpwi       cr0, %[y], -1       # check if y is -1                \n\
                    beq         2f                  #                                 \n\
                    cmpwi       cr0, %[y], 0        # check if y is 0                 \n\
                    beq         2f                  #                                 \n\
                    mullw       %H[r], %L[r], %[y]  # Quotient * divident             \n\
                    subf        %H[r], %H[r], %[x]  # Remainder = x - (quotient * y)  \n\
                    b           3f                  #                                 \n\
                 2: li          %H[r], 0            # If y = 0 or -1, remainder = 0   \n\
                 3:                                                                   \n\
                  ": [r]"=&b"(res_s64u.s64) :[x] "b" (Xi_s32), [y] "b" (Yi_s32) : "cc" );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return(res_s64u);
}

LOCAL_INLINE uint64u SrvB_JDPCut2Asm_DivMod_U32U32_U64_inline(uint32 Xi_u32, uint32 Yi_u32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    uint64u res_u64u; /* quotient and remainder */

    asm volatile("  divwu      %L[r], %[x], %[y]    # x/y                               \n\
                    mullw      %H[r], %L[r], %[y]   # Quotient * divident               \n\
                    subf       %H[r], %H[r], %[x]   # Remainder = x - (quotient * y)    \n\
                    cmpwi      cr0, %[y], 0x0       # check if y is zero                \n\
                    iseleq     %H[r], %[y], %H[r]   # if y = 0, mod is 0                \n\
                   1:                               #                                   \n\
                   ": [r]"=&b"(res_u64u.u64) : [x] "b" (Xi_u32), [y] "b" (Yi_u32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return(res_u64u);
}
/********************************* Div ************************************************************/

LOCAL_INLINE uint32 SrvB_JDPCut2Asm_Div_U64U32_U32_inline(uint64 Xi_u64, uint32 Yi_u32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    uint64u temp_u64_un;
	uint32 res_u32;

    temp_u64_un.u64 = Xi_u64;

    asm volatile("  divdwuo %H[tmp_u64], %L[tmp_u64], %[Y_s32]  # 64-bit with uint32 saturation \n\
                    mr      %[res], %H[tmp_u64]                 # move the quotient to result                       \n\
                 ":  [res] "=&b"(res_u32), [tmp_u64] "+&b"(temp_u64_un.u64) :     [Y_s32] "b"(Yi_u32) : "cc");
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return  (res_u32);
}

LOCAL_INLINE sint32 SrvB_JDPCut2Asm_Div_U64S32_S32_inline(uint64 Xi_u64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    uint64u temp_u64_un;
    sint32 res_s32;
    uint32 sign_u32;


    temp_u64_un.u64 = Xi_u64;

    asm volatile("  lis       %[res], 0x8000                      # MINSINT32                                       \n\
                    not       %[res], %[res]                      # MAXSINT32                                       \n\
                    srwi      %[sign], %[Y_s32], 31               # fetch sign bit                                  \n\
                    cmpwi     cr0, %[Y_s32],0                     # check if y is zero                              \n\
                    bgt       1f                                  # proceed                                         \n\
                    neg       %[Y_s32], %[Y_s32]                  # negate y                                        \n\
                1:  divdwuo   %H[tmp_u64], %L[tmp_u64], %[Y_s32]  # 64-bit division with uint32 saturation          \n\
                    cmplw     cr0, %H[tmp_u64], %[res]            # check for overflow                              \n\
                    bgt       2f                                  # branch on overflow                              \n\
                    neg       %[res], %H[tmp_u64]                 # negate the result of division                   \n\
                    cmpwi     cr0, %[sign], 0                     # compare sign to zero                            \n\
                    iseleq    %[res], %H[tmp_u64], %[res]         # restore the sign of result                      \n\
                    b         3f                                  # exit                                            \n\
                2:  add       %[res], %[res], %[sign]             # saturation                                      \n\
                3:                                                                                                  \n\
            ":  [res] "=b"(res_s32), [tmp_u64] "+&b"(temp_u64_un.u64), [Y_s32] "+b"(Yi_s32),
                [sign] "=&b"(sign_u32) :  : "cc" );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_s32);
}

LOCAL_INLINE uint32 SrvB_JDPCut2Asm_Div_U64S32_U32_inline(uint64 Xi_u64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    uint64u temp_u64_un;
    uint32  res_u32;


    temp_u64_un.u64 = Xi_u64;

    asm volatile("  li          %[res], 0                           # result = 0                                        \n\
                    cmpwi       cr0, %[Y_s32],0                     # check if y is zero                                \n\
                    blt         1f                                  # exit if result < 0                                \n\
                    divdwuo     %H[tmp_u64], %L[tmp_u64], %[Y_s32]  # 64-bit division with uint32 saturation            \n\
                    mr          %[res], %H[tmp_u64]                 # copy the result to res                            \n\
                1:                                                                                                      \n\
                    ":  [res] "=&b"(res_u32), [tmp_u64] "+&b"(temp_u64_un.u64)
                     :  [Y_s32] "b"(Yi_s32) : "cc");
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return  (res_u32);
}

LOCAL_INLINE sint32 SrvB_JDPCut2Asm_Div_U64U32_S32_inline(uint64 Xi_u64, uint32 Yi_u32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    uint64u temp_u64_un;
    sint32  res_s32;
	
    temp_u64_un.u64 = Xi_u64;

    asm volatile("  divdwuo     %H[tmp_u64], %L[tmp_u64], %[Y_s32]  # 64-bit division with uint32 saturation            \n\
                    satswu      %[res], %H[tmp_u64]                 # sint32 saturation                                 \n\
                    ": [res] "=b"(res_s32), [tmp_u64] "+&b"(temp_u64_un.u64) : [Y_s32] "b"(Yi_u32) : "cc");
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return  (res_s32);
}

LOCAL_INLINE sint32 SrvB_JDPCut2Asm_Div_S64S32_S32_inline(sint64 Xi_s64, sint32 Yi_s32)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    sint64u temp_s64_un;
    sint32  res_s32;
	
    temp_s64_un.s64 = Xi_s64;

    asm volatile("  divdwo      %H[tmp_u64], %L[tmp_u64], %[Y_s32] # 64-bit division saturated to sint32 range   \n\
                    mr          %[res], %H[tmp_u64]                # copy the result to res                      \n\
                 ":  [res] "=b"(res_s32), [tmp_u64] "+&b"(temp_s64_un.s64) : [Y_s32] "b"(Yi_s32) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return (res_s32);
}

/********************************* Abslimit implementation *********************************************/
LOCAL_INLINE sint32 SrvB_JDPCut2Asm_AbsLimit_inline(sint32 x_s32, sint32 limit_s32)
{
    sint32 res_s32 = 0;

    asm volatile("                                                                        \n\
                    abssw   %[res],  %[x]            # Take absolute value of input       \n\
                    satuws  %[limit],%[limit]        #  -ve values of limit are sat to 0  \n\
                    cmpw    cr0,%[res],%[limit]      # if res <= -limit                   \n\
                    isellt  %[res], %[res],%[limit]  #                                    \n\
                  ": [res] "+&b" (res_s32) : [x] "b" (x_s32) ,[limit] "b" (limit_s32): "cc" );

    return (res_s32);

}

/* SRVB_JDPCUT2_ASM_INL_H_ */
#endif 






