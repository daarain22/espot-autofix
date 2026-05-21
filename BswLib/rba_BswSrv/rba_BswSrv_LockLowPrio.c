/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*
 ***************************************************************************************************
 * Low Priority Spinlock implementation for Systems with up to 4 cores
 * assumptions:
 *      All locks which are set in a process are released before the end of the process.
 *      Interrupts are not suspended at the end of a process.
 *
 * features:
 *      Nesting with itself is allowed for all locks.
 *      Lock nesting counter for first lock is 2. Lock nesting counter = 1 is only used for arbitration.
 *      Activation of "nonest" lock is allowed even if "common" or "LowPrio" lock is active.
 *      Activation of "common" lock is allowed even if "LowPrio" lock is active.
 *      Invalid nesting is detected.
 *
 * Important:
 *      keep this file in sync with rba_BswSrv_Lock.c
 *
 ***************************************************************************************************
 */

/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "rba_BswSrv.h"
#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) && !defined(RBA_BSWSRV_CFG_HSM_CORE)
#include "Mcu.h"
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
#  include RBA_REG_INTC_H
#endif
#include "rba_MemLay.h"
#include "rba_Reset.h"
#include "rba_BswSrv_Prv.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

#ifndef RBA_BSWSRV_CFG_LOW_PRIO_LEVEL
#  error "RBA_BSWSRV_CFG_LOW_PRIO_LEVEL is missing in rba_BswSrv_Cfg.h"
#endif
#ifndef RBA_BSWSRV_CFG_OS_TASK_PRIO_LEVEL
#  error "RBA_BSWSRV_CFG_OS_TASK_PRIO_LEVEL is missing in rba_BswSrv_Cfg.h"
#endif

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/* locks are only implemented, if more than one core is present */
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
#  define RBA_BSWSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
rba_BswSrv_Lock_to rba_BswSrv_LockLowPrio_st;
#  define RBA_BSWSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
#endif


/*
 *********************************************************************
 * Function prototypes
 *********************************************************************
 */
/* locks are only implemented, if more than one core is present */
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
LOCAL_INLINE void rba_BswSrv_GetLockLowPrioInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                                    rba_BswSrv_Lock_to* Lock_pst);
LOCAL_INLINE void rba_BswSrv_ReleaseLockLowPrioInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                                        rba_BswSrv_Lock_to* Lock_pst);
#endif

LOCAL_INLINE void rba_BswSrv_PrvSuspendLowPrioIntInline(rba_BswSrv_CoreData_tst* CoreData_pst);
LOCAL_INLINE void rba_BswSrv_PrvResumeLowPrioIntInline(rba_BswSrv_CoreData_tst* CoreData_pst, uint32 stCheck_u32);


/*
 *********************************************************************
 * Functions
 *********************************************************************
 */

#define RBA_BSWSRV_START_SEC_CODE
#include "rba_BswSrv_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Suspend CPU interrupts
 *
 * This function stores the state of the global CPU interrupt enable flag and disables the interrupts.
 *
 * \param[in]       void
 * \return          void
 ***************************************************************************************************
 */
void rba_BswSrv_PrvSuspendLowPrioInt(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        rba_BswSrv_PrvSuspendLowPrioIntInline(CoreData_pst);
        CoreData_pst->LogLowPrio_st.ctIntSuspend_u16++;
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}

