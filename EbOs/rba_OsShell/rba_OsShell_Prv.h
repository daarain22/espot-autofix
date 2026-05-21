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

#ifndef _RBA_OSSHELL_PRV_H
#define _RBA_OSSHELL_PRV_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      os_error_pri
 *
 * \scope               API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "SchM_rba_OsShell.h"
#include "rba_OsShell_Cfg.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

#define RBA_OSSHELL_ASMVOLATILE asm volatile

#define RBA_OSSHELL_NOP()

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

    #define RUN_ALL           (0x00FEU)     //enables all RUN modes
    /* Bit fields */
    #define MCTL_MODE_DRUN    (0x30000000UL)
    #define MCTL_KEY          (0x00005AF0UL)
    #define MCTL_INV_KEY      (0x0000A50FUL)

    /* ME Clock status register */
    #define ME_GS             OS_REGISTER(ulong_reg, 0xFFFB8000UL)
    /* Bit fields */
    #define GS_S_MTRANS       (0x08000000UL)
    #define GS_S_CURRENT_MODE (0xF0000000UL)        /* TARGET_MODE bitfield (4 bits) */

    /* Fix Init of XBAR during Mode Switch (Starting of locked core (ASW1-Core)),
     * required for JDP DEV2-CUT2 and also allowed to use for other JDP Devices */
    #define SET_XBAR0_CRS2_DEFAULT_RESET    (0x003F0100UL)
    #define SET_XBAR0_CRS2_DEFAULT_RUN      (0x003F0110UL)


#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

    #define CPU1_PC     ( *(volatile uint32*) (0xF8830000U + (uint32) (RBA_REG_CSFR_PC_MXCR_OFFSET)))
    #define CPU1_DBGSR  ( *(volatile uint32*) (0xF8830000U + (uint32) (RBA_REG_CORE_DBGSR_MXCR_OFFSET)))
    #define CPU2_PC     ( *(volatile uint32*) (0xF8850000U + (uint32) (RBA_REG_CSFR_PC_MXCR_OFFSET)))
    #define CPU2_DBGSR  ( *(volatile uint32*) (0xF8850000U + (uint32) (RBA_REG_CORE_DBGSR_MXCR_OFFSET)))

#else
    #error "Machine family not supported"
#endif



/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/


#define RBA_OSSHELL_START_SEC_VAR_ERRCNTR_8
#include "rba_OsShell_MemMap.h"
// Error counters
extern uint8 rba_OsShell_cntrErrAccess;                // E_OS_ACCESS
extern uint8 rba_OsShell_cntrErrCallevel;              // E_OS_CALLEVEL
extern uint8 rba_OsShell_cntrErrId;                    // E_OS_ID
extern uint8 rba_OsShell_cntrErrLimitSum;              // E_OS_LIMIT
extern uint8 rba_OsShell_cntrErrNoFunc;                // E_OS_NOFUNC
extern uint8 rba_OsShell_cntrErrResource;              // E_OS_RESOURCE
extern uint8 rba_OsShell_cntrErrState;                 // E_OS_STATE
extern uint8 rba_OsShell_cntrErrValue;                 // E_OS_VALUE
extern uint8 rba_OsShell_cntrErrServiceId;             // E_OS_SERVICEID
extern uint8 rba_OsShell_cntrErrIllegalAdress;         // E_OS_ILLEGAL_ADDRESS
extern uint8 rba_OsShell_cntrErrMissingEnd;            // E_OS_MISSINGEND
extern uint8 rba_OsShell_cntrErrDisabledInt;           // E_OS_DISABLEDINT
extern uint8 rba_OsShell_cntrErrStackFault;            // E_OS_STACKFAULT
extern uint8 rba_OsShell_cntrErrProtectionMemory;      // E_OS_PROTECTION_MEMORY
extern uint8 rba_OsShell_cntrErrProtectionTime;        // E_OS_PROTECTION_TIME
extern uint8 rba_OsShell_cntrErrProtectionArrival;     // E_OS_PROTECTION_ARRIVAL
extern uint8 rba_OsShell_cntrErrProtectionLocked;      // E_OS_PROTECTION_LOCKED
extern uint8 rba_OsShell_cntrErrProtectionException;   // E_OS_PROTECTION_EXCEPTION
extern uint8 rba_OsShell_cntrErrCore;                  // E_OS_CORE
extern uint8 rba_OsShell_cntrErrSpinlock;              // E_OS_SPINLOCK
extern uint8 rba_OsShell_cntrErrInterferenceDeadlock;  // E_OS_INTERFERENCE_DEADLOCK
extern uint8 rba_OsShell_cntrErrNestingDeadlock;       // E_OS_NESTING_DEADLOCK
extern uint8 rba_OsShell_cntrErrSysNoRestart;          // E_OS_SYS_NO_RESTART
extern uint8 rba_OsShell_cntrErrSysRestart;            // E_OS_SYS_RESTART
extern uint8 rba_OsShell_cntrErrSysOverrun;            // E_OS_SYS_OVERRUN
extern uint8 rba_OsShell_cntrErrUnknownError;          // Unknown Error ID

extern uint8 rba_OsShell_cntrErrSum;                   // error counter (counts each error)

extern uint8 rba_OsShell_cntrErrChain;                 //Error-Counter: Task-Chain-Limit-Error
#define RBA_OSSHELL_STOP_SEC_VAR_ERRCNTR_8
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"
extern uint8 rba_OsShell_DebugHaltOff;                 // Option to disable the debug halt for tests in lab
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"
extern CoreIdType rba_OsShell_ErrCallerCoreID;         // logical CoreID on which the ErrorHook was called.
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"
extern ISRType  rba_OsShell_dataErrIsrId_pst;
extern TaskType rba_OsShell_dataErrTaskId_pst;
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"



/*********************************************************************/
/**                   rba_OsShell_TaskRespTime_Mon                  **/
/**                                                                 **/
/** This function is used to monitor the response time of cyclic    **/
/** tasks. The function call will be generated in the task body     **/
/** before TerminateTask() or ChainTask() is called.                **/
/**                                                                 **/
/** Attention: Do NOT call this function manually                   **/
/*********************************************************************/

#if (RBA_OSSHELL_RESOURCESWITCH == RBA_OSSHELL_RESOURCESWITCH_ON)

    void rba_OsShell_TaskRespTime_Mon(rba_OsShell_TaskRespTime_t *info, uint8 index, TaskType TaskID);

#endif

#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
