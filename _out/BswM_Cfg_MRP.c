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

/* DECLARATION OF LOCAL FUNCTIONS */

/******************************************************************************/

/* DEFINITION OF LOCAL VARIABLES */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANTS */

/******************************************************************************/

/* DEFINITION OF LOCAL CONSTANT POINTER TABLES */

/******************************************************************************/

/******************************************************************************/

#ifdef BSWM_RB_INTRPTQUEUE_MAXSIZE
#if (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0)

#define BSWM_START_SEC_VAR_INIT_16
#include "BswM_Cfg_MemMap.h"

/* Interrupt data buffer */
VAR(BswM_Prv_IntrptQueueBuf_tst, BSWM_VAR) BswM_Prv_BufIntrptQueue_ast[BSWM_RB_INTRPTQUEUE_MAXSIZE] =
{
	/* Default state of interrupt data buffer */
	/* Mode request type, Source Index, Mode */

	{	0xff, 0xff, 0xff},

};

#define BSWM_STOP_SEC_VAR_INIT_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

/* Interrupt buffer info(Head index, Tail index) */
VAR(BswM_Prv_IntrptQueueInfo_tst, BSWM_VAR) BswM_Prv_InfoIntrptQueue_st =
{
	/* Initial state of Head index, Tail index of interrupt queue */
	0, -1
};

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_RB_INTRPTQUEUE_MAXSIZE > 0) */
#endif /* BSWM_RB_INTRPTQUEUE_MAXSIZE */

#ifdef BSWM_CANSM_ENABLED
#if (BSWM_CANSM_ENABLED == TRUE)

#if (BSWM_NO_OF_CANSM_CHANNELS > 0)

