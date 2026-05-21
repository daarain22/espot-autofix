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

/*!
 * \rba_comp OsShell
 *  @{
 */


/*! \file
 *
 * \brief Error hook handler for MDG1
 *
 * This file contains the error hook handler for MDG1.
 *
 * - initialize error counter variables
 * - count errors
 *
 */

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "rba_OsShell.h"
#include "rba_OsShell_ErrorHook.h"
#include "rba_OsShell_LimitErrCnt_Prv.h"
#include "Os.h"
#include "Mcu.h"
#include "rba_BswSrv.h"
#include "rba_OsShell_Prv.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

#define RBA_OSSHELL_DEBUG_HALT_OFF  60      // value to disable debug halt for test in lab


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/

#define RBA_OSSHELL_START_SEC_VAR_ERRCNTR_8
#include "rba_OsShell_MemMap.h"
uint8 rba_OsShell_cntrErrAccess;                // E_OS_ACCESS
uint8 rba_OsShell_cntrErrCallevel;              // E_OS_CALLEVEL
uint8 rba_OsShell_cntrErrId;                    // E_OS_ID
uint8 rba_OsShell_cntrErrLimitSum;                 // E_OS_LIMIT
uint8 rba_OsShell_cntrErrNoFunc;                // E_OS_NOFUNC
uint8 rba_OsShell_cntrErrResource;              // E_OS_RESOURCE
uint8 rba_OsShell_cntrErrState;                 // E_OS_STATE
uint8 rba_OsShell_cntrErrValue;                 // E_OS_VALUE
uint8 rba_OsShell_cntrErrServiceId;             // E_OS_SERVICEID
uint8 rba_OsShell_cntrErrIllegalAdress;         // E_OS_ILLEGAL_ADDRESS
uint8 rba_OsShell_cntrErrMissingEnd;            // E_OS_MISSINGEND
uint8 rba_OsShell_cntrErrDisabledInt;           // E_OS_DISABLEDINT
uint8 rba_OsShell_cntrErrStackFault;            // E_OS_STACKFAULT
uint8 rba_OsShell_cntrErrProtectionMemory;      // E_OS_PROTECTION_MEMORY
uint8 rba_OsShell_cntrErrProtectionTime;        // E_OS_PROTECTION_TIME
uint8 rba_OsShell_cntrErrProtectionArrival;     // E_OS_PROTECTION_ARRIVAL
uint8 rba_OsShell_cntrErrProtectionLocked;      // E_OS_PROTECTION_LOCKED
uint8 rba_OsShell_cntrErrProtectionException;   // E_OS_PROTECTION_EXCEPTION
uint8 rba_OsShell_cntrErrCore;                  // E_OS_CORE
uint8 rba_OsShell_cntrErrSpinlock;              // E_OS_SPINLOCK
uint8 rba_OsShell_cntrErrInterferenceDeadlock;  // E_OS_INTERFERENCE_DEADLOCK
uint8 rba_OsShell_cntrErrNestingDeadlock;       // E_OS_NESTING_DEADLOCK
uint8 rba_OsShell_cntrErrSysNoRestart;          // E_OS_SYS_NO_RESTART
uint8 rba_OsShell_cntrErrSysRestart;            // E_OS_SYS_RESTART
uint8 rba_OsShell_cntrErrSysOverrun;            // E_OS_SYS_OVERRUN
uint8 rba_OsShell_cntrErrUnknownError;          // Unknown Error ID
uint8 rba_OsShell_cntrErrChain;                 // error due to overload from task chaining
uint8 rba_OsShell_cntrErrSum;                   // error counter (counts each error)

#define RBA_OSSHELL_STOP_SEC_VAR_ERRCNTR_8
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"
uint8 rba_OsShell_DebugHaltOff;                 // Option to disable the debug halt for tests in lab
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_8
#include "rba_OsShell_MemMap.h"

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"
#if OS_NUM_CORES > 1
CoreIdType rba_OsShell_ErrCallerCoreID;  /* logical CoreID on which the ErrorHook was called. */
#endif
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_16
#include "rba_OsShell_MemMap.h"


#define RBA_OSSHELL_START_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"
ISRType  rba_OsShell_dataErrIsrId_pst;
TaskType rba_OsShell_dataErrTaskId_pst;
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"