/*!
 ***************************************************************************************************
 * \brief Suspend CPU interrupts inline
 *
 * This function stores the state of the global CPU interrupt enable flag and disables the interrupts.
 *
 * \param[in]       void
 * \return          void
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_PrvSuspendLowPrioIntInline(rba_BswSrv_CoreData_tst* CoreData_pst)
{
    /* low prio interrupt suspend is only allowed if interrupts are enabled */
    if(CoreData_pst->ctIntSuspLvl_u8 == 0u)
    {
        /* read interrupt suspend level counter */
        uint32 ctSuspend_u32 = CoreData_pst->ctLowPrioIntSuspLvl_u8;
        if (ctSuspend_u32 == 0u)
        {
            uint32 LowPrioLevel_u32 = RBA_BSWSRV_CFG_LOW_PRIO_LEVEL & 0xFFu;

            /* ensure that level of low priority interrupt lock is higher as the priority of the scheduler */
            if (LowPrioLevel_u32 < (RBA_BSWSRV_CFG_OS_TASK_PRIO_LEVEL & 0xFFu))
            {
                rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CTR_VIOLATION_E);
            }

            #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
            {
                uint32 IntMaskRestore_u32;
                uint32 regIntState_u32;

                /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
                regIntState_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_ICR_MXCR_OFFSET);
                IntMaskRestore_u32 = regIntState_u32 & 0x80FFu;

                #ifdef __TASKING__
                __disable();
                #else
                asm volatile ("disable":::"memory");
                #endif

                /* save lower 16 bit which contains the interrupt state bits */
                CoreData_pst->LowPrioIntMaskRestore_u16 = (uint16)IntMaskRestore_u32;

                /* IntMaskRestore_u32 is 0 if scheduling has not yet been started by the OS */
                /* action is only required, if init has finished: if((CoreData_pst->stLowPrioInitFinished_u8 != 0u) || (IntMaskRestore_u32 != 0u)) */
                if(((uint32)CoreData_pst->stLowPrioInitFinished_u8 | IntMaskRestore_u32) != 0u) /* optimized check which saves a jump instruction */
                {
                    CoreData_pst->stLowPrioInitFinished_u8 = 0xFFu; /* use some non zero value already available in register */

                    /* abort, if priority level would be reduced or interrupts were disabled before (uses overflow!) */
                    /* MISRA RULE 21.1 VIOLATION: wraparound of unsigned value is intended */
                    if(LowPrioLevel_u32 < (IntMaskRestore_u32 - 0x8000u))
                    {
                        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CTR_VIOLATION_E);
                    }

                    RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_ICR_MXCR_OFFSET, ((regIntState_u32 & ~0xFFu) | LowPrioLevel_u32));
                    RBA_BSWSRV_IFX_ISYNC();
                }
            }
            #elif defined(RBA_BSWSRV_PRV_POWER_ARCH)
            {
                uint32 regIntState_u32;
                uint32 IntMaskRestore_u32;
                volatile uint32* regCpr_pvu32 = rba_BswSrv_GetCprAddress();

                asm volatile ("mfmsr %0":"=r" (regIntState_u32)::"memory");
                /* MR12 RULE 9.1 VIOLATION: regIntState_u32 is definitely set by assembler statement before */
                IntMaskRestore_u32 = (regIntState_u32 & 0x8000u) | *regCpr_pvu32; /* upper 26 bits of INTC.CPR registers are always 0 */

                /* IntMaskRestore_u32 is 63 if scheduling has not yet been started by the OS */
                /* action is only required, if init has finished: if((CoreData_pst->stLowPrioInitFinished_u8 != 0u) || (IntMaskRestore_u32 != 63u)) */
                if(((uint32)CoreData_pst->stLowPrioInitFinished_u8 | (IntMaskRestore_u32 ^ 63u)) != 0u) /* optimized check which saves a jump instruction */
                {
                    /* remember, if init has finished */
                    CoreData_pst->stLowPrioInitFinished_u8 = 63; /* use some non zero value already available in register */

                    /* abort, if priority level would be reduced or interrupts were disabled before (uses overflow!) */
                    if(LowPrioLevel_u32 < (IntMaskRestore_u32 - 0x8000u))
                    {
                        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CTR_VIOLATION_E);
                    }

                    /* Attention adding any memory access between "wrteei 0" and writing CPR or "wrteei 1" causes traps in some alignment cases! */
                    asm volatile ("wrteei 0":::"memory");
                    *regCpr_pvu32 = LowPrioLevel_u32;
                    *regCpr_pvu32 = LowPrioLevel_u32; /* write a second time as workaround for errata e6361 */
                    RBA_BSWSRV_JDP_MSYNC(); /* use MSYNC to flush also instruction pipeline before enabling interrupts */

                    /* reenable interrupts unconditionally. this is required for real priority ceiling. Code can never be reached if interrupts were disabled before */
                    asm volatile ("wrteei 1":::"memory");
                }

                /* save lower 16 bit which contains the interrupt state bits */
                CoreData_pst->LowPrioIntMaskRestore_u16 = (uint16)IntMaskRestore_u32;
            }
            #else
            #  error "CPU architecture is not supported"
            #endif

            #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
            CoreData_pst->LogLowPrio_st.adLastSuspend_u32 = rba_BswSrv_GetReturnAddress();
            if(CoreData_pst->stLogEnable_u32 > 0u)
            {
                /* interrupt was enabled before: remember interrupt suspend time */
                CoreData_pst->LogLowPrio_st.tiCurrIntSuspend_u32 = Mcu_Rb_GetSysTimePart(TIM0);
            }
            #endif
        }

        /* increment interrupt suspend level counter */
        CoreData_pst->ctLowPrioIntSuspLvl_u8 = (uint8)(ctSuspend_u32 + 1u);
    }
    else
    {
        /* Error: suspend of low priority interrupts is not allowed because all interrupts are suspended. This is a nesting violation */
        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_NESTING_VIOLATION_E);
    }
}

