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
 * $Name______:rba_MfxMPCCut2_Stat_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCUT2_STAT_INL_H
#define RBA_MFXMPCCUT2_STAT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCut2_Prv_Abs_s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Abs_s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Abs_s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Abs_s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Abs_s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Abs_s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Abs_s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Abs_s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Abs_s8_s8_Inl
 * rba_MfxMPCCut2_Prv_Abs_s8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Abs_s16_s16_Inl(sint16 x_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Abs_s16_u16_Inl(sint16 x_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Abs_s32_s16_Inl(sint32 x_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Abs_s32_s32_Inl(sint32 x_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Abs_s32_s8_Inl(sint32 x_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Abs_s32_u16_Inl(sint32 x_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Abs_s32_u32_Inl(sint32 x_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Abs_s32_u8_Inl(sint32 x_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Abs_s8_s8_Inl(sint8 x_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Abs_s8_u8_Inl(sint8 x_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Abs_s16_s16_Inl(sint16 x_value)
{
    return (rba_MfxMPCCut2_Prv_Abs_s32_s16_Inl(x_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Abs_s16_u16_Inl(sint16 x_value)
{
    return (rba_MfxMPCCut2_Prv_Abs_s32_u16_Inl(x_value));
}              

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Abs_s32_s16_Inl(sint32 x_value)
{
    sint32 res_s32;

    #ifdef __PPC_SAT__
    
        return __builtin_vle_abs_sat_sint16(x_value);
        
    #else
    
        asm volatile("  abssh       %[res], %[x]        # absolute value saturated to sint16 range  \n\
                        ": [res]"=b"(res_s32) : [x] "b" (x_value) : "xer");
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Abs_s32_s32_Inl(sint32 x_value)
{
    sint32 res_s32;
    
    #ifdef __PPC_SAT__
    
        return __builtin_vle_abs_sat_sint32(x_value);
        
    #else
    
        asm volatile("  abssw       %[res], %[x]        # absolute value saturated to sint32 range  \n\
                        ": [res]"=b"(res_s32) : [x] "b" (x_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Abs_s32_s8_Inl(sint32 x_value)
{
    sint32 res_s32;
    
    #ifdef __PPC_SAT__
    
        return __builtin_vle_abs_sat_sint8(x_value);
        
    #else
    
        asm volatile("  abssb       %[res], %[x]        # absolute value saturated to sint8 range  \n\
                        ": [res]"=b"(res_s32) : [x] "b" (x_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
        
   #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Abs_s32_u16_Inl(sint32 x_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__
    
    return __builtin_vle_abs_sat_uint16(x_value);
    
    #else
    
        asm volatile("  absuh       %[res], %[x]        # absolute value saturated to uint16 range  \n\
                        ": [res]"=b"(res_u32) : [x] "b" (x_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Abs_s32_u32_Inl(sint32 x_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__
    
        return __builtin_vle_abs_sat_uint32(x_value);
        
    #else
    
        asm volatile("  absuw       %[res], %[x]        # absolute value saturated to uint32 range  \n\
                        ": [res]"=b"(res_u32) : [x] "b" (x_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_u32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Abs_s32_u8_Inl(sint32 x_value)
{
    uint32 res_u32;

    #ifdef __PPC_SAT__
    
        return __builtin_vle_abs_sat_uint8(x_value);
        
    #else
    
        asm volatile("  absub       %[res], %[x]        # absolute value saturated to uint8 range  \n\
                        ": [res]"=b"(res_u32) : [x] "b" (x_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
        
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Abs_s8_s8_Inl(sint8 x_value)
{
    return (rba_MfxMPCCut2_Prv_Abs_s32_s8_Inl(x_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Abs_s8_u8_Inl(sint8 x_value)
{
    return (rba_MfxMPCCut2_Prv_Abs_s32_u8_Inl(x_value));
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
 * AR40.7.2.0; 1     28.05.2014 MRE1COB
 *   BMW_Phase2 Delivery
 * 
 * AR40.7.2.0; 0     28.05.2014 MRE1COB
 *   Mfx_Sources_BMW_Phase2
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
 * End of header file: $Name______:rba_MfxMPCCut2_Stat_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCUT2_STAT_INL_H */
#endif
