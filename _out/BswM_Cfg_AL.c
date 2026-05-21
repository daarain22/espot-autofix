/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */

/* includes*/
#include "BswM.h"
#include "Dem.h"
#include "Rte_BswM.h"
#include "SchM_BswM.h"

/******************************************************************************/

/* DEFINITION OF LOCAL MACROS */

/******************************************************************************/

/* DEFINITION OF LOCAL TYPES */

/******************************************************************************/

/* DECLARATION OF LOCAL FUNCTIONS */

/******************************************************************************/

/* DEFINITION OF LOCAL VARIABLES */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANTS */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANT POINTER TABLES */

/******************************************************************************/

/***************************************************************************************************************/
/* BswM actionlists */
/***************************************************************************************************************/

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* BswM Actionlist function 0 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_FullComm_AllBus( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - AI_ComM_Can1_ReqFullComm */
	BswM_Action_AI_ComM_Can1_ReqFullComm( &action_RetVal_u8 );

	/* Execute the Available Action - AI_ComM_Can2_ReqFullComm */
	BswM_Action_AI_ComM_Can2_ReqFullComm( &action_RetVal_u8 );

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

/* BswM Actionlist function 1 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_ComM_AllowComm( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - AI_AllowComm_Can1 */
	BswM_Action_AI_AllowComm_Can1( &action_RetVal_u8 );

	/* Execute the Available Action - AI_AllowComm_Can2 */
	BswM_Action_AI_AllowComm_Can2( &action_RetVal_u8 );

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

/* BswM Actionlist function 2 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_DRx_DTx_FA( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - A_DCM_DTx_FA */
	BswM_Action_A_DCM_DTx_FA( &action_RetVal_u8 );

	/* Abort the execution of Actionlist if the action returned E_NOT_OK */
	if ( action_RetVal_u8 == E_NOT_OK )
	{
		return;
	}
	else
	{
		/* Do Nothing */
	}

	/* Execute the Available Action - A_DCM_DRx_FA */
	BswM_Action_A_DCM_DRx_FA( &action_RetVal_u8 );

	/* Abort the execution of Actionlist if the action returned E_NOT_OK */
	if ( action_RetVal_u8 == E_NOT_OK )
	{
		return;
	}
	else
	{
		/* Do Nothing */
	}

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

/* BswM Actionlist function 3 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_ERx_ETx_FA( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - A_DCM_ERx_FA */
	BswM_Action_A_DCM_ERx_FA( &action_RetVal_u8 );

	/* Abort the execution of Actionlist if the action returned E_NOT_OK */
	if ( action_RetVal_u8 == E_NOT_OK )
	{
		return;
	}
	else
	{
		/* Do Nothing */
	}

	/* Execute the Available Action - A_DCM_ETx_FA */
	BswM_Action_A_DCM_ETx_FA( &action_RetVal_u8 );

	/* Abort the execution of Actionlist if the action returned E_NOT_OK */
	if ( action_RetVal_u8 == E_NOT_OK )
	{
		return;
	}
	else
	{
		/* Do Nothing */
	}

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

/* BswM Actionlist function 4 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_ERx_DTx_FA( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - A_DCM_ERx_FA */
	BswM_Action_A_DCM_ERx_FA( &action_RetVal_u8 );

	/* Execute the Available Action - A_DCM_DTx_FA */
	BswM_Action_A_DCM_DTx_FA( &action_RetVal_u8 );

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

/* BswM Actionlist function 5 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_DRx_ETx_FA( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - A_DCM_DRx_FA */
	BswM_Action_A_DCM_DRx_FA( &action_RetVal_u8 );

	/* Execute the Available Action - A_DCM_ETx_FA */
	BswM_Action_A_DCM_ETx_FA( &action_RetVal_u8 );

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

/* BswM Actionlist function 6 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_DNM_TX_FA( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - A_DCM_DNM_FA */
	BswM_Action_A_DCM_DNM_FA( &action_RetVal_u8 );

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

/* BswM Actionlist function 7 */

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_ENM_TX_FA( void )
{

	VAR(Std_ReturnType, AUTOMATIC) action_RetVal_u8;

	/* Invoke all the available actions in the assending order of ActionListItem index */

	/* Execute the Available Action - A_DCM_ENM_FA */
	BswM_Action_A_DCM_ENM_FA( &action_RetVal_u8 );

	action_RetVal_u8 = BSWM_NO_RET_VALUE; /* Avoid variable un-used compiler warning when only Rule or Action list is configured as action */

}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

