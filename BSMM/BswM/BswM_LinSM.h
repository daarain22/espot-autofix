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
 * $Name______:BswM_LinSM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_LINSM_H
#define BSWM_LINSM_H

#include "BswM.h"

#include "LinIf.h"
#if (!defined(LINIF_AR_RELEASE_MAJOR_VERSION) || (LINIF_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(LINIF_AR_RELEASE_MINOR_VERSION) || (LINIF_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


#include "LinSM.h"

/* Todo version macros not updated in LinSM

#if (!defined(LINSM_AR_RELEASE_MAJOR_VERSION) || (LINSM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(LINSM_AR_RELEASE_MINOR_VERSION) || (LINSM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

*/

#ifdef BSWM_LINSM_ENABLED
#if ( BSWM_LINSM_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/*  Function called by LinSM to indicate its current state. */
extern FUNC(void, BSWM_CODE) BswM_LinSM_CurrentState( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(LinSM_ModeType, AUTOMATIC) CurrentState );

/* Function called by LinSM to indicate the currently active schedule table for a specific LIN channel. */
extern FUNC(void, BSWM_CODE) BswM_LinSM_CurrentSchedule( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(LinIf_SchHandleType, AUTOMATIC) CurrentSchedule );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_LINSM_ENABLED == TRUE ) */
#endif /* BSWM_LINSM_ENABLED */

#endif /* BSWM_LINSM_H */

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
 * GITTRANS; 6     09.04.2013 GJR1KOR
 *   Updated for :
 *   CSCRM00497346 - [BSMM] Implement use of Compiler Abstraction
 * 
 * GITTRANS; 5     18.12.2012 SIH6KOR
 *   Release version number updated at correct place.
 * 
 * GITTRANS; 4     17.08.2012 AJR1KOR
 *   CSCRM00439241 Rework review findings from previous delivery
 * 
 * GITTRANS; 3     28.06.2012 AJR1KOR
 *   BASD_TRANSFER_2012_06
 * 
 * GITTRANS; 2     19.06.2012 AJR1KOR
 *   Updated form git : 20120619
 *   SHA1 ID:12bf9995072a3667a6f07d99bcad9fa4b73003f7
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_LinSM$
 **********************************************************************************************************************
</BASDKey>
*/