/*!
 ***************************************************************************************************
 * \brief Resume CPU interrupt status
 *
 * This function restores the state of the CPU interrupt system.
 *
 * \param[in]       void
 * \return          void
 ***************************************************************************************************
 */
void rba_BswSrv_PrvResumeLowPrioInt(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        rba_BswSrv_PrvResumeLowPrioIntInline(CoreData_pst, 1u);
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}

/*!
 ***************************************************************************************************
 * \brief Resume CPU interrupt status
 *
 * This function restores the state of the CPU interrupt system.
 *
 * \param[in]       rba_BswSrv_CoreData_tst* CoreData_pst
 * \param[in]       uint32 stCheck_u32 - This is typically a fix value which is evaluated at compile time.
 * \return          void
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_BswSrv_PrvResumeLowPrioIntInline(rba_BswSrv_CoreData_tst* CoreData_pst, uint32 stCheck_u32)
{
    if((stCheck_u32 == 0u) || (CoreData_pst->ctIntSuspLvl_u8 == 0u))
    {
        uint32 ctPrevLowPrioIntSuspLvl_u32 = CoreData_pst->ctLowPrioIntSuspLvl_u8;

        /* decrement interrupt suspend level counter as common action before conditional re-enabling interrupts */
        CoreData_pst->ctLowPrioIntSuspLvl_u8 = (uint8)(ctPrevLowPrioIntSuspLvl_u32 - 1u) ;

        if (ctPrevLowPrioIntSuspLvl_u32 == 1u)
        {
            #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
            CoreData_pst->LogLowPrio_st.adLastSuspend_u32 = 0;
            if((stCheck_u32 != 0u) && (CoreData_pst->stLogEnable_u32 > 0u))
            {
                uint32 tiInterruptSuspend_u32;

                /* measure current suspend time */
                tiInterruptSuspend_u32 = Mcu_Rb_GetSysTimePart(TIM0) - CoreData_pst->LogLowPrio_st.tiCurrIntSuspend_u32;

                /* check if current value is new maximum */
                if(tiInterruptSuspend_u32 > CoreData_pst->LogLowPrio_st.tiMaxIntSuspend_u32)
                {
                    uint32 adrReturn_u32 = rba_BswSrv_GetReturnAddress();

                    /* check, if calling function has to be ignored */
                    if (adrReturn_u32 != CoreData_pst->LogLowPrio_st.adMaxIntSuspendIgnore_u32)
                    {
                        /* store disable time */
                        CoreData_pst->LogLowPrio_st.tiMaxIntSuspend_u32 = tiInterruptSuspend_u32;
                        /* store return address of calling function for tracking purposes */
                        CoreData_pst->LogLowPrio_st.adMaxIntSuspend_u32 = adrReturn_u32;
                    }
                }
            }
            #endif

            /* resume interrupt enable mask+state */
            #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
            {
                /* restore interrupt bits */
                uint32 regIntState_u32;

                /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
                regIntState_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_ICR_MXCR_OFFSET);

                /* MR12 RULE 9.1 VIOLATION: regIntState_u32 is definitely set by assembler statement before */
                if((stCheck_u32 == 0u) || ((regIntState_u32 & 0xFFu) == (RBA_BSWSRV_CFG_LOW_PRIO_LEVEL & 0xFFu)))
                {
                    regIntState_u32 = (regIntState_u32 & ~0x80FFuL) |
                                      (CoreData_pst->LowPrioIntMaskRestore_u16 & 0x80FFu);
                    RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_ICR_MXCR_OFFSET, regIntState_u32);
                    RBA_BSWSRV_IFX_ISYNC();
                }
                else if(CoreData_pst->stLowPrioInitFinished_u8 != 0u)
                {
                    /* Interrupt priority was changed during lock. This is a critical error after init has finished. */
                    rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CORRUPTION);
                }
                else
                {
                    /* no action required */
                }
            }
            #elif defined(RBA_BSWSRV_PRV_POWER_ARCH)
            {
                uint32 regIntMaskRestore_u32  = CoreData_pst->LowPrioIntMaskRestore_u16;
                volatile uint32* regCpr_pvu32 = rba_BswSrv_GetCprAddress();

                if((stCheck_u32 == 0u) || (*regCpr_pvu32 == (RBA_BSWSRV_CFG_LOW_PRIO_LEVEL & 63u))) /* upper 26 bits of INTC.CPR registers are always 0 */
                {
                    asm volatile ("wrteei 0":::"memory");   /* disable interrupts */
                    *regCpr_pvu32 = regIntMaskRestore_u32 & 63u; /* despite of errata e6361 it is sufficient to write CPR once when decreasing priority */
                    RBA_BSWSRV_JDP_MSYNC(); /* use MSYNC to flush also instruction pipeline before enabling interrupts */
                    if ((regIntMaskRestore_u32 & 0x8000u) != 0u)
                    {
                        asm volatile ("wrteei 1":::"memory");   /* reenable interrupts */
                    }
                }
                else if(CoreData_pst->stLowPrioInitFinished_u8 != 0u)
                {
                    /* Interrupt priority was changed during lock. This is a critical error after init has finished. */
                    rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CORRUPTION);
                }
                else
                {
                    /* no action required */
                }
            }
            #else
            #  error "CPU architecture is not supported"
            #endif
        }
        else if((stCheck_u32 != 0u) && (ctPrevLowPrioIntSuspLvl_u32 == 0u))
        {
            /* Error: interrupt suspend counter underflow */
            rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CTR_VIOLATION_E);
        }
        else
        {
            /* no action required */
        }
    }
    else
    {
        /* Error: resume of low priority interrupts is not allowed because all interrupts are suspended */
        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_NESTING_VIOLATION_E);
    }
}

