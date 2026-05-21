/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\ComM$
* $Class_____:H$
* $Name______:ComM$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**
\defgroup COMM_H    COMM - AUTOSAR interfaces Upper Layer
*/

#ifndef COMM_H
#define COMM_H
/* EasyCASE ( 106
   Includes */
#include "ComM_Cfg.h"
#include "ComM_Dcm.h"
#include "ComM_BusSM.h"
#include "ComM_EcuMBswM.h"
#include "ComM_Nm.h"
#include "ComM_Main.h"
#include "Rte_ComM_Type.h"
/* EasyCASE ) */
/* EasyCASE ( 162
   #Defines */
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* EasyCASE ( 269
   VersionInfoStructure elements */
/************************************************************************/
/*  Name           : ComM_VersionInfoType                               */
/*  Description    : Vendor Information                                 */
/************************************************************************/

/**
 * @ingroup COMM_H
 *
 * ComM version information
 */
#define COMM_VENDOR_ID                          6u
/**
 * @ingroup COMM_H
 *
 * ComM Module ID
 */
#define COMM_MODULE_ID                          12u
/**
 * @ingroup COMM_H
 *
 * Autosar Release Major Version
 */
#define COMM_AR_RELEASE_MAJOR_VERSION           4u
/**
 * @ingroup COMM_H
 *
 * Autosar Release Minor Version
 */
#define COMM_AR_RELEASE_MINOR_VERSION           0u
/**
 * @ingroup COMM_H
 *
 * Autosar Release Revision Version
 */
#define COMM_AR_RELEASE_REVISION_VERSION        2u

/**
 * @ingroup COMM_H
 *
 * Software Major Version
 */
#define COMM_SW_MAJOR_VERSION                   18u

/**
 * @ingroup COMM_H
 *
 * Software Minor Version
 */
#define COMM_SW_MINOR_VERSION                   0u

/**
 * @ingroup COMM_H
 *
 * Software Patch Version
 */
#define COMM_SW_PATCH_VERSION                   1u




/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ( 168
   Type Definitions */
/* EasyCASE ) */
/* EasyCASE ( 38
   Compatibility Check */
/* EasyCASE ) */
/* EasyCASE ( 167
   Extern Declarations */
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
/* EasyCASE ( 195
   Code */
/**
 * @ingroup COMM_H
 *
 * Macro used to define ComM Code Section
 */
#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/* EasyCASE ( 226
   Function declaration */
/* EasyCASE ( 253
   ComM_Init */
/**
 * @ingroup COMM_H
 *
 * Description : Initializes the AUTOSAR Communication Manager and the
 *               communication stack and restarts the internal state
 *              machines. ComM shall initialize the communication
 *              stack with the corresponding configuration passed by
 *              EcuM.   \n
 *
 * @Param None \n
 * @return None \n
 */
extern FUNC(void,COMM_CODE) ComM_Init(void);
/* EasyCASE ) */
/* EasyCASE ( 254
   ComM_DeInit */
/**
 * @ingroup COMM_H
 *
 * Description : De-initializes (terminates) the AUTOSAR Communication
 *               Manager. This function shall De-initialize the
 *               Communication modul.Initializes the AUTOSAR
 *               Communication Manager. \n
 *  @Param None \n
 *  @return None \n
 */
extern FUNC(void,COMM_CODE) ComM_DeInit(void);

/**
 * @ingroup COMM_H
 *
 * This function Return current state, including sub-state,of the ComM state machine. \n
 *
 *  @param  In:      Channel - The Network Channel for the requested state of ComM state machine. \n
 *
 *  @param  Out:     State - State of the ComM channel state machine. \n
 *
 *  @return          E_OK: Successfully return current state of ComM state machine \n
 *                   E_NOT_OK: Return of current state of ComM state machine failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_GetState(
                                                        VAR(NetworkHandleType, COMM_VAR) Channel,
                                                        P2VAR(ComM_StateType, AUTOMATIC, COMM_VAR) State
                                                    );

/**
 * @ingroup COMM_H
 *
 * This function Returns the initialization status of the AUTOSAR Communication Manager. \n
 *
 *  @param  Out:     Status - COMM_UNINIT: The ComM is not initialized or not usable. Default value after startup \n
 *                                         or after ComM_DeInit() is called. \n
 *                            COMM_INIT: The ComM is initialized and usable. \n
 *
 *  @return          E_OK: Successfully return of initialization status \n
 *                   E_NOT_OK: Return of initialization status failed \n
 */
extern FUNC(Std_ReturnType,COMM_CODE) ComM_GetStatus
                                                (
                                                 P2VAR(ComM_InitStatusType, AUTOMATIC, COMM_VAR) Status
                                                );

/* EasyCASE ) */
/* EasyCASE ( 257
   ComM_RequestComMode */
/**
 * @ingroup COMM_H
 *
 * Requesting of a communication mode by a user.  \n
 *
 *  @param  In:     User - Handle of the user who requests a mode \n
 *                  ComMode - COMM_FULL_COMMUNICATION \n
 *                            COMM_NO_COMMUNICATION \n
 *
 *  @return          E_OK: Successfully changed to the new mode \n
 *                   E_NOT_OK: Changing to the new mode failed \n
 *                   COMM_E_MODE_LIMITATION: Mode can not be granted because of mode inhibition. \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType,COMM_CODE) ComM_RequestComMode
                                             (
                                              VAR(ComM_UserHandleType, COMM_VAR) User,
                                              VAR(ComM_ModeType, COMM_VAR) ComMode
                                             );
/* EasyCASE ) */
/* EasyCASE ( 258
   ComM_GetMaxComMode */
/**
 * @ingroup COMM_H
 *
 * Function to query the maximum allowed communication  mode of the corresponding user. \n
 *
 *  @param  In:     User - Handle of the user who requests a mode \n
 *
 *  @param out:     ComMode Name of the requested mode\n
 *
 *  @return          E_OK: Successfully returned maximum allowed Communication Mode \n
 *                   E_NOT_OK: Return of maximum allowed Communication Mode failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType,COMM_CODE) ComM_GetMaxComMode
                                            (
                                               VAR(ComM_UserHandleType, COMM_VAR) User,
                                               P2VAR(ComM_ModeType, AUTOMATIC, COMM_VAR) ComMode
                                            );
/* EasyCASE ) */
/* EasyCASE ( 259
   ComM_GetRequestedComMode */
/**
 * @ingroup COMM_H
 *
 * Function to query the currently requested communication mode of the corresponding user. \n
 *
 *  @param  In:     User - Handle of the user who requests a mode \n
 *
 *  @param out:     ComMode - Name of the requested mode \n
 *
 *  @return          E_OK: Successfully returned requested Communication Mode \n
 *                   E_NOT_OK: Return of requested Communication Mode failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType,COMM_CODE) ComM_GetRequestedComMode
                                                (
                                                   VAR(ComM_UserHandleType, COMM_VAR) User,
                                                   P2VAR(ComM_ModeType, AUTOMATIC, COMM_VAR) ComMode
                                                );
/* EasyCASE ) */
/* EasyCASE ( 260
   ComM_GetCurrentComMode */
/**
 * @ingroup COMM_H
 *
 * Function to query the current Communication Mode. \n
 *
 *  @param  In:     User - Handle of the user who requests a mode \n
 *
 *  @param out:     ComMode - Name of the Current mode \n
 *
 *  @return          E_OK: Successfully returned Communication Mode from Bus State Manager \n
 *                   E_NOT_OK: Return of Communication Mode from Bus State Manager failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType,COMM_CODE) ComM_GetCurrentComMode
                                                (
                                                   VAR(ComM_UserHandleType, COMM_VAR) User,
                                                   P2VAR(ComM_ModeType, AUTOMATIC, COMM_VAR) ComMode
                                                );


/* EasyCASE ) */
/* EasyCASE ( 267
   ComM_GetVersionInfo */
/**
 * @ingroup COMM_H
 *
 * This function returns the published information   \n
 *
 *  @param  Out: Versioninfo \n
 *
 *  @return None \n
 */

extern FUNC(void,COMM_CODE) ComM_GetVersionInfo
                                        (
                                          P2VAR(Std_VersionInfoType, AUTOMATIC, COMM_VAR) versioninfo
                                        );
/**
 * @ingroup COMM_H
 *
 * Function to query the currently requested communication mode of the corresponding user. \n
 *
 *  @param  In:     User - Handle of the user who requests a mode \n
 *
 *  @param out:     ComMode - Name of the requested mode \n
 *
 *  @return          E_OK: Successfully returned requested Communication Mode \n
 *                   E_NOT_OK: Return of requested Communication Mode failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_LimitChannelToNoComMode
										(
										VAR(NetworkHandleType, COMM_VAR) Channel,
										VAR(boolean, COMM_VAR) Status
										);
/**
 * @ingroup COMM_H
 *
 * Function to request or release limit to nocom  inhibition for the channel. \n
 *
*  @param  In:     Channel - Handle of the user who requests a mode  \n
 *
 *  @param out:     Status - request or release inhibition \n
 *
 *  @return          E_OK: Successfully returned requested Communication Mode \n
 *                   E_NOT_OK: Return of requested Communication Mode failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_LimitECUToNoComMode
										(
										VAR(boolean, COMM_VAR) Status
										);
/**
 * @ingroup COMM_H
 *
 * Function to request or release wake up inhibition for a channel. \n
 *
 *  @param  In:     Channel - Handle of the user who requests a mode \n
 *
 *  @param out:     Status - request or release inhibition \n
 *
 *  @return          E_OK: Successfully returned requested Communication Mode \n
 *                   E_NOT_OK: Return of requested Communication Mode failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_PreventWakeUp
										(
										VAR(NetworkHandleType, COMM_VAR) Channel,
										VAR(boolean, COMM_VAR) Status
										);
/**
 * @ingroup COMM_H
 *
 * Function to change the group classification value. \n
 *
 *  @param  In:     None \n
 *
 *  @param out:     Status - requested value of group classification \n
 *
 *  @return          E_OK: Successfully updated group classification status \n
 *                   E_NOT_OK: Updation of group classification failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_SetECUGroupClassification
										(
										VAR(ComM_InhibitionStatusType,COMM_VAR) Status
										);
/**
 * @ingroup COMM_H
 *
 * Function to query the inhibition counter value. \n
 *
 *  @param  In:     None \n
 *
 *  @param out:     CounterValue - pointer to store counter value \n
 *
 *  @return          E_OK: Successfully returned requested Communication Mode \n
 *                   E_NOT_OK: Return of requested Communication Mode failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_ReadInhibitCounter
										(
										  P2VAR(uint16, AUTOMATIC, COMM_APPL_DATA) CounterValue
										);
/**
 * @ingroup COMM_H
 *
 * Function to reset the value of inhibition counter. \n
 *
 *  @param  In:     None \n
 *
 *  @param out:     None \n
 *
 *  @return          E_OK: Successfully reset the counter \n
 *                   E_NOT_OK: resetting of counter failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_ResetInhibitCounter
										(
										void
										);
/**
 * @ingroup COMM_H
 *
 * Function to query the current inhibition status of the channel. \n
 *
 *  @param  In:     Channel - Handle of the channel  \n
 *
 *  @param In:     Status - pointer to store inhibition status \n
 *
 *  @return          E_OK: Successfully returned requested Communication Mode \n
 *                   E_NOT_OK: Return of requested Communication Mode failed \n
 *                   COMM_E_UNINIT: ComM not initialized \n
 */
extern FUNC(Std_ReturnType, COMM_CODE) ComM_GetInhibitionStatus
										(
										VAR(NetworkHandleType, COMM_VAR) Channel,
										P2VAR(ComM_InhibitionStatusType, AUTOMATIC, COMM_VAR) Status
										);
/* EasyCASE ) */
/* EasyCASE ) */
#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"
/* EasyCASE ) */
/* EasyCASE ) */
#endif /*COMM_H*/
/* EasyCASE ) */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00783223;CSCRM00878615;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00824220;CSCRM00788949;CSCRM00835835;CSCRM00797954;CSCRM00823949;CSCRM0
*   0774569;CSCRM00797886;CSCRM00813329;CSCRM00793370
* 
* AR40.16.2.0; 0     13.03.2015 BSH4KOR
*   CSCRM00707991	[ComM 4.0] Pnc issue
*   CSCRM00754309	[ComM 4.0] PN Statemachine redesign
*   CSCRM00788987	[ComStd] [ComM] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00782942	[COM - COMM 40] serialization after preperae action
* 
* AR40.16.0.0; 0     13.01.2015 BSH4KOR
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00759294	[CUBAS_ComM]All comstack components have to create the 
*   EA-Artefacts for the provided Interfaces to be used in Architectural Design.
*   CSCRM00754101	[ComM 4.0] Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration and measurement data in A2L
*   CSCRM00765395	[ComStd][ComSrv] Update doors specifications for Aspice 
*   compliant - Part1
*   CSCRM00765626	[ComM 40] : ComM redesign review points
* 
* AR40.15.2.0; 0     02.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.15.1.0; 0     12.11.2014 BSH4KOR
*   CSCRM00723283	[ComM] Activation of INPUT_VALIDATION1 in the AR4.0 COMP 
*   specific BAMF
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
* 
* $
*********************************************************************************************************
</BASDKey>*/
/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:ComM$
**********************************************************************************************************************
</BASDKey>*/
