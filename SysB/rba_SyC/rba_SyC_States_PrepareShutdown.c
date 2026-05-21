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
 * \rba_comp rba_SyC_States_PrepareShutdown
 * \ingroup rba_SyC
 * \brief Implementation of system control's PrepareShutdown sub-state-machine
 *
 * \image html rba_SyC_StateMachine_PrepareShutDown.png
 *
 *  @{
 */

#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"
#include "SchM_rba_SyC.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_States_PrepareShutdown.h"
#include "rba_SyC_Prv_User.h"
#include "rba_SyC_Cbk.h"
#include "rba_SyC_Prv_Time.h"
#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "rba_SyC_Environment_Cfg.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_NOT_INITIALIZED               (0)           /// Sub-Module is not initialized
#define RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_STATE_INVALID                 (1)           /// Sub-State PostDrive is invalid
#define RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_FORBIDDEN_CALIBRATION_VALUES  (2)           /// calibrated maximum time is lower then the calibrated minimum time
#define RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_NVM_WRITEBLOCK                (3)           /// Single block write commands to NvM was not successful
#define RBA_SYC_STATES_PREPARESHUTDOWN_CLEARTIMEOUTHISTORY_ERROR_INVALID_INPUT          (0)           /// Invalid input parameters
#define RBA_SYC_STATES_PREPARESHUTDOWN_COPYTIMEOUTHISTORY_ERROR_PARTNAME_INVALID        (0)           /// Invalid Partname

#endif

#define RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID    1 // id of critical secition

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_PrepareShutdown_States_ten, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prv_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
#define RBA_SYC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_PrepareShutdown_Bitfield_t, AUTOMATIC) rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8;        // Variable to store timeout history for Delay
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_PrepareShutdown_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prolongers[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
static VAR(uint8, AUTOMATIC) rba_SyC_States_PrepareShutdown_TimeoutHistoryExecuteOneTime_u8;                                      // Variable to indicate NvM_Read already finished
static uint8 rba_SyC_States_PrepareShutdownProlongerExecuteOneTime_u8;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_States_PrepareShutdown_substate_MP;                                                                                                          // Sub-State of PrepareShutdown State-Machine
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_PrepareShutdown_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prolongers_MP[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];            // Prolongers of PrepareShutdown State-Machine
#endif
VAR(rba_SyC_States_PrepareShutdown_Bitfield_t, AUTOMATIC) rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_MP;                                                        // Measurement Point to indicate PrepareShutdown timeout history Complete
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* prototypes of internal functions */
static FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ShiftZero(void);
static FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prv_CallOnEnterHooks(rba_SyC_States_PrepareShutdown_States_ten next_substate, rba_SyC_States_PrepareShutdown_States_ten substate);

static void rba_SyC_States_PrepareShutdown_Prv_MainFunction_TimeoutHistory(void);



static FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prv_CallOnEnterHooks(rba_SyC_States_PrepareShutdown_States_ten next_substate, rba_SyC_States_PrepareShutdown_States_ten substate)
{
    /* call on-enter hooks */
    if( (next_substate == RBA_SYC_STATES_PREPARE_SHUTDOWN_MAINRELAY) && (substate != RBA_SYC_STATES_PREPARE_SHUTDOWN_MAINRELAY))
    {
        rba_SyC_States_PrepareShutdown_OnEnter_MainRelay_Hook();
    }
    if( (next_substate == RBA_SYC_STATES_PREPARE_SHUTDOWN_DIAGNOSIS) && (substate != RBA_SYC_STATES_PREPARE_SHUTDOWN_DIAGNOSIS))
    {
        rba_SyC_States_PrepareShutdown_OnEnter_Diagnosis_Hook();
    }
    if( (next_substate == RBA_SYC_STATES_PREPARE_SHUTDOWN_STORAGE) && (substate != RBA_SYC_STATES_PREPARE_SHUTDOWN_STORAGE))
    {
        rba_SyC_States_PrepareShutdown_OnEnter_Storage_Hook();
    }

    //detect entering of RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED
    if((next_substate == RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED) && (substate != RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED))
    {
        #ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
        Std_ReturnType          nvmRet_prolongers = E_NOT_OK;
        #endif
        Std_ReturnType          nvmRet_history    = E_NOT_OK;

        // store NvM blocks manually (not via WriteAll)
        #ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
        nvmRet_prolongers = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_SyC_States_PrepareShutdown_Prolongers_Blk, (void*)(rba_SyC_States_PrepareShutdown_Prolongers));
        #endif
        nvmRet_history = NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_SyC_States_TimeoutHistory_Blk, (void*)(rba_SyC_States_TimeoutHistory_au8));

        //check NvM operation request was accepted
        if(    (nvmRet_history    != E_OK)
            #ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
            || (nvmRet_prolongers != E_OK)
            #endif
          )
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_NVM_WRITEBLOCK);
            #endif
        }

    }
}