/* CanSM channels */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_CanSMState_ab[BSWM_NO_OF_CANSM_CHANNELS] =
{
	FALSE,
	FALSE,
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the CanSM channels */
CONST(uint8, BSWM_CONST) BswM_Prv_idCanSMChnTab_cau8[BSWM_NO_OF_CANSM_CHANNELS] =
{

	0, /* CanStateManagerNetworks_PT_CAN */
	1, /* CanStateManagerNetworks_APPL_CAN */
};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the CanSM channels */
VAR(CanSM_BswMCurrentStateType, BSWM_VAR) BswM_Prv_CanSMChnState_aen[BSWM_NO_OF_CANSM_CHANNELS] =
{
	CANSM_BSWM_FULL_COMMUNICATION, /* Initial state of CanStateManagerNetworks_PT_CAN */
	CANSM_BSWM_FULL_COMMUNICATION, /* Initial state of CanStateManagerNetworks_APPL_CAN */
};

/* Contains the type of Mode requests of the CanSM channels */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_CanSMStateInfo_ast[BSWM_NO_OF_CANSM_CHANNELS] =
{
	/*{ ModeRequest type, ModeInitValue} */
	{	BSWM_IMMEDIATE, TRUE}, /*MRP_CanSM_Ch1*/
	{	BSWM_IMMEDIATE, TRUE}, /*MRP_CanSM_Ch2*/
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_COMM_ENABLED
#if (BSWM_COMM_ENABLED == TRUE)

#if (BSWM_NO_OF_COMM_CHANNELS > 0)

/* ComM */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_ComMMode_ab[BSWM_NO_OF_COMM_CHANNELS] =
{
	FALSE,
	FALSE,
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the ComM channels */
CONST(uint8, BSWM_CONST) BswM_Prv_idComMChnTab_cau8[BSWM_NO_OF_COMM_CHANNELS] =
{

	0, /* ComMChannel_PT_CAN */
	1, /* ComMChannel_APPL_CAN */
};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the ComM channels */
VAR(ComM_ModeType, BSWM_VAR) BswM_Prv_ComMChnMode_aen[BSWM_NO_OF_COMM_CHANNELS] =
{
	COMM_FULL_COMMUNICATION, /* Initial state of ComMChannel_PT_CAN */
	COMM_FULL_COMMUNICATION, /* Initial state of ComMChannel_APPL_CAN */
};

/* Contains the type of Mode request of the ComM channels */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_ComMModeInfo_ast[BSWM_NO_OF_COMM_CHANNELS] =
{
	/* { ModeRequest type,  ModeInitValue } */
	{	BSWM_IMMEDIATE, TRUE}, /* MRP_ComM_Can1 */
	{	BSWM_IMMEDIATE, TRUE}, /* MRP_ComM_Can2 */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_RB_COMMPNC_ENABLED
#if (BSWM_RB_COMMPNC_ENABLED == TRUE)

#if (BSWM_NO_OF_COMMPNC > 0)

/* ComM PNC */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_ComMPncMode_ab[BSWM_NO_OF_COMMPNC] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the ComM PNCs */
CONST(uint8, BSWM_CONST) BswM_Prv_idComMPncTab_cau8[BSWM_NO_OF_COMMPNC] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the ComM PNCs */
VAR(ComM_PncModeType, BSWM_VAR) BswM_Prv_ComMPncMode_aen[BSWM_NO_OF_COMMPNC] =
{
};

/* Contains the type of Mode request of the ComM PNCs */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_ComMPncModeInfo_ast[BSWM_NO_OF_COMMPNC] =
{
	/* { ModeRequest type, ModeInitValue} */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_LINSM_ENABLED
#if (BSWM_LINSM_ENABLED == TRUE)

/* Lin channels */

#if (BSWM_NO_OF_LINSM_CHANNELS > 0)

/* LinSM Mode*/

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_LinSmMode_ab[BSWM_NO_OF_LINSM_CHANNELS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the LinSM channels */
CONST(uint8, BSWM_CONST) BswM_Prv_idLinSMChnTab_cau8[BSWM_NO_OF_LINSM_CHANNELS] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the Lin channels */
VAR(LinSM_ModeType, BSWM_VAR) BswM_Prv_LinSmChnMode_aen[BSWM_NO_OF_LINSM_CHANNELS] =
{
};

/* Contains the type of Mode request of the Lin channels */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_LinSmModeInfo_ast[BSWM_NO_OF_LINSM_CHANNELS] =
{
	/* { ModeRequest type, ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#if (BSWM_NO_OF_LINSMSCH_CHANNELS > 0)

/* Lin Schedule */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_LinSmSch_ab[BSWM_NO_OF_LINSMSCH_CHANNELS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the LinSM Channels of the Schedules configured in BswM */
CONST(uint8, BSWM_CONST) BswM_Prv_idLinSMSchChnTab_cau8[BSWM_NO_OF_LINSMSCH_CHANNELS] =
{

};

/* Table containing the Maximum Schedules of LinSM Channels for the LinScheduleRefs configured in BswM */
CONST(uint8, BSWM_CONST) BswM_Prv_idLinSMMaxSchTab_cau8[BSWM_NO_OF_LINSMSCH_CHANNELS] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the LinSM schedules */
VAR(LinIf_SchHandleType, BSWM_VAR) BswM_Prv_LinSmSchMode_au8[BSWM_NO_OF_LINSMSCH_CHANNELS] =
{
};

/* Contains the type of Mode request of the LinSM schedules */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_LinSmSchInfo_ast[BSWM_NO_OF_LINSMSCH_CHANNELS] =
{
	/* { ModeRequest type,ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_LINTP_ENABLED
#if (BSWM_LINTP_ENABLED == TRUE)

#if (BSWM_NO_OF_LINTP_CHANNELS > 0)

/* Lin Tp */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_LinTpMode_ab[BSWM_NO_OF_LINTP_CHANNELS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the LinTp channels */
CONST(uint8, BSWM_CONST) BswM_Prv_idLinTPChnTab_cau8[BSWM_NO_OF_LINTP_CHANNELS] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the LinTp modes */
VAR(LinTp_Mode, BSWM_VAR) BswM_Prv_LinTpChnMode_aen[BSWM_NO_OF_LINTP_CHANNELS] =
{
};

/* Contains the type of Mode request of the LinTp modes */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_LinTpModeInfo_ast[BSWM_NO_OF_LINTP_CHANNELS] =
{
	/* { ModeRequest type,ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_DCM_ENABLED
#if (BSWM_DCM_ENABLED == TRUE)

/* Dcm */

#if (BSWM_NO_OF_DCMCOMM_CHANNELS > 0)

/* Dcm Com Mode */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_DcmReqComMode_ab[BSWM_NO_OF_DCMCOMM_CHANNELS] =
{
	FALSE,
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the Dcm ComM channels */
CONST(uint8, BSWM_CONST) BswM_Prv_idDcmComMChnTab_cau8[BSWM_NO_OF_DCMCOMM_CHANNELS] =
{

	0, /* ComMChannel_PT_CAN */
};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the Dcm ComM Mode */
VAR(Dcm_CommunicationModeType, BSWM_VAR) BswM_Prv_DcmComMode_aen[BSWM_NO_OF_DCMCOMM_CHANNELS] =
{
	DCM_ENABLE_RX_TX_NORM, /* generated as a default value for ComMChannel_PT_CAN */
};

/* Contains the type of Mode request of Dcm ComM Mode */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_DcmComModeInfo_ast[BSWM_NO_OF_DCMCOMM_CHANNELS] =
{
	/* { ModeRequest type , ModeInitValue } */
	{	BSWM_DEFERRED, FALSE}, /* MRP_DCM_CommMode_FACAN */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

/* DCM Application Updated Indication */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Contains the state of the DCM Application Updated Indication */
VAR(boolean, BSWM_VAR) BswM_Prv_DcmAppUpdInd_b = FALSE;

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Contains the type of Mode request of DCM Application Updated Indication */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_DcmAppUpdIndModeInfo_st =
{
	/* Generated as a default value, to avoid "Const value uninitialized" warning */
	BSWM_DEFERRED, FALSE
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_ECUM_ENABLED
#if (BSWM_ECUM_ENABLED == TRUE)

/* EcuM Indication */

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

/* Contains the state of the EcuM Indication */
VAR(EcuM_StateType, BSWM_VAR) BswM_Prv_EcuMMode_u8 = ECUM_STATE_OFF;

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Contains the type of Mode request of EcuM Indication */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_EcuMModeInfo_st =
{
	/* { ModeRequest type , ModeInitValue } */
	/* Generated as a default value, to avoid "Const value uninitialized" warning */
	BSWM_DEFERRED, FALSE
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#if (BSWM_NO_OF_ECUM_WKP_SOURCES > 0)

/* EcuM Wakeup */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_EcuMWakeup_ab[BSWM_NO_OF_ECUM_WKP_SOURCES] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the EcuM wakeup sources */
#include "EcuM_Generated_Types.h"
CONST(uint8, BSWM_CONST) BswM_Prv_idEcuMWakSrcTab_cau8[BSWM_NO_OF_ECUM_WKP_SOURCES] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the EcuM wakeup sources */
VAR(EcuM_WakeupStatusType, BSWM_VAR) BswM_Prv_EcuMWakeup_au8[BSWM_NO_OF_ECUM_WKP_SOURCES] =
{
};

/* Contains the type of Mode request of EcuM wakeup sources */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_EcuMWakeupInfo_ast[BSWM_NO_OF_ECUM_WKP_SOURCES] =
{
	/* { ModeRequest type , ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if (BSWM_GENERIC_REQUEST_ENABLED == TRUE)

#if (BSWM_NO_OF_USERS > 0)

/* Generic request sources */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_ModeReq_ab[BSWM_NO_OF_USERS] =
{
	FALSE,
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the BswM users */
CONST(BswM_UserType, BSWM_CONST) BswM_Prv_idUsrTab_cauo[BSWM_NO_OF_USERS] =
{
	/* SwcModeRequest */
	/* SwcModeNotification */
	/* BswModeNotification */
	/* Generic Request ID -- BswMModeRequesterId */
	1, /* MRP_OsTask10ms */

	/* Generic Request ID -- BswMRbGenericReqUserRef */

};

/* Table containing the upper limit for the modes of the BswM users */
CONST(BswM_ModeType, BSWM_CONST) BswM_Prv_MaxMode_idUsrTab_cauo[BSWM_NO_OF_USERS] =
{
	2, /* Maximum mode that can be requested by the corresponding MRP_OsTask10ms */

};

#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the BswM users */
VAR(BswM_ModeType, BSWM_VAR) BswM_Prv_ModeReq_auo[BSWM_NO_OF_USERS] =
{
	0, /* generated as a default value for MRP_OsTask10ms */

};

/* Contains the type of Mode request of BswM users */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_ModeReqInfo_ast[BSWM_NO_OF_USERS] =
{
	/* {ModeRequest type , ModeInitValue} */
	{	BSWM_IMMEDIATE, FALSE}, /* MRP_OsTask10ms */

};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#if (CPU_TYPE == CPU_TYPE_8) && (FALSE != BSWM_USERID_8BIT_EXCEED)
#error The Userid/MaxMode of Generic request exceeds the maximum limit in the BswM configuration.
#endif

#endif

#endif
#endif

#ifdef BSWM_NVM_ENABLED
#if (BSWM_NVM_ENABLED == TRUE)

/* NvM */

#if (BSWM_NVM_LIST_DELIMITER > 0)

/* NvM Block requests */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_NvMReqCrntBlkMode_ab[BSWM_NVM_LIST_DELIMITER] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

/* Table containing the list of NVM block requests */
CONST(uint16, BSWM_CONST) BswM_Prv_idNvMCrntBlkModeTab_cau16[BSWM_NVM_LIST_DELIMITER] =
{

};

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the NVM block requests */
VAR(NvM_RequestResultType, BSWM_VAR) BswM_Prv_NvMCrntBlkMode_aen[BSWM_NVM_LIST_DELIMITER] =
{
};

/* Contains the type of Mode request of NVM block requests */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_NvMCrntBlkModeInfo_ast[BSWM_NVM_LIST_DELIMITER] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#if (BSWM_NO_OF_NVM_SERVICE_IDS > 0)

/* NvM Service */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_NvMReqCrntJbMode_ab[BSWM_NO_OF_NVM_SERVICE_IDS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the Service IDs of the NVM API's */
CONST(uint8, BSWM_CONST) BswM_Prv_idNvMServTab_cau8[BSWM_NO_OF_NVM_SERVICE_IDS] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the NvM Service IDs */
VAR(NvM_RequestResultType, BSWM_VAR) BswM_Prv_NvMCrntJbMode_aen[BSWM_NO_OF_NVM_SERVICE_IDS] =
{
};

/* Contains the type of Mode request of NvM Service IDs */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_NvMCrntJbModeInfo_ast[BSWM_NO_OF_NVM_SERVICE_IDS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_ETHSM_ENABLED
#if (BSWM_ETHSM_ENABLED == TRUE)

#if (BSWM_NO_OF_ETHSM_CHANNELS > 0)

/*EthSM*/

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_EthSMState_ab[BSWM_NO_OF_ETHSM_CHANNELS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the EthSM channels */
CONST(uint8, BSWM_CONST) BswM_Prv_idEthSMChnTab_cau8[BSWM_NO_OF_ETHSM_CHANNELS] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the EthSM channels */
VAR(EthSM_NetworkModeStateType, BSWM_VAR) BswM_Prv_EthSMChnState_aen[BSWM_NO_OF_ETHSM_CHANNELS] =
{
};

/* Contains the type of Mode request of EthSM channels */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_EthSMStateInfo_ast[BSWM_NO_OF_ETHSM_CHANNELS] =
{
	/* { ModeRequest type,ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

/* TODO : Now Manually updated,to do be done through code generation */
#ifdef BSWM_WDGM_ENABLED
#if (BSWM_WDGM_ENABLED == TRUE)

/*WdgM*/

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_WdgMApp_b = FALSE;

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

VAR(ApplicationType, BSWM_VAR) BswM_Prv_WdgMApp_u8 = 0;

#define BSWM_STOP_SEC_VAR_INIT_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_WdgMAppInfo_st =
{
	/* Todo : Through code generation */
	BSWM_DEFERRED,FALSE
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif
#endif

#ifdef BSWM_FRSM_ENABLED
#if (BSWM_FRSM_ENABLED == TRUE)

#if (BSWM_NO_OF_FRSM_CHANNELS > 0)

/* FrSM channels */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_FrSMState_ab[BSWM_NO_OF_FRSM_CHANNELS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the FrSM channels */
CONST(uint8, BSWM_CONST) BswM_Prv_idFrSMChnTab_cau8[BSWM_NO_OF_FRSM_CHANNELS] =
{

};

#define BSWM_STOP_SEC_CONST_8
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the FrSM channels */
VAR(FrSM_BswM_StateType, BSWM_VAR) BswM_Prv_FrSMChnState_aen[BSWM_NO_OF_FRSM_CHANNELS] =
{
};

/* Contains the type of Mode requests of the FrSM channels */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_FrSMStateInfo_ast[BSWM_NO_OF_FRSM_CHANNELS] =
{
	/* { ModeRequest type,ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

#ifdef BSWM_SD_ENABLED
#if (BSWM_SD_ENABLED == TRUE)

#if (BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS > 0)

/* SdClientService Current State */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_SdClientService_ab[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the SdClientService Current State */
CONST(uint16, BSWM_CONST) BswM_Prv_idSdClientServiceTab_cau16[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS] =
{

};

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the SdClientService Current State */
VAR(Sd_ClientServiceCurrentStateType, BSWM_VAR) BswM_Prv_StateSdClientService_aen[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS] =
{
};

/* Contains the type of Mode requests of the SdClientService Current State */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_SdClientServiceInfo_ast[BSWM_NO_OF_SDCLIENTSERVICE_HANDLE_IDS] =
{
	/* { ModeRequest type,ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#if (BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS > 0)

/* SdConsumedEventGroup Current State */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_SdConsumedEventGroup_ab[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the SdConsumedEventGroup Current State */
CONST(uint16, BSWM_CONST) BswM_Prv_idSdConsumedEventGroupTab_cau16[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS] =
{

};

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the SdConsumedEventGroup Current State */
VAR(Sd_ConsumedEventGroupCurrentStateType, BSWM_VAR) BswM_Prv_StateSdConsumedEventGroup_aen[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS] =
{
};

/* Contains the type of Mode requests of the SdConsumedEventGroup Current State */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_SdConsumedEventGroupInfo_ast[BSWM_NO_OF_SDCNSEVGRP_HANDLE_IDS] =
{
	/* {ModeRequest type,ModeInitValue} */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#if (BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS > 0)

/* SdEventHandler Current State */

#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

/* Initialize the deferred request flag to zero */
VAR(boolean, BSWM_VAR) BswM_Prv_Dfrd_SdEventHandler_ab[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS] =
{
};

#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

/* Table containing the IDs of the SdEventHandler Current State */
CONST(uint16, BSWM_CONST) BswM_Prv_idSdEventHandleTab_cau16[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS] =
{

};

#define BSWM_STOP_SEC_CONST_16
#include "BswM_Cfg_MemMap.h"

#define BSWM_START_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

/* Table containing the Initial states of the SdEventHandler Current State */
VAR(Sd_EventHandlerCurrentStateType, BSWM_VAR) BswM_Prv_StateSdEventHandler_aen[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS] =
{
};

/* Contains the type of Mode requests of the SdEventHandler Current State */
VAR(BswM_ModeManagement_tst, BSWM_VAR) BswM_Prv_SdEventHandlerInfo_ast[BSWM_NO_OF_SDEVENTHANDLER_HANDLE_IDS] =
{
	/* { ModeRequest type,ModeInitValue } */
};

#define BSWM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "BswM_Cfg_MemMap.h"

#endif

#endif
#endif

