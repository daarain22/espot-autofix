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
 * $Name______:rba_EfxMPCCut2_Limit_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXMPCCUT2_LIMIT_INL_H
#define RBA_EFXMPCCUT2_LIMIT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxMPCCut2_Prv_TypeLimiter_s32_s16_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_s32_s8_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_s32_u16_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_s32_u32_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_s32_u8_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_u32_s16_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_u32_s32_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_u32_s8_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_u32_u16_Inl
 * rba_EfxMPCCut2_Prv_TypeLimiter_u32_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_EfxMPCCut2_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val);
LOCAL_INLINE sint8 rba_EfxMPCCut2_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val);
LOCAL_INLINE uint16 rba_EfxMPCCut2_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val);
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val);
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val);
LOCAL_INLINE sint16 rba_EfxMPCCut2_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val);
LOCAL_INLINE sint32 rba_EfxMPCCut2_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val);
LOCAL_INLINE sint8 rba_EfxMPCCut2_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val);
LOCAL_INLINE uint16 rba_EfxMPCCut2_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val);
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint16 rba_EfxMPCCut2_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_signed(Input_Val);
    #else
        sint32 res_s32;
        
        asm volatile("  satshs      %[r], %[x]          # sint16 saturation                     \n\
                     ": [r] "=b" (res_s32) : [x] "b" (Input_Val) :  "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint8 rba_EfxMPCCut2_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint8_signed(Input_Val);
    #else
        sint32 res_s32;
        
        asm volatile("  satsbs      %[r], %[x]          # sint8 saturation                     \n\
                     ": [r] "=b" (res_s32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint16 rba_EfxMPCCut2_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint16_signed(Input_Val);
    #else
        uint32 res_u32;
        
        asm volatile("  satuhs      %[r], %[x]          # uint16 saturation                     \n\
                     ": [r] "=b" (res_u32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxMPCCut2_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint32_signed(Input_Val);
    #else
        uint32 res_u32;
        
        asm volatile("  satuws      %[r], %[x]          # uint32 saturation                     \n\
                     ": [r] "=b" (res_u32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_u32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint8_signed(Input_Val);
    #else
        uint32 res_u32;
        
        asm volatile("  satubs      %[r], %[x]          # uint8 saturation                     \n\
                     ": [r] "=b" (res_u32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint16 rba_EfxMPCCut2_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_unsigned(Input_Val);
    #else
        sint32 res_s32;
        
        asm volatile("  satshu      %[r], %[x]          # sint16 saturation                     \n\
                     ": [r] "=b" (res_s32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxMPCCut2_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint32_unsigned(Input_Val);
    #else
        sint32 res_s32;
        
        asm volatile("  satswu      %[r], %[x]          # sint32 saturation                     \n\
                     ": [r] "=b" (res_s32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint8 rba_EfxMPCCut2_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint8_unsigned(Input_Val);
    #else
        sint32 res_s32;
        
        asm volatile("  satsbu      %[r], %[x]          # sint8 saturation                     \n\
                     ": [r] "=b" (res_s32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint16 rba_EfxMPCCut2_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint16_unsigned(Input_Val);
    #else
        uint32 res_u32;
        
        asm volatile("  satuhu      %[r], %[x]          # uint16 saturation                     \n\
                     ": [r] "=b" (res_u32) : [x] "b" (Input_Val) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint8 rba_EfxMPCCut2_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint8_unsigned(Input_Val);
    #else
        uint32 res_u32;
        
        asm volatile("  satubu      %[r], %[x]          # uint8 saturation                     \n\
                     ": [r] "=b" (res_u32) : [x] "b" (Input_Val) : "xer" );
        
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
 * End of header file: $Name______:rba_EfxMPCCut2_Limit_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXMPCCUT2_LIMIT_INL_H */
#endif