/**
 * \brief Initialize PrepareShutdown sub-state-machine.
 *
 * \rba_service_id 60
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Initialization routine for the sub-state machine of PrepareShutdown.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_Init(void)
{
    rba_SyC_States_PrepareShutdown_Prv_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
    rba_SyC_States_PrepareShutdown_Prv_isInitialized_b = TRUE;

    /* update measurement points */
    rba_SyC_States_PrepareShutdown_substate_MP = (uint8)rba_SyC_States_PrepareShutdown_Prv_substate;

    /* Update Measurement points of PrepareShutdown Timeout History Bitfields*/
    rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_MP =  rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8;
}


/**
 * \brief Process PrepareShutdown sub-state-machine cyclically.
 *
 * \rba_service_id 61
 * \rba_notreentrant
 * \rba_async
 *
 * \par Description:
 * Main processing of the sub-state machine of PrepareShutdown.
 * \internal Must be scheduled every 10 miliseconds.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_MainFunction(void)
{
    /* variables */
    VAR(rba_SyC_States_States_ten, AUTOMATIC)    state;
    VAR(rba_SyC_Time_Ticks_t,      AUTOMATIC)    elapsed_ticks_of_state;

    VAR(rba_SyC_States_PrepareShutdown_States_ten, AUTOMATIC) substate;
    VAR(rba_SyC_States_PrepareShutdown_States_ten, AUTOMATIC) next_substate;

    VAR(boolean,  AUTOMATIC) timeout_maximum_time = FALSE;
    VAR(boolean,  AUTOMATIC) minimum_time_elapsed = FALSE;

    VAR(boolean, AUTOMATIC) prolong_request;
    VAR(boolean, AUTOMATIC) delay_prepareshutdown_request_b;
    VAR(boolean, AUTOMATIC) shorten_request;

    uint8 prolongers_length_u8;

    /* check if sub-component is initialized */
    if(rba_SyC_States_PrepareShutdown_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get internal data */
    RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_PrepareShutdown_Prv_substate;
    }
    RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);

    /* get external data */
    state                       = rba_SyC_States_GetCurrentState();
    elapsed_ticks_of_state      = rba_SyC_States_GetElapsedTicksOfState(state);

    /* default statements */
    next_substate           = substate;
    timeout_maximum_time    = FALSE;
    minimum_time_elapsed    = FALSE;

    prolong_request                 =  FALSE;
    delay_prepareshutdown_request_b =  FALSE;
    shorten_request                 =  FALSE;



    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/

    // update substate for 2nd and following loops
    substate = next_substate;

    /* process state PrepareShutdown*/
    if(state == RBA_SYC_STATES_PREPARE_SHUTDOWN)
    {
        /* local variables */
        VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC) minimum_time;
        VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC) maximum_time;

        /* get external data relevant only when state is active */
        prolong_request                 = rba_SyC_Prv_User_GetAnyProlong();
        delay_prepareshutdown_request_b = rba_SyC_Prv_User_GetAnyPrepareShutdownDelay();
        shorten_request                 = rba_SyC_Prv_User_GetAnyShorten();

        /* get calibration data */
        minimum_time = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_PrepareShutdown_MinimumTime_C());
        maximum_time = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_PrepareShutdown_MaximumTime_C());

        /* check calibration plausibility */
        if(minimum_time > maximum_time)
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                    (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                    (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_SERVICE_ID,
                    (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_FORBIDDEN_CALIBRATION_VALUES);
            #endif
        }

        /* calculate timeout by maximum time */
        if(elapsed_ticks_of_state > maximum_time)
        {
            timeout_maximum_time = TRUE;

            RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8 = ( rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8 | (uint8)0x01 );
            }
            RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        }

        /* calculate minimum time */
        if(elapsed_ticks_of_state > minimum_time)
        {
            minimum_time_elapsed = TRUE;
        }

        /*Variables moved to NvM block variable*/
        rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_PREPARESHUTDOWN_COMPLETE_BITFIELD_POSITION * RBA_SYC_STATES_PREPARESHUTDOWN_TIMEOUTHISTORY_LENGTH] = rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8;

        /* Update Measurement points of PrepareShutdown Timeout History Bitfields*/
        rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_MP =  rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8;


