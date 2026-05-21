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
 * Spinlock implementation for Systems with up to 4 cores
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
 *      keep this file in sync with rba_BswSrv_LockLowPrio.c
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


/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/* locks are only implemented, if more than one core is present */
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
#  define RBA_BSWSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
rba_BswSrv_Lock_to rba_BswSrv_LockCommon_st;
#  define RBA_BSWSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
#endif

#ifdef RBA_MEMLAY_DATA_RAM_ALL
/* use CPU instanced memory instead of array */
/* IFX supports lokal RAM adressing in hardware. For JDP it is emulated with small adressing */
#  define RBA_BSWSRV_START_SEC_RAMALL_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
rba_BswSrv_CoreData_tst rba_BswSrv_LocalCoreData_st;
#  define RBA_BSWSRV_STOP_SEC_RAMALL_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"

/* just to be able to read/modify the data by debugger */
#  define RBA_BSWSRV_START_SEC_CONST_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
rba_BswSrv_CoreData_tst* const rba_BswSrv_CoreData_capst[RBA_BSWSRV_NUM_CORE_DATA] =
{
    /* MISRA RULE 11.3 VIOLATION: cast is required by function */
    (rba_BswSrv_CoreData_tst*)((((uint32)&rba_BswSrv_LocalCoreData_st) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM0_START),
#  ifdef RBA_MEMLAY_RAM1_START
    (rba_BswSrv_CoreData_tst*)((((uint32)&rba_BswSrv_LocalCoreData_st) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM1_START),
#  endif
#  ifdef RBA_MEMLAY_RAM2_START
    (rba_BswSrv_CoreData_tst*)((((uint32)&rba_BswSrv_LocalCoreData_st) - RBA_MEMLAY_DATA_RAM_ALL) + RBA_MEMLAY_RAM2_START),
#  endif
};
#  define RBA_BSWSRV_STOP_SEC_CONST_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
#else
/* without CPU instanced memory at the same address */
#  define RBA_BSWSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
rba_BswSrv_CoreData_tst rba_BswSrv_CoreData_ast[RBA_BSWSRV_NUM_CORE_DATA];
#  define RBA_BSWSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
#endif

/* Measurement values of violations stored in ENVRAM */
#define RBA_BSWSRV_START_SEC_ENVRAM_32
#include "rba_BswSrv_MemMap.h"
uint32 rba_BswSrv_adIntSuspCtrViolation;
uint32 rba_BswSrv_adIntSuspCorruption;
uint32 rba_BswSrv_adLockNestingViolation;
uint32 rba_BswSrv_adLockCounterViolation;
#define RBA_BSWSRV_STOP_SEC_ENVRAM_32
#include "rba_BswSrv_MemMap.h"

/*
 *********************************************************************
 * Function prototypes
 *********************************************************************
 */
/* locks are only implemented, if more than one core is present */
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
LOCAL_INLINE void rba_BswSrv_GetLockInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                             rba_BswSrv_Lock_to* Lock_pst,
                                             rba_BswSrv_Lock_to* volatile * CoreActiveLock_pvpst);
LOCAL_INLINE void rba_BswSrv_ReleaseLockInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                                 rba_BswSrv_Lock_to* Lock_pst,
                                                 rba_BswSrv_Lock_to* volatile * CoreActiveLock_pvpst);
#endif

LOCAL_INLINE void rba_BswSrv_PrvSuspendCoreLocalIntInline(rba_BswSrv_CoreData_tst* CoreData_pst);
LOCAL_INLINE void rba_BswSrv_PrvResumeCoreLocalIntInline(rba_BswSrv_CoreData_tst* CoreData_pst, uint32 stCheck_u32);


/*
 *********************************************************************
 * Functions
 *********************************************************************
 */

#define RBA_BSWSRV_START_SEC_CODE_FAST
#include "rba_BswSrv_MemMap.h"
/*
 *********************************************************************
 * rba_BswSrv_PrvTryToGetSimpleLock - Try to get a SimpleLock without interrupt suspend.
 *********************************************************************
 */
