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

/**
 * \file rba_SyC_Rte.c
 * \addtogroup rba_SyC
 * \brief Implementation of system control's main state-machine
 *
 * \image html rba_SyC_StateMachine.png
 *
 *  @{
 */


#include "Std_Types.h"

#include "rba_SyC_Rte.h"

#include "rba_SyC.h"

#include "rba_SyC_Cfg.h"


/* check configuration */
#ifndef RBA_SYC_WAKEUPTIMER_MODE
    #error rba_SyC: configuration of RBA_SYC_WAKEUPTIMER_MODE is not available
#endif
#ifndef RBA_SYC_ECUOFFTIME_MODE
    #error rba_SyC: configuration of RBA_SYC_ECUOFFTIME_MODE is not available
#endif
#ifndef RBA_SYC_VERSIONINFOAPI
    #error rba_SyC: configuration of RBA_SYC_VERSIONINFOAPI is not available
#endif

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


static void rba_SyC_Prv_StatesMainFunctions(void);
static void rba_SyC_Prv_ProlongersFunctions(void);

static void rba_SyC_Prv_StatesMainFunctions(void)
{
    rba_SyC_States_Init_MainFunction();
    rba_SyC_User_MainFunction();
    rba_SyC_States_MainFunction();
    rba_SyC_States_Wait_MainFunction();
    rba_SyC_States_PrepareDrive_MainFunction();
    rba_SyC_States_PostDrive_MainFunction();
    rba_SyC_States_PrepareShutdown_MainFunction();
}

static void rba_SyC_Prv_ProlongersFunctions(void)
{
    #ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    rba_SyC_States_Wait_ProlongersNvMReadBackCheck();              // Checking NvM Read back for Wait Prolongers
    rba_SyC_States_PostDrive_ProlongersNvMReadBackCheck();         // Checking NvM Read back for PostDrive Prolongers
    rba_SyC_States_PrepareShutdown_ProlongersNvMReadBackCheck();   // Checking NvM Read back for PrepareShutDown Prolongers
    #endif
    rba_SyC_States_Wait_ProlongerIndicationReadBack();
    rba_SyC_States_PostDrive_ProlongerIndicationReadBack();
    rba_SyC_States_PrpareShutDown_ProlongerIndicationReadBack();
}


/**
 * \brief System Control - First of initialization.
 *
 * \rba_service_id 9
 * \rba_sync
 * \rba_notreentrant
 *
 * \par Description:
 * It causes the switch of the System Control state from
 * RBA_SYC_STATES_BOOT to RBA_SYC_STATES_INIT.
 * This runnable shall be entered by the integrator in e.g. EcuM_DriverInitOne()
 * as the first runnable.
 */
FUNC(void, rba_SyC_CODE) rba_SyC_Init0(void)
{
    /* switch state to init*/
    rba_SyC_States_Init();
}

/**
 * \brief System Control early initialization.
 *
 * \rba_service_id 1
 * \rba_sync
 * \rba_notreentrant
 *
 * \par Description:
 * It is calculating the BOOT time
 * This runnable shall be entered by the integrator in e.g. EcuM_DriverInitOne()
 * at at the very beginning.
 */
FUNC(void, rba_SyC_CODE) rba_SyC_Init1(void)
{
    /* 5V undervoltage */
    rba_SyC_PowerUnderVoltage_Init();

    /* initialize state-machines */
    rba_SyC_States_Init();
    rba_SyC_States_Init_Init();
    rba_SyC_States_Wait_Init();
    rba_SyC_States_PrepareDrive_Init();
    rba_SyC_States_PostDrive_Init();
    rba_SyC_States_PrepareShutdown_Init();

}


/**
 * \brief System Control functional initialization.
 *
 * \rba_service_id 2
 * \rba_sync
 * \rba_notreentrant
 *
 * \par Description:
 * Functional initialization which accesses hardware e.g. CY327. *
 * This runnable shall be entered by the integrator in e.g. EcuM_DriverInitOne()
 * somewhere in the middle shortly after all depening driver initlailizations.
 */
FUNC(void, rba_SyC_CODE) rba_SyC_Init2(void)
{
    /* initialize other subsystems */
    rba_SyC_Power_Init();
    rba_SyC_PowerOn_Init();


    rba_SyC_ShutdownServices_Init();

}


