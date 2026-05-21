/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:C$
* $Name______:EcuM_Callout$
* $Variant___:14.12.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
     CONTAINS THE STUBS OF THE CALLOUTS REALIZED IN THE IMPLEMENTATION
 ***************************************************************************************************
 </BASDKey>*/

/* template for MDG1 */
/* this template has to be adapted by the integrator of an MDG1 project */


#include "Std_Types.h"

#include "EcuM.h"
#include "EcuM_Prv.h"

#include "EcuM_RunTime.h"

#include "rba_OsShell.h"

/* includes for driver inits */
#include "Eep.h"
#include "MemIf.h"
#include "rba_IoSigPwr.h"
#include "Spi.h"
#include "rba_Msc.h"
#include "rba_IoExtCy327.h"

/* other headers */
#include "rba_IoSigRtc_Cbk.h"
#include "Wdg.h"
#include "rba_Dme.h"
#include "rba_Reset.h"
#include "rba_SyC.h"
#include "rba_MRly.h"
#include "NvM.h"
#include "rba_Eec.h"
//#include "rba_MemDiag.h"

void ProcessAllNvMBlocks(void); /* workaround */


#include "Os.h"

// TODO remove this define asap when it is provided centrally (e.g. in compiler.h)
#ifndef NORETURN
#define NORETURN __attribute__ ((__noreturn__))
#endif

/* prototypes */
/*If EcuM_OnGoOffOne() is not added via configuration then
 * hard coded callout stub will be enabled */
#ifndef ECUM_CFG_ON_GOOFFONE
/*Variable used to check,whether the execution reached the EcuM_OnGoOffOne() callout.*/
/*MISRA RULE VIOLATION: Variable used only for debugging */
static volatile boolean EcuM_IsOnGoOffOneReached_b;
#endif
/*If EcuM_OnGoOffTwo() is not added via configuration then
 * hard coded callout stub will be enabled */
#ifndef ECUM_CFG_ON_GOOFFTWO
/*Variable used to check,whether the execution reached the EcuM_OnGoOffTwo() callout.*/
/*MISRA RULE VIOLATION: Variable used only for debugging */
static volatile boolean EcuM_IsOnGoOffTwoReached_b;
#endif
/*If EcuM_AL_SwitchOff() is not added via configuration then
 * hard coded callout stub will be enabled */
#ifndef ECUM_CFG_AL_SWITCHOFF
/*Variable used to check,whether the execution reached the EcuM_AL_SwitchOff() callout.*/
/*MISRA RULE VIOLATION: Variable used only for debugging */
static volatile boolean EcuM_IsALSwitchOffReached_b;
#endif
static uint32 EcuM_NvMWriteAllProcess_time;
static uint32 EcuM_NvMWriteAllProcess_starttime;
static uint32 EcuM_NvMWriteAllProcess_endtime;



/* implementation */
#define ECUM_START_SEC_CALLOUT_CODE
#include "EcuM_Cfg_MemMap.h"

/*************************************************************************************************
                            Generic Callouts
*************************************************************************************************/

/*************************************************************************************************
  Function name     :   EcuM_ErrorHook

  Description       :   The ECU State Manager will call the error hook if the error codes
                        "ECUM_E_RAM_CHECK_FAILED" or "ECUM_E_CONFIGURATION_DATA_INCONSISTENT" occur.
                        In this situation it is not possible to continue processing and the ECU
                        must be stopped. The integrator may choose the modality how the ECU is stopped,
                        i.e. reset, halt, restart, safe state etc.
  Parameters (in)   :   Reason for calling the error hook
  Return value      :   none
  Remarks           :
************************************************************************************/

NORETURN FUNC(void , ECUM_CALLOUT_CODE) EcuM_ErrorHook(uint16 reason )
{
    while(1)
    {
        /* This is an unrecoverable error.
         * Integrator must take appropriate action here.
         */
        ++reason;
    }
}