#if !defined(RBA_BSWSRV_PRV_C_LOCK)
uint8_least rba_BswSrv_PrvTryToGetSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst)
{
    /* add RBA_BSWSRV_MAX_PHYS_CORE to Core number to distinguish between NoNestLock and SimpleLock */
    uint32 RequestedCoreLock_u32 = (0x81u + RBA_BSWSRV_MAX_PHYS_CORE) + rba_BswSrv_GetPhysCore();
    uint32 Lock_u32;

    #if defined(RBA_BSWSRV_PRV_SWAP_LOCK)
    uint32 Swap_u32 = 1u;

    #ifdef __TASKING__
    __asm volatile("swap.w [%1]0,%0 " : "=d"(Swap_u32) : "a" (&(Lock_pst->Prv_SwapLock_vu32)), "0"(Swap_u32) : "memory");
    #else
    asm volatile("  swap.w [%1]0,%0 " : "+d"(Swap_u32) : "na"(&(Lock_pst->Prv_SwapLock_vu32)) : "memory");
    #endif

    if (Swap_u32 == 0u)
    {
        /* test and set of Prv_CoreLock_vu32 is protected by Prv_SwapLock_vu32 */
        Lock_u32 = Lock_pst->Prv_CoreLock_vu32;
        if(Lock_u32 == 0u)
        {
            Lock_pst->Prv_CoreLock_vu32 = RequestedCoreLock_u32;
        }
        Lock_pst->Prv_SwapLock_vu32 = 0; /* release Swap-lock  */
    }
    else
    {
        Lock_u32 = 0x80; /* lock was not available */
    }
    #else
    /* Atomic set word if zero */
    rba_BswSrv_CheckAtomicAddressInline(&(Lock_pst->Prv_CoreLock_vu32)); /* check address range of atomic access */
    Lock_u32 = rba_BswSrv_PrvTryToGetLock(&(Lock_pst->Prv_CoreLock_vu32), RequestedCoreLock_u32);
    #endif

    if(Lock_u32 == 0u)
    {
        /* lock was received */
        return 1;
    }

    /* Check range of Core number to exclude parallel use by non-SimpleLock. */
    if (((Lock_u32 - (0x81u + RBA_BSWSRV_MAX_PHYS_CORE)) >= RBA_BSWSRV_MAX_PHYS_CORE) && (Lock_u32 != 0x80u))
    {
        /* Error: getting spinlock is not possible, as lock is active for a non-SimpleLock! */
        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_CTR_VIOLATION_E);
    }

    /* lock was not received */
    return 0;
}
/* else: no useful implementation possible */
/* end: #if !defined(RBA_BSWSRV_PRV_C_LOCK) */
#endif

/*
 *********************************************************************
 * rba_BswSrv_PrvReleaseSimpleLock - release a SimpleLock without interrupt suspend.
 *********************************************************************
 */
