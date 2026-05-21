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
#include "Rte_BswM.h"
#include "SchM_BswM.h"

/******************************************************************************/

/* DEFINITION OF LOCAL MACROS */

/******************************************************************************/

/* DEFINITION OF LOCAL TYPES */

/******************************************************************************/

/* DEFINITION OF LOCAL VARIABLES */

/******************************************************************************/

/* the following variables will be set when the corresponding rule is executed during deferred processing */

#define BSWM_START_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_ReqFullComm;
static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_AllowComm;
static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_DTx_FA;
static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_ETx_FA;
static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_DTx_FA;
static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_ETx_FA;
static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DNM_TX_FA;
static VAR(boolean, BSWM_VAR) BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ENM_TX_FA;

#define BSWM_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANTS */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANT POINTER TABLES */

/******************************************************************************/

/* DECLARATION OF LOCAL FUNCTIONS */

/******************************************************************************/

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

/* Array to store the state of the rules */
static VAR(BswM_RuleInitState_ten, AUTOMATIC) BswM_Prv_RuleState [BSWM_NO_OF_RULES] =
{

	BSWM_UNDEFINED, /* AR_OS_Task10ms_ReqFullComm */
	BSWM_UNDEFINED, /* AR_OS_Task10ms_AllowComm */
	BSWM_FALSE, /* MR_DCM_DRx_DTx_FA */
	BSWM_FALSE, /* MR_DCM_ERx_ETx_FA */
	BSWM_FALSE, /* MR_DCM_ERx_DTx_FA */
	BSWM_FALSE, /* MR_DCM_DRx_ETx_FA */
	BSWM_FALSE, /* MR_DCM_DNM_TX_FA */
	BSWM_FALSE, /* MR_DCM_ENM_TX_FA */
};

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

/***********************************************************
 * Function name: BswM_Cfg_ClearFlgDrfdRuleExecuted
 * Description: Internal function to clear the Rule executed flags for Deferred requests
 * Parameter: none
 * Return value: none
 * Remarks:
 ***********************************************************/
