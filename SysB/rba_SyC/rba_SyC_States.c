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
 * \rba_comp rba_SyC_States
 * \ingroup rba_SyC
 * \brief Implementation of system control's main state-machine
 *
 * \image html rba_SyC_StateMachine.png
 *
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_Cbk.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC_Prv_MeasurementPoints.h"

#include "rba_SyC_ShutdownServices.h"

#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_STATES_INIT_ERROR_STATE_NOT_BOOT            (0)           /// In module States the previous state was not BOOT
#define RBA_SYC_STATES_MAINFUNCTION_ERROR_STATE_INVALID     (0)           /// Previous state is not BOOT
#define RBA_SYC_STATES_MAINFUNCTION_ERROR_NOT_INITIALIZED   (1)           /// Sub-Module is not initialized

#endif

#include "rba_Reset.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define RBA_SYC_STATES_CRITICAL_SECTION_ID 1

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_States_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_States_ten, AUTOMATIC) rba_SyC_States_Prv_CurrentState;                           //current state
static VAR(rba_SyC_States_States_ten, AUTOMATIC) rba_SyC_States_Prv_PreviousState;                          //previous state
static VAR(rba_SyC_States_States_ten, AUTOMATIC) rba_SyC_States_Prv_Last_State;                             //state of last call
static VAR(rba_SyC_States_Times_tst, AUTOMATIC)  rba_SyC_States_Prv_Times[(uint8_least)RBA_SYC_STATES_SHUTDOWN + (uint8_least)1];       //array to store the elapsed time of states (hint: RBA_SYC_STATES_SHUTDOWN must be the last array index)
#define RBA_SYC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_TIMEOUT_HISTORY_SIZE];
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_States_CurrentState_MP;                   /// Current state
VAR(uint8, AUTOMATIC) rba_SyC_States_PreviousState_MP;                  /// Previous state
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint32, AUTOMATIC) rba_SyC_tiBoot_us_MP;                   /// Measurement point to store the time elapsed for BOOT State
VAR(uint32, AUTOMATIC) rba_SyC_tiInit_us_MP;                   /// Measurement point to store the time elapsed for INIT State
VAR(uint32, AUTOMATIC) rba_SyC_tiWait_10ms_MP;                 /// Measurement point to store the time elapsed for WAIT State
VAR(uint32, AUTOMATIC) rba_SyC_tiPrepareDrive_10ms_MP;         /// Measurement point to store the time elapsed for PREPARE DRIVE State
VAR(uint32, AUTOMATIC) rba_SyC_tiDrive_10ms_MP;                /// Measurement point to store the time elapsed for DRIVE State
VAR(uint32, AUTOMATIC) rba_SyC_tiPostDrive_10ms_MP;            /// Measurement point to store the time elapsed for POST DRIVE State
VAR(uint32, AUTOMATIC) rba_SyC_tiPrepareShutdown_10ms_MP;      /// Measurement point to store the time elapsed for PREPARE SHUTDOWN State
VAR(uint32, AUTOMATIC) rba_SyC_tiLastShutdown_us_MP;              /// Measurement point to store the time elapsed for last SHUTDOWN State
#define RBA_SYC_STOP_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"
/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

static void rba_SyC_States_Prv_CallTransitionHooks(rba_SyC_States_States_ten previous_state, rba_SyC_States_States_ten current_state);

