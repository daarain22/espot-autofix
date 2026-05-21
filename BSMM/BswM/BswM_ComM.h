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
 * $Name______:BswM_ComM$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_COMM_H
#define BSWM_COMM_H

#include "BswM.h"

#include "ComM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef BSWM_COMM_ENABLED
#if ( BSWM_COMM_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Function called by ComM to indicate the current communication mode of a ComM channel. */
extern FUNC(void, BSWM_CODE) BswM_ComM_CurrentMode( VAR(NetworkHandleType, AUTOMATIC) Network, VAR(ComM_ModeType, AUTOMATIC) RequestedMode );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_COMM_ENABLED == TRUE ) */
#endif /* BSWM_COMM_ENABLED */

#ifdef BSWM_RB_COMMPNC_ENABLED
#if ( BSWM_RB_COMMPNC_ENABLED == TRUE )

#define BSWM_START_SEC_CODE
#include "BswM_Cfg_MemMap.h"

/* Function called by ComM to indicate the current mode of the PNC. */
extern FUNC(void, BSWM_CODE) BswM_ComM_CurrentPNCMode( VAR(PNCHandleType, AUTOMATIC) PNC, VAR(ComM_PncModeType, AUTOMATIC) RequestedMode );

#define BSWM_STOP_SEC_CODE
#include "BswM_Cfg_MemMap.h"

#endif /* ( BSWM_RB_COMMPNC_ENABLED == TRUE ) */
#endif /* BSWM_RB_COMMPNC_ENABLED */

#endif /* BSWM_COMM_H_ */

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
 * GITTRANS; 6     01.10.2012 AJR1KOR
 *   Reviewed and review comments implemented.
 * 
 * GITTRANS; 5     17.08.2012 AJR1KOR
 *   CSCRM00439241 Rework review findings from previous delivery
 * 
 * GITTRANS; 4     29.06.2012 CMS2SI
 *   Update of BswM_ComM.h (PNCType not defined in current ComStack)
 *   BASD_TRANSFER_2012_06
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_ComM$
 **********************************************************************************************************************
</BASDKey>
*/