#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
        /* Update the prongers whenever there is a timeout happens*/
        if((timeout_maximum_time == TRUE) && (substate == RBA_SYC_STATES_PREPARE_SHUTDOWN_DELAY))
        {
            RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
            {
                (void)rba_SyC_User_CopyProlongers (rba_SyC_States_PrepareShutdown_Prolongers, RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS );
                (void)rba_SyC_User_CopyProlongers (rba_SyC_States_PrepareShutdown_Prolongers, RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_PREPARESHUTDOWNSCOPE_DELAYERS );
            }
            RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);

            //Note: NvM blocks are written via NvM_WriteBlock
        }
#endif

    } // end if POSTDRIVE

    rba_SyC_States_PrepareShutdown_Prv_MainFunction_TimeoutHistory();

    /* choose next sub-state */
    switch(substate)
    {
        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE:
        /******************************************************************************************/
        {
            if(state == RBA_SYC_STATES_PREPARE_SHUTDOWN)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_INIT;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
                rba_SyC_States_PrepareShutdown_ClearProlongers( rba_SyC_States_PrepareShutdown_Prolongers,RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH);
#endif
                /*Shift 0 into timeout history bitfields on entering PREPARE_SHUTDOWN*/
                rba_SyC_States_PrepareShutdown_ShiftZero();
            }
            else
            {
                // stay not active
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN_INIT:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_SHUTDOWN)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
            }
            else if(timeout_maximum_time == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED;
            }
            else if(rba_SyC_States_PrepareShutdown_Init_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_MAINRELAY;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN_MAINRELAY:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_SHUTDOWN)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
            }
            else if(timeout_maximum_time == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED;
            }
            else if(rba_SyC_States_PrepareShutdown_MainRelay_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_DIAGNOSIS;
            }
            else
            {
                // stay in current state
            }

            /* call on-leave hook */
            if(next_substate != substate)
            {
                rba_SyC_States_PrepareShutdown_OnLeave_MainRelay_Hook();
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN_DIAGNOSIS:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_SHUTDOWN)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
            }
            else if(timeout_maximum_time == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED;
            }
            else if(rba_SyC_States_PrepareShutdown_Diagnosis_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_STORAGE;
            }
            else
            {
                // stay in current state
            }

            /* call on-leave hook */
            if(next_substate != substate)
            {
                rba_SyC_States_PrepareShutdown_OnLeave_Diagnosis_Hook();
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN_STORAGE:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_SHUTDOWN)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
            }
            else if(timeout_maximum_time == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED;
            }
            else if(rba_SyC_States_PrepareShutdown_Storage_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_DELAY;
            }
            else
            {
                // stay in current state
            }

            /* call on-leave hook */
            if(next_substate != substate)
            {
                rba_SyC_States_PrepareShutdown_OnLeave_Storage_Hook();
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN_DELAY:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_SHUTDOWN)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
            }
            else if(timeout_maximum_time == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED;

            }
            else if(   ((minimum_time_elapsed == TRUE) && (prolong_request == FALSE) && (delay_prepareshutdown_request_b == FALSE))
                     || (shorten_request == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_SHUTDOWN)
            {
                next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
            }
            else
            {
                // do nothing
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
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_ERROR_STATE_INVALID);
            #endif
            next_substate = RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE;
        }
        break;
        /******************************************************************************************/

    } // end switch


    /*****************************************************************************************
     * Section 3: update and store data
     *****************************************************************************************/
    /* update internal data */
    RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    {
        rba_SyC_States_PrepareShutdown_Prv_substate = next_substate;
    }
    RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    // do not use local variables below this line because they are not updated

    /* update measurement points */
    rba_SyC_States_PrepareShutdown_substate_MP = (uint8)rba_SyC_States_PrepareShutdown_Prv_substate;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    for(prolongers_length_u8 = 0 ; prolongers_length_u8 < RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH ; prolongers_length_u8++)
    {
        rba_SyC_States_PrepareShutdown_Prolongers_MP[prolongers_length_u8] = rba_SyC_States_PrepareShutdown_Prolongers[prolongers_length_u8];
    }
