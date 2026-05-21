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
 * \rba_comp rba_SyC_States_PostDrive
 * \ingroup rba_SyC
 * \brief Implementation of system control's PostDrive sub-state-machine
 *
 * \image html rba_SyC_StateMachine_PostDrive.png
 *
 *  @{
 */

#include "Std_Types.h"

#include "rba_SyC_Cfg_SchM.h"
#include "SchM_rba_SyC.h"

#include "rba_SyC_Prv.h"

#include "rba_SyC.h"
#include "rba_SyC_States.h"
#include "rba_SyC_States_PostDrive.h"
#include "rba_SyC_Prv_User.h"
#include "rba_SyC_Prv_Time.h"
#include "rba_SyC_Cfg.h"
/* check configuration */
#ifndef RBA_SYC_DEVERRORDETECT
    #error rba_SyC: configuration of RBA_SYC_DEVERRORDETECT is not available
#endif

#include "rba_SyC_Environment_Cfg.h"
#include "rba_SyC_Cbk.h"

#include "Mfx.h"

#if (RBA_SYC_DEVERRORDETECT == 1)
#include "Det.h"

// error ids
#define RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_NOT_INITIALIZED        (0)           /// Sub-Module PostDrive is not initialized
#define RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_STATE_INVALID          (1)           /// Sub-State PostDrive is invalid
#define RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_TIMESTAMP_ZERO         (2)           /// Timestamp for timeout calculation is zero
#define RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_END_TIME_TOO_SMALL     (3)           /// The calibrated time for PostDrive_end_timeout has to be larger then the minimum calibrated time
#define RBA_SYC_STATES_POSTDRIVE_COPYTIMEOUTHISTORY_ERROR_PARTNAME_INVALID (0)           /// Invalid Partname
#define RBA_SYC_STATES_POSTDRIVE_CLEARTIMEOUTHISTORY_ERROR_INVALID_INPUT   (0)           /// Invalid input parameters

#endif

#define RBA_SYC_STATES_POSTDRIVE_DEBUG 0 //for local debugging

#define RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID    1 // id of critical secition

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_PostDrive_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PostDrive_Prolongers[RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH];
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"
static VAR(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Prv_isInitialized_b = FALSE;
#define RBA_SYC_STOP_SEC_VAR_INIT_BOOLEAN
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_PostDrive_States_ten,   AUTOMATIC) rba_SyC_States_PostDrive_Prv_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
static VAR(rba_SyC_States_PostDrive_Callback_tpfct, AUTOMATIC) rba_SyC_States_PostDrive_Prv_nwm_callback = RBA_SYC_FCN_NULL_PTR_B_V;
#define RBA_SYC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
static VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8;        // Variable to store timeout history for Begin
static VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8;      // Variable to store timeout history for Network
static VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8;          // Variable to store timeout history for End
static VAR(uint8, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryExecuteOneTime_u8;                             // Variable to indicate NvM_Read already finished
static uint8 rba_SyC_States_PostDriveProlongerExecuteOneTime_u8;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"


/*
 ***************************************************************************************************
 * Measurement Points
 ***************************************************************************************************
 */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
VAR(uint8, AUTOMATIC) rba_SyC_States_PostDrive_substate_MP;                                                                                              // Sub-State of PostDrive State-Machine
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
VAR(rba_SyC_User_PostDrive_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PostDrive_Prolongers_MP[RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH];           // Prolongers of PostDrive State-Machine
#endif
VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryBegin_MP;                                                     // Measurement Point to indicate PostDrive timeout history for Begin
VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryNetwork_MP;                                                   // Measurement Point to indicate PostDrive timeout history for Network
VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryEnd_MP;                                                       // Measurement Point to indicate PostDrive timeout history for End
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
static FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ShiftZero(void);
static void rba_SyC_States_PostDrive_Prv_UpdateTimeoutHistory(rba_SyC_States_PostDrive_States_ten substate,boolean timeout_begin_b,boolean timeout_network_b,boolean timeout_end_b, boolean timeout_4_b);


static void rba_SyC_States_PostDrive_Prv_UpdateTimeoutHistory(rba_SyC_States_PostDrive_States_ten substate,boolean timeout_begin_b,boolean timeout_network_b,boolean timeout_end_b, boolean timeout_4_b)
{
    if(  (timeout_begin_b == TRUE) || (timeout_4_b == TRUE) )
    {
        if(        (substate == RBA_SYC_STATES_POSTDRIVE_INIT)
                || (substate == RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_BEGIN)
                || (substate == RBA_SYC_STATES_POSTDRIVE_STORAGE_BEGIN)
                || (substate == RBA_SYC_STATES_POSTDRIVE_PROLONG) )
        {
            RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8 = (uint8)( rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8 | (uint8)0x01 );
            }
            RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        }

    }

    if( ((timeout_network_b == TRUE) || (timeout_4_b == TRUE)) && (substate == RBA_SYC_STATES_POSTDRIVE_NETWORK) )
    {
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8 = (uint8)( rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8 | (uint8)0x01 );
        }
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    }

    if( (timeout_end_b == TRUE) || (timeout_4_b == TRUE))
    {

        if(        (substate == RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END)
                || (substate == RBA_SYC_STATES_POSTDRIVE_STORAGE_END)
                || (substate == RBA_SYC_STATES_POSTDRIVE_DELAY) )
        {
            RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8 = ( (uint8)rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8 | (uint8)0x01 );
            }
            RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        }
    }


    /*Variables moved to NvM block variable*/
    rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_POSTDRIVE_BEGIN_BITFIELD_POSITION * RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH]   = rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8;
    rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_POSTDRIVE_NETWORK_BITFIELD_POSITION * RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH] = rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8;
    rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_POSTDRIVE_END_BITFIELD_POSITION * RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH]     = rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8;

    /* Update Measurement points of PostDrive Timeout History Bitfields*/
    rba_SyC_States_PostDrive_TimeoutHistoryBegin_MP    =    rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8;
    rba_SyC_States_PostDrive_TimeoutHistoryNetwork_MP  =    rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8;
    rba_SyC_States_PostDrive_TimeoutHistoryEnd_MP      =    rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8;

