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
 * \rba_comp rba_SyC_States_Wait
 * \ingroup rba_SyC
 * \brief Implementation of system control's Wait sub-state-machine
 *
 * \image html rba_SyC_StateMachine_Wait.png
 *
 *  @{
 */


#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"
#include "SchM_rba_SyC.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_States_Wait.h"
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
#define RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_NOT_INITIALIZED                    (0)           /// Sub-Module States_Waitis not initialized
#define RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_STATE_INVALID                      (1)           /// Sub-State States_Wait is invalid
#define RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_DELAY_TIME_TOO_SMALL               (2)           /// The calibrated time for Delay_timeout has to be larger then the minimum calibrated time
#define RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_TIMESTAMP_ZERO                     (3)           /// Timestamp for timeout calculation is zero
#define RBA_SYC_STATES_WAIT_CLEARTIMEOUTHISTORY_ERROR_INVALID_INPUT               (0)           /// Invalid input parameters
#define RBA_SYC_STATES_WAIT_COPYTIMEOUTHISTORY_ERROR_PARTNAME_INVALID             (0)           /// Invalid Partname

#endif

#define RBA_SYC_STATES_WAIT_DEBUG 0 //for local debugging

#define RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID    1 // id of critical section


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_States_Wait_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_Wait_States_ten,     AUTOMATIC) rba_SyC_States_Wait_Prv_substate     = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
static VAR(rba_SyC_States_Wait_Callback_tpfct, AUTOMATIC) rba_SyC_States_Wait_Prv_nwm_callback = RBA_SYC_FCN_NULL_PTR_B_V;
#define RBA_SYC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
static VAR(uint8, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryExecuteOneTime_u8;                          // Variable to indicate NvM_Read already finished
static uint8 rba_SyC_States_WaitProlongerExecuteOneTime_u8;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryProlong_u8;        // Variable to store timeout history for Prolong
static VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryNetwork_u8;        // Variable to store timeout history for Network
static VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryDelay_u8;          // Variable to store timeout history for Delay
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_Wait_State_Prolongers_t, AUTOMATIC) rba_SyC_States_Wait_Prolongers[RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH];
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_States_Wait_substate_MP;                                                                                          /// Sub-State of Wait State-Machine
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_Wait_State_Prolongers_t, AUTOMATIC) rba_SyC_States_Wait_Prolongers_MP[RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH];                  /// Prolongers of Wait State-Machine
#endif
VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryProlong_MP;        // Measurement Point to indicate Wait timeout history for Prolong
VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryNetwork_MP;        // Measurement Point to indicate Wait timeout history for Network
VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryDelay_MP;          // Measurement Point to indicate Wait timeout history for Delay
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
static FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ShiftZero(void);
static void rba_SyC_States_Wait_Prv_UpdateTimeoutHistory(rba_SyC_States_Wait_States_ten substate,boolean timeout_prolong_time_b,boolean timeout_network_time_b,boolean timeout_delay_time_b, boolean timeout_maximum_time_b);


