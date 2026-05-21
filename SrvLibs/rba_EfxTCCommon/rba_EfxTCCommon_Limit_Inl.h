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
 * $Namespace_:\Comp\rba_EfxTCCommon$
 * $Class_____:H$
 * $Name______:rba_EfxTCCommon_Limit_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXTCCOMMON_LIMIT_INL_H
#define RBA_EFXTCCOMMON_LIMIT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxTCCommon_Prv_TypeLimiter_s32_s16_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_s32_u16_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_s32_u32_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_s32_u8_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_u32_s16_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_u32_s32_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_u32_s8_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_u32_u16_Inl
 * rba_EfxTCCommon_Prv_TypeLimiter_u32_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_EfxTCCommon_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val);
LOCAL_INLINE uint16 rba_EfxTCCommon_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val);
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val);
LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val);
LOCAL_INLINE sint16 rba_EfxTCCommon_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val);
LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val);
LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val);
LOCAL_INLINE uint16 rba_EfxTCCommon_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val);
LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_EfxTCCommon_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val)
{

    asm volatile("  sat.h   %[Input_Val]                   \n\
                 " : [Input_Val] "+&d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)Input_Val);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val)
{

    asm volatile("  sat.b   %[Input_Val]                   \n\
                 " : [Input_Val] "+&d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint8)Input_Val);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_EfxTCCommon_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val)
{

    asm volatile("  max    %[Input_Val], %[Input_Val], 0   \n\
                    sat.hu %[Input_Val]                    \n\
                 " : [Input_Val] "+d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16)Input_Val);

}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val)
{
    uint32 res_u32;
    asm volatile("  max   %[res_u32], %[Input_Val], 0      \n\
                 ": [res_u32] "=d" (res_u32) : [Input_Val] "d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return res_u32;
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val)
{

    asm volatile("  max    %[Input_Val], %[Input_Val], 0   \n\
                    sat.bu %[Input_Val]                    \n\
                 " : [Input_Val] "+&d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint8)Input_Val);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_EfxTCCommon_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val)
{

    asm volatile("  sat.hu  %[Input_Val],                  \n\
                    sat.h   %[Input_Val]                   \n\
                 " : [Input_Val] "+&d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)Input_Val);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val)
{
    asm volatile("  jz.t   %[Input_Val], 31, L1F_%=  # test if the upper bit cleared     \n\
                                                     # saturate otherwise                \n\
                    mov    %[Input_Val], -1          # load 0xFFFF FFFF                  \n\
                    sh     %[Input_Val], -1          # Input_Val contains 0x7FFF FFFF    \n\
            L1F_%=:                                                                       \n\
                 ": [Input_Val] "+&d" (Input_Val) );

    return ((sint32)Input_Val);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_EfxTCCommon_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val)
{

    asm volatile("  sat.bu  %[Input_Val]                   \n\
                    sat.b   %[Input_Val]                   \n\
                 " : [Input_Val] "+&d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint8)Input_Val);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_EfxTCCommon_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val)
{

    asm volatile("  sat.hu   %[Input_Val]                  \n\
                 " : [Input_Val] "+&d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16)Input_Val);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_EfxTCCommon_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val)
{

    asm volatile("  sat.bu   %[Input_Val]                  \n\
                 " : [Input_Val] "+&d" (Input_Val) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint8)Input_Val);

}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     20.07.2015 NDI1COB
 *   SAT builtins removed
 * 
 * AR40.8.0.0; 0     18.07.2014 MRE1COB
 *   LabelChanges
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library common TC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxTCCommon_Limit_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXTCCOMMON_LIMIT_INL_H */
#endif