/* locks are only implemented, if more than one core is present */
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
/*
 *********************************************************************
 * rba_BswSrv_PrvGetLockLowPrio - Get low priority spinlock.
 *
 * Must not be called, if a nonest lock is already active for the
 * current core.
 *********************************************************************
 */
void rba_BswSrv_PrvGetLockLowPrio(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        /* nesting with a nonest lock, a common lock or suspended interrupts is not allowed. */
        /* As all of them suspend Interrupts, it is sufficient to check the interrupt suspend counter in rba_BswSrv_PrvSuspendLowPrioIntInline() */
        rba_BswSrv_GetLockLowPrioInternal(CoreData_pst, &rba_BswSrv_LockLowPrio_st);
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}

/*
 *********************************************************************
 * rba_BswSrv_PrvReleaseLockLowPrio - Release low priority spinlock.
 *
 *
 *********************************************************************
 */
void rba_BswSrv_PrvReleaseLockLowPrio(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        /* nesting with a nonest lock, a common lock or suspended interrupts is not allowed. */
        /* As all of them suspend Interrupts, it is sufficient to check the interrupt suspend counter in rba_BswSrv_PrvResumeLowPrioIntInline() */
        rba_BswSrv_ReleaseLockLowPrioInternal(CoreData_pst, &rba_BswSrv_LockLowPrio_st);
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}


