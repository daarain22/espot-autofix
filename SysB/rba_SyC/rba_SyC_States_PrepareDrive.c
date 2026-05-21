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
 * \rba_comp rba_SyC_States_PrepareDrive
 * \ingroup rba_SyC
 * \brief Implementation of system control's PrepareDrive sub-state-machine
 *
 * \image html rba_SyC_StateMachine_PrepareDrive.png
 *
 *  @{
 */


#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_States_PrepareDrive.h"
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
#define RBA_SYC_STATES_PREPAREDRIVE_MAINFUNCTION_ERROR_NOT_INITIALIZED       (0)           /// Sub-Module PrepareDrive is not initialized
#define RBA_SYC_STATES_PREPAREDRIVE_MAINFUNCTION_ERROR_STATE_INVALID         (1)           /// Sub-State PrepareDrive is invalid


#endif

#define RBA_SYC_STATES_PREPAREDRIVE_CRITICAL_SECTION_ID    1 // id of critical secition
#define RBA_SYC_STATES_PREPAREDRIVE_MAX_ITERATIONS      0


/* private data */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_States_PrepareDrive_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_PrepareDrive_States_ten, AUTOMATIC) rba_SyC_States_PrepareDrive_Prv_substate = RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE;
#define RBA_SYC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_States_PrepareDrive_substate_MP;                  /// Sub-State of PrepareDrive State-Machine
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/**
 * \brief Initialize PrepareDrive sub-state-machine.
 * \ingroup grp_Proc_Init
 *
 * \rba_service_id 50
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Initialization routine for the sub-state machine of PrepareDrive.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareDrive_Init(void)
{
    rba_SyC_States_PrepareDrive_Prv_substate = RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE;
    rba_SyC_States_PrepareDrive_Prv_isInitialized_b = TRUE;

    /* update measurement points */
    rba_SyC_States_PrepareDrive_substate_MP = (uint8)rba_SyC_States_PrepareDrive_Prv_substate;
}


/**
 * \brief Process PrepareDrive sub-state-machine cyclically.
 * \ingroup grp_Proc_Cycl
 *
 * \rba_service_id 51
 * \rba_notreentrant
 * \rba_async
 *
 * \par Description:
 * Main processing of the sub-state machine of PrepareDrive.
 * \internal Must be scheduled every 10 miliseconds.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareDrive_MainFunction(void)
{
    /* variables */
    VAR(rba_SyC_States_States_ten, AUTOMATIC)    state;

    VAR(rba_SyC_States_PrepareDrive_States_ten, AUTOMATIC) substate;
    VAR(rba_SyC_States_PrepareDrive_States_ten, AUTOMATIC) next_substate;


    /* check if sub-component is initialized */
    if(rba_SyC_States_PrepareDrive_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPAREDRIVE_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPAREDRIVE_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get internal data */
    RBA_SYC_STATES_PREPAREDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPAREDRIVE_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_PrepareDrive_Prv_substate;
    }
    RBA_SYC_STATES_PREPAREDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPAREDRIVE_CRITICAL_SECTION_ID);

    /* get external data */
    state                       = rba_SyC_States_GetCurrentState();

    /* get calibration data */
    // currently no calibration

    /* default statements */
    next_substate = substate;


    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/
    /* process sub-state */
    if(state == RBA_SYC_STATES_PREPARE_DRIVE)
    {
        // currently nothing
    }


    // update substate for 2nd and following loops
    substate = next_substate;

    /* choose next sub-state */
    switch(substate)
    {

        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE:
        /******************************************************************************************/
        {
            if(state == RBA_SYC_STATES_PREPARE_DRIVE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_DRIVE_INIT;
            }
            else
            {
                // stay not active
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_DRIVE_INIT:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_DRIVE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE;
            }
            else if(rba_SyC_States_PrepareDrive_Init_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_DRIVE_MAINRELAY;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_DRIVE_MAINRELAY:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_DRIVE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE;
            }
            else if(rba_SyC_States_PrepareDrive_MainRelay_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_DRIVE_FINISHED;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_PREPARE_DRIVE_FINISHED:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_PREPARE_DRIVE)
            {
                next_substate = RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE;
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
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPAREDRIVE_MAINFUNCTION_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_PREPAREDRIVE_MAINFUNCTION_ERROR_STATE_INVALID);
            #endif
            next_substate = RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE;
        }
        break;
        /******************************************************************************************/

    } // end switch


    /*****************************************************************************************
     * Section 3: update and store data
     *****************************************************************************************/
    /* update internal data */
    RBA_SYC_STATES_PREPAREDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPAREDRIVE_CRITICAL_SECTION_ID);
    {
            rba_SyC_States_PrepareDrive_Prv_substate = next_substate;
    }
    RBA_SYC_STATES_PREPAREDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPAREDRIVE_CRITICAL_SECTION_ID);
    // do not use local variables below this line because they are not updated

    /* update measurement points */
    rba_SyC_States_PrepareDrive_substate_MP = (uint8)rba_SyC_States_PrepareDrive_Prv_substate;

}


/**
 * \brief API to get substate of state PrepareDrive.
 *
 * \rba_service_id 52
 * \rba_reentrant
 * \rba_sync
 *
 * \return Current substate
 *
 * \par Description:
 * API to get substate of state PrepareDrive.
 */
FUNC(rba_SyC_States_PrepareDrive_States_ten, AUTOMATIC)  rba_SyC_States_PrepareDrive_GetState(void)
{
    rba_SyC_States_PrepareDrive_States_ten substate;

    RBA_SYC_STATES_PREPAREDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_PREPAREDRIVE_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_PrepareDrive_Prv_substate;
    }
    RBA_SYC_STATES_PREPAREDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_PREPAREDRIVE_CRITICAL_SECTION_ID);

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