#if !defined(RBA_BSWSRV_PRV_C_LOCK)
void rba_BswSrv_PrvReleaseSimpleLock(rba_BswSrv_SimpleLock_to* Lock_pst)
{
    /* add RBA_BSWSRV_MAX_PHYS_CORE to Core number to distinguish between NoNestLock and SimpleLock */
    uint32 RequestedCoreLock_u32 = (0x81u + RBA_BSWSRV_MAX_PHYS_CORE) + rba_BswSrv_GetPhysCore();

    if(Lock_pst->Prv_CoreLock_vu32 == RequestedCoreLock_u32)
    {
        /* release lock */
        rba_BswSrv_PrvWriteLock(&(Lock_pst->Prv_CoreLock_vu32), 0u);
    }
    else
    {
        /* Error: release of lock is not possible, as lock is not active for current core */
        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_CTR_VIOLATION_E);
    }
}
/* else: no useful implementation possible */
/* end: #if !defined(RBA_BSWSRV_PRV_C_LOCK) */
#endif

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
void rba_BswSrv_PrvSuspendCoreLocalInt(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        rba_BswSrv_PrvSuspendCoreLocalIntInline(CoreData_pst);
        CoreData_pst->Log_st.ctIntSuspend_u16++;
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
LOCAL_INLINE void rba_BswSrv_PrvSuspendCoreLocalIntInline(rba_BswSrv_CoreData_tst* CoreData_pst)
{
    /* read and set interrupt disable state  */
    uint32 ctSuspend_u32 = CoreData_pst->ctIntSuspLvl_u8;
    if (ctSuspend_u32 == 0u)
    {
        uint32 regIntState_u32;
        #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
        {
            /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
            regIntState_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_ICR_MXCR_OFFSET);

            #ifdef __TASKING__
            __disable();
            #else
            asm volatile ("disable":::"memory");
            #endif

            /* save lower 16 bit which contain the interrupt state bits */
            CoreData_pst->IntMaskRestore_u16 = (uint16)regIntState_u32;
            RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_ICR_MXCR_OFFSET, (regIntState_u32 | 0xFFu));
            RBA_BSWSRV_IFX_ISYNC();
        }
        #elif defined(RBA_BSWSRV_PRV_POWER_ARCH)
        #  ifdef RBA_BSWSRV_CFG_USE_CPR_SUSPEND
        {
            volatile uint32* regCpr_pvu32 = rba_BswSrv_GetCprAddress();

            asm volatile ("mfmsr %0":"=r" (regIntState_u32)::"memory");
            /* MISRA RULE 9.1 VIOLATION: regIntState_u32 is definitely set by assembler statement before */
            regIntState_u32 = (regIntState_u32 & 0x8000u) | (*regCpr_pvu32); /* upper 26 bits of INTC.CPR registers are always 0 */

            /* Attention adding any memory access between "wrteei 0" and writing CPR or "wrteei 1"
               causes traps in some alignment cases! */
            asm volatile ("wrteei 0":::"memory");
            *regCpr_pvu32 = 63u;
            *regCpr_pvu32 = 63u; /* write a second time as workaround for errata e6361 */
            RBA_BSWSRV_JDP_MBAR();

            // don't reenable interrupts, as this only required for real priority ceiling
            //if ((regIntState_u32 & 0x8000u) != 0u)
            //{
            //    asm volatile ("wrteei 1":::"memory");   /* reenable interrupts */
            //    RBA_BSWSRV_JDP_ISYNC();
            //}

            /* save lower 16 bit which contains the interrupt state bits */
            CoreData_pst->IntMaskRestore_u16 = (uint16)regIntState_u32;
        }
        #  else
        {
            asm volatile ("mfmsr %0":"=r" (regIntState_u32)::"memory");
            asm volatile ("wrteei 0":::"memory");

            /* save lower 16 bit which contain the interrupt state bit. Masking is done at read time */
            /* MR12 RULE 9.1 VIOLATION: regIntState_u32 is definitely set by assembler statement before */
            CoreData_pst->IntMaskRestore_u16 = (uint16)regIntState_u32;
        }
        #  endif
        #else
        #  error "CPU architecture is not supported"
        #endif

        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
        CoreData_pst->Log_st.adLastSuspend_u32 = rba_BswSrv_GetReturnAddress();
        if(CoreData_pst->stLogEnable_u32 > 0u)
        {
            /* interrupt was enabled before: remember interrupt suspend time */
            CoreData_pst->Log_st.tiCurrIntSuspend_u32 = Mcu_Rb_GetSysTimePart(TIM0);
        }
        #endif
    }

    /* increment interrupt suspend level counter */
    CoreData_pst->ctIntSuspLvl_u8 = (uint8)(ctSuspend_u32 + 1u);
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
void rba_BswSrv_PrvResumeCoreLocalInt(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        rba_BswSrv_PrvResumeCoreLocalIntInline(CoreData_pst, 1u);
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
LOCAL_INLINE void rba_BswSrv_PrvResumeCoreLocalIntInline(rba_BswSrv_CoreData_tst* CoreData_pst, uint32 stCheck_u32)
{
    uint32 ctPrevIntSuspLvl_u32 = CoreData_pst->ctIntSuspLvl_u8;

    /* decrement interrupt suspend level counter as common action before conditional re-enabling interrupts */
    CoreData_pst->ctIntSuspLvl_u8 = (uint8)(ctPrevIntSuspLvl_u32 - 1u);

    if (ctPrevIntSuspLvl_u32 == 1u)
    {
        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
        CoreData_pst->Log_st.adLastSuspend_u32 = 0;
        if((stCheck_u32 != 0u) && (CoreData_pst->stLogEnable_u32 > 0u))
        {
            uint32 tiInterruptSuspend_u32;

            /* measure current suspend time */
            tiInterruptSuspend_u32 = Mcu_Rb_GetSysTimePart(TIM0) - CoreData_pst->Log_st.tiCurrIntSuspend_u32;

            /* check if current value is new maximum */
            if(tiInterruptSuspend_u32 > CoreData_pst->Log_st.tiMaxIntSuspend_u32)
            {
                uint32 adrReturn_u32 = rba_BswSrv_GetReturnAddress();

                /* check, if calling function has to be ignored */
                if (adrReturn_u32 != CoreData_pst->Log_st.adMaxIntSuspendIgnore_u32)
                {
                    /* store disable time */
                    CoreData_pst->Log_st.tiMaxIntSuspend_u32 = tiInterruptSuspend_u32;
                    /* store return address of calling function for tracking purposes */
                    CoreData_pst->Log_st.adMaxIntSuspend_u32 = adrReturn_u32;
                }
            }
        }
        #endif

        /* resume interrupt enable mask+state */
        #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
        {
            uint32 regIntState_u32;
            /* restore interrupt bits */
            /* MR12 RULE 1.2,9.1 VIOLATION: statement expression is required by function */
            regIntState_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_ICR_MXCR_OFFSET);

            /* MR12 RULE 9.1 VIOLATION: regIntState_u32 is definitely set by assembler statement before */
            if((stCheck_u32 == 0u) || ((regIntState_u32 & 0xFFu) == 0xFFu))
            {
                regIntState_u32 = (regIntState_u32 & ~0x80FFuL) |
                                  (CoreData_pst->IntMaskRestore_u16 & 0x80FFu);
                RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_ICR_MXCR_OFFSET, regIntState_u32);
                RBA_BSWSRV_IFX_ISYNC();
            }
            else
            {
                /* Interrupt priority was changed during lock. This is a critical error. */
                rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CORRUPTION);
            }
        }
        #elif defined(RBA_BSWSRV_PRV_POWER_ARCH)
        {
            uint32 regIntMaskRestore_u32 = CoreData_pst->IntMaskRestore_u16;

            #ifdef RBA_BSWSRV_CFG_USE_CPR_SUSPEND
            {
                volatile uint32* regCpr_pvu32 = rba_BswSrv_GetCprAddress();

                asm volatile ("wrteei 0":::"memory");   /* disable interrupts */
                /* previous value of CPR register is not checked, as this would consume to much runtime  */
                *regCpr_pvu32 = regIntMaskRestore_u32 & 63u; /* despite of errata e6361 it is sufficient to write CPR once when decreasing priority */
                RBA_BSWSRV_JDP_MBAR();
            }
            #else
            if(stCheck_u32 != 0u)
            {
                /* Check that interrupts are still disabled */
                uint32 regIntState_u32;
                asm volatile ("mfmsr %0":"=r" (regIntState_u32)::"memory");
                /* MR12 RULE 9.1 VIOLATION: regIntState_u32 is definitely set by assembler statement before */
                if ((regIntState_u32 & 0x8000u) != 0u)
                {
                    /* Error: Some external code has corrupted the interrupt enable flag */
                    rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CORRUPTION);
                }
            }
            #endif

            if ((regIntMaskRestore_u32 & 0x8000u) != 0u)
            {
                asm volatile ("wrteei 1":::"memory");   /* reenable interrupts */
            }
        }
        #else
        #  error "CPU architecture is not supported"
        #endif
    }
    else if((stCheck_u32 != 0u) && (ctPrevIntSuspLvl_u32 == 0u))
    {
        /* Error: interrupt suspend counter underflow */
        rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CTR_VIOLATION_E);
    }
    else
    {
        /* no action required */
    }
}


