/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/


#ifndef DEM_TYPES_SHARE_H
#define DEM_TYPES_SHARE_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              Dem_Deb shared types with DDRC module
 *
 * \scope           INTERN
 ***************************************************************************************************
 */
 
/*
 * Identifier of a Debounce Action
 */
typedef uint8_least Dem_DebouncedActionType;
#define  DEM_DEBACTION_NOOP               0x00u
#define  DEM_DEBACTION_SETROBUSTNESS      0x01u
#define  DEM_DEBACTION_RESETROBUSTNESS    0x02u
#define  DEM_DEBACTION_SETSUSPICIOUS      0x04u
#define  DEM_DEBACTION_RESETSUSPICIOUS    0x08u
#define  DEM_DEBACTION_INC_DISTURBANCECTR 0x10u

#ifndef DEM_EVENT_STATUS_INVALIDREPORT
#define  DEM_EVENT_STATUS_INVALIDREPORT   0xFFu
#endif

typedef uint8 Dem_DebounceResetStatusType;
#define DEM_DEBOUNCE_STATUS_FREEZE    0x00u
#define DEM_DEBOUNCE_STATUS_RESET     0x01u

#endif