#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    /* Update the prongers bitfield on timout in PROLONG */
    if((timeout_begin_b == TRUE) && (substate == RBA_SYC_STATES_POSTDRIVE_PROLONG))
    {
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_PostDrive_Prolongers, RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_PROLONGERS );
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_PostDrive_Prolongers, RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS );
        }
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);

        (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_PostDrive_Prolongers_Blk, TRUE);
    }
    /* Update the prongers bitfield on timout in DELAY */
    if(((timeout_end_b == TRUE) || (timeout_4_b == TRUE)) && (substate == RBA_SYC_STATES_POSTDRIVE_DELAY))
    {
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_PostDrive_Prolongers, RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS );
            (void)rba_SyC_User_CopyProlongers (rba_SyC_States_PostDrive_Prolongers, RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH,  RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_DELAYERS );
        }
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);

        (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_PostDrive_Prolongers_Blk, TRUE);
    }
#endif

}


/**
 * \brief Initialize PostDrive sub-state.
 *
 * \rba_service_id 70
 * \rba_notreentrant
 * \rba_sync
 *
 * \par Description:
 * Initialization routine for the sub-state machine of PostDrive.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_Init(void)
{
    rba_SyC_States_PostDrive_Prv_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
    rba_SyC_States_PostDrive_Prv_isInitialized_b = TRUE;

    /* update measurement points */
    rba_SyC_States_PostDrive_substate_MP = (uint8)rba_SyC_States_PostDrive_Prv_substate;

    /* Update Measurement points of PostDrive Timeout History Bitfields*/
    rba_SyC_States_PostDrive_TimeoutHistoryBegin_MP    =    rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8;
    rba_SyC_States_PostDrive_TimeoutHistoryNetwork_MP  =    rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8;
    rba_SyC_States_PostDrive_TimeoutHistoryEnd_MP      =    rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8;
}


/**
 * \brief Process PostDrive sub-state cyclically.
 *
 * \rba_service_id 71
 * \rba_notreentrant
 * \rba_async
 *
 * \par Description:
 * Main processing of the sub-state machine of PostDrive.
 * \internal Must be scheduled every 10 miliseconds.
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_MainFunction(void)
{

    /* constants */
    CONST(rba_SyC_Time_10ms_t, AUTOMATIC) prolong_chance_cu32 = 300; /* time in  10ms */

    /* variables */
    VAR(rba_SyC_States_States_ten, AUTOMATIC)    state;


    VAR(rba_SyC_States_PostDrive_States_ten, AUTOMATIC) substate;
    VAR(rba_SyC_States_PostDrive_States_ten, AUTOMATIC) next_substate;


