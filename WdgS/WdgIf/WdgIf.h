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
 * $Namespace_:\Comp\Wdglf$
 * $Class_____:H$
 * $Name______:WdgIf$
 * $Variant___:AR40.7.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef WDGIF_H
#define WDGIF_H

/*
***************************************************************************************************
* Defines
***************************************************************************************************
*/

#define WDGIF_AR_RELEASE_MAJOR_VERSION          (4)
#define WDGIF_AR_RELEASE_MINOR_VERSION          (0)
#define WDGIF_AR_RELEASE_REVISION_VERSION       (2)

#define WDGIF_SW_MAJOR_VERSION                  (7)
#define WDGIF_SW_MINOR_VERSION                  (0)
#define WDGIF_SW_PATCH_VERSION                  (0)

#define WDGIF_MODULE_ID                         (43)
#define WDGIF_VENDOR_ID                         (6)
#define WDGIF_INSTANCE_ID                       (1)

/*TRACE[WDGIF001] Implementation of API for WdgIf*/
/*TRACE[WDGIF052] No global variables in WdgIf*/
/*TRACE[WDGIF053] No variables for debugging in WdgIf*/
/*TRACE[WDGIF054] No variables for sizeof*/
/*TRACE[WDGIF055] No Variables available for
 *debugging hence none in BSMD file?*/
/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/
/*TRACE[WDGIF002] Implementation of HeaderFile structure as per WdgIf */
/*TRACE[WDGIF041] Use Standard types */
#include "Std_Types.h"
/*TRACE[WDGIF005] Perform Version Checks*/
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
/*TRACE[WDGIF049] Implementation that WdgIF shall include WdgIf_Types.h*/

/*TRACE[WDGIF050] Implementation that WdgIF shall include WdgIf_Cfg.h*/
#include "WdgIf_Cfg.h"


/*
***************************************************************************************************
* Defines
***************************************************************************************************
*/
/*TRACE[WDGIF030] Dev Error of type uint8*/
#define WDGIF_SETMODE_SERVICEID                 ((uint8)0x01)
#define WDGIF_TRIGGER_SERVICEID                 ((uint8)0x02)
#define WDGIF_GETVERSIONINFO_SERVICEID          ((uint8)0x03)

/*TRACE[WDGIF006] Error and Exception Detectable*/
/*TRACE[WDGIF009] Only the listed error should be reported*/
#define WDGIF_E_PARAM_DEVICE                    (1)
#define WDGIF_E_INV_POINTER                     (2)
/*TODO : Why the below macro*/
#define WDGIF_E_MODULE_ID                       (WDGIF_MODULE_ID)


#define WDGIF_PRV_C_ZERO                         (0)
#define WDGIF_PRV_C_ONE                          (1)
#define WDGIF_PRV_C_TWO                          (2)

#endif /* WDGIF_H */

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.7.0.0; 0     16.07.2015 MAL6KOR
 *   CSCRM00881375 : Software version update & MISRA 2012 warning analysis & 
 *   removal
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
 * AR40.4.0.0; 0     27.12.2013 JGU4KOR
 *   Updation of SW major & minor version number
 * 
 * AR40.3.0.0; 3     16.12.2013 JGU4KOR
 *       CSCRM00572711: correct the invalid name WdIf
 * 
 * AR40.3.0.0; 2     10.07.2013 MAL6KOR
 *   CSCRM00506408, SCRM00528347: For July 2013 release
 *   (Code Cleanup)
 * 
 * AR40.3.0.0; 1     28.06.2013 SKH8KOR
 *   Update for CSCRM00527734 (reduce locking), CSCRM00528347 (script validation
 *    checks)
 * 
 * AR40.3.0.0; 0     15.05.2013 SKH8KOR
 *   CSCRM00526792 provide new api and define struct
 * 
 * AR40.2.0.0; 1     16.01.2013 SKH8KOR
 *   Update after QAC
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:WdgIf$
 **********************************************************************************************************************
</BASDKey>*/
