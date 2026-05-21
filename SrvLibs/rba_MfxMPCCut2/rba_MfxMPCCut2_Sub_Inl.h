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
 * $Name______:rba_MfxMPCCut2_Sub_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCUT2_SUB_INL_H
#define RBA_MFXMPCCUT2_SUB_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCut2_Prv_AbsDiff_s16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_s16s16_u8_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u8_Inl
 * rba_MfxMPCCut2_Prv_AbsDiff_u8u8_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_s16s16_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Sub_s16s16_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s16u16_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32u32_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32u32_s32_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32u32_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_Sub_s32u32_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s8s8_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_s8u8_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u16u16_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u16u16_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u16u16_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32u32_s16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32u32_s32_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32u32_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_Sub_u32u32_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u8s8_u8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u8u8_s8_Inl
 * rba_MfxMPCCut2_Prv_Sub_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_u8u8_u8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s32u32_s16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_s32u32_s32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s32u32_s8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_s32u32_u16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Sub_s32u32_u32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_s32u32_u8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u16u16_s16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u16u16_s8_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u16u16_u8_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Sub_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Sub_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u8u8_s8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_abs_sat_sint16(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        sint32 res_s32;
        asm volatile("  subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        abssh       %[r], %[r]          # absolute with sint16 saturation       \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_abs_sat_sint32(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        sint32 res_s32;
        asm volatile("  subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        abssw       %[r], %[r]          # absolute with sint32 saturation       \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_abs_sat_sint8(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        sint32 res_s32;
        asm volatile("  subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        abssb       %[r], %[r]          # absolute with sint8 saturation        \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8)res_s32);
    #endif
}


/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_abs_sat_uint16(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        uint32 res_u32;
        asm volatile("  subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        absuh       %[r], %[r]          # absolute with uint16 saturation       \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
                    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_abs_sat_uint8(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        uint32 res_u32;
        asm volatile("  subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        absub       %[r], %[r]          # absolute with uint8 saturation        \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
                    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_abs_sat_uint16(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        uint32 res_u32;
        asm volatile("  sub         %[r], %[y], %[x]    # subtraction saturated to uint32 range     \n\
                        absuh       %[r], %[r]          # absolute value saturated to uint16 range  \n\
                    ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((uint32)y_value) : "cc","xer");
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32); 
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  cmpwi       cr0,  %[y], 0       # check the sign of y                \n\
                    bge         L1F_%=              # branch if y >= 0                   \n\
                    neg         %[r], %[y]          # negate y                           \n\
                    addwus      %[r], %[x], %[r]    # addition saturated to uint32 range \n\
                    b           L2F_%=              # branch to perform saturation       \n\
        L1F_%=:     sub         %[r], %[x], %[y]    # x - y since x > y                  \n\
                    cmplw       cr0, %[x], %[y]     # compare x with y                   \n\
                    bge         L2F_%=              # branch if x >= y to do saturation  \n\
                    sub         %[r], %[y], %[x]    # y - x since y > x                  \n\
        L2F_%=:                                                                      \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    #ifdef __PPC_SAT__             
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return __builtin_vle_sat_uint16_unsigned(res_u32);
    #else
        asm volatile("  satuhu      %[r], %[r]          # uint8 saturation                   \n\
             ": [r]"+b"(res_u32) :  : "xer" );
         
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
   
    asm volatile("  cmpwi       cr0,  %[y], 0       # check the sign of y                \n\
                    bge         L1F_%=              # branch if y >= 0                   \n\
                    neg         %[r], %[y]          # negate y                           \n\
                    addwus      %[r], %[x], %[r]    # addition saturated to uint32 range \n\
                    b           L2F_%=              # exit                               \n\
            L1F_%=: sub         %[r], %[x], %[y]    # x - y since x > y                  \n\
                    cmplw       cr0, %[x], %[y]     # compare x with y                   \n\
                    bge         L2F_%=              # exit if x >= y                     \n\
                    sub         %[r], %[y], %[x]    # y - x since y > x                  \n\
            L2F_%=:                                 #                                    \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
     return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  cmpwi       cr0,  %[y], 0       # check the sign of y                \n\
                    bge         L1F_%=              # branch if y >= 0                   \n\
                    neg         %[r], %[y]          # negate y                           \n\
                    addwus      %[r], %[x], %[r]    # addition saturated to uint32 range \n\
                    b           L2F_%=              # branch to perform saturation       \n\
        L1F_%=:     sub         %[r], %[x], %[y]    # x - y since x > y                  \n\
                    cmplw       cr0, %[x], %[y]     # compare x with y                   \n\
                    bge         L2F_%=              # branch if x >= y to do saturation  \n\
                    sub         %[r], %[y], %[x]    # y - x since y > x                  \n\
        L2F_%=:                                                                          \n\
             ":     [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    #ifdef __PPC_SAT__         
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return __builtin_vle_sat_uint8_unsigned(res_u32);
    #else    
        asm volatile("  satubu      %[r], %[r]          # uint8 saturation                   \n\
                    ": [r]"+b"(res_u32) : :  "xer" );
                    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif 
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  subfwus.    %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                    bne         L1F_%=              # branch to saturate                    \n\
                    sub         %[r], %[y], %[x]    # y - x since y > x                     \n\
        L1F_%=:                                                                             \n\
            ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );                 
    #ifdef __PPC_SAT__
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return __builtin_vle_sat_uint16_unsigned(res_u32);
    #else             
        asm volatile("  satuhu      %[r], %[r]          # uint16 saturation                     \n\
                 ": [r]"+b"(res_u32) : : "xer" );                 

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("  subfwus.    %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                    bne         L1F_%=              # exit                                  \n\
                    sub         %[r], %[y], %[x]    # y - x since y > x                     \n\
            L1F_%=:                                 #                                       \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  subfwus.    %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                    bne         L1F_%=              # branch to saturate                    \n\
                    sub         %[r], %[y], %[x]    # y - x since y > x                     \n\
        L1F_%=:                                                                             \n\
             ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    #ifdef __PPC_SAT__
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return __builtin_vle_sat_uint8_unsigned(res_u32);
    #else
        asm volatile("  satubu      %[r], %[r]          # uint8 saturation                      \n\
                 ": [r]"+b"(res_u32) : : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_AbsDiff_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{

    #ifdef __PPC_SAT__
        return __builtin_vle_abs_sat_uint8(__builtin_vle_sub_sat_sint16(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  sub         %[r], %[y], %[x]    # subtraction saturated to uint32 range     \n\
                        absub       %[r], %[r]          # absolute value saturated to uint8 range   \n\
                     ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((uint32)y_value) : "cc", "xer");
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32); 
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sub_sat_sint16(x_value, y_value);
    #else
        sint32 res_s32;
        
        asm volatile("  subfhss     %[r], %[y], %[x]    # subtraction saturated to sint16 range \n\
                    ": [r]"=b"(res_s32) : [x] "b" ((sint32)x_value), [y] "b" ((sint32)y_value) : "xer");
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
   
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_signed(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        sint32 res_s32;
        
        asm volatile("  subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        satshs      %[r], %[r]          # sint16 saturation                     \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
   
    #ifdef __PPC_SAT__
        return __builtin_vle_sub_sat_sint32(x_value, y_value);
    #else
        sint32 res_s32;
        
        asm volatile("  subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
                    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint8_signed(__builtin_vle_sub_sat_sint32(x_value, y_value));
    #else
        sint32 res_s32;
        
        asm volatile("  subfwss    %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                        satsbs     %[r], %[r]          # sint8 saturation                      \n\
                     ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer");
                     
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_uint16_signed(__builtin_vle_sub_sat_sint32(x_value, y_value)));
    #else
        asm volatile(" subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                       satuhs      %[r], %[r]          # uint16 saturation                     \n\
                 ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer"  );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_uint8_signed(__builtin_vle_sub_sat_sint32(x_value, y_value)));
    #else
        asm volatile(" subfwss     %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                       satubs      %[r], %[r]          # uint8 saturation                      \n\
                        ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_s32u32_s16_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;  
    
    asm volatile(" lis      %[r],0x8000         # load maxsint32 + 1 = minsint32        \n\
                   cmplw    cr0, %[y], %[r]     # check if y <= maxsint32               \n\
                   blt      L1F_%=              # branch to perform sint32 subtraction  \n\
                   cmpwi    cr0, %[x], 0        # check the sign of x                   \n\
                   ble      L2F_%=              # branch if x <= 0 since r is minsint32 \n\
                   sub      %[t], %[x], %[y]    # t = x - y                             \n\
                   cmpw     cr0, %[t], %[x]     # check if t > x                        \n\
                   isellt   %[r], %[t], %[r]    # if yes then r = minsint32             \n\
                   b        L2F_%=              # branch to saturate                    \n\
            L1F_%=: subfwss  %[r], %[y], %[x]   # subtraction saturated to sint32 range \n\
            L2F_%=:                                                                     \n\
                 ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
                 
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_signed(res_s32);
    #else      
        asm volatile(" satshs   %[r], %[r]         # sint16 saturation                     \n\
                     ": [r]"+b"(res_s32) :  : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_s32u32_s32_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    
    asm volatile(" lis      %[r],0x8000         # load maxsint32 + 1 = minsint32        \n\
                   cmplw    cr0, %[y], %[r]     # check if y <= maxsint32               \n\
                   blt      L1F_%=              # branch to perform sint32 subtraction  \n\
                   cmpwi    cr0, %[x], 0        # check the sign of x                   \n\
                   ble      L2F_%=              # exit if x <= 0 since r is minsint32   \n\
                   sub      %[t], %[x], %[y]    # t = x - y                             \n\
                   cmpw     cr0, %[t], %[x]     # check if t > x                        \n\
                   isellt   %[r], %[t], %[r]    # if yes then r = minsint32             \n\
                   b        L2F_%=              # exit                                  \n\
            L1F_%=: subfwss  %[r], %[y], %[x]   # subtraction saturated to sint32 range \n\
            L2F_%=:                             #                                       \n\
                 ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s32u32_s8_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;
    
    asm volatile(" lis      %[r],0x8000         # load maxsint32 + 1 = minsint32        \n\
                   cmplw    cr0, %[y], %[r]     # check if y <= maxsint32               \n\
                   blt      L1F_%=              # branch to perform sint32 subtraction  \n\
                   cmpwi    cr0, %[x], 0        # check the sign of x                   \n\
                   ble      L2F_%=              # branch if x <= 0 since r is minsint32 \n\
                   sub      %[t], %[x], %[y]    # t = x - y                             \n\
                   cmpw     cr0, %[t], %[x]     # check if t > x                        \n\
                   isellt   %[r], %[t], %[r]    # if yes then r = minsint32             \n\
                   b        L2F_%=              # branch to saturate                    \n\
            L1F_%=: subfwss  %[r], %[y], %[x]   # subtraction saturated to sint32 range \n\
            L2F_%=:                                                                     \n\
                   ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
                 
    #ifdef __PPC_SAT__
        return((sint8)__builtin_vle_sat_sint8_signed(res_s32));
    #else      
        asm volatile(" satsbs   %[r], %[r]         # sint8 saturation                      \n\
                    ": [r]"+b"(res_s32) :  : "xer" );
                    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8)res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_s32u32_u16_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__
        res_u32 = __builtin_vle_sat_uint32_signed(x_value);
        return (__builtin_vle_sat_uint16_unsigned(__builtin_vle_sub_sat_uint32(res_u32, y_value)));
    #else    
        asm volatile("  satuws      %[r], %[x]          # if x < 0 then make x (also r) as 0    \n\
                        subfwus     %[r], %[y], %[r]    # subtraction saturated to uint32 range \n\
                        satuhu      %[r], %[r]          # uint16 saturation                     \n\
                    ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Sub_s32u32_u32_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32; 
    
    #ifdef __PPC_SAT__
        res_u32 = __builtin_vle_sat_uint32_signed(x_value);
        return (__builtin_vle_sub_sat_uint32(res_u32, y_value));
    #else  
        asm volatile("  satuws      %[r], %[x]          # if x < 0 then make x (also r) as 0    \n\
                        subfwus     %[r], %[y], %[r]    # subtraction saturated to uint32 range \n\
                        ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) :  "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_u32);    
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_s32u32_u8_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__
        res_u32 = __builtin_vle_sat_uint32_signed(x_value);
        return (__builtin_vle_sat_uint8_unsigned(__builtin_vle_sub_sat_uint32(res_u32, y_value)));
    #else         
        asm volatile("  satuws      %[r], %[x]          # if x < 0 then make x (also r) as 0    \n\
                        subfwus     %[r], %[y], %[r]    # subtraction saturated to uint32 range \n\
                        satubu      %[r], %[r]          # uint8 saturation                      \n\
                    ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) :   "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    sint32 res_s32;
    
    #ifdef __PPC_SAT__
        return (__builtin_vle_sub_sat_sint8(x_value, y_value));
    #else 
        asm volatile("  subfbss     %[r], %[y], %[x]    # subtraction saturated to sint8 range \n\
                    ": [r]"=b"(res_s32) : [x] "b" ((sint32)x_value), [y] "b" ((sint32)y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif        
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    sint32 res_s32;
    
    asm volatile("  sub         %[r], %[x], %[y]    # subtract x_value and y_value      \n\
                 ": [r]"=b"(res_s32) : [x] "b" ((uint32)x_value), [y] "b" ((sint32)y_value) : );
    
    #ifdef __PPC_SAT__
        return  (__builtin_vle_sat_sint16_signed(res_s32));
    #else
        asm volatile(" satshs      %[r], %[r]          # sint16 saturation                 \n\
                    ": [r]"+b"(res_s32) : : "xer");

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif        
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u16u16_s16_Inl(uint16 x_value, uint16 y_value)
{
    sint32 res_s32;
    
    asm volatile("  subf        %[r], %[y], %[x]    # r = x - y                  \n\
               ": [r]"=b"(res_s32) : [x] "b" ((uint32)x_value), [y] "b" ((uint32)y_value) : "xer");   
               
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_sint16_signed(res_s32));
    #else
        asm volatile("  satshs      %[r], %[r]          # sint16 saturation          \n\
                    ": [r]"+b"(res_s32) : : "xer");
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16)res_s32);
    #endif        
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u16u16_s8_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__  
        return (__builtin_vle_sub_sat_uint16(x_value, y_value));
    #else
        asm volatile("  subfhus     %[r], %[y], %[x]    # subtraction saturated to uint16 range \n\
                    ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((uint32)y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif    
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u16u16_u8_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
        
    asm volatile(" lis      %[r],0x8000         # load maxsint32 + 1 = minsint32        \n\
                   cmplw    cr0, %[x], %[r]     # check if x <= maxsint32               \n\
                   blt      L1F_%=              # branch to perform sint32 subtraction  \n\
                   li       %[r], 0x7fff        # obtain maxsint16                      \n\
                   cmpwi    cr0, %[y], 0        # check the sign of y                   \n\
                   ble      L2F_%=              # exit if y <= 0 since r is maxsint32   \n\
                   sub      %[r], %[x], %[y]    # r = x - y                             \n\
                   satshu   %[r], %[r]          # sint16 saturation                     \n\
                   b        L2F_%=              # exit                                  \n\
            L1F_%=: subfwss  %[r], %[y], %[x]   # subtraction saturated to sint32 range \n\
                   satshs   %[r], %[r]          # sint16 saturation                     \n\
            L2F_%=:                             #                                       \n\
                 ": [r]"=&b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
    
    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
        
    asm volatile(" lis      %[r],0x8000         # load maxsint32 + 1 = minsint32        \n\
                   cmplw    cr0, %[x], %[r]     # check if x <= maxsint32               \n\
                   blt      L1F_%=              # branch to perform sint32 subtraction  \n\
                   not      %[r], %[r]          # obtain maxsint32                      \n\
                   cmpwi    cr0, %[y], 0        # check the sign of y                   \n\
                   ble      L2F_%=              # exit if y <= 0 since r is maxsint32   \n\
                   sub      %[r], %[x], %[y]    # r = x - y                             \n\
                   satswu   %[r], %[r]          # sint16 saturation                     \n\
                   b        L2F_%=              # exit                                  \n\
            L1F_%=:subfwss  %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
            L2F_%=:                             #                                       \n\
                 ": [r]"=&b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
        
    asm volatile(" lis      %[r],0x8000         # load maxsint32 + 1 = minsint32        \n\
                   cmplw    cr0, %[x], %[r]     # check if x <= maxsint32               \n\
                   blt      L1F_%=              # branch to perform sint32 subtraction  \n\
                   li       %[r], 0x7f          # obtain maxsint8                       \n\
                   cmpwi    cr0, %[y], 0        # check the sign of y                   \n\
                   ble      L2F_%=              # exit if y <= 0 since r is maxsint32   \n\
                   sub      %[r], %[x], %[y]    # r = x - y                             \n\
                   satsbu   %[r], %[r]          # sint8 saturation                      \n\
                   b        L2F_%=              # branch to saturate                    \n\
            L1F_%=:subfwss  %[r], %[y], %[x]    # subtraction saturated to sint32 range \n\
                   satsbs   %[r], %[r]          # sint8 saturation                      \n\
            L2F_%=:                             #                                       \n\
                 ": [r]"=&b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    
    asm volatile("  subfwus     %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                    cmpwi       cr0, %[y], 0        # check the sign of y                   \n\
                    bge         L1F_%=              # branch if y >= 0                      \n\
                    neg         %[r], %[y]          # negate y since y < 0                  \n\
                    addwus      %[r], %[x], %[r]    # addition saturated to uint32 range    \n\
            L1F_%=:                                                                         \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );    
                     
    #ifdef __PPC_SAT__  
        return (__builtin_vle_sat_uint16_unsigned(res_u32));
    #else
        asm volatile("  satuhu      %[r], %[r]          # uint16 saturation                     \n\
                     ": [r]"+b"(res_u32) : : "xer" );    
                     
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif        
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Sub_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
        
    asm volatile("  subfwus     %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                    cmpwi       cr0, %[y], 0        # check the sign of y                   \n\
                    bge         L1F_%=              # exit if y >= 0                        \n\
                    neg         %[r], %[y]          # negate y since y < 0                  \n\
                    addwus      %[r], %[x], %[r]    # addition saturated to uint32 range    \n\
            L1F_%=:                                 #                                       \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" ); 

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
        
    asm volatile("  subfwus     %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                    cmpwi       cr0, %[y], 0        # check the sign of y                   \n\
                    bge         L1F_%=              # branch if y >= 0                      \n\
                    neg         %[r], %[y]          # negate y since y < 0                  \n\
                    addwus      %[r], %[x], %[r]    # addition saturated to uint32 range    \n\
            L1F_%=:                                                                         \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_uint8_unsigned(res_u32));
    #else
        asm volatile("  satubu      %[r], %[r]          # uint8 saturation                     \n\
                     ": [r]"+b"(res_u32) : : "xer" );    
                     
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Sub_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  cmplw       cr0, %[x], %[y]     # check if x >= y                   \n\
                    bge         L1F_%=              # branch to perform subtraction     \n\
                    subf        %[t], %[x], %[y]    # sub = y - x, since y > x          \n\
                    neg         %[r],%[t]           # res = -sub                        \n\
                    cmplwi      cr0,%[t],0x8000     # set LT if sub > maxsint16         \n\
                    li          %[t], 0x8000        # load minsint16                    \n\
                    isellt      %[r], %[r], %[t]    # sub < maxsint16 ? res : minsint16 \n\
                    b           L2F_%=              # exit                              \n\
            L1F_%=: subf        %[r], %[y], %[x]    # r = x - y                         \n\
                    satshu      %[r], %[r]          # sint16 saturation                 \n\
            L2F_%=:                                 #                                   \n\
                 ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Sub_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  cmplw       cr0, %[x], %[y]     # check if x >= y                       \n\
                    bge         L1F_%=              # branch to perform subtraction         \n\
                    lis         %[r], 0x8000        # load minsint32                        \n\
                    subf.       %[t], %[x], %[y]    # t = y - x  since y > x                \n\
                    neg         %[t], %[t]          # t = -t                                \n\
                    isellt      %[r], %[r], %[t]    # y - x > maxsint32 ? minsint32 : x - y \n\
                    b           L2F_%=              # exit                                  \n\
            L1F_%=: subf        %[r], %[y], %[x]    # r = x - y                             \n\
                    satswu      %[r], %[r]          # sint32 saturation                     \n\
            L2F_%=:                                 #                                       \n\
                 ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 temp_s32;

    asm volatile("  cmplw       cr0, %[x], %[y]     # check if x >= y                   \n\
                    bge         L1F_%=              # branch to perform subtraction     \n\
                    subf        %[t], %[x], %[y]    # sub = y - x, since y > x          \n\
                    neg         %[r],%[t]           # res = -sub                        \n\
                    cmplwi      cr0, %[t], 0x80     # set LT if sub > maxsint8          \n\
                    li          %[t], 0x80          # load minsint8                     \n\
                    isellt      %[r], %[r], %[t]    # sub < maxsint8 ? res : minsint8   \n\
                    b           L2F_%=              # exit                              \n\
            L1F_%=: subf        %[r], %[y], %[x]    # r = x - y                         \n\
                    satsbu      %[r], %[r]          # sint8 saturation                  \n\
            L2F_%=:                                 #                                   \n\
                 ": [r]"=&b"(res_s32), [t]"=&b"(temp_s32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);  
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Sub_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__  
        return (__builtin_vle_sat_uint16_unsigned(__builtin_vle_sub_sat_uint32(x_value, y_value)));
    #else
        uint32 res_u32;
        
        asm volatile("  subfwus     %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                        satuhu      %[r], %[r]          # uint16 saturation                     \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Sub_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__  
        return (__builtin_vle_sub_sat_uint32(x_value, y_value));
    #else
        uint32 res_u32;
        
        asm volatile("  subfwus     %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) :  "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__  
        return (__builtin_vle_sat_uint8_unsigned(__builtin_vle_sub_sat_uint32(x_value, y_value)));
    #else
        asm volatile("  subfwus     %[r], %[y], %[x]    # subtraction saturated to uint32 range \n\
                        satubu      %[r], %[r]          # uint8 saturation                      \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
                 
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Sub_u8u8_s8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Sub_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    #ifdef __PPC_SAT__  
        return (__builtin_vle_sub_sat_uint8(x_value, y_value));
    #else
        uint32 res_u32;
    
        asm volatile("  subfbus     %[r], %[y], %[x]    # subtraction saturated to uint8 range \n\
                    ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((uint32)y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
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
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   Fix for Errata 4461
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.7.3.0; 0     20.06.2014 MRE1COB
 *   MPCCommon and MPCCut2 Implementation
 *   added for 8 and 16 bit variants.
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
 * End of header file: $Name______:rba_MfxMPCCut2_Sub_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCUT2_SUB_INL_H */
#endif
