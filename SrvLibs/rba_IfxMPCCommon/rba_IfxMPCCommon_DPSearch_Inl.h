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
 * $Namespace_:\Comp\rba_IfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_IfxMPCCommon_DPSearch_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_IFXMPCCOMMON_DPSEARCH_INL_H
#define RBA_IFXMPCCOMMON_DPSEARCH_INL_H
/*
 **********************************************************************************************************************
 *
 * List of services
*
 * rba_IfxMPCCommon_Prv_DPSearch_s16_Inl
* rba_IfxMPCCommon_Prv_DPSearch_s8_Inl
* rba_IfxMPCCommon_Prv_DPSearch_u16_Inl
* rba_IfxMPCCommon_Prv_DPSearch_u8_Inl
*
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
**********************************************************************************************************************
 */

LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_s16_Inl(Ifx_DPResultU16_Type* const dpResult, sint16 Xin, sint16 N, 
                                                        const sint16* X_array);
LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_s8_Inl(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N, 
                                                       const sint8*  X_array);
LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_u16_Inl(Ifx_DPResultU16_Type* const dpResult, uint16 Xin, uint16 N, 
                                                        const uint16* X_array);
LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_u8_Inl(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N, 
                                                       const uint8*  X_array);

/*
 **********************************************************************************************************************
 * Implementations
**********************************************************************************************************************
 */
 
