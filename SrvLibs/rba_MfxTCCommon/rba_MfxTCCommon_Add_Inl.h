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
 * $Name______:rba_MfxTCCommon_Add_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXTCCOMMON_ADD_INL_H
#define RBA_MFXTCCOMMON_ADD_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxTCCommon_Prv_Add_s16s16_s16_Inl
 * rba_MfxTCCommon_Prv_Add_s16s16_s8_Inl
 * rba_MfxTCCommon_Prv_Add_s16s16_u16_Inl
 * rba_MfxTCCommon_Prv_Add_s16s16_u8_Inl
 * rba_MfxTCCommon_Prv_Add_s32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Add_s32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Add_s32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Add_s32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Add_s32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Add_s8s8_s8_Inl
 * rba_MfxTCCommon_Prv_Add_s8s8_u8_Inl
 * rba_MfxTCCommon_Prv_Add_u16s16_s16_Inl
 * rba_MfxTCCommon_Prv_Add_u16s16_u16_Inl
 * rba_MfxTCCommon_Prv_Add_u16u16_u16_Inl
 * rba_MfxTCCommon_Prv_Add_u32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Add_u32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Add_u32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Add_u32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Add_u32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Add_u32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Add_u32u32_s16_Inl
 * rba_MfxTCCommon_Prv_Add_u32u32_s32_Inl
 * rba_MfxTCCommon_Prv_Add_u32u32_s8_Inl
 * rba_MfxTCCommon_Prv_Add_u32u32_u16_Inl
 * rba_MfxTCCommon_Prv_Add_u32u32_u32_Inl
 * rba_MfxTCCommon_Prv_Add_u32u32_u8_Inl
 * rba_MfxTCCommon_Prv_Add_u8s8_s8_Inl
 * rba_MfxTCCommon_Prv_Add_u8s8_u8_Inl
 * rba_MfxTCCommon_Prv_Add_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Add_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Add_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Add_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Add_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Add_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_u8s8_s8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" adds %0, %1, %2    \n\
                   sat.h %0,%0        \n\
                 ":"=d"(res_s32): "d"(x_value), "d"(y_value));
                 /*         0            1             2      */

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Add_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;


    asm volatile(" adds %0, %1, %2    \n\
                 ":"=d" (res_s32) : "d"(x_value), "d"(y_value) );
                 /*         0              1             2   */

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" adds     %[res_s32], %[x_value], %[y_value]    \n\
                   sat.b    %[res_s32]                            \n\
                 "
                 : [res_s32]"=d"(res_s32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" adds     %[res_s32], %[x_value], %[y_value]       \n\
                   max      %[res_s32], %[res_s32]  , 0              \n\
                   sat.hu   %[res_s32]                               \n\
                 "
                 : [res_s32]"=d"(res_s32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Add_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    uint32 res_u32;
    uint32 test;


    asm volatile(" or       %[test] , %[x_value], %[y_value]       # used for the test                 \n\
                   add      %[res_u32]  , %[x_value], %[y_value]   # addition of positive values,      \n\
                                                                   # no overflow possible              \n\
                   jz.t     %[test] , 31 , L1F_%=                  # exit if no parameter is negative  \n\
                                                                   # else discard the result           \n\
                   adds     %[res_u32]  , %[x_value], %[y_value]   # saturated signed addition         \n\
                   max      %[res_u32]  , %[res_u32]  , 0          # keep positive part                \n\
            L1F_%=:                                                                                    \n\
                 "
                 : [res_u32]"=&d"(res_u32), [test]"=&d"(test)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return res_u32;
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 res_s32;

    asm volatile(" adds     %[res_s32], %[x_value], %[y_value]      \n\
                   max      %[res_s32], %[res_s32]  , 0             \n\
                   sat.bu   %[res_s32]                              \n\
                 "
                 : [res_s32]"=d"(res_s32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_s16_Inl((sint32)x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_u16_Inl((sint32)x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;

    asm volatile("  movh  %1, 0x8000                    # set res_s32 to MFX_MAXSINT32 +1                           \n\
                    jlt.u  %2, %1, L2F_%=               # if x_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jge  %3, 0, L1F_%=                  # else, if y_value is positive: MFX_MAXSINT16               \n\
                    add %0, %2, %3                      # else: calculate with unlimited unsigned addition          \n\
                    jlt  %0, 0, L1F_%=                  # if res_s32 > MFX_MAXSINT32: MFX_MAXSINT16                 \n\
                    j L3F_%=                            # jump to the end                                           \n\
            L1F_%=:                                     # limitation to MFX_MAXSINT16                               \n\
                    mov  %0, 0x7FFF                     # res_s32 = MFX_MAXSINT16                                   \n\
                    j L3F_%=                            # jump to the end                                           \n\
            L2F_%=:                                     # saturated sint addition                                   \n\
                    adds %0, %2, %3                     # x_value + y_value                                         \n\
            L3F_%=:                                                                                                 \n\
                    sat.h %0                            # limit to sint16                                           \n\
                                                                                     \n\
                        " : "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Add_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;


    asm volatile("  movh  %1, 0x8000                    # set res_s32 to MFX_MAXSINT32 +1                           \n\
                    jlt.u  %2, %1, L2F_%=               # if x_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jge  %3, 0, L1F_%=                  # else, if y_value is positive: MFX_MAXSINT32               \n\
                    add %0, %2, %3                      # else: calculate with unlimited unsigned addition          \n\
                    jlt  %0, 0, L1F_%=                  # if res_s32 > MFX_MAXSINT32: MFX_MAXSINT32                 \n\
                    j L3F_%=                            # jump to the end                                           \n\
            L1F_%=:                                     # limitation to MFX_MAXSINT32                               \n\
                    addi  %0, %1, -1                    # res_s32 = (MFX_MAXSINT32 + 1) -1                          \n\
                    j L3F_%=                            # jump to the end                                           \n\
            L2F_%=:                                     # saturated sint addition                                   \n\
                    adds %0, %2, %3                     # x_value + y_value                                         \n\
            L3F_%=:                                      \n\
                    " : "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    sint32 res_s32;
    sint32 tmp_s32;

    asm volatile("  movh  %1, 0x8000                    # set res_s32 to MFX_MAXSINT32 +1                           \n\
                    jlt.u  %2, %1, L2F_%=               # if x_value <= MFX_MAXSINT32: jump to calculate the result \n\
                    jge  %3, 0, L1F_%=                  # else, if y_value is positive: MFX_MAXSINT8                \n\
                    add %0, %2, %3                      # else: calculate with unlimited unsigned addition          \n\
                    jlt  %0, 0, L1F_%=                  # if res_s32 > MFX_MAXSINT32: MFX_MAXSINT8                  \n\
                    j L3F_%=                            # jump to the end                                           \n\
            L1F_%=:                                     # limitation to MFX_MAXSINT8                                \n\
                    mov  %0, 0x007F                     # res_s32 = MFX_MAXSINT8                                    \n\
                    j L3F_%=                            # jump to the end                                           \n\
            L2F_%=:                                     # saturated sint addition                                   \n\
                    adds %0, %2, %3                     # x_value + y_value                                         \n\
            L3F_%=:                                                                                                 \n\
                    sat.b %0                            # limit to sint8                                            \n\
                    " : "=&d" (res_s32), "=&d" (tmp_s32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
     uint32 res_u32;

    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value is positive: limited Addition    \n\
                    add %0, %1, %2                      # unlimited unsigned addition                 \n\
                    jlt.u  %0, %1, L2F_%=               # Y < 0 and |y| > x, res_u32 > x_value, limit \n\
                    mov  %0, 0x0000                     # else: limitation to res_s32 = 0             \n\
                    j L2F_%=                            # jump to the end                             \n\
            L1F_%=:                                     # saturated unsint addition                   \n\
                    adds.u %0, %1, %2                   # x_value + y_value                           \n\
            L2F_%=:                                     # limitation required                         \n\
                    sat.hu %0                           # limit to 16 bit                             \n\
                    " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint16)res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Add_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    uint32 res_u32;


    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value is positive: limited Addition    \n\
                    add %0, %1, %2                      # unlimited unsigned addition                 \n\
                    jlt.u  %0, %1, L2F_%=               # Y < 0 and |y| > x, res_u32 > x_value, limit \n\
                    mov  %0, 0x0000                     # else: limitation to res_s32 = 0             \n\
                    j L2F_%=                            # jump to the end                             \n\
            L1F_%=:                                     # saturated unsint addition                   \n\
                    adds.u %0, %1, %2                   # x_value + y_value                           \n\
            L2F_%=:                                                                                    \n\
                    " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );


    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
     uint32 res_u32;

    asm volatile("  jge  %2, 0, L1F_%=                  # if y_value is positive: limited Addition    \n\
                    add %0, %1, %2                      # unlimited unsigned addition                 \n\
                    jlt.u  %0, %1, L2F_%=               # Y < 0 and |y| > x, res_u32 > x_value, limit \n\
                    mov  %0, 0x0000                     # else: limitation to res_s32 = 0             \n\
                    j L2F_%=                            # jump to the end                             \n\
            L1F_%=:                                     # saturated unsint addition                   \n\
                    adds.u %0, %1, %2                   # x_value + y_value                           \n\
            L2F_%=:                                     # limitation required                         \n\
                    sat.bu %0                           # limit to a 8 bit uint variable              \n\
                    " : "=&d" (res_u32) : "d"(x_value), "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8)res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Add_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile(" adds.u   %[res_s32], %[x_value], %[y_value]                        \n\
                   sat.hu   %[res_s32]                          # limit to 65535      \n\
                   sat.h    %[res_s32]                          # limit to 32767      \n\
                 "
                 : [res_s32]"=d"(res_s32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16)res_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Add_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile(" adds.u   %[res_s32], %[x_value], %[y_value]                                \n\
                   jz.t     %[res_s32], 31, L1F_%=            # test if the upper bit is set  \n\
                                                              # it is set: overflow           \n\
                   mov      %[res_s32], -1                    # load 0xFFFF FFFF              \n\
                   sh       %[res_s32], -1                    # res contains 0x7FFF FFFF      \n\
            L1F_%=:                                                                           \n\
                "
                 : [res_s32]"=d"(res_s32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
    sint32 res_s32;

    asm volatile(" adds.u   %[res_s32], %[x_value], %[y_value]                        \n\
                   min.u    %[res_s32], %[res_s32], 127         #limit to 127         \n\
                 "
                 : [res_s32]"=d"(res_s32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 30 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8)res_s32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Add_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" adds.u   %[res_u32], %[x_value], %[y_value]    \n\
                   sat.hu   %[res_u32]                            \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((uint16)res_u32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Add_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" adds.u   %[res_u32], %[x_value], %[y_value]   \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (res_u32);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    uint32 res_u32;

    asm volatile(" adds.u   %[res_u32], %[x_value], %[y_value]    \n\
                   sat.bu   %[res_u32]                            \n\
                 "
                 : [res_u32]"=d"(res_u32)
                 : [x_value]"%d"(x_value), [y_value]"d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((uint8)res_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Add_u8s8_s8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Add_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Add_u32u32_u8_Inl(x_value, y_value));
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
 * End of header file: $Name______:rba_MfxTCCommon_Add_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXTCCOMMON_ADD_INL_H */
#endif