/* locks are only implemented, if more than one core is present */
#if (RBA_BSWSRV_NUM_USED_CORE > 1)
/*
 *********************************************************************
 * GetLockCommon - Get common spinlock.
 *
 * Must not be called, if a nonest lock is already active for the
 * current core.
 *********************************************************************
 */
void rba_BswSrv_PrvGetLockCommon(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        /* nesting with a nonest lock is not allowed */
        if(CoreData_pst->ActiveNonestLock_vpst == NULL_PTR)
        {
            rba_BswSrv_GetLockInternal(CoreData_pst, &rba_BswSrv_LockCommon_st, NULL_PTR);
        }
        else
        {
            /* Error: getting common lock is not allowed because a nonest lock is active */
            rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_NESTING_VIOLATION_E);
        }
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}

/*
 *********************************************************************
 * ReleaseLockCommon - Release common spinlock.
 *
 *
 *********************************************************************
 */
void rba_BswSrv_PrvReleaseLockCommon(void)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        /* nesting with a nonest lock is not allowed */
        if(CoreData_pst->ActiveNonestLock_vpst == NULL_PTR)
        {
            rba_BswSrv_ReleaseLockInternal(CoreData_pst, &rba_BswSrv_LockCommon_st, NULL_PTR);
        }
        else
        {
            /* Error: release of common lock is not allowed because a nonest lock is active */
            rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_NESTING_VIOLATION_E);
        }
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}
/* locks are only implemented, if there is more than one core */
/* end: #if (RBA_BSWSRV_NUM_USED_CORE > 1) */
#endif