#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      timeout_4_ticks;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(rba_SyC_Time_Ticks_t,  AUTOMATIC)       elapsed_ticks_of_prolong;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(rba_SyC_Time_Ticks_t, AUTOMATIC)        elapsed_ticks_begin_conditional;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(rba_SyC_Time_Ticks_t, AUTOMATIC)        elapsed_ticks_network;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(rba_SyC_Time_Ticks_t, AUTOMATIC)        elapsed_ticks_end;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(rba_SyC_Time_Ticks_t, AUTOMATIC)        elapsed_ticks_timeout_4;

    VAR(boolean, AUTOMATIC) timeout_disable_condition_b;

    static VAR(rba_SyC_Time_Ticks_t, AUTOMATIC) timestamp_ticks_last_disable_condition;
    static VAR(rba_SyC_Time_Ticks_t, AUTOMATIC) timestamp_ticks_prolong;
    static VAR(rba_SyC_Time_Ticks_t, AUTOMATIC) timestamp_ticks_network;
    static VAR(rba_SyC_Time_Ticks_t, AUTOMATIC) timestamp_ticks_end;
    static VAR(rba_SyC_Time_Ticks_t, AUTOMATIC) timestamp_ticks_timeout_4;

    VAR(boolean, AUTOMATIC) prolong_request_b;
    VAR(boolean, AUTOMATIC) prolong_chance_elapsed_b;
    VAR(boolean, AUTOMATIC) shorten_request_b;

#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) timeout_4_b;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) timeout_begin_b;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) timeout_network_b;
#if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
    static
