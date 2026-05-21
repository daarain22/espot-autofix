/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:H$
 * $Name______:BswM_Sd$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_SD_H
#define BSWM_SD_H

#include "BswM.h"

#include "Sd.h"

/*  temporarily version check is disabled since definite AR version is not clear
#if (!defined(SD_AR_RELEASE_MAJOR_VERSION) || (SD_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SD_AR_RELEASE_MINOR_VERSION) || (SD_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
*/

#ifdef BSWM_SD_ENABLED
#if ( BSWM_SD_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Function called by Service Discovery to indicate current state of the Client Service. */
extern FUNC(void, BSWM_CODE) BswM_Sd_ClientServiceCurrentState( VAR(uint16, AUTOMATIC) SdClientServiceHandleId, VAR(Sd_ClientServiceCurrentStateType, AUTOMATIC) CurrentClientState );
/* Function called by Service Discovery to indicate current status of the Consumed Eventgroup. */
extern FUNC(void, BSWM_CODE) BswM_Sd_ConsumedEventGroupCurrentState( VAR(uint16, AUTOMATIC) SdConsumedEventGroupHandleId, VAR(Sd_ConsumedEventGroupCurrentStateType, AUTOMATIC) ConsumedEventGroupState );
/* Function called by Service Discovery to indicate current status of the EventHandler. */
extern FUNC(void, BSWM_CODE) BswM_Sd_EventHandlerCurrentState( VAR(uint16, AUTOMATIC) SdEventHandlerHandleId, VAR(Sd_EventHandlerCurrentStateType, AUTOMATIC) EventHandlerStatus );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_SD_ENABLED == TRUE ) */
#endif /* BSWM_SD_ENABLED */

#endif /* BSWM_SD_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     28.04.2015 CRD5KOR
 *   CSCRM00781248--Todo points for AR40.8.0.0_PRE
 * 
 * AR40.6.0.0; 1     06.06.2014 PMR1KOR
 *   CSCRM00631842:ToDo points
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   renamed version to AR40.6.0.0
 * 
 * AR40.6.0.0_PRE; 0     25.03.2014 SIH6KOR
 *   CSCRM00555475 - remaining RTE implementation part1
 * 
 * AR40.5.0.0; 1     19.12.2013 PMR1KOR
 *   CSCRM00602556-Fix Case-Sensitive Findings
 * 
 * AR40.5.0.0; 0     05.09.2013 SIH6KOR
 *   CSCRM00523746: Updated files to upport new MemMap concept.
 * 
 * AR40.4.0.0; 0     28.06.2013 GJR1KOR
 *   CSCRM00526020 - Updates for ServiceDiscovery Interface
 * 
 * GITTRANS; 2     09.04.2013 GJR1KOR
 *   Updated for :
 *   CSCRM00497346 - [BSMM] Implement use of Compiler Abstraction
 * 
 * GITTRANS; 1     18.12.2012 SIH6KOR
 *   Release version number updated at correct place.
 * 
 * GITTRANS; 0     01.10.2012 AJR1KOR
 *   CSCRM00456425: Service discovery added
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_Sd$
 **********************************************************************************************************************
</BASDKey>
*/