#define RBA_BSWSRV_STOP_SEC_CODE_FAST
#include "rba_BswSrv_MemMap.h"

/* locks are only implemented, if more than one core is present */
#if (RBA_BSWSRV_NUM_USED_CORE > 1)

#define RBA_BSWSRV_START_SEC_CODE_NONEST
#include "rba_BswSrv_MemMap.h"
/*
 *********************************************************************
 * GetLockNonest - Get "nonest" spinlock.
 *
 * Must not be called, if a another "nonest" lock is already active for
 * the current core.
 *********************************************************************
 */
void rba_BswSrv_PrvGetLockNonest(rba_BswSrv_Lock_to* Lock_pst)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif
        rba_BswSrv_Lock_to* ActiveNonestLock_pst = CoreData_pst->ActiveNonestLock_vpst;

        /* only nesting with the common lock and the same lock is allowed */
        if((ActiveNonestLock_pst == Lock_pst) ||
           (ActiveNonestLock_pst == NULL_PTR))
        {
            rba_BswSrv_GetLockInternal(CoreData_pst, Lock_pst, &(CoreData_pst->ActiveNonestLock_vpst));
        }
        else
        {
            /* Error: getting nonest lock is not allowed because a different nonest lock is already active */
            rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_NESTING_VIOLATION_E);
        }
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}

/*
 *********************************************************************
 * ReleaseLockNonest - Release "nonest" spinlock.
 *
 *
 *********************************************************************
 */
void rba_BswSrv_PrvReleaseLockNonest(rba_BswSrv_Lock_to* Lock_pst)
{
    RBA_BSWSRV_PRV_SUPERVISOR_MODE();
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_LocalCoreData_st;
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[rba_BswSrv_GetPhysCore()];
        #endif

        /* current lock to be released must match the active nonest lock */
        if(CoreData_pst->ActiveNonestLock_vpst == Lock_pst)
        {
            rba_BswSrv_ReleaseLockInternal(CoreData_pst, Lock_pst, &(CoreData_pst->ActiveNonestLock_vpst));
        }
        else
        {
            /* Error: release of nonest lock is not allowed because a different nonest lock is already active */
            rba_BswSrv_JumpResetRequest((uint32)RBA_RESET_RBA_BSWSRV_LOCK_NESTING_VIOLATION_E);
        }
    }
    RBA_BSWSRV_PRV_RESTORE_MODE();
}
#define RBA_BSWSRV_STOP_SEC_CODE_NONEST
#include "rba_BswSrv_MemMap.h"

/*
 *********************************************************************
 * GetLockInternal - Internal implementation of spinlock.
 *
 *
 *********************************************************************
 */
LOCAL_INLINE void rba_BswSrv_GetLockInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                             rba_BswSrv_Lock_to* Lock_pst,
                                             rba_BswSrv_Lock_to* volatile * CoreActiveLock_pvpst)