#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_Cfg_ClearFlgDrfdRuleExecuted( void )
{
	BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_ReqFullComm = FALSE;
	BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_AllowComm = FALSE;
	BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_DTx_FA = FALSE;
	BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_ETx_FA = FALSE;
	BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_DTx_FA = FALSE;
	BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_ETx_FA = FALSE;
	BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DNM_TX_FA = FALSE;
	BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ENM_TX_FA = FALSE;
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/***************************************************************************************************************/
/* BswM Arbitration Functions */
/***************************************************************************************************************/

#ifdef BSWM_COMM_ENABLED
#if (BSWM_COMM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - ComMIndication */
FUNC(void, BSWM_CODE) BswM_CalcRule_ComMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{

	/* To avoid "unused parameter" compiler warning */
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_CANSM_ENABLED
#if (BSWM_CANSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - CANSMIndication */
FUNC (void, BSWM_CODE) BswM_CalcRule_CanSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{

	/* To avoid "unused parameter" compiler warning */
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_DCM_ENABLED
#if (BSWM_DCM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Calculate Rule function - DcmComModeRequest */
FUNC(void, BSWM_CODE) BswM_CalcRule_DcmComModeRequest( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{

	/* Check for the DCM COMM Channel number - ComMChannel_PT_CAN */
	if( 0 == Network )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_DCM_DRX_DTX_FA)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_DTx_FA)) )
			{
				/* Evaluate the rule - MR_DCM_DRx_DTx_FA */
				BswM_Rule_MR_DCM_DRx_DTx_FA();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_DTx_FA = TRUE;
			}

		}
	}

	/* Check for the DCM COMM Channel number - ComMChannel_PT_CAN */
	if( 0 == Network )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_DCM_ERX_ETX_FA)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_ETx_FA)) )
			{
				/* Evaluate the rule - MR_DCM_ERx_ETx_FA */
				BswM_Rule_MR_DCM_ERx_ETx_FA();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_ETx_FA = TRUE;
			}

		}
	}

	/* Check for the DCM COMM Channel number - ComMChannel_PT_CAN */
	if( 0 == Network )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_DCM_ERX_DTX_FA)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_DTx_FA)) )
			{
				/* Evaluate the rule - MR_DCM_ERx_DTx_FA */
				BswM_Rule_MR_DCM_ERx_DTx_FA();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ERx_DTx_FA = TRUE;
			}

		}
	}

	/* Check for the DCM COMM Channel number - ComMChannel_PT_CAN */
	if( 0 == Network )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_DCM_DRX_ETX_FA)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_ETx_FA)) )
			{
				/* Evaluate the rule - MR_DCM_DRx_ETx_FA */
				BswM_Rule_MR_DCM_DRx_ETx_FA();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DRx_ETx_FA = TRUE;
			}

		}
	}

	/* Check for the DCM COMM Channel number - ComMChannel_PT_CAN */
	if( 0 == Network )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_DCM_D_NM_TX_FA)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DNM_TX_FA)) )
			{
				/* Evaluate the rule - MR_DCM_DNM_TX_FA */
				BswM_Rule_MR_DCM_DNM_TX_FA();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_DNM_TX_FA = TRUE;
			}

		}
	}

	/* Check for the DCM COMM Channel number - ComMChannel_PT_CAN */
	if( 0 == Network )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_DCM_E_NM_TX_FA)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ENM_TX_FA)) )
			{
				/* Evaluate the rule - MR_DCM_ENM_TX_FA */
				BswM_Rule_MR_DCM_ENM_TX_FA();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_MR_DCM_ENM_TX_FA = TRUE;
			}

		}
	}

	/* To avoid "unused parameter" compiler warning */
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if (BSWM_GENERIC_REQUEST_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - GenericRequest */
FUNC(void, BSWM_CODE) BswM_CalcRule_GenericRequest( VAR(BswM_UserType, AUTOMATIC) Requesting_user, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{

	/* Check for the Mode Requester ID - MRP_OsTask10ms */
	if( 1 == Requesting_user )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_OS_TASK10MS_REQFULLCOMM)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_ReqFullComm)) )
			{
				/* Evaluate the rule - AR_OS_Task10ms_ReqFullComm */
				BswM_Rule_AR_OS_Task10ms_ReqFullComm();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_ReqFullComm = TRUE;
			}

		}
	}

	/* Check for the Mode Requester ID - MRP_OsTask10ms */
	if( 1 == Requesting_user )
	{
		/* Check if the ModeValues are not undefined before Mode Arbitration */
		if(BSWMMODEVALUE_LE_OS_TASK10MS_ALLOWCOMM)
		{

			/* In case of Deferred requests, evaluate the Rule only if it is not evaluated already */
			if( (requestProcessing == BSWM_IMMEDIATE) || ((requestProcessing == BSWM_DEFERRED) && (!BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_AllowComm)) )
			{
				/* Evaluate the rule - AR_OS_Task10ms_AllowComm */
				BswM_Rule_AR_OS_Task10ms_AllowComm();
			}
			if( requestProcessing == BSWM_DEFERRED )
			{
				BswM_Cfg_flgDrfdRuleExecuted_AR_OS_Task10ms_AllowComm = TRUE;
			}

		}
	}

	/* To avoid "unused parameter" compiler warning */
	(void)Requesting_user;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_RB_COMMPNC_ENABLED