#endif
    VAR(boolean, AUTOMATIC) timeout_end_b;
    VAR(boolean, AUTOMATIC) minimum_time_elapsed_b;
    VAR(boolean, AUTOMATIC) prolong_postdrive_request_b;          /* MEDC17 compatibility */
    VAR(boolean, AUTOMATIC) delay_postdrive_request_b;
    VAR(boolean, AUTOMATIC) shorten_postdrive_request_b;          /* MEDC17 compatibility */
    VAR(boolean, AUTOMATIC) ignorenetwork_postdrive_request_b;    /* MEDC17 compatibility */

    static uint8 clear_timeout_history_previous_c = 0;

    uint8 prolongers_length_u8;


    /* check if sub-component is initialized */
    if(rba_SyC_States_PostDrive_Prv_isInitialized_b != TRUE)
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_NOT_INITIALIZED);
        #endif
        return;
    }


    /*****************************************************************************************
     * Section 1: fetch and initialize data
     *****************************************************************************************/
    /* get internal data */
    RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_PostDrive_Prv_substate;
    }
    RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);

    /* get external data */
    state                             = rba_SyC_States_GetCurrentState();

    /* get callouts */
    timeout_disable_condition_b = rba_SyC_States_PostDrive_TimeoutDisableCondition();


    /* default statements */
    next_substate                           = substate;
    elapsed_ticks_begin_conditional         = 0;
    elapsed_ticks_network                   = 0;
    elapsed_ticks_end                       = 0;
    elapsed_ticks_timeout_4                 = 0;
    prolong_chance_elapsed_b                = FALSE;
    timeout_begin_b                         = FALSE;
    timeout_network_b                       = FALSE;
    timeout_end_b                           = FALSE;
    timeout_4_b                             = FALSE;
    minimum_time_elapsed_b                  = FALSE;

    prolong_request_b                 =  FALSE;
    shorten_request_b                 =  FALSE;
    prolong_postdrive_request_b       =  FALSE;
    delay_postdrive_request_b         =  FALSE;
    shorten_postdrive_request_b       =  FALSE;
    ignorenetwork_postdrive_request_b =  FALSE;



    /*****************************************************************************************
     * Section 2: processing
     *****************************************************************************************/

    // update substate for 2nd and following loops
    substate = next_substate;

    /* process sub-state */
    if(state == RBA_SYC_STATES_POSTDRIVE)
    {
        /* local variables */
    #if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
        static
    #endif
        VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      minimum_ticks_c;
    #if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
        static
    #endif
        VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      begin_ticks_c;
    #if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
        static
    #endif
        VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      network_ticks_c;
    #if (RBA_SYC_STATES_POSTDRIVE_DEBUG == 1)
        static
    #endif
        VAR(rba_SyC_Time_Ticks_t,   AUTOMATIC)      end_ticks_c;

        /* get calibration data */
        minimum_ticks_c            = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_PostDrive_MinimumTime_C());
        begin_ticks_c              = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_PostDrive_Begin_Timeout_C());
        network_ticks_c            = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_PostDrive_Network_Timeout_C());
        end_ticks_c                = rba_SyC_Time_ConvertMsToTicks(SchM_CData_rba_SyC_rba_SyC_States_PostDrive_End_Timeout_C());

        /* check plausibility of calibration */
        if(end_ticks_c < minimum_ticks_c)
        {
           #if (RBA_SYC_DEVERRORDETECT == 1)
           (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                           (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                           (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID,
                           (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_END_TIME_TOO_SMALL);
           #endif
        }

        /*calculation of maximum time*/
        timeout_4_ticks              = network_ticks_c + end_ticks_c;

        /* get external data relevant only when state is active */
        prolong_request_b                 = rba_SyC_Prv_User_GetAnyProlong();
        shorten_request_b                 = rba_SyC_Prv_User_GetAnyShorten();
        prolong_postdrive_request_b       = rba_SyC_Prv_User_GetAnyPostDriveProlong();
        delay_postdrive_request_b         = rba_SyC_Prv_User_GetAnyPostDriveDelay();
        shorten_postdrive_request_b       = rba_SyC_Prv_User_GetAnyPostDriveShorten();
        ignorenetwork_postdrive_request_b = rba_SyC_Prv_User_GetAnyPostDriveIgnoreNetwork();

        /* calculate time base depending on external condition */
        if(timeout_disable_condition_b == TRUE)
        {
            /* reset time */
            timestamp_ticks_last_disable_condition = rba_SyC_Time_GetTicks();
            elapsed_ticks_begin_conditional = 0;       // reset time
        }
        else
        {
            /* calculate time */
            elapsed_ticks_begin_conditional = rba_SyC_Time_GetTicks() - timestamp_ticks_last_disable_condition;
        }

        /* calculate timeout for postdrive begin */
        if(elapsed_ticks_begin_conditional > begin_ticks_c)
        {
            timeout_begin_b = TRUE;
        }

        /* calculate timeout network time */
        if(substate == RBA_SYC_STATES_POSTDRIVE_NETWORK)
        {
            if(timestamp_ticks_network == (rba_SyC_Time_Ticks_t)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }

            /* calculate time of postdrive network */
           elapsed_ticks_network = rba_SyC_Time_GetTicks() - timestamp_ticks_network;

           /* calculate timeout network time */
           if (elapsed_ticks_network > network_ticks_c)
           {
               timeout_network_b = TRUE;
           }

        }
        /* calculate timeout end time */
        if(substate >= RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END)
        {
            if(timestamp_ticks_end == (rba_SyC_Time_Ticks_t)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }

            /* calculate time of postdrive end */
            elapsed_ticks_end = rba_SyC_Time_GetTicks() - timestamp_ticks_end;

            /* calculate timeout end time */
            if (elapsed_ticks_end > end_ticks_c)
            {
                timeout_end_b = TRUE;
            }
        }

        /* calculate timeout 4 time */
        if(substate >= RBA_SYC_STATES_POSTDRIVE_NETWORK)
        {

            if(timestamp_ticks_timeout_4 == (rba_SyC_Time_Ticks_t)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }


            /* calculate time */
            elapsed_ticks_timeout_4 = rba_SyC_Time_GetTicks() - timestamp_ticks_timeout_4;

            /* calculate timeout 4 time */
            if(elapsed_ticks_timeout_4 > timeout_4_ticks)
            {
                timeout_4_b = TRUE;
            }
        }

        /* calculate minimum time */
        if(elapsed_ticks_begin_conditional > minimum_ticks_c)
        {
            minimum_time_elapsed_b = TRUE;
        }

        /* calculate the time of prolong */
        if(substate == RBA_SYC_STATES_POSTDRIVE_PROLONG)
        {
            if(timestamp_ticks_prolong == (rba_SyC_Time_Ticks_t)0)
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID,
                                (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_TIMESTAMP_ZERO);
                #endif
            }

            elapsed_ticks_of_prolong = rba_SyC_Time_GetTicks() - timestamp_ticks_prolong;

            /* calculate timeout for prolong chance */
            if(elapsed_ticks_of_prolong > rba_SyC_Time_ConvertMsToTicks(prolong_chance_cu32 * (rba_SyC_Time_10ms_t)10))
            {
                prolong_chance_elapsed_b = TRUE;
            }
        }

        /*Update timeout history*/
        rba_SyC_States_PostDrive_Prv_UpdateTimeoutHistory(substate, timeout_begin_b, timeout_network_b, timeout_end_b, timeout_4_b);

    }
    else // state != RBA_SYC_STATES_POSTDRIVE
    {
        // update timestamp outside of PostDrive to have a correct base when entering Postdrive
        timestamp_ticks_last_disable_condition = rba_SyC_Time_GetTicks();

    }  // end if-else

    if((SchM_CData_rba_SyC_rba_SyC_States_PostDrive_ClearTimeoutIndication_C() == 0x88) && (clear_timeout_history_previous_c == 0x42))
    {
        rba_SyC_States_PostDrive_ClearTimeoutHistory( &rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8, RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH );
        rba_SyC_States_PostDrive_ClearTimeoutHistory( &rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8, RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH );
        rba_SyC_States_PostDrive_ClearTimeoutHistory( &rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8, RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH );
    }

    /* Calibration data stored here to retain data for checking in next cycle */

    if((SchM_CData_rba_SyC_rba_SyC_States_PostDrive_ClearTimeoutIndication_C() == 0x42))
    {
        clear_timeout_history_previous_c = SchM_CData_rba_SyC_rba_SyC_States_PostDrive_ClearTimeoutIndication_C();
    }
    else
    {
        clear_timeout_history_previous_c = 0;
    }

    /* choose next sub-state */
    switch(substate)
    {

        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE:
        /******************************************************************************************/
        {
            if(state == RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_INIT;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
                rba_SyC_States_PostDrive_ClearProlongers(rba_SyC_States_PostDrive_Prolongers, RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH );
                (void)NvM_SetRamBlockStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_PostDrive_Prolongers_Blk, TRUE);
#endif
                /*Shift 0 into timeout history bitfields on entering POSTDRIVE*/
                rba_SyC_States_PostDrive_ShiftZero();
            }
            else
            {
                // stay not active
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_INIT:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(timeout_begin_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NETWORK;
            }
            else if(rba_SyC_States_PostDrive_Init_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_BEGIN;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_BEGIN:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(timeout_begin_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NETWORK;
            }
            else if(rba_SyC_States_PostDrive_Diagnosis_Begin_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_STORAGE_BEGIN;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_STORAGE_BEGIN:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(timeout_begin_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NETWORK;
            }
            else if(rba_SyC_States_PostDrive_Storage_Begin_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_PROLONG;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_PROLONG:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(timeout_begin_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NETWORK;
            }
            else if   ((     (prolong_chance_elapsed_b    == TRUE)
                          && (prolong_request_b           != TRUE)
                          && (prolong_postdrive_request_b != TRUE)
                          && (timeout_disable_condition_b != TRUE)
                        )

                    ||  (shorten_request_b                == TRUE)
                    ||  (shorten_postdrive_request_b      == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NETWORK;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_NETWORK:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(timeout_4_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_FINISHED;
            }
            else if(timeout_network_b == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END;
            }

            else if( (rba_SyC_States_PostDrive_Network_Done() == TRUE)
                     /* MEDC17 compatibility */
                     || (ignorenetwork_postdrive_request_b       == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(    (timeout_4_b       == TRUE)
                     || (timeout_end_b     == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_FINISHED;
            }
            else if(rba_SyC_States_PostDrive_Diagnosis_End_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_STORAGE_END;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_STORAGE_END:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(    (timeout_4_b       == TRUE)
                     || (timeout_end_b     == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_FINISHED;
            }
            else if(rba_SyC_States_PostDrive_Storage_End_Done() == TRUE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_DELAY;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/


        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_DELAY:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
            }
            else if(    (timeout_4_b       == TRUE)
                     || (timeout_end_b     == TRUE)
                   )
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_FINISHED;
            }
            /* look for NWM activity after timeout is checked */
            else if(    (rba_SyC_States_PostDrive_Network_Request() == TRUE)
                     && (ignorenetwork_postdrive_request_b          == FALSE)
                   )
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NETWORK;
            }
            else if(   ((minimum_time_elapsed_b      == TRUE) && (prolong_request_b == FALSE) && (delay_postdrive_request_b == FALSE))
                     || (shorten_request_b           == TRUE)
                     || (shorten_postdrive_request_b == TRUE)
                  )
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_FINISHED;
            }
            else
            {
                // stay in current state
            }
        }
        break;
        /******************************************************************************************/

        /******************************************************************************************/
        case RBA_SYC_STATES_POSTDRIVE_FINISHED:
        /******************************************************************************************/
        {
            if(state != RBA_SYC_STATES_POSTDRIVE)
            {
                next_substate = RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE;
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
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID,
                            (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_ERROR_STATE_INVALID);
            #endif
            next_substate = RBA_SYC_STATES_POSTDRIVE_INIT;
        }
        break;
        /******************************************************************************************/
    } // end switch


    /* detect entering of Network */
    if((substate != RBA_SYC_STATES_POSTDRIVE_NETWORK) && (next_substate == RBA_SYC_STATES_POSTDRIVE_NETWORK))
    {
        timestamp_ticks_network = rba_SyC_Time_GetTicks();

        if(substate != RBA_SYC_STATES_POSTDRIVE_DELAY)
        {
            timestamp_ticks_timeout_4 = rba_SyC_Time_GetTicks();
        }
    }

    /* detect entering of Diagnosis_end */
    if((substate != RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END) && (next_substate == RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END))
    {
         timestamp_ticks_end = rba_SyC_Time_GetTicks();
    }


    /* detect entering of PROLONG */
    if((substate != RBA_SYC_STATES_POSTDRIVE_PROLONG) && (next_substate == RBA_SYC_STATES_POSTDRIVE_PROLONG))
    {
        timestamp_ticks_prolong = rba_SyC_Time_GetTicks();
        prolong_chance_elapsed_b = FALSE;
    }


    /*****************************************************************************************
     * Section 3: update and store data
     *****************************************************************************************/
    /* update internal data */
    RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    {
            rba_SyC_States_PostDrive_Prv_substate = next_substate;
    }
    RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    // do not use local variables below this line because they are not updated

    /* update measurement points */
    rba_SyC_States_PostDrive_substate_MP = (uint8)rba_SyC_States_PostDrive_Prv_substate;
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
    for(prolongers_length_u8 = 0 ; prolongers_length_u8 < RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH ; prolongers_length_u8++)
    {
        rba_SyC_States_PostDrive_Prolongers_MP[prolongers_length_u8] = rba_SyC_States_PostDrive_Prolongers[prolongers_length_u8];
    }
#endif

    /* hooks */
    if( (next_substate == RBA_SYC_STATES_POSTDRIVE_NETWORK) && (substate == RBA_SYC_STATES_POSTDRIVE_DELAY))
    {
        rba_SyC_States_PostDrive_OnTransition_Delay2Network_Hook();
    }


}


/* API */

/**
 * \brief User API to get current sub-state of state PostDrive
 *
 * \rba_service_id 72
 * \rba_reentrant
 * \rba_sync
 *
 * \return Current state
 *
 * \par Description:
 * API to get current sub-state of state PostDrive
 */
FUNC(rba_SyC_States_PostDrive_States_ten, AUTOMATIC) rba_SyC_States_PostDrive_GetState(void)
{
    rba_SyC_States_PostDrive_States_ten substate;

    RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    {
        substate = rba_SyC_States_PostDrive_Prv_substate;
    }
    RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);

    return substate;
}


/**
 * \brief User API to register NWM callback for sub-state NWM of state PostDrive
 *
 *  \rba_service_id 73
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] ptr Pointer to a Callback function with signature: boolean func(void)
 *
 * \par Description:
 * API to register NWM callback for sub-state NWM of state PostDrive
 */
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_SetNwmCallback(rba_SyC_States_PostDrive_Callback_tpfct ptr)
{
    RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    {
        rba_SyC_States_PostDrive_Prv_nwm_callback = ptr;
    }
    RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
}


/**
 * \brief User API to get NWM callback of sub-state NWM of state PostDrive
 *
 * \rba_service_id 74
 * \rba_reentrant
 * \rba_sync
 *
 * \retval Pointer to the last registered Callback function with signature: boolean func(void)
 *
 * \par Description:
 * API to get NWM callback of sub-state NWM of state PostDrive
 */
FUNC(rba_SyC_States_PostDrive_Callback_tpfct, AUTOMATIC) rba_SyC_States_PostDrive_GetNwmCallback(void)
{
    rba_SyC_States_PostDrive_Callback_tpfct nwm_callback = RBA_SYC_FCN_NULL_PTR_B_V;

    RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    {
        nwm_callback = rba_SyC_States_PostDrive_Prv_nwm_callback;
    }
    RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);

    return nwm_callback;
}

/**
 * \brief User API to copy Postdrive prolongers from SysB to a customer
 *
 * \rba_service_id 75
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
 * API to copy Postdrive prolongers.
 * This Function will return E_OK, when no users are configured to prolong.
 */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_States_PostDrive_CopyProlongers(rba_SyC_User_PostDrive_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8)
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
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            for (TempLength_u8 = 0; TempLength_u8 < Length_u8 ; TempLength_u8++)
            {
                *MemPtr_pau8 = (*MemPtr_pau8) | rba_SyC_States_PostDrive_Prolongers[TempLength_u8];
                MemPtr_pau8++;
            }
        }
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        ReturnVal_u8 = E_OK;
    }
    return ReturnVal_u8;
#else
    ReturnVal_u8 = E_OK;
    return ReturnVal_u8;
#endif
}

/**
 * \brief API to clear Postdrive prolonger bitfield
 *
 * \rba_service_id 76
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
 * API to clear Postdrive prolonger bitfield
 */

FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ClearProlongers(rba_SyC_User_PostDrive_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8)
{
    uint8 TempLength_u8;

    if((Length_u8 <= 0) || (Length_u8 > 99) || (MemPtr_pau8 == NULL_PTR))
    {
       // do nothing
    }
    else
    {
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            for (TempLength_u8 = 0; TempLength_u8 < Length_u8 ; TempLength_u8++)
            {
                *MemPtr_pau8 =  0x00;
                MemPtr_pau8++;
            }
        }
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    }
}

/**
 * \brief API to check NvM read back of PostDrive_Prolongers
 *
 * \rba_service_id 77
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * API to check NvM read back of PostDrive_Prolongers
 */
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ProlongersNvMReadBackCheck(void)
{
    uint8 TempLength_u8;
    NvM_RequestResultType   JobResult;
    Std_ReturnType ReturnVal;

    /*Check for successful read of PostDrive Prolongers block*/
    if(rba_SyC_States_PostDriveProlongerExecuteOneTime_u8 == 0)
    {
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            ReturnVal = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_PostDrive_Prolongers_Blk, &JobResult);

            if((ReturnVal == E_OK) && (JobResult == NVM_REQ_OK))
            {
                rba_SyC_States_PostDriveProlongerExecuteOneTime_u8 = 1;
            }
            /* NvM_ReadAll failed and update the PostDrive Prolongers as 0*/
            else
            {
                for (TempLength_u8 = 0; TempLength_u8 < RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH ; TempLength_u8++)
                {
                    rba_SyC_States_PostDrive_Prolongers[TempLength_u8] = 0;
                }
                rba_SyC_States_PostDriveProlongerExecuteOneTime_u8 = 2;
            }
        }
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    }
}
#endif

