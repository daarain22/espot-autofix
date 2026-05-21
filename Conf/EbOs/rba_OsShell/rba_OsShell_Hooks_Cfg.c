/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_OsShell$
* $Class_____:C$
* $Name______:rba_OsShell_Hooks_Cfg$
* $Variant___:AR40.6.2.0_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "rba_OsShell.h"
#include "Os.h"
#include "Mcu.h"
#include "EcuM.h"
#include "rba_Runtime.h"
#include "Wdg.h"
#include "Spi.h"
#include "rba_Msc.h"
#include "rba_OsShell_Prv.h"
#include "rba_OsShell_Hooks_Cfg.h"
#include "rba_OsShell_ErrorHook.h"

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

// TODO remove this define when it is provided centrally, e.g. in compiler.h
#ifndef NORETURN
#define NORETURN __attribute__ ((__noreturn__))
#endif


/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* functions
**********************************************************************************************************************
*/


#define RBA_OSSHELL_START_SEC_CODE
#include "rba_OsShell_MemMap.h"


/*==========================================================================================
 * Idle Hook
 *==========================================================================================
 */

/*  If Os_Cbk_Idle() exits with a return value TRUE then it will be called again
    immediately. If Os_Cbk_Idle() exits with a return value FALSE then it will not
    be called again and the OS will busy wait when there are no tasks or ISRs
    ready to run.
*/
FUNC(boolean, OS_APPL_CODE) Os_Cbk_Idle(void)
{
    return (FALSE);
}



/*==========================================================================================
 * Startup Hooks
 *==========================================================================================
 */


/*!
 ********************************************************************
 * \brief       Startup Hook
 *
 * \param       void
 *
 * \return      void
 *
 * Callback routine called during OS startup.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) StartupHook(void)
{
    EcuM_StartupTwo();
}


/*!
 ********************************************************************
 * \brief       Startup Hook OS_BswApp
 *
 * \param       void
 *
 * \return      void
 *
 * Callback routine called during OS startup.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) StartupHook_OS_BswApp(void)
{
}

#if OS_NUM_OS_CORES >= 2U
/*!
 ********************************************************************
 * \brief       Startup Hook OS_Asw1App
 *
 * \param       void
 *
 * \return      void
 *
 * Callback routine called during OS startup.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) StartupHook_OS_Asw1App(void)
{
}
#endif

#if OS_NUM_OS_CORES >= 3U
/*!
 ********************************************************************
 * \brief       Startup Hook OS_Asw2App
 *
 * \param       void
 *
 * \return      void
 *
 * Callback routine called during OS startup.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) StartupHook_OS_Asw2App(void)
{
}
#endif



/*==========================================================================================
 * Shutdown Hooks
 *==========================================================================================
 */


/*!
 ********************************************************************
 * \brief       Shutdown Hook
 *
 * \param       error: OS error code
 *
 * \return      void
 *
 * Called when call ShutdownOS() has been called.
 ********************************************************************
 */

NORETURN FUNC(void, OS_APPL_CODE) ShutdownHook(StatusType Error)
{
    rba_BswSrv_SuspendCoreLocalInt();   /* lock Interrupts (core local!) */

    rba_OsShell_OnChange_PreDrive2Shutdown_Hook();

    EcuM_Shutdown(); // this call will not return

    (void) Error;   /* eliminate compiler warning */

    // you should never come to here
    while(1==1)
    {
        RBA_OSSHELL_NOP()
    }

    /* this program position should never be achieved */

//    no reset yet
//    Reset_SWResetRequest(RESET_SWRESET_ASW_01, RESET_SWRESET_ILLEGAL_RETURN_TO_MAIN, 0x1);
}


#if OS_NUM_OS_CORES >= 3U
/*!
 ********************************************************************
 * \brief       Shutdown Hook OS_Asw2App
 *
 * \param       error: OS error code
 *
 * \return      void
 *
 * Called  when OS shuts down.
 ********************************************************************
 */
FUNC(void, OS_APPL_CODE) ShutdownHook_OS_Asw2App(StatusType Error)
{

    (void) Error;   /* eliminate compiler warning */

    /* disable watchdog on slave core where AswApp is running
     * because the further processing in EcuM_Shutdown() is done only on master core.
     * hint: AswApp is mapped to a slave core
     */
    rba_Wdg_TurnOffWdt();
}
#endif


#if OS_NUM_OS_CORES >= 2U
/*!
 ********************************************************************
 * \brief       Shutdown Hook OS_Asw1App
 *
 * \param       error: OS error code
 *
 * \return      void
 *
 * Called  when OS shuts down.
 ********************************************************************
 */
FUNC(void, OS_APPL_CODE) ShutdownHook_OS_Asw1App(StatusType Error)
{

    (void) Error;   /* eliminate compiler warning */

    /* disable watchdog on slave core where AswApp is running
     * because the further processing in EcuM_Shutdown() is done only on master core.
     * hint: AswApp is mapped to a slave core
     */

    rba_Wdg_TurnOffWdt();
}
#endif