#if (BSWM_RB_COMMPNC_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - ComMPncRequest */
FUNC(void, BSWM_CODE) BswM_CalcRule_ComMPncRequest( VAR(PNCHandleType, AUTOMATIC) PNC, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)PNC;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_DCM_ENABLED
#if (BSWM_DCM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Calculate Rule function - DcmApplicationUpdatedindication */
FUNC(void, BSWM_CODE) BswM_CalcRule_DcmApplicationUpdatedIndication( VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing)
{
	/* To avoid "unused parameter" compiler warning */
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_ECUM_ENABLED
#if (BSWM_ECUM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - EcuMIndication */
FUNC(void, BSWM_CODE) BswM_CalcRule_EcuMIndication( VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing)
{
	/* To avoid "unused parameter" compiler warning */
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_ECUM_ENABLED
#if (BSWM_ECUM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Calculate Rule function - EcuMWakeupSource */
FUNC(void, BSWM_CODE) BswM_CalcRule_EcuMWakeupSource( VAR(uint8, AUTOMATIC) IdxEcuMAllWakSrc_u8, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)IdxEcuMAllWakSrc_u8;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_ETHSM_ENABLED
#if (BSWM_ETHSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - EthSMIndication */
FUNC(void, BSWM_CODE) BswM_CalcRule_EthSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_FRSM_ENABLED
#if (BSWM_FRSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - FrSMIndication */
FUNC(void, BSWM_CODE) BswM_CalcRule_FrSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_LINSM_ENABLED
#if (BSWM_LINSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - LinSMIndication */
FUNC(void, BSWM_CODE) BswM_CalcRule_LinSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_LINSM_ENABLED
#if (BSWM_LINSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Calculate Rule function - LinScheduleIndication */
FUNC(void, BSWM_CODE) BswM_CalcRule_LinScheduleIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_LINTP_ENABLED
#if (BSWM_LINTP_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function - LinTpModeRequest */
FUNC(void, BSWM_CODE) BswM_CalcRule_LinTpModeRequest( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)Network;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_NVM_ENABLED
#if (BSWM_NVM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Calculate Rule function NvMRequest */
FUNC(void, BSWM_CODE) BswM_CalcRule_NvMRequest( VAR(NvM_BlockIdType, AUTOMATIC) Block, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)Block;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_NVM_ENABLED
#if (BSWM_NVM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Calculate Rule function NvMJobModeIndication */
FUNC(void, BSWM_CODE) BswM_CalcRule_NvMJobModeIndication( VAR(uint8, AUTOMATIC) ServiceId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	/* To avoid "unused parameter" compiler warning */
	(void)ServiceId;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_SD_ENABLED
#if (BSWM_SD_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function SdClientServiceCurrentState */
FUNC(void, BSWM_CODE) BswM_CalcRule_SdClientServiceCurrentState( VAR(uint16, AUTOMATIC) SdClientServiceHandleId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)SdClientServiceHandleId;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_SD_ENABLED
#if (BSWM_SD_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function SdConsumedEventGroupCurrentState */
FUNC(void, BSWM_CODE) BswM_CalcRule_SdConsumedEventGroupCurrentState( VAR(uint16, AUTOMATIC) SdConsumedEventGroupHandleId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)SdConsumedEventGroupHandleId;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_SD_ENABLED
#if (BSWM_SD_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function SdEventHandlerCurrentState */
FUNC(void, BSWM_CODE) BswM_CalcRule_SdEventHandlerCurrentState( VAR(uint16, AUTOMATIC) SdEventHandlerHandleId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing )
{
	(void)SdEventHandlerHandleId;
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_WDGM_ENABLED
#if (BSWM_WDGM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"
/* Calculate Rule function WdgMRequestPartitionReset */
FUNC(void, BSWM_CODE) BswM_CalcRule_WdgMRequestPartitionReset( VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing)
{
	(void)requestProcessing;
}
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif
#endif

/***************************************************************************************************************/
/* BswM Rules */
/***************************************************************************************************************/

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* BswM rule function 1 */

FUNC(void, BSWM_CODE) BswM_Rule_AR_OS_Task10ms_ReqFullComm( void )
{

	if(BSWMLOGEXP_LE_OS_TASK10MS_REQFULLCOMM)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_FullComm_AllBus */
		BswM_ActionList_AL_FullComm_AllBus( );

		/* Change the state of the rule - AR_OS_Task10ms_ReqFullComm */
		BswM_Prv_RuleState[0] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - AR_OS_Task10ms_ReqFullComm */
		BswM_Prv_RuleState[0] = BSWM_FALSE;
	}
}

/* BswM rule function 2 */

FUNC(void, BSWM_CODE) BswM_Rule_AR_OS_Task10ms_AllowComm( void )
{

	if(BSWMLOGEXP_LE_OS_TASK10MS_ALLOWCOMM)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_ComM_AllowComm */
		BswM_ActionList_AL_ComM_AllowComm( );

		/* Change the state of the rule - AR_OS_Task10ms_AllowComm */
		BswM_Prv_RuleState[1] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - AR_OS_Task10ms_AllowComm */
		BswM_Prv_RuleState[1] = BSWM_FALSE;
	}
}

/* BswM rule function 3 */

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_DRx_DTx_FA( void )
{

	if(BSWMLOGEXP_LE_DCM_DRX_DTX_FA)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_DCM_DRx_DTx_FA */
		BswM_ActionList_AL_DCM_DRx_DTx_FA( );

		/* Change the state of the rule - MR_DCM_DRx_DTx_FA */
		BswM_Prv_RuleState[2] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - MR_DCM_DRx_DTx_FA */
		BswM_Prv_RuleState[2] = BSWM_FALSE;
	}
}

/* BswM rule function 4 */

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_ERx_ETx_FA( void )
{

	if(BSWMLOGEXP_LE_DCM_ERX_ETX_FA)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_DCM_ERx_ETx_FA */
		BswM_ActionList_AL_DCM_ERx_ETx_FA( );

		/* Change the state of the rule - MR_DCM_ERx_ETx_FA */
		BswM_Prv_RuleState[3] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - MR_DCM_ERx_ETx_FA */
		BswM_Prv_RuleState[3] = BSWM_FALSE;
	}
}

