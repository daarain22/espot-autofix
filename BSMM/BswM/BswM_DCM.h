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
 * $Name______:BswM_DCM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_DCM_H
#define BSWM_DCM_H

#include "BswM.h"

#include "Dcm.h"

/* Todo version macros not updated in DCM

#if (!defined(DCM_AR_RELEASE_MAJOR_VERSION) || (DCM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DCM_AR_RELEASE_MINOR_VERSION) || (DCM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

*/


#ifdef BSWM_DCM_ENABLED
#if ( BSWM_DCM_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* From BswM Ar4.0.3 */
/* Function called by DCM to inform the BswM about the current state of the communication mode. */
extern FUNC(void, BSWM_CODE) BswM_Dcm_CommunicationMode_CurrentState( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(Dcm_CommunicationModeType, AUTOMATIC) RequestedMode );

/* From BswM Ar4.1.1 */
/* This function is called by the DCM in order to report an updated application. */
extern FUNC(void, BSWM_CODE) BswM_Dcm_ApplicationUpdated ( void );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_DCM_ENABLED == TRUE ) */
#endif /* BSWM_DCM_ENABLED */

#endif /* BSWM_DCM_H */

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
 *   CSCRM00631842: To Do points
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   renamed version to AR40.6.0.0
 * 
 * AR40.6.0.0_PRE; 0     25.03.2014 SIH6KOR
 *   CSCRM00555475 - remaining RTE implementation part1
 * 
 * AR40.5.0.0; 0     05.09.2013 SIH6KOR
 *   CSCRM00523746: Updated files to upport new MemMap concept.
 * 
 * GITTRANS; 8     09.04.2013 GJR1KOR
 *   Updated for :
 *   CSCRM00497346 - [BSMM] Implement use of Compiler Abstraction
 * 
 * GITTRANS; 7     18.12.2012 SIH6KOR
 *   Release version number updated at correct place.
 * 
 * GITTRANS; 6     21.11.2012 SIH6KOR
 *   CSCRM00471161:-[BSMM] DCM uses AR4.0.3 API only so removed AR4.0.2 support.
 * 
 * GITTRANS; 5     13.09.2012 AJR1KOR
 *   CSCRM00439390
 * 
 * GITTRANS; 4     17.08.2012 AJR1KOR
 *   CSCRM00439241 Rework review findings from previous delivery
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_DCM$
 **********************************************************************************************************************
</BASDKey>
*/