static void rba_SyC_States_Wait_Prv_UpdateTimeoutHistory(rba_SyC_States_Wait_States_ten substate,boolean timeout_prolong_time_b,boolean timeout_network_time_b,boolean timeout_delay_time_b, boolean timeout_maximum_time_b)
{
    #ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    /* Update the prongers whenever there is a timeout happens*/
    if( ((timeout_prolong_time_b == TRUE) || (timeout_maximum_time_b == TRUE)) && (substate == RBA_SYC_STATES_WAIT_PROLONG) )
    {
        RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_Wait_Prolongers, RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS );
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_Wait_Prolongers, RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_WAITSCOPE_PROLONGERS );
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);

        (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_Wait_Prolongers_Blk, TRUE);
    }
    /* Update the prongers whenever there is a timeout happens*/
    if( ((timeout_delay_time_b == TRUE) || (timeout_maximum_time_b == TRUE)) && (substate == RBA_SYC_STATES_WAIT_DELAY) )
    {
        RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_Wait_Prolongers, RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS );
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_Wait_Prolongers, RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_WAITSCOPE_DELAYERS );
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);

        (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_Wait_Prolongers_Blk, TRUE);
    }
    #endif


    /*Update timoeut history*/
    if(  (timeout_prolong_time_b == TRUE) || (timeout_maximum_time_b == TRUE) )
    {
        if(        (substate == RBA_SYC_STATES_WAIT_INIT)
                || (substate == RBA_SYC_STATES_WAIT_PROLONG) )
        {
            RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_Wait_TimeoutHistoryProlong_u8 = (uint8)( rba_SyC_States_Wait_TimeoutHistoryProlong_u8 | (uint8)0x01 );
            }
            RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        }
    }

    if(((timeout_network_time_b == TRUE) || (timeout_maximum_time_b == TRUE)) && (substate == RBA_SYC_STATES_WAIT_NETWORK))
    {
        RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            rba_SyC_States_Wait_TimeoutHistoryNetwork_u8 = (uint8)( rba_SyC_States_Wait_TimeoutHistoryNetwork_u8 | (uint8)0x01 );
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    }

    if(( (timeout_delay_time_b == TRUE) || (timeout_maximum_time_b == TRUE)) && (substate == RBA_SYC_STATES_WAIT_DELAY))
    {
            RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_Wait_TimeoutHistoryDelay_u8 = (uint8)( rba_SyC_States_Wait_TimeoutHistoryDelay_u8 | (uint8)0x01 );
            }
            RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    }

    /*Variables moved to NvM block variable*/
    rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_WAIT_PROLONG_BITFIELD_POSITION * RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH] = rba_SyC_States_Wait_TimeoutHistoryProlong_u8;
    rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_WAIT_NETWORK_BITFIELD_POSITION * RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH] = rba_SyC_States_Wait_TimeoutHistoryNetwork_u8;
    rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_WAIT_DELAY_BITFIELD_POSITION * RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH]   = rba_SyC_States_Wait_TimeoutHistoryDelay_u8;

    /* Update Measurement points of Wait Timeout History Bitfields*/
    rba_SyC_States_Wait_TimeoutHistoryProlong_MP  =  rba_SyC_States_Wait_TimeoutHistoryProlong_u8;
    rba_SyC_States_Wait_TimeoutHistoryNetwork_MP  =  rba_SyC_States_Wait_TimeoutHistoryNetwork_u8;
    rba_SyC_States_Wait_TimeoutHistoryDelay_MP    =  rba_SyC_States_Wait_TimeoutHistoryDelay_u8;
}

/**
 * \brief Initialize Wait sub-state-machine.
 * \ingroup grp_Proc_Init
 *
 * \rba_service_id 40
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Initialization routine for the sub-state machine of Wait.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_Init(void)
{
    rba_SyC_States_Wait_Prv_substate = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
    rba_SyC_States_Wait_Prv_isInitialized_b = TRUE;

    /* update measurement points */
    rba_SyC_States_Wait_substate_MP = (uint8)rba_SyC_States_Wait_Prv_substate;

    /* Update Measurement points of Wait Timeout History Bitfields*/
    rba_SyC_States_Wait_TimeoutHistoryProlong_MP  =  rba_SyC_States_Wait_TimeoutHistoryProlong_u8;
    rba_SyC_States_Wait_TimeoutHistoryNetwork_MP  =  rba_SyC_States_Wait_TimeoutHistoryNetwork_u8;
    rba_SyC_States_Wait_TimeoutHistoryDelay_MP    =  rba_SyC_States_Wait_TimeoutHistoryDelay_u8;
}


/**
 * \brief Process Wait sub-state-machine cyclically.
 *
 * \rba_service_id 41
 * \rba_notreentrant
 * \rba_async
 *
 * \par Description:
 * Main processing of the sub-state machine of Wait.
 * \internal Must be scheduled every 10 miliseconds.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_MainFunction(void)
{
    /* constants */
    CONST(rba_SyC_Time_Ticks_t, AUTOMATIC) prolong_chance_cu32 = rba_SyC_Time_ConvertMsToTicks(1000); /* time in 10 ms */

    /* variables */
    VAR(rba_SyC_States_States_ten, AUTOMATIC)   state;
    VAR(rba_SyC_States_Wait_States_ten, AUTOMATIC) substate;
    VAR(rba_SyC_States_Wait_States_ten, AUTOMATIC) next_substate;

#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,  AUTOMATIC) elapsed_ticks_prolong;

#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,  AUTOMATIC) elapsed_ticks_network;

#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,  AUTOMATIC) elapsed_ticks_delay;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,  AUTOMATIC) elapsed_ticks_wait;

#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      prolong_ticks_c;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      network_ticks_c;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      delay_ticks_c;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      minimum_ticks_c;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      maximum_ticks_c;

    static VAR(rba_BswSrv_uint64, AUTOMATIC) timestamp_ticks_prolong;
    static VAR(rba_BswSrv_uint64, AUTOMATIC) timestamp_ticks_network;
    static VAR(rba_BswSrv_uint64, AUTOMATIC) timestamp_ticks_delay;
    static VAR(rba_BswSrv_uint64, AUTOMATIC) timestamp_ticks_maximum;
    static VAR(rba_BswSrv_uint64, AUTOMATIC) timestamp_ticks_minimum;