#endif

    rba_SyC_States_PrepareShutdown_Prv_CallOnEnterHooks(next_substate, substate);

}


/**
 * Internal function to be called in the MainFunction
 * to clear the timeout history buffer via calibration
 *
 */
static void rba_SyC_States_PrepareShutdown_Prv_MainFunction_TimeoutHistory(void)
{
    static uint8 clear_timeout_history_previous_c = 0;

    if((SchM_CData_rba_SyC_rba_SyC_States_PrepareShutdown_ClearTimeoutIndication_C() == 0x88) && (clear_timeout_history_previous_c == 0x42))
    {
        rba_SyC_States_PrepareShutdown_ClearTimeoutHistory( &rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8   ,RBA_SYC_STATES_PREPARESHUTDOWN_TIMEOUTHISTORY_LENGTH );
    }

    /* Calibration data stored here to retain data for checking in next cycle */

    if((SchM_CData_rba_SyC_rba_SyC_States_PrepareShutdown_ClearTimeoutIndication_C() == 0x42))
    {
        clear_timeout_history_previous_c = SchM_CData_rba_SyC_rba_SyC_States_PrepareShutdown_ClearTimeoutIndication_C();
    }
    else
    {
        clear_timeout_history_previous_c = 0;
    }
}


/**
 * \brief API to get substate of state PrepareShutdown.
 *
 * \rba_service_id 62
 * \rba_reentrant
 * \rba_sync
 *
 * \return Current state
 *
 * \par Description:
 * API to get substate of state PrepareShutdown.
 */
FUNC(rba_SyC_States_PrepareShutdown_States_ten, AUTOMATIC) rba_SyC_States_PrepareShutdown_GetState(void)
{
    rba_SyC_States_PrepareShutdown_States_ten substate;

    RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_PrepareShutdown_Prv_substate;
    }
    RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);

    return substate;
}


/**
 * \brief User API to query if certain sub-state of state PrepareShutdown was already passed
 *
 * \rba_service_id 63
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] substate_ref Enum value of sub-state of PrepareShutdown
 *
 * \retval TRUE Sub-State is already passed
 * \retval FALSE Sub-State is not passed
 *
 * \par Description:
 * API to query if certain sub-state of state PrepareShutdown was already passed
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_StatePassed(rba_SyC_States_PrepareShutdown_States_ten substate_ref)
{
    boolean retval = FALSE;
    rba_SyC_States_PrepareShutdown_States_ten substate;

    RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_PrepareShutdown_Prv_substate;
    }
    RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);


    /* later states have a higer integer number */
    if(substate > substate_ref)
    {
        retval = TRUE;
    }

    return retval;
}

