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

#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/*!
 * \rba_comp OsShell
 *  @{
 */


/*! \file
 *
 * \brief System timer counter driver for RTA-OS
 *
 * This file contains the driver for the system timer for RTA-OS.
 *
 * RTA-OS supports a "Hardware Counter Driver Model".
 * The hardware driver concept assumes an underlying free-running peripheral
 * counter. The counter counts up from zero and wraps back to zero as it reaches
 * its maximum. A hardware counter driver uses the Os_AdvanceCounter_<CounterID>() API
 * call to tells RTA-OS to expire an alarms and/or the schedule table expiry points
 * associated with a counter as soon as possible after it/they become due and
 * to program the next alarm or expiry point.
 *
 * This file supports 2 system counter drivers, one for the "SystemTimer" and one for
 * "AlarmTimer". The "SystemTimer" is used for Schedule Tables
 * and the "AlarmTimer" for Alarms.
 *
 * The Tricores System Timer (STM) and 2 capture/compare register and 2 Interrupts
 * are used for RTA-OS.
 *
 *
 */


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "rba_OsShell.h"
#include "Os.h"
#include "rba_BswSrv.h"
#include "rba_Reg.h"
#include RBA_REG_STM_H
#include RBA_REG_SRC_H
#include "rba_OsShell_Prv.h"

#include "rba_FrOsSync.h"

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
#define rba_OsShell_EnableDelayMM   FALSE   // TRUE enables measurement of min/max Delay of Timer interrupt.
                                            // use only temporarily for special diagnosis/analysis purpose

/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/

#if rba_OsShell_EnableDelayMM == TRUE
/* measure OS-ISR delays for diagnosis purpose only (TIM0 units) */
static TickType rba_OsShell_maxDelaySystemTimer;
static TickType rba_OsShell_minDelaySystemTimer = 0xFFFFFFFF;
static TickType rba_OsShell_maxDelayAlarmTimer;
static TickType rba_OsShell_minDelayAlarmTimer = 0xFFFFFFFF;
#endif

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*!
 ********************************************************************
 * \brief       Initialization of Begin Interrupt Vector table register on Core 0
 *
 * \param       void
 *
 * \return      void
 *
 * \note        this initialization function must be called before any ISR handler is enabled.
 *
 * Initialization of interrupt vector table register on Core 0.
 ********************************************************************
 */

void rba_OsShell_InitBiv0(void)
{
    Mcu_Rb_ResetEndInit();  /* Reset EINIT bit */

    #ifdef __TASKING__
    /* Init BIV */
    __asm volatile (".extern Os_InterruptVectorTable0                                \n\t"
                    "movh  d0, #@his(Os_InterruptVectorTable0)          ; load biv   \n\t"
                    "addi  d0, d0, #@los(Os_InterruptVectorTable0)                   \n\t"
                    "mtcr  #0xFE20, d0                                               \n\t"
                    "isync                                                           \n\t"
                    : : : "d0");
    #else
    RBA_OSSHELL_ASMVOLATILE (" # Init BIV                                                \n\
                    movh    %%d0,     hi:Os_InterruptVectorTable0           # load biv   \n\
                    addi    %%d0,%%d0,lo:Os_InterruptVectorTable0                        \n\
                    mtcr    0xFE20, %%d0                                                 \n\
                    isync                                                                \n\
                 " : : : "d0");
    #endif

    Mcu_Rb_SetEndInit();    /* Set EINIT bit */
}


#if OS_NUM_OS_CORES >= 2U
/*!
 ********************************************************************
 * \brief       Initialization of Begin Interrupt Vector table register on Core 1
 *
 * \param       void
 *
 * \return      void
 *
 * \note        this initialization function must be called before any ISR handler is enabled.
 *
 * Initialization of interrupt vector table register on Core 1.
 ********************************************************************
 */

void rba_OsShell_InitBiv1(void)
{
    Mcu_Rb_ResetEndInit();  /* Reset EINIT bit */

    /* Init BIV */
    #ifdef __TASKING__
    __asm volatile (".extern Os_InterruptVectorTable1                                \n\t"
                    "movh  d0, #@his(Os_InterruptVectorTable1)          ; load biv   \n\t"
                    "addi  d0, d0, #@los(Os_InterruptVectorTable1)                   \n\t"
                    "mtcr  #0xFE20, d0                                               \n\t"
                    "isync                                                           \n\t"
                    : : : "d0");
    #else
    RBA_OSSHELL_ASMVOLATILE (" # Init BIV                                                \n\
                    movh    %%d0,     hi:Os_InterruptVectorTable1           # load biv   \n\
                    addi    %%d0,%%d0,lo:Os_InterruptVectorTable1                        \n\
                    mtcr    0xFE20, %%d0                                                 \n\
                    isync                                                                \n\
                 " : : : "d0");
    #endif

    Mcu_Rb_SetEndInit();    /* Set EINIT bit */
}
#endif


#if OS_NUM_OS_CORES >= 3U
/*!
 ********************************************************************
 * \brief       Initialization of Begin Interrupt Vector table register on Core 2
 *
 * \param       void
 *
 * \return      void
 *
 * \note        this initialization function must be called before any ISR handler is enabled.
 *
 * Initialization of interrupt vector table register on Core 1.
 ********************************************************************
 */

void rba_OsShell_InitBiv2(void)
{
    Mcu_Rb_ResetEndInit();  /* Reset EINIT bit */

    #ifdef __TASKING__
    /* Init BIV */
        __asm volatile (".extern Os_InterruptVectorTable2                                \n\t"
                        "; Init BIV                                                      \n\t"
                        "movh  d0, #@his(Os_InterruptVectorTable2)          ; load biv   \n\t"
                        "addi  d0, d0, #@los(Os_InterruptVectorTable2)                   \n\t"
                        "mtcr  #0xFE20, d0                                               \n\t"
                        "isync                                                           \n\t"
                        : : : "d0");
    #else
    RBA_OSSHELL_ASMVOLATILE (" # Init BIV                                                \n\
                    movh    %%d0,     hi:Os_InterruptVectorTable2           # load biv   \n\
                    addi    %%d0,%%d0,lo:Os_InterruptVectorTable2                        \n\
                    mtcr    0xFE20, %%d0                                                 \n\
                    isync                                                                \n\
                 " : : : "d0");
    #endif

    Mcu_Rb_SetEndInit();    /* Set EINIT bit */
}
#endif


/*!
 ********************************************************************
 * \brief       Init Hardware Counter for SystemTimer
 *
 * \param       void
 *
 * \return      void
 *
 * \note        this initialization function must be called before StartOs
 *              but after Os_InitializeServiceRequests().
 *
 * Initialization of system timer compare register and interrupt control
 * registers for SystemTimer.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_SystemTimerInit(void)
{
     /* Init Compare Match Control Register
      * Set the width of the relevant bits in registers STM0_CMP0 that is
      * taken for the compare operation and set the first bit location in
      * the 56-bit STM that is taken for the compare operation. */
     /* MSIZE0 = 31 -> CMP0[31:0] is used for compare */
     rba_Reg_SetBitField(STM0, CMCON, CMCON_MSIZE0, 31u);
     /* MSTART0 = 0 -> STM0[0] is the lowest bit number */
     rba_Reg_SetBitField(STM0, CMCON, CMCON_MSTART0, 0u);

     /* Interrupt Control register */
     /* Reset potentially active compare match interrupts of CMP0 */
     rba_Reg_SetBit(STM0, ISCR, ISCR_CMP0IRR);

     /* The compare match interrupt output signal STMIR0 is activated on a
      * compare match event of compare register CMP0.
      * The signal STMIR0 is connected to the IR (Interrupt Router)
      * Service Request Control Register STM0SR0. */

     /* Select the interrupt output signal STMIR0 */
     rba_Reg_ClrBit(STM0, ICR, ICR_CMP0OS);
     /* Enable the compare match interrupt with compare register CMP0 */
     rba_Reg_SetBit(STM0, ICR, ICR_CMP0EN);

     /* Disable the service request during initialization. */
     rba_Reg_ClrBit(SRC, STM[0].SR0, SRE);
}

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"