#if !defined(RBA_BSWSRV_PRV_C_LOCK)
{
    /* loop until lock is available or already set */
    do
    {
        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
        uint32 ctLockWait_u32 = 0;
        #endif

        /* suspend interrupts unconditionally as this is the time critical path */
        rba_BswSrv_PrvSuspendCoreLocalIntInline(CoreData_pst);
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

                /* check is removed by compiler, as result is known at compile time of inlined code */
                if(CoreActiveLock_pvpst != NULL_PTR)
                {
                    /* Remember lock to be able to detect nesting violations */
                    *CoreActiveLock_pvpst = Lock_pst;
                }

                #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
                /* read-modify-write of core specific data is possible at this point as interrupts are disabled */
                CoreData_pst->Log_st.ctLockUse_u16++;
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
                __asm volatile("swap.w [%1]0,%0 " : "=d"(Swap_u32) : "a" (&(Lock_pst->Prv_SwapLock_vu32)), "0"(Swap_u32) : "memory");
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

                        /* check is removed by compiler, as result is known at compile time of inlined code */
                        if(CoreActiveLock_pvpst != NULL_PTR)
                        {
                            /* Remember lock to be able to detect nesting violations */
                            *CoreActiveLock_pvpst = Lock_pst;
                        }

                        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
                        /* read-modify-write of core specific data is possible at this point as interrupts are disabled */
                        CoreData_pst->Log_st.ctLockUse_u16++;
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
            /* read-modify-write of core specific data is possible at this point as interrupts are disabled */
            CoreData_pst->Log_st.ctLockWait_u16++;
            #endif
        }
        #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
        rba_BswSrv_PrvResumeCoreLocalInt(); /* for IFX (due to CSA) a function call is better here. Additional checks are not relevant.*/
        #else
        rba_BswSrv_PrvResumeCoreLocalIntInline(CoreData_pst, 0u); /* no checks are required, as interrupts were suspended before in the same function */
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
    if (LockCurrentCore_u32 > 1)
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
            rba_BswSrv_PrvSuspendCoreLocalIntInline(CoreData_pst);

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
                        /* check is removed by compiler, as result is known at compile time of inlined code */
                        if(CoreActiveLock_pvpst != NULL_PTR)
                        {
                            /* Remember lock to be able to detect nesting violations */
                            *CoreActiveLock_pvpst = Lock_pst;
                        }
                        /* Set final lock for current core. */
                        *LockCurrentCore_pvu8 = 2;
                        RBA_BSWSRV_DATA_SYNC(); /* force write of CPU buffer */
                        LockCurrentCore_u32 = *LockCurrentCore_pvu8; /* force write into memory */

                        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
                        /* read-modify-write of core specific data is possible at this point as interrupts are disabled */
                        CoreData_pst->Log_st.ctLockUse_u16++;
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
            /* read-modify-write of core specific data is possible at this point as interrupts are disabled */
            CoreData_pst->Log_st.ctLockWait_u16++;
            #endif

            #if defined(RBA_BSWSRV_PRV_IFX_ARCH)
            rba_BswSrv_PrvResumeCoreLocalInt(); /* for IFX (due to CSA) a function call is better here. Additional checks are not relevant.*/
            #else
            rba_BswSrv_PrvResumeCoreLocalIntInline(CoreData_pst, 0u); /* no checks are required, as interrupts were suspended before in the same function */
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
LOCAL_INLINE void rba_BswSrv_ReleaseLockInternal(rba_BswSrv_CoreData_tst* CoreData_pst,
                                                 rba_BswSrv_Lock_to* Lock_pst,
                                                 rba_BswSrv_Lock_to* volatile * CoreActiveLock_pvpst)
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

            /* check is removed by compiler, as result is known at compile time of inlined code */
            if(CoreActiveLock_pvpst != NULL_PTR)
            {
                /* remember lock release to be able to detect nesting violations */
                *CoreActiveLock_pvpst = NULL_PTR;
            }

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
        rba_BswSrv_PrvResumeCoreLocalIntInline(CoreData_pst, 1u);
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

    if(LockCurrentCore_u32 == 2)
    {
        /* release lock */
        #if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
        Lock_pst->Prv_adActivation_u32 = 0u;
        #endif
        *LockCurrentCore_pvu8 = 0;
        RBA_BSWSRV_DATA_SYNC(); /* force write of CPU buffer */
        LockCurrentCore_u32 = *LockCurrentCore_pvu8; /* force write into memory */

        /* check is removed by compiler, as result is known at compile time of inlined code */
        if(CoreActiveLock_pvpst != NULL_PTR)
        {
            /* remember lock release to be able to detect nesting violations */
            /* This can be savely done late as interrupts are suspended and storage is core local */
            *CoreActiveLock_pvpst = NULL_PTR;
        }

        /* use inline function to keep information about calling function */
        rba_BswSrv_PrvResumeCoreLocalIntInline(CoreData_pst, 1u);
    }
    else if(LockCurrentCore_u32 > 2)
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
