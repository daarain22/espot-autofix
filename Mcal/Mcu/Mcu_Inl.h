/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

#ifndef MCU_INL_H
#define MCU_INL_H
/*!
 * \rba_comp Mcu
 *  @{
 */
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Mcu.h"
#include "rba_BswSrv.h"

// ToDo Remove this since internal we use BSWLib this is only for compatibility
typedef unsigned long long Mcu_uint64;

LOCAL_INLINE void               Mcu_Rb_SetCurCpuPrio    (uint32 numPrio_u32);
LOCAL_INLINE uint32             Mcu_Rb_GetCurCpuPrio    (void);
LOCAL_INLINE rba_BswSrv_uint64  Mcu_Rb_GetSysTime       (void);
LOCAL_INLINE void               Mcu_Rb_WaitNop          (uint32 xNopCnt_u32);
LOCAL_INLINE boolean            Mcu_Rb_DetectDebugger   (void);

/*
 ***************************************************************************************************
 * Inline function declarations
 ***************************************************************************************************
 */

/*!
 ***************************************************************************************************
 * \brief Wait for the given number of NOP's
 *
 * \return      void
 *
 * The minimum wait time is 8 NOP's even if you call Mcu_Rb_WaitNop(0)
 * In all other cases the passed parameter is rounded down to the next integer which can be divided by 8
 *
 * Keep in mind that there is also the loop overhead.
 *
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *      // Wait at least 64 NOP's + loop overhead
 *      Mcu_Rb_WaitNop(64);
 * }
 * \endcode
 ***************************************************************************************************
 */
LOCAL_INLINE void Mcu_Rb_WaitNop(uint32 xNopCnt_u32)
{
    /* divide by 8 since we have 8 NOPs in a loop (to reduce the JMP overhead) */
    xNopCnt_u32 = (xNopCnt_u32 >> 3uL);

    /* check for 0 to not have an underflow while decrementing the loop counter */
    /* if the input parameter is < 8                                            */
    if(xNopCnt_u32 == 0u) {xNopCnt_u32 = 1u;}

    /* the loop is executed at least once */
    do{
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();

        xNopCnt_u32--;
    }while(xNopCnt_u32 > 0u);
}

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "rba_Reg.h"
#include RBA_REG_STM_H
#include RBA_REG_CSFR_H
#include RBA_REG_CBS_H
#include RBA_REG_CORE_H

/*!
 ***************************************************************************************************
 * \brief Read out the system timer (STM)
 *
 * \return      64 bit value of system timer
 *
 * Reads out STM.TIM0 and STM.TIM6. With both registers a system time is build.
 *
 * The capture mechanism of the STM is not used here because it is easier to handle the
 * overflow problems manual. With the capture mechanism you have to take care of all the
 * multi core problems which are more complex to handle.
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *      unsigned long long tiCurTimestamp_u64;
 *
 *      tiCurTimestamp_u64 = Mcu_Rb_GetSysTime();
 * }
 * \endcode
 *
 * \attention The return value of this function is 64 bit, so the values can't be used
 * with the standard MCU conversion macros, since the compiler can't handle 64 bit division.
 * Instead you can use the following code which uses the service lib
 *
 * \rba_example
 * \code
 *      #include "Efx.h"
 *      #include "Mcu.h"
 *
 *      time_ms_u32 = Efx_Div_s64u32_u32(time_u64, MCU_RB_TICKS_PER_MS_U32);
 * \endcode
 ***************************************************************************************************
 */
LOCAL_INLINE rba_BswSrv_uint64 Mcu_Rb_GetSysTime(void)
{
    uint32 tiStmTim0_u32;
    uint32 tiStmTim6_u32;
    rba_BswSrv_uint64 tiSys_u64;

    /* Memory clobber needs to be here since a inline function is according to c standard no */
    /* "reorder barrier" so this memory clobber prevents instruction reordering */
    RBA_BSWSRV_SET_SEQUENCE_POINT();

    do{
        tiStmTim6_u32 = STM0.TIM6;

        /* ensure that STM0.TIM6 is read before STM0.TIM0
           This is done since if the low part would be read first and the low part value would be short before the
           overflow and it takes some time to read the high part, we would have the old (without overflow) low part
           and the new incremented high part which would be wrong

           High Part | Low Part
           0000      | FFFE
           0000      | FFFF     <- Low part is read and stored
           0001      | 0000     <- High part is saved

           So the resulting time stamp would be 0001FFFF but the correct one would be 0000FFFF */

        tiStmTim0_u32  = STM0.TIM0;
    } while(tiStmTim6_u32 != STM0.TIM6);

    tiSys_u64 = (((rba_BswSrv_uint64)tiStmTim6_u32 << 32uL) | tiStmTim0_u32);

    return tiSys_u64;
}

