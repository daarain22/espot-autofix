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


#ifndef RBA_SYC_USER_H_
#define RBA_SYC_USER_H_

/**
 * \file rba_SyC_User.h
 * \addtogroup rba_SyC_User
 * \brief System Control header for System COntrol User.
 *
 * @{
 */


#include "Std_Types.h"




/**
 * \par
 *  Type definition for enum variables <scope>_prolongers.
 */

typedef enum{
    RBA_SYC_USER_SCOPE_WAITSCOPE_PROLONGERS = 0,
    RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_PROLONGERS = 1,
    RBA_SYC_USER_SCOPE_GLOBALSCOPE_PROLONGERS = 2,
    RBA_SYC_USER_SCOPE_WAITSCOPE_DELAYERS = 3,
    RBA_SYC_USER_SCOPE_POSTDRIVESCOPE_DELAYERS = 4,
    RBA_SYC_USER_SCOPE_PREPARESHUTDOWNSCOPE_DELAYERS = 5
}rba_SyC_User_Scope_Prolongers_ten;



/**
 * \par
 *  Type definition for Scope prolonger variables.
 */

typedef uint8 rba_SyC_User_Scope_Prolongers_t;


#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"
#ifndef RBA_SYC_USER_PROLONGER_FEATURE_DISABLE
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Prolongers[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Prolongers[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_GlobalScope_Prolongers[RBA_SYC_STATES_GLOBAL_SCOPE_PROLONGERS_LENGTH];

extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Delayers[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Delayers[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PrepareShutdownScope_Delayers[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];
#endif
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* runnables */
FUNC(void, AUTOMATIC) rba_SyC_User_MainFunction(void);

/* APIs to copy bitfields to SysA */
FUNC(void, AUTOMATIC) rba_SyC_User_ClearProlongers(rba_SyC_User_Scope_Prolongers_t *MemPtr_pau8, uint8 Length_u8);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_User_CopyProlongers(rba_SyC_User_Scope_Prolongers_t *MemPtr_pau8, uint8 Length_u8, rba_SyC_User_Scope_Prolongers_ten Scope_u8);
#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_USER_H_ */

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