#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(boolean,  AUTOMATIC) timeout_maximum_time_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(boolean,  AUTOMATIC) minimum_time_elapsed_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(boolean,  AUTOMATIC) timeout_prolong_time_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(boolean,  AUTOMATIC) timeout_network_time_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
            VAR(boolean,  AUTOMATIC) timeout_delay_time_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) prolong_request_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) shorten_request_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) prolong_wait_request_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) delay_wait_request_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) shorten_wait_request_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) ignorenetwork_wait_request_b;
#if(RBA_SYC_STATES_WAIT_DEBUG == 1)
    static
#endif
    VAR(boolean,  AUTOMATIC) prolong_chance_elapsed_b;


    static uint8 clear_timeout_history_previous_c = 0;
    uint8 prolongers_length_u8;



    /* check if sub-component is initialized */
    if(rba_SyC_States_Wait_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get internal data */
    RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_Wait_Prv_substate;
    }
    RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);

    /* get external data */
    state                         = rba_SyC_States_GetCurrentState();

    /* get calibration data */
    prolong_ticks_c   = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_Wait_Prolong_Timeout_C());
    network_ticks_c   = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_Wait_Network_Timeout_C());
    delay_ticks_c     = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_Wait_Delay_Timeout_C());
    minimum_ticks_c   = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_Wait_MinimumTime_C());

    /*calculation of maximum time*/
    maximum_ticks_c   = (prolong_ticks_c + network_ticks_c + delay_ticks_c);

    /* default statements */
    next_substate             = substate;
    elapsed_ticks_prolong     = 0;
    elapsed_ticks_network     = 0;
    elapsed_ticks_delay       = 0;
    timeout_prolong_time_b    = FALSE;
    timeout_network_time_b    = FALSE;
    timeout_delay_time_b      = FALSE;
    prolong_chance_elapsed_b  = FALSE;
    timeout_maximum_time_b    = FALSE;
    minimum_time_elapsed_b    = FALSE;
    timeout_prolong_time_b    = FALSE;
    timeout_network_time_b    = FALSE;
    timeout_delay_time_b      = FALSE;

    prolong_request_b             = FALSE;
    shorten_request_b             = FALSE;
    prolong_wait_request_b        = FALSE;
    delay_wait_request_b          = FALSE;
    shorten_wait_request_b        = FALSE;
    ignorenetwork_wait_request_b  = FALSE;



    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/
    // update substate for 2nd and following loops
    substate = next_substate;

    /* process state Wait */
    if(state == RBA_SYC_STATES_WAIT)
    {
        /* get external data relevant only when state is active */
        prolong_request_b             = rba_SyC_Prv_User_GetAnyProlong();
        shorten_request_b             = rba_SyC_Prv_User_GetAnyShorten();
        prolong_wait_request_b        = rba_SyC_Prv_User_GetAnyWaitProlong();       /* MEDC17 compatibility */
        delay_wait_request_b          = rba_SyC_Prv_User_GetAnyWaitDelay();
        shorten_wait_request_b        = rba_SyC_Prv_User_GetAnyWaitShorten();       /* MEDC17 compatibility */
        ignorenetwork_wait_request_b  = rba_SyC_Prv_User_GetAnyWaitIgnoreNetwork(); /* MEDC17 compatibility */

        /* calculate minimum time */
        elapsed_ticks_wait = rba_SyC_Time_GetTicks() - timestamp_ticks_minimum;
        if(elapsed_ticks_wait > minimum_ticks_c)
        {
            minimum_time_elapsed_b = TRUE;
        }

        if(substate >= RBA_SYC_STATES_WAIT_INIT)
        {
            if(timestamp_ticks_maximum == (rba_BswSrv_uint64)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }

            elapsed_ticks_wait = rba_SyC_Time_GetTicks() - timestamp_ticks_maximum;

            /* calculate timeout for maximum time */
            if(elapsed_ticks_wait > maximum_ticks_c)
            {
                timeout_maximum_time_b = TRUE;
            }
        }


        /* calculate the time of prolong */
        if(substate == RBA_SYC_STATES_WAIT_PROLONG)
        {
            if(timestamp_ticks_prolong == (rba_BswSrv_uint64)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }
            elapsed_ticks_prolong = rba_SyC_Time_GetTicks() - timestamp_ticks_prolong;

            /* calculate timeout for prolong chance */
            if(elapsed_ticks_prolong > prolong_chance_cu32)
            {
                prolong_chance_elapsed_b = TRUE;
            }

            /* calculate timeout for prolong */
            if(elapsed_ticks_prolong > prolong_ticks_c)
            {
                timeout_prolong_time_b = TRUE;
            }

        }

        /* calculate the timeout of network */
        if(substate == RBA_SYC_STATES_WAIT_NETWORK)
        {
            if(timestamp_ticks_network == (rba_BswSrv_uint64)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }

            elapsed_ticks_network = rba_SyC_Time_GetTicks() - timestamp_ticks_network;

            if(elapsed_ticks_network > network_ticks_c)
            {
                timeout_network_time_b = TRUE;
            }
        }

        /* calculate the timeout of delay */
        if(substate == RBA_SYC_STATES_WAIT_DELAY)
        {
            if(timestamp_ticks_delay == (rba_BswSrv_uint64)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }

            elapsed_ticks_delay = rba_SyC_Time_GetTicks() - timestamp_ticks_delay;

            if(elapsed_ticks_delay > delay_ticks_c)
            {
                timeout_delay_time_b = TRUE;
            }
        }
        rba_SyC_States_Wait_Prv_UpdateTimeoutHistory(substate, timeout_prolong_time_b, timeout_network_time_b, timeout_delay_time_b, timeout_maximum_time_b);
    }
    else // state != RBA_SYC_STATES_WAIT
    {
        // update timestamp outside of Wait to have a correct base when entering Wait
        timestamp_ticks_minimum = rba_SyC_Time_GetTicks();
    }  // end if-else


    /* Clear timeout history on edge detection*/
    if((SchM_CData_rba_SyC_rba_SyC_States_Wait_ClearTimeoutIndication_C() == 0x88) && (clear_timeout_history_previous_c == 0x42))
    {
        rba_SyC_States_Wait_ClearTimeoutHistory( &rba_SyC_States_Wait_TimeoutHistoryProlong_u8 ,RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH );
        rba_SyC_States_Wait_ClearTimeoutHistory( &rba_SyC_States_Wait_TimeoutHistoryNetwork_u8 ,RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH );
        rba_SyC_States_Wait_ClearTimeoutHistory( &rba_SyC_States_Wait_TimeoutHistoryDelay_u8   ,RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH );
    }


    /* Calibration data stored here to retain data for checking in next cycle */

    if((SchM_CData_rba_SyC_rba_SyC_States_Wait_ClearTimeoutIndication_C() == 0x42))
    {
        clear_timeout_history_previous_c = SchM_CData_rba_SyC_rba_SyC_States_Wait_ClearTimeoutIndication_C();
    }
    else
    {
        clear_timeout_history_previous_c = 0;
    }


    /* choose next sub-state */
    switch(substate)
    {

        /******************************************************************************************/
        case RBA_SYC_STATES_WAIT_NOT_ACTIVE:
        /******************************************************************************************/
        {
            if(state == RBA_SYC_STATES_WAIT)
            {
                next_substate = RBA_SYC_STATES_WAIT_INIT;

                // do not clear bitfield when e.g. T15 is swiched on and system goes to Drive state
                // to be able to see previous prolongers bitfield
                if(rba_SyC_States_RequestDrive() == FALSE)
                {
                    #ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
                    rba_SyC_States_Wait_ClearProlongers(rba_SyC_States_Wait_Prolongers, RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH );
                    (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_Wait_Prolongers_Blk, TRUE);
                    #endif
                    /*Shift 0 into timeout history bitfields on entering WAIT*/
                    rba_SyC_States_Wait_ShiftZero();
                }
            }
            else
            {
                // stay not active
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_WAIT_INIT:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_WAIT)
            {
                next_substate = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
            }
            else if(timeout_maximum_time_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_FINISHED;
            }
            else if (timeout_prolong_time_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_NETWORK;
            }
            else if(rba_SyC_States_Wait_Init_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_PROLONG;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_WAIT_PROLONG:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_WAIT)
            {
                next_substate = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
            }

            else if(timeout_maximum_time_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_FINISHED;
            }
            else if (timeout_prolong_time_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_NETWORK;
            }

            else if(     ((prolong_request_b != TRUE) && (prolong_wait_request_b != TRUE) && (prolong_chance_elapsed_b == TRUE))
                     ||  (shorten_request_b == TRUE)
                     ||  (shorten_wait_request_b == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_WAIT_NETWORK;
            }
            else
            {
                // stay in current state
            }

            /* call on-leave hook */
            if(next_substate != substate)
            {
                rba_SyC_States_Wait_OnLeave_Prolong_Hook();
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_WAIT_NETWORK:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_WAIT)
            {
                next_substate = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
            }
            else if(timeout_maximum_time_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_FINISHED;
            }
            else if (timeout_network_time_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_DELAY;
            }
            else if
            (    (rba_SyC_States_Wait_Network_Done() == TRUE)
                /* MEDC17 compatibility */
                || (ignorenetwork_wait_request_b == TRUE)
            )
            {
                next_substate = RBA_SYC_STATES_WAIT_DELAY;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_WAIT_DELAY:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_WAIT)
            {
                next_substate = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
            }

            else if(rba_SyC_States_Wait_RestartRequest() == TRUE)
            {
                next_substate = RBA_SYC_STATES_WAIT_INIT;
            }

            else if((timeout_maximum_time_b == TRUE) || (timeout_delay_time_b == TRUE))
            {
                next_substate = RBA_SYC_STATES_WAIT_FINISHED;
            }

            else if(   ((minimum_time_elapsed_b == TRUE) && (prolong_request_b == FALSE) && (delay_wait_request_b == FALSE))
                     || (shorten_request_b == TRUE)
                     || (shorten_wait_request_b == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_WAIT_FINISHED;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_WAIT_FINISHED:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_WAIT)
            {
                next_substate = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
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
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_STATE_INVALID);
            #endif
            next_substate = RBA_SYC_STATES_WAIT_NOT_ACTIVE;
        }
        break;
        /******************************************************************************************/

    } // end switch


    /* detect entering of WAIT */
    if((substate != RBA_SYC_STATES_WAIT_INIT) && (next_substate == RBA_SYC_STATES_WAIT_INIT) && (substate != RBA_SYC_STATES_WAIT_DELAY) )
    {
        timestamp_ticks_maximum = rba_SyC_Time_GetTicks();
    }

    /* detect entering of PROLONG */
    if((substate != RBA_SYC_STATES_WAIT_PROLONG) && (next_substate == RBA_SYC_STATES_WAIT_PROLONG))
    {
        // for debugging
        #if(RBA_SYC_STATES_WAIT_DEBUG == 1)
        static uint32 prolong_entering_counter;
        prolong_entering_counter++;
        #endif

        timestamp_ticks_prolong = rba_SyC_Time_GetTicks();
        prolong_chance_elapsed_b = FALSE;
    }

    /* detect entering of NETWORK */
    if((substate != RBA_SYC_STATES_WAIT_NETWORK) && (next_substate == RBA_SYC_STATES_WAIT_NETWORK))
    {
        timestamp_ticks_network = rba_SyC_Time_GetTicks();
    }
    /* detect entering of DELAY */
    if((substate != RBA_SYC_STATES_WAIT_DELAY) && (next_substate == RBA_SYC_STATES_WAIT_DELAY))
    {
        timestamp_ticks_delay = rba_SyC_Time_GetTicks();
    }

    /* detect entering of Delay */
    if((substate != RBA_SYC_STATES_WAIT_DELAY) && (next_substate == RBA_SYC_STATES_WAIT_DELAY))
    {

        if(delay_ticks_c < minimum_ticks_c )
        {
            #if (RBA_SYC_DEVERRORDETECT == 1)
            (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                    (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                    (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID,
                    (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_MAINFUNCTION_ERROR_DELAY_TIME_TOO_SMALL);
            #endif
        }
    }
    /*****************************************************************************************
     * Section 3: update and store data
     *****************************************************************************************/
    /* update internal data */
    RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    {
        rba_SyC_States_Wait_Prv_substate = next_substate;
    }
    RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    // do not use local variables below this line because they are not updated

    /* update measurement points */
    rba_SyC_States_Wait_substate_MP = (uint8)rba_SyC_States_Wait_Prv_substate;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    for(prolongers_length_u8 = 0 ; prolongers_length_u8 < RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH ; prolongers_length_u8++)
    {
        rba_SyC_States_Wait_Prolongers_MP[prolongers_length_u8] = rba_SyC_States_Wait_Prolongers[prolongers_length_u8];
    }
#endif
    /* hooks */
    if( (next_substate == RBA_SYC_STATES_WAIT_INIT) && (substate == RBA_SYC_STATES_WAIT_DELAY))
    {
        rba_SyC_States_Wait_OnTransition_Delay2Init_Hook();
    }

} // end of MainFunction


/**
 * \brief API to get substate of state Wait.
 *
 * \rba_service_id 42
 * \rba_reentrant
 * \rba_sync
 *
 * \return Current substate.
 *
 * \par Description:
 * API to get substate of state Wait.
 */
FUNC(rba_SyC_States_Wait_States_ten, AUTOMATIC) rba_SyC_States_Wait_GetState(void)
{
    VAR(rba_SyC_States_Wait_States_ten, AUTOMATIC) substate;

    /* get internal data */
    RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_Wait_Prv_substate;
    }
    RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);

    return substate;
}

/**
 * \brief User API to query if certain sub-state of state Wait was already passed
 *
 * \rba_service_id 43
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] substate_ref Enum value of sub-state of Wait
 *
 * \retval TRUE Sub-State is already passed
 * \retval FALSE Sub-State is not passed
 *
 * \par Description:
 * API to query if certain sub-state of state Wait was already passed. *
 */
FUNC(boolean, AUTOMATIC) rba_SyC_States_Wait_StatePassed(rba_SyC_States_Wait_States_ten substate_ref)
{
    boolean retval = FALSE;
    VAR(rba_SyC_States_Wait_States_ten, AUTOMATIC) substate;

    /* get internal data */
    RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_Wait_Prv_substate;
    }
    RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);

    if(substate_ref < substate)
    {
        retval = TRUE;
    }

    return retval;
}