/**
 * \brief User API to copy PrepareShutdown prolonger from SysB to a customer
 *
 * \rba_service_id 64
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] Length_u8  Number of bytes
 * \param[out] MemPtr_pau8  the pointer location to be modified
 *
 * \retval E_OK Copying of prolongers done successfully
 * \retval E_NOT_OK Copying of prolongers not done
 *
 * \par Description:
 * API to copy a PrepareShutdown prolonger information
 * This Function will return E_OK, when no users are configured to prolong.
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_States_PrepareShutdown_CopyProlongers(rba_SyC_User_PrepareShutdown_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8)
{
    Std_ReturnType ReturnVal_u8 = E_NOT_OK;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    uint8 TempLength_u8 = 0;
    if((Length_u8 <= 0) || (Length_u8 > 99) || (MemPtr_pau8 == NULL_PTR))
    {
        ReturnVal_u8 = E_NOT_OK;
    }
    else
    {
        RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        {
            for (TempLength_u8 = 0; TempLength_u8 < Length_u8 ; TempLength_u8++)
            {
                *MemPtr_pau8 = (*MemPtr_pau8) | rba_SyC_States_PrepareShutdown_Prolongers[TempLength_u8];
                MemPtr_pau8++;
            }
        }
        RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);

        ReturnVal_u8 = E_OK;
    }
    return ReturnVal_u8;
#else
    ReturnVal_u8 = E_OK;
    return ReturnVal_u8;
#endif
}
/**
 * \brief API to clear PrepareShutdown prolonger bitfield
 *
 * \rba_service_id 65
 * \rba_reentrant
 * \rba_sync
 *
 *
 * \param[in] Length_u8  Number of bytes
 * \param[out] MemPtr_pau8 The pointer location to be cleared
 *
 * \retval void
 *
 * \par Description:
 * API to clear PrepareShutdown prolonger bitfield
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ClearProlongers(rba_SyC_User_PrepareShutdown_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8)
{
    uint8 TempLength_u8;

    if((Length_u8 <= 0) || (Length_u8 > 99) || (MemPtr_pau8 == NULL_PTR))
    {
        // do nothing.
    }
    else
    {
        RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        {
            for (TempLength_u8 = 0; TempLength_u8 < Length_u8 ; TempLength_u8++)
            {
                *MemPtr_pau8 =  0x00;
                MemPtr_pau8++;
            }
        }
        RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    }
}

/**
 * \brief API to check NvM read back of PrepareShutdown_Prolongers
 *
 * \rba_service_id 66
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * API to check NvM read back of PrepareShutdown_Prolongers
 */

FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ProlongersNvMReadBackCheck(void)
{
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE

    uint8 TempLength_u8;
    NvM_RequestResultType   JobResult;
    Std_ReturnType ReturnVal;

    /*Check for successful read of PrepareShutdown Prolongers block*/
    if(rba_SyC_States_PrepareShutdownProlongerExecuteOneTime_u8 == 0)
    {
        RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        {
            ReturnVal = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_PrepareShutdown_Prolongers_Blk, &JobResult);

            if((ReturnVal == E_OK) && (JobResult == NVM_REQ_OK))
            {
                rba_SyC_States_PrepareShutdownProlongerExecuteOneTime_u8 = 1;
            }
            /* NvM_ReadAll failed and update the PrepareShutdown Prolongers as 0*/
            else
            {
                for (TempLength_u8 = 0; TempLength_u8 < RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH ; TempLength_u8++)
                {
                    rba_SyC_States_PrepareShutdown_Prolongers[TempLength_u8] = 0;
                }
                rba_SyC_States_PrepareShutdownProlongerExecuteOneTime_u8 = 2;
            }
        }
        RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    }
#endif
}

/**
 * \brief User API to copy timeout bitfiled from SysB to consumer
 *
 * \rba_service_id 67
 * \rba_reentrant
 * \rba_sync
 * \param[in] ptr  len_u8     = length of bitfied to be copied
 *                 part_name = Complete
 *
 * \param[out] ptr *mem_ptr = Pointer to a location to copy bitfield
 *
 * \retval E_OK, E_NOT_OK
 *
 * \par Description:
 * API to copy timeout bitfiled from SysB to consumer
 *
 *
 * part_name = 0 : Complete
 */
FUNC(Std_ReturnType, AUTOMATIC)rba_SyC_States_PrepareShutdown_CopyTimeoutHistory (rba_SyC_States_PrepareShutdown_Bitfield_t *Memptr_pu8, uint8 len_u8, rba_SyC_States_PrepareShutdown_timeout_history_ten partname_en)
{

    //local variables
    Std_ReturnType ReturnVal = E_OK;
    uint8 TempLength_u8;

    if((len_u8 <= 0) || (len_u8 > RBA_SYC_STATES_PREPARESHUTDOWN_TIMEOUTHISTORY_LENGTH) || (Memptr_pu8 == NULL_PTR))
    {
        ReturnVal = E_NOT_OK;
    }
    else
    {
        /* Temproary pointer initialization*/
        const uint8* TempPtr_pcu8 = NULL_PTR;
        switch (partname_en)
        {
            case rba_SyC_States_PrepareShutdown_Complete:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtr_pcu8 = &rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8;
            }
            break;
            default:
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_COPYTIMEOUTHISTORY_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_COPYTIMEOUTHISTORY_ERROR_PARTNAME_INVALID);
                #endif
            }
            break;
        }
        RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        {
            for(TempLength_u8 = 0; TempLength_u8 < len_u8; TempLength_u8++)
            {
                if(TempPtr_pcu8 != NULL_PTR)
                {
                    /*timeout history Information for complete PREPAER_SHUTDOWN calculated */
                    *Memptr_pu8 = (*Memptr_pu8 | *TempPtr_pcu8);
                    Memptr_pu8++;
                    TempPtr_pcu8++;
                }
                else
                {
                    //do nothing
                }
            }
        }
        RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        ReturnVal = E_OK;
    }
    return ReturnVal;
}

