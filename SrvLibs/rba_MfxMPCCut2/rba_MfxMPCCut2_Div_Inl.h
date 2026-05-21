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
 * $Name______:rba_MfxMPCCut2_Div_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCUT2_DIV_INL_H
#define RBA_MFXMPCCUT2_DIV_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCut2_Prv_Div_s16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_s16s16_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_s16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_s16s16_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_s16u16_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_s16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_s32s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_s32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Div_s32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_s32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_s32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Div_s32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_s32u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_s32u32_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_s32u32_s32_Inl
 * rba_MfxMPCCut2_Prv_Div_s32u32_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_s32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_s32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_Div_s32u32_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_s8s8_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_s8s8_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_s8u8_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_s8u8_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_u16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_u16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_u16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_u32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_u32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Div_u32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_u32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_u32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Div_u32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u16_u32_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u32_s16_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u32_s32_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u32_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_Div_u32u32_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_u8s8_s8_Inl
 * rba_MfxMPCCut2_Prv_Div_u8s8_u8_Inl
 * rba_MfxMPCCut2_Prv_Div_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s16u16_u16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s32s16_s16_Inl(sint32 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s32u16_u16_Inl(sint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s32u32_s16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_s32u32_s32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s32u32_s8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s32u32_u16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_s32u32_u32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s32u32_u8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s8u8_u8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u32u16_u16_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_u32u16_u32_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_u8s8_s8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s16u16_u16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s32s16_s16_Inl(sint32 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_sint16_signed(__builtin_vle_div_sat_sint32(x_value, y_value));
    #else
        sint32 res_s32;
        
        asm volatile("  divw        %[r], %[x], %[y]    # division saturated to sint32 range    \n\
                        satshs      %[r], %[r]          # sint16 saturation                     \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_div_sat_sint32(x_value, y_value);
    #else
        sint32 res_s32;
    
        asm volatile("  divw        %[r], %[x], %[y]    # division saturated to sint32 range    \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_sint8_signed(__builtin_vle_div_sat_sint32(x_value, y_value));
    #else
        sint32 res_s32;
    
        asm volatile("  divw        %[r], %[x], %[y]    # division saturated to sint32 range    \n\
                        satsbs      %[r], %[r]          # sint8 saturation                      \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_uint16_signed(__builtin_vle_div_sat_sint32(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  divw        %[r], %[x], %[y]    # division saturated to sint32 range    \n\
                        satuhs      %[r], %[r]          # uint16 saturation                     \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  xor.        %[r], %[x], %[y]    # xor inputs to obtain sign of result           \n\
                    li          %[r],0              # load r with zero                              \n\
                    blt         L1F_%=              # exit if r < 0                                 \n\
                    absuw       %[x],%[x]           # absolute value of x                           \n\
                    absuw       %[y],%[y]           # absolute value of y                           \n\
                    divwu       %[r], %[x], %[y]    # unsigned division saturated to uint32 range   \n\
            L1F_%=:                                                                                 \n\
                  ": [r]"=b"(res_u32), [x] "+b" (x_value), [y] "+b" (y_value) 
                   : : "cc", "xer" );                   

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_uint8_signed(__builtin_vle_div_sat_sint32(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  divw        %[r], %[x], %[y]    # division saturated to sint32 range    \n\
                        satubs      %[r], %[r]          # uint8 saturation                      \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s32u16_u16_Inl(sint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_s32u32_s16_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  cmpwi   cr0, %[y], 0        # check the range of y              \n\
                    bge     L1F_%=              # branch since y <= maxsint32       \n\
                    lis     %[t], 0x8000        # load minsint32 or maxsint32 + 1   \n\
                    li      %[r], 0             # load zero                         \n\
                    cmpw    cr0, %[x], %[t]     # check if x is minsint32           \n\
                    bne     L2F_%=              # if not exit since x/y is zero     \n\
                    li      %[t], -1            # load -1                           \n\
                    cmpw    cr0, %[y], %[x]     # check if y is maxsint32 + 1       \n\
                    iseleq  %[r], %[t], %[r]    # minsint32 / maxsint32+1 is -1     \n\
                    b       L2F_%=              # exit                              \n\
            L1F_%=: divw    %[r], %[x], %[y]    # signed saturated division         \n\
                    satshs  %[r], %[r]          # sint16 saturation                 \n\
            L2F_%=:                             #                                   \n\
                  ": [r]"=&b"(res_s32), [t] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                   : "cc", "xer" );
                   
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_s32u32_s32_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  cmpwi   cr0, %[y], 0        # check the range of y              \n\
                    bge     L1F_%=              # branch since y <= maxsint32       \n\
                    lis     %[t], 0x8000        # load minsint32 or maxsint32 + 1   \n\
                    li      %[r], 0             # load zero                         \n\
                    cmpw    cr0, %[x], %[t]     # check if x is minsint32           \n\
                    bne     L2F_%=              # if not exit since x/y is zero     \n\
                    li      %[t], -1            # load -1                           \n\
                    cmpw    cr0, %[y], %[x]     # check if y is maxsint32 + 1       \n\
                    iseleq  %[r], %[t], %[r]    # minsint32 / maxsint32+1 is -1     \n\
                    b       L2F_%=              # exit                              \n\
            L1F_%=: divw    %[r], %[x], %[y]    # signed saturated division         \n\
            L2F_%=:                             #                                   \n\
                  ": [r]"=&b"(res_s32), [t] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                   : "cc" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s32u32_s8_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;

    asm volatile("  cmpwi   cr0, %[y], 0        # check the range of y              \n\
                    bge     L1F_%=              # branch since y <= maxsint32       \n\
                    lis     %[t], 0x8000        # load minsint32 or maxsint32 + 1   \n\
                    li      %[r], 0             # load zero                         \n\
                    cmpw    cr0, %[x], %[t]     # check if x is minsint32           \n\
                    bne     L2F_%=              # if not exit since x/y is zero     \n\
                    li      %[t], -1            # load -1                           \n\
                    cmpw    cr0, %[y], %[x]     # check if y is maxsint32 + 1       \n\
                    iseleq  %[r], %[t], %[r]    # minsint32 / maxsint32+1 is -1     \n\
                    b       L2F_%=              # exit                              \n\
            L1F_%=: divw    %[r], %[x], %[y]    # signed saturated division         \n\
                    satsbs  %[r], %[r]          # sint8 saturation                  \n\
            L2F_%=:                             #                                   \n\
                  ": [r]"=&b"(res_s32), [t] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                   : "cc", "xer" );
                   
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);                   
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_s32u32_u16_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0              # load r with zero                \n\
                    cmpwi       cr0, %[x], 0x0      # check if x is negative          \n\
                    blt         L1F_%=              # return minuint16                \n\
                    divwu       %[r], %[x], %[y]    # unsigned saturated division     \n\
                    satuhu      %[r], %[r]          # uint16 saturation               \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_s32u32_u32_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0              # load r with zero                \n\
                    cmpwi       cr0, %[x], 0x0      # check if x is negative          \n\
                    blt         L1F_%=              # return minuint32                \n\
                    divwu       %[r], %[x], %[y]    # unsigned saturated division     \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s32u32_u8_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0              # load r with zero                \n\
                    cmpwi       cr0, %[x], 0x0      # check if x is negative          \n\
                    blt         L1F_%=              # return minuint8                 \n\
                    divwu       %[r], %[x], %[y]    # unsigned saturated division     \n\
                    satubu      %[r], %[r]          # uint8 saturation                \n\
            L1F_%=:                                                                   \n\
                  ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_s8u8_u8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32  res_s32;
    
    asm volatile("  absuw       %[r], %[y]          # absolute value of y           \n\
                    divwu       %[r], %[x], %[r]    # unsigned saturated division   \n\
                    cmpwi       cr0, %[y], 0x0      # check the range of y          \n\
                    bge         L1F_%=              # branch since y >= 0           \n\
                    lis         %[x],0x8000         # load minsint32                \n\
                    cmplw       cr0, %[r], %[x]     # check if x / (-y) > maxsint32 \n\
                    iselgt      %[r],%[x], %[r]     # if yes then negative saturate \n\
                    neg         %[r], %[r]          # negate to obtain actual sign  \n\
                    satshs      %[r], %[r]          # sint16 saturation             \n\
                    b           L2F_%=              # exit                          \n\
            L1F_%=: satshu      %[r], %[r]          # sint16 saturation             \n\
            L2F_%=:                                 #                               \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc", "xer" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("  absuw       %[r], %[y]          # absolute value of y           \n\
                    divwu       %[r], %[x], %[r]    # unsigned saturated division   \n\
                    cmpwi       cr0, %[y], 0x0      # check the range of y          \n\
                    bge         L1F_%=              # branch since y >= 0           \n\
                    lis         %[x],0x8000         # load minsint32                \n\
                    cmplw       cr0, %[r], %[x]     # check if x / (-y) > maxsint32 \n\
                    iselgt      %[r],%[x], %[r]     # if yes then negative saturate \n\
                    neg         %[r], %[r]          # negate to obtain actual sign  \n\
                    b           L2F_%=              # exit                          \n\
            L1F_%=: satswu      %[r], %[r]          # sint32 saturation             \n\
            L2F_%=:                                 #                               \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32  res_s32;
                  
    asm volatile("  absuw       %[r], %[y]          # absolute value of y           \n\
                    divwu       %[r], %[x], %[r]    # unsigned division x/y         \n\
                    cmpwi       cr0, %[y], 0x0      # check the range of y          \n\
                    bge         L1F_%=              # branch since y >= 0           \n\
                    lis         %[x],0x8000         # load minsint32                \n\
                    cmplw       cr0, %[r], %[x]     # check if x / (-y) > maxsint32 \n\
                    iselgt      %[r],%[x], %[r]     # if yes then negative saturate \n\
                    neg         %[r], %[r]          # negate to obtain actual sign  \n\
                    satsbs      %[r], %[r]          # sint8 saturation              \n\
                    b           L2F_%=              # exit                          \n\
            L1F_%=: satsbu      %[r], %[r]          # sint8 saturation              \n\
            L2F_%=:                                 #                               \n\
                  ": [r]"=&b"(res_s32), [x] "+b" (x_value) : [y] "b" (y_value) : "cc", "xer" );  

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0x0            # load r with minuint8            \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is negative          \n\
                    blt         L1F_%=              # exit since underflow            \n\
                    divwu       %[r], %[x], %[y]    # unsigned saturated division     \n\
                    satuhu      %[r], %[r]          # uint16 saturation               \n\
            L1F_%=:                                                                   \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0x0            # load r with minuint8            \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is negative          \n\
                    blt         L1F_%=              # exit since underflow            \n\
                    divwu       %[r], %[x], %[y]    # unsigned saturated division     \n\
            L1F_%=:                                                                   \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  li          %[r],0x0            # load r with minuint8            \n\
                    cmpwi       cr0, %[y], 0x0      # check if y is negative          \n\
                    blt         L1F_%=              # exit since underflow            \n\
                    divwu       %[r], %[x], %[y]    # unsigned saturated division     \n\
                    satubu      %[r], %[r]          # uint8 saturation                \n\
            L1F_%=:                                                                   \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
                  
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u32u16_u16_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_u32u16_u32_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_u32u32_u32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Div_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_sint16_unsigned(__builtin_vle_div_sat_uint32(x_value, y_value));
    #else
        sint32 res_s32;
    
        asm volatile("  divwu       %[r], %[x], %[y]    # division saturated to uint32 range    \n\
                        satshu      %[r], %[r]          # sint16 saturation                     \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Div_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_sint32_unsigned(__builtin_vle_div_sat_uint32(x_value, y_value));
    #else
        sint32 res_s32;
        
        asm volatile("  divwu       %[r], %[x], %[y]    # division saturated to uint32 range    \n\
                        satswu      %[r], %[r]          # sint32 saturation                     \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
                    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_sint8_unsigned(__builtin_vle_div_sat_uint32(x_value, y_value));
    #else
        sint32 res_s32;
    
        asm volatile("  divwu       %[r], %[x], %[y]    # division saturated to uint32 range    \n\
                        satsbu      %[r], %[r]          # sint8 saturation                      \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Div_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_uint16_unsigned(__builtin_vle_div_sat_uint32(x_value, y_value));
    #else
        uint32 res_u32;
    
        asm volatile("  divwu       %[r], %[x], %[y]    # division saturated to uint32 range    \n\
                        satuhu      %[r], %[r]          # uint16 saturation                     \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Div_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_div_sat_uint32(x_value, y_value);
    #else
    uint32 res_u32;

    asm volatile("  divwu       %[r], %[x], %[y]    # division saturated to uint32 range    \n\
                 ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return  __builtin_vle_sat_uint8_unsigned(__builtin_vle_div_sat_uint32(x_value, y_value));
    #else
    uint32 res_u32;

    asm volatile("  divwu       %[r], %[x], %[y]    # division saturated to uint32 range    \n\
                    satubu      %[r], %[r]          # uint8 saturation                      \n\
                 ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Div_u8s8_s8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Div_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Div_u32u32_u8_Inl(x_value, y_value));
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
 * End of header file: $Name______:rba_MfxMPCCut2_Div_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCUT2_DIV_INL_H */
#endif