/**
 * \brief User API to register NWM callback for sub-state NWM of state Wait
 *
 * \rba_service_id 44
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] ptr Pointer to a Callback function with signature: boolean func(void)
 *
 * \par Description:
 * API to register NWM callback for sub-state NWM of state Wait.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_SetNwmCallback(rba_SyC_States_Wait_Callback_tpfct ptr)
{
    /* write internal data */
    RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    {
        rba_SyC_States_Wait_Prv_nwm_callback = ptr;
    }
    RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
}


/**
 * \brief User API to register NWM callback for sub-state NWM of state Wait
 *
 * \rba_service_id 45
 * \rba_reentrant
 * \rba_sync
 *
 * \retval Pointer to the last registered Callback function with signature: boolean func(void)
 *
 * \par Description:
 * API to register NWM callback for sub-state NWM of state Wait.
 */
FUNC(rba_SyC_States_Wait_Callback_tpfct, AUTOMATIC) rba_SyC_States_Wait_GetNwmCallback(void)
{
    rba_SyC_States_Wait_Callback_tpfct ptr = RBA_SYC_FCN_NULL_PTR_B_V;

    /* get internal data */
    RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    {
        ptr =  rba_SyC_States_Wait_Prv_nwm_callback;
    }
    RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);

    return ptr;
}

