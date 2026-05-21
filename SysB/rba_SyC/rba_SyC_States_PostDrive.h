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
 * \file rba_SyC_States_PostDrive.h
 * \addtogroup rba_SyC_States_PostDrive
 * \brief Header of system control's PostDrive sub-state-machine
 *
 * @{
 */

#ifndef RBA_SYC_STATES_POSTDRIVE_H_
#define RBA_SYC_STATES_POSTDRIVE_H_

#include "Std_Types.h"
#include "rba_SyC_Cfg.h"
#include "rba_SyC_User.h"
/**
 * \brief Datatype for PostDrive sub-states of system control.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum {
    RBA_SYC_STATES_POSTDRIVE_NOT_ACTIVE      =  0, //!< Sub-state machine is currently not active
    RBA_SYC_STATES_POSTDRIVE_INIT            =  1, //!< Sub-state machine is currently intilializing itself
    RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_BEGIN =  2, //!< Wait for diagnosis (e.g. DSM) activilties to be finished at the begin of PostDrive
    RBA_SYC_STATES_POSTDRIVE_STORAGE_BEGIN   =  3, //!< Wait for storage (e.g. EEP) activilties to be finished at the begin of PostDrive
    RBA_SYC_STATES_POSTDRIVE_PROLONG         =  4, //!< Wait for user defined prolonging (see User Handling) to be finished
    RBA_SYC_STATES_POSTDRIVE_NETWORK         =  5, //!< Wait for network (e.g. NWM) activilties to be finished
    RBA_SYC_STATES_POSTDRIVE_DIAGNOSIS_END   =  6, //!< Wait for Diagnosis activilties to be finished at the end of PostDrive
    RBA_SYC_STATES_POSTDRIVE_STORAGE_END     =  7, //!< Wait for storage activilties to be finished at the end of PostDrive
    RBA_SYC_STATES_POSTDRIVE_DELAY           =  8, //!< Wait up to a minimum calibrated time
    RBA_SYC_STATES_POSTDRIVE_FINISHED        =  9  //!< PostDrive has finished
} rba_SyC_States_PostDrive_States_ten;


/**
 * \brief Callback function-pointer type for PostDrive.
 *
 */
typedef boolean (*rba_SyC_States_PostDrive_Callback_tpfct)(void);

/**
 * \par
 *  Type definition for PostDrive timeout history bitfield.
 */
typedef uint8 rba_SyC_States_PostDrive_Bitfield_t;

/**
 * \par
 *  Datatype of Timeout history of Postdrive substates.
 */
typedef enum {
    rba_SyC_States_PostDrive_Begin   = 0, //!< Partname for Begin Phase
    rba_SyC_States_PostDrive_Network = 1, //!< Partname for Network substate
    rba_SyC_States_PostDrive_End     = 2, //!< Partname for End substate
    rba_SyC_States_PostDrive_Complete= 3  //!< Partname to get summary of all substate timeouts
}rba_SyC_States_PostDrive_timeout_history_ten;

/**
 * \par
 *  Type definition for Postdrive state prolonger.
 */
typedef uint8 rba_SyC_User_PostDrive_State_Prolongers_t;

#define RBA_SYC_STATES_POSTDRIVE_TIMEOUTHISTORY_LENGTH    1

#define RBA_SYC_STATES_POSTDRIVE_BEGIN_BITFIELD_POSITION      3
#define RBA_SYC_STATES_POSTDRIVE_NETWORK_BITFIELD_POSITION    4
#define RBA_SYC_STATES_POSTDRIVE_END_BITFIELD_POSITION        5

#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
extern VAR(rba_SyC_User_PostDrive_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PostDrive_Prolongers[RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH];
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* service ids */
#define RBA_SYC_STATES_POSTDRIVE_INIT_SERVICE_ID                      (70)
#define RBA_SYC_STATES_POSTDRIVE_MAINFUNCTION_SERVICE_ID              (71)
#define RBA_SYC_STATES_POSTDRIVE_COPYTIMEOUTHISTORY_SERVICE_ID        (72)
#define RBA_SYC_STATES_POSTDRIVE_CLEARTIMEOUTHISTORY_SERVICE_ID       (73)

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_MainFunction(void);


/* API */
FUNC(rba_SyC_States_PostDrive_States_ten, AUTOMATIC) rba_SyC_States_PostDrive_GetState(void);
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_SetNwmCallback(rba_SyC_States_PostDrive_Callback_tpfct ptr);
FUNC(rba_SyC_States_PostDrive_Callback_tpfct, AUTOMATIC) rba_SyC_States_PostDrive_GetNwmCallback(void);

FUNC(Std_ReturnType, AUTOMATIC)rba_SyC_States_PostDrive_CopyTimeoutHistory (rba_SyC_States_PostDrive_Bitfield_t *Memptr_pu8, uint8 len_u8, rba_SyC_States_PostDrive_timeout_history_ten partname_en);
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ClearTimeoutHistory(rba_SyC_States_PostDrive_Bitfield_t *Memptr_pu8, uint8 len_u8);
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ProlongerIndicationReadBack(void);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_States_PostDrive_CopyProlongers(rba_SyC_User_PostDrive_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8);
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ClearProlongers(rba_SyC_User_PostDrive_State_Prolongers_t *MemPtr_pau8, uint8 Length_u8);
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
FUNC(void, AUTOMATIC) rba_SyC_States_PostDrive_ProlongersNvMReadBackCheck(void);
#endif
#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/** @} */

#endif /* RBA_SYC_STATES_POSTDRIVE_H_ */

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