/*!
 ***************************************************************************************************
 * \brief Return current CPU priority number.
 *
 * \return      Value of CCPN bitfield
 *
 * This function accesses the ICR (interrupt control register) and returns the CCPN (current
 * CPU priority number) of the current CPU
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *      uint32 CpuPrio_u32;
 *      CpuPrio_u32 = Mcu_Rb_GetCurCpuPrio();
 * }
 * \endcode
 *
 * \note    Can only be used to get the prio of the current CPU !
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 Mcu_Rb_GetCurCpuPrio(void)
{
    uint32 xICR_u32;

    /* access ICR register and return prio number */
    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    xICR_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_ICR_MXCR_OFFSET);

    return (xICR_u32 & 0x000000FFUL);
}

/*!
 ***************************************************************************************************
 * \brief Set current CPU priority number.
 *
 * \param[in]   numPrio_u32 Value of CCPN bitfield (current CPU priority number)
 *
 * \return      void
 *
 * This function accesses the ICR (interrupt control register) and sets the CCPN (current
 * CPU priority number). ISYNC is necessary to ensure completion of the MTCR before the next
 * instruction is executed.
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *       // Set CPU prio to 15
 *       Mcu_Rb_SetCurCpuPrio(15);
 * }
 * \endcode
 *
 * \note    Can only be used to set the prio of the current CPU to a specified prio !
 ***************************************************************************************************
 */
LOCAL_INLINE void Mcu_Rb_SetCurCpuPrio(uint32 numPrio_u32)
{
    uint32 xTemp_u32;

    /* load current contents of ICR */
    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    xTemp_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_ICR_MXCR_OFFSET);

    /* disable interrupts */
    asm volatile ("disable":::"memory");

    /* modify CCPN bitfield */
    xTemp_u32 = (xTemp_u32 & 0xFFFFFF00UL) | (numPrio_u32 & 0x000000FFUL);

    /* store new ICR value (restores interrupt enable state) and perform the mandatory isync */
    RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_ICR_MXCR_OFFSET, xTemp_u32);
    RBA_BSWSRV_IFX_ISYNC();
}

/*!
 ***************************************************************************************************
 * \brief Detects if a Debugger is connected
 *
 * The debugger is only detected as connected if the configuration is "Halt on debug instruction"
 * in the UDE (this is the default configuration).
 *
 * \return      boolean
 *
 * \rba_example
 * \code
 * void main(void)
 * {
 *      if(Mcu_Rb_DetectDebugger())
 *      {
 *          // Debugger active
 *          ...
 *      }
 * }
 * \endcode
 *
 * \attention Do not use this function without discussing the reason with the Mcu responsible, since
 * it is always a problem if the ECU behaves different if a debugger is connected or not
 *
 * \note This function is made inline because it is safety relevant for the monitoring team.
 * By making it inline the code is located in the monitoring code section which has checksums
 ***************************************************************************************************
 */
LOCAL_INLINE boolean Mcu_Rb_DetectDebugger(void)
{
    volatile uint32 xDBGSR_u32;
    volatile uint32 xSWEVT_u32;

    /* return value is initialized with "debugger not connected" */
    boolean xRetVal_b = FALSE;

    /* read debug status register */
    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    xDBGSR_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CORE_DBGSR_MXCR_OFFSET);

    /* read software break event specifier register */
    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    xSWEVT_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CORE_SWEVT_MXCR_OFFSET);

    /* check, if DBGSR.EN and OSTATE.OEN bits are both set                                          */
    /*  JTAG client connected this can be a Debugger, ETKS or any other JTAG client                 */
    /* if both are set check whether the SWEVT register is configured for halt on debug instruction */
    /*  halt on debug means there is a debugger connected WHICH IS CONFIGURED TO HALT ON DEBUG      */

    if (((xDBGSR_u32 & 0x01uL) == 1uL) && ((CBS.OSTATE & 0x01uL) == 1uL) && ((xSWEVT_u32 & 0x03uL) == 0x02uL))
    {
        /* ECU is in debug mode */
        xRetVal_b = TRUE;
    }

    return(xRetVal_b);
}

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_Reg.h"
#include RBA_REG_PIT1_H
#include RBA_REG_INTC_H
#include RBA_REG_DTS_H
#include RBA_REG_SPR_H