/**
 * \brief User API to copy timeout bitfiled from SysB to consumer
 *
 * \rba_service_id 78
 * \rba_reentrant
 * \rba_sync
 * \param[in]      len_u8     = length of bitfied to be copied
 *                 partname= Begin, Network, End, Complete
 *
 * \param[out] ptr *mem_ptr = Pointer to a location to copy bitfield
 *
 * \retval E_OK, E_NOT_OK
 *
 * \par Description:
 * API to copy timeout bitfiled from SysB to consumer
 *
 *
 * part_name = 0 : Begin
 * part_name = 1 : Network
 * part_name = 2 : End
 * part_name = 3 : Complete (Begin + Network + End)
 */
FUNC(Std_ReturnType, AUTOMATIC)rba_SyC_States_PostDrive_CopyTimeoutHistory (rba_SyC_States_PostDrive_Bitfield_t *Memptr_pu8, uint8 len_u8, rba_SyC_States_PostDrive_timeout_history_ten partname_en )
{
    //local variables
    Std_ReturnType ReturnVal = E_OK;
    uint8 TempLength_u8 =0;

    // Check for invalid inputs
    if((len_u8 <= 0) || (len_u8 > RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH) || (Memptr_pu8 == NULL_PTR))
    {
        ReturnVal = E_NOT_OK;
    }
    else
    {
        /* Temproary pointer initialization*/
        const uint8* TempPtrBegin_pcu8   = NULL_PTR;
        const uint8* TempPtrNetwork_pcu8 = NULL_PTR;
        const uint8* TempPtrEnd_pcu8     = NULL_PTR;
        const uint8* TempPtrCommon_pcu8  = NULL_PTR;


        switch (partname_en)
        {
            case rba_SyC_States_PostDrive_Begin:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrCommon_pcu8 = &rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8;
            }
            break;
            case rba_SyC_States_PostDrive_Network:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrCommon_pcu8 = &rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8;
            }
            break;
            case rba_SyC_States_PostDrive_End:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrCommon_pcu8 = &rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8;
            }
            break;
            case rba_SyC_States_PostDrive_Complete:
            {
                /* Temproary pointer assigned with corresponding bitfield address*/
                TempPtrBegin_pcu8   = &rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8;
                TempPtrNetwork_pcu8 = &rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8;
                TempPtrEnd_pcu8     = &rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8;
            }
            break;

            default:
            {
                #if (RBA_SYC_DEVERRORDETECT == 1)
                (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_COPYTIMEOUTHISTORY_SERVICE_ID,
                        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_COPYTIMEOUTHISTORY_ERROR_PARTNAME_INVALID);
                #endif
            }
            break;
        }
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            for(TempLength_u8 = 0; TempLength_u8 < len_u8; TempLength_u8++)
            {
                if((TempPtrBegin_pcu8 != NULL_PTR) && (TempPtrNetwork_pcu8 != NULL_PTR) && (TempPtrEnd_pcu8 != NULL_PTR))
                {
                    /*timeout history Information for complete POSTDRIVE calculated */
                    *Memptr_pu8 = (*Memptr_pu8 | (*TempPtrBegin_pcu8 |*TempPtrNetwork_pcu8 | *TempPtrEnd_pcu8));
                    Memptr_pu8++;
                    TempPtrBegin_pcu8++;
                    TempPtrNetwork_pcu8++;
                    TempPtrEnd_pcu8++;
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
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        ReturnVal = E_OK;
    }
    return ReturnVal;
}

