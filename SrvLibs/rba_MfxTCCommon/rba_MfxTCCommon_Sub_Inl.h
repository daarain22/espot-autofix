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
 * $Namespace_:\Comp\rba_MfxTCCommon$
 * $Class_____:H$
 * $Name______:rba_MfxTCCommon_Sub_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXTCCOMMON_SUB_INL_H
#define RBA_MFXTCCOMMON_SUB_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxTCCommon_Prv_AbsDiff_s16s16_u16_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_s16s16_u8_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_s32s32_s16_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_s32s32_s32_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_s32s32_s8_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_s32s32_u16_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_s32s32_u32_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_s32s32_u8_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u16u16_u16_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u32s32_u16_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u32s32_u32_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u32s32_u8_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u32u32_u16_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u32u32_u32_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u32u32_u8_Inl
 * rba_MfxTCCommon_Prv_AbsDiff_u8u8_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_s16s16_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_s16s16_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_s16s16_u16_Inl
 * rba_MfxTCCommon_Prv_Sub_s16s16_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_s16u16_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_s32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_s32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Sub_s32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Sub_s32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_s32u32_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_s32u32_s32_Inl
 * rba_MfxTCCommon_Prv_Sub_s32u32_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_s32u32_u16_Inl
 * rba_MfxTCCommon_Prv_Sub_s32u32_u32_Inl
 * rba_MfxTCCommon_Prv_Sub_s32u32_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_s8s8_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_s8u8_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_u16s16_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_u16s16_u16_Inl
 * rba_MfxTCCommon_Prv_Sub_u16u16_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_u16u16_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_u16u16_u16_Inl
 * rba_MfxTCCommon_Prv_Sub_u16u16_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_u32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_u32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Sub_u32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_u32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Sub_u32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Sub_u32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_u32u32_s16_Inl
 * rba_MfxTCCommon_Prv_Sub_u32u32_s32_Inl
 * rba_MfxTCCommon_Prv_Sub_u32u32_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_u32u32_u16_Inl
 * rba_MfxTCCommon_Prv_Sub_u32u32_u32_Inl
 * rba_MfxTCCommon_Prv_Sub_u32u32_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_u8s8_u8_Inl
 * rba_MfxTCCommon_Prv_Sub_u8u8_s8_Inl
 * rba_MfxTCCommon_Prv_Sub_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_AbsDiff_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_AbsDiff_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_AbsDiff_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_AbsDiff_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_AbsDiff_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_AbsDiff_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_u8u8_u8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s32u32_s16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_s32u32_s32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s32u32_s8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_s32u32_u16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_s32u32_u32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_s32u32_u8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u16u16_s16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u16u16_s8_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u16u16_u8_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u8u8_s8_Inl(uint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_AbsDiff_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_AbsDiff_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_AbsDiff_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 temp_s32;

    asm volatile("  absdifs %0,%1,%2                  \n\
                    sat.h   %0,%0                     \n\
                 ":"=d"(temp_s32) : "d" (x_value), "d"(y_value));
                 /*     0            1        2 */

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)temp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_AbsDiff_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 temp_s32;


    asm volatile("  absdifs %0,%1,%2" : "=d" (temp_s32) : "d" (x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(temp_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_AbsDiff_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile("  absdifs %0,%1,%2                  \n\
                    sat.b   %0,%0                     \n\
                 ":"=d"(res_s32) : "d" (x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    /* Note: This Asm Code is generated (Uz = |Xx - Xx|) (Both arguments have the same type) */
    /* temporary variable used */
    asm volatile("  absdif %[res_u32], %[x_value], %[y_value] # Perform the absolute difference \n\
                    sat.hu %[res_u32]                         # Saturate on desired type u16    \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_AbsDiff_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;


    asm volatile("  absdif %[res_u32], %[x_value], %[y_value] # Perform the absolute difference \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

   /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
   /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
   return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    /* Note: This Asm Code is generated (Uz = |Xx - Xx|) (Both arguments have the same type) */
    /* temporary variable used */
    asm volatile("   absdif %[res_u32], %[x_value], %[y_value] # Perform the absolute difference \n\
                     sat.bu %[res_u32]                         # Saturate on desired type u8     \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_AbsDiff_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value >= 0: limited unsigned subtraction \n\
                    abs  %0, %2                         # else abs(y_value) \n\
                    adds.u  %0, %0, %1                  # and x_u32 + abs(y_value) \n\
                    j L3F_%=                            # jump to the end\n\
            L1F_%=:                                     # saturated unint subtraction \n\
                    jlt.u   %2, %1, L2F_%=              # if x_value > y_value, (x_value - y_value) \n\
                    subs.u %0, %2, %1                   # else x_value < y_value, (y_value - x_value)\n\
                    j L3F_%=                            # jump to the end \n\
            L2F_%=:                                     # saturated uint subtraction \n\
                    subs.u %0, %1, %2                   # x_value - y_value \n\
            L3F_%=:                                     #  \n\
                    sat.hu %0                           # limit to uint16 \n\
                " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_AbsDiff_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value >= 0: limited unsigned subtraction \n\
                    abs  %0, %2                         # else abs(y_value) \n\
                    adds.u  %0, %0, %1                  # and x_u32 + abs(y_value) \n\
                    j L3F_%=                            # jump to the end\n\
            L1F_%=:                                     # saturated unint subtraction \n\
                    jlt.u   %2, %1, L2F_%=              # if x_value > y_value, (x_value - y_value) \n\
                    subs.u %0, %2, %1                   # else x_value < y_value, (y_value - x_value)\n\
                    j L3F_%=                            # jump to the end \n\
            L2F_%=:                                     # saturated uint subtraction \n\
                    subs.u %0, %1, %2                   # x_value - y_value \n\
            L3F_%=:                                       \n\
                  " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value >= 0: limited unsigned subtraction \n\
                    abs  %0, %2                         # else abs(y_value) \n\
                    adds.u  %0, %0, %1                  # and x_u32 + abs(y_value) \n\
                    j L3F_%=                            # jump to the end\n\
            L1F_%=:                                     # saturated unint subtraction \n\
                    jlt.u   %2, %1, L2F_%=              # if x_value > y_value, (x_value - y_value) \n\
                    subs.u %0, %2, %1                   # else x_value < y_value, (y_value - x_value)\n\
                    j L3F_%=                            # jump to the end \n\
            L2F_%=:                                     # saturated uint subtraction \n\
                    subs.u %0, %1, %2                   # x_value - y_value \n\
            L3F_%=:                                       \n\
                    sat.bu %0                           # limit to uint8 \n\
                " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_AbsDiff_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    /* Note: This Asm Code is generated (Uz = |Xx - Xx|) (Both arguments have the same type) */
    /* temporary variable used */
    asm volatile("   subs.u %[res_u32], %[x_value], %[y_value]  # Perform a substraction                  \n\
                     jnz %[res_u32], L1F_%=                     # Second argument is smaller: keep result \n\
                     sub %[res_u32], %[y_value], %[x_value]     # Second argument is bigger: recompute    \n\
            L1F_%=:                                             #                                         \n\
                     sat.hu %[res_u32]                          # Saturate on desired type u16            \n\
                 "
                 : [res_u32]"=&d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_AbsDiff_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;


    asm volatile("  subs.u %[res_u32], %[x_value], %[y_value] # Perform a substraction                  \n\
                    jnz %[res_u32], L1F_%=                    # Second argument is smaller: keep result \n\
                    sub %[res_u32], %[y_value], %[x_value]    # Second argument is bigger: recompute    \n\
            L1F_%=:   #  \n\
                 "
                 : [res_u32]"=&d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

   /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
   /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
   return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile("   subs.u %[res_u32], %[x_value], %[y_value]    # Perform a substraction                  \n\
                     jnz %[res_u32], L1F_%=                       # Second argument is smaller: keep result \n\
                     sub %[res_u32], %[y_value], %[x_value]       # Second argument is bigger: recompute    \n\
            L1F_%=:                                               #                                         \n\
                     sat.bu %[res_u32]                            # Saturate on desired type u8             \n\
                 "
                 : [res_u32]"=&d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_AbsDiff_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_AbsDiff_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32u32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" subs  %0, %1, %2 \n\
                   sat.h %0, %0     \n\
                 ":"=d" (res_s32) : "d"(x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;


    asm volatile(" subs %0, %1, %2"
                   : "=&d" (res_s32) : "d"(x_value), "d"(y_value) );
                     /*     0                 1           2       */

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" subs     %0, %1, %2  \n\
                   sat.b    %0, %0      \n\
                 ": "=d" (res_s32) : "d"(x_value), "d"(y_value) );
                 /*       0            1        2   */

    /* MISRA RULE 9.1 VIOLATION: Res_s32 is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" subs     %0, %1, %2      \n\
                   max      %0, %0, 0       \n\
                   sat.hu   %0, %0          \n\
                 ":"=d" (res_s32) : "d"(x_value), "d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: Res_s32 is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  sub     %[res_u32], %[x], %[y]                # x - y                      \n\
                    lt      %[x], %[y], %[x]                      # compare x, y               \n\
                    seln    %[res_u32], %[x], %[x], %[res_u32]    # take difference or zero    \n\
                    ":[res_u32]"=&d"(res_u32), [x]"+d"(x_value) : [y]"d"(y_value));


    /* MISRA RULE 9.1 VIOLATION: res_u32 is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" subs     %0, %1, %2  \n\
                   max      %0, %0, 0   \n\
                   sat.bu   %0, %0      \n\
                 ": "=d" (res_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_s32u32_s16_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile("  movh   %0, 0x8000       # set res_s32 to MFX_MAXSINT32 +1 = MFX_MINSINT32\n\
                    jlt.u  %2, %0, L1F_%=   # if y_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jlt    %1, -1,  L2F_%=  # else, if x_value < -1, MFX_MINSINT32, jump to the end \n\
                    sub    %0, %1, %2       # else, else, unsigned subtraction \n\
                    jlt    %0, %1,  L2F_%=  # else, else, if res_s32 < x_s32, jump to the end \n\
                    movh  %0, 0x8000        # else, else, else, MFX_MINSINT32 \n\
                    j L2F_%=                # else, else, else, jump to the end \n\
            L1F_%=:                         # saturated sint subtraction \n\
                    subs %0, %1, %2         # x_value + y_value \n\
            L2F_%=:                          \n\
                    sat.h %0                # limitation to sint16 \n\
                    " : "=&d" (res_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16) res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_s32u32_s32_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;


    asm volatile("  movh   %0, 0x8000       # set res_s32 to MFX_MAXSINT32 +1 = MFX_MINSINT32\n\
                    jlt.u  %2, %0, L1F_%=   # if y_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jlt    %1, -1,  L2F_%=  # else, if x_value < -1, MFX_MINSINT32, jump to the end \n\
                    sub    %0, %1, %2       # else, else, unsigned subtraction \n\
                    jlt    %0, %1,  L2F_%=  # else, else, if res_s32 < x_s32, jump to the end \n\
                    movh  %0, 0x8000        # else, else, else, MFX_MINSINT32 \n\
                    j L2F_%=                # else, else, else, jump to the end \n\
            L1F_%=:                         # saturated sint subtraction \n\
                    subs %0, %1, %2         # x_value + y_value \n\
            L2F_%=:                          \n\
                    " : "=&d" (res_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s32u32_s8_Inl(sint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile("  movh   %0, 0x8000       # set res_s32 to MFX_MAXSINT32 +1 = MFX_MINSINT32\n\
                    jlt.u  %2, %0, L1F_%=   # if y_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jlt    %1, -1,  L2F_%=  # else, if x_value < -1, MFX_MINSINT32, jump to the end \n\
                    sub    %0, %1, %2       # else, else, unsigned subtraction \n\
                    jlt    %0, %1,  L2F_%=  # else, else, if res_s32 < x_s32, jump to the end \n\
                    movh  %0, 0x8000        # else, else, else, MFX_MINSINT32 \n\
                    j L2F_%=                # else, else, else, jump to the end \n\
            L1F_%=:                         # saturated sint subtraction \n\
                    subs %0, %1, %2         # x_value + y_value \n\
            L2F_%=:                          \n\
                    sat.b %0                # limitation to sint8 \n\
                    " : "=&d" (res_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint8) res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_s32u32_u16_Inl(sint32 x_value, uint32 y_value)
{
   uint32 res_u32;

    asm volatile(" max      %[res_u32]  , %[x_value], 0               # avoids negative value of x_s32    \n\
                   subs.u   %[res_u32]  , %[res_u32]  , %[y_value]    # saturated substraction            \n\
                   sat.hu   %[res_u32]                                # saturate to an uint16             \n\
                 "
                 : [res_u32]"=&d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_s32u32_u32_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;


    asm volatile(" max      %[res_u32]  , %[x_value], 0               # avoids negative value of x_s32    \n\
                   subs.u   %[res_u32]  , %[res_u32],   %[y_value]    # saturated substraction            \n\
                 "
                 : [res_u32]"=&d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_s32u32_u8_Inl(sint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" max      %[res_u32]  , %[x_value], 0            # avoids negative value of x_s32 \n\
                   subs.u   %[res_u32]  , %[res_u32]  , %[y_value] # saturated substraction         \n\
                   sat.bu   %[res_u32]                             # saturate to an unsigned byte   \n\
                 "
                 : [res_u32]"=&d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_u32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_u16_Inl((sint32)x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u16u16_s16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_s16_Inl((sint32)x_value, (sint32)y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u16u16_s8_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl((sint32)x_value, (sint32)y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u16u16_u8_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_u32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;

    asm volatile("  movh  %1, 0x8000                    # set res_s32 to MFX_MAXSINT32 +1\n\
                    jlt.u  %2, %1, L2F_%=               # if x_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jlt    %3,  0, L1F_%=               # else, if y_value is negative: MFX_MAXSINT32 \n\
                    sub    %0, %2, %3                   # else: calculate with unlimited unsigned subtraction \n\
                    jlt    %0, 0,  L1F_%=               # if res_s32 > MFX_MAXSINT32: MFX_MAXSINT32 \n\
                    j L3F_%=                            # jump to the end\n\
            L1F_%=:                                     # limitation to MFX_MAXSINT32 \n\
                    addi  %0, %1, -1                    # res_s32 = (MFX_MAXSINT32 + 1) -1 \n\
                    j L3F_%=                            # jump to the end\n\
            L2F_%=:                                     # saturated sint subtraction \n\
                    subs %0, %2, %3                     # x_value + y_value \n\
            L3F_%=:                                      \n\
                    sat.h %0                            # saturation to sint16\n\
                    " : "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;


    asm volatile("  movh  %1, 0x8000                    # set res_s32 to MFX_MAXSINT32 +1\n\
                    jlt.u  %2, %1, L2F_%=               # if x_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jlt    %3,  0, L1F_%=               # else, if y_value is negative: MFX_MAXSINT32 \n\
                    sub    %0, %2, %3                   # else: calculate with unlimited unsigned subtraction \n\
                    jlt    %0, 0,  L1F_%=               # if res_s32 > MFX_MAXSINT32: MFX_MAXSINT32 \n\
                    j L3F_%=                            # jump to the end\n\
            L1F_%=:                                     # limitation to MFX_MAXSINT32 \n\
                    addi  %0, %1, -1                    # res_s32 = (MFX_MAXSINT32 + 1) -1 \n\
                    j L3F_%=                            # jump to the end\n\
            L2F_%=:                                     # saturated sint subtraction \n\
                    subs %0, %2, %3                     # x_value + y_value \n\
            L3F_%=:                                      \n\
                    " : "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

                        /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
                        /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
     sint32 res_s32;
    sint32 tmp_s32;

    asm volatile("  movh  %1, 0x8000                    # set res_s32 to MFX_MAXSINT32 +1\n\
                    jlt.u  %2, %1, L2F_%=               # if x_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jlt    %3,  0, L1F_%=               # else, if y_value is negative: MFX_MAXSINT32 \n\
                    sub    %0, %2, %3                   # else: calculate with unlimited unsigned subtraction \n\
                    jlt    %0, 0,  L1F_%=               # if res_s32 > MFX_MAXSINT32: MFX_MAXSINT32 \n\
                    j L3F_%=                            # jump to the end\n\
            L1F_%=:                                     # limitation to MFX_MAXSINT32 \n\
                    addi  %0, %1, -1                    # res_s32 = (MFX_MAXSINT32 + 1) -1 \n\
                    j L3F_%=                            # jump to the end\n\
            L2F_%=:                                     # saturated sint subtraction \n\
                    subs %0, %2, %3                     # x_value + y_value \n\
            L3F_%=:                                      \n\
                    sat.b %0                            # saturation to sint8\n\
                    " : "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value >= 0: limited unsigned subtraction \n\
                    sub %0, %1, %2                      # else unlimited unsigned subtraction \n\
                    jge.u  %0, %1, L2F_%=               # y_value < 0 and no overflow, res_u32 > x_value \n\
                    movh   %0, 0x0000                   # set res_s32 zero \n\
                    addi   %0, %0, -1                   # set res_S32, MFX_MINUINT32 \n\
                    j L2F_%=                            # jump to the end\n\
            L1F_%=:                                     # saturated unsint addition \n\
                    subs.u %0, %1, %2                   # x_value - y_value \n\
            L2F_%=:                                      \n\
                    sat.hu %0                           # limit to uint16 \n\
                    " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  jge    %[y], 0, L1F_%=              # if y_value >= 0: do unsigned subtraction \n\
                    rsub   %[y]                         # make y positive                          \n\
                    adds.u %[res], %[x], %[y]           # res = x + { - (-y)}                      \n\
                    j      L2F_%=                       # exit                                     \n\
            L1F_%=: subs.u %[res], %[x], %[y]           # x - y                                    \n\
            L2F_%=:                                                                                \n\
                   " : [res] "=&d" (res_u32), [y] "+d"(y_value) : [x] "d"(x_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;

    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value >= 0: limited unsigned subtraction \n\
                    sub %0, %1, %2                      # else unlimited unsigned subtraction \n\
                    jge.u  %0, %1, L2F_%=               # y_value < 0 and no overflow, res_u32 > x_value \n\
                    movh   %0, 0x0000                   # set res_s32 zero \n\
                    addi   %0, %0, -1                   # set res_S32, MFX_MINUINT32 \n\
                    j L2F_%=                            # jump to the end\n\
            L1F_%=:                                     # saturated unsint addition \n\
                    subs.u %0, %1, %2                   # x_value - y_value \n\
            L2F_%=:                                      \n\
                    sat.bu %0                           # limit to uint8 \n\
                    " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Sub_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;

    asm volatile(" sub    %0, %2, %3           # unsaturated subtraction\n\
                   xor.t  %1, %2, 31, %3, 31   # unequal signs: TRUE, equal signs: FALSE \n\
                   jlt    %1, 1, L1F_%=        # equal signs, jump to the end \n\
                   xor.t  %1, %0, 31, %3, 31   # unequal signs: TRUE: overflow \n\
                   jlt    %1, 1, L1F_%=        # no overflow, jump to the end \n\
                   movh   %0, 0x8000           # limit, res_s32 = MFX_MINSINT32 \n\
                   jge    %2, 0, L1F_%=        # x_s32 < 0, MIN, jump to the end \n\
                   addi   %0, %0, -1           # x_s32 >0, MFX_MAXSINT32 \n\
            L1F_%=:                            # end \n\
                   sat.h   %0                  # limit to a half word \n\
                 ": "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Sub_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;


    asm volatile(" sub    %0, %2, %3           # unsaturated subtraction\n\
                   xor.t  %1, %2, 31, %3, 31   # unequal signs: TRUE, equal signs: FALSE \n\
                   jlt    %1, 1, L1F_%=        # equal signs, jump to the end \n\
                   xor.t  %1, %0, 31, %3, 31   # unequal signs: TRUE: overflow \n\
                   jlt    %1, 1, L1F_%=        # no overflow, jump to the end \n\
                   movh   %0, 0x8000           # limit, res_s32 = MFX_MINSINT32 \n\
                   jge    %2, 0, L1F_%=        # x_s32 < 0, MIN, jump to the end \n\
                   addi   %0, %0, -1           # x_s32 >0, MFX_MAXSINT32 \n\
            L1F_%=:                            # end \n\
                 ": "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;

    asm volatile(" sub    %0, %2, %3           # unsaturated subtraction\n\
                   xor.t  %1, %2, 31, %3, 31   # unequal signs: TRUE, equal signs: FALSE \n\
                   jlt    %1, 1, L1F_%=        # equal signs, jump to the end \n\
                   xor.t  %1, %0, 31, %3, 31   # unequal signs: TRUE: overflow \n\
                   jlt    %1, 1, L1F_%=        # no overflow, jump to the end \n\
                   movh   %0, 0x8000           # limit, res_s32 = MFX_MINSINT32 \n\
                   jge    %2, 0, L1F_%=        # x_s32 < 0, MIN, jump to the end \n\
                   addi   %0, %0, -1           # x_s32 >0, MFX_MAXSINT32 \n\
            L1F_%=:                            # end \n\
                   sat.b   %0                  # limit to a half word \n\
                 ": "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Sub_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subs.u   %[res_u32], %[x_value], %[y_value]    \n\
                   sat.hu   %[res_u32]                            \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Sub_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;


    asm volatile(" subs.u   %[res_u32], %[x_value], %[y_value]    \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" subs.u   %[res_u32], %[x_value], %[y_value]    \n\
                   sat.bu   %[res_u32]                            \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Sub_u8u8_s8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Sub_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Sub_u32u32_u8_Inl(x_value, y_value));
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
 *   Label Changes
 * 
 * AR40.6.0.1; 1     20.09.2013 MRE1COB
 *   Correction for Errata3652
 * 
 * AR40.6.0.1; 0     20.09.2013 MRE1COB
 *   Correction for Errata3652
 * 
 * AR40.6.0.0; 0     17.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     08.01.2013 VKA2FE
 *   Common Tricore specific implementations for Mfx (Fixed Point Math Routines 
 *   Library)
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point Math Routines Library Library common TC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxTCCommon_Sub_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXTCCOMMON_SUB_INL_H */
#endif
