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
 * \rba_comp rba_SyC_States_Init
 * \ingroup rba_SyC
 * \brief Implementation of system control's Init sub-state-machine
 *
 * \image html rba_SyC_StateMachine_Init.png
 *
 *  @{
 */


#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_States_Init.h"
#include "rba_SyC_Prv_Time.h"
#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "rba_SyC_Environment_Cfg.h"
#include "rba_SyC_Cbk.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_STATES_INIT_MAINFUNCTION_ERROR_NOT_INITIALIZED       (0)           /// Sub-Module States_Init is not initialized
#define RBA_SYC_STATES_INIT_MAINFUNCTION_ERROR_STATE_INVALID         (1)           /// Sub-State States_Init is invalid

#endif

#define RBA_SYC_STATES_INIT_CRITICAL_SECTION_ID    1 // id of critical section
#define RBA_SYC_STATES_INIT_MAX_ITERATIONS              4

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_States_Init_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_Init_States_ten,     AUTOMATIC) rba_SyC_States_Init_Prv_substate     = RBA_SYC_STATES_INIT_NOT_ACTIVE;
#define RBA_SYC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_States_Init_substate_MP;                  /// Sub-State of Init State-Machine
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

static void rba_SyC_States_Init_Prv_CallOnEnterHooks(rba_SyC_States_Init_States_ten next_substate,rba_SyC_States_Init_States_ten substate);

static void rba_SyC_States_Init_Prv_CallOnEnterHooks(rba_SyC_States_Init_States_ten next_substate,rba_SyC_States_Init_States_ten substate)
{
    /* call on-enter hooks */
    if( (next_substate == RBA_SYC_STATES_INIT_STARTUP1) && (substate != RBA_SYC_STATES_INIT_STARTUP1))
    {
        rba_SyC_States_Init_OnEnter_Startup1_Hook();
    }
    if( (next_substate == RBA_SYC_STATES_INIT_STARTUP2) && (substate != RBA_SYC_STATES_INIT_STARTUP2))
    {
        rba_SyC_States_Init_OnEnter_Startup2_Hook();
    }
    if( (next_substate == RBA_SYC_STATES_INIT_STARTUP3) && (substate != RBA_SYC_STATES_INIT_STARTUP3))
    {
        rba_SyC_States_Init_OnEnter_Startup3_Hook();
    }
}


/**
 * \brief Initialize Init sub-state-machine.
 * \ingroup grp_Proc_Init
 *
 * \rba_service_id 30
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Initialization routine for the sub-state machine of Init.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_Init_Init(void)
{
    rba_SyC_States_Init_Prv_substate = RBA_SYC_STATES_INIT_NOT_ACTIVE;
    rba_SyC_States_Init_Prv_isInitialized_b = TRUE;

    /* update measurement points */
    rba_SyC_States_Init_substate_MP = (uint8)rba_SyC_States_Init_Prv_substate;
}