#define MCU_RB_DEBUGGER_DETECTION_MAGIC_WORD 0xDEBC0ACCu

/*!
 ***************************************************************************************************
 * \brief Set current CORE priority number.
 *
 * \param[in]   numPrio_u32 Value of the INTC.CPR bitfield (current CPU priority number)
 *
 * \return      void
 *
 * This function accesses the INTC of the core on which the software is executed and sets the CPR bitfield
 * ISYNC and MBAR is necessary to ensure completion of the MTCR before the next
 * instruction is executed.
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *       // Set CPU prio to 15
 *       Mcu_Rb_SetCurCpuPrio(15);
 * }
 * \endcode
 *
 * \note    Can only be used to set the prio of the current CORE to a specified prio !
 ***************************************************************************************************
 */
LOCAL_INLINE void Mcu_Rb_SetCurCpuPrio(uint32 numPrio_u32)
{
    uint32 xCoreId = rba_BswSrv_GetPhysCore();
    volatile uint32* regCpr_pvu32;
    uint32 regIntState_u32 = 0;

#if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    if(xCoreId < 2u)
    {
        regCpr_pvu32 = &(INTC_0.CPR[xCoreId]);
    }
    else
    {
        regCpr_pvu32 = &(INTC_1.CPR[2]);
    }
#else
    regCpr_pvu32 = &(INTC.CPR[xCoreId]);
#endif

    /* get interrupt enable state and disable interrupts */
    asm volatile ("mfmsr %0":"=r" (regIntState_u32)::"memory");
    asm volatile ("wrteei 0":::"memory");

    /* Attention adding any memory access between "wrteei 0" and writing CPR or "wrteei 1" may cause traps in some alignment cases! */
    *regCpr_pvu32 = numPrio_u32 & 0x3FuL;
    *regCpr_pvu32 = numPrio_u32 & 0x3FuL; /* write a second time as workaround for errata e6361 */
    RBA_BSWSRV_JDP_MBAR();   /* flush out writes from store buffer */

    /* restore enable interrupt state */
    if ((regIntState_u32 & 0x8000u) != 0u)
    {
        asm volatile ("wrteei 1":::"memory");   /* reenable interrupts */
        RBA_BSWSRV_JDP_ISYNC();  /* re-fetch processor pipeline        */
    }
}

/*!
 ***************************************************************************************************
 * \brief Return current CORE priority number.
 *
 * \return      Value of INTC.CPR bitfield
 *
 * This function accesses the INTC of the core on which the software is executed and returns the CPR
 * bitfield.
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *      uint32 CpuPrio_u32;
 *      CpuPrio_u32 = Mcu_Rb_GetCurCpuPrio();
 * }
 * \endcode
 *
 * \note    Can only be used to get the prio of the current CORE !
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 Mcu_Rb_GetCurCpuPrio(void)
{
    uint32 xCoreId = rba_BswSrv_GetPhysCore();

#if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    if(xCoreId < 2u)
    {
        return (INTC_0.CPR[xCoreId]);
    }
    else
    {
        return (INTC_1.CPR[2]);
    }
#else
    return (INTC.CPR[xCoreId]);
#endif

}

/*!
 ***************************************************************************************************
 * \brief Read out the system timer (STM)
 *
 * \return      64 bit value of system timer
 *
 * Reads out PIT0.LTMR64L and PIT0.LTMR64H. With both registers a system time is build.
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *      unsigned long long tiCurTimestamp_u64;
 *
 *      tiCurTimestamp_u64 = Mcu_Rb_GetSysTime();
 * }
 * \endcode
 *
 * \attention The return value of this function is 64 bit, so the values can't be used
 * with the standard MCU conversion macros, since the compiler can't handle 64 bit division.
 * Instead you can use the following code which uses the service lib
 *
 * \rba_example
 * \code
 *      #include "Efx.h"
 *      #include "Mcu.h"
 *
 *      time_ms_u32 = Efx_Div_s64u32_u32(time_u64, MCU_RB_TICKS_PER_MS_U32);
 * \endcode
 ***************************************************************************************************
 */