/*************************************************************************************************
  Function name     :   EcuM_AL_SetProgrammableInterrupts

  Description       :   EcuM_AL_SetProgrammableInterrupts shall set the interrupts on ECUs with programmable
  						interrupts.
  Parameter         :   none
  Return value      :   none

************************************************************************************/
FUNC(void , ECUM_CALLOUT_CODE) EcuM_AL_SetProgrammableInterrupts(void)
{
	//As recommended by KG Meyer, to be moved from EcuM_AL_SetProgrammableInterrupts to this position in projects
    //Os_InitializeServiceRequests(); /* Set SRC Registers (must run before System- and AlarmTimerInit!)*/
}

/* switch profiling on/off */
#define ECUM_ENABLE_PROFILING FALSE

/* variables for profiling */
#if (ECUM_ENABLE_PROFILING == TRUE)
#include "Mcu.h"
#endif

#if (FEE_PRV_DEBUGGING == TRUE)
#include "Mcu.h"
#endif

/**********************************************************************************
  Function name     :   EcuM_DeterminePbConfiguration
  Description       :   This callout should evaluate some condition, like port pin or
                        NVRAM value, to determine which post-build configuration shall
                        be used in the remainder of the startup process. It shall load
                        this configuration data into a piece of memory that is accessible
                        by all BSW modules and shall return a pointer to the EcuM post-build
                        configuration as a base for all BSW module post-build configrations.
  Parameter (in)    :   None
  Parameter (inout) :   None
  Parameter (out)   :   None
  Return value      :   EcuM_ConfigType*
  Remarks           :
***********************************************************************************/
FUNC(const EcuM_ConfigType * , ECUM_CALLOUT_CODE) EcuM_DeterminePbConfiguration(void )
{
#if ECUM_STARTUP_DURATION == TRUE /*will activate the Run time measurement*/
    EcuM_DeterminePbConfiguration_begin_ticks_u64    =   EcuM_GetTicks();
#endif /*ECUM_STARTUP_DURATION*/
		Dem_PreInit((const Dem_ConfigType *)NULL);

#if ECUM_STARTUP_DURATION == TRUE /*will activate the Run time measurement*/
    EcuM_DeterminePbConfiguration_end_ticks_u64    =   EcuM_GetTicks();
#endif /*ECUM_STARTUP_DURATION*/
        return (&EcuMConfiguration_4Cyl);

}

#ifndef ECUM_CFG_ON_GOOFFONE
/**********************************************************************************
  Function name     :   EcuM_OnGoOffOne
  Description       :   This call allows the system designer to notify that the GO OFF I
                        state is about to be entered.
  Parameter (in)    :   None
  Parameter (inout) :   None
  Parameter (out)   :   None
  Return value      :   None
  Remarks           :
***********************************************************************************/
FUNC(void , ECUM_CALLOUT_CODE) EcuM_OnGoOffOne(void )
{

    /*Update Flag variable to indicate that the execution reached the particular APi call.
     * Variable provided only for Debug purpose*/
    EcuM_IsOnGoOffOneReached_b = TRUE;

	/* Since BSW2014/03 there is a new Shutdown also called "Phase Model Part 1 */
	#if (defined(RBA_SYC_USE_ECUM_SHUTDOWN) || !defined(OS_Shutdown_Seq_Task))

    if(GetCoreID() == OS_CORE_ID_MASTER)

	#endif

    {
	    /* Tell power supply device drivers to switch to polling mode before MCAL does so!
	     * In polling mode the device drivers will use busy waiting after they issue transmission requests.
	     * This can be done first because  the device drivers run in cyclic tasks with lesser priority then the MCAL.
	     * Therefore their busy waiting does not disturb the MCAL's shut down operations. */
	    rba_IoSigPwr_ShDwn();
	}

}
#endif

