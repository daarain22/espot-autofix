/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2010. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Misc\rba_WdgDeadline$
* $Class_____:H$
* $Name______:rba_WdgTaskMonitor$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_WDGDEADLINE_H
#define RBA_WDGDEADLINE_H

/*
******************************************************************************
* Includes
******************************************************************************
*/

#include "rba_WdgDeadline_Cfg.h"
#include "rba_WdgDeadline_Cfg_SchM.h"

/*
 *******************************************************************************
 * Defines
 *******************************************************************************
 */

// Module IDs
#define RBA_WDGDEADLINE_VENDOR_ID                       (6)
#define RBA_WDGDEADLINE_MODULE_ID                       (255)
#define RBA_WDGDEADLINE_INSTANCE_ID                     (0)
#define RBA_WDGDEADLINE_GETVERSIONINFO_APIID            (0)

// Autosar versions
#define RBA_WDGDEADLINE_AR_RELEASE_MAJOR_VERSION        (4)
#define RBA_WDGDEADLINE_AR_RELEASE_MINOR_VERSION        (0)
#define RBA_WDGDEADLINE_AR_RELEASE_REVISION_VERSION     (2)

// Software versions
#define RBA_WDGDEADLINE_SW_MAJOR_VERSION                (7)
#define RBA_WDGDEADLINE_SW_MINOR_VERSION                (0)
#define RBA_WDGDEADLINE_SW_PATCH_VERSION                (0)

// Parameter to determine the ping frequency
#define RBA_WDGDEADLINE_BACKGROUND_TIME_MS              (10)

#define RBA_WDGDEADLINE_PRV_CONDITIONAL_BG_PING_ENABLED (STD_OFF)

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/

#if (RBA_WDGDEADLINE_PRV_CONDITIONAL_BG_PING_ENABLED == STD_ON)
#define RBA_WDGDEADLINE_START_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"

extern FUNC(boolean, RBA_WDGDEADLINE_CODE_SLOW) rba_WdgDeadline_Prv_ConditionToPingWdgM_b(VAR(uint8,AUTOMATIC) Asw_u8);

#define RBA_WDGDEADLINE_STOP_SEC_CODE_SLOW
#include "rba_WdgDeadline_MemMap.h"
#endif /* RBA_WDGDEADLINE_PRV_CONDITIONAL_BG_PING_ENABLED */

#endif /* RBA_WDGDEADLINE_H */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.7.0.0; 0     16.07.2015 MAL6KOR
 *   CSCRM00881375 : Software version update & MISRA 2012 analysis
 * 
 * AR40.6.0.0; 0     16.01.2015 JGU4KOR
 *   CSCRM00725008: Modified for E01/2015 release
 * 
 * AR40.5.1.0; 0     30.10.2014 JGU4KOR
 *   CSCRM00738394: Update the software release version for E10/2014 (pre 
 *   release)
 * 
 * AR40.5.0.0; 0     02.07.2014 MAL6KOR
 *   CSCRM00677142 : Check and correct BASD header's in C and H file for WdgS
 * 
 * AR40.4.0.0; 3     27.12.2013 JGU4KOR
 *   Updation for Jan 2014 Release
 * 
 * AR40.4.0.0; 2     03.12.2013 JGU4KOR
 *   CSCRM00572711: Review changes for Compiler Abstraction
 * 
 * AR40.4.0.0; 1     08.10.2013 MAL6KOR
 *   MemMap Review Changes done
 * 
 * AR40.4.0.0; 0     01.10.2013 MAL6KOR
 *   CSCRM00523731 : Provide MemMap header for each COMP
 * 
 * AR40.3.0.0; 0     10.07.2013 MAL6KOR
 *   CSCRM00506408: For July 2013 release 
 *   (Changed SW major version)
 * 
 * AR40.2.0.0; 5     28.06.2013 SKH8KOR
 *   Update for CSCRM00527734 (reduce locking), CSCRM00528347 (script validation
 *    checks)
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_WdgTaskMonitor$
 **********************************************************************************************************************
</BASDKey>*/
