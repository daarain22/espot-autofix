/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/
#ifndef MAIN_H
#define MAIN_H 

#include "Std_Types.h"
#include "Os.h"

#define MAIN_CORE0_STACK_INIT \
asm volatile ("                                                                                  \n\
        # initialize context save area (CSA), PCXI, LCX and FCX                                  \n\
        isync                                                                                    \n\
        dsync                                                                                    \n\
        mfcr    %d0, $pcxi                          # clear PCX field in PCXI                    \n\
        movh    %d1, 0xfff0                                                                      \n\
        and     %d0, %d0, %d1                                                                    \n\
        mtcr    $pcxi,%d0                                                                        \n\
        isync                                                                                    \n\
        movh    %d0, hi:__ASW_CSA0_START            # %d0 = begin of CSA                         \n\
        addi    %d0, %d0, lo:__ASW_CSA0_START                                                    \n\
        movh    %d2, hi:__ASW_CSA0_END              # %d2 = end of CSA                           \n\
        addi    %d2, %d2, lo:__ASW_CSA0_END                                                      \n\
        add     %d2, 1                              # because endaddress is last address of area \n\
        sub     %d2, %d2, %d0                                                                    \n\
        sh      %d2, %d2, -6                        # %d2 = number of CSAs                       \n\
        mov.a   %a3, %d0                            # %a3 = address of first CSA                 \n\
        extr.u  %d0, %d0, 28, 4                     # %d0 = segment << 16                        \n\
        sh      %d0, %d0, 16                                                                     \n\
        lea     %a4, 0                              # %a4 = previous CSA = 0                     \n\
        st.a    [%a3], %a4                          # store it in 1st CSA                        \n\
        mov.aa  %a4, %a3                            # %a4 = current CSA                          \n\
        lea     %a3, [%a3]64                        # %a3 = %a3->nextCSA                         \n\
        mov.d   %d1, %a3                                                                         \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        mtcr    $lcx, %d1                           # initialize LCX                             \n\
        add     %d2, %d2, -2                        # CSAs to initialize -= 2                    \n\
        mov.a   %a5, %d2                            # %a5 = loop counter                         \n\
        CPU0_CSA_LOOP:                                                                           \n\
        mov.d   %d1, %a4                            # %d1 = current CSA address                  \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        st.w    [%a3], %d1                          # store nextCSA pointer                      \n\
        mov.aa  %a4, %a3                            # %a4 = current CSA address                  \n\
        lea     %a3, [%a3]64                        # %a3 = %a3->nextCSA                         \n\
        loop    %a5, CPU0_CSA_LOOP                  # repeat until done                          \n\
        mov.d   %d1, %a4                            # %d1 = current CSA address                  \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        mtcr    $fcx, %d1                           # initialize FCX                             \n\
        isync                                                                                    \n\
                                                                                                 \n\
        # initialize stack pointer (user stack)                                                  \n\
        movh.a  %sp, hi:__ASW_STACK0_INIT                                                        \n\
        lea     %sp, [%sp]lo:__ASW_STACK0_INIT                                                   \n\
");

/****************************************/
#define MAIN_CORE1_STACK_INIT \
asm volatile ("                                                                                  \n\
        # initialize context save area (CSA), PCXI, LCX and FCX                                  \n\
        isync                                                                                    \n\
        dsync                                                                                    \n\
        mfcr    %d0, $pcxi                          # clear PCX field in PCXI                    \n\
        movh    %d1, 0xfff0                                                                      \n\
        and     %d0, %d0, %d1                                                                    \n\
        mtcr    $pcxi,%d0                                                                        \n\
        isync                                                                                    \n\
        movh    %d0, hi:__ASW_CSA1_START            # %d0 = begin of CSA                         \n\
        addi    %d0, %d0, lo:__ASW_CSA1_START                                                    \n\
        movh    %d2, hi:__ASW_CSA1_END              # %d2 = end of CSA                           \n\
        addi    %d2, %d2, lo:__ASW_CSA1_END                                                      \n\
        add     %d2, 1                              # because endaddress is last address of area \n\
        sub     %d2, %d2, %d0                                                                    \n\
        sh      %d2, %d2, -6                        # %d2 = number of CSAs                       \n\
        mov.a   %a3, %d0                            # %a3 = address of first CSA                 \n\
        extr.u  %d0, %d0, 28, 4                     # %d0 = segment << 16                        \n\
        sh      %d0, %d0, 16                                                                     \n\
        lea     %a4, 0                              # %a4 = previous CSA = 0                     \n\
        st.a    [%a3], %a4                          # store it in 1st CSA                        \n\
        mov.aa  %a4, %a3                            # %a4 = current CSA                          \n\
        lea     %a3, [%a3]64                        # %a3 = %a3->nextCSA                         \n\
        mov.d   %d1, %a3                                                                         \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        mtcr    $lcx, %d1                           # initialize LCX                             \n\
        add     %d2, %d2, -2                        # CSAs to initialize -= 2                    \n\
        mov.a   %a5, %d2                            # %a5 = loop counter                         \n\
        CPU1_CSA_LOOP:                                                                           \n\
        mov.d   %d1, %a4                            # %d1 = current CSA address                  \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        st.w    [%a3], %d1                          # store nextCSA pointer                      \n\
        mov.aa  %a4, %a3                            # %a4 = current CSA address                  \n\
        lea     %a3, [%a3]64                        # %a3 = %a3->nextCSA                         \n\
        loop    %a5, CPU1_CSA_LOOP                  # repeat until done                          \n\
        mov.d   %d1, %a4                            # %d1 = current CSA address                  \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        mtcr    $fcx, %d1                           # initialize FCX                             \n\
        isync                                                                                    \n\
                                                                                                 \n\
        # initialize stack pointer (user stack)                                                  \n\
        movh.a  %sp, hi:__ASW_STACK1_INIT                                                        \n\
        lea     %sp, [%sp]lo:__ASW_STACK1_INIT                                                   \n\
");

