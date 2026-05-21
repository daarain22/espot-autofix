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

#ifndef _BSWM_CFG_RL_H
#define _BSWM_CFG_RL_H

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/***************************************************************************************************************/
/* Global Variables */
/***************************************************************************************************************/

/***************************************************************************************************************/
/* BswM Arbitration Functions */
/***************************************************************************************************************/

#ifdef BSWM_GENERIC_REQUEST_ENABLED
#if (BSWM_GENERIC_REQUEST_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_GenericRequest( VAR(BswM_UserType, AUTOMATIC) Requesting_user, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_GENERIC_REQUEST_ENABLED == TRUE) */
#endif /* BSWM_GENERIC_REQUEST_ENABLED */

#ifdef BSWM_DCM_ENABLED
#if (BSWM_DCM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_DcmComModeRequest( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

extern FUNC(void, BSWM_CODE) BswM_CalcRule_DcmApplicationUpdatedIndication( VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing);

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_DCM_ENABLED == TRUE) */
#endif /* BSWM_DCM_ENABLED */

#ifdef BSWM_CANSM_ENABLED
#if (BSWM_CANSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_CanSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_CANSM_ENABLED == TRUE) */
#endif /* BSWM_CANSM_ENABLED */

#ifdef BSWM_COMM_ENABLED
#if (BSWM_COMM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_ComMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_COMM_ENABLED == TRUE) */
#endif /* BSWM_COMM_ENABLED */

#ifdef BSWM_RB_COMMPNC_ENABLED
#if (BSWM_RB_COMMPNC_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_ComMPncRequest( VAR(PNCHandleType, AUTOMATIC) PNC, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_RB_COMMPNC_ENABLED == TRUE) */
#endif /* BSWM_RB_COMMPNC_ENABLED */

#ifdef BSWM_ECUM_ENABLED
#if (BSWM_ECUM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_EcuMIndication( VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing);

extern FUNC(void, BSWM_CODE) BswM_CalcRule_EcuMWakeupSource( VAR(uint8, AUTOMATIC) IdxEcuMAllWakSrc_u8, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_ECUM_ENABLED == TRUE) */
#endif /* BSWM_ECUM_ENABLED */

#ifdef BSWM_LINTP_ENABLED
#if (BSWM_LINTP_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_LinTpModeRequest( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_LINTP_ENABLED == TRUE) */
#endif /* BSWM_LINTP_ENABLED */

#ifdef BSWM_LINSM_ENABLED
#if (BSWM_LINSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_LinSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

extern FUNC(void, BSWM_CODE) BswM_CalcRule_LinScheduleIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_LINSM_ENABLED == TRUE) */
#endif /* BSWM_LINSM_ENABLED */

#ifdef BSWM_NVM_ENABLED
#if (BSWM_NVM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_NvMRequest( VAR(NvM_BlockIdType, AUTOMATIC) Block, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_NVM_ENABLED == TRUE) */
#endif /* BSWM_NVM_ENABLED */

#ifdef BSWM_NVM_ENABLED
#if (BSWM_NVM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_NvMJobModeIndication( VAR(uint8, AUTOMATIC) ServiceId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_NVM_ENABLED == TRUE) */
#endif /* BSWM_NVM_ENABLED */

#ifdef BSWM_ETHSM_ENABLED
#if (BSWM_ETHSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_EthSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_ETHSM_ENABLED == TRUE) */
#endif /* BSWM_ETHSM_ENABLED */

#ifdef BSWM_WDGM_ENABLED
#if (BSWM_WDGM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_WdgMRequestPartitionReset( VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing);

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_WDGM_ENABLED == TRUE) */
#endif /* BSWM_WDGM_ENABLED */

#ifdef BSWM_FRSM_ENABLED
#if (BSWM_FRSM_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_FrSMIndication( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_FRSM_ENABLED == TRUE) */
#endif /* BSWM_FRSM_ENABLED */

#ifdef BSWM_SD_ENABLED
#if (BSWM_SD_ENABLED == TRUE)

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_CalcRule_SdClientServiceCurrentState( VAR(uint16, AUTOMATIC) SdClientServiceHandleId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

extern FUNC(void, BSWM_CODE) BswM_CalcRule_SdConsumedEventGroupCurrentState( VAR(uint16, AUTOMATIC) SdConsumedEventGroupHandleId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );

extern FUNC(void, BSWM_CODE) BswM_CalcRule_SdEventHandlerCurrentState( VAR(uint16, AUTOMATIC) SdEventHandlerHandleId, VAR(BswM_ReqProcessing_ten, AUTOMATIC) requestProcessing );
#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* (BSWM_SD_ENABLED == TRUE) */
#endif /* BSWM_SD_ENABLED */

/***************************************************************************************************************/
/* BswM Rules */
/***************************************************************************************************************/

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_Cfg_ClearFlgDrfdRuleExecuted( void );

FUNC(void, BSWM_CODE) BswM_Rule_AR_OS_Task10ms_ReqFullComm( void );

FUNC(void, BSWM_CODE) BswM_Rule_AR_OS_Task10ms_AllowComm( void );

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_DRx_DTx_FA( void );

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_ERx_ETx_FA( void );

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_ERx_DTx_FA( void );

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_DRx_ETx_FA( void );

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_DNM_TX_FA( void );

FUNC(void, BSWM_CODE) BswM_Rule_MR_DCM_ENM_TX_FA( void );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif 		/* BSWM_CFG_RL_H */
