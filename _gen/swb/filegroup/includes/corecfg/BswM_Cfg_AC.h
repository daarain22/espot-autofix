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

#ifndef _BSWM_CFG_AC_H
#define _BSWM_CFG_AC_H

/* User Includes available in the configuration */

#include "CanSM_ComM.h"

#include "Spi.h"

#include "Mcu.h"

/***************************************************************************************************************/
/* BswM actions */
/***************************************************************************************************************/
#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_Action_AI_ComM_Can1_ReqFullComm( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_AI_ComM_Can2_ReqFullComm( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_AI_AllowComm_Can1( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_AI_AllowComm_Can2( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_A_DCM_DRx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_A_DCM_ERx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_A_DCM_DTx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_A_DCM_ETx_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_A_DCM_DNM_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

FUNC(void, BSWM_CODE) BswM_Action_A_DCM_ENM_FA( P2VAR(Std_ReturnType, AUTOMATIC, BSWM_APPL_DATA) action_RetVal_pu8 );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif   /* BSWM_CFG_AC_H */