#ifndef ECUM_CFG_ON_GOOFFTWO
/**********************************************************************************
  Function name		:	EcuM_OnGoOffTwo
  Description		:	This call allows the system designer to notify that the GO OFF II
  						state is about to be entered.
  Parameter	(in)	:	None
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:	None
  Remarks			:
***********************************************************************************/
FUNC(void , ECUM_CALLOUT_CODE) EcuM_OnGoOffTwo(void )
{
    /*Update Flag variable to indicate that the execution reached the particular APi call.
     * Variable provided only for Debug purpose*/
    EcuM_IsOnGoOffTwoReached_b = TRUE;
    /* copy the system timer */
    /* ###########################################################################################
     * Block 1: Shutdown preperation
     * ###########################################################################################
     */
    {

        rba_Wdg_ServiceWDT();    //Wdg timeout of 10 seconds

        rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
		/* Tell rba_IoSigRtc, that system is in shutdown mode (relevant for internal counter diagnosis) */
        rba_IoSigRtc_ShDwn();
        rba_SyC_ShutDown1();                // Fetch timestamp for shutdown-time measurement
		rba_IoSigRtc_ShDwn_FinishCntrDiag(); // Finish possibly running initial counter diagnosis

        /* Switch back to Eep polling mode */
        #if (EEP_ADAPTER_USED == 1)
        /* Switch back to Eep polling mode in order to call the
         * Fee_Main function for any subsequent orders automatically
         * --> queue is empty afterwards
         * --> no write orders are execute before at all */
        Eep_ShutDownIni();
        #endif

        /* Prepare Stabi (e.g. CY327) */
        {
            /* Finish wakeup. Any wakeup event more than 1 s ago will be cleared. Newer events will be considered as a new one
             and will cause a reset. Normally ASW in SYC_PREDRIVE must detect these events and take measures. */
            (void) rba_IoSigPwr_FinishWakeUp();
            /* check if there was a new wakeup event and generate a reset if a new wakeup exists */
            rba_SyC_ShutdownServices_CheckWakeup();
            /* Clear finish wakeup */
            /* From here on every wakeup event will set one of the R_WAK_xyz FF. This FF can be used to detect an event later*/
            (void) rba_IoSigPwr_EnableWakeUp();
            /* Disable monitoring module reset */
            (void) WdgIf_Rb_SetRegInitWdr(FALSE);
        }

        /* set a marker for the startup block, in order to react on a controller watchdog reset by
           switching off the ECU in SB. Otherwise the ECU could not be switched off in syc_shutdown */
        rba_Reset_SetWdogMarker();
        rba_Reset_Monitor_Shutdown();           // Trigger storage of Reset History Buffer in NvM
    }
    /*
     *  end of Block 1
     *  ###########################################################################################
     */


    /* ###########################################################################################
     * Block 2: Store pending EEP and NvM data
     * ###########################################################################################
     */
    {
        rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event

	NvM_WriteAll();                         // ... now done in ShutDown, without periodic tasks

        EcuM_NvMWriteAllProcess_starttime = Mcu_Rb_GetTIM1;
        ProcessAllNvMBlocks();                  // Store all NvM blocks which are currently not finished yet
        EcuM_NvMWriteAllProcess_endtime = Mcu_Rb_GetTIM1;
		/* IGNORE RULE 4119,4118, 4394,4395: Warning from Mcu macro, no functional impact */
        EcuM_NvMWriteAllProcess_time = MCU_RB_TIM1TICKS_TO_US(EcuM_NvMWriteAllProcess_endtime - EcuM_NvMWriteAllProcess_starttime);

        /* Store Envram */
        #if (EEP_ADAPTER_USED == 1)
        {
            boolean xEepBusy_b;
            do
            {
                rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
                WdgIf_Rb_WatchDogHandle();              // Serve external watchdog
                xEepBusy_b = Eep_Shutdown_Proc();       // Store ENVRAM
            }
            while((MemIf_Rb_GetStatus() == MEMIF_BUSY) || (xEepBusy_b != FALSE));
        }
        #endif
    }
    /*
     *  end of Block 2
     *  ###########################################################################################
     */


    /* ###########################################################################################
     * Block 3: Execute shutdown functionality
     * ###########################################################################################
     */
    {
        rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
        rba_Wdg_ServiceWDT();                   // Serve internal watchdog
        #if (RBA_SYC_ECUOFFTIME_MODE != RBA_SYC_ECUOFFTIME_MODE_DISABLED)
            rba_SyC_EcuOffTime_Shutdown();
        #endif
        #if (RBA_SYC_WAKEUPTIMER_MODE != RBA_SYC_WAKEUPTIMER_MODE_DISABLED)
            rba_SyC_WakeupTimer_Shutdown();
        #endif
        rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event and generate a reset if a new wakeup exists
        (void) rba_EepAdaptDGS_WriteSupplyMem();       // Store information of StopCounter
        rba_IoSigRtc_ShDwn_QueueBlocksInNvM();  // Store counter information of rba_IoSigRtc
        ProcessAllNvMBlocks();                  // Store all remaining blocks
        rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
        rba_SyC_ShutdownServices_StoreShutdownCounter(); // 1x NvM_WriteBlock, 1x NvM_ReadBlock
        rba_SyC_ShutdownServices_StoreTimestamp(); // 1x NvM_WriteBlock
        ProcessAllNvMBlocks();                  // Store all remaining blocks
        rba_SyC_ObservationCounters_Shutdown(); // 2x NvM_WriteBlock
        ProcessAllNvMBlocks();                  // Store all remaining blocks

 //       rba_MemDiag_Shutdown();                 // Diagnosis of permanent memory in shutdown
        ProcessAllNvMBlocks();
    }
    /*
     *  end of Block 3
     *  ###########################################################################################
     */

}