/*!
 ********************************************************************
 * \brief       System timer hardware counter ISR handler
 *
 * \param       void
 *
 * \return      void
 *
 * The handler of the system timer hardware counter compare interrupts.
 * The ISR is triggered once by each match and will call
 * Os_AdvanceCounter_SystemTimer() to tell RTA-OS that a match has
 * occurred. RTA-OS will then setup the delay until the next match.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_SystemTimer_Isr(void)
{
#if rba_OsShell_EnableDelayMM == TRUE
    /* Measure max and min ISR delay time (only for debug purpose) */
    TickType rba_OsShell_temp;
    rba_OsShell_temp = (TickType) (STM0.TIM0 - STM0.CMP0);

    if (rba_OsShell_temp > rba_OsShell_maxDelaySystemTimer) {rba_OsShell_maxDelaySystemTimer = rba_OsShell_temp;}
    if (rba_OsShell_temp < rba_OsShell_minDelaySystemTimer) {rba_OsShell_minDelaySystemTimer = rba_OsShell_temp;}
#endif

    /* Clear the just triggered interrupt of CMP0 */
    rba_Reg_SetBit(STM0, ISCR, ISCR_CMP0IRR);

    /* Call RTA-OS Callback */
    /* The API call Os_AdvanceCounter_SystemTimer tells RTA-OS that
     * the match value has been reached. The Os_AdvanceCounter_SystemTimer
     * API call cause the next alarm and/or expiry point to be processed
     * and will set up the next match value by calling the
     * callback Os_Cbk_Set_SystemTimer.
     */

    /* MR12 RULE 17.7 VIOLATION: in some config-variants the macro returns a value which is not used here */
    RBA_FROSSYNC_SETTIMER(Os_AdvanceCounter_SystemTimer)
}