/**
 * \brief User API to copy Wait prolongers from SysB to a customer
 *
 * \rba_service_id 46
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] Length_u8  Number of bytes
 * \param[out] MemPtr_pau8  the pointer location to be modified
 *
 *
 * \retval E_OK Copying of prolongers done successfully
 * \retval E_NOT_OK Copying of prolongers not done
 *
 * \par Description:
 * API to copy Wait prolongers information
 * This Function will return E_OK, when no users are configured to prolong.
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_States_Wait_CopyProlongers (rba_SyC_User_Wait_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8)
{
    Std_ReturnType ReturnVal_u8 = E_NOT_OK;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    uint8 TempLength_u8 = 0;
    if(((Length_u8 <= 0) || (Length_u8 > 99)) || (MemPtr_pau8 == NULL_PTR))
    {
        ReturnVal_u8 = E_NOT_OK;
    }
    else
    {
        RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            for (TempLength_u8 = 0; TempLength_u8 < Length_u8 ; TempLength_u8++)
            {
                *MemPtr_pau8 = (*MemPtr_pau8) | rba_SyC_States_Wait_Prolongers[TempLength_u8];
                MemPtr_pau8++;
            }
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);

        ReturnVal_u8 = E_OK;
    }
    return ReturnVal_u8;
#else
    ReturnVal_u8 = E_OK;
    return ReturnVal_u8;
#endif
}

/**
 * \brief API to clear Wait prolonger bitfield
 *
 * \rba_service_id 47
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] Length_u8  Number of bytes
 * \param[out] MemPtr_pau8 The pointer location to be cleared
 *
 * \retval void
 *
 * \par Description:
 * API to clear Wait prolonger bitfield
 */
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ClearProlongers(rba_SyC_User_Wait_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8)
{
    uint8 TempLength_u8;

    if((Length_u8 <= 0) || (Length_u8 > 99) || (MemPtr_pau8 == NULL_PTR))
    {
        // do nothing
    }
    else
    {
         RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            for (TempLength_u8 = 0 ; TempLength_u8 < Length_u8 ; TempLength_u8++)
            {
                *MemPtr_pau8 = 0x00;
                MemPtr_pau8++;
            }
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    }
}

