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
 * $Namespace_:\Comp\rba_MfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_MfxMPCCommon_Stat_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXMPCCOMMON_STAT_INL_H
#define RBA_MFXMPCCOMMON_STAT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxMPCCommon_Prv_Abs_s16_s16_Inl
 * rba_MfxMPCCommon_Prv_Abs_s16_u16_Inl
 * rba_MfxMPCCommon_Prv_Abs_s32_s16_Inl
 * rba_MfxMPCCommon_Prv_Abs_s32_s32_Inl
 * rba_MfxMPCCommon_Prv_Abs_s32_s8_Inl
 * rba_MfxMPCCommon_Prv_Abs_s32_u16_Inl
 * rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl
 * rba_MfxMPCCommon_Prv_Abs_s32_u8_Inl
 * rba_MfxMPCCommon_Prv_Abs_s8_s8_Inl
 * rba_MfxMPCCommon_Prv_Abs_s8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Abs_s16_s16_Inl(sint16 x_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Abs_s16_u16_Inl(sint16 x_value);
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Abs_s32_s16_Inl(sint32 x_value);
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Abs_s32_s32_Inl(sint32 x_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Abs_s32_s8_Inl(sint32 x_value);
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Abs_s32_u16_Inl(sint32 x_value);
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(sint32 x_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Abs_s32_u8_Inl(sint32 x_value);
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Abs_s8_s8_Inl(sint8 x_value);
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Abs_s8_u8_Inl(sint8 x_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Abs_s16_s16_Inl(sint16 x_value)
{
    return (rba_MfxMPCCommon_Prv_Abs_s32_s16_Inl(x_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Abs_s16_u16_Inl(sint16 x_value)
{
    return (rba_MfxMPCCommon_Prv_Abs_s32_u16_Inl(x_value));
}
/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxMPCCommon_Prv_Abs_s32_s16_Inl(sint32 x_value)
{
    sint32 res_s32;
    
    asm volatile("  neg.   %[res], %[x]               #negate the input value                       \n\
                    iselgt %[res], %[res], %[x]       #select the greatest of x and -x              \n\
                    li     %[x], 0x7fff               #load maxsint16 value to x                    \n\
                    cmplw  %[res], %[x]               #compare the result with the maxsint16        \n\
                    isellt %[res], %[res], %[x]       # if result is greater, then load maxsint16   \n\
                  ": [res] "=b" (res_s32),[x] "+b" (x_value) : : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxMPCCommon_Prv_Abs_s32_s32_Inl(sint32 x_value)
{
    sint32 res_s32;

    asm volatile("  neg.    %[res], %[x]             # negate x                             \n\
                    iselgt  %[res], %[res], %[x]     # take(x>0)? x:-x                      \n\
                    lis     %[x], 0x7fff             # load high part of maxsint32: 0x7fff  \n\
                    ori     %[x],%[x],0xffff         # load low part of maxsint32:  0xffff  \n\
                    cmpwi   %[res], 0                # check if res was positive            \n\
                    isellt  %[res], %[x], %[res]     # take res or maxsint32                \n\
                    ": [res]"=b"(res_s32), [x] "+b" (x_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Abs_s32_s8_Inl(sint32 x_value)
{
    sint32 res_s32;

    asm volatile("  neg.   %[res], %[x]               #negate the input value                       \n\
                    iselgt %[res], %[res], %[x]       #select the greatest of x and -x              \n\
                    li     %[x], 0x7f                 #load maxsint8 value to x                     \n\
                    cmplw  %[res], %[x]               #compare the result with the maxsint8         \n\
                    isellt %[res], %[res], %[x]       # if result is greater, then load maxsint8    \n\
                   ": [res] "=b" (res_s32), [x] "+b" (x_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxMPCCommon_Prv_Abs_s32_u16_Inl(sint32 x_value)
{
    uint32 res_u32;

    asm volatile("  neg.   %[res], %[x]               #negate the input value                       \n\
                    iselgt %[res], %[res], %[x]       #select the greatest of x and -x              \n\
                    li     %[x], 0xffff               #load maxuint16 value to x                    \n\
                    cmplw  %[res], %[x]               #compare the result with the maxuint16        \n\
                    isellt %[res], %[res], %[x]       # if result is greater, then load maxuint16   \n\
                  ": [res] "=b" (res_u32), [x] "+b" (x_value)  : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxMPCCommon_Prv_Abs_s32_u32_Inl(sint32 x_value)
{
    uint32 res_u32;

     asm volatile(" neg.    %[res], %[x]             # negate x                             \n\
                    iselgt  %[res], %[res], %[x]     # take x or -x                         \n\
                    ": [res]"=&b"(res_u32) : [x] "b" (x_value) : "cc");

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Abs_s32_u8_Inl(sint32 x_value)
{
    uint32 res_u32;


    asm volatile("  neg.   %[res], %[x]               #negate the input value                       \n\
                    iselgt %[res], %[res], %[x]       #select the greatest of x and -x              \n\
                    li     %[x], 0xff                 #load maxuint8 value to x                     \n\
                    cmplw  %[res], %[x]               #compare the result with the maxsint8         \n\
                    isellt %[res], %[res], %[x]       # if result is greater, then load maxsint8    \n\
                  ": [res] "=b" (res_u32), [x] "+b" (x_value) : : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxMPCCommon_Prv_Abs_s8_s8_Inl(sint8 x_value)
{
    return (rba_MfxMPCCommon_Prv_Abs_s32_s8_Inl(x_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxMPCCommon_Prv_Abs_s8_u8_Inl(sint8 x_value)
{
    return (rba_MfxMPCCommon_Prv_Abs_s32_u8_Inl(x_value));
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
 * AR40.6.0.0; 0     17.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     09.01.2013 VKA2FE
 *   Common MPC specific implementations for Mfx (Fixed Point Math Routines 
 *   Library)
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Fixed Point Math Routines Library Library common MPC specific 
 *   implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_MfxMPCCommon_Stat_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXMPCCOMMON_STAT_INL_H */
#endif