/*!
 ********************************************************************
 * \brief       Shutdown Hook OS_BswApp
 *
 * \param       error: OS error code
 *
 * \return      void
 *
 * Called  when OS shuts down.
 ********************************************************************
 */
FUNC(void, OS_APPL_CODE) ShutdownHook_OS_BswApp(StatusType Error)
{
    (void) Error;   /* eliminate compiler warning */
    rba_Wdg_IndicateShutdown();
    rba_Wdg_SetHwTimeOut(10700);

    // prepare SPI and MSC handler/driver for shutdown operation
    Spi_RbSwtToPolling();   // If this function is called, then Spi_RbShDwn()   must not be called in EcuM_OnGoOffOne()
    rba_Msc_SwtToSync();    // If this function is called, then rba_Msc_ShDwn() must not be called in EcuM_OnGoOffOne()
}



/*==========================================================================================
 * Error Hooks
 *
 * Hint: If needed one could configure application specific error hooks within
 *       RTA-OS configuration and add a handler here in this module.
 *==========================================================================================
 */


/*!
 ********************************************************************
 * \brief       central error handler called by RTA-OS
 *
 * \param       Error: Error-ID number -> see RTA-OS manual
 *
 * \return      void
 *
 * If RTA-OS detects an error, this error hook is called.
 * Errors are counted, but no MCU reset is triggered.
 * But if a debugger is connected the program execution
 * will stop at RBA_BSWSRV_DEBUG_HALT().
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) ErrorHook(StatusType Error)
{
    //Invoke the Function which decides between OS triggered error and user triggered error
    rba_OsShell_ErrorHook(RBA_OSSHELL_ERROR_OS, Error);
}



/*
 * The following wrapper functions for shutdown-hooks provide the void/void
 * function of the shutdown hook for using in Shutdown_Tasks.
 * ========================================================================
 */


#if OS_NUM_OS_CORES >= 2U
/*!
 ********************************************************************
 * \brief       Shutdown Proc Asw1App
 *
 * \param       void
 *
 * \return      void
 *
 * Call when OS shuts down.
 ********************************************************************
 */
FUNC(void, OS_APPL_CODE) rba_OsShell_Shutdown_Asw1_Proc(void)
{
    rba_OsShell_Sync1Shutdown();    // sync cores
    ShutdownHook_OS_Asw1App(E_OK);  // call shutdown hook
    rba_OsShell_Sync2Shutdown();    // sets internal sync flag and never returns
}
#endif


#if OS_NUM_OS_CORES >= 3U
/*!
 ********************************************************************
 * \brief       Shutdown Proc Asw2App
 *
 * \param       void
 *
 * \return      void
 *
 * Call when OS shuts down.
 ********************************************************************
 */
FUNC(void, OS_APPL_CODE) rba_OsShell_Shutdown_Asw2_Proc(void)
{
    rba_OsShell_Sync1Shutdown();    // sync cores
    ShutdownHook_OS_Asw2App(E_OK);  // call shutdown hook
    rba_OsShell_Sync2Shutdown();    // sets internal sync flag and never returns
}
#endif


/*!
 ********************************************************************
 * \brief       Shutdown Proc BswApp
 *
 * \param       void
 *
 * \return      void
 *
 * Call when OS shuts down.
 ********************************************************************
 */

FUNC(void, OS_APPL_CODE) rba_OsShell_Shutdown_Bsw_Proc(void)
{
    rba_OsShell_Sync1Shutdown();    // sync cores
    ShutdownHook_OS_BswApp(E_OK);   // call shutdown hook
    rba_OsShell_Sync2Shutdown();    // sync cores and finish shutdown (on BSW core) and never returns
}


FUNC(AccessType, OS_APPL_CODE) Os_Cbk_CheckMemoryAccess(ApplicationType Application, TaskType TaskID, ISRType ISRID, MemoryStartAddressType Address, MemorySizeType Size)
{
    (void) Application;     /* eliminate compiler warning */
    (void) TaskID;          /* eliminate compiler warning */
    (void) ISRID;           /* eliminate compiler warning */
    (void) Address;         /* eliminate compiler warning */
    (void) Size;            /* eliminate compiler warning */

    return OS_ACCESS_READ | OS_ACCESS_WRITE | OS_ACCESS_EXECUTE;
}


void rba_OsShell_Cbk_TaskStart(TaskType task)
{
    (void)task;
}

void rba_OsShell_Cbk_TaskEnd(TaskType task)
{
    (void)task;
}

void rba_OsShell_Cbk_ISRStart(ISRType isr)
{
    (void)isr;
}

void rba_OsShell_Cbk_ISREnd(ISRType isr)
{
    (void)isr;
}



#define RBA_OSSHELL_STOP_SEC_CODE
#include "rba_OsShell_MemMap.h"


/* <BASDKey>
*********************************************************************************************************
* $History__:$
*********************************************************************************************************
</BASDKey>*/
