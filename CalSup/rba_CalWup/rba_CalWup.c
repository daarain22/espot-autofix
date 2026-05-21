/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_CalWup
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_CalWup.h"
#if (!defined(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION) || \
	(RBA_CALWUP_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_CALWUP_AR_RELEASE_MINOR_VERSION) || \
	(RBA_CALWUP_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif


#if (RBA_CALWUP_ENABLE == STD_ON)

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/* State variable */
#define  RBA_CALWUP_START_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H
uint8 rba_CalWup_stWakeUp_u8;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_16
#include RBA_CALWUP_MEMMAP_H
#if (RBA_CALWUP_DEBUGENABLE == STD_ON)
uint16 rba_CalWup_DisableResetDebug_u16;
#endif
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_16
#include RBA_CALWUP_MEMMAP_H

/* (RBA_CALWUP_ENABLE == STD_ON) */
#endif
/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
