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

#ifndef SRVF_JDP_ASM_INL_H_
#define SRVF_JDP_ASM_INL_H_




LOCAL_INLINE real32 SrvF_JDPAsm_Uint64ToReal32_inline(uint64 Var_ip_u64)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
	uint64u temp_u64;
    uint32 temp_u32;
    uint32 bits_u32;
    uint32 mant_u32;
    sint32 exp_s32;
    sint32 count_s32;
    
        temp_u64.u64 = Var_ip_u64;

        asm volatile("  li          %[bits], 0                      # bits = 0                                          \n\
                        or.         %[t_u32],%H[t_u64],%L[t_u64]    # check if input is zero                            \n\
                        beq         1f                              # exit since output is zero                         \n\
                # Count the (number of bits - 1) in Var_u64 without the leading zeros and store it in i                 \n\
                        li          %[c], 32                        # initialize count to 32                            \n\
                        cntlzw       %[t_u32],%L[t_u64]             # calculate significant bits in low part            \n\
                        subf        %[c],%[t_u32],%[c]              # c has the count of significant bits in low part   \n\
                        cmplwi      cr0,%H[t_u64],0                 # check if high part is zero                        \n\
                        beq         2f                              # if yes then process only low part                 \n\
                        li          %[c], 32                        # make count to 32 since MSB is in high part        \n\
                        cntlzw       %[t_u32],%H[t_u64]             # calculate significant bits in high part           \n\
                        subf        %[t_u32],%[t_u32],%[c]          # t has the count of significant bits in high part  \n\
                        add         %[c],%[c],%[t_u32]              # add t with c to obtain total significant bits     \n\
                # Calculate the exponent in IEEE754 format and add the bias value(127)                                  \n\
                    2: addi        %[c],%[c],-1                     # get significant bits -1                           \n\
                        addi        %[e],%[c],127                   # add bias 127 to obtain exponent part of output    \n\
                #            Mantissa calculation                                                                       \n\
                        cmpli       cr0,%[c],23                     # check if count <= 23                              \n\
                        bgt         3f                              # if not go to next case                            \n\
                        neg         %[t_u32],%[c]                   # obtain 23 - c                                     \n\
                        addi        %[t_u32],%[t_u32],23                                                                \n\
                        slw         %[m],%L[t_u64],%[t_u32]         # mantissa is low part left shifted 23 - c times    \n\
                        li          %[t_u32],0                      # t is made zero since no rounding needed           \n\
                        b           4f                              #                                                   \n\
                # if count > 23 then rounding has to be considered. Extract 24 bits from mantissa to check for rounding \n\
                    3: cmpli       cr0,%[c],31                      # check if count <= 31                              \n\
                        bgt         5f                              # if not go to next case                            \n\
                        addi        %[t_u32],%[c],-24               # obtain c - 24                                     \n\
                        srw         %[m],%L[t_u64],%[t_u32]         # mantissa is low part left shifted c - 24 times    \n\
                        b           6f                              #                                                   \n\
                    5: cmpli       cr0,%[c],56                      # check if count <= 56                              \n\
                        bgt         7f                              # if not go to next case                            \n\
                        neg         %[t_u32],%[c]                   # obtain 56 - c                                     \n\
                        addi        %[t_u32],%[t_u32],56                                                                \n\
                        slw         %[m],%H[t_u64],%[t_u32]         # part of mantissa is high part left shifted 56 - c \n\
                        addi        %[t_u32],%[c],-24               # obtain c - 24                                     \n\
                        srw         %[t_u32],%L[t_u64],%[t_u32]     # part of mantissa is low part right shifted c - 24 \n\
                        or          %[m], %[m], %[t_u32]            # full part of mantissa                             \n\
                        b           6f                              #                                                   \n\
                    7: addi        %[t_u32],%[c],-56                # obtain c - 24                                     \n\
                        srw         %[m], %H[t_u64], %[t_u32]       # mantissa is high part right shifted c - 56 times  \n\
                    6: andi.        %[t_u32], %[m], 1               # check LSB whether any rounding is needed          \n\
                        srwi        %[m],%[m],1                     # get the required 23 mantissa part                 \n\
                    4: lis         %[bits],128                      # obtain 1 left shifted 23 times                    \n\
                        xor         %[m],%[m],%[bits]               # since MSB 1 in mantissa is implicit so remove it  \n\
                        slwi        %[e],%[e],23                    # merge exponent and mantissa                       \n\
                        or          %[bits],%[m],%[e]                                                                   \n\
                        add         %[bits],%[bits],%[t_u32]        # add t obtain rounded result                       \n\
                    1:                                              #                                                   \n\
                        ": [bits] "=b"(bits_u32), [t_u64] "+b"(temp_u64.u64), [t_u32] "=&b"(temp_u32), 
                        [m] "=&b"(mant_u32), [e] "=&b"(exp_s32), [c] "=&b" (count_s32) : : "cc");

    /*return(*(real32*)((void*)&bits_u32));*/
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
    return(SrvF_StoreU32PatternInFloat_R32(bits_u32));
}