static void rba_SyC_States_Prv_CallTransitionHooks(rba_SyC_States_States_ten previous_state, rba_SyC_States_States_ten current_state)
{
    if( (previous_state == RBA_SYC_STATES_INIT) && (current_state == RBA_SYC_STATES_WAIT))
    {
        rba_SyC_States_OnTransition_Init2Wait_Hook();
    }
    else if( (previous_state == RBA_SYC_STATES_PREPARE_DRIVE) && (current_state == RBA_SYC_STATES_DRIVE))
    {
        rba_SyC_States_OnTransition_PrepareDrive2Drive_Hook();
    }
    else if( (previous_state == RBA_SYC_STATES_DRIVE) && (current_state == RBA_SYC_STATES_POSTDRIVE))
    {
        rba_SyC_States_OnTransition_Drive2PostDrive_Hook();
    }
    else if( (previous_state == RBA_SYC_STATES_POSTDRIVE) && (current_state == RBA_SYC_STATES_DRIVE))
    {
        rba_SyC_States_OnTransition_PostDrive2Drive_Hook();
    }
    else if( (previous_state == RBA_SYC_STATES_POSTDRIVE) && (current_state == RBA_SYC_STATES_WAIT))
    {
        rba_SyC_States_OnTransition_PostDrive2Wait_Hook();
    }
    else if( (previous_state == RBA_SYC_STATES_WAIT) && (current_state == RBA_SYC_STATES_PREPARE_SHUTDOWN))
    {
        rba_SyC_States_OnTransition_Wait2PrepareShutdown_Hook();
    }
    else if( (previous_state == RBA_SYC_STATES_PREPARE_SHUTDOWN) && (current_state == RBA_SYC_STATES_SHUTDOWN))
    {
        rba_SyC_States_OnTransition_PrepareShutdown2Shutdown_Hook();
    }
    else
    {
        //no additional hook
    }
}


/**
 * \brief System control runnable for initializing the main state machine.
 * \ingroup grp_Proc_Init
 * \internal Must be called two times at the first of initialization and after the rba_Reset_Monitor_Ini().
 *
 * \rba_service_id 20
 * \rba_notreentrant
 * \rba_sync
 *
 *
 * \rba_example
 * \code
 * #include "rba_SyC_States.h"
 * ...
 * {
 *      ...
 *      rba_SyC_States_Init();
 *      ...
 *
 * }
 * \endcode
 *
 * \note Call will be done in a container and via RTE configuration.
 *
 * \rba_sched_after rba_Reset_Init
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_States_Init(void)
{


/* robustness check: previous state must be BOOT if this function is called
* otherwise something is wrong, e.g. this function was not correctly integrated
*/
    if(rba_SyC_States_Prv_CurrentState == RBA_SYC_STATES_BOOT)
    {

        /* write directly on internal data in initialization
         * therefore protect it e.g. against access from other core
         */
        RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
        {
            /* store start time of INIT */
            rba_SyC_States_Prv_Times[RBA_SYC_STATES_INIT].tiStart_u64 = rba_SyC_Time_GetTicks();
            /* switch to INIT */
            rba_SyC_States_Prv_CurrentState = RBA_SYC_STATES_INIT;
            rba_SyC_States_Prv_PreviousState = RBA_SYC_STATES_BOOT;
        }
        RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

        /* update measurement points */
        rba_SyC_States_CurrentState_MP  = (uint8)rba_SyC_States_Prv_CurrentState;
        rba_SyC_States_PreviousState_MP = (uint8)rba_SyC_States_Prv_PreviousState;

    }

/* robustness check: previous state must be INIT if this function is called
* otherwise something is wrong, e.g. this function was not correctly integrated
*/

    else if(rba_SyC_States_Prv_CurrentState == RBA_SYC_STATES_INIT)
    {
        /* write directly on internal data in initialization
         * therefore protect it e.g. against access from other core
         */
        RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
        {
            /* store times of BOOT */
            rba_SyC_States_Prv_Times[rba_SyC_States_Prv_PreviousState].tiStart_u64 = (rba_SyC_Time_HiRes_Ticks_t)rba_Reset_ApplEnv_st.TiStampCurr_u64;
            rba_SyC_States_Prv_Times[rba_SyC_States_Prv_PreviousState].tiDuration_u64 = (rba_SyC_States_Prv_Times[RBA_SYC_STATES_INIT].tiStart_u64 - (rba_SyC_Time_HiRes_Ticks_t)rba_Reset_ApplEnv_st.TiStampCurr_u64);
            rba_SyC_States_Prv_isInitialized_b = TRUE;

        }
        RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

        /*update measurement point to store the time elapsed for boot state*/
        rba_SyC_tiBoot_us_MP = rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_States_Prv_Times[rba_SyC_States_Prv_PreviousState].tiDuration_u64);

    } // end if

    else
    {
        /* Error: Previous state was not BOOT */
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_INIT_SERVICE_ID,
                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_INIT_ERROR_STATE_NOT_BOOT);
        #endif
    } // end else

} // end runnable


