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
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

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
 * The Jdp System Timer (STM) and 2 compare register and 2 Interrupts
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
#include RBA_REG_INTC_H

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
 * \brief       Init Hardware Counter for SystemTimer
 *
 * \param       void
 *
 * \return      void
 *
 * \note        this initialization function must be called before StartOs
 *
 * Initialization of system timer compare register and interrupt control
 * registers for SystemTimer.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_SystemTimerInit(void)
{
    /* Disable the STM channel 0 during initialization */
    rba_Reg_ClrBit(STM_2, CHANNEL[0].CCR, CCRx_CEN);

    /* Clear pending interrupts */
    rba_Reg_SetBit(STM_2, CHANNEL[0].CIR, CIRx_CIF);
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
    rba_OsShell_temp = (TickType) (STM_2.CNT - STM_2.CHANNEL[0].CMP);

    if (rba_OsShell_temp > rba_OsShell_maxDelaySystemTimer) {rba_OsShell_maxDelaySystemTimer = rba_OsShell_temp;}
    if (rba_OsShell_temp < rba_OsShell_minDelaySystemTimer) {rba_OsShell_minDelaySystemTimer = rba_OsShell_temp;}
#endif

    /* Clear the just triggered interrupt */
    rba_Reg_SetBit(STM_2, CHANNEL[0].CIR, CIRx_CIF);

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
        Now = (TickType) STM_2.CNT;
        STM_2.CHANNEL[0].CMP = Now - 1u;

        /* Clear interrupt request */
        rba_Reg_SetBit(STM_2, CHANNEL[0].CIR, CIRx_CIF);

        /* Write the match value to the STM-Compare Register */
        STM_2.CHANNEL[0].CMP = Match;

        /* Enable the STM channel compare */
        rba_Reg_SetBit(STM_2, CHANNEL[0].CCR, CCRx_CEN);

        /* trigger interrupt immediately, if match is in the past */
        Now = (TickType) STM_2.CNT;
        if ((Now-Match) < (Match-Now))
        {
            /* Clear interrupt request */
            rba_Reg_SetBit(STM_2, CHANNEL[0].CIR, CIRx_CIF);

#if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)

# if(OS_CORE_FOR_ISR(rba_OsShell_SystemTimer) == OS_CORE_ID_0)
            /* Trigger SystemTimer interrupt immediately */
            INTC_1.PSR[44] |= (uint16) rba_Reg_Mask(INTC, PSR[44], PSRx_SWTB);
# else
            /* Trigger SystemTimer interrupt immediately */
            INTC_0.PSR[44] |= (uint16) rba_Reg_Mask(INTC, PSR[44], PSRx_SWTB);
# endif

#else
            /* Trigger SystemTimer interrupt immediately */
            INTC.PSR[44] |= (uint16) rba_Reg_Mask(INTC, PSR[44], PSRx_SWTB);
#endif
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
    return( (TickType) STM_2.CNT );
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
    State->Delay = (TickType) (STM_2.CHANNEL[0].CMP - STM_2.CNT);

    /* Check if counter is enabled */
    if(rba_Reg_GetBit(STM_2, CHANNEL[0].CCR, CCRx_CEN))
    {
        State->Running = TRUE;
    }
    else
    {
        State->Running = FALSE;
    }

    /* Check if counter interrupt is pending */
    if(rba_Reg_GetBit(STM_2, CHANNEL[0].CIR, CIRx_CIF))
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
    /* Disable the counter channel */
    rba_Reg_ClrBit(STM_2, CHANNEL[0].CCR, CCRx_CEN);

    /* Clear pending interrupt request */
    rba_Reg_SetBit(STM_2, CHANNEL[0].CIR, CIRx_CIF);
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
 *
 * Initialization of system timer compare register and interrupt control
 * registers for AlarmTimer.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_AlarmTimerInit(void)
{
    /* Disable the STM channel 1 during initialization */
    rba_Reg_ClrBit(STM_2, CHANNEL[1].CCR, CCRx_CEN);

    /* Clear pending interrupts */
    rba_Reg_SetBit(STM_2, CHANNEL[1].CIR, CIRx_CIF);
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
    rba_OsShell_temp = (TickType) (STM_2.CNT - STM_2.CHANNEL[1].CMP);

    if (rba_OsShell_temp > rba_OsShell_maxDelayAlarmTimer) {rba_OsShell_maxDelayAlarmTimer = rba_OsShell_temp;}
    if (rba_OsShell_temp < rba_OsShell_minDelayAlarmTimer) {rba_OsShell_minDelayAlarmTimer = rba_OsShell_temp;}
#endif

    /* Clear the just triggered interrupt */
    rba_Reg_SetBit(STM_2, CHANNEL[1].CIR, CIRx_CIF);

    /* Call RTA-OS Callback */
    /* The API call Os_AdvanceCounter_SystemTimer tells RTA-OS that
     * the match value has been reached. The Os_AdvanceCounter_SystemTimer
     * API call cause the next alarm and/or expiry point to be processed
     * and will set up the next match value by calling the
     * callback Os_Cbk_Set_SystemTimer.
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
        Now = (TickType) STM_2.CNT;
        STM_2.CHANNEL[1].CMP = Now - 1u;

        /* Clear interrupt request */
        rba_Reg_SetBit(STM_2, CHANNEL[1].CIR, CIRx_CIF);

        /* Write the match value to the STM-Compare Register */
        STM_2.CHANNEL[1].CMP = Match;

        /* Enable the STM channel compare */
        rba_Reg_SetBit(STM_2, CHANNEL[1].CCR, CCRx_CEN);

        /* trigger interrupt immediately, if match is in the past */
        Now = (TickType) STM_2.CNT;
        if ((Now-Match) < (Match-Now))
        {
            /* Clear interrupt request */
            rba_Reg_SetBit(STM_2, CHANNEL[1].CIR, CIRx_CIF);

#if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)

# if(OS_CORE_FOR_ISR(rba_OsShell_AlarmTimer) == OS_CORE_ID_0)
            /* Trigger AlarmTimer interrupt immediately */
            INTC_1.PSR[45] |= (uint16) rba_Reg_Mask(INTC, PSR[45], PSRx_SWTB);
# else
            /* Trigger AlarmTimer interrupt immediately */
            INTC_0.PSR[45] |= (uint16) rba_Reg_Mask(INTC, PSR[45], PSRx_SWTB);
# endif

#else
            /* Trigger AlarmTimer interrupt immediately */
            INTC.PSR[45] |= (uint16) rba_Reg_Mask(INTC, PSR[45], PSRx_SWTB);
#endif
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
    return((TickType) STM_2.CNT );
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
    State->Delay = (TickType) (STM_2.CHANNEL[1].CMP - STM_2.CNT);

    /* Check if counter is enabled */
    if(rba_Reg_GetBit(STM_2, CHANNEL[1].CCR, CCRx_CEN))
    {
        State->Running = TRUE;
    }
    else
    {
        State->Running = FALSE;
    }

    /* Check if counter interrupt is pending */
    if(rba_Reg_GetBit(STM_2, CHANNEL[1].CIR, CIRx_CIF))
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
    /* Disable the counter channel */
    rba_Reg_ClrBit(STM_2, CHANNEL[1].CCR, CCRx_CEN);

    /* Clear pending interrupt request */
    rba_Reg_SetBit(STM_2, CHANNEL[1].CIR, CIRx_CIF);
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
 * \return      Ticks  Actual timestamp of STM_2.CNT
 *
 * Callback for monitoring and RTA-Trace to get the actual time
 * (core clock ticks <- configuration of STM timer clock)
 ********************************************************************
 */
FUNC (Os_StopwatchTickType, OS_APPL_CODE)  Os_Cbk_GetStopwatch(void)
{
  return( (TickType) STM_2.CNT );
}

/*! @} */


#define RBA_OSSHELL_STOP_SEC_CODE_FAST
#include "rba_OsShell_MemMap.h"
#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
