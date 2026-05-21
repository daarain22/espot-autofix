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

/*--------------------------------------------------------------------------*/
/*- Include files                                                          -*/
/*--------------------------------------------------------------------------*/

#include "BswM_Prv.h"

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

/* DEFINITION OF GLOBAL VARIABLES */

/******************************************************************************/

/*--------------------------------------------------------------------------*/
/*- definition of global functions                                             -*/
/*--------------------------------------------------------------------------*/

#ifdef BSWM_CFG_MULTICORE_ENABLED
#if( BSWM_CFG_MULTICORE_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/***********************************************************
 * Function name: Std_ReturnType BswM_TriggerStartUpPhase2( CoreIdType CoreID )
 * Description: Function called by BswM to start phase two on a slave core.
 * Parameter  CoreID: The identifier of the slave core.
 * Return Std_ReturnType: E_OK: Task has been started correctly
 *						 E_OS_CORE: Error during task creation
 * Remarks:
 ***********************************************************/
FUNC(Std_ReturnType, BSWM_CODE) BswM_TriggerStartUpPhase2
(
		VAR(CoreIdType, AUTOMATIC) CoreID
)
{

#if ( BSWM_NO_OF_RTESTART_COREIDS > 0 )

	/* Local variables defined for this function. */
	VAR(Std_ReturnType, AUTOMATIC) taskStatusRet_u8 = E_OS_CORE;

	/* select the core on which Rte need to be started */
	switch( CoreID )
	{

		default:
		{
			/* Passed Core Id is not Configured / Multi core feature is not supported */
			/* Do nothing */
		}
		break;
	}

	/* Check any error during task creation */
	if( E_OK != taskStatusRet_u8 )
	{
		/* Error during task creation */
		taskStatusRet_u8 = E_OS_CORE;
	}

	/* Return the function Status */
	return(taskStatusRet_u8);

#else
	/* To avoid compiler warnings if no CoreId is configured */
	(void)CoreID;

	/* Return the function Status */
	return(E_OS_CORE);

#endif /* ( BSWM_NO_OF_RTESTART_COREIDS > 0 ) */

}

/***********************************************************
 * Function name: Std_ReturnType BswM_TriggerSlaveRTEStop( CoreIdType CoreID )
 * Description: Function called by BswM to stop the RTE of a slave core.
 * Parameter  CoreID: The identifier of the slave core.
 * Return Std_ReturnType: E_OK: Task has been started correctly
 *                        E_OS_CORE: Error during task creation
 * Remarks:
 ***********************************************************/
FUNC(Std_ReturnType, BSWM_CODE) BswM_TriggerSlaveRTEStop
(
		VAR(CoreIdType, AUTOMATIC) CoreID
)
{
#if ( BSWM_NO_OF_RTESTOP_COREIDS > 0 )

	/* Local variables defined for this function. */
	VAR(Std_ReturnType, AUTOMATIC) taskStatusRet_u8 = E_OS_CORE;

	/* select the core on which Rte need to be stoped */
	switch( CoreID )
	{

		default:
		{
			/* Passed Core Id is not Configured / Multi core feature is not supported */
			/* Do nothing */
		}
		break;
	}

	/* Check any error during task creation */
	if( E_OK != taskStatusRet_u8 )
	{
		/* Error during task creation */
		taskStatusRet_u8 = E_OS_CORE;
	}

	/* Return the function Status */
	return (taskStatusRet_u8);

#else
	/* To avoid compiler warnings if no CoreId is configured */
	(void)CoreID;

	/* Return the function Status */
	return(E_OS_CORE);

#endif /* ( BSWM_NO_OF_RTESTOP_COREIDS > 0 ) */

}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_RB_MULTICORE_ENABLED == TRUE ) */
#endif /* BSWM_RB_MULTICORE_ENABLED */

