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
 * @file rba_SyC_States_Wait.h
 * \addtogroup rba_SyC_States_Wait
 * \brief Header of system control's Wait sub-state-machine
 *
 * @{
 */

#ifndef RBA_SYC_STATES_WAIT_H_
#define RBA_SYC_STATES_WAIT_H_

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
    RBA_SYC_STATES_WAIT_NOT_ACTIVE = 0, //!< Sub-state machine is currently not active
    RBA_SYC_STATES_WAIT_INIT       = 1, //!< Sub-state machine is currently intilializing itself
    RBA_SYC_STATES_WAIT_PROLONG    = 2, //!< Wait for user prolongation to be released (see User Handling)
    RBA_SYC_STATES_WAIT_NETWORK    = 3, //!< Wait for network (e.g. NWM) activities to be finished
    RBA_SYC_STATES_WAIT_DELAY      = 4, //!< Wait up to a minimum calibrated time
    RBA_SYC_STATES_WAIT_FINISHED   = 5  //!< Complete initialization has finished
} rba_SyC_States_Wait_States_ten;


typedef boolean (*rba_SyC_States_Wait_Callback_tpfct)(void);

/**
 * \par
 *  Type definition for Wait timeout history bitfield.
 */
typedef uint8 rba_SyC_States_Wait_Bitfield_t;

/**
 * \par
 *  Type definition for Wait state prolonger.
 */
typedef uint8 rba_SyC_User_Wait_State_Prolongers_t;

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
extern VAR(rba_SyC_User_Wait_State_Prolongers_t, AUTOMATIC) rba_SyC_States_Wait_Prolongers[RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH];
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"


/**
 * \par
 *  Datatype of Timeout history of Wait substates.
 */
typedef enum {
    rba_SyC_States_Wait_Prolong  = 0, //!< Partname for Prolong substate
    rba_SyC_States_Wait_Network  = 1, //!< Partname for Network substate
    rba_SyC_States_Wait_Delay    = 2, //!< Partname for Delay substate
    rba_SyC_States_Wait_Complete = 3  //!< Partname to get summary of all substate timeouts
}rba_SyC_States_Wait_timeout_history_ten;

#define RBA_SYC_STATES_WAIT_TIMEOUTHISTORY_LENGTH    1

#define RBA_SYC_STATES_WAIT_PROLONG_BITFIELD_POSITION    0
#define RBA_SYC_STATES_WAIT_NETWORK_BITFIELD_POSITION    1
#define RBA_SYC_STATES_WAIT_DELAY_BITFIELD_POSITION      2


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* service ids */
#define RBA_SYC_STATES_WAIT_INIT_SERVICE_ID                      (40)
#define RBA_SYC_STATES_WAIT_MAINFUNCTION_SERVICE_ID              (41)
#define RBA_SYC_STATES_WAIT_COPYTIMEOUTHISTORY_SERVICE_ID        (42)
#define RBA_SYC_STATES_WAIT_CLEARTIMEOUTHISTORY_SERVICE_ID       (43)

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_MainFunction(void);


/* API */
FUNC(rba_SyC_States_Wait_States_ten, AUTOMATIC) rba_SyC_States_Wait_GetState(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_Wait_StatePassed(rba_SyC_States_Wait_States_ten substate_ref);

FUNC(void, AUTOMATIC) rba_SyC_States_Wait_SetNwmCallback(rba_SyC_States_Wait_Callback_tpfct ptr);
FUNC(rba_SyC_States_Wait_Callback_tpfct, AUTOMATIC) rba_SyC_States_Wait_GetNwmCallback(void);

FUNC(Std_ReturnType, AUTOMATIC)rba_SyC_States_Wait_CopyTimeoutHistory (rba_SyC_States_Wait_Bitfield_t *Memptr_pu8, uint8 len_u8, rba_SyC_States_Wait_timeout_history_ten partname_en );
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ClearTimeoutHistory(rba_SyC_States_Wait_Bitfield_t *Memptr_pu8, uint8 len_u8);

FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ProlongerIndicationReadBack(void);
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ClearProlongers(rba_SyC_User_Wait_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_States_Wait_CopyProlongers(rba_SyC_User_Wait_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8);
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
FUNC(void, AUTOMATIC) rba_SyC_States_Wait_ProlongersNvMReadBackCheck(void);
#endif

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/** @} */

#endif /* RBA_SYC_STATES_WAIT_H_ */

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