#ifdef OSErrorGetServiceId
    /* With Service ID logging enabled, it is possible to determine which API was running when
     * the error was detected through OSErrorGetServiceId(). */

#define RBA_OSSHELL_START_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"
/* MISRA RULE 8.8 VIOLATION: external linkage but is being defined without any previous declaration.    */
    OSServiceIdType rba_OsShell_ErrServiceID;  /* ID of last called API function which triggers ErrorHook */
#define RBA_OSSHELL_STOP_SEC_VAR_CLEARED_32
#include "rba_OsShell_MemMap.h"

#endif

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/

#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*!
 ********************************************************************
 * \brief       Initialization routine for central ErrorHook
 *
 * \param       void
 *
 * \return      void
 *
 * Setup of counters (for debugging purposes) and further
 * initialization required for ErrorHook.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_ErrorHookIni ( void )
{
    rba_OsShell_dataErrIsrId_pst = INVALID_ISR;
    rba_OsShell_dataErrTaskId_pst = INVALID_TASK;
}

//wrapper function around error hook
FUNC(void, OS_APPL_CODE) rba_OsShell_ErrorHook(uint8 ErrorSource, StatusType Error)
{
    ISRType rba_OsShell_ISRInError;
    TaskType rba_OsShell_TaskInError;

    if (ErrorSource == RBA_OSSHELL_ERROR_OS)
    {
        /*
         * This code determine which Task or ISR was running when the error occurred.
         */
        rba_OsShell_ISRInError = GetISRID();
        if (rba_OsShell_ISRInError != INVALID_ISR)
        {
            /* The error occurred when ISR 'ISRInError' was running */
            /* save the pointer to internal ISR data structure ISRType */
            rba_OsShell_dataErrIsrId_pst = rba_OsShell_ISRInError;
        }
        else
        {
            (void) GetTaskID(&rba_OsShell_TaskInError);
            if (rba_OsShell_TaskInError != INVALID_TASK)
            {
                /* The error occurred when Task 'TaskInError' was running */
                /* save the pointer to internal Task data structure TaskType */
                rba_OsShell_dataErrTaskId_pst = rba_OsShell_TaskInError;
            }
            else
            {
                /* The error occurred during StartOS, Os_Cbk_Idle or ShutdownOS */
            }
        }

#if OS_NUM_CORES > 1
        rba_OsShell_ErrCallerCoreID = GetCoreID(); /* logical CoreID on which the ErrorHook was called. */
#endif

        /*
         * This code determine which type of error was detected.
         */
        switch (Error)
        {
            case E_OS_ACCESS:           rba_OsShell_cntrErrAccess++;          break;
            case E_OS_CALLEVEL:         rba_OsShell_cntrErrCallevel++;        break;
            case E_OS_ID:               rba_OsShell_cntrErrId++;              break;
            case E_OS_NOFUNC:           rba_OsShell_cntrErrNoFunc++;          break;
            case E_OS_RESOURCE:         rba_OsShell_cntrErrResource++;        break;
            case E_OS_STATE:            rba_OsShell_cntrErrState++;           break;
            case E_OS_VALUE:            rba_OsShell_cntrErrValue++;           break;
            case E_OS_SERVICEID:        rba_OsShell_cntrErrServiceId++;       break;
            case E_OS_ILLEGAL_ADDRESS:  rba_OsShell_cntrErrIllegalAdress++;   break;
            case E_OS_MISSINGEND:       rba_OsShell_cntrErrMissingEnd++;      break;
            case E_OS_DISABLEDINT:      rba_OsShell_cntrErrDisabledInt++;     break;
            case E_OS_STACKFAULT:       rba_OsShell_cntrErrStackFault++;      break;
            case E_OS_PROTECTION_MEMORY:    rba_OsShell_cntrErrProtectionMemory++;      break;
            case E_OS_PROTECTION_TIME:      rba_OsShell_cntrErrProtectionTime++;        break;
            case E_OS_PROTECTION_ARRIVAL:   rba_OsShell_cntrErrProtectionArrival++;     break;
            case E_OS_PROTECTION_LOCKED:    rba_OsShell_cntrErrProtectionLocked++;      break;
            case E_OS_PROTECTION_EXCEPTION: rba_OsShell_cntrErrProtectionException++;   break;
            case E_OS_CORE:                 rba_OsShell_cntrErrCore++;                  break;
            case E_OS_SPINLOCK:             rba_OsShell_cntrErrSpinlock++;              break;
            case E_OS_INTERFERENCE_DEADLOCK: rba_OsShell_cntrErrInterferenceDeadlock++; break;
            case E_OS_NESTING_DEADLOCK:     rba_OsShell_cntrErrNestingDeadlock++;  break;
            case E_OS_SYS_NO_RESTART:   rba_OsShell_cntrErrSysNoRestart++;    break;
            case E_OS_SYS_RESTART:      rba_OsShell_cntrErrSysRestart++;      break;
            case E_OS_SYS_OVERRUN:      rba_OsShell_cntrErrSysOverrun++;      break;

            case E_OS_LIMIT:
            {

                rba_OsShell_cntrErrLimitSum++;

#ifdef OSErrorGetServiceId
                {
                    OSServiceIdType service = OSErrorGetServiceId();

                    switch (service)
                    {
                        case OSServiceId_ActivateTask:
                        {
						    /* MISRA RULE 11.3 VIOLATION: Cast between a pointer to object and an integral type. */
							rba_OsShell_IncCntrErrLimit(OSError_ActivateTask_TaskID());
                        }
                        break;

                        case OSServiceId_ChainTask:
                        {
						    /* MISRA RULE 11.3 VIOLATION: Cast between a pointer to object and an integral type. */
							rba_OsShell_IncCntrErrLimit(OSError_ChainTask_TaskID());
                        }
                        break;

						/* The Limit Error is caused either by ActivateTask or by ChainTask. If not, then the default case is reached and the Error is an unknown Error. */
                        default: rba_OsShell_cntrErrUnknownError++; break;
                    }
                }
#endif /* OSErrorGetServiceId */

                break;
            }

            default:                    rba_OsShell_cntrErrUnknownError++;    break;
        }

#ifdef OSErrorGetServiceId
        /*
         * With Service ID logging enabled, it is possible to determine which API was running when
         * the error was detected through OSErrorGetServiceId().
         * If Parameter logging is enabled, it is also possible to see the parameter values passed to the API.
         * In the debugger watch view add the variable ->  Os_const_coreconfiguration
         * and navigate to:
         *  Os_const_coreconfiguration[coreIDnumber]
         *      controlled
         *          *controlled
         *              Errorinformation
         *                  service_id       // find define of this IDs in os.h, for ex. OSServiceId_ActivateTask
         *                  service_param1   // value of parameter one of this API call
         *                  service_param2   // and so on
         *                  service_param3
         *
         */

        rba_OsShell_ErrServiceID = OSErrorGetServiceId();  /*  save the ID of the service that generated an error */

#endif /* OSErrorGetServiceId */


    	rba_OsShell_cntrErrSum++;     /* count all error events! */

        // If RTA-OS detects an Error it calls the ErrorHook() function and stops here,
        // but only if a Debugger is connected. Most likely this is not an Error in RTA-OS,
        // the Error happens somewhere else (in YOUR code maybe?)!
        // Hint 1: open a local view and check the value of "Error" to get the current Error ID.
        // Hint 2: Under some circumstances the debugger itself could generate an E_OS_LIMIT error.
        //         Hence try this: close all SFR views and Memory windows within the debugger UI.
        // Hint 3: Is the instruction cache enabled on each Core? If not this causes a significant
        //         performance drop and this could trigger an E_OS_LIMIT error.
        // Hint 4: Enable Advanced Error Logging in the rtaoscfg tool in the General->Error Hook dialog to
        //         get the API ID (not so helpful if you use a debugger)

        if (rba_OsShell_DebugHaltOff != RBA_OSSHELL_DEBUG_HALT_OFF)
        {
            RBA_BSWSRV_DEBUG_HALT();
        }
    }

    else
    {
        rba_OsShell_cntrErrChain++; // Task chain limit error
    	rba_OsShell_cntrErrSum++;     /* count all error events! */
    }
}



#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
