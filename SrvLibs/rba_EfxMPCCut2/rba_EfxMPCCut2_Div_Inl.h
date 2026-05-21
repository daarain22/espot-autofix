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
 * $Namespace_:\Comp\rba_EfxMPCCut2$
 * $Class_____:H$
 * $Name______:rba_EfxMPCCut2_Div_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXMPCCUT2_DIV_INL_H
#define RBA_EFXMPCCUT2_DIV_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxMPCCut2_Prv_Div_s64s32_s32_Inl
 * rba_EfxMPCCut2_Prv_Div_s64s32_u32_Inl
 * rba_EfxMPCCut2_Prv_Div_s64u32_s32_Inl
 * rba_EfxMPCCut2_Prv_Div_s64u32_u32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 rba_EfxMPCCut2_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_EfxMPCCut2_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 
 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxMPCCut2_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    Efx_sint64u temp_s64_un;
    
    temp_s64_un.s64 = x_value;
    
    #ifdef __PPC_SAT__
        return __builtin_vle_div_sat_sint64(temp_s64_un.s64s.h, temp_s64_un.s64s.l, y_value);
    #else
        asm volatile("  divdwo      %H[X_s64], %L[X_s64], %[Y_s32] # 64-bit division saturated to sint32 range   \n\
                     ": [X_s64] "+b"(temp_s64_un.s64) : [Y_s32] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (temp_s64_un.s64s.h);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    Efx_sint64u temp_s64_un;
    uint32  res_u32;
    uint32  t1_u32;
    
    temp_s64_un.s64 = x_value;

    asm volatile("  li          %[res], 0                       # result = 0                                        \n\
                    xor.        %[t1], %H[X_s64], %[Y_s32]      # set LT if result < 0                              \n\
                    blt         L1F_%=                          # exit if result < 0                                \n\
                    cmpwi       cr0, %[Y_s32], 0                # if y >= 0, then x >= 0                            \n\
                    bge         L2F_%=                          # branch to perform division                        \n\
                    neg         %[Y_s32], %[Y_s32]              # since y < 0, negate y to make it positive         \n\
                    subfic      %L[X_s64], %L[X_s64], 0         # since x < 0, take 2's complement to make x +ve    \n\
                    subfze      %H[X_s64], %H[X_s64]            #                                                   \n\
            L2F_%=: divdwuo     %H[X_s64], %L[X_s64], %[Y_s32]  # unsigned 64-bit division saturated to uint32 range\n\
                    mr          %[res], %H[X_s64]               # move the quotient to result                       \n\
            L1F_%=:                                             #                                                   \n\
                   ":  [res] "=b"(res_u32), [X_s64] "+b"(temp_s64_un.s64), [Y_s32] "+b"(y_value), [t1] "=b"(t1_u32)
                    : : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return  (res_u32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxMPCCut2_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    Efx_sint64u temp_s64_un;
    sint32  res_s32;
    uint32  sign_u32;

    temp_s64_un.s64 = x_value;

    asm volatile("  srwi        %[sign], %H[X_s64], 31          # fetch sign bit of result                          \n\
                    cmpwi       cr0, %[Y_s32], 0                # if divisor is zero, saturate based on sign        \n\
                    beq         L1F_%=                          # branch                                            \n\
                    cmpwi       cr0, %H[X_s64], 0               # check sign of x                                   \n\
                    bge         L2F_%=                          # branch if x >= 0                                  \n\
                    subfic      %L[X_s64], %L[X_s64], 0         # since x < 0, take 2's complement to make x +ve    \n\
                    subfze      %H[X_s64], %H[X_s64]            #                                                   \n\
            L2F_%=: divdwuo     %H[X_s64], %L[X_s64], %[Y_s32]  # unsigned 64-bit division saturated to uint32 range\n\
                    cmpwi       %H[X_s64], 0                    # check if result > maxsint32                       \n\
                    blt         L1F_%=                          # branch to saturate the result based on sign       \n\
                    neg         %[res], %H[X_s64],              # t1 = -result                                      \n\
                    cmpwi       %[sign], 1                      # obtain the actual sign of result                  \n\
                    iseleq      %[res],%[res],%H[X_s64]         # sign == 1 ? -result : result                      \n\
                    b           L3F_%=                          # exit                                              \n\
            L1F_%=: lis         %[res], 0x7fff                  # load minsint32 in t1                              \n\
                    ori         %[res],%[res],0xffff            # has to be done in 2 steps                         \n\
                    add         %[res],%[res], %[sign]          # load maxsint32 in t2                              \n\
            L3F_%=:                                             #                                                   \n\
                ": [res] "=b"(res_s32), [X_s64] "+b"(temp_s64_un.s64), [sign] "=&b"(sign_u32)
                 : [Y_s32] "b"(y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return  (res_s32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    Efx_sint64u temp_s64_un;
    uint32  res_u32;

    temp_s64_un.s64 = x_value;
    
    #ifdef __PPC_SAT__
        res_u32 = 0UL;
        
        if(temp_s64_un.s64s.h >= 0L)
        {
            res_u32 = __builtin_vle_div_sat_uint64((uint32)temp_s64_un.s64s.h, temp_s64_un.s64s.l, y_value);
        }
    #else
        asm volatile("li          %[res], 0                     # result = 0                                        \n\
                      cmpwi       cr0, %H[X_s64], 0             # if x < 0, return minuint32                        \n\
                      blt         L1F_%=                        # exit                                              \n\
                      divdwuo     %H[X_s64], %L[X_s64], %[Y_s32]# unsigned 64-bit division saturated to uint32 range\n\
                      mr          %[res], %H[X_s64]             # move the quotient to result                       \n\
                  L1F_%=:                                                                                           \n\
                        ":  [res] "=&b"(res_u32), [X_s64] "+b"(temp_s64_un.s64) : [Y_s32] "b"(y_value) : "cc" , "xer");
    #endif
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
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
 * AR40.7.0.0; 1     10.01.2014 MRE1COB
 *   Added the review comments
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxMPCCut2_Div_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXMPCCUT2_DIV_INL_H */
#endif