/**
 * \brief System Control late initialization.
 *
 * \rba_service_id 3
 * \rba_sync
 * \rba_notreentrant
 *
 * \par Description:
 * This runnable shall be entered by the integrator at the end of an OS-task
 * which is executed before cyclic execution starts, e.g.  at the very end of OS_IniEnd_Task.
 * It causes the switch of the System Control state from
 * RBA_SYC_STATES_INIT to RBA_SYC_STATES_WAIT.
 */
FUNC(void, rba_SyC_CODE) rba_SyC_Init3(void)
{
    /* very end of initialization */

    rba_SyC_ObservationCounters_PreInit(); // initialize instances with data necessary in NvM SB callbacks

}


/**
 * \brief System Control initialization after NvM_ReadAll.
 *
 * \rba_service_id 5
 * \rba_sync
 * \rba_notreentrant
 *
 * \par Description:
 * This runnable shall be entered by the integrator after NvM_ReadAll has finished.
 */
FUNC(void, rba_SyC_CODE) rba_SyC_Init5(void)
{
    rba_SyC_ObservationCounters_Init(); // providing IrrSwOff & IrrSwOffTrigEngRun Counters
    rba_SyC_EcuOffTime_Init(); // using IrrSwOff (ObservationCounter), providing ECU Off Time
#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
    rba_SyC_WakeupTimer_Init();
#endif
    rba_SyC_Prv_ProlongersFunctions();
}


/**
 * \brief System Control main function.
 *
 * \rba_service_id 6
 * \rba_async
 * \rba_reentrant
 *
 * \par Description:
 * This is a container for all other _MainFunctions functions of System Control.
 * This runnable shall be called cyclically every 10ms after rba_SyC_Init3() was called.
 */
FUNC(void, rba_SyC_CODE) rba_SyC_MainFunction(void)
{
    rba_SyC_Power_MainFunction();
    rba_SyC_PowerUnderVoltage_MainFunction();

    rba_SyC_Prv_StatesMainFunctions();

#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)
    rba_SyC_EcuOffTime_MainFunction();
#endif
#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
    rba_SyC_WakeupTimer_MainFunction();
#endif

    rba_SyC_ObservationCounters_MainFunction();
    rba_SyC_ShutdownServices_MainFunction();
}


/**
 * \brief System Control early shutdown.
 *
 * \rba_service_id 7
 * \rba_sync
 * \rba_notreentrant
 *
 * \par Description:
 * Function to be entered at the begin of ShutDown by the Integrator.
 * It stores a timestamp for ShutDown time calculation.
 */
FUNC(void, rba_SyC_CODE) rba_SyC_ShutDown1(void)
{
    /* copy the system timer */
    rba_SyC_ShutdownServices_FetchTimestamp();
}


/**
 * \brief System Control late shutdown.
 *
 * \rba_service_id 8
 * \rba_sync
 * \rba_notreentrant
 *
 * \par Description:
 * Function to be entered at the end of ShutDown by the Integrator.
 * It the ShutDown time and counter in NvM and starts the ECU-Off-time measurement (e.g. StopCounter).
 */
FUNC(void, rba_SyC_CODE) rba_SyC_ShutDown3(void)
{
#if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)
    rba_SyC_EcuOffTime_Shutdown();
#endif
#if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
    rba_SyC_WakeupTimer_Shutdown();
#endif

    /* check if there was a new wakeup event and generate a reset if a new wakeup exists */
    rba_SyC_ShutdownServices_CheckWakeup();

    rba_SyC_ObservationCounters_Shutdown();             // 2x NvM_WriteBlock
    rba_SyC_ShutdownServices_StoreShutdownCounter();    // 1x NvM_WriteBlock, 1x NvM_ReadBlock
    rba_SyC_ShutdownServices_StoreTimestamp();          // 1x NvM_WriteBlock
}



#if (RBA_SYC_VERSIONINFOAPI == 1)
/**
 * \brief API to get System Control Version Info
 *
 * \rba_service_id 9
 * \rba_sync
 * \rba_reentrant
 *
 * \par Description:
 * Retruns the version info via Std_VersionInfoType.
 */
FUNC(void, AUTOMATIC) rba_SyC_GetBSW_VersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
    VersionInfoPtr->vendorID = RBA_SYC_VENDOR_ID;
    VersionInfoPtr->moduleID = RBA_SYC_MODULE_ID;
    VersionInfoPtr->sw_major_version = RBA_SYC_SW_MAJOR_VERSION;
    VersionInfoPtr->sw_minor_version = RBA_SYC_SW_MINOR_VERSION;
    VersionInfoPtr->sw_patch_version = RBA_SYC_SW_PATCH_VERSION;
}
#endif

/** @} */
#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