/*!
 ********************************************************************
 * \brief       Hardware counter set, RTA-OS callback of SystemTimer
 *
 * \param       Match:   the absolute value of the counter at which an
 *                       action should take place.
 *
 * \return      void
 *
 * This callback sets up the state for an interrupt to occur when the next action
 * is due. The callback is passed the absolute value of the counter at which an
 * action should take place. For Alarm-counters, this callback is used in two distinct
 * cases:
 * 1. Starting:  Setting the initial interrupt source when a schedule table
 *               or an alarm is started on the counter.
 * 2. Resetting: Shortening the time to the next counter expiry.
 *
 * The second case is needed because you can, for example, make a
 * SetRelAlarm(WakeUp, 100) call when the next interrupt is due in
 * more than 100 ticks.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) Os_Cbk_Set_SystemTimer(TickType Match)
{
    TickType Now;

    /* lock Interrupts */
    rba_BswSrv_SuspendCoreLocalInt();
    {
        /* Make sure old cmp register will not accidentally match */
        Now = (TickType) STM0.TIM0;
        STM0.CMP0 = Now - 1u;

        /* Clear interrupt request of CMP0 */
        rba_Reg_SetBit(STM0, ISCR, ISCR_CMP0IRR);

        /* Write the match value to the STM-Compare Register */
        STM0.CMP0 = Match;

        /* Enable the service request */
        rba_Reg_SetBit(SRC, STM[0].SR0, SRE);

        /* trigger interrupt immediately, if match is in the past */
        Now = (TickType) STM0.TIM0;
        if ((Now-Match) < (Match-Now))
        {
            /* Clear interrupt request of CMP0 */
            rba_Reg_SetBit(STM0, ISCR, ISCR_CMP0IRR);
            /* Clear service request immediately */
            rba_Reg_SetBit(SRC, STM[0].SR0, CLRR);
            /* Set service request immediately */
            rba_Reg_SetBit(SRC, STM[0].SR0, SETR);
        }

        /* Notification of Match value for rba_FrOsSync */
        RBA_FROSSYNC_SETMATCH(Match);
    }
    /* release Interrupts */
    rba_BswSrv_ResumeCoreLocalInt();
}


/*!
 ********************************************************************
 * \brief       system timer counter now value, RTA-OS callback
 *
 * \param       void
 *
 * \return      the current value of the system timer counter
 *
 * This callback needs to return the current value of the system timer counter.
 * This is used for the GetCounterValue() API call of the OS
 ********************************************************************
 */

FUNC(TickType, OS_APPL_CODE) Os_Cbk_Now_SystemTimer(void)
{
    return( (TickType) STM0.TIM0 );
}


/*!
 ********************************************************************
 * \brief       system timer counter state, RTA-OS callback
 *
 * \param       State:   state of the counter
 *
 * \return      void
 *
 * This callback returns whether the next action on the counter is pending
 * or not and, if the action is not pending, the number of ticks remaining
 * until the match value is reached.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) Os_Cbk_State_SystemTimer(Os_CounterStatusRefType State)
{
    State->Delay = (TickType) (STM0.CMP0 - STM0.TIM0);

    /* Check if Counter is enabled */
    if(rba_Reg_GetBit(SRC, STM[0].SR0, SRE))
    {
        State->Running = TRUE;
    }
    else
    {
        State->Running = FALSE;
    }

    /* Check if Counter is pending */
    if(rba_Reg_GetBit(STM0, ICR, ICR_CMP0IR))
    {
        State->Pending = TRUE;
    }
    else
    {
        State->Pending = FALSE;
    }
}


