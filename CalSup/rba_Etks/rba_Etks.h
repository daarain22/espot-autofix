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


#ifndef _RBA_ETKS_H
#define _RBA_ETKS_H


/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Std_Types.h"
#include "rba_Etks_Types.h"
#include "rba_MemLay.h"
#include "rba_Etks_Cfg.h"
#include "rba_Etks_Inl.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Vendor and module identification */
#define RBA_ETKS_VENDOR_ID   (6)
#define RBA_ETKS_MODULE_ID   (255)
#define RBA_ETKS_INSTANCE_ID (0)


/* Module version information */
#define RBA_ETKS_SW_MAJOR_VERSION (1)
#define RBA_ETKS_SW_MINOR_VERSION (22)
#define RBA_ETKS_SW_PATCH_VERSION (0)

#define RBA_ETKS_APIID_GET_VERSION_INFO    0x09 //!< rba_Etks_GetVersionInfo() API identifier.
#define RBA_ETKS_E_PARAM_IS_ILLEGAL        0x81 //!< Parameter has illegal value.
#define RBA_ETKS_E_PARAM_IS_NULL           0x82 //!< Parameter is ::NULL_PTR.

/* return values for data freeze */
#define RBA_ETKS_SAFESTATE_BUSY            0x2u  /* Safe state is busy */
#define RBA_ETKS_SAFESTATE_OK              0x1u  /* Safe state is approached, Data Freeze can be started */
#define RBA_ETKS_SAFESTATE_NOK             0x0u  /* Safe state is not approached, Data Freeze can not be started */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* Functions */
#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"
extern void   rba_Etks_InvalidateData(void);
extern void   rba_Etks_Trigger(uint32 ctTrigger_u32);
extern void   rba_Etks_FirstInit(void);

#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
extern uint32 rba_Etks_CalWupCheck(void);
#endif

#if (RBA_ETKS_VERSION_INFO_API == STD_ON)
extern void rba_Etks_GetVersionInfo(Std_VersionInfoType *Info_pst);
#endif


/* Processes */
extern void rba_Etks_Init(void);
extern void rba_Etks_PageSwitch_Proc(void);
extern void rba_Etks_100ms_Proc(void);
extern void rba_EtkS_DataFreeze_Init (void);

#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
extern void rba_Etks_CalWupCheck_Proc(void);
extern void rba_EtkS_DataFreezeCalWup_Proc (void);
#endif

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* _RBA_ETKS_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