LOCAL_INLINE real32 SrvF_JDPAsm_Sint64ToReal32_inline(sint64 Var_ip_s64)
{
     /* MISRA RULE 18.4 VIOLATION: Union is used for efficient implementation */
    sint64u temp_s64;
    uint32 temp_u32;
    uint32 bits_u32;
    uint32 mant_u32;
    sint32 exp_s32;
    sint32 count_s32;
    uint32 sign_u32;
    
    temp_s64.s64 = Var_ip_s64;
    
        asm volatile("  li          %[bits], 0                      # bits = 0                                          \n\
                        li          %[sign], 0                      # sign = 0                                          \n\
                        or.         %[t_u32],%H[t_u64],%L[t_u64]    # check if input is zero                            \n\
                        beq         1f                              # exit since output is zero                         \n\
                        cmpwi       %H[t_u64],0                     # check sign of input                               \n\
                        bge         8f                              # proceed if input is positive                      \n\
                        li          %[sign],1                       # set sign as 1 if input is negative                \n\
                        not         %H[t_u64], %H[t_u64]            # take 2's complement to make it +ve                \n\
                        addi        %[t_u32],%H[t_u64],1            # add 1 to 1's complement of high part(hp)          \n\
                        neg.        %L[t_u64], %L[t_u64]            # negate low part(lp). set EQ if low part = 0       \n\
                        iseleq      %H[t_u64],%[t_u32],%H[t_u64]    # hp = (lp == 0) ? t : 1's complement of hp         \n\
                # Count the (number of bits - 1) in Var_u64 without the leading zeros and store it in i                 \n\
                    8: li          %[c], 32                         # initialize count to 32                            \n\
                        cntlzw      %[t_u32],%L[t_u64]              # calculate significant bits in low part            \n\
                        subf        %[c],%[t_u32],%[c]              # c has the count of significant bits in low part   \n\
                        cmplwi      %H[t_u64],0                     # check if high part is zero                        \n\
                        beq         2f                              # if yes then process only low part                 \n\
                        li          %[c], 32                        # make count to 32 since MSB is in high part        \n\
                        cntlzw      %[t_u32],%H[t_u64]              # calculate significant bits in high part           \n\
                        subf        %[t_u32],%[t_u32],%[c]          # t has the count of significant bits in high part  \n\
                        add         %[c],%[c],%[t_u32]              # add t with c to obtain total significant bits - 1 \n\
                # Calculate the exponent in IEEE754 format and add the bias value(127)                                  \n\
                    2: addi        %[c],%[c],-1                     # get significant bits -1                           \n\
                        addi        %[e],%[c],127                   # add bias 127 to obtain exponent part of output    \n\
                #            Mantissa calculation                                                                       \n\
                        cmpli       cr0,%[c],23                     # check if count <= 23                              \n\
                        bgt         3f                              # if not go to next case                            \n\
                        neg         %[t_u32],%[c]                   # obtain 23 - c                                     \n\
                        addi        %[t_u32],%[t_u32],23                                                                \n\
                        slw         %[m],%L[t_u64],%[t_u32]         # mantissa is low part left shifted 23 - c times    \n\
                        li          %[t_u32],0                      # t is made zero since no rounding needed           \n\
                        b           4f                              #                                                   \n\
                # if count > 23 then rounding has to be considered. Extract 24 bits from mantissa to check for rounding \n\
                    3: cmpli       cr0,%[c],31                      # check if count <= 31                              \n\
                        bgt         5f                              # if not go to next case                            \n\
                        addi        %[t_u32],%[c],-24               # obtain c - 24                                     \n\
                        srw         %[m],%L[t_u64],%[t_u32]         # mantissa is low part left shifted c - 24 times    \n\
                        b           6f                              #                                                   \n\
                    5: cmpli       cr0,%[c],56                      # check if count <= 56                              \n\
                        bgt         7f                              # if not go to next case                            \n\
                        neg         %[t_u32],%[c]                   # obtain 56 - c                                     \n\
                        addi        %[t_u32],%[t_u32],56                                                                \n\
                        slw         %[m],%H[t_u64],%[t_u32]         # part of mantissa is high part left shifted 56 - c \n\
                        addi        %[t_u32],%[c],-24               # obtain c - 24                                     \n\
                        srw         %[t_u32],%L[t_u64],%[t_u32]     # part of mantissa is low part right shifted c - 24 \n\
                        or          %[m], %[m], %[t_u32]            # full part of mantissa                             \n\
                        b           6f                              #                                                   \n\
                    7: addi        %[t_u32],%[c],-56                # obtain c - 24                                     \n\
                        srw         %[m], %H[t_u64], %[t_u32]       # mantissa is high part right shifted c - 56 times  \n\
                    6: andi.        %[t_u32], %[m], 1               # check LSB whether any rounding is needed          \n\
                        srwi        %[m],%[m],1                     # get the required 23 mantissa part                 \n\
                    4: lis         %[bits],128                      # obtain 1 left shifted 23 times                    \n\
                        xor         %[m],%[m],%[bits]               # since MSB 1 in mantissa is implicit so remove it  \n\
                        slwi        %[e],%[e],23                    # merge exponent and mantissa                       \n\
                        or          %[bits],%[m],%[e]                                                                   \n\
                        add         %[bits],%[bits],%[t_u32]        # add t obtain rounded result                       \n\
                        slwi        %[sign], %[sign], 31            # 1 left shifted 31 times                           \n\
                        or          %[bits],%[bits],%[sign]         #                                                   \n\
                    1:                                              #                                                   \n\
                        ":  [bits] "=b"(bits_u32),[t_u64] "+b"(temp_s64.s64), [t_u32] "=&b"(temp_u32), 
                        [m] "=&b"(mant_u32), [e] "=&b"(exp_s32), [c] "=&b" (count_s32), [sign] "=&b" (sign_u32) : : "cc");


        /*return(*(real32*)((void*)&bits_u32));*/
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement; MR12 RULE 9.1 VIOLATION:  the variable is written in the asm statement */ 
        return(SrvF_StoreU32PatternInFloat_R32(bits_u32));
}

#endif