/****************************************/
#define MAIN_CORE2_STACK_INIT \
asm volatile ("                                                                                  \n\
        # initialize context save area (CSA), PCXI, LCX and FCX                                  \n\
        isync                                                                                    \n\
        dsync                                                                                    \n\
        mfcr    %d0, $pcxi                          # clear PCX field in PCXI                    \n\
        movh    %d1, 0xfff0                                                                      \n\
        and     %d0, %d0, %d1                                                                    \n\
        mtcr    $pcxi,%d0                                                                        \n\
        isync                                                                                    \n\
        movh    %d0, hi:__ASW_CSA2_START            # %d0 = begin of CSA                         \n\
        addi    %d0, %d0, lo:__ASW_CSA2_START                                                    \n\
        movh    %d2, hi:__ASW_CSA2_END              # %d2 = end of CSA                           \n\
        addi    %d2, %d2, lo:__ASW_CSA2_END                                                      \n\
        add     %d2, 1                              # because endaddress is last address of area \n\
        sub     %d2, %d2, %d0                                                                    \n\
        sh      %d2, %d2, -6                        # %d2 = number of CSAs                       \n\
        mov.a   %a3, %d0                            # %a3 = address of first CSA                 \n\
        extr.u  %d0, %d0, 28, 4                     # %d0 = segment << 16                        \n\
        sh      %d0, %d0, 16                                                                     \n\
        lea     %a4, 0                              # %a4 = previous CSA = 0                     \n\
        st.a    [%a3], %a4                          # store it in 1st CSA                        \n\
        mov.aa  %a4, %a3                            # %a4 = current CSA                          \n\
        lea     %a3, [%a3]64                        # %a3 = %a3->nextCSA                         \n\
        mov.d   %d1, %a3                                                                         \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        mtcr    $lcx, %d1                           # initialize LCX                             \n\
        add     %d2, %d2, -2                        # CSAs to initialize -= 2                    \n\
        mov.a   %a5, %d2                            # %a5 = loop counter                         \n\
        CPU2_CSA_LOOP:                                                                           \n\
        mov.d   %d1, %a4                            # %d1 = current CSA address                  \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        st.w    [%a3], %d1                          # store nextCSA pointer                      \n\
        mov.aa  %a4, %a3                            # %a4 = current CSA address                  \n\
        lea     %a3, [%a3]64                        # %a3 = %a3->nextCSA                         \n\
        loop    %a5, CPU2_CSA_LOOP                  # repeat until done                          \n\
        mov.d   %d1, %a4                            # %d1 = current CSA address                  \n\
        extr.u  %d1, %d1, 6, 16                     # get CSA index                              \n\
        or      %d1, %d1, %d0                       # add segment number                         \n\
        mtcr    $fcx, %d1                           # initialize FCX                             \n\
        isync                                                                                    \n\
                                                                                                 \n\
        # initialize stack pointer (user stack)                                                  \n\
        movh.a  %sp, hi:__ASW_STACK2_INIT                                                        \n\
        lea     %sp, [%sp]lo:__ASW_STACK2_INIT                                                   \n\
");

/***************************** Init Core Registers ***************************/
#define MAIN_REGISTER_INIT

/****************************************/
#define MAIN_GLOBREG_INIT \
{                                                                                              \
    uint32 PswTemp_u32;                                                                        \
                                                                                               \
    PswTemp_u32 = RBA_BSWSRV_IFX_MFCR($PSW);                       /* save PSW     */          \
    RBA_BSWSRV_IFX_MTCR($PSW, (PswTemp_u32 | (1 << RBA_REG_CSFR_PSW_GW_POS)));                 \
                                                                   /* set bit GW   */          \
    asm volatile ("isync");                                        /* ISYNC        */          \
                                                                                               \
    asm volatile ("movh.a %a0,   HI: _SMALL_DATA_ ");              /* Set global register A0 */\
    asm volatile ("lea %a0,[%a0] LO: _SMALL_DATA_ ");                                          \
    asm volatile ("movh.a %a1,   HI: _SMALL_DATA2_ ");             /* Set global register A1 */\
    asm volatile ("lea %a1,[%a1] LO: _SMALL_DATA2_ ");                                         \
    asm volatile ("movh.a %a8,   HI: _SMALL_DATA3_ ");             /* Set global register A8 */\
    asm volatile ("lea %a8,[%a8] LO: _SMALL_DATA3_ ");                                         \
    asm volatile ("mov.a %a9, 0 ");                                /* Set global register A9 */\
                                                                                               \
    RBA_BSWSRV_IFX_MTCR($PSW, PswTemp_u32);                        /* restore PSW  */          \
    asm volatile ("isync");                                        /* ISYNC        */          \
}

extern void Core0_main(void) __attribute__ ((__noreturn__, asection(".main","f=ax")));

#if OS_NUM_OS_CORES >= 2U
extern void Core1_main(void) __attribute__ ((__noreturn__));
#endif

#if OS_NUM_OS_CORES >= 3U
extern void Core2_main(void) __attribute__ ((__noreturn__));
#endif
void rba_Reset_ExceptInit(void);

/* MAIN_H*/
#endif