#endif
#ifndef ECUM_CFG_AL_SWITCHOFF
/**********************************************************************************
  Function name		:	EcuM_AL_SwitchOff
  Description		:	This callout shall take the code for shutting off the power
  						supply of the ECU. If the ECU cannot unpower itself, a reset
  						may be an adequate reaction.
  Parameter	(in)	:	None
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:	None
  Remarks			:
***********************************************************************************/
NORETURN void EcuM_AL_SwitchOff(void)
{
    /*Update Flag variable to indicate that the execution reached the particular APi call.
     * Variable provided only for Debug purpose*/
    EcuM_IsALSwitchOffReached_b = TRUE;
    rba_Dme_Shutdown();         // deactivate calibration data emulation (needed for rba_Eec_Shutdown())
    rba_Eec_Shutdown();         // necessary to switch off power supply (including opening of main relay) because ED Ram might be permanently supplied

    rba_MRly_Diag_Stk_ShutDownPreparation();    // Preparations for sticky diagnosis
    ProcessAllNvMBlocks();                      // Store all remaining blocks
    rba_MRly_Ctrl_OpenShDwn();                  // switch off main relay (NPSS should be switched off here)
    rba_MRly_Diag_Stk_ShutDown();               // Sticky diagnosis
    ProcessAllNvMBlocks();                      // Store all remaining blocks

    rba_SyC_PowerOff();         // power off voltage regulators in an endless loop (PSS should be switched off here)
}
#endif

/**********************************************************************************
  Function name		:	EcuM_AL_Reset
  Description		:	This callout shall take the code for resetting the ECU.
  Parameter	(in)	:	reset - Type of reset to be performed.
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:	None
  Remarks			:
***********************************************************************************/

FUNC( void, ECUM_CALLOUT_CODE ) EcuM_AL_Reset( EcuM_ResetType reset )
{




/************************************************************
 * FOR DGS PROJETS - ONLY rba_Reset_Request() IS ALLOWED
 * FOR OTHERS - THIS IS AN EXAMPLE. ADAPT IT TO YOUR NEEDS.
 ************************************************************/
    COMPILER_RB_PARAMUNUSED(reset);
	rba_Reset_Request(ECUM_RESET_GRP, ECUM_RESET, 0);
}



/**********************************************************************************
  Function name		:	EcuM_CheckWakeup
  Description		:	this will be called from the corresponding driver when a wakeup is detected .
  Parameter	(in)	:	wakeupSource.
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:	None
  Remarks			:
***********************************************************************************/

FUNC( void, ECUM_CALLOUT_CODE ) EcuM_CheckWakeup( EcuM_WakeupSourceType wakeupSource )
{
    COMPILER_RB_PARAMUNUSED(wakeupSource);
}

