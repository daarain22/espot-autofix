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

#ifndef RBA_SYC_H_
#define RBA_SYC_H_

/**
 * \file rba_SyC_Prv.h
 * \ingroup SysB
 * \brief Internal header of system control.
 *
 * @{
 */

#include "rba_SyC_Prv_Rtc.h"

#include "rba_SyC.h"

/* measurement points */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
extern VAR(uint8, AUTOMATIC) rba_SyC_PowerOn_Reasons_MP;
extern VAR(uint8, AUTOMATIC) rba_SyC_EcuOffTime_Validity_MP;
extern VAR(uint8, AUTOMATIC) rba_SyC_States_Init_substate_MP;                  /// Sub-State of Init State-Machine
extern VAR(uint8, AUTOMATIC) rba_SyC_States_PostDrive_substate_MP;                                                                                              // Sub-State of PostDrive State-Machine
extern VAR(rba_SyC_User_PostDrive_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PostDrive_Prolongers_MP[RBA_SYC_STATES_POSTDRIVE_PROLONGERS_LENGTH];           // Prolongers of PostDrive State-Machine
extern VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryBegin_MP;                                                     // Measurement Point to indicate PostDrive timeout history for Begin
extern VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryNetwork_MP;                                                   // Measurement Point to indicate PostDrive timeout history for Network
extern VAR(rba_SyC_States_PostDrive_Bitfield_t, AUTOMATIC) rba_SyC_States_PostDrive_TimeoutHistoryEnd_MP;                                                       // Measurement Point to indicate PostDrive timeout history for End
extern VAR(uint8, AUTOMATIC) rba_SyC_States_PrepareDrive_substate_MP;                  /// Sub-State of PrepareDrive State-Machine
extern VAR(uint8, AUTOMATIC) rba_SyC_States_PrepareShutdown_substate_MP;                                                                                                          // Sub-State of PrepareShutdown State-Machine
extern VAR(rba_SyC_User_PrepareShutdown_State_Prolongers_t, AUTOMATIC) rba_SyC_States_PrepareShutdown_Prolongers_MP[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];            // Prolongers of PrepareShutdown State-Machine
extern VAR(rba_SyC_States_PrepareShutdown_Bitfield_t, AUTOMATIC) rba_SyC_States_PrepareShutdown_TimeoutHistoryComplete_MP;                                                        // Measurement Point to indicate PrepareShutdown timeout history Complete
extern VAR(uint8, AUTOMATIC) rba_SyC_States_Wait_substate_MP;                                                                                          /// Sub-State of Wait State-Machine
extern VAR(rba_SyC_User_Wait_State_Prolongers_t, AUTOMATIC) rba_SyC_States_Wait_Prolongers_MP[RBA_SYC_STATES_WAIT_PROLONGERS_LENGTH];                  /// Prolongers of Wait State-Machine
extern VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryProlong_MP;        // Measurement Point to indicate Wait timeout history for Prolong
extern VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryNetwork_MP;        // Measurement Point to indicate Wait timeout history for Network
extern VAR(rba_SyC_States_Wait_Bitfield_t, AUTOMATIC) rba_SyC_States_Wait_TimeoutHistoryDelay_MP;          // Measurement Point to indicate Wait timeout history for Delay
extern VAR(uint8, AUTOMATIC) rba_SyC_States_CurrentState_MP;                   /// Current state
extern VAR(uint8, AUTOMATIC) rba_SyC_States_PreviousState_MP;                  /// Previous state

extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Prolongers_MP[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];                        //  Measurement point for Wait Scope Prolongers
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Prolongers_MP[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];              //  Measurement point for PostDrive Scope Prolongers
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_GlobalScope_Prolongers_MP[RBA_SYC_STATES_GLOBAL_SCOPE_PROLONGERS_LENGTH];                    //  Measurement point for Global Scope Prolongers

extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_WaitScope_Delayers_MP[RBA_SYC_STATES_WAIT_SCOPE_PROLONGERS_LENGTH];                        //  Measurement point for Wait Scope Delayers
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PostDriveScope_Delayers_MP[RBA_SYC_STATES_POSTDRIVE_SCOPE_PROLONGERS_LENGTH];              //  Measurement point for PostDrive Scope Delayers
extern VAR(rba_SyC_User_Scope_Prolongers_t, AUTOMATIC) rba_SyC_User_PrepareShutdownScope_Delayers_MP[RBA_SYC_STATES_PREPARESHUTDOWN_PROLONGERS_LENGTH];        //  Measurement point for PrepareShutdown Delayers
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"

#define RBA_SYC_START_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"
extern VAR(uint32, AUTOMATIC) rba_SyC_EcuOffTime_Value_MP;
#define RBA_SYC_STOP_SEC_MEASUREMENT_32
#include "rba_SyC_Cfg_MemMap.h"


/** @} */

#endif /* RBA_SYC_H_ */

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