/**
 * \brief Process Init sub-state-machine cyclically.
 *
 *
 * \rba_service_id 31
 * \rba_notreentrant
 * \rba_async
 *
 * \par Description:
 * Main processing of the sub-state machine of Init.
 * \internal Must be scheduled every 10 miliseconds.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_Init_MainFunction(void)
{

    /* variables */
    VAR(rba_SyC_States_States_ten, AUTOMATIC)    state;

    VAR(rba_SyC_States_Init_States_ten, AUTOMATIC) substate;
    VAR(rba_SyC_States_Init_States_ten, AUTOMATIC) next_substate;

    uint8 interation_counter_u8;


    /* check if sub-component is initialized */
    if(rba_SyC_States_Init_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_INIT_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_INIT_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get internal data */
    RBA_SYC_STATES_INIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_INIT_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_Init_Prv_substate;
    }
    RBA_SYC_STATES_INIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_INIT_CRITICAL_SECTION_ID);


    /* get external data */
    state                       = rba_SyC_States_GetCurrentState();


    /* default statements */
    next_substate           = substate;


    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/

    // local loop accelerates processing
    interation_counter_u8 = 0;
    do
    {
        interation_counter_u8++;

        // update substate for 2nd and following loops
        substate = next_substate;

        /* choose next sub-state */
        switch(substate)
        {

            /******************************************************************************************/
            case RBA_SYC_STATES_INIT_NOT_ACTIVE:
            /******************************************************************************************/
            {
                if(state == RBA_SYC_STATES_INIT)
                {
                    next_substate = RBA_SYC_STATES_INIT_INIT;
                }
                else
                {
                    // stay not active
                }
            }
            break;
            /******************************************************************************************/


            /******************************************************************************************/
            case RBA_SYC_STATES_INIT_INIT:
            /******************************************************************************************/
            {
                if(state != RBA_SYC_STATES_INIT)
                {
                    next_substate = RBA_SYC_STATES_INIT_NOT_ACTIVE;
                }
                else if(rba_SyC_States_Init_Init_Done() == TRUE)
                {
                    next_substate = RBA_SYC_STATES_INIT_STARTUP1;
                }
                else
                {
                    // stay in current state
                }
            }
            break;
            /******************************************************************************************/


            /******************************************************************************************/
            case RBA_SYC_STATES_INIT_STARTUP1:
            /******************************************************************************************/
            {
                if(state != RBA_SYC_STATES_INIT)
                {
                    next_substate = RBA_SYC_STATES_INIT_NOT_ACTIVE;
                }
                else if(rba_SyC_States_Init_Startup1_Done() == TRUE)
                {
                    next_substate = RBA_SYC_STATES_INIT_STARTUP2;
                }
                else
                {
                    // stay in current state
                }

                /* call on-leave hook */
                if(next_substate != substate)
                {
                    rba_SyC_States_Init_OnLeave_Startup1_Hook();
                }
            }
            break;
            /******************************************************************************************/


            /******************************************************************************************/
            case RBA_SYC_STATES_INIT_STARTUP2:
            /******************************************************************************************/
            {
                if(state != RBA_SYC_STATES_INIT)
                {
                    next_substate = RBA_SYC_STATES_INIT_NOT_ACTIVE;
                }
                else if(rba_SyC_States_Init_Startup2_Done() == TRUE)
                {
                    next_substate = RBA_SYC_STATES_INIT_STARTUP3;
                }
                else
                {
                    // stay in current state
                }

                /* call on-leave hook */
                if(next_substate != substate)
                {
                    rba_SyC_States_Init_OnLeave_Startup2_Hook();
                }
            }
            break;
            /******************************************************************************************/


            /******************************************************************************************/
            case RBA_SYC_STATES_INIT_STARTUP3:
            /******************************************************************************************/
            {
                if(state != RBA_SYC_STATES_INIT)
                {
                    next_substate = RBA_SYC_STATES_INIT_NOT_ACTIVE;
                }
                else if(rba_SyC_States_Init_Startup3_Done() == TRUE)
                {
                    next_substate = RBA_SYC_STATES_INIT_FINISHED;
                }
                else
                {
                    // stay in current state
                }

                /* call on-leave hook */
                if(next_substate != substate)
                {
                    rba_SyC_States_Init_OnLeave_Startup3_Hook();
                }
            }
            break;
            /******************************************************************************************/


            /******************************************************************************************/
            case RBA_SYC_STATES_INIT_FINISHED:
            /******************************************************************************************/
            {
                if(state != RBA_SYC_STATES_INIT)
                {
                    next_substate = RBA_SYC_STATES_INIT_NOT_ACTIVE;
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
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_INIT_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_INIT_MAINFUNCTION_ERROR_STATE_INVALID);
                #endif
                next_substate = RBA_SYC_STATES_INIT_NOT_ACTIVE;
            }
            break;
            /******************************************************************************************/

        } // end switch


        /*****************************************************************************************
         * Section 3: update and store data
         *****************************************************************************************/
        /* update internal data */
        RBA_SYC_STATES_INIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_INIT_CRITICAL_SECTION_ID);
        {
                rba_SyC_States_Init_Prv_substate = next_substate;
        }
        RBA_SYC_STATES_INIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_INIT_CRITICAL_SECTION_ID);
        // do not use local variables below this line because they are not updated

        /* update measurement points */
        rba_SyC_States_Init_substate_MP = (uint8)rba_SyC_States_Init_Prv_substate;

        rba_SyC_States_Init_Prv_CallOnEnterHooks(next_substate, substate);

    }
    //if there was a change, check again if there would be one more
    while((next_substate != substate) && (interation_counter_u8 <= RBA_SYC_STATES_INIT_MAX_ITERATIONS));

}


/**
 * \brief API to get substate of state Init.
 *
 * \rba_service_id 32
 * \rba_reentrant
 * \rba_sync
 *
 * \return Current state
 *
 * \par Description:
 * API to get substate of state Init.
 */
FUNC(rba_SyC_States_Init_States_ten, AUTOMATIC) rba_SyC_States_Init_GetState(void)
{
    VAR(rba_SyC_States_Init_States_ten, AUTOMATIC) substate;

    /* get internal data */
    RBA_SYC_STATES_INIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_INIT_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_Init_Prv_substate;
    }
    RBA_SYC_STATES_INIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_INIT_CRITICAL_SECTION_ID);

    return substate;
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