/*!
 ********************************************************************
 * \brief       cancel system timer counter, RTA-OS callback
 *
 * \param       void
 *
 * \return      void
 *
 * This callback must clear any pending interrupt for your counter
 * and ensure that the interrupt cannot become pending until a
 * Os_Cbk_Set_SystemTimer() call is made.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) Os_Cbk_Cancel_SystemTimer(void)
{
    /* Clear interrupt request of CMP0 */
    rba_Reg_SetBit(STM0, ISCR, ISCR_CMP0IRR);

    /* Disable service request node */
    rba_Reg_ClrBit(SRC, STM[0].SR0, SRE);
}

#define RBA_OSSHELL_STOP_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*!
 ********************************************************************
 * \brief       Init Hardware Counter for AlarmTimer
 *
 * \param       void
 *
 * \return      void
 *
 * \note        this initialization function must be called before StartOs.
 *              but after Os_InitializeServiceRequests().
 *
 * Initialization of system timer compare register and interrupt control
 * registers for AlarmTimer.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_AlarmTimerInit(void)
{
    /* Init Compare Match Control Register
     * Set the width of the relevant bits in registers STM0_CMP1 that is
     * taken for the compare operation and set the first bit location in
     * the 56-bit STM that is taken for the compare operation. */
    /* MSIZE1 = 31 -> CMP1[31:0] is used for compare */
    rba_Reg_SetBitField(STM0, CMCON, CMCON_MSIZE1, 31u);
    /* MSTART1 = 0 -> STM0[0] is the lowest bit number */
    rba_Reg_SetBitField(STM0, CMCON, CMCON_MSTART1, 0u);

    /* Interrupt Control register */
    /* Reset potentially active compare match interrupts of CMP1 */
    rba_Reg_SetBit(STM0, ISCR, ISCR_CMP1IRR);

    /* The compare match interrupt output signal STMIR1 is activated on a
     * compare match event of compare register CMP1.
     * The signal STMIR1 is connected to the IR (Interrupt Router)
     * Service Request Control Register STM0SR1. */

    /* Select the interrupt output signal STMIR1 */
    rba_Reg_SetBit(STM0, ICR, ICR_CMP1OS);
    /* Enable the compare match interrupt with compare register CMP1 */
    rba_Reg_SetBit(STM0, ICR, ICR_CMP1EN);

    /* Disable the service request during initialization. */
    rba_Reg_ClrBit(SRC, STM[0].SR1, SRE);
}

#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"

/*!
 ********************************************************************
 * \brief       Alarm timer hardware counter ISR handler
 *
 * \param       void
 *
 * \return      void
 *
 * The handler of the alarm timer hardware counter compare interrupts.
 * The ISR is triggered once by each match and will call
 * Os_AdvanceCounter_AlarmTimer() to tell RTA-OS that a match has
 * occurred. RTA-OS will then setup the delay until the next match.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_AlarmTimer_Isr(void)
{
#if rba_OsShell_EnableDelayMM == TRUE
    /* Measure max and min ISR delay time (only for debug purpose) */
    TickType rba_OsShell_temp;
    rba_OsShell_temp = (TickType) (STM0.TIM0 - STM0.CMP1);

    if (rba_OsShell_temp > rba_OsShell_maxDelayAlarmTimer) {rba_OsShell_maxDelayAlarmTimer = rba_OsShell_temp;}
    if (rba_OsShell_temp < rba_OsShell_minDelayAlarmTimer) {rba_OsShell_minDelayAlarmTimer = rba_OsShell_temp;}
#endif

    /* Clear the just triggered interrupt of CMP1 */
    rba_Reg_SetBit(STM0, ISCR, ISCR_CMP1IRR);

    /* Call RTA-OS Callback */
    /* The API call Os_AdvanceCounter_AlarmTimer tells RTA-OS that
     * the match value has been reached. The Os_AdvanceCounter_AlarmTimer
     * API call cause the next alarm and/or expiry point to be processed
     * and will set up the next match value by calling the
     * callback Os_Cbk_Set_AlarmTimer.
     */

    (void) Os_AdvanceCounter_AlarmTimer();
}


