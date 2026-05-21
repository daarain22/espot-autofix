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
 * $Name______:rba_MfxTCCommon_Stat_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXTCCOMMON_STAT_INL_H
#define RBA_MFXTCCOMMON_STAT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxTCCommon_Prv_Abs_s16_s16_Inl
 * rba_MfxTCCommon_Prv_Abs_s16_u16_Inl
 * rba_MfxTCCommon_Prv_Abs_s32_s16_Inl
 * rba_MfxTCCommon_Prv_Abs_s32_s32_Inl
 * rba_MfxTCCommon_Prv_Abs_s32_s8_Inl
 * rba_MfxTCCommon_Prv_Abs_s32_u16_Inl
 * rba_MfxTCCommon_Prv_Abs_s32_u32_Inl
 * rba_MfxTCCommon_Prv_Abs_s32_u8_Inl
 * rba_MfxTCCommon_Prv_Abs_s8_s8_Inl
 * rba_MfxTCCommon_Prv_Abs_s8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Abs_s16_s16_Inl(sint16 x_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Abs_s16_u16_Inl(sint16 x_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Abs_s32_s16_Inl(sint32 x_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Abs_s32_s32_Inl(sint32 x_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Abs_s32_s8_Inl(sint32 x_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Abs_s32_u16_Inl(sint32 x_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Abs_s32_u32_Inl(sint32 x_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Abs_s32_u8_Inl(sint32 x_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Abs_s8_s8_Inl(sint8 x_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Abs_s8_u8_Inl(sint8 x_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Abs_s16_s16_Inl(sint16 x_value)
{
    return (rba_MfxTCCommon_Prv_Abs_s32_s16_Inl(x_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Abs_s16_u16_Inl(sint16 x_value)
{
    return (rba_MfxTCCommon_Prv_Abs_s32_u16_Inl(x_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Abs_s32_s16_Inl(sint32 x_value)
{
    sint32 result_s32;

    asm volatile("absdifs %0,%1, 0  \n\
                  sat.h   %0,%0     \n\
                 ": "=d" (result_s32) : "d" (x_value) );
                 /*         0           1   */
    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16)result_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Abs_s32_s32_Inl(sint32 x_value)
{
    sint32 result_s32;


    asm volatile("absdifs %0,%1, 0 "
                :"=d"(result_s32) : "d"(x_value) );
                /*          0       1   */

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (result_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Abs_s32_s8_Inl(sint32 x_value)
{
    sint32 result_s32;

    asm volatile("  abss %[result_s32], %[x_value]  # compute saturated absolute value \n\
                    sat.b %[result_s32]             # limit the result to a s8         \n\
                 "
                 : [result_s32]"=d"(result_s32)
                 : [x_value]"d"(x_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)result_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Abs_s32_u16_Inl(sint32 x_value)
{
    uint32 result_u32;

    asm volatile("  abs %[result_u32], %[x_value]  # compute absolute value     \n\
                    sat.hu %[result_u32]           # limit the result to an u16 \n\
                 "
                 : [result_u32]"=d"(result_u32)
                 : [x_value]"d"(x_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)result_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Abs_s32_u32_Inl(sint32 x_value)
{
    uint32 result_u32;


    asm volatile("  abs %[result_u32], %[x_value] # compute absolute value \n\
                 "
                 : [result_u32]"=d"(result_u32)
                 : [x_value]"d"(x_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (result_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Abs_s32_u8_Inl(sint32 x_value)
{
    sint32 result_s32;

    asm volatile("absdifs %0,%1, 0  \n\
                  sat.bu %0, %0     \n\
                 ":"=d" (result_s32 ): "d" (x_value) );
                /*         0           1   */

     /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
     /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)result_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Abs_s8_s8_Inl(sint8 x_value)
{
    return (rba_MfxTCCommon_Prv_Abs_s32_s8_Inl(x_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Abs_s8_u8_Inl(sint8 x_value)
{
    return (rba_MfxTCCommon_Prv_Abs_s32_u8_Inl(x_value));
}

/*********************************************************************************************************************/


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     20.07.2015 NDI1COB
 *   SAT builtins removed
 * 
 * AR40.6.0.0; 0     18.07.2013 MRE1COB
 *   Assembly Optimized Implementation of Mathematical Fixed Point Services for 
 *   TCCommon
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
 * End of header file: $Name______:rba_MfxTCCommon_Stat_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXTCCOMMON_STAT_INL_H */
#endif
