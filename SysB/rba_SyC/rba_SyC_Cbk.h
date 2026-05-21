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


#ifndef RBA_SYC_CBK_H_
#define RBA_SYC_CBK_H_

#include  "Std_Types.h"

/* Important:
 * All the functions declared in this file are only to be called by rba_SyC.
 * It is not allowed to call these functions anywhere else.
 * All the fucntions declared in this file have to be implemented by the integrator.
 */

#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


/******************************************************************************************
 MAIN TRANSITION callouts
 ******************************************************************************************/
FUNC(boolean, AUTOMATIC) rba_SyC_States_InitFinished(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_RequestDrive(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_DriveReleased(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareDriveFinished(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDriveFinished(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_RequestWait(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_WaitFinished(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdownFinished(void);


/* Reset Transitions */
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_RequestDrive_Reset(void);
FUNC(void, AUTOMATIC) rba_SyC_States_PrepareShutdown_RequestWait_Reset(void);
FUNC(void, AUTOMATIC) rba_SyC_States_Shutdown_RequestDrive_Reset(void);
FUNC(void, AUTOMATIC) rba_SyC_States_Shutdown_RequestWait_Reset(void);


/******************************************************************************************
 INIT TRANSITION callouts
 ******************************************************************************************/
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Init_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Startup1_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Startup2_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_Init_Startup3_Done(void);


/******************************************************************************************
 WAIT TRANSITION callouts
 ******************************************************************************************/
FUNC(boolean, AUTOMATIC) rba_SyC_States_Wait_Init_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_Wait_Network_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_Wait_RestartRequest(void);


/******************************************************************************************
 PREPARE_DRIVE TRANSITION callouts
 ******************************************************************************************/
FUNC(boolean, AUTOMATIC)  rba_SyC_States_PrepareDrive_Init_Done(void);
FUNC(boolean, AUTOMATIC)  rba_SyC_States_PrepareDrive_MainRelay_Done(void);


/******************************************************************************************
 POSTDRIVE TRANSITION callouts
 ******************************************************************************************/
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Init_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Diagnosis_Begin_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Storage_Begin_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Network_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Diagnosis_End_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Storage_End_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PostDrive_Network_Request(void);


/******************************************************************************************
 PREPARE_SHUTDOWN TRANSITION callouts
 ******************************************************************************************/
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_Init_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_Storage_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_Diagnosis_Done(void);
FUNC(boolean, AUTOMATIC) rba_SyC_States_PrepareShutdown_MainRelay_Done(void);


/******************************************************************************************
 ON-TRANSITION hooks
 ******************************************************************************************/
void rba_SyC_States_OnTransition_Init2Wait_Hook(void);
void rba_SyC_States_OnTransition_PrepareDrive2Drive_Hook(void);
void rba_SyC_States_OnTransition_Drive2PostDrive_Hook(void);
void rba_SyC_States_OnTransition_PostDrive2Drive_Hook(void);
void rba_SyC_States_OnTransition_PostDrive2Wait_Hook(void);
void rba_SyC_States_OnTransition_Wait2PrepareShutdown_Hook(void);
void rba_SyC_States_OnTransition_PrepareShutdown2Shutdown_Hook(void);


/******************************************************************************************
 INIT hooks
 ******************************************************************************************/
void rba_SyC_States_Init_OnEnter_Startup1_Hook(void);
void rba_SyC_States_Init_OnLeave_Startup1_Hook(void);
void rba_SyC_States_Init_OnEnter_Startup2_Hook(void);
void rba_SyC_States_Init_OnLeave_Startup2_Hook(void);
void rba_SyC_States_Init_OnEnter_Startup3_Hook(void);
void rba_SyC_States_Init_OnLeave_Startup3_Hook(void);


/******************************************************************************************
 WAIT hooks
 ******************************************************************************************/
void rba_SyC_States_OnLeave_Wait_Hook(void);

void rba_SyC_States_Wait_OnTransition_Delay2Init_Hook(void);
void rba_SyC_States_Wait_OnLeave_Prolong_Hook(void);


/******************************************************************************************
 DRIVE hooks
 ******************************************************************************************/
void rba_SyC_States_OnEnter_Drive_Hook(void);
void rba_SyC_States_OnLeave_Drive_Hook(void);


/******************************************************************************************
 POSTDRIVE hooks
 ******************************************************************************************/
void rba_SyC_States_OnLeave_Postdrive_Hook(void);
void rba_SyC_States_PostDrive_OnTransition_Delay2Network_Hook(void);

FUNC(boolean, extern) rba_SyC_States_PostDrive_TimeoutDisableCondition(void);


/******************************************************************************************
 PREPARE SHUTDOWN hooks
 ******************************************************************************************/
void rba_SyC_States_OnEnter_PrepareShutdown_Hook(void);
void rba_SyC_States_OnLeave_PrepareShutdown_Hook(void);

void rba_SyC_States_PrepareShutdown_OnEnter_MainRelay_Hook(void);
void rba_SyC_States_PrepareShutdown_OnLeave_MainRelay_Hook(void);
void rba_SyC_States_PrepareShutdown_OnEnter_Diagnosis_Hook(void);
void rba_SyC_States_PrepareShutdown_OnLeave_Diagnosis_Hook(void);
void rba_SyC_States_PrepareShutdown_OnEnter_Storage_Hook(void);
void rba_SyC_States_PrepareShutdown_OnLeave_Storage_Hook(void);



/******************************************************************************************
 SHUTDOWN hooks
 ******************************************************************************************/
void rba_SyC_States_Shutdown_Hook(void);



/* ShutdownServices */
FUNC(boolean, AUTOMATIC) rba_SyC_ShutdownServices_NetworkWakupDetected(void);
FUNC(boolean, AUTOMATIC) rba_SyC_ShutdownServices_CustomWakeupDetected(void);


#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"


#endif /* RBA_SYC_CBK_H_ */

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
