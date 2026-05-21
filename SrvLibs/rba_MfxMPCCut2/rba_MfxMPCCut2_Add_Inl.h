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
 * $Name______:rba_MfxMPCCut2_Add_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCUT2_ADD_INL_H
#define RBA_MFXMPCCUT2_ADD_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCut2_Prv_Add_s16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Add_s16s16_s8_Inl
 * rba_MfxMPCCut2_Prv_Add_s16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Add_s16s16_u8_Inl
 * rba_MfxMPCCut2_Prv_Add_s32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Add_s32s32_s32_Inl
 * rba_MfxMPCCut2_Prv_Add_s32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Add_s32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Add_s32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Add_s32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Add_s8s8_s8_Inl
 * rba_MfxMPCCut2_Prv_Add_s8s8_u8_Inl
 * rba_MfxMPCCut2_Prv_Add_u16s16_s16_Inl
 * rba_MfxMPCCut2_Prv_Add_u16s16_u16_Inl
 * rba_MfxMPCCut2_Prv_Add_u16u16_u16_Inl
 * rba_MfxMPCCut2_Prv_Add_u32s32_s16_Inl
 * rba_MfxMPCCut2_Prv_Add_u32s32_s8_Inl
 * rba_MfxMPCCut2_Prv_Add_u32s32_u16_Inl
 * rba_MfxMPCCut2_Prv_Add_u32s32_u32_Inl
 * rba_MfxMPCCut2_Prv_Add_u32s32_u8_Inl
 * rba_MfxMPCCut2_Prv_Add_u32u32_s16_Inl
 * rba_MfxMPCCut2_Prv_Add_u32u32_s32_Inl
 * rba_MfxMPCCut2_Prv_Add_u32u32_s8_Inl
 * rba_MfxMPCCut2_Prv_Add_u32u32_u16_Inl
 * rba_MfxMPCCut2_Prv_Add_u32u32_u32_Inl
 * rba_MfxMPCCut2_Prv_Add_u32u32_u8_Inl
 * rba_MfxMPCCut2_Prv_Add_u8s8_s8_Inl
 * rba_MfxMPCCut2_Prv_Add_u8s8_u8_Inl
 * rba_MfxMPCCut2_Prv_Add_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Add_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Add_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Add_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Add_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Add_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_u8s8_s8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_add_sat_sint16(x_value, y_value);
    #else 
        sint32 res_s32;
    
        asm volatile("  addhss      %[r], %[x], %[y]    # addition saturated to sint16 range \n\
                    ": [r]"=b"(res_s32) : [x] "b" ((sint32)x_value), [y] "b" ((sint32)y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16)res_s32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Add_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Add_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxMPCCut2_Prv_Add_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_signed(__builtin_vle_add_sat_sint32(x_value, y_value));
    #else 
        sint32 res_s32;
        
        asm volatile("  addwss      %[r], %[x], %[y]    # addition saturated to sint32 range \n\
                        satshs      %[r], %[r]          # sint16 saturation                  \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Add_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_add_sat_sint32(x_value, y_value);
    #else 
        sint32 res_s32;
    
        asm volatile("  addwss      %[r], %[x], %[y]    # addition saturated to sint32 range \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint8_signed(__builtin_vle_add_sat_sint32(x_value, y_value));
    #else 
        sint32 res_s32;
        
        asm volatile("  addwss      %[r], %[x], %[y]    # addition saturated to sint32 range \n\
                        satsbs      %[r], %[r]          # sint8 saturation                   \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) :  "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint16_signed(__builtin_vle_add_sat_sint32(x_value, y_value));
    #else 
        uint32 res_u32;
        
        asm volatile("  addwss      %[r], %[x], %[y]    # addition saturated to sint32 range \n\
                        satuhs      %[r], %[r]          # sint8 saturation                   \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer"   );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Add_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  or.         %[r], %[x], %[y]    # check if x and y both positive     \n\
                    add         %[r], %[x], %[y]    # r = x + y                          \n\
                    bgt         L1F_%=              # exit since no overflow possible    \n\
                    addwss      %[r], %[x], %[y]    # addition saturated to sint32 range \n\
                    satuws      %[r], %[r]          # uint32 saturation                  \n\
            L1F_%=:                                 #                                    \n\
                 ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );
    
    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint8_signed(__builtin_vle_add_sat_sint32(x_value, y_value));
    #else 
        uint32 res_u32;

        asm volatile("  addwss      %[r], %[x], %[y]    # addition saturated to sint32 range \n\
                        satubs      %[r], %[r]          # sint8 saturation                   \n\
                     ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );
        
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_add_sat_sint8(x_value, y_value);
    #else 
        sint32 res_s32;

        asm volatile("  addbss      %[r], %[x], %[y]    # addition saturated to sint8 range \n\
                    ": [r]"=b"(res_s32) : [x] "b" ((sint32)x_value), [y] "b" ((sint32)y_value) : "xer" );

                    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
                    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8)res_s32);
    #endif
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxMPCCut2_Prv_Add_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    sint32 res_s32;

    asm volatile("  add         %[r], %[x], %[y]    # add x_value and y_value           \n\
                ": [r]"=b"(res_s32) : [x] "b" ((uint32)x_value), [y] "b" ((sint32)y_value) : );    
                
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_sint16_signed(res_s32));
    #else
        asm volatile("     satshs      %[r], %[r]          # sint16 saturation                 \n\
                    ": [r]"+b"(res_s32) :  : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    uint32 res_u32;
    
    asm volatile("  add         %[r], %[x], %[y]    # add x_value and y_value           \n\
                ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((sint32)y_value) : );
                
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_uint16_signed(res_u32));
    #else
        asm volatile("  satuhs      %[r], %[r]          # uint16 saturation                 \n\
                    ": [r]"+b"(res_u32) : : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    #ifdef __PPC_SAT__
        return(__builtin_vle_add_sat_uint16(x_value, y_value));
    #else
        uint32 res_u32;
    
        asm volatile("  addhus      %[r], %[x], %[y]    # addition saturated to uint16 range \n\
                 ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((uint32)y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16)res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;
    
    asm volatile("  add         %[r], %[x], %[y]      # x+y                     \n\
                    li          %[temp], 0x7fff       # load maxsint16          \n\
                    cmpw        cr0, %[r], %[y]       # detect overflow (r < y) \n\
                    isellt      %[r], %[temp], %[r]   # res < y ? Max : res     \n\
                ": [r]"=&b"(res_s32), [temp] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                 : "cc" );
                
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_sint16_signed(res_s32));
    #else
        asm volatile(" satshs      %[r], %[r]          # sint16 saturation       \n\
                ": [r]"+b"(res_s32) : :  "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    uint32 temp_u32;
    
    asm volatile("  add         %[r], %[x], %[y]      # x+y                     \n\
                    li          %[temp], 0x7fff       # load maxsint16          \n\
                    cmpw        cr0, %[r], %[y]       # detect overflow (r < y) \n\
                    isellt      %[r], %[temp], %[r]   # res < y ? Max : res     \n\
                ": [r]"=&b"(res_s32), [temp] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                 : "cc" );    
                
    #ifdef __PPC_SAT__            
        return (__builtin_vle_sat_sint8_signed(res_s32));
    #else    
        asm volatile(" satsbs      %[r], %[r]            # sint8 saturation        \n\
                ": [r]"+b"(res_s32)  : : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;
    
    asm volatile("  add         %[r], %[x], %[y]      # x+y                     \n\
                    li          %[temp], 0xffff       # load maxuint16          \n\
                    cmpw        cr0, %[r], %[y]       # detect overflow (r < y) \n\
                    isellt      %[r], %[temp], %[r]   # res < y ? Max : res     \n\
                ": [r]"=&b"(res_u32), [temp] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                 : "cc" );
    
    #ifdef __PPC_SAT__    
        return (__builtin_vle_sat_uint16_signed(res_u32));
    #else  
        asm volatile(" satuhs      %[r], %[r]            # uint16 saturation       \n\
                ": [r]"+b"(res_u32) : : "xer" );
              
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Add_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  addwus      %[r], %[x], %[y]    # addition saturated to uint32 range  \n\
                    cmpwi       cr0, %[y], 0        # check the sign of y                 \n\
                    bge         L1F_%=              # exit                                \n\
                    add         %[r], %[x], %[y]    # r = x + y                           \n\
                    cmplw       cr0, %[r], %[x]     # y < 0, if |y| > x, res_u32 > x      \n\
                    blt         L1F_%=              # branch to overflow saturation       \n\
                    li          %[r], 0             # else do underflow saturation        \n\
            L1F_%=:                                 #                                     \n\
                ": [r]"=&b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "cc", "xer" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 temp_u32;
    
    asm volatile(" add         %[r], %[x], %[y]      # x+y                     \n\
                   li          %[temp], 0xff         # load maxuint8           \n\
                   cmpw        cr0, %[r], %[y]       # detect overflow (r < y) \n\
                   isellt      %[r], %[temp], %[r]   # res < y ? Max : res     \n\
               ": [r]"=&b"(res_u32), [temp] "=&b" (temp_u32) : [x] "b" (x_value), [y] "b" (y_value)
                : "cc" );
    
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_uint8_signed(res_u32));
    #else  
        asm volatile(" satubs      %[r], %[r]            # uint8 saturation        \n\
                    ": [r] "+b"(res_u32) : : "xer" );
                
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCut2_Prv_Add_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint16_unsigned(__builtin_vle_add_sat_uint32(x_value, y_value));
    #else  
        sint32 res_s32;
        
        asm volatile(" addwus      %[r], %[x], %[y]    # addition saturated to uint32 range \n\
                       satshu      %[r], %[r]          # sint16 saturation                  \n\
                 ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint16) res_s32);
    #endif        
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCut2_Prv_Add_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__    
        return __builtin_vle_sat_sint32_unsigned(__builtin_vle_add_sat_uint32(x_value, y_value));
    #else  
        sint32 res_s32;
        
        asm volatile(" addwus      %[r], %[x], %[y]    # addition saturated to uint32 range \n\
                       satswu      %[r], %[r]          # sint32 saturation                  \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_s32);
    #endif
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_sint8_unsigned(__builtin_vle_add_sat_uint32(x_value, y_value));
    #else 
        sint32 res_s32;

        asm volatile("  addwus      %[r], %[x], %[y]    # addition saturated to uint32 range \n\
                        satsbu      %[r], %[r]          # sint8 saturation                   \n\
                    ": [r]"=b"(res_s32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCut2_Prv_Add_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return __builtin_vle_sat_uint16_unsigned(__builtin_vle_add_sat_uint32(x_value, y_value));
    #else 
        uint32 res_u32;
        
        asm volatile(" addwus      %[r], %[x], %[y]    # addition saturated to uint32 range \n\
                       satuhu      %[r], %[r]          # uint16 saturation                  \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint16) res_u32);
    #endif        
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCut2_Prv_Add_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    #ifdef __PPC_SAT__
        return (__builtin_vle_add_sat_uint32(x_value, y_value));
    #else 
        uint32 res_u32;
    
        asm volatile("  addwus      %[r], %[x], %[y]    # addition saturated to uint32 range \n\
                    ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return (res_u32);
    #endif        
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_uint8_unsigned(__builtin_vle_add_sat_uint32(x_value, y_value)));
    #else     
        uint32 res_u32;
    
        asm volatile("  addwus      %[r], %[x], %[y]    # addition saturated to uint32 range \n\
                        satubu      %[r], %[r]          # uint8 saturation                   \n\
                        ": [r]"=b"(res_u32) : [x] "b" (x_value), [y] "b" (y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCut2_Prv_Add_u8s8_s8_Inl(uint8 x_value, sint8 y_value)
{
    sint32 res_s32;

    asm volatile("  add         %[r], %[x], %[y]    # add x_value and y_value           \n\
                ": [r]"=b"(res_s32) : [x] "b" ((uint32)x_value), [y] "b" ((sint32)y_value) : );
                
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_sint8_signed(res_s32));
    #else 
        asm volatile(" satsbs      %[r], %[r]          # sint8 saturation                  \n\
                 ": [r]"+b"(res_s32) : : "xer" );
    
        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((sint8) res_s32);
    #endif        
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    uint32 res_u32;

    asm volatile("  add         %[r], %[x], %[y]    # add x_value and y_value           \n\
                ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((sint32)y_value) : );
                
    #ifdef __PPC_SAT__
        return (__builtin_vle_sat_uint8_signed(res_u32));
    #else 
        asm volatile("  satubs      %[r], %[r]          # uint8 saturation                  \n\
                    ": [r]"+b"(res_u32) : : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8) res_u32);
    #endif    
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCut2_Prv_Add_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    uint32 res_u32;
    
    #ifdef __PPC_SAT__
        return (__builtin_vle_add_sat_uint8(x_value, y_value));
    #else 
        asm volatile("  addbus      %[r], %[x], %[y]    # addition saturated to uint8 range \n\
                    ": [r]"=b"(res_u32) : [x] "b" ((uint32)x_value), [y] "b" ((uint32)y_value) : "xer" );

        /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
        return ((uint8)res_u32);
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
 * AR40.7.2.0; 1     28.05.2014 MRE1COB
 *   BMW_Phase2 Delivery
 * 
 * AR40.7.2.0; 0     28.05.2014 MRE1COB
 *   Mfx_Sources_BMW_Phase2
 * 
 * AR40.7.0.0; 1     10.01.2014 MRE1COB
 *   Added review comments
 * 
 * AR40.7.0.0; 0     07.01.2014 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxMPCCut2_Add_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCUT2_ADD_INL_H */
#endif
