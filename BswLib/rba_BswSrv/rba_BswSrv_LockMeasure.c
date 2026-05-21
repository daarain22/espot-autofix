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
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "rba_BswSrv.h"
#if(RBA_BSWSRV_CFG_KNOWN_MACHINE_FAM) && !defined(RBA_BSWSRV_CFG_HSM_CORE)
#include "Mcu.h"
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
#include RBA_REG_INTC_H
#endif
#include "rba_MemLay.h"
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

#if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
/* Measurement values for counting of lock and interrupt suspend actions for each core */
#  define RBA_BSWSRV_START_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
uint16 rba_BswSrv_ctIntSuspend10ms[RBA_BSWSRV_NUM_CORE_DATA];
uint16 rba_BswSrv_ctLowPrioIntSuspend10ms[RBA_BSWSRV_NUM_CORE_DATA];
#  if (RBA_BSWSRV_NUM_USED_CORE > 1)
uint16 rba_BswSrv_ctLockUse10ms[RBA_BSWSRV_NUM_CORE_DATA];
uint16 rba_BswSrv_ctLowPrioLockUse10ms[RBA_BSWSRV_NUM_CORE_DATA];
uint16 rba_BswSrv_ctLockWait10ms[RBA_BSWSRV_NUM_CORE_DATA];
uint16 rba_BswSrv_ctLowPrioLockWait10ms[RBA_BSWSRV_NUM_CORE_DATA];
#  endif
#  define RBA_BSWSRV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#  include "rba_BswSrv_MemMap.h"
#endif

/* Measurement values for counting common lock */
#if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
#  define RBA_BSWSRV_START_SEC_VAR_CLEARED_32
#  include "rba_BswSrv_MemMap.h"
uint32 rba_BswSrv_ctUseLockCommon;       /* lock use counter */
uint32 rba_BswSrv_ctWaitLockCommon;      /* lock wait counter */
uint32 rba_BswSrv_ctSelfNestLockCommon;  /* lock self nesting counter */
#  define RBA_BSWSRV_STOP_SEC_VAR_CLEARED_32
#  include "rba_BswSrv_MemMap.h"
#endif

/*
 *********************************************************************
 * Functions
 *********************************************************************
 */

#define RBA_BSWSRV_START_SEC_CODE
#include "rba_BswSrv_MemMap.h"


/*
 *********************************************************************
 * rba_BswSrv_PrvCheckAtomicAddress - Enforce address range for atomic access. Function interface to be used in public inline code
 *********************************************************************
 */
void rba_BswSrv_PrvCheckAtomicAddress(const volatile uint32* const Var_cpcvu32)
{
    rba_BswSrv_CheckAtomicAddressInline(Var_cpcvu32);
    return;
}

/**
 ***********************************************************************************************************************
 * rba_BswSrv_JumpResetRequestDo - force jump to reset to keep return address from caling function outside rba_BswSrv
 * this function must be located in flash
 ***********************************************************************************************************************
 */