/* BswM rule function 5 */

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_ERx_DTx_FA( void )
{

	if(BSWMLOGEXP_LE_DCM_ERX_DTX_FA)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_DCM_ERx_DTx_FA */
		BswM_ActionList_AL_DCM_ERx_DTx_FA( );

		/* Change the state of the rule - MR_DCM_ERx_DTx_FA */
		BswM_Prv_RuleState[4] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - MR_DCM_ERx_DTx_FA */
		BswM_Prv_RuleState[4] = BSWM_FALSE;
	}
}

/* BswM rule function 6 */

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_DRx_ETx_FA( void )
{

	if(BSWMLOGEXP_LE_DCM_DRX_ETX_FA)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_DCM_DRx_ETx_FA */
		BswM_ActionList_AL_DCM_DRx_ETx_FA( );

		/* Change the state of the rule - MR_DCM_DRx_ETx_FA */
		BswM_Prv_RuleState[5] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - MR_DCM_DRx_ETx_FA */
		BswM_Prv_RuleState[5] = BSWM_FALSE;
	}
}

/* BswM rule function 7 */

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_DNM_TX_FA( void )
{

	if(BSWMLOGEXP_LE_DCM_D_NM_TX_FA)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_DCM_DNM_TX_FA */
		BswM_ActionList_AL_DCM_DNM_TX_FA( );

		/* Change the state of the rule - MR_DCM_DNM_TX_FA */
		BswM_Prv_RuleState[6] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - MR_DCM_DNM_TX_FA */
		BswM_Prv_RuleState[6] = BSWM_FALSE;
	}
}

/* BswM rule function 8 */

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_ENM_TX_FA( void )
{

	if(BSWMLOGEXP_LE_DCM_E_NM_TX_FA)
	{
		/* True Action list */
		/* Conditional */
		/* Make a call to the corresponding action list item - AL_DCM_ENM_TX_FA */
		BswM_ActionList_AL_DCM_ENM_TX_FA( );

		/* Change the state of the rule - MR_DCM_ENM_TX_FA */
		BswM_Prv_RuleState[7] = BSWM_TRUE;
	}

	else
	{

		/* Change the state of the rule - MR_DCM_ENM_TX_FA */
		BswM_Prv_RuleState[7] = BSWM_FALSE;
	}
}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