/*
 *********************************************************************
 * GetLockInternal - Internal implementation of spinlock.
 *
 *
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_GetLockLowPrioInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                                    rba_BswSrv_Lock_to* Lock_pst)
#if !defined(RBA_BSWSRV_PRV_C_LOCK)
{
    /* loop until lock is available or already set */
    do
    {
        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
        uint32 ctLockWait_u32 = 0;
        #endif

        /* suspend interrupts unconditionally as this is the time critical path */
        rba_BswSrv_PrvSuspendLowPrioIntInline(CoreData_pst);
        {
            uint32 RequestedCoreLock_u32 = 0x81u + rba_BswSrv_GetPhysCore();
            uint32 CurrentCoreLock_u32;

            #if !defined(RBA_BSWSRV_PRV_SWAP_LOCK)
            /* Try to get lock for current core. Includes atomic read of Lock variable */
            CurrentCoreLock_u32 = rba_BswSrv_PrvTryToGetLock(&(Lock_pst->Prv_CoreLock_vu32), RequestedCoreLock_u32);

            /* lock was not yet set before */
            if (CurrentCoreLock_u32 == 0u)
            {
                /* nesting counter bits are cleared in RequestedCoreLock_u32 */

                #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
                /* read-modify-write of core specific data is possible at this point as low prio interrupts are disabled */
                CoreData_pst->LogLowPrio_st.ctLockUse_u16++;
                #endif
                #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
                /* read-modify-write of lock specific data is possible at this point as lock is already active */
                Lock_pst->Prv_adActivation_u32 = rba_BswSrv_GetReturnAddress();
                Lock_pst->Prv_ctLockUse_vu16++;
                if(ctLockWait_u32 > 0u) /* conditional write for better traceability */
                {
                    Lock_pst->Prv_ctLockWait_vu16 += (uint16)ctLockWait_u32;
                }
                #endif
                return; /* Lock is set */
            }
            #else
            /* get lock variable */
            CurrentCoreLock_u32 = Lock_pst->Prv_CoreLock_vu32;

            /* lock was not yet set before */
            if (CurrentCoreLock_u32 == 0u)
            {
                uint32 Swap_u32 = 1u;
                #ifdef __TASKING__
                __asm volatile("swap.w [%1]0,%0 " : "=d"(Swap_u32) : "a" (&(Lock_pst->Prv_SwapLock_vu32)), "0"(Swap_u32): "memory");
                #else
                asm volatile("  swap.w [%1]0,%0 " : "+d"(Swap_u32) : "na"(&(Lock_pst->Prv_SwapLock_vu32)) : "memory");
                #endif
                if (Swap_u32 == 0u)
                {
                    /* test and set of Prv_CoreLock_vu32 is protected by Prv_SwapLock_vu32 */
                    if(Lock_pst->Prv_CoreLock_vu32 == 0u)
                    {
                        Lock_pst->Prv_CoreLock_vu32 = RequestedCoreLock_u32; /* nesting counter is set to 0 */
                        Lock_pst->Prv_SwapLock_vu32 = 0;

                        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
                        /* read-modify-write of core specific data is possible at this point as low prio interrupts are disabled */
                        CoreData_pst->LogLowPrio_st.ctLockUse_u16++;
                        #endif
                        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
                        /* read-modify-write of lock specific data is possible at this point as lock is already active */
                        Lock_pst->Prv_adActivation_u32 = rba_BswSrv_GetReturnAddress();
                        Lock_pst->Prv_ctLockUse_vu16++;
                        if(ctLockWait_u32 > 0u) /* conditional write for better tracability */
                        {
                            Lock_pst->Prv_ctLockWait_vu16 += (uint16)ctLockWait_u32;
                        }
                        #endif
                        return; /* Lock is set */
                    }
                    Lock_pst->Prv_SwapLock_vu32 = 0; /* release Swap-lock as only the lock was busy */
                }
            }
            #endif
            /* Check if lock is already set for current core */
            else if ((CurrentCoreLock_u32 & 0xFFu) == RequestedCoreLock_u32)
            {
                /* Lock is already set for current core: update lock counter. */
                rba_BswSrv_PrvWriteLock(&(Lock_pst->Prv_CoreLock_vu32), CurrentCoreLock_u32 + 0x100u);

                #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
                Lock_pst->Prv_ctLockNest_vu16++;
                #endif
                return; /* Lock is set */
            }
            /* Check range of Core number to exclude memory corruption. */
            else if ((CurrentCoreLock_u32 & 0x7Fu) > RBA_BSWSRV_MAX_PHYS_CORE)
            {
                /* Error: getting spinlock is not possible, as lock is active for invalid lock id! */
                rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_CTR_VIOLATION_E);
            }
            else
            {
                /* no action required as lock is hold by other core */
            }

            #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
            /* read-modify-write of core specific data is possible at this point as low prio interrupts are disabled */
            CoreData_pst->LogLowPrio_st.ctLockWait_u16++;
            #endif
        }
        #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
        rba_BswSrv_PrvResumeLowPrioInt(); /* for IFX (due to CSA) a function call is better here. Additional checks are not relevant.*/
        #else
        rba_BswSrv_PrvResumeLowPrioIntInline(CoreData_pst, 0u); /* no checks are required, as interrupts were suspended before in the same function */
        #endif
        /* Todo: check if wait() is necessary to reduce bus load */
        /* Todo: abort on timeout */
        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
        ctLockWait_u32++;
        #endif
    } while(TRUE);
}
/* else: !defined(RBA_BSWSRV_PRV_C_LOCK) */
#else
{
    uint32 PhysCore_u32 = rba_BswSrv_GetPhysCore(); /* 0..3 */
    volatile uint8* LockCurrentCore_pvu8 = ((volatile uint8*)&(Lock_pst->Prv_Lock_vu32)) + PhysCore_u32;
    uint32 LockMask_u32 = 0;
    uint32 LockCurrentCore_u32;

    /* set mask according to core number */
    *(((uint8*)&LockMask_u32) + PhysCore_u32) = 1;

    LockCurrentCore_u32 = *LockCurrentCore_pvu8;
    if (LockCurrentCore_u32 > 1u)
    {
        /* it can be safely assumed, that interrupts are locked, if own lock already has been set */
        LockCurrentCore_u32++;
        *LockCurrentCore_pvu8 = (uint8)LockCurrentCore_u32; /* increment nesting counter  */
    }
    else
    {
        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
        uint32 ctLockWait_u32 = 0;
        #endif

        /* Outer loop to wait for lock release */
        do
        {
            rba_BswSrv_PrvSuspendLowPrioIntInline(CoreData_pst);

            /* Check, if no core has set the lock */
            if(Lock_pst->Prv_Lock_vu32 == 0u)
            {
                uint32 LockLocal_u32;

                /* Request "pre-lock" for current core */
                *LockCurrentCore_pvu8 = 1;
                /* Inner loop is only used to solve concurrent requests for "pre-lock". */
                /* On concurrent requests the "pre-lock" is released again by the lower priority cores */
                /* The "pre-lock" must only be active if interrupts are suspended. */
                /* Therefore this loop is logically only repeated a very limited amount of time. */
                do
                {
                    RBA_BSWSRV_DATA_SYNC();
                    LockLocal_u32 = Lock_pst->Prv_Lock_vu32; /* atomic read of lock states for all cores */

                    /* Check, if only the current core has set the lock. */
                    /* It is checked for Lock=1 because lock for this core definitely was 0 before. */
                    if(LockLocal_u32 == LockMask_u32)
                    {
                        /* Set final lock for current core. */
                        *LockCurrentCore_pvu8 = 2;
                        RBA_BSWSRV_DATA_SYNC(); /* force write of CPU buffer */
                        LockCurrentCore_u32 = *LockCurrentCore_pvu8; /* force write into memory */

                        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
                        /* read-modify-write of core specific data is possible at this point as low prio interrupts are disabled */
                        CoreData_pst->LogLowPrio_st.ctLockUse_u16++;
                        #endif
                        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
                        /* read-modify-write of lock specific data is possible at this point as lock is already active */
                        Lock_pst->Prv_adActivation_u32 = rba_BswSrv_GetReturnAddress();
                        Lock_pst->Prv_ctLockUse_vu16++;
                        if(ctLockWait_u32 > 0u) /* conditional write for better tracability */
                        {
                            Lock_pst->Prv_ctLockWait_vu16 += (uint16)ctLockWait_u32;
                        }
                        #endif
                        return; /* Lock is set */
                    }
                } while (((LockLocal_u32 & 0xFEFEFEFEu) == 0u) && (LockLocal_u32 < (2u * LockMask_u32)));
                /* Stay in loop if no final lock is set and there is no higher priority lock */
                /* Little Endian: higher core-id has higher priority. */
                /* Big Endian: lower core-id has higher priority. */

                *LockCurrentCore_pvu8 = 0; /* Release "pre-lock" for current core */
                RBA_BSWSRV_DATA_SYNC(); /* force write of CPU buffer */
                LockCurrentCore_u32 = *LockCurrentCore_pvu8; /* force write into memory */
            }

            #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
            /* read-modify-write of core specific data is possible at this point as low prio interrupts are disabled */
            CoreData_pst->LogLowPrio_st.ctLockWait_u16++;
            #endif

            #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
            rba_BswSrv_PrvResumeLowPrioInt(); /* for IFX (due to CSA) a function call is better here. Additional checks are not relevant.*/
            #else
            rba_BswSrv_PrvResumeLowPrioIntInline(CoreData_pst, 0u); /* no checks are required, as interrupts were suspended before in the same function */
            #endif
            /* Todo: check if wait() is necessary to reduce bus load */
            #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
            ctLockWait_u32++;
            #endif
        } while(TRUE);
    }
    return;
}
/* end else: !defined(RBA_BSWSRV_PRV_C_LOCK) */
#endif