void rba_BswSrv_JumpResetRequestDo(uint32 dResetIdentifier_u32)
{
    uint32 dResetGrp_u32 = (uint32)RBA_RESET_GRP_RBA_BSWSRV_E;
    uint32 adrReturn_u32 = rba_BswSrv_GetReturnAddress(); /* should return address of function which called public rba_BswSrv interface. */

    switch(dResetIdentifier_u32)
    {
        case (uint32)RBA_RESET_RBA_BSWSRV_LOCK_CTR_VIOLATION_E:
        {
            rba_BswSrv_adLockCounterViolation = adrReturn_u32;
            break;
        }
        case (uint32)RBA_RESET_RBA_BSWSRV_LOCK_NESTING_VIOLATION_E:
        {
            rba_BswSrv_adLockNestingViolation = adrReturn_u32;
            break;
        }
        case (uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CTR_VIOLATION_E:
        {
            rba_BswSrv_adIntSuspCtrViolation = adrReturn_u32;
            break;
        }
        case (uint32)RBA_RESET_RBA_BSWSRV_INTSUSP_CORRUPTION:
        {
            rba_BswSrv_adIntSuspCorruption = adrReturn_u32;
            break;
        }
        #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
        case (uint32)RBA_RESET_RBA_BSWSRV_ADDRESS_RANGE_VIOLATION_E:
        {
            break;
        }
        #endif
        default:
        {
            /* unknown error id */
            RBA_BSWSRV_DEBUG_HALT();
            break;
        }
    }

    /* use inline assembler to force jump to reset function */
    /* take care that no parameter gets overwritten! */
#if defined(RBA_BSWSRV_PRV_POWER_ARCH)
    asm volatile (" \n\
        mr %%r4,%2 \n\
        li %%r3,%1 \n\
        mr %%r5,%0 \n\
        b rba_Reset_Request \n\
    ": "+r" (adrReturn_u32) :"i" (dResetGrp_u32), "r" (dResetIdentifier_u32): "r3","r4","r5","memory");
#elif defined(RBA_BSWSRV_PRV_IFX_ARCH)
#  ifdef __TASKING__
    __asm volatile (" \n\
        mov d5,%2 \n\
        mov d4,%1 \n\
        mov d6,%0 \n\
        j rba_Reset_Request \n\
    ": "=d" (adrReturn_u32) : "i" (dResetGrp_u32), "d" (dResetIdentifier_u32), "0" (adrReturn_u32): "d4","d5","d6","memory");
#  else
    asm volatile (" \n\
        mov %%d5,%2 \n\
        mov %%d4,%1 \n\
        mov %%d6,%0 \n\
        j rba_Reset_Request \n\
    ": "+d" (adrReturn_u32) :"i" (dResetGrp_u32), "d" (dResetIdentifier_u32): "d4","d5","d6","memory");
#  endif
#else
#  error "CPU architecture is not supported"
#endif
    do {} while(TRUE); /* tell the compiler that this function never returns */
}

/**
 ***********************************************************************************************************************
 * rba_BswSrv_LockMeasure_10ms_Proc - Samples lock counters for Measurement
 *
 * Samples lock counters for Measurement
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_BswSrv_LockMeasure_10ms_Proc(void)
{
    #if RBA_BSWSRV_PRV_LOG_LEVEL >= 1
    uint32 ct_u32;

    rba_BswSrv_GetLockCommon();

    for(ct_u32 = 0; ct_u32 < RBA_BSWSRV_NUM_CORE_DATA; ct_u32++)
    {
        #ifdef RBA_MEMLAY_DATA_RAM_ALL
        rba_BswSrv_CoreData_tst* CoreData_pst = rba_BswSrv_CoreData_capst[ct_u32];
        #else
        rba_BswSrv_CoreData_tst* CoreData_pst = &rba_BswSrv_CoreData_ast[ct_u32];
        #endif

        /* Attention: Use and Wait counters are not entirely consistent, as this would require expensive locking. */
        /* However, the error should be negligible as code cannot be interrupted */
        rba_BswSrv_ctIntSuspend10ms[ct_u32]      = CoreData_pst->Log_st.ctIntSuspend_u16 - CoreData_pst->Log_st.ctIntSuspendRef_u16;
        CoreData_pst->Log_st.ctIntSuspendRef_u16 = CoreData_pst->Log_st.ctIntSuspend_u16;
        #if (RBA_BSWSRV_NUM_USED_CORE > 1)
        rba_BswSrv_ctLockUse10ms[ct_u32]         = CoreData_pst->Log_st.ctLockUse_u16    - CoreData_pst->Log_st.ctLockUseRef_u16;
        CoreData_pst->Log_st.ctLockUseRef_u16    = CoreData_pst->Log_st.ctLockUse_u16;
        rba_BswSrv_ctLockWait10ms[ct_u32]        = CoreData_pst->Log_st.ctLockWait_u16   - CoreData_pst->Log_st.ctLockWaitRef_u16;
        CoreData_pst->Log_st.ctLockWaitRef_u16   = CoreData_pst->Log_st.ctLockWait_u16;
        #endif

        rba_BswSrv_ctLowPrioIntSuspend10ms[ct_u32]      = CoreData_pst->LogLowPrio_st.ctIntSuspend_u16 - CoreData_pst->LogLowPrio_st.ctIntSuspendRef_u16;
        CoreData_pst->LogLowPrio_st.ctIntSuspendRef_u16 = CoreData_pst->LogLowPrio_st.ctIntSuspend_u16;
        #if (RBA_BSWSRV_NUM_USED_CORE > 1)
        rba_BswSrv_ctLowPrioLockUse10ms[ct_u32]         = CoreData_pst->LogLowPrio_st.ctLockUse_u16    - CoreData_pst->LogLowPrio_st.ctLockUseRef_u16;
        CoreData_pst->LogLowPrio_st.ctLockUseRef_u16    = CoreData_pst->LogLowPrio_st.ctLockUse_u16;
        rba_BswSrv_ctLowPrioLockWait10ms[ct_u32]        = CoreData_pst->LogLowPrio_st.ctLockWait_u16   - CoreData_pst->LogLowPrio_st.ctLockWaitRef_u16;
        CoreData_pst->LogLowPrio_st.ctLockWaitRef_u16   = CoreData_pst->LogLowPrio_st.ctLockWait_u16;
        #endif
    }

    #  if RBA_BSWSRV_PRV_LOG_LEVEL >= 2
    rba_BswSrv_ctUseLockCommon = rba_BswSrv_LockCommon_st.Prv_ctLockUse_vu16;
    rba_BswSrv_LockCommon_st.Prv_ctLockUse_vu16 = 0;

    rba_BswSrv_ctWaitLockCommon = rba_BswSrv_LockCommon_st.Prv_ctLockWait_vu16;
    rba_BswSrv_LockCommon_st.Prv_ctLockWait_vu16 = 0;

    rba_BswSrv_ctSelfNestLockCommon = rba_BswSrv_LockCommon_st.Prv_ctLockNest_vu16;
    rba_BswSrv_LockCommon_st.Prv_ctLockNest_vu16 = 0;
    #  endif

    rba_BswSrv_ReleaseLockCommon();
    #endif
}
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