/* workaround begin */
//note: the workaround can be removed if the "Phasemodel" is introduced with a cyclical shutdown

/* Finish all NvM orders in the queue
 * --> can be called in case no scheduling is active anymore */
void ProcessAllNvMBlocks(void)
{
    NvM_Rb_StatusType stNvM_en;

    /* If this function is called on many cores at the same time it might not work correctly */
    #if (defined(RBA_SYC_USE_ECUM_SHUTDOWN) || !defined(OS_Shutdown_Seq_Task))
    if(GetCoreID() == OS_CORE_ID_MASTER)
    #endif
    {
        do
        {
            rba_SyC_ShutdownServices_CheckWakeup(); // Check if there was a new wakeup event
            WdgIf_Rb_WatchDogHandle();              // Serve external watchdog
            NvM_MainFunction();                     // Trigger NvM
            (void) NvM_Rb_GetStatus(&stNvM_en);            // Fetch NvM status
            MemIf_Rb_MainFunction();                // Trigger other Mem-Stack main functions
        }
        while((stNvM_en == NVM_RB_STATUS_BUSY) || (MemIf_Rb_GetStatus() == MEMIF_BUSY));
    }
}
/* workaround end */


/**********************************************************************************
  Function name		:	EcuM_StartWakeupSources
  Description		:	This callout shall start the given wakeup source(s) so that they are ready to perform wakeup validation.
  Parameter	(in)	:	wakeupSource.
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:	None
  Remarks			:
***********************************************************************************/

FUNC( void, ECUM_CALLOUT_CODE ) EcuM_StartWakeupSources( EcuM_WakeupSourceType wakeupSource )
{
    COMPILER_RB_PARAMUNUSED(wakeupSource);
}


/**********************************************************************************
  Function name		:	EcuM_StopWakeupSources
  Description		:	This callout shall stop the given wakeup source(s) after unsucessful wakeup validation..
  Parameter	(in)	:	wakeupSource.
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:	None
  Remarks			:
***********************************************************************************/

FUNC( void, ECUM_CALLOUT_CODE ) EcuM_StopWakeupSources( EcuM_WakeupSourceType wakeupSource )
{
    COMPILER_RB_PARAMUNUSED(wakeupSource);
}


/**********************************************************************************
  Function name		:	EcuM_CheckValidation
  Description		:	This callout is called by EcuM to validate Wakeup source. if a valid wakeup is detected it shall send report to EcuM via EcuM_ValidateWakeupEvent.
  Parameter	(in)	:	wakeupSource.
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:	None
  Remarks			:
***********************************************************************************/

FUNC( void, ECUM_CALLOUT_CODE ) EcuM_CheckValidation( EcuM_WakeupSourceType wakeupSource )
{
    COMPILER_RB_PARAMUNUSED(wakeupSource);
}
/**********************************************************************************
  Function name     :   EcuM_SwitchOsAppMode
  Description       :   This will be called from Master and Slave core Init api's. This is required for CalWup functionality.
                        In Master core this will be started after starting all cores
                        In Master and Slave core this will be called just before OS Start.
  Parameter (in)    :   None
  Parameter (inout) :   None
  Parameter (out)   :   None
  Return value      :   None
  Remarks           :
***********************************************************************************/

FUNC(void, ECUM_CALLOUT_CODE) EcuM_SwitchOsAppMode(void)
{

}

#if ECUM_SLEEP_SUPPORT_ENABLE


FUNC( void, ECUM_CALLOUT_CODE )EcuM_SleepActivity (void)
        {

        }


FUNC( void, ECUM_CALLOUT_CODE )EcuM_EnableWakeupSources (EcuM_WakeupSourceType wakeupSource)
        {

    COMPILER_RB_PARAMUNUSED(wakeupSource);

        }


FUNC( void, ECUM_CALLOUT_CODE )EcuM_DisableWakeupSources (EcuM_WakeupSourceType wakeupSource)
        {

    COMPILER_RB_PARAMUNUSED(wakeupSource);

        }
#endif

#define ECUM_STOP_SEC_CALLOUT_CODE
#include "EcuM_Cfg_MemMap.h"