/*
 *********************************************************************
 * ReleaseLockInternal - Internal implementation of spinlock.
 *
 * use inline function to keep information about caller
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_ReleaseLockLowPrioInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                                        rba_BswSrv_Lock_to* Lock_pst)
#if !defined(RBA_BSWSRV_PRV_C_LOCK)
{
    uint32 PhysCore_u32        = rba_BswSrv_GetPhysCore();
    uint32 CurrentCoreLock_u32 = Lock_pst->Prv_CoreLock_vu32;

    if((CurrentCoreLock_u32 & 0xFFu) == (PhysCore_u32 + 0x81u))
    {
        /* lock is active for current core */

        if ((CurrentCoreLock_u32 >> 8u) == 0u)  /* only compare nesting counter */
        {
            /* lock isn't nested */
            #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
            Lock_pst->Prv_adActivation_u32 = 0u;
            #endif

            /* lock variable: release lock */
            CurrentCoreLock_u32 = 0u;
        }
        else
        {
            /* lock variable: lock is still active as it was activated several times */
            CurrentCoreLock_u32 -= 0x100u;
        }
        /* write lock variable */
        rba_BswSrv_PrvWriteLock(&(Lock_pst->Prv_CoreLock_vu32), CurrentCoreLock_u32);

        /* use inline function to keep information about calling function */
        rba_BswSrv_PrvResumeLowPrioIntInline(CoreData_pst, 1u);
    }
    else
    {
        /* Error: release of lock is not possible, as lock is not active for current core */
        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_CTR_VIOLATION_E);
    }
}
/* else: #if !defined(RBA_BSWSRV_PRV_C_LOCK) */
#else
{
    uint32 PhysCore_u32 = rba_BswSrv_GetPhysCore(); /* 0..3 */
    volatile uint8* LockCurrentCore_pvu8 = ((volatile uint8*)&(Lock_pst->Prv_Lock_vu32)) + PhysCore_u32;
    uint32 LockCurrentCore_u32 = *LockCurrentCore_pvu8;

    if(LockCurrentCore_u32 == 2u)
    {
        /* release lock */
        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
        Lock_pst->Prv_adActivation_u32 = 0u;
        #endif
        *LockCurrentCore_pvu8 = 0;
        RBA_BSWSRV_DATA_SYNC(); /* force write of CPU buffer */
        LockCurrentCore_u32 = *LockCurrentCore_pvu8; /* force write into memory */

        /* use inline function to keep information about calling function */
        rba_BswSrv_PrvResumeLowPrioIntInline(CoreData_pst, 1u);
    }
    else if(LockCurrentCore_u32 > 2u)
    {
        /* lock is still active as it was activated several times */
        LockCurrentCore_u32 -= 1;
        *LockCurrentCore_pvu8 = (uint8)LockCurrentCore_u32;
    }
    else
    {
        /* release of lock is not possible, as lock is not active for current core */
        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_CTR_VIOLATION_E);
    }
}
/* end else: #if !defined(RBA_BSWSRV_PRV_C_LOCK) */
#endif

/* locks are only implemented, if there is more than one core */
/* end: #if (RBA_BSWSRV_NUM_USED_CORE > 1) */
#endif

#define RBA_BSWSRV_STOP_SEC_CODE
#include "rba_BswSrv_MemMap.h"

/* end #if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) && !defined(RBA_BSWSRV_CFG_HSM_CORE) */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
