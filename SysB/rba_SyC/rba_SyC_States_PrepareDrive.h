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


#ifndef RBA_SYC_STATES_PREPAREDRIVE_H_
#define RBA_SYC_STATES_PREPAREDRIVE_H_

/**
 * \file rba_SyC_States_PrepareDrive.h
 * \addtogroup rba_SyC_States_PrepareDrive
 * \brief Header of system control's PrepareDrive sub-state-machine
 *
 * @{
 */


#include "Std_Types.h"


/**
 * \brief Datatype for PostDrive sub-states of system control.
 *
 * \warning Do not rely on the numerical values. They may change in future.
 * They are only given here to help you debugging.
 */
typedef enum {
    RBA_SYC_STATES_PREPARE_DRIVE_NOT_ACTIVE = 0, //!< Sub-state machine is currently not active
    RBA_SYC_STATES_PREPARE_DRIVE_INIT       = 1, //!< Sub-state machine is currently intilializing itself
    RBA_SYC_STATES_PREPARE_DRIVE_MAINRELAY  = 2, //!< Wait for Main-Relay to be closed
    RBA_SYC_STATES_PREPARE_DRIVE_FINISHED   = 3  //!< Drive perperations have finished
} rba_SyC_States_PrepareDrive_States_ten;


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* service ids */
#define RBA_SYC_STATES_PREPAREDRIVE_INIT_SERVICE_ID                      (50)
#define RBA_SYC_STATES_PREPAREDRIVE_MAINFUNCTION_SERVICE_ID              (51)

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareDrive_Init(void);
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareDrive_MainFunction(void);


/* API */
FUNC(rba_SyC_States_PrepareDrive_States_ten, AUTOMATIC)  rba_SyC_States_PrepareDrive_GetState(void);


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
