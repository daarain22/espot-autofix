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

#ifndef RBA_SYC_OBSERVATIONCOUNTERS_CFG_H_
#define RBA_SYC_OBSERVATIONCOUNTERS_CFG_H_

/**
 * \file rba_SyC_ObservationCounters_Cfg.h
 * \addtogroup rba_SyC_ObservationCounters
 * \brief System Control header for Observation Counter Instances.
 *
 * @{
 */

#include "rba_SyC_ObservationCounter_Types.h"
#include "NvM.h"


/* NvM RAM blocks */
#define RBA_SYC_START_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"
extern VAR(uint8,AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOff_NvM_RAM_Blk;
extern VAR(uint8,AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_RAM_Blk;
#define RBA_SYC_STOP_SEC_VAR_POWER_ON_CLEARED_8
#include "rba_SyC_Cfg_MemMap.h"

/* measurement points */
#define RBA_SYC_START_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"
extern VAR(uint8,AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOff_Value_MP;
extern VAR(uint8,AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_Value_MP;
#define RBA_SYC_STOP_SEC_MEASUREMENT_8
#include "rba_SyC_Cfg_MemMap.h"


#define RBA_SYC_START_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/* NvM single block callbacks */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOff_NvM_SB_Cbk(uint8 ServiceId, NvM_RequestResultType JobResult);
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounters_IrrSwOffTrigEngRun_NvM_SB_Cbk(uint8 ServiceId, NvM_RequestResultType JobResult);

/* Dem Fault Detection Counter callbacks (for Debounce Algorithm Class "MonitorInternal") */
FUNC(Std_ReturnType, AUTOMATIC) rba_SyC_ObservationCounters_DemGetFaultDetectionCounter_IrrSwOffTrigEngRun(sint8* FaultDetectionCounter_ps8);


/*** integration code callouts ***/

/* start conditions */
/*IrrSwOffTrigEngRun*/
FUNC(boolean, extern) rba_SyC_ObservationCounter_Start_IrrSwOffTrigEngRun(void);

/* end conditions */

/* APIs */

/*IrrSwOff*/
extern    FUNC(uint16,                               AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOff_GetValue(void);
extern    FUNC(rba_SyC_ObservationCounter_Error_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOff_GetLastError(void);
extern    FUNC(rba_SyC_ObservationCounter_Event_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOff_GetLastEvent(void);

/*IrrSwOffTrigEngRun*/
extern    FUNC(uint16,                               AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetValue(void);
extern    FUNC(rba_SyC_ObservationCounter_Error_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastError(void);
extern    FUNC(rba_SyC_ObservationCounter_Event_ten, AUTOMATIC) rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastEvent(void);

#define RBA_SYC_STOP_SEC_CODE
#include "rba_SyC_Cfg_MemMap.h"

/** @} */

#endif /* RBA_SYC_OBSERVATIONCOUNTERS_H_ */

