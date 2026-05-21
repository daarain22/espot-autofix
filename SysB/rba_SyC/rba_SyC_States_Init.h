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
 * \file rba_SyC_States_Init.h
 * \addtogroup rba_SyC_States_Init
 * \brief Header of system control's Init sub-state-machine
 *
 * @{
 */

#ifndef RBA_SYC_STATES_INIT_H_
#define RBA_SYC_STATES_INIT_H_

#include "Std_Types.h"


/**
 * \brief Datatype for Init sub-states of system control.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum {
    RBA_SYC_STATES_INIT_NOT_ACTIVE = 0, //!< Sub-state machine is currently not active
    RBA_SYC_STATES_INIT_INIT       = 1, //!< Sub-state machine is currently intilializing itself
    RBA_SYC_STATES_INIT_STARTUP1   = 2, //!< BSW initialization before NvM_ReadAll has finished
    RBA_SYC_STATES_INIT_STARTUP2   = 3, //!< BSW initialization after NvM_ReadAll has finished
    RBA_SYC_STATES_INIT_STARTUP3   = 4, //!< ASW initialization (after BSW initialization)
    RBA_SYC_STATES_INIT_FINISHED   = 5  //!< Complete initialization has finished
} rba_SyC_States_Init_States_ten;



#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* service ids */
#define RBA_SYC_STATES_INIT_INIT_SERVICE_ID                      (30)
#define RBA_SYC_STATES_INIT_MAINFUNCTION_SERVICE_ID              (31)

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_States_Init_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_States_Init_MainFunction(void);

/* API */

/**
 * @brief User API to get current sub-state of state Init
 */
FUNC(rba_SyC_States_Init_States_ten, AUTOMATIC) rba_SyC_States_Init_GetState(void);

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_STATES_INIT_H_ */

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