/**
 * \brief User API to clear timeout history bitfield
 *
 * \rba_service_id 68
 * \rba_reentrant
 * \rba_sync
 * \param[in] ptr len_u8     = length of bitfied to be cleared
 *
 * \param[out] ptr *mem_ptr = Pointer to a location to clear bitfield
 *
 *
 * \retval void
 *
 * \par Description:
 * API to clear timeout history bitfield
 */

FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ClearTimeoutHistory(rba_SyC_States_PrepareShutdown_Bitfield_t *Memptr_pu8, uint8 len_u8)
{
    uint8 TempLength_u8;

    if((len_u8 <= 0) || (len_u8 > RBA_SYC_STATES_PREPARESHUTDOWN_TIMEOUTHISTORY_LENGTH) || (Memptr_pu8 == NULL_PTR))
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_CLEARTIMEOUTHISTORY_SERVICE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPARESHUTDOWN_CLEARTIMEOUTHISTORY_ERROR_INVALID_INPUT);
        #endif
    }
    else
    {
        RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        {
            for (TempLength_u8 = 0; TempLength_u8 < len_u8 ; TempLength_u8++)
            {
                *Memptr_pu8 = 0;
                Memptr_pu8++;
            }
        }
        RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    }
}


/**
 * \brief Internal function to Shift Zero into LSB of timeout history bitfield
 *
 * \rba_service_id 69
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * Internal function to Shift Zero in to LSB of timeout history bitfield
 */

static FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ShiftZero(void)
{
    uint8 BitMask_u8 = 0xFE;
    /*Shift 0 into timeout history bitfields on entering PREPARE_SHUTDOWN*/

    RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
    {
        rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8 = (uint8)((uint8)(rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8 << (uint8)0x01) & BitMask_u8);
    }
    RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);


}


/**
 * \brief Internal function to update timeout history bitfield from once after initialization after NvM_ReadAll
 *
 * \rba_service_id 70
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * Internal function to update bitfield from once after initialization
 */

FUNC(void, AUTOMATIC) rba_SyC_States_PrpareShutDown_ProlongerIndicationReadBack(void)
{
    NvM_RequestResultType   JobResult;
    Std_ReturnType ReturnVal;

    if(rba_SyC_States_PrepareShutdown_TimeoutHistoryExecuteOneTime_u8 == 0)
    {
        /*Check for successful read of timeout history block*/
        ReturnVal = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_TimeoutHistory_Blk, &JobResult);

        if((ReturnVal == E_OK) && (JobResult == NVM_REQ_OK))
        {
            RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8 = rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_PREPARESHUTDOWN_COMPLETE_BITFIELD_POSITION * RBA_SYC_STATES_PREPARESHUTDOWN_TIMEOUTHISTORY_LENGTH];

                rba_SyC_States_PrepareShutdown_TimeoutHistoryExecuteOneTime_u8 = 1;
            }
            RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        }
        /* NvM_ReadAll failed and update the timeout history as 0*/
        else
        {
            RBA_SYC_STATES_PREPARESHUTDOWN_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_u8       = 0;
                rba_SyC_States_PrepareShutdown_TimeoutHistoryExecuteOneTime_u8 = 2;
            }
            RBA_SYC_STATES_PREPARESHUTDOWN_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPARESHUTDOWN_CRITICAL_SECTION_ID);
        }
    }
}
/*! @} */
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