/**
 * \brief System control entity which processes the main statemachine.
 * \ingroup grp_Proc_Cycl
 * \internal Must be scheduled every 10 miliseconds.
 *
 * \rba_service_id 21
 * \rba_notreentrant
 * \rba_async
 *
 *
 * \rba_example
 * \code
 * #include "rba_SyC_States.h"
 * ...
 * {
 *      ...
 *      rba_SyC_States_MainFunction();
 *      ...
 *
 * }
 * \endcode
 *
 * \note Call will be done in a container and via RTE configuration.
 *
 * \rba_req RBA_SYC_7100
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_States_MainFunction(void)
{

    /* variables */
    rba_SyC_States_States_ten current_state;    // current state
    rba_SyC_States_States_ten previous_state;   // previous state
    rba_SyC_States_States_ten next_state;       // calculated next state
    rba_SyC_States_States_ten last_state;       // state of last call (e.g. last 10 ms raster)
                                                // hint: needed in conjuction with current_state to detect a edge of state channge

    rba_SyC_Time_Ticks_t   time_of_start;      // time when the current state became active in ticks
    rba_SyC_Time_Ticks_t   current_time;       // time since ECU is running in ticks
    rba_SyC_Time_Ticks_t   current_duration;   // time how long the current state is active in ticks
    rba_SyC_Time_Ticks_t   previous_duration;  // time how long the previous state is active in ticks

    boolean                 transition_detected_b;


    /* check if sub-component is initialized */
    if(rba_SyC_States_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get internal data */
    RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
    {
        current_state       = rba_SyC_States_Prv_CurrentState;
        time_of_start       = rba_SyC_States_Prv_Times[current_state].tiStart_u64;
        current_duration    = rba_SyC_States_Prv_Times[current_state].tiDuration_u64;

        previous_state      = rba_SyC_States_Prv_PreviousState;
        last_state          = rba_SyC_States_Prv_Last_State;
        previous_duration   = rba_SyC_States_Prv_Times[previous_state].tiDuration_u64;

    }
    RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

    /* get external data */
    current_time = rba_SyC_Time_GetTicks();

    /* default statement */
    next_state              = current_state;
    transition_detected_b   = FALSE;


    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/
    /* calculate duration */
    current_duration = current_time - time_of_start;

    /* calculate next state */
    switch(current_state)
    {

        /******************************************************************************************/
        case RBA_SYC_STATES_INIT:
        /******************************************************************************************/
        {
            /* calculate next state */
            if(rba_SyC_States_InitFinished() == TRUE)
            {
                next_state = RBA_SYC_STATES_WAIT;
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_WAIT:
        /******************************************************************************************/
        {
            if(rba_SyC_States_RequestDrive() == TRUE)
            {
                next_state = RBA_SYC_STATES_PREPARE_DRIVE;
            }
            else if(rba_SyC_States_WaitFinished() == TRUE)
            {
                next_state = RBA_SYC_STATES_PREPARE_SHUTDOWN;
            }
            else
            {
                // stay in current state
            }

            /* call on-leave hook */
            if(next_state != current_state)
            {
                rba_SyC_States_OnLeave_Wait_Hook();
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_DRIVE:
        /******************************************************************************************/
        {
            if(rba_SyC_States_PrepareDriveFinished() == TRUE)
            {
               next_state = RBA_SYC_STATES_DRIVE;
            }
            else if(rba_SyC_States_DriveReleased() == TRUE)
            {
                next_state = RBA_SYC_STATES_WAIT;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_DRIVE:
        /******************************************************************************************/
        {
            /* calculate next state */
            if(rba_SyC_States_RequestDrive() == FALSE)
            {
                if(rba_SyC_States_DriveReleased() == TRUE)
                {
                    next_state = RBA_SYC_STATES_POSTDRIVE;
                }
            }

            /* call on-enter hook */
            if(last_state != current_state)
            {
                rba_SyC_States_OnEnter_Drive_Hook();
            }

            /* call on-leave hook */
            if(next_state != current_state)
            {
                rba_SyC_States_OnLeave_Drive_Hook();
            }

        } // end case
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE:
        /******************************************************************************************/
        {
            /* calculate next state */
            if(rba_SyC_States_RequestDrive() == TRUE)
            {
                next_state = RBA_SYC_STATES_DRIVE;
            }
            else if(rba_SyC_States_PostDriveFinished() == TRUE)
            {
                next_state = RBA_SYC_STATES_WAIT;
            }
            else
            {
                // stay in current state
            }

            /* call on-leave hook */
            if(next_state != rba_SyC_States_Prv_CurrentState)
            {
                rba_SyC_States_OnLeave_Postdrive_Hook();
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN:
        /******************************************************************************************/
        {
            /* calculate next state */
            if(rba_SyC_States_RequestDrive() == TRUE)
            {
                rba_SyC_States_PrepareShutdown_RequestDrive_Reset();
            }
            else if(rba_SyC_States_RequestWait() == TRUE)
            {
                rba_SyC_States_PrepareShutdown_RequestWait_Reset();
            }
            else if(rba_SyC_States_PrepareShutdownFinished() == TRUE)
            {
                next_state = RBA_SYC_STATES_SHUTDOWN;
            }
            else
            {
                // stay in current state
            }

            /* call on-enter hook */
            if(last_state != current_state)
            {
                rba_SyC_States_OnEnter_PrepareShutdown_Hook();
            }

            /* call on-leave hook */
            if(next_state != rba_SyC_States_Prv_CurrentState)
            {
                rba_SyC_States_OnLeave_PrepareShutdown_Hook();
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_SHUTDOWN:
        /******************************************************************************************/
        {
            /* calculate next state */
            if(rba_SyC_States_RequestDrive() == TRUE)
            {
                rba_SyC_States_Shutdown_RequestDrive_Reset();
            }
            else if(rba_SyC_States_RequestWait() == TRUE)
            {
                rba_SyC_States_Shutdown_RequestWait_Reset();
            }
            else
            {
                rba_SyC_States_Shutdown_Hook();
            }

        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        default:
        /******************************************************************************************/
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_MAINFUNCTION_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_MAINFUNCTION_ERROR_STATE_INVALID);
            #endif
            next_state = RBA_SYC_STATES_INIT;

        }
        break;
        /******************************************************************************************/
    } // end switch

    /* calculate data to be updated */
    last_state = current_state;
    if(next_state != current_state)
    {
        transition_detected_b = TRUE;

        previous_state    = current_state;
        current_state     = next_state;
        time_of_start     = current_time;
        previous_duration = current_duration;
        current_duration  = 0;
    }

    /*****************************************************************************************
     * Section 3: update and store data
     *****************************************************************************************/
    /* update internal data */
    RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
    {
        rba_SyC_States_Prv_Times[current_state].tiDuration_u64      = current_duration;
        rba_SyC_States_Prv_Last_State                               = last_state;

        /* optimization */
        if(transition_detected_b == TRUE)
        {
            rba_SyC_States_Prv_CurrentState                             = current_state;
            rba_SyC_States_Prv_Times[current_state].tiStart_u64         = time_of_start;
            rba_SyC_States_Prv_PreviousState                            = previous_state;
            rba_SyC_States_Prv_Times[previous_state].tiDuration_u64     = previous_duration;
        }
    }
    RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

    /* update measurement points */
    rba_SyC_States_CurrentState_MP = (uint8)rba_SyC_States_Prv_CurrentState;
    rba_SyC_States_PreviousState_MP = (uint8)rba_SyC_States_Prv_PreviousState;

    /*update measurement points related to times of states*/
    switch (current_state)
    {
        case RBA_SYC_STATES_INIT:
        {
            rba_SyC_tiInit_us_MP = rba_SyC_Time_HiRes_ConvertTicksTo1Us(rba_SyC_States_Prv_Times[current_state].tiDuration_u64);
            break;
        }

        case RBA_SYC_STATES_WAIT:
        {
            rba_SyC_tiWait_10ms_MP = rba_SyC_Time_ConvertTicksTo10Ms(rba_SyC_States_Prv_Times[current_state].tiDuration_u64);

            /*update the last shutdown time in wait state. This is done in wait state because NvM Read all will be finished before entering wait state */
            rba_SyC_tiLastShutdown_us_MP = rba_SyC_ShutdownServices_GetTimestamp();
            break;
        }

        case RBA_SYC_STATES_PREPARE_DRIVE:
        {
            rba_SyC_tiPrepareDrive_10ms_MP = rba_SyC_Time_ConvertTicksTo10Ms(rba_SyC_States_Prv_Times[current_state].tiDuration_u64);
            break;
        }

        case RBA_SYC_STATES_DRIVE:
        {
            rba_SyC_tiDrive_10ms_MP = rba_SyC_Time_ConvertTicksTo10Ms(rba_SyC_States_Prv_Times[current_state].tiDuration_u64);
            break;
        }

        case RBA_SYC_STATES_POSTDRIVE:
        {
            rba_SyC_tiPostDrive_10ms_MP = rba_SyC_Time_ConvertTicksTo10Ms(rba_SyC_States_Prv_Times[current_state].tiDuration_u64);
            break;
        }

        case RBA_SYC_STATES_PREPARE_SHUTDOWN:
        {
            rba_SyC_tiPrepareShutdown_10ms_MP = rba_SyC_Time_ConvertTicksTo10Ms(rba_SyC_States_Prv_Times[current_state].tiDuration_u64);
            break;
        }

        default:
        {
            break;
        }
    }

    /* --- call transition hooks begin --- */
    // hint: they have to be updated after writing state back to internal data to reduce race conditions */

    if(transition_detected_b == TRUE)
    {
        rba_SyC_States_Prv_CallTransitionHooks(previous_state, current_state);
    }
    /* --- call transition hooks end --- */

    // do not use local variables below this line because they are not updated

}




/**
 * \brief Get the current state of system control's main statemachine.
 *
 * \rba_service_id 22
 * \rba_reentrant
 * \rba_sync
 *
 * \return Current state
 *
 * \par Description:
 * Get the current state of system control's main statemachine.
 *
 * \rba_example
 * \code
 * #include "rba_SyC_States.h"
 * ...
 * {
 *      ...
 *      if(rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_DRIVE)
 *      {
 *          ...
 *      }
 *      else if(rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_POSTDRIVE)
 *      {
 *          ...
 *      }
 *
 *      ...
 *
 * }
 * \endcode
 *
 * \warning This API is only to be allowed to be called by BSW components including.
 * \note Communication between BSW and ASW is only allowed by RTE ports!
 */
FUNC(rba_SyC_States_States_ten, AUTOMATIC) rba_SyC_States_GetCurrentState(void)
{
    rba_SyC_States_States_ten state;

    RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
    {
        state = rba_SyC_States_Prv_CurrentState;
    }
    RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

    return state;
}


/**
 * \brief Get the previous state of system control's main statemachine.
 *
 * \rba_service_id 23
 * \rba_reentrant
 * \rba_sync
 *
 *
 * \return Previous state
 *
 * \par Description:
 * Get the previous state of system control's main statemachine.
 *
 * \rba_example
 * \code
 * #include "rba_SyC_States.h"
 * ...
 * {
 *      ...
 *      if(rba_SyC_States_GetPreviousState() == RBA_SYC_STATES_DRIVE)
 *      {
 *          ...
 *      }
 *      else if(rba_SyC_States_GetPreviousState() == RBA_SYC_STATES_POSTDRIVE)
 *      {
 *          ...
 *      }
 *
 *      ...
 *
 * }
 * \endcode
 *
 * \warning This API is not public . It is only allowed to be called by package SysA.
 * \note Communication between BSW and ASW is only allowed by RTE ports!
 */
FUNC(rba_SyC_States_States_ten, AUTOMATIC) rba_SyC_States_GetPreviousState(void)
{
    rba_SyC_States_States_ten state;

    RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
    {
        state = rba_SyC_States_Prv_PreviousState;
    }
    RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

    return state;
}


/**
 * \brief Get the elapsed time of a certain state.
 *
 * If the state is the current state, the time is counting up while reading.
 * If the state is not the current state, the time is the last duration of the state.
 *
 * \rba_service_id 24
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] state State of which the elapsed time shall be returned.
 *
 * \return Elapsed time in milliseconds
 *
 * \rba_example
 * Do some action if we are at least 14 seconds in postdrive:
 * \code
 * #include "rba_SyC_States.h"
 * ...
 * {
 *      ...
 *      if(rba_SyC_States_GetCurrentState() == RBA_SYC_STATES_POSTDRIVE)
 *      {
 *          if(rba_SyC_States_GetElapsedTimeOfState(RBA_SYC_STATES_POSTDRIVE > 14000)
 *          {
 *              ...
 *          }
 *      }
 *      ...
 *
 * }
 * \endcode
 *
 * \warning This API is not public . It is only allowed to be called by package SysA.
 * \note Communication between BSW and ASW is only allowed by RTE ports!
 */
FUNC(rba_SyC_Time_10ms_t, AUTOMATIC) rba_SyC_States_GetElapsedTimeOfState(rba_SyC_States_States_ten state)
{
    rba_SyC_Time_10ms_t elapsed_time;

    RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
    {
        elapsed_time = rba_SyC_Time_ConvertTicksTo10Ms(rba_SyC_States_Prv_Times[state].tiDuration_u64);
    }
    RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

    return elapsed_time;
}


/**
 * \brief API to get the informations consitently
 *
 * \rba_service_id 25
 * \rba_reentrant
 * \rba_sync
 *
 * \param[out] current_state Current State
 * \param[out] previous_state Previous State
 * \param[out] current_time Elapsed time of current state
 *
 * Get current and previous state as well as time of current state at the same time to ensure data consitency.
 *
 */
FUNC(void, AUTOMATIC) rba_SyC_States_GetStatesAndTime(rba_SyC_States_States_ten* const current_state,
                                                      rba_SyC_States_States_ten* const previous_state,
                                                      rba_SyC_Time_10ms_t*       const current_time    )
{
    RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
    {
        *current_state  = rba_SyC_States_Prv_CurrentState;
        *previous_state = rba_SyC_States_Prv_PreviousState;
        *current_time   = rba_SyC_Time_ConvertTicksTo10Ms(rba_SyC_States_Prv_Times[rba_SyC_States_Prv_CurrentState].tiDuration_u64);
    }
    RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
}


/**
 * \brief Get the elapsed time in ticks of a certain state.
 *
 * If the state is the current state, the time is counting up while reading.
 * If the state is not the current state, the time is the last duration of the state.
 *
 * \rba_service_id 26
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] state State of which the elapsed time shall be returned.
 *
 * \return Elapsed time in ticks
 *
 *
 * \warning This API is not public . It is only allowed to be called by package SysA.
 * \note Communication between BSW and ASW is only allowed by RTE ports!
 */
FUNC(rba_SyC_Time_Ticks_t, AUTOMATIC) rba_SyC_States_GetElapsedTicksOfState(rba_SyC_States_States_ten state)
{
    rba_SyC_Time_Ticks_t elapsed_ticks;

    RBA_SYC_STATES_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);
    {
        elapsed_ticks = rba_SyC_States_Prv_Times[state].tiDuration_u64;
    }
    RBA_SYC_STATES_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_CRITICAL_SECTION_ID);

    return elapsed_ticks;
}


#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
