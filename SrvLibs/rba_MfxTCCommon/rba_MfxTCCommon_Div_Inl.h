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
 * $Name______:rba_MfxTCCommon_Div_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_MFXTCCOMMON_DIV_INL_H
#define RBA_MFXTCCOMMON_DIV_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_MfxTCCommon_Prv_Div_s16s16_s16_Inl
 * rba_MfxTCCommon_Prv_Div_s16s16_s8_Inl
 * rba_MfxTCCommon_Prv_Div_s16s16_u16_Inl
 * rba_MfxTCCommon_Prv_Div_s16s16_u8_Inl
 * rba_MfxTCCommon_Prv_Div_s16u16_s16_Inl
 * rba_MfxTCCommon_Prv_Div_s16u16_u16_Inl
 * rba_MfxTCCommon_Prv_Div_s32s16_s16_Inl
 * rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Div_s32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Div_s32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Div_s32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Div_s32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Div_s32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Div_s32u16_u16_Inl
 * rba_MfxTCCommon_Prv_Div_s32u32_s16_Inl
 * rba_MfxTCCommon_Prv_Div_s32u32_s32_Inl
 * rba_MfxTCCommon_Prv_Div_s32u32_s8_Inl
 * rba_MfxTCCommon_Prv_Div_s32u32_u16_Inl
 * rba_MfxTCCommon_Prv_Div_s32u32_u32_Inl
 * rba_MfxTCCommon_Prv_Div_s32u32_u8_Inl
 * rba_MfxTCCommon_Prv_Div_s8s8_s8_Inl
 * rba_MfxTCCommon_Prv_Div_s8s8_u8_Inl
 * rba_MfxTCCommon_Prv_Div_s8u8_s8_Inl
 * rba_MfxTCCommon_Prv_Div_s8u8_u8_Inl
 * rba_MfxTCCommon_Prv_Div_u16s16_s16_Inl
 * rba_MfxTCCommon_Prv_Div_u16s16_u16_Inl
 * rba_MfxTCCommon_Prv_Div_u16u16_u16_Inl
 * rba_MfxTCCommon_Prv_Div_u32s32_s16_Inl
 * rba_MfxTCCommon_Prv_Div_u32s32_s32_Inl
 * rba_MfxTCCommon_Prv_Div_u32s32_s8_Inl
 * rba_MfxTCCommon_Prv_Div_u32s32_u16_Inl
 * rba_MfxTCCommon_Prv_Div_u32s32_u32_Inl
 * rba_MfxTCCommon_Prv_Div_u32s32_u8_Inl
 * rba_MfxTCCommon_Prv_Div_u32u16_u16_Inl
 * rba_MfxTCCommon_Prv_Div_u32u16_u32_Inl
 * rba_MfxTCCommon_Prv_Div_u32u32_s16_Inl
 * rba_MfxTCCommon_Prv_Div_u32u32_s32_Inl
 * rba_MfxTCCommon_Prv_Div_u32u32_s8_Inl
 * rba_MfxTCCommon_Prv_Div_u32u32_u16_Inl
 * rba_MfxTCCommon_Prv_Div_u32u32_u32_Inl
 * rba_MfxTCCommon_Prv_Div_u32u32_u8_Inl
 * rba_MfxTCCommon_Prv_Div_u8s8_s8_Inl
 * rba_MfxTCCommon_Prv_Div_u8s8_u8_Inl
 * rba_MfxTCCommon_Prv_Div_u8u8_u8_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s16s16_s16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s16s16_s8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s16s16_u16_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s16s16_u8_Inl(sint16 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s16u16_s16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s16u16_u16_Inl(sint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s32s16_s16_Inl(sint32 x_value, sint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_s32s32_s32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s32s32_s8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s32s32_u16_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_s32s32_u32_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s32s32_u8_Inl(sint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s32u16_u16_Inl(sint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s32u32_s16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_s32u32_s32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s32u32_s8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s32u32_u16_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_s32u32_u32_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s32u32_u8_Inl(sint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s8s8_s8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s8s8_u8_Inl(sint8 x_value, sint8 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s8u8_s8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s8u8_u8_Inl(sint8 x_value, uint8 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_u16s16_s16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u16s16_u16_Inl(uint16 x_value, sint16 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u16u16_u16_Inl(uint16 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_u32s32_s16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_u32s32_s32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_u32s32_s8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u32s32_u16_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_u32s32_u32_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u32s32_u8_Inl(uint32 x_value, sint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u32u16_u16_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_u32u16_u32_Inl(uint32 x_value, uint16 y_value);
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_u32u32_s16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_u32u32_s32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_u32u32_s8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u32u32_u16_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_u32u32_u32_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u32u32_u8_Inl(uint32 x_value, uint32 y_value);
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_u8s8_s8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u8s8_u8_Inl(uint8 x_value, sint8 y_value);
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u8u8_u8_Inl(uint8 x_value, uint8 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s16s16_s16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s16s16_s8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s16s16_u16_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s16s16_u8_Inl(sint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s16u16_s16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl(x_value, (sint32)y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s16u16_u16_Inl(sint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s32s16_s16_Inl(sint32 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl(sint32 x_value, sint32 y_value)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_Div_s32s32_s32_Inl(x_value, y_value);

    asm volatile("  sat.h   %[tmp_s32]                   \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)tmp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_s32s32_s32_Inl(sint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
    adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp; /* used for the wide division */

    asm volatile("  jz      %[y_value],L1F_%=             # jump if y_value is == 0                      \n\
                    jeq     %[y_value],-1,L2F_%=          # jump if y_value == -1                        \n\
                                                          # avoid overflow in case of MFX_MINSINT32/(-1) \n\
                    dvinit  %A0,%[x_value],%[y_value]                                                    \n\
                    dvstep  %A0,%A0,%[y_value]                                                           \n\
                    dvstep  %A0,%A0,%[y_value]                                                           \n\
                    dvstep  %A0,%A0,%[y_value]                                                           \n\
                    dvstep  %A0,%A0,%[y_value]                                                           \n\
                    dvadj   %A0,%A0,%[y_value]                                                           \n\
                    j       L3F_%=                                                                       \n\
            L1F_%=:                                                                                      \n\
                    extr    %L0,%[x_value],31,1           # look for the sign                            \n\
                    movh    %H0, 0x8000                   # prepare limitation                           \n\
                    caddn   %L0, %L0, %H0, -1             # MFX_MAXSINT32/MFX_MINSINT32                  \n\
                    j       L3F_%=                            # jump to the end                          \n\
            L2F_%=:                                                                                      \n\
                    muls     %L0,%[x_value],-1            # x_value/(-1) = x_value*(-1)                  \n\
            L3F_%=:                                                                                      \n\
                  ": "=&d"(temp.s64)
                   : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint32)temp.s64s.l);
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s32s32_s8_Inl(sint32 x_value, sint32 y_value)
{
    sint32 tmp_s32;


    tmp_s32 = rba_MfxTCCommon_Prv_Div_s32s32_s32_Inl(x_value, y_value);

    asm volatile("  sat.b   %[tmp_s32]                   \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint8)tmp_s32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s32s32_u16_Inl(sint32 x_value, sint32 y_value)
{
    uint32 tmp_u32;

    tmp_u32 = rba_MfxTCCommon_Prv_Div_s32s32_u32_Inl(x_value, y_value);

    asm volatile("  sat.hu %[tmp_u32]                    \n\
                 " : [tmp_u32] "+d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((uint16) tmp_u32);


}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_s32s32_u32_Inl(sint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64_u;

    asm volatile("  xnor        %L0, %[x], %[y]     # xnor inputs to obtain sign            \n\
                    sh          %L0,%L0, -31        # extract sign bit                      \n\
                    jz          %L0,L2F_%=          # exit with r as zero if r < 0          \n\
                    jge         %[x], 0, L1F_%=     # perform divison if x >= 0 & y >= 0    \n\
                    rsub        %[x]                # negate x & y since both are negative  \n\
                    rsub        %[y]                #                                       \n\
            L1F_%=: dvinit.u    %A0,%[x],%[y]       # init 32 bit division                  \n\
                    dvstep.u    %A0,%A0,%[y]                                                \n\
                    dvstep.u    %A0,%A0,%[y]                                                \n\
                    dvstep.u    %A0,%A0,%[y]        # 16 bit division                       \n\
                    dvstep.u    %A0,%A0,%[y]        # 8 bit division                        \n\
            L2F_%=:                                                                         \n\
                   ": "=&d"(temp_u64_u.u64), [x] "+d"(x_value), [y] "+d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return(temp_u64_u.u64s.l);        
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s32s32_u8_Inl(sint32 x_value, sint32 y_value)
{
    uint32 tmp_u32;

    tmp_u32 = rba_MfxTCCommon_Prv_Div_s32s32_u32_Inl(x_value, y_value);

    asm volatile("  sat.bu %[tmp_u32]                  \n\
                 " : [tmp_u32] "+&d" (tmp_u32) );

    /* MISRA RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((uint8) tmp_u32);

}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s32u16_u16_Inl(sint32 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_s32u32_s16_Inl(sint32 x_value, uint32 y_value)
{
    sint32  tmp_s32;

    tmp_s32 = rba_MfxTCCommon_Prv_Div_s32u32_s32_Inl(x_value, y_value);

    asm volatile("  sat.h %[tmp_s32]                  \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint16)tmp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_s32u32_s32_Inl(sint32 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
    adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp_s64;

    /* Note: This Assembler Code is generated (Sz = Sx / U32) */
    /* temporary variable used                                */
    asm volatile(" \n\
                    mov  %L0, 0                         # Load 0 into the result                    \n\
                                                        # check the -1 result                       \n\
                    movh   %H0, 0x8000                  # use this temporary register               \n\
                    jne   %[y_value], %H0, L2F_%=       # check whenever y_u32 is MFX_MAXSINT32 + 1 \n\
                    jne   %[x_value], %H0, L2F_%=       # check whenever x_s32 is MFX_MINSINT32     \n\
                    mov    %L0, -1                      # load the result of this special case: -1  \n\
                    j L1F_%=                            # finish!                                   \n\
            L2F_%=:                                     # now start the normal operation            \n\
                    jnz.t  %[y_value], 31, L1F_%=       # check if y_u32 is not too big             \n\
                                                        # perform the division now                  \n\
                    dvinit %A0, %[x_value], %[y_value]  # initialisation                            \n\
                    dvstep %A0, %A0, %[y_value]         # division step 1 (8 bits)                  \n\
                    dvstep %A0, %A0, %[y_value]         # division step 2 (16 bits)                 \n\
                    dvstep %A0, %A0, %[y_value]         # division step 3 (24 bits)                 \n\
                    dvstep %A0, %A0, %[y_value]         # division step 4 (32 bits)                 \n\
                    dvadj %A0, %A0, %[y_value]          # result adjustment (signed operation only) \n\
                                                        # overflow occurs only if y_u32 == 0        \n\
                    jnz %[y_value], L1F_%=              # if y_u32 != 0 jump to the end             \n\
                    movh %L0, 0x8000                    # load minimum value MFX_MINSINT32          \n\
                    jnz.t %[x_value], 31, L1F_%=        # keep this result if x_s32 is negative     \n\
                    not   %L0                           # Complement (MFX_MAXSINT32) otherwise      \n\
            L1F_%= :                                    # end label                                 \n\
                  "
                  : [_temp_s64]"=&d"(temp_s64.s64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_s64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (sint32)temp_s64.s64s.l;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s32u32_s8_Inl(sint32 x_value, uint32 y_value)
{
    sint32  tmp_s32;

    tmp_s32 = rba_MfxTCCommon_Prv_Div_s32u32_s32_Inl(x_value, y_value);

    asm volatile("  sat.b %[tmp_s32]                  \n\
                 " : [tmp_s32] "+&d" (tmp_s32) );
                 
    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return ((sint8)tmp_s32);

}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_s32u32_u16_Inl(sint32 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Uz = S32 / U32)                        */
    /* temporary variable used                                                        */
    /* MISRA RULE 5 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    /* MR12 RULE 1.1 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    asm volatile(" \n\
                    mov    %L0, 0                         # load 0 into the result                                  \n\
                    jnz.t  %[x_value], 31, L1F_%=         # keep this result if x_s32 is negative                   \n\
                                                          # perform the division first                              \n\
                    dvinit.hu %A0, %[x_value], %[y_value] # initialisation                                          \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 1 (8 bits)                                \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 2 (16 bits)                               \n\
                                                          # read psw register                                       \n\
                    mfcr %H0, $psw                        # use the upper part of the result, this saves a register \n\
                    jz.t %H0, 30, L1F_%=                  # if no overflow, jump to the end                         \n\
                                                          # overflow, discard the result                            \n\
                    mov.u %L0, 65535                      # load 0                                                  \n\
            L1F_%= :                                      # end label                                               \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint16)temp_u64.u64s.l;
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_s32u32_u32_Inl(sint32 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
    adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Uz = S32 / U32) */
    /* temporary variable used                                 */
    asm volatile(" \n\
                    mov    %L0, 0                          # load 0 into the result                    \n\
                    jnz.t  %[x_value], 31, L1F_%=          # keep this result if x_s32 is negative     \n\
                                                           # perform the division first                \n\
                    dvinit.u %A0, %[x_value], %[y_value]   # initialisation                            \n\
                    dvstep.u %A0, %A0, %[y_value]          # division step 1 (8 bits)                  \n\
                    dvstep.u %A0, %A0, %[y_value]          # division step 2 (16 bits)                 \n\
                    dvstep.u %A0, %A0, %[y_value]          # division step 3 (24 bits)                 \n\
                    dvstep.u %A0, %A0, %[y_value]          # division step 4 (32 bits)                 \n\
                                                           # overflow occurs only if y_u32 == 0        \n\
                    jnz %[y_value], L1F_%=                 # if y_u32 != 0 jump to the end             \n\
                                                           # y_u32 == 0: overflow, discard the result  \n\
                    mov %L0, -1                            # load 0xFFFFFFFF (MFX_MAXUINT32)           \n\
            L1F_%= :                                       # end label                                 \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint32)temp_u64.u64s.l;
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s32u32_u8_Inl(sint32 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Uz = S32 / U32)                        */
    /* temporary variable used                                                        */
    /* MISRA RULE 5 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    /* MR12 RULE 1.1 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    asm volatile("                                                                                                  \n\
                    mov    %L0, 0                         # load 0 into the result                                  \n\
                    jnz.t  %[x_value], 31, L1F_%=         # keep this result if x_s32 is negative                   \n\
                                                          # perform the division first                              \n\
                    dvinit.bu %A0, %[x_value], %[y_value] # initialisation                                          \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 1 (8 bits)                                \n\
                                                          # read psw register                                       \n\
                    mfcr %H0, $psw                        # use the upper part of the result, this saves a register \n\
                    jz.t %H0, 30, L1F_%=                  # if no overflow, jump to the end                         \n\
                                                          # overflow, discard the result                            \n\
                    mov.u %L0, 255                        # load 0                                                  \n\
            L1F_%= :                                      # end label                                               \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint8)temp_u64.u64s.l;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s8s8_s8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s8s8_u8_Inl(sint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_s8u8_s8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_s8u8_u8_Inl(sint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32u32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_u16s16_s16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s16_Inl((sint32)x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u16s16_u16_Inl(uint16 x_value, sint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_u32s32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u16u16_u16_Inl(uint16 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_u32s32_s16_Inl(uint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp; /* used for the wide division */
    uint32  tmp_u32;


    asm volatile("  jnz         %[y_value],L1F_%=           # jump if y_value is <> 0              \n\
                    mov         %L0, 0x7FFF                 # MFX_MAXSINT16                        \n\
                    j           L3F_%=                      # jump to the end                      \n\
        L1F_%=:                                                                                    \n\
                    abs         %[tmp_u32], %[y_value]      # absolut value, incl. |MFX_MINSINT32| \n\
                    dvinit.u    %A0,%[x_value],%[tmp_u32]                                          \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                 \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                 \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                 \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                 \n\
                    mov.u       %H0, 0x8000                 # MFX_MAXSINT16 +1                     \n\
                    jlt.u       %L0, %H0, L2F_%=            # jump, if result < MFX_MAXSINT16      \n\
                    mov         %L0, 0x7FFF                 # MFX_MAXSINT16                        \n\
                    extr        %H0,%[y_value],31,1         # look for the sign                    \n\
                    jz          %H0, L3F_%=                 # positive, jump to the end            \n\
                    muls        %L0, %L0, -1                # sign reconstitution                  \n\
                    addi        %L0, %L0, -1                # MFX_MINSINT16                        \n\
        L2F_%=:                                                                                    \n\
                    extr        %H0,%[y_value],31,1         # look for the sign                    \n\
                    jz          %H0, L3F_%=                 # positive, jump to the end            \n\
                    muls        %L0, %L0, -1                # sign reconstitution                  \n\
        L3F_%=:                                                                                    \n\
                    "
                    : "=&d"(temp.s64), [tmp_u32] "=&d"(tmp_u32)
                    : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint16) temp.s64s.l);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_u32s32_s32_Inl(uint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
    adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp; /* used for the wide division */
    uint32  tmp_u32;


    asm volatile("  jnz         %[y_value],L1F_%=             # jump if y_value is <> 0              \n\
                    movh        %L0, 0x8000                   # prepare limitation                   \n\
                    addi        %L0, %L0, -1                  # MFX_MAXSINT32                        \n\
                    j           L3F_%=                        # jump to the end                      \n\
            L1F_%=:                                                                                  \n\
                    abs         %[tmp_u32], %[y_value]        # absolut value, incl. |MFX_MINSINT32| \n\
                    dvinit.u    %A0,%[x_value],%[tmp_u32]                                            \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    extr        %H0, %L0,31,1                 # |%L0| > MFX_MAXSINT32                \n\
                    jz          %H0, L2F_%=                   # jump, if |%L0| < MFX_MAXSINT32       \n\
                    movh        %L0, 0x8000                   # limit: MFX_MINSINT32                 \n\
                    extr        %H0,%[y_value],31,1           # look for the sign                    \n\
                    caddn       %L0, %H0, %L0, -1             # y_value >=0: MFX_MAXSINT32           \n\
                    j           L3F_%=                        # jump to the end                      \n\
            L2F_%=:                                                                                  \n\
                    extr        %H0,%[y_value],31,1           # look for the sign                    \n\
                    jz          %H0, L3F_%=                   # positive, jump to the end            \n\
                    muls        %L0, %L0, -1                  # sign reconstitution                  \n\
            L3F_%=:                                                                                  \n\
                    "
                    : "=&d"(temp.s64), [tmp_u32] "=&d"(tmp_u32)
                    : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint32) temp.s64s.l);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_u32s32_s8_Inl(uint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp; /* used for the wide division */
    uint32  tmp_u32;


    asm volatile("  jnz         %[y_value],L1F_%=             # jump if y_value is <> 0              \n\
                    mov         %L0, 0x007F                   # MFX_MAXSINT8                         \n\
                    j           L3F_%=                        # jump to the end                      \n\
            L1F_%=:                                                                                  \n\
                    abs         %[tmp_u32], %[y_value]        # absolut value, incl. |MFX_MINSINT32| \n\
                    dvinit.u    %A0,%[x_value],%[tmp_u32]                                            \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    dvstep.u    %A0,%A0,%[tmp_u32]                                                   \n\
                    mov.u       %H0, 0x0080                   # MFX_MAXSINT8 +1                      \n\
                    jlt.u       %L0, %H0, L2F_%=              # jump, if result <= MFX_MAXSINT8      \n\
                    mov         %L0, 0x007F                   # MFX_MAXSINT8                         \n\
                    extr        %H0,%[y_value],31,1           # look for the sign                    \n\
                    jz          %H0, L3F_%=                   # positive, jump to the end            \n\
                    muls        %L0, %L0, -1                  # sign reconstitution                  \n\
                    addi        %L0, %L0, -1                  # MFX_MINSINT8                         \n\
            L2F_%=:                                                                                  \n\
                    extr        %H0,%[y_value],31,1           # look for the sign                    \n\
                    jz          %H0, L3F_%=                   # positive, jump to the end            \n\
                    muls        %L0, %L0, -1                  # sign reconstitution                  \n\
            L3F_%=:                                                                                  \n\
                    "
                    : "=&d"(temp.s64), [tmp_u32] "=&d"(tmp_u32)
                    : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return((sint8) temp.s64s.l);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u32s32_u16_Inl(uint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Ux = U32 / S32)                        */
    /* temporary variable used                                                        */
    /* MISRA RULE 5 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    /* MR12 RULE 1.1 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    asm volatile(" \n\
                    mov    %L0, 0                         # load 0 into the result                                  \n\
                    jnz.t  %[y_value], 31, L1F_%=         # keep this result if y_s32 is negative                   \n\
                                                          # perform the division first                              \n\
                    dvinit.hu %A0, %[x_value], %[y_value] # initialisation                                          \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 1 (8 bits)                                \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 2 (16 bits)                               \n\
                                                          # read psw register                                       \n\
                    mfcr %H0, $psw                        # use the upper part of the result, this saves a register \n\
                    jz.t %H0, 30, L1F_%=                  # if no overflow, jump to the end                         \n\
                                                          # overflow, discard the result                            \n\
                    mov.u %L0, 65535                      # load 0                                                  \n\
                L1F_%= :                                  # end label                                               \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint16)temp_u64.u64s.l;
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_u32s32_u32_Inl(uint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
    adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Ux = U32 / S32) */
    /* temporary variable used                                 */
    asm volatile(" \n\
                    mov    %L0, 0                        # load 0 into the result                   \n\
                    jnz.t  %[y_value], 31, L1F_%=        # keep this result if y_s32 is negative    \n\
                                                         # perform the division first               \n\
                    dvinit.u %A0, %[x_value], %[y_value] # initialisation                           \n\
                    dvstep.u %A0, %A0, %[y_value]        # division step 1 (8 bits)                 \n\
                    dvstep.u %A0, %A0, %[y_value]        # division step 2 (16 bits)                \n\
                    dvstep.u %A0, %A0, %[y_value]        # division step 3 (24 bits)                \n\
                    dvstep.u %A0, %A0, %[y_value]        # division step 4 (32 bits)                \n\
                                                         # overflow occurs only if y_s32 == 0       \n\
                    jnz %[y_value], L1F_%=               # if y_s32 != 0 jump to the end            \n\
                                                         # y_s32 == 0: overflow, discard the result \n\
                    mov %L0, -1                          # load 0xFFFFFFFF (MFX_MAXUINT32)          \n\
            L1F_%= :                                     # end label                                \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint32)temp_u64.u64s.l;
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u32s32_u8_Inl(uint32 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Ux = U32 / S32)                        */
    /* temporary variable used                                                        */
    /* MISRA RULE 5 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    /* MR12 RULE 1.1 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    asm volatile(" \n\
                    mov    %L0, 0                         # load 0 into the result                                  \n\
                    jnz.t  %[y_value], 31, L1F_%=         # keep this result if y_s32 is negative                   \n\
                                                          # perform the division first                              \n\
                    dvinit.bu %A0, %[x_value], %[y_value] # initialisation                                          \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 1 (8 bits)                                \n\
                                                          # read psw register                                       \n\
                    mfcr %H0, $psw                        # use the upper part of the result, this saves a register \n\
                    jz.t %H0, 30, L1F_%=                  # if no overflow, jump to the end                         \n\
                                                          # overflow, discard the result                            \n\
                    mov.u %L0, 255                        # load 0                                                  \n\
            L1F_%= :                                      # end label                                               \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint8)temp_u64.u64s.l;
}

/*********************************************************************************************************************/

LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u32u16_u16_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_u32u32_u16_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_u32u16_u32_Inl(uint32 x_value, uint16 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_u32u32_u32_Inl(x_value, y_value));
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint16 rba_MfxTCCommon_Prv_Div_u32u32_s16_Inl(uint32 x_value, uint32 y_value)
{
   /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
     adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp; /* used for the wide division */

    asm volatile("  jz          %[y_value],L1F_%=           # jump if y_value is <> 0         \n\
                    dvinit.u    %A0,%[x_value],%[y_value]                                     \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    mov.u       %H0, 0x8000                 # MFX_MAXSINT16 +1                \n\
                    jlt.u       %L0, %H0, L2F_%=            # jump, if result <= MFX_MAXSINT16\n\
            L1F_%=:  mov.u       %L0, 0x7FFF                # limit: MFX_MAXSINT16            \n\
            L2F_%=:                                                                           \n\
                    ": "=&d"(temp.s64)
            : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint16) temp.s64s.l);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint32 rba_MfxTCCommon_Prv_Div_u32u32_s32_Inl(uint32 x_value, uint32 y_value)
{
     /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
     adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp; /* used for the wide division */

    asm volatile("  jz          %[y_value],L1F_%=           # jump if y_value is <> 0         \n\
                    dvinit.u    %A0,%[x_value],%[y_value]                                     \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    extr        %H0,%L0,31,1                # look for MSB                    \n\
                    jz          %H0, L2F_%=                 # jump, if result < MFX_MAXSINT32 \n\
            L1F_%=: movh        %L0, 0x8000                 # prepare MFX_MAXSINT32           \n\
                    addi        %L0, %L0, -1                # MFX_MAXSINT32                   \n\
            L2F_%=:                                                                           \n\
                    ": "=&d"(temp.s64)
            : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint32) temp.s64s.l);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_u32u32_s8_Inl(uint32 x_value, uint32 y_value)
{
   /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
     adds an extra "mov" command for the return value from the assembler code. */
    Mfx_sint64u temp; /* used for the wide division */

    asm volatile("  jz          %[y_value],L1F_%=           # jump if y_value is <> 0         \n\
                    dvinit.u    %A0,%[x_value],%[y_value]                                     \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    mov.u       %H0, 0x0080                 # MFX_MAXSINT8 +1                 \n\
                    jlt.u       %L0, %H0, L2F_%=            # jump, if result <= MFX_MAXSINT8 \n\
            L1F_%=: mov.u       %L0, 0x7F                   # limit: MFX_MAXSINT8             \n\
            L2F_%=:                                                                           \n\
                    ": "=&d"(temp.s64)
            : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return ((sint8) temp.s64s.l);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint16 rba_MfxTCCommon_Prv_Div_u32u32_u16_Inl(uint32 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Cz = Ax / Ax)                          */
    /* temporary variable used                                                        */
    /* the sign of the temporary variable matches the sign of the returned type       */
    /* MISRA RULE 5 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    /* MR12 RULE 1.1 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    asm volatile(" \n\
                                                          # perform the division first                              \n\
                    dvinit.hu %A0, %[x_value], %[y_value] # initialisation                                          \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 1 (8 bits)                                \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 2 (16 bits)                               \n\
                                                          # check overflow                                          \n\
                                                          # read psw register                                       \n\
                    mfcr %H0, $psw                        # use the upper part of the result, this saves a register \n\
                    jz.t %H0, 30, L1F_%=                  # if no overflow, jump to the end                         \n\
                                                          # overflow, discard the result                            \n\
                    mov.u %L0, 65535                      # load 0                                                  \n\
            L1F_%= :                                      # end label                                               \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint16)temp_u64.u64s.l;
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint32 rba_MfxTCCommon_Prv_Div_u32u32_u32_Inl(uint32 x_value, uint32 y_value)
{
   /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
     adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp; /* used for the wide division */

    asm volatile("  mov         %L0,-1                      # load MAXUINT32                  \n\
                    jz          %[y_value],L1F_%=           # jump if y_value is <> 0         \n\
                    dvinit.u    %A0,%[x_value],%[y_value]                                     \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
                    dvstep.u    %A0,%A0,%[y_value]                                            \n\
            L1F_%=:                                                                           \n\
                    ": "=&d"(temp.u64)
            : [x_value] "d"(x_value), [y_value] "d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (temp.u64s.l);
}

/*********************************************************************************************************************/
/* MR12 RULE 2.7 VIOLATION: the variable is used in the asm statement */
LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u32u32_u8_Inl(uint32 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Mfx_uint64u temp_u64;


    /* Note: This Assembler Code is generated (Cz = Ax / Ax)                          */
    /* temporary variable used                                                        */
    /* the sign of the temporary variable matches the sign of the returned type       */
    /* MISRA RULE 5 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    /* MR12 RULE 1.1 VIOLATION: $ is used within an asm-macro. MISRA cannot check this */
    asm volatile(" \n\
                                                          # perform the division first                              \n\
                    dvinit.bu %A0, %[x_value], %[y_value] # initialisation                                          \n\
                    dvstep.u %A0, %A0, %[y_value]         # division step 1 (8 bits)                                \n\
                                                          # check overflow                                          \n\
                                                          # read psw register                                       \n\
                    mfcr %H0, $psw                        # use the upper part of the result, this saves a register \n\
                    jz.t %H0, 30, L1F_%=                  # if no overflow, jump to the end                         \n\
                                                          # overflow, discard the result                            \n\
                    mov.u %L0, 255                        # load 0                                                  \n\
            L1F_%= :                                      # end label                                               \n\
                  "
                  : [_temp_u64]"=&d"(temp_u64.u64)
                  : [x_value]"d"(x_value), [y_value]"d"(y_value) );
    /* return the lower part of the temp variable. This saves a register */

    /* MISRA RULE 9.1 VIOLATION: Variable temp_u64 is used within an asm-macro. MISRA cannot check this.  */
    /* MR12 RULE 9.1 VIOLATION: the variable is written in the asm statement */
    return (uint8)temp_u64.u64s.l;
}

/*********************************************************************************************************************/

LOCAL_INLINE sint8 rba_MfxTCCommon_Prv_Div_u8s8_s8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_s32s32_s8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u8s8_u8_Inl(uint8 x_value, sint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_u32s32_u8_Inl(x_value, y_value));
}

/*********************************************************************************************************************/

LOCAL_INLINE uint8 rba_MfxTCCommon_Prv_Div_u8u8_u8_Inl(uint8 x_value, uint8 y_value)
{
    return (rba_MfxTCCommon_Prv_Div_u32u32_u8_Inl(x_value, y_value));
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
 * End of header file: $Name______:rba_MfxTCCommon_Div_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_MFXTCCOMMON_DIV_INL_H */
#endif