/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_s16_Inl(Ifx_DPResultU16_Type* const dpResult, sint16 Xin, sint16 N, 
                                                        const sint16* X_array)
{
    uint32  X0_u32;
    uint32  X1_u32;
    uint32  temp_u32 = 0UL;

    sint32  X_s32 = (sint32)Xin;
    sint32  N_s32 = (sint32)N;
    
    asm volatile (" lha     %[X0], 0(%[X_array])        # load half word sign-extended (algebraic) \n\
                    cmpw    cr0, %[X], %[X0]            # check if Xin <= X_array[0]               \n\
                    ble     cr0, L5F_%=                 # if yes then make a jump                  \n\
                    subi    %[t], %[N], 1               # obtain the maximum array index, N-1      \n\
                    slwi    %[t], %[t], 1               # obtain the double byte length            \n\
                    lhax    %[X1], %[X_array], %[t]     # fetch biggest X_array, i.e. X_array[N-1] \n\
                    slwi    %[t], %[t], 15              # make index as N-1 and ratio as zero      \n\
                    cmpw    cr0, %[X], %[X1]            # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                 # if yes then branch or continue searching \n\
                    sub     %[X1], %[X1], %[X0]         # X_array[N-1] - X_array[0]                \n\
                    sub     %[X0], %[X], %[X0]          # Xin - X_array[0]                         \n\
                    mullw   %[N], %[X0], %[N]           # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[N], %[X1]           # calculate approx index and keep it in N  \n\
                    slwi    %[N], %[N], 1               # obtain the double byte length            \n\
                    lhaux   %[X1], %[X_array], %[N]     # fetch X_array[N]                         \n\
                    cmpw    cr0, %[X], %[X1]            # compare Xin and X_array[N]               \n\
                    blt     L3F_%=                      # jump if lesser                           \n\
                    slwi    %[t], %[N], 15              # if equal make index as N and ratio as 0  \n\
                    beq     L5F_%=                      # jump to store index and ratio            \n\
            L1B_%=:                                     # perform forward linear search            \n\
                    mr      %[X0], %[X1]                # assign X_array[N] to X0                  \n\
                    lhau    %[X1], 2(%[X_array])        # fetch X_array[N + 1]                     \n\
                    cmpw    cr0, %[X], %[X1]            # compare Xin and X_array[N + 1]           \n\
                    blt     cr0, L4F_%=                 # branch out if it is lesser               \n\
                    addi    %[N], %[N], 2               # increment the index and keep it in N     \n\
                    bgt     cr0, L1B_%=                 # loop through till it is greater          \n\
                    slwi    %[t], %[N], 15              # if equal make index as N and ratio as 0  \n\
                    b       L5F_%=                      # jump to store index and ratio            \n\
            L2B_%=:                                     # perform backward linear search           \n\
                    mr      %[X1], %[X0]                # assign X_array[N + 1] to X1              \n\
            L3F_%=: subi    %[N], %[N], 2               # decrement the index and keep it in N     \n\
                    lhau    %[X0], -2(%[X_array])       # fetch X_array[N - 1]                     \n\
                    cmpw    cr0, %[X], %[X0]            # compare Xin and X_array[N - 1]           \n\
                    blt     cr0, L2B_%=                 # loop through till it is lesser           \n\
                    slwi    %[t], %[N], 15              # if equal make index as N and ratio as 0  \n\
                    beq     L5F_%=                      # jump to store index and ratio            \n\
            L4F_%=:                                                                                \n\
                    sub     %[X1], %[X1], %[X0]         # Calculate X_array[N+1] - X_array[N]      \n\
                    sub     %[t], %[X], %[X0]           # Calculate Xin - X_array[N]               \n\
                    slwi    %[t], %[t], 16              # Scale (Xin - X_array[N]) by 65536        \n\
                    divwu   %[t], %[t], %[X1]           # calculate ratio                          \n\
                    rlwimi  %[t], %[N], 15, 0, 15       # accomodate result for JDP Big Endian     \n\
            L5F_%=:                                                                                \n\
                    stw     %[t], 0(%[dpResult])        # Store the result in dpResult structure   \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [t] "+b" (temp_u32),
                        [N]  "+b" (N_s32), [X_array] "+b" (X_array)
                      : [dpResult] "b" (dpResult), [X] "b" (X_s32)
                      : "cc", "memory" );
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */                                                            
LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_s8_Inl(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N, 
                                                       const sint8*  X_array)
{
    uint32  X0_u32;
    uint32  X1_u32;
    uint32  temp_u32 = 0UL;

    sint32  X_s32 = (sint32)Xin;
    sint32  N_s32 = (sint32)N;

    asm volatile (" lbz     %[X0], 0(%[X_array])        # load byte zero extended                  \n\
                    extsb   %[X0],%[X0]                 # extend sign                              \n\
                    cmpw    cr0, %[X], %[X0]            # check if Xin <= X_array[0]               \n\
                    ble     cr0, L5F_%=                 # if yes then make a jump                  \n\
                    subi    %[t], %[N], 1               # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[t]     # fetch biggest X_array, i.e. X_array[N-1] \n\
                    extsb   %[X1],%[X1]                 # extend sign                              \n\
                    slwi    %[t], %[t], 16              # else make index as N-1 and ratio as zero \n\
                    cmpw    cr0, %[X], %[X1]            # check if Xin >= X_array[N-1]             \n\
                    bge     cr0, L5F_%=                 # if yes then branch or continue searching \n\
                    sub     %[X1], %[X1], %[X0]         # X_array[N-1] - X_array[0]                \n\
                    sub     %[X0], %[X], %[X0]          # Xin - X_array[0]                         \n\
                    mullw   %[N], %[X0], %[N]           # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[N], %[X1]           # calculate approx index and keep it in N  \n\
                    lbzux   %[X1], %[X_array], %[N]     # fetch X_array[N]                         \n\
                    extsb   %[X1],%[X1]                 # extend sign                              \n\
                    cmpw    cr0, %[X], %[X1]            # compare Xin and X_array[N]               \n\
                    blt     L3F_%=                      # jump if lesser                           \n\
                    slwi    %[t], %[N], 16              # if equal make index as N and ratio as 0  \n\
                    beq     L5F_%=                      # jump to store index and ratio            \n\
            L1B_%=:                                     # perform forward linear search            \n\
                    mr      %[X0], %[X1]                # assign X_array[N] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])        # fetch X_array[N + 1]                     \n\
                    extsb   %[X1],%[X1]                 # extend sign                              \n\
                    cmpw    cr0, %[X], %[X1]            # compare Xin and X_array[N + 1]           \n\
                    blt     cr0, L4F_%=                 # branch out if it is lesser               \n\
                    addi    %[N], %[N], 1               # increment the index and keep it in N     \n\
                    bgt     cr0, L1B_%=                 # loop through till it is greater          \n\
                    slwi    %[t], %[N], 16              # if equal make index as N and ratio as 0  \n\
                    b       L5F_%=                      # jump to store index and ratio            \n\
            L2B_%=:                                     # perform backward linear search           \n\
                    mr      %[X1], %[X0]                # assign X_array[N + 1] to X1              \n\
            L3F_%=: subi    %[N], %[N], 1               # decrement the index and keep it in N     \n\
                    lbzu    %[X0], -1(%[X_array])       # fetch X_array[N - 1]                     \n\
                    extsb   %[X0],%[X0]                 # extend sign                              \n\
                    cmpw    cr0, %[X], %[X0]            # compare Xin and X_array[N - 1]           \n\
                    blt     cr0, L2B_%=                 # loop through till it is lesser           \n\
                    slwi    %[t], %[N], 16              # if equal make index as N and ratio as 0  \n\
                    beq     L5F_%=                      # jump to store index and ratio            \n\
            L4F_%=: sub     %[X1], %[X1], %[X0]         # Calculate X_array[N+1] - X_array[N]      \n\
                    sub     %[t], %[X], %[X0]           # Calculate Xin - X_array[N]               \n\
                    slwi    %[t], %[t], 16              # Scale (Xin - X_array[N]) by 65536        \n\
                    divwu   %[t], %[t], %[X1]           # calculate ratio                          \n\
                    rlwimi  %[t], %[N], 16, 0, 15       # accomodate result for JDP Big Endian     \n\
            L5F_%=:                                                                                \n\
                    stw     %[t], 0(%[dpResult])        # Store the result in dpResult structure   \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [t] "+b" (temp_u32),
                        [N] "+b" (N_s32), [X_array] "+b" (X_array)
                      : [dpResult] "b" (dpResult), [X] "b" (X_s32)
                      : "cc", "memory" );
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_u16_Inl(Ifx_DPResultU16_Type* const dpResult, uint16 Xin, uint16 N, 
                                                        const uint16* X_array)
{
    uint32  X0_u32;               
    uint32  X1_u32;               
    uint32  temp_u32 = 0UL;         
    uint32  X_u32  = (uint32) Xin;  /* to avoid corruption of values at the higher bits */
    uint32  N_u32  = (uint32) N;    /* to avoid corruption of values at the higher bits */

    asm volatile (" lhz     %[X0], 0(%[X_array])               # load half word zero-extended (algebraic) \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    ble      cr0, L5F_%=                       # if yes then make a jump                  \n\
                    subi    %[t], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    slwi    %[t], %[t], 1                      # obtain the double byte length            \n\
                    lhzx    %[X1], %[X_array], %[t]            # fetch biggest X_array, i.e. X_array[N-1] \n\
                    slwi    %[t], %[t], 15                     # make index as N-1 and ratio as zero      \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge      cr0, L5F_%=                       # if yes then branch or continue searching \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[X0], %[X], %[X0]                 # Xin - X_array[0]                         \n\
                    mullw   %[N], %[X0], %[N]                  # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[N], %[X1]                  # calculate approx index and keep it in N  \n\
                    slwi    %[N], %[N], 1                      # obtain the double byte length            \n\
                    lhzux   %[X1], %[X_array], %[N]            # fetch X_array[N]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[N]               \n\
                    blt     cr0, L3F_%=                        # jump if lesser                           \n\
                    slwi    %[t], %[N], 15                     # if equal make index as N and ratio as 0  \n\
                    beq      cr0, L5F_%=                       # jump to store index and ratio            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[N] to X0                  \n\
                    lhzu    %[X1], 2(%[X_array])               # fetch X_array[N + 1]                     \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[N + 1]           \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[N], %[N], 2                      # increment the index and keep it in N     \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    slwi    %[t], %[N], 15                     # if equal make index as N and ratio as 0  \n\
                    b       L5F_%=                             # jump to store index and ratio            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[N + 1] to X1              \n\
            L3F_%=: subi    %[N], %[N], 2                      # decrement the index and keep it in N     \n\
                    lhzu    %[X0], -2(%[X_array])              # fetch X_array[N - 1]                     \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[N - 1]           \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    slwi    %[t], %[N], 15                     # if equal make index as N and ratio as 0  \n\
                    beq     cr0,  L5F_%=                       # jump to store index and ratio            \n\
            L4F_%=:                                                                                       \n\
                    sub     %[X1], %[X1], %[X0]                # Calculate X_array[N+1] - X_array[N]      \n\
                    sub     %[t], %[X], %[X0]                  # Calculate Xin - X_array[N]               \n\
                    slwi    %[t], %[t], 16                     # Scale (Xin - X_array[N]) by 65536        \n\
                    divwu   %[t], %[t], %[X1]                  # calculate ratio                          \n\
                    rlwimi  %[t], %[N], 15, 0, 15              # accomodate result for JDP Big Endian     \n\
            L5F_%=: stw     %[t], 0(%[dpResult])               # Store the result in dpResult structure   \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [t] "+b" (temp_u32),
                        [N]  "+b" (N_u32), [X_array] "+b" (X_array)
                      : [dpResult] "b" (dpResult), [X] "b" (X_u32)
                      : "cc", "memory" );
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE void rba_IfxMPCCommon_Prv_DPSearch_u8_Inl(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N, 
                                                       const uint8*  X_array)
{
    uint32  X0_u32;               
    uint32  X1_u32;               
    uint32  temp_u32 = 0UL;   
    uint32  X_s32  = (uint32) Xin;  /* to avoid corruption of values at the higher bits */    
    uint32  N_u32  = (uint32) N;    /* to avoid corruption of values at the higher bits */

    asm volatile (" lbz     %[X0], 0(%[X_array])               # load byte zero extended                  \n\
                    cmpw    cr0, %[X], %[X0]                   # check if Xin <= X_array[0]               \n\
                    ble      cr0, L5F_%=                       # if yes then make a jump                  \n\
                    subi    %[t], %[N], 1                      # obtain the maximum array index, N-1      \n\
                    lbzx    %[X1], %[X_array], %[t]            # fetch biggest X_array, i.e. X_array[N-1] \n\
                    slwi    %[t], %[t], 16                     # else make index as N-1 and ratio as zero \n\
                    cmpw    cr0, %[X], %[X1]                   # check if Xin >= X_array[N-1]             \n\
                    bge      cr0, L5F_%=                       # if yes then branch or continue searching \n\
                    sub     %[X1], %[X1], %[X0]                # X_array[N-1] - X_array[0]                \n\
                    sub     %[X0], %[X], %[X0]                 # Xin - X_array[0]                         \n\
                    mullw   %[N], %[X0], %[N]                  # (Xin - X_array[0] ) * N                  \n\
                    divwu   %[N], %[N], %[X1]                  # calculate approx index and keep it in N  \n\
                    lbzux   %[X1], %[X_array], %[N]            # fetch X_array[N]                         \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[N]               \n\
                    blt     cr0, L3F_%=                        # jump if lesser                           \n\
                    slwi    %[t], %[N], 16                     # if equal make index as N and ratio as 0  \n\
                    beq      cr0, L5F_%=                       # jump to store index and ratio            \n\
            L1B_%=:                                            # perform forward linear search            \n\
                    mr      %[X0], %[X1]                       # assign X_array[N] to X0                  \n\
                    lbzu    %[X1], 1(%[X_array])               # fetch X_array[N + 1]                     \n\
                    cmpw    cr0, %[X], %[X1]                   # compare Xin and X_array[N + 1]           \n\
                    blt     cr0, L4F_%=                        # branch out if it is lesser               \n\
                    addi    %[N], %[N], 1                      # increment the index and keep it in N     \n\
                    bgt     cr0, L1B_%=                        # loop through till it is greater          \n\
                    slwi    %[t], %[N], 16                     # if equal make index as N and ratio as 0  \n\
                    beq     cr0, L5F_%=                        # jump to store index and ratio            \n\
            L2B_%=:                                            # perform backward linear search           \n\
                    mr      %[X1], %[X0]                       # assign X_array[N + 1] to X1              \n\
            L3F_%=: subi    %[N], %[N], 1                      # decrement the index and keep it in N     \n\
                    lbzu    %[X0], -1(%[X_array])              # fetch X_array[N - 1]                     \n\
                    cmpw    cr0, %[X], %[X0]                   # compare Xin and X_array[N - 1]           \n\
                    blt     cr0, L2B_%=                        # loop through till it is lesser           \n\
                    slwi    %[t], %[N], 16                     # if equal make index as N and ratio as 0  \n\
                    beq     cr0,  L5F_%=                       # jump to store index and ratio            \n\
            L4F_%=: sub     %[X1], %[X1], %[X0]                # Calculate X_array[N+1] - X_array[N]      \n\
                    sub     %[t], %[X], %[X0]                  # Calculate Xin - X_array[N]               \n\
                    slwi    %[t], %[t], 16                     # Scale (Xin - X_array[N]) by 65536        \n\
                    divwu   %[t], %[t], %[X1]                  # calculate ratio                          \n\
                    rlwimi  %[t], %[N], 16, 0, 15              # accomodate result for JDP Big Endian     \n\
            L5F_%=: stw     %[t], 0(%[dpResult])               # Store the result in dpResult structure   \n\
                     ": [X0] "=&b" (X0_u32), [X1] "=&b" (X1_u32), [t] "+b" (temp_u32),
                        [N]  "+b" (N_u32), [X_array] "+b" (X_array)
                      : [dpResult] "b" (dpResult), [X] "b" (X_s32)
                      : "cc", "memory" );
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 *   
 * 
 * AR40.9.1.0; 0     29.04.2015 NDI1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_IfxMPCCommon_DPSearch_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_IFXMPCCOMMON_DPSEARCH_INL_H */
#endif
