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
 * \file rba_SyC_States_PrepareShutdown.h
 * \addtogroup rba_SyC_States_PrepareShutdown
 * \brief Header of system control's PrepareShutdown sub-state-machine
 *
 * @{
 */

#ifndef RBA_SYC_STATES_PREPARESHUTDOWN_H_
#define RBA_SYC_STATES_PREPARESHUTDOWN_H_

#include "Std_Types.h"
#include "rba_SyC_Cfg.h"
#include "rba_SyC_User.h"
/**
 * \brief Datatype for Init sub-states of system control.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum {
    RBA_SYC_STATES_PREPARE_SHUTDOWN_NOT_ACTIVE = 0, //!< Sub-state machine is currently not active
    RBA_SYC_STATES_PREPARE_SHUTDOWN_INIT       = 1, //!< Sub-state machine is currently intilializing itself
    RBA_SYC_STATES_PREPARE_SHUTDOWN_MAINRELAY  = 2, //!< Wait for Main-Relay diagnosis to be finished
    RBA_SYC_STATES_PREPARE_SHUTDOWN_DIAGNOSIS  = 3, //!< Wait for diagnosis (e.g. DSM) to be shutted dowon
    RBA_SYC_STATES_PREPARE_SHUTDOWN_STORAGE    = 4, //!< Wait for storage (e.g. EEP) to be shutted dowon
    RBA_SYC_STATES_PREPARE_SHUTDOWN_DELAY      = 5, //!< Wait up to a minimum calibrated time
    RBA_SYC_STATES_PREPARE_SHUTDOWN_FINISHED   = 6  //!< Shutdown preperations have finished
} rba_SyC_States_PrepareShutdown_States_ten;


/**
 * \par
 *  Type definition for Prepare Shutdown state prolonger.
 */
typedef uint8 rba_SyC_User_PrepareShutdown_State_Prolongers_t;

/**
 * \par
 *  Type definition for PrepareShutdown timeout history bitfield.
 */
typedef uint8 rba_SyC_States_PrepareShutdown_Bitfield_t;

/**
 * \par
 *  Datatype of Timeout history of PrepareShutdown substates.
 */
typedef enum {
    rba_SyC_States_PrepareShutdown_Complete = 0 //!< Partname to get summary of all substate timeouts
}rba_SyC_States_PrepareShutdown_timeout_history_ten;


#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
extern VAR(rba_SyC_User_PrepareShutdown_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prolongers[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


#define RBA_SYC_STATES_PREPARESHUTDOWN_TIMEOUTHISTORY_LENGTH    1

#define RBA_SYC_STATES_PREPARESHUTDOWN_COMPLETE_BITFIELD_POSITION      6

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* service ids */
#define RBA_SYC_STATES_PREPARESHUTDOWN_INIT_SERVICE_ID                      (60)
#define RBA_SYC_STATES_PREPARESHUTDOWN_MAINFUNCTION_SERVICE_ID              (61)
#define RBA_SYC_STATES_PREPARESHUTDOWN_COPYTIMEOUTHISTORY_SERVICE_ID        (62)
#define RBA_SYC_STATES_PREPARESHUTDOWN_CLEARTIMEOUTHISTORY_SERVICE_ID       (63)

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_MainFunction(void);


/* API */
FUNC(rba_SyC_States_PrepareShutdown_States_ten, AUTOMATIC) rba_SyC_States_PrepareShutdown_GetState(void);

FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_StatePassed(rba_SyC_States_PrepareShutdown_States_ten substate_ref);

FUNC(Std_ReturnType, AUTOMATIC)rba_SyC_States_PrepareShutdown_CopyTimeoutHistory (rba_SyC_States_PrepareShutdown_Bitfield_t *Memptr_pu8, uint8 len_u8, rba_SyC_States_PrepareShutdown_timeout_history_ten partname_en);
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ClearTimeoutHistory(rba_SyC_States_PrepareShutdown_Bitfield_t *Memptr_pu8, uint8 len_u8);

FUNC(void, AUTOMATIC) rba_SyC_States_PrpareShutDown_ProlongerIndicationReadBack(void);
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ClearProlongers(rba_SyC_User_PrepareShutdown_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_States_PrepareShutdown_CopyProlongers(rba_SyC_User_PrepareShutdown_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8);
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_ProlongersNvMReadBackCheck(void);
#endif

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/** @} */

#endif /* RBA_SYC_STATES_PREPAREDRIVE_H_ */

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
