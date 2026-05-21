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

#ifndef _BSWM_CFG_AL_H
#define _BSWM_CFG_AL_H

/***************************************************************************************************************/
/* BswM actionlists */
/***************************************************************************************************************/
#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

FUNC(void, BSWM_CODE) BswM_ActionList_AL_FullComm_AllBus( void );

FUNC(void, BSWM_CODE) BswM_ActionList_AL_ComM_AllowComm( void );

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_DRx_DTx_FA( void );

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_ERx_ETx_FA( void );

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_ERx_DTx_FA( void );

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_DRx_ETx_FA( void );

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_DNM_TX_FA( void );

FUNC(void, BSWM_CODE) BswM_ActionList_AL_DCM_ENM_TX_FA( void );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* BSWM_CFG_AL_H */