LOCAL_INLINE rba_BswSrv_uint64 Mcu_Rb_GetSysTime(void)
{
    uint32 tiPitLow_u32;
    uint32 tiPitHigh_u32;
    rba_BswSrv_uint64 tiSys_u64;

    /* Memory clobber needs to be here since a inline function is according to c standard no */
    /* reorder barrier so this memory clobber prevents instruction reordering */
    RBA_BSWSRV_SET_SEQUENCE_POINT();

    do{
        tiPitHigh_u32 = PIT1.LTMR64H;

        /* ensure that PIT1.LTMR64H is read before PIT1.TIMER[0].CVAL
           This is done since if the low part would be read first and the low part value would be short before the
           underflow and it takes some time to read the high part, we would have the old (without underflow) low part
           and the new decremented high part which would be wrong

           High Part | Low Part
           FFFF      | 0001
           FFFF      | 0000     <- Low part is read and stored
           FFFE      | FFFF     <- High part is saved

           So the resulting time stamp would be FFFE0000 but the correct one would be FFFF0000 */

        /* PIT1.LTMR64L is not used here since this introduces multicore problems.
           The reading of PIT1.LTMR64H triggers a capture of PIT1.TIMER[0].CVAL in
           PIT1.LTMR64L so if an interrupt occurs here and another core reads PIT1.LTMR64H
           the value of PIT1.LTMR64L would be wrong here

           SPEC:
           To use LTMR64H and LTMR64L, timer 0 and timer 1 need to be chained. To obtain the correct value, first
           read LTMR64H and then LTMR64L. LTMR64H will have the value of CVAL1 at the time of the first
           access, LTMR64L will have the value of CVAL0 at the time of the first access, therefore the application
           does not need to worry about carry-over effects of the running counter. */
        tiPitLow_u32 = PIT1.TIMER[0].CVAL;
    } while(tiPitHigh_u32 != PIT1.LTMR64H);

    tiSys_u64 = (((rba_BswSrv_uint64)tiPitHigh_u32 << 32uL) | tiPitLow_u32);

    /* Since the counter is counting downwards it is inverted here to count upwards to be conform to IFX */
    return ((rba_BswSrv_uint64)~tiSys_u64);
}

/*!
 ***************************************************************************************************
 * \brief Detects if a Debugger is connected
 *
 * The debugger is only detected as connected if the magic word is written to the
 * DTS_STARTUP register AND DBCR0.EDM is set to 1
 *
 * \return      boolean
 *
 * \rba_example
 * \code
 * void main(void)
 * {
 *      if(Mcu_Rb_DetectDebugger())
 *      {
 *          // Debugger active
 *          ...
 *      }
 * }
 * \endcode
 *
 * \attention Do not use this function without discussing the reason with the Mcu responsible, since
 * it is always a problem if the ECU behaves different if a debugger is connected or not
 *
 * \note This function is made inline because it is safety relevant for the monitoring team.
 * By making it inline the code is located in the monitoring code section which has checksums
 ***************************************************************************************************
 */
LOCAL_INLINE boolean Mcu_Rb_DetectDebugger(void)
{
    volatile uint32 xDBCR0_u32;

    /* return value is initialized with "debugger not connected" */
    boolean xRetVal_b = FALSE;

    /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
    xDBCR0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_DBCR0_MXSPR_OFFSET);

    // ToDo use Reg header for BitMask
    if(((xDBCR0_u32 & 0x80000000u) != 0u) && (DTS.STARTUP == MCU_RB_DEBUGGER_DETECTION_MAGIC_WORD))
    {
        /* ECU is in debug mode */
        xRetVal_b = TRUE;
    }

    return xRetVal_b;
}
#else

#error "Machine family not supported"

#endif

/* MCU_INL_H */
#endif

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