/**
 * \brief User API to clear timeout history bitfield
 *
 * \rba_service_id 79
 * \rba_reentrant
 * \rba_sync
 *
 * \param[in] ptr len_u8     = length of bitfied to be cleared
 *
 * \param[out] ptr *mem_ptr = Pointer to a location to clear bitfield
 *
 * \retval void
 *
 * \par Description:
 * API to clear timeout history bitfield
 */

FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ClearTimeoutHistory(rba_SyC_States_PostDrive_Bitfield_t *Memptr_pu8, uint8 len_u8)
{
    uint8 TempLength;

    // Check for invalid inputs
    if((len_u8 <= 0) || (len_u8 > RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH) || (Memptr_pu8 == NULL_PTR))
    {
        #if (RBA_SYC_DEVERRORDETECT == 1)
        (void)Det_ReportError((VAR(uint16,AUTOMATIC))RBA_SYC_MODULE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_INSTANCE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_CLEARTIMEOUTHISTORY_SERVICE_ID,
        (VAR(uint8, AUTOMATIC))RBA_SYC_STATES_POSTDRIVE_CLEARTIMEOUTHISTORY_ERROR_INVALID_INPUT);
        #endif
    }
    else
    {
        /* Specified location containing timeout history is cleared*/
        RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        {
            for (TempLength = 0; TempLength < len_u8 ; TempLength++)
            {
                *Memptr_pu8 = 0;
                Memptr_pu8++;
            }
        }
        RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    }
}

