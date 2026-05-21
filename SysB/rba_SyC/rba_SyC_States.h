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


#ifndef RBA_SYC_STATES_H
#define RBA_SYC_STATES_H


/**
 * \file rba_SyC_States.h
 * \addtogroup rba_SyC_States
 * \brief Header of system control's main state-machine
 *
 * @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


#include "Std_Types.h"
#include "rba_SyC_Prv_Time.h"
#include "rba_SyC_States_Wait.h"
#include "rba_SyC_States_PostDrive.h"
#include "rba_SyC_States_PrepareShutdown.h"
#include "SchM_rba_SyC.h"


/**
 * \brief Datatype for states of system control.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum
{
    RBA_SYC_STATES_BOOT                      =  0, //!< state before StartOS()
    RBA_SYC_STATES_INIT                      =  1, //!< state after StartOS()
    RBA_SYC_STATES_WAIT                      =  2, //!< state reached after wakeup or after postdrive
    RBA_SYC_STATES_PREPARE_DRIVE             =  3, //!< state preparing drive-ready (e.g. closing main relay by configuration)
    RBA_SYC_STATES_PREPARE_SHUTDOWN          =  4, //!< state preparing shutdown (e.g. shutdown NWM, EEP, DSM etc.)
    RBA_SYC_STATES_DRIVE                     =  5, //!< state indicating regular operation
    RBA_SYC_STATES_POSTDRIVE                 =  6, //!< state after drive state (e.g. for diagnosis)
    RBA_SYC_STATES_SHUTDOWN                  =  7  //!< state after ShutdownOS(), no cyclic execution only special software runs here
} rba_SyC_States_States_ten;

// IMPROTANT: the above numbering is used for array indexes. Do not change them unless you are really
// know what you are doing!

#define RBA_SYC_STATES_TIMEOUT_HISTORY_SIZE    ((RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH * 3) + (RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH * 3) + (RBA_SYC_STATES_PREPARESHUTDOWN_TIMEOUTHISTORY_LENGTH * 1))


#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
extern VAR (uint8, AUTOMATIC) rba_SyC_States_TimeoutHistory_au8[RBA_SYC_STATES_TIMEOUT_HISTORY_SIZE];
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

/**
 * \brief Datatype for duration of states of system control.
 */
typedef struct
{
    rba_SyC_Time_Ticks_t tiStart_u64;    //!< Timebase in ticks
    rba_SyC_Time_Ticks_t tiDuration_u64; //!< Current duration in ticks
} rba_SyC_States_Times_tst;

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* service ids */
#define RBA_SYC_STATES_INIT_SERVICE_ID                      (20)
#define RBA_SYC_STATES_MAINFUNCTION_SERVICE_ID              (21)

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_States_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_States_MainFunction(void);

/* API */
FUNC(rba_SyC_States_States_ten, AUTOMATIC) rba_SyC_States_GetCurrentState(void);
FUNC(rba_SyC_States_States_ten, AUTOMATIC) rba_SyC_States_GetPreviousState(void);
FUNC(rba_SyC_Time_10ms_t,       AUTOMATIC) rba_SyC_States_GetElapsedTimeOfState(rba_SyC_States_States_ten state);
FUNC(void,                      AUTOMATIC) rba_SyC_States_GetStatesAndTime(rba_SyC_States_States_ten* const current_state,
                                                                           rba_SyC_States_States_ten* const previous_state,
                                                                           rba_SyC_Time_10ms_t*  const current_time    );
FUNC(rba_SyC_Time_Ticks_t, AUTOMATIC)      rba_SyC_States_GetElapsedTicksOfState(rba_SyC_States_States_ten state);

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

/* RBA_SYC_STATES_H */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
