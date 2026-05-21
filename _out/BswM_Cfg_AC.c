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
#include "BswM_Prv.h"
#include "Rte_BswM.h"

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
/* BswM actions */
/***************************************************************************************************************/

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* BswM Action function AI_ComM_Can1_ReqFullComm */
FUNC(void, BSWM_CODE) BswM_Action_AI_ComM_Can1_ReqFullComm( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{

	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* Switch the communication mode for a ComM User - ComMUser_PT_CAN */
	*action_RetVal_pu8 = ComM_RequestComMode( 0, COMM_FULL_COMMUNICATION );

}

/* BswM Action function AI_ComM_Can2_ReqFullComm */
FUNC(void, BSWM_CODE) BswM_Action_AI_ComM_Can2_ReqFullComm( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{

	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* Switch the communication mode for a ComM User - ComMUser_APPL_CAN */
	*action_RetVal_pu8 = ComM_RequestComMode( 1, COMM_FULL_COMMUNICATION );

}

/* BswM Action function AI_AllowComm_Can1 */
FUNC(void, BSWM_CODE) BswM_Action_AI_AllowComm_Can1( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{

	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* Allow or block communication for the ComM Channel - ComMChannel_PT_CAN */
	ComM_CommunicationAllowed( 0, TRUE );

}

/* BswM Action function AI_AllowComm_Can2 */
FUNC(void, BSWM_CODE) BswM_Action_AI_AllowComm_Can2( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{

	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* Allow or block communication for the ComM Channel - ComMChannel_APPL_CAN */
	ComM_CommunicationAllowed( 1, TRUE );

}

/* BswM Action function A_DCM_DRx_FA */
FUNC(void, BSWM_CODE) BswM_Action_A_DCM_DRx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{
	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* PDU Groups that should be disabled */
	/* Update only the Group vector here,Com_IpduGroupControl() is called at the end of the BswM API */

	/* ComIPduGroup - ASSISTENZ_PARKEN_HIGH_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 11, FALSE );

	/* ComIPduGroup - KOM_FAHREN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 21, FALSE );

	/* ComIPduGroup - KOM_PRUEFEN_ANALYSE_DIAGNOSE_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 15, FALSE );

	/* ComIPduGroup - KOM_WOHNEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 7, FALSE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_HERSTELLEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 17, FALSE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_BEENDEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 5, FALSE );

	/* ComIPduGroup - KOM_STANDFUNKTIONEN_KUNDE_NICHT_IM_FZG_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 9, FALSE );

	/* ComIPduGroup - KOM_PARKEN_BN_NIO_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 19, FALSE );

	/* ComIPduGroup - LADEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 3, FALSE );

	/* ComIPduGroup - KOM_PARKEN_BN_IO_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 13, FALSE );

	/* ComIPduGroup - ENTERTAINMENTBETRIEB_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 1, FALSE );

	/* Enable the flag, PDU group switch action has been performed */
	BswM_PduGrpSwt_b = TRUE;

}

/* BswM Action function A_DCM_ERx_FA */
FUNC(void, BSWM_CODE) BswM_Action_A_DCM_ERx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{
	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* PDU Groups that should be enabled */
	/* Update only the Group vector here,Com_IpduGroupControl() is called at the end of the BswM API */

	/* ComIPduGroup - ASSISTENZ_PARKEN_HIGH_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 11, TRUE );

	/* ComIPduGroup - KOM_FAHREN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 21, TRUE );

	/* ComIPduGroup - KOM_PRUEFEN_ANALYSE_DIAGNOSE_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 15, TRUE );

	/* ComIPduGroup - KOM_WOHNEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 7, TRUE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_HERSTELLEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 17, TRUE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_BEENDEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 5, TRUE );

	/* ComIPduGroup - KOM_STANDFUNKTIONEN_KUNDE_NICHT_IM_FZG_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 9, TRUE );

	/* ComIPduGroup - KOM_PARKEN_BN_NIO_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 19, TRUE );

	/* ComIPduGroup - LADEN_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 3, TRUE );

	/* ComIPduGroup - KOM_PARKEN_BN_IO_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 13, TRUE );

	/* ComIPduGroup - ENTERTAINMENTBETRIEB_ON_CAN_FA_RX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 1, TRUE );

	/* Enable the flag, PDU group switch action has been performed */
	BswM_PduGrpSwt_b = TRUE;

}

/* BswM Action function A_DCM_DTx_FA */
FUNC(void, BSWM_CODE) BswM_Action_A_DCM_DTx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{
	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* PDU Groups that should be disabled */
	/* Update only the Group vector here,Com_IpduGroupControl() is called at the end of the BswM API */

	/* ComIPduGroup - ENTERTAINMENTBETRIEB_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 0, FALSE );

	/* ComIPduGroup - LADEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 2, FALSE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_BEENDEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 4, FALSE );

	/* ComIPduGroup - KOM_WOHNEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 6, FALSE );

	/* ComIPduGroup - KOM_STANDFUNKTIONEN_KUNDE_NICHT_IM_FZG_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 8, FALSE );

	/* ComIPduGroup - ASSISTENZ_PARKEN_HIGH_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 10, FALSE );

	/* ComIPduGroup - KOM_PARKEN_BN_IO_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 12, FALSE );

	/* ComIPduGroup - KOM_PRUEFEN_ANALYSE_DIAGNOSE_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 14, FALSE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_HERSTELLEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 16, FALSE );

	/* ComIPduGroup - KOM_PARKEN_BN_NIO_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 18, FALSE );

	/* ComIPduGroup - KOM_FAHREN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 20, FALSE );

	/* Enable the flag, PDU group switch action has been performed */
	BswM_PduGrpSwt_b = TRUE;

}

/* BswM Action function A_DCM_ETx_FA */
FUNC(void, BSWM_CODE) BswM_Action_A_DCM_ETx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{
	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* PDU Groups that should be enabled */
	/* Update only the Group vector here,Com_IpduGroupControl() is called at the end of the BswM API */

	/* ComIPduGroup - ENTERTAINMENTBETRIEB_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 0, TRUE );

	/* ComIPduGroup - LADEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 2, TRUE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_BEENDEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 4, TRUE );

	/* ComIPduGroup - KOM_WOHNEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 6, TRUE );

	/* ComIPduGroup - KOM_STANDFUNKTIONEN_KUNDE_NICHT_IM_FZG_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 8, TRUE );

	/* ComIPduGroup - ASSISTENZ_PARKEN_HIGH_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 10, TRUE );

	/* ComIPduGroup - KOM_PARKEN_BN_IO_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 12, TRUE );

	/* ComIPduGroup - KOM_PRUEFEN_ANALYSE_DIAGNOSE_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 14, TRUE );

	/* ComIPduGroup - KOM_FAHRBEREITSCHAFT_HERSTELLEN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 16, TRUE );

	/* ComIPduGroup - KOM_PARKEN_BN_NIO_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 18, TRUE );

	/* ComIPduGroup - KOM_FAHREN_ON_CAN_FA_TX */
	Com_SetIpduGroup( BswM_IPduGrpVctr_au8, 20, TRUE );

	/* Enable the flag, PDU group switch action has been performed */
	BswM_PduGrpSwt_b = TRUE;

}

/* BswM Action function A_DCM_DNM_FA */
FUNC(void, BSWM_CODE) BswM_Action_A_DCM_DNM_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{
	/* Initialize to "no return value" */
	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* Disable the Network Management communication for the channel - ComMChannel_PT_CAN */
	*action_RetVal_pu8 = Nm_DisableCommunication( 0 );

}

/* BswM Action function A_DCM_ENM_FA */
FUNC(void, BSWM_CODE) BswM_Action_A_DCM_ENM_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 )
{

	*action_RetVal_pu8 = BSWM_NO_RET_VALUE;

	/* Enable the Network Management communication for the channel - ComMChannel_PT_CAN */
	*action_RetVal_pu8 = Nm_EnableCommunication( 0 );

}

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