/**
 * \brief API to check NvM read back of Wait_Prolongers
 *
 * \rba_service_id 48
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * API to check NvM read back of Wait_Prolongers
 */

FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ProlongersNvMReadBackCheck(void)
{
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE

    uint8 TempLength_u8;
    NvM_RequestResultType   JobResult;
    Std_ReturnType ReturnVal;

    /*Check for successful read of Wait Prolongers block*/

    if(rba_SyC_States_WaitProlongerExecuteOneTime_u8 == 0)
    {
        RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            ReturnVal = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_Wait_Prolongers_Blk, &JobResult);

            if((ReturnVal == E_OK) && (JobResult == NVM_REQ_OK))
            {
                rba_SyC_States_WaitProlongerExecuteOneTime_u8 = 1;
            }
            /* NvM_ReadAll failed and update the Wait Prolongers as 0*/
            else
            {
                for (TempLength_u8 = 0; TempLength_u8 < RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH ; TempLength_u8++)
                {
                    rba_SyC_States_Wait_Prolongers[TempLength_u8] = 0;
                }
                rba_SyC_States_WaitProlongerExecuteOneTime_u8 = 2;
            }
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    }
#endif
}



/**
 * \brief User API to copy timeout bitfiled from SysB to consumer
 *
 * \rba_service_id 49
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in]      len     = length of bitfied to be copied
 *                 partname= prolong, Network, Delay, Complete
 *
 *\param[out] ptr *mem_ptr = Pointer to a location to copy bitfield,
 *
 * \retval E_OK, E_NOT_OK
 *
 * \par Description:
 * API to copy timeout bitfiled from SysB to consumer
 *
 *
 * part_name = 0 : prolong
 * part_name = 1 : Network
 * part_name = 2 : Delay
 * part_name = 3 : Complete (Prolong + Network + Delay)
 */
