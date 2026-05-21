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
 * $Namespace_:\Comp\rba_EfxMPCCommon$
 * $Class_____:H$
 * $Name______:rba_EfxMPCCommon_Limit_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXMPCCOMMON_LIMIT_INL_H
#define RBA_EFXMPCCOMMON_LIMIT_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxMPCCommon_Prv_TypeLimiter_s32_s16_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_s32_s8_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_s32_u16_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_s32_u32_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_s32_u8_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_u32_s16_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_u32_s32_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_u32_s8_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_u32_u16_Inl
 * rba_EfxMPCCommon_Prv_TypeLimiter_u32_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_EfxMPCCommon_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val);
LOCAL_INLINE sint8 rba_EfxMPCCommon_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val);
LOCAL_INLINE uint16 rba_EfxMPCCommon_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val);
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val);
LOCAL_INLINE uint8 rba_EfxMPCCommon_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val);
LOCAL_INLINE sint16 rba_EfxMPCCommon_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val);
LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val);
LOCAL_INLINE sint8 rba_EfxMPCCommon_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val);
LOCAL_INLINE uint16 rba_EfxMPCCommon_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val);
LOCAL_INLINE uint8 rba_EfxMPCCommon_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */

 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint16 rba_EfxMPCCommon_Prv_TypeLimiter_s32_s16_Inl(sint32 Input_Val)
{
    sint32 res_s32;
    sint32 tmp_s32;

    /* 4 -6  cycles required */
    asm volatile(" li        %[res], 0xffff8000     # load minsint16 in variable res    \n\
                   cmpw       cr0, %[x], %[res]     # compare (signed) x with minsint16 \n\
                   li         %[t], 0x7fff          # load maxsint16 in variable t      \n\
                   iselgt     %[res], %[x], %[res]  # x > 0x8000 ? x : 0x8000           \n\
                   cmpw       cr0,%[x],%[t]         # compare (signed) x with maxsint16 \n\
                   iselgt     %[res],%[t],%[res]    #  x > 0x7fff ? 0x7fff : res        \n\
                  ": [res]"=&b"(res_s32), [t]"=&b"(tmp_s32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/

 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint8 rba_EfxMPCCommon_Prv_TypeLimiter_s32_s8_Inl(sint32 Input_Val)
{
    sint32 res_s32;
    sint32 tmp_s32;

    /* 6 cycles required */
    asm volatile(" li        %[res], 0xffffff80   # load minsint8 in variable res     \n\
                  cmpw       cr0, %[x], %[res]    # compare (signed) x with minsint8  \n\
                  li         %[t], 0x7f           # load maxsint8 in variable t       \n\
                  iselgt     %[res],%[x],%[res]   # x > 0x80 ? x : 0x80               \n\
                  cmpw       cr0,%[x],%[t]        # compare (signed) x with maxsint8  \n\
                  iselgt     %[res],%[t],%[res]   #  x > 0x7f ? 0x7f : res            \n\
               ": [res]"=&b"(res_s32), [t]"=&b"(tmp_s32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/

 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint16 rba_EfxMPCCommon_Prv_TypeLimiter_s32_u16_Inl(sint32 Input_Val)
{
    uint32 res_u32;
    uint32 tmp_u32;

    /* 4 - 6 cycles required */
    asm volatile("  li      %[res],0                # save minuint16 in res                 \n\
                    cmpwi    cr0, %[x], 0           # signed comparison x with 0            \n\
                    li      %[t],0xffff             # save maxuint16 in t                   \n\
                    iselgt  %[res],%[x], %[res]     # x > 0 ? x : 0                         \n\
                    cmpw    cr0,%[x],%[t]           # signed comparision of x and maxuint16 \n\
                    iselgt  %[res],%[t],%[res]      # x > maxuint16 ? maxuint16 : res       \n\
                ": [res]"=&b"(res_u32), [t] "=&b" (tmp_u32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/

 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxMPCCommon_Prv_TypeLimiter_s32_u32_Inl(sint32 Input_Val)
{
    uint32 res_u32;

    /* 2 cycles required */
    asm volatile("  cmpwi       cr0, %[x], 0x0         # signed comparison; result in cr0          \n\
                    isellt      %[res], %%r0,%[x]      # integer select less than; x < 0 ? 0 : x   \n\
                  ": [res]"=&b"(res_u32) : [x]"b"(Input_Val) : "cc", "r0" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/

 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint8 rba_EfxMPCCommon_Prv_TypeLimiter_s32_u8_Inl(sint32 Input_Val)
{
    uint32 res_u32;
    uint32 tmp_u32;

    /* 4- 6 cycles required */
    asm volatile(" li          %[res],0x0              # save minuint8 in variable res     \n\
                   cmpwi        cr0, %[x], 0           # signed comparison x with 0        \n\
                   iselgt      %[res], %[x], %[res]    # x > 0 ? x : 0                     \n\
                   li          %[t],0xff               # load maxuint8                     \n\
                   cmpw        cr0,%[x],%[t]           # signed comparison x with 0xff     \n\
                   iselgt      %[res],%[t],%[res]      # x > 0xff ? 0xff : res             \n\
                ": [res]"=&b"(res_u32), [t] "=&b" (tmp_u32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
}

/*********************************************************************************************************************/

 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint16 rba_EfxMPCCommon_Prv_TypeLimiter_u32_s16_Inl(uint32 Input_Val)
{
    sint32 res_s32;

    /* 3 cycles requried */
    asm volatile("  li          %[res],0x7fff       # load maxsint16 into res                   \n\
                    cmpli       cr0,%[x],0x7fff     # unsigned logical compare; result in cr0   \n\
                    isellt      %[res],%[x],%[res]  # x > 0x7fff ? 0x7fff : x                   \n\
                 ": [res]"=&b"(res_s32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) res_s32);
}

/*********************************************************************************************************************/

 /* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxMPCCommon_Prv_TypeLimiter_u32_s32_Inl(uint32 Input_Val)
{
    sint32 res_s32;

    /* 4 cycles required */
    asm volatile("  lis         %[res], 0x7fff       # load minsint32 in t1                     \n\
                    ori         %[res],%[res],0xffff # has to be done in 2 steps                \n\
                    cmpl        cr0,%[x],%[res]      # unsigned logical compare; result in cr0  \n\
                    isellt      %[res],%[x],%[res]   # x < maxsint32 ? x : maxsint32            \n\
                 ": [res]"=&b"(res_s32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint8 rba_EfxMPCCommon_Prv_TypeLimiter_u32_s8_Inl(uint32 Input_Val)
{
    sint32 res_s32;

    /* 3 cycles requried */
    asm volatile("  cmpli      cr0,%[x],0x7f       # unsigned logical compare; result in cr0    \n\
                    li          %[res],0x7f         # load maxsint8 value                       \n\
                    isellt      %[res],%[x],%[res]  # x > 0x7f ? 0x7f : x                       \n\
                ": [res]"=&b"(res_s32): [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) res_s32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint16 rba_EfxMPCCommon_Prv_TypeLimiter_u32_u16_Inl(uint32 Input_Val)
{
    uint32 res_u32;

    /* 3 cycles required */
    asm volatile("  li          %[res],0xffff       # load maxuint16 into variable t          \n\
                    cmplwi      cr0, %[x],0xffff    # unsigned logical compare; result in cr0 \n\
                    isellt      %[res],%[x],%[res]  # x > 0xffff ? 0xffff : x                 \n\
                 ": [res]"=&b"(res_u32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16) res_u32);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint8 rba_EfxMPCCommon_Prv_TypeLimiter_u32_u8_Inl(uint32 Input_Val)
{
    uint32 res_u32;

    /* 3 cycles required */
    asm volatile(" li          %[res],0xff         # load maxuint8 into variable t             \n\
                   cmpli       cr0,%[x],0xff       # unsigned logical compare; result in cr0   \n\
                   isellt      %[res],%[x],%[res]  # x > 0xff ? 0xff : x                       \n\
                ": [res]"=&b"(res_u32) : [x] "b" (Input_Val) : "cc" );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) res_u32);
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
 * AR40.6.0.0; 0     17.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.5.0.0; 1     09.01.2013 VKA2FE
 *   Common MPC specific implementations for Efx (Extended Fixed Point Routines 
 *   Library)
 * 
 * AR40.5.0.0; 0     14.12.2012 VKA2FE
 *   Extended Fixed Point Routines Library common MPC specific implementation
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_EfxMPCCommon_Limit_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXMPCCOMMON_LIMIT_INL_H */
#endif