/*!
 ********************************************************************
 * \brief       Hardware counter set, RTA-OS callback of AlarmTimer
 *
 * \param       Match:   the absolute value of the counter at which an
 *                       action should take place.
 *
 * \return      void
 *
 * This callback sets up the state for an interrupt to occur when the next action
 * is due. The callback is passed the absolute value of the counter at which an
 * action should take place. For Alarm-counters, this callback is used in two distinct
 * cases:
 * 1. Starting:  Setting the initial interrupt source when a schedule table
 *               or an alarm is started on the counter.
 * 2. Resetting: Shortening the time to the next counter expiry.
 *
 * The second case is needed because you can, for example, make a
 * SetRelAlarm(WakeUp, 100) call when the next interrupt is due in
 * more than 100 ticks.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) Os_Cbk_Set_AlarmTimer(TickType Match)
{
    TickType Now;

    /* lock Interrupts */
    rba_BswSrv_SuspendCoreLocalInt();
	{
        /* Make sure old cmp register will not accidentally match */
    	Now = (TickType) STM0.TIM0;
		STM0.CMP1 = Now - 1u;

        /* Clear interrupt request of CMP1 */
        rba_Reg_SetBit(STM0, ISCR, ISCR_CMP1IRR);

        /* Write the match value to the STM-Compare Register */
        STM0.CMP1 = Match;

        /* Enable the service request */
        rba_Reg_SetBit(SRC, STM[0].SR1, SRE);

        /* trigger interrupt immediately, if match is in the past */
        Now = (TickType) STM0.TIM0;
        if ((Now-Match) < (Match-Now))
        {
            /* Clear interrupt request of CMP0 */
            rba_Reg_SetBit(STM0, ISCR, ISCR_CMP1IRR);
            /* Clear service request immediately */
            rba_Reg_SetBit(SRC, STM[0].SR1, CLRR);
            /* Set service request immediately */
            rba_Reg_SetBit(SRC, STM[0].SR1, SETR);
        }

    }
    /* release Interrupts */
    rba_BswSrv_ResumeCoreLocalInt();
}


/*!
 ********************************************************************
 * \brief       system timer counter now value, RTA-OS callback
 *
 * \param       void
 *
 * \return      the current value of the system timer counter
 *
 * This callback needs to return the current value of the system timer counter.
 * This is used for the GetCounterValue() API call of the OS
 ********************************************************************
 */

FUNC(TickType, OS_APPL_CODE) Os_Cbk_Now_AlarmTimer(void)
{
    return((TickType) STM0.TIM0);
}


/*!
 ********************************************************************
 * \brief       system timer counter state, RTA-OS callback
 *
 * \param       State:   state of the counter
 *
 * \return      void
 *
 * This callback returns whether the next action on the counter is pending
 * or not and, if the action is not pending, the number of ticks remaining
 * until the match value is reached.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) Os_Cbk_State_AlarmTimer(Os_CounterStatusRefType State)
{
    State->Delay = (TickType) (STM0.CMP1 - STM0.TIM0);

    /* Check if Counter is enabled */
    if(rba_Reg_GetBit(SRC, STM[0].SR1, SRE))
    {
        State->Running = TRUE;
    }
    else
    {
        State->Running = FALSE;
    }

    /* Check if Counter is pending */
    if(rba_Reg_GetBit(STM0, ICR, ICR_CMP1IR))
    {
        State->Pending = TRUE;
    }
    else
    {
        State->Pending = FALSE;
    }
}


/*!
 ********************************************************************
 * \brief       cancel system timer counter, RTA-OS callback
 *
 * \param       void
 *
 * \return      void
 *
 * This callback must clear any pending interrupt for your counter
 * and ensure that the interrupt cannot become pending until a
 * Os_Cbk_Set_SystemTimer() call is made.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) Os_Cbk_Cancel_AlarmTimer(void)
{
    /* Clear interrupt request of CMP1 */
    rba_Reg_SetBit(STM0, ISCR, ISCR_CMP1IRR);

    /* Disable service request */
    rba_Reg_ClrBit(SRC, STM[0].SR1, SRE);
}


#define RBA_OSSHELL_STOP_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"

/*!
 ********************************************************************
 * \brief       trace comm init, RTA-OS callback
 *
 * \param       void
 *
 * \return      Ticks:  Actual timestamp of TIM0 of STM0
 *
 * Callback for monitoring and RTA-Trace to get the actual time
 * (1/2 core clock = 100 MHz)
 ********************************************************************
 */
FUNC (Os_StopwatchTickType, OS_APPL_CODE)  Os_Cbk_GetStopwatch(void)
{
  return( (TickType) STM0.TIM0 );
}

/*! @} */


#define RBA_OSSHELL_STOP_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"
#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