FUNC(Std_ReturnType, AUTOMATIC)rba_SyC_States_Wait_CopyTimeoutHistory (rba_SyC_States_Wait_Bitfield_t *Memptr_pu8, uint8 len_u8, rba_SyC_States_Wait_timeout_history_ten partname_en )
{

    //Local variables

    Std_ReturnType ReturnVal = E_OK;

    uint8 TempLength_u8 = 0;

    // Check for invalid inputs
    if((len_u8 <= 0) || (len_u8 > RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH) || (Memptr_pu8 == NULL_PTR))
    {
        ReturnVal = E_NOT_OK;
    }
    else
    {
        /* Temproary pointer initialization*/
        const uint8* TempPtrProlong_pcu8 = NULL_PTR;
        const uint8* TempPtrNetwork_pcu8 = NULL_PTR;
        const uint8* TempPtrDelay_pcu8   = NULL_PTR;
        const uint8* TempPtrCommon_pcu8  = NULL_PTR;


        switch (partname_en)
        {
            case rba_SyC_States_Wait_Prolong:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrCommon_pcu8 = &rba_SyC_States_Wait_TimeoutHistoryProlong_u8;
            }
            break;
            case rba_SyC_States_Wait_Network:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrCommon_pcu8 = &rba_SyC_States_Wait_TimeoutHistoryNetwork_u8;
            }
            break;
            case rba_SyC_States_Wait_Delay:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrCommon_pcu8 = &rba_SyC_States_Wait_TimeoutHistoryDelay_u8;
            }
            break;
            case rba_SyC_States_Wait_Complete:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrProlong_pcu8 = &rba_SyC_States_Wait_TimeoutHistoryProlong_u8;
                TempPtrNetwork_pcu8 = &rba_SyC_States_Wait_TimeoutHistoryNetwork_u8;
                TempPtrDelay_pcu8   = &rba_SyC_States_Wait_TimeoutHistoryDelay_u8;
            }
            break;

            default:
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_COPYTIMEOUTHISTORY_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_COPYTIMEOUTHISTORY_ERROR_PARTNAME_INVALID);
                #endif
            }
            break;
        }
        RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            for(TempLength_u8 = 0; TempLength_u8 < len_u8; TempLength_u8++)
            {
                if((TempPtrProlong_pcu8 != NULL_PTR) && (TempPtrNetwork_pcu8 != NULL_PTR) && (TempPtrDelay_pcu8 != NULL_PTR))
                {
                    /*timeout history Information for complete WAIT calculated */
                    *Memptr_pu8 = (*Memptr_pu8 | (*TempPtrProlong_pcu8 |*TempPtrNetwork_pcu8 | *TempPtrDelay_pcu8));
                    Memptr_pu8++;
                    TempPtrProlong_pcu8++;
                    TempPtrNetwork_pcu8++;
                    TempPtrDelay_pcu8++;
                }
                else if(TempPtrCommon_pcu8 != NULL_PTR)
                {
                    /*timeout history Information OR-ed to the pointer for individual substate*/
                    *Memptr_pu8 = (*Memptr_pu8 | *TempPtrCommon_pcu8);
                    Memptr_pu8++;
                    TempPtrCommon_pcu8++;
                }
                else
                {
                    //do nothing
                }
            }
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        ReturnVal = E_OK;
    }
    return ReturnVal;
}
/**
 * \brief User API to clear timeout history bitfield
 *
 * \rba_service_id 50
 * \rba_reentrant
 * \rba_sync
 * \param[in] ptr len     = length of bitfied to be cleared
 *
 * \param[out] ptr *mem_ptr = Pointer to a location to copy bitfield,
 *
 * \retval void
 *
 * \par Description:
 * API to clear timeout history bitfield
 */

FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ClearTimeoutHistory(rba_SyC_States_Wait_Bitfield_t *Memptr_pu8, uint8 len_u8)
{
    uint8 TempLength;

    // Check for invalid inputs
    if((len_u8 <= 0) || (len_u8 > RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH) || (Memptr_pu8 == NULL_PTR))
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_CLEARTIMEOUTHISTORY_SERVICE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_WAIT_CLEARTIMEOUTHISTORY_ERROR_INVALID_INPUT);
        #endif
    }
    else
    {
        /* Specified location containing timeout history is cleared*/
        RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        {
            for (TempLength = 0; TempLength < len_u8 ; TempLength++)
            {
                *Memptr_pu8 = 0;
                Memptr_pu8++;
            }
        }
        RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    }
}


/**
 * \brief Internal function to Shift Zero into LSB of timeout history bitfield
 *
 * \rba_service_id 51
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * Internal function to Shift Zero in to LSB of timeout history bitfield
 */
static FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ShiftZero(void)
{
    uint8 BitMask_u8 = 0xFE;

    /*Shift 0 into timeout history bitfields on entering WAIT*/
    RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
    {
    rba_SyC_States_Wait_TimeoutHistoryProlong_u8 = (uint8)((uint8)(rba_SyC_States_Wait_TimeoutHistoryProlong_u8 << (uint8)0x01) & BitMask_u8);
    rba_SyC_States_Wait_TimeoutHistoryNetwork_u8 = (uint8)((uint8)(rba_SyC_States_Wait_TimeoutHistoryNetwork_u8 << (uint8)0x01) & BitMask_u8);
    rba_SyC_States_Wait_TimeoutHistoryDelay_u8   = (uint8)((uint8)(rba_SyC_States_Wait_TimeoutHistoryDelay_u8 << (uint8)0x01) & BitMask_u8);
    }
    RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
}


/**
 * \brief Internal function to update timeout history bitfield from once after initialization after NvM_ReadAll
 *
 * \rba_service_id 52
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * Internal function to update bitfield from once after initialization
 */


FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ProlongerIndicationReadBack(void)
{
    NvM_RequestResultType   JobResult;
    Std_ReturnType ReturnVal;

    if(rba_SyC_States_Wait_TimeoutHistoryExecuteOneTime_u8 == 0)
    {
        /*Check for successful read of timeout history block*/
        ReturnVal = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_TimeoutHistory_Blk, &JobResult);

        if((ReturnVal == E_OK) && (JobResult == NVM_REQ_OK))
        {
            RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_Wait_TimeoutHistoryProlong_u8 = rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_WAIT_PROLONG_BITFIELD_POSITION * RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH];
                rba_SyC_States_Wait_TimeoutHistoryNetwork_u8 = rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_WAIT_NETWORK_BITFIELD_POSITION * RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH];
                rba_SyC_States_Wait_TimeoutHistoryDelay_u8   = rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_WAIT_DELAY_BITFIELD_POSITION * RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH];
                rba_SyC_States_Wait_TimeoutHistoryExecuteOneTime_u8 = 1;
            }
            RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
        }
        /* NvM_ReadAll failed and update the timeout history as 0*/
        else
        {
            RBA_SYC_STATES_WAIT_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_Wait_TimeoutHistoryProlong_u8        = 0;
                rba_SyC_States_Wait_TimeoutHistoryNetwork_u8        = 0;
                rba_SyC_States_Wait_TimeoutHistoryDelay_u8          = 0;
                rba_SyC_States_Wait_TimeoutHistoryExecuteOneTime_u8 = 2;
            }
            RBA_SYC_STATES_WAIT_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_WAIT_CRITICAL_SECTION_ID);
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