/**
 * \brief Internal function to Shift Zero into LSB of timeout history bitfield
 *
 * \rba_service_id 80
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * Internal function to Shift Zero in to LSB of timeout history bitfield
 */

static FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ShiftZero(void)
{
    uint8 BitMask_u8 = 0xFE;
    /*Shift 0 into timeout history bitfields on entering WAIT*/

    RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
    {
        rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8   = (uint8)((uint8)(rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8 << (uint8)0x01) & BitMask_u8 );
        rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8 = (uint8)((uint8)(rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8 << (uint8)0x01) & BitMask_u8 );
        rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8     = (uint8)((uint8)(rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8 << (uint8)0x01) & BitMask_u8 );
    }
    RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);


}


/**
 * \brief Internal function to update timeout history bitfield from once after initialization after NvM_ReadAll
 *
 * \rba_service_id 81
 * \rba_reentrant
 * \rba_sync
 *
 * \retval void
 *
 * \par Description:
 * Internal function to update bitfield from once after initialization
 */

FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ProlongerIndicationReadBack(void)
{
    NvM_RequestResultType   JobResult;
    Std_ReturnType ReturnVal;

    if(rba_SyC_States_PostDrive_TimeoutHistoryExecuteOneTime_u8 == 0)
    {
        /*Check for successful read of timeout history block*/
        ReturnVal = NvM_GetErrorStatus(NvMConf_NvMBlockDescriptor_rba_SyC_States_TimeoutHistory_Blk, &JobResult);

        if((ReturnVal == E_OK) && (JobResult == NVM_REQ_OK))
        {
            RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8   = rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_POSTDRIVE_BEGIN_BITFIELD_POSITION * RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH];
                rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8 = rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_POSTDRIVE_NETWORK_BITFIELD_POSITION * RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH];
                rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8     = rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_POSTDRIVE_END_BITFIELD_POSITION * RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH];
                rba_SyC_States_PostDrive_TimeoutHistoryExecuteOneTime_u8 = 1;
            }
            RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
        }
        /* NvM_ReadAll failed and update the timeout history as 0*/
        else
        {
            RBA_SYC_STATES_POSTDRIVE_ENTER_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
            {
                rba_SyC_States_PostDrive_TimeoutHistoryBegin_u8          = 0;
                rba_SyC_States_PostDrive_TimeoutHistoryNetwork_u8        = 0;
                rba_SyC_States_PostDrive_TimeoutHistoryEnd_u8            = 0;
                rba_SyC_States_PostDrive_TimeoutHistoryExecuteOneTime_u8 = 2;
            }
            RBA_SYC_STATES_POSTDRIVE_LEAVE_CRITICAL_SECTION(RBA_SYC_STATES_POSTDRIVE_CRITICAL_SECTION_ID);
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
