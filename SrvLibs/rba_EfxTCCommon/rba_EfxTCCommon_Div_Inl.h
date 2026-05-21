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
 * $Name______:rba_EfxTCCommon_Div_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef RBA_EFXTCCOMMON_DIV_INL_H
#define RBA_EFXTCCOMMON_DIV_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
 * rba_EfxTCCommon_Prv_Div_s64s32_s32_Inl
 * rba_EfxTCCommon_Prv_Div_s64s32_u32_Inl
 * rba_EfxTCCommon_Prv_Div_s64u32_s32_Inl
 * rba_EfxTCCommon_Prv_Div_s64u32_u32_Inl
 *
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */

LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value);
LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value);
LOCAL_INLINE uint32 Efx_EfxTCCommon_Prv_Div_u64u32_u32_Inl(Efx_uint64 x_value, uint32 y_value);

/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
 
/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_Div_s64s32_s32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Efx_sint64u temp_s64_un;
    uint32  sign;

    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_s64_un.s64 = x_value;

    asm volatile (
    "     xor       %[sign], %H[X_s64], %[Y_s32]      #define sign of the result                                    \n\
          jz        %[Y_s32],L45F_%=                  #jump for saturation if Y==0                                  \n\
          jz.t      %[Y_s32], 31, L5F_%=              #neg. sign of Y_s32 => change signs, otherwise jump to L5F_%= \n\
          not       %[Y_s32]                          # sign change of Y_s32                                        \n\
          addi      %[Y_s32], %[Y_s32], 1             #                                                             \n\
 L5F_%=:  jz.t      %H[X_s64], 31, L10F_%=            #neg. sign of X_s64 => change signs, otherwise jump to L10F_%=\n\
          not       %H[X_s64]                         # sign change of X_s64                                        \n\
          not       %L[X_s64]                         #                                                             \n\
          addx      %L[X_s64], %L[X_s64], 1           #addition where overflow set carry bit in psw                 \n\
          addc      %H[X_s64], %H[X_s64], 0           #add the carry bit from the step before                       \n\
 L10F_%=: jge.u     %H[X_s64], %[Y_s32], L45F_%=      #jump for saturation if result will be >= MAXUINT32           \n\
          jz.t      %[Y_s32],31,L40F_%=               #jump for standard calculation when divisor < MAXSINT32       \n\
          sh        %[Y_s32], -1                      #divide divisor                                               \n\
          dextr     %L[X_s64], %H[X_s64], %L[X_s64], 31 #divide dividends low bytes                                 \n\
          sh        %H[X_s64], -1                     #divide dividends high bytes                                  \n\
 L40F_%=: dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]    #unsigned 32 bit division                                     \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                  \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                  \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                                  \n\
          jnz.t      %L[X_s64], 31, L45F_%=           #avoid overflow in result, signed saturation                  \n\
          jz.t       %[sign], 31, L50F_%=             #negative result expected, otherwise jump                     \n\
          muls      %L[X_s64], %L[X_s64], -1          #negative result                                              \n\
          j         L50F_%=                                                                                         \n\
 L45F_%=: movh      %L[X_s64], 0x8000                 # MINSINT32                                                   \n\
          jnz.t     %[sign], 31, L50F_%=              #neg. sign => change signs                                    \n\
          addi      %L[X_s64], %L[X_s64], -1          # MAXSINT32                                                   \n\
 L50F_%=: " : [sign] "=&d"(sign), [X_s64] "+d"(temp_s64_un.s64), [Y_s32] "+d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return((sint32)temp_s64_un.s64s.l);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_Div_s64s32_u32_Inl(Efx_sint64 x_value, sint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Efx_sint64u temp_s64_un;
    uint32  temp_u32;

    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_s64_un.s64 = x_value;

    asm volatile (
    "     xor       %[temp_u32], %H[X_s64], %[Y_s32]    # define sign of the result                            \n\
          jnz.t     %[temp_u32], 31, L45F_%=            # neg. sign => saturation                              \n\
          jz        %[Y_s32], L20F_%=                   # jump for saturation if Y==0                          \n\
          jz.t      %[Y_s32], 31, L10F_%=               # boths signs are positive => next step of calculation \n\
          not       %[Y_s32]                            # sign change of Y_s32                                 \n\
          addi      %[Y_s32], %[Y_s32], 1               #                                                      \n\
          not       %H[X_s64]                           # sign change of X_s64                                 \n\
          not       %L[X_s64]                           #                                                      \n\
          addx      %L[X_s64], %L[X_s64], 1             # addition where overflow set carry bit in psw         \n\
          addc      %H[X_s64], %H[X_s64], 0             # add the carry bit from the step before               \n\
 L10F_%=: jlt.u     %H[X_s64], %[Y_s32], L30F_%=        #jump for calculation if result will be <= MAXUINT32   \n\
 L20F_%=: mov       %L[X_s64], -1                       #saturation                                            \n\
          j         L50F_%=                                                                                    \n\
 L30F_%=: jz.t      %[Y_s32],31,L40F_%=                 #jump for standard calculation when divisor < MAXSINT32\n\
          sh        %[Y_s32], -1                        #divide divisor                                        \n\
          dextr     %L[X_s64], %H[X_s64], %L[X_s64], 31 #divide dividends low bytes                            \n\
          sh        %H[X_s64], -1                       #divide dividends high bytes                           \n\
 L40F_%=: dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]      #unsigned 32 bit division                              \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                             \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                             \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_s32]                                                             \n\
          j         L50F_%=                                                                                    \n\
 L45F_%=: movh      %L[X_s64], 0                        #saturation zo MINUINT32 = 0                           \n\
 L50F_%=: " : [temp_u32] "=&d"(temp_u32), [X_s64] "+d"(temp_s64_un.s64), [Y_s32] "+d"(y_value) );


    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return(temp_s64_un.s64s.l);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE sint32 rba_EfxTCCommon_Prv_Div_s64u32_s32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Efx_sint64u temp_s64_un;
    uint32  sign;

    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_s64_un.s64 = x_value;

    asm volatile (
    "     extr      %[sign], %H[X_s64], 31, 1           #sign sign extension                                   \n\
          jz        %[Y_u32], L30F_%=                   #jump for saturation if Y==0                           \n\
          jz        %[sign], L20F_%=                    #jump if result is positive                            \n\
          not       %H[X_s64]                           # sign change of X_s64                                 \n\
          not       %L[X_s64]                           #                                                      \n\
          addx      %L[X_s64], %L[X_s64], 1             # addition where overflow set carry bit in psw         \n\
          addc      %H[X_s64], %H[X_s64], 0             # add the carry bit from the step before               \n\
 L20F_%=: jge.u     %H[X_s64], %[Y_u32], L30F_%=        #jump for saturation if result will be > MAXUINT32     \n\
          jz.t      %[Y_u32],31,L40F_%=                 #jump for standard calculation when divisor < MAXSINT32\n\
          sh        %[Y_u32], -1                        #divide divisor                                        \n\
          dextr     %L[X_s64], %H[X_s64], %L[X_s64], 31 #divide dividends low bytes                            \n\
          sh        %H[X_s64], -1                       #divide dividends high bytes                           \n\
 L40F_%=: dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]      #unsigned 32 bit division                              \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]                                                             \n\
          jnz.t      %L[X_s64], 31, L30F_%=             #avoid overflow in result, signed saturation           \n\
          jz        %[sign], L50F_%=                    #positive result                                       \n\
          muls      %L[X_s64], %L[X_s64], -1            #negative result                                       \n\
          j         L50F_%=                             #go to the end                                         \n\
 L30F_%=: movh      %L[X_s64], 0x8000                   # MINSINT32                                            \n\
          caddn     %L[X_s64], %[sign], %L[X_s64], -1   # MAXSINT32                                            \n\
 L50F_%=: " : [sign] "=&d"(sign), [X_s64] "+d"(temp_s64_un.s64), [Y_u32] "+d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return((sint32) temp_s64_un.s64s.l);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 rba_EfxTCCommon_Prv_Div_s64u32_u32_Inl(Efx_sint64 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Efx_sint64u temp_s64_un;


    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_s64_un.s64 = x_value;

    asm volatile (
    "     jz.t      %H[X_s64],31,L10F_%=                #jump for standard calculation when result is positive \n\
          movh      %L[X_s64], 0                        #saturatation: MINUINT32 = 0                           \n\
          j         L50F_%=                             #o to the end                                          \n\
 L10F_%=: jz        %[Y_u32],L20F_%=                    #jump for saturation if Y==0                           \n\
          jlt.u     %H[X_s64], %[Y_u32], L30F_%=        #jump for calculation if result will be <= MAXUINT32   \n\
 L20F_%=: mov       %L[X_s64], -1                       #saturation                                            \n\
          j         L50F_%=                                                                                    \n\
 L30F_%=: jz.t      %[Y_u32],31,L40F_%=                 #jump for standard calculation when divisor < MAXSINT32\n\
          sh        %[Y_u32], -1                        #divide divisor                                        \n\
          dextr     %L[X_s64], %H[X_s64], %L[X_s64], 31 #divide dividends low bytes                            \n\
          sh        %H[X_s64], -1                       #divide dividends high bytes                           \n\
 L40F_%=: dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]      #unsigned 32 bit division                              \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_s64], %A[X_s64], %[Y_u32]                                                             \n\
 L50F_%=: " :[X_s64] "+d"(temp_s64_un.s64), [Y_u32] "+d"(y_value) );

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return(temp_s64_un.s64s.l);
}

/*********************************************************************************************************************/

/* MR12 RULE 2.7 VIOLATION: Identifier is used in the asm statement */
LOCAL_INLINE uint32 Efx_EfxTCCommon_Prv_Div_u64u32_u32_Inl(Efx_uint64 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is used for return value handling. This will avoid that the compiler
       adds an extra "mov" command for the return value from the assembler code. */
    Efx_uint64u temp_u64_un;

    /* using union to avoid the compiler's extra "mov" command for the return after assembler code */
    temp_u64_un.u64 = x_value;

    asm volatile (
    "     jz        %[Y_u32],L20F_%=                    #jump for saturation if Y==0                           \n\
          jlt.u     %H[X_u64], %[Y_u32], L30F_%=        #jump for calculation if result will be <= MAXUINT32   \n\
 L20F_%=: mov       %L[X_u64], -1                       #saturation                                            \n\
          j         L50F_%=                                                                                    \n\
 L30F_%=: jz.t      %[Y_u32],31,L40F_%=                 #jump for standard calculation when divisor < MAXSINT32\n\
          sh        %[Y_u32], -1                        #divide divisor                                        \n\
          dextr     %L[X_u64], %H[X_u64], %L[X_u64], 31 #divide dividends low bytes                            \n\
          sh        %H[X_u64], -1                       #divide dividends high bytes                           \n\
 L40F_%=: dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]      #unsigned 32 bit division                              \n\
          dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
          dvstep.u  %A[X_u64], %A[X_u64], %[Y_u32]                                                             \n\
 L50F_%=: " : [X_u64] "+d"(temp_u64_un.u64), [Y_u32] "+d"(y_value));

    /* MISRA RULE 9.1 VIOLATION: the variable is writen in the asm statement */
    return(temp_u64_un.u64s.l);
}

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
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
 * End of header file: $Name______:rba_EfxTCCommon_Div_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* RBA_EFXTCCOMMON_DIV_INL_H */
#endif
