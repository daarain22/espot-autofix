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

#ifndef RBA_CALWUP_H
#define RBA_CALWUP_H

/*!
 * \rba_comp rba_CalWup
 *  @{
 */

#include "rba_CalWup_Cfg.h"

/* Module IDs */
#define RBA_CALWUP_VENDOR_ID   				    (6u)
#define RBA_CALWUP_MODULE_ID   				    (255u)
#define RBA_CALWUP_INSTANCE_ID                  (0u)

/* Autosar versions */
#define RBA_CALWUP_AR_RELEASE_MAJOR_VERSION     (4u)
#define RBA_CALWUP_AR_RELEASE_MINOR_VERSION     (0u)
#define RBA_CALWUP_AR_RELEASE_REVISION_VERSION  (2u)

/* Software versions */
#define RBA_CALWUP_SW_MAJOR_VERSION 		    (1u)
#define RBA_CALWUP_SW_MINOR_VERSION             (22u)
#define RBA_CALWUP_SW_PATCH_VERSION             (0u)

#define RBA_CALWUP_MEMMAP_H                     "rba_CalWup_Cfg_MemMap.h"

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
	(STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_CALWUP_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
	(STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_CALWUP_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 **********************************************************************************************************************
 * Variable extern declarations
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H
extern uint8 rba_CalWup_Finish_u8;
extern uint8 rba_CalWup_stWakeUp_u8;
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_8
#include RBA_CALWUP_MEMMAP_H

#define  RBA_CALWUP_START_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H
extern uint32 rba_CalWup_stTimeoutDel_u32;
extern uint32 (*rba_CalWup_FinishFunc_pf)(void);
#define  RBA_CALWUP_STOP_SEC_VAR_CLEARED_32
#include RBA_CALWUP_MEMMAP_H

#if (RBA_CALWUP_NOPINWAK == STD_ON)
#define  RBA_CALWUP_START_SEC_SAVED_ZONE_UNSPECIFIED
#include RBA_CALWUP_MEMMAP_H
extern uint8 rba_CalWup_LastStatus_u8;
#define  RBA_CALWUP_STOP_SEC_SAVED_ZONE_UNSPECIFIED
#include RBA_CALWUP_MEMMAP_H
#endif

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* return values for customer detection function rba_CalWup_DetectCustomFunc1 */
#define RBA_CALWUP_CUSTOM_NO_DETECTION  	0x0uL
#define RBA_CALWUP_CUSTOM_DETECTION    	 	0x1uL

#define RBA_CALWUP_STATE_NOINIT         	0x00u /* CalWup detection not performed yet */
#define RBA_CALWUP_STATE_NOCALWUP       	0x01u /* NO CalWup event occured */
#define RBA_CALWUP_STATE_CALWUP    			0x02u /* CalWup event occured */
#define RBA_CALWUP_STATE_COMACTIVE      	0x04u /* Communication active flag */
#define RBA_CALWUP_STATE_TIMEOUT        	0x08u /* Timeout active */
#define RBA_CALWUP_STATE_FINISHREQ      	0x10u /* CalWup finish requested */
#define RBA_CALWUP_STATE_SHUTDOWN       	0x20u /* Timeout, shuting down */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_CalWup_Types.h"
#include "rba_CalWup_Inl.h"

/*
 **********************************************************************************************************************
 * Function extern declaration
 **********************************************************************************************************************
*/
#define  RBA_CALWUP_START_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

extern void rba_CalWup_Init(void);
extern void rba_CalWup_CoreX_Init(void);

#define  RBA_CALWUP_STOP_SEC_CODE
#include RBA_CALWUP_MEMMAP_H

/* RBA_CALWUP_H */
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

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
