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

#ifndef RBA_DISTAB_H
#define RBA_DISTAB_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#include "rba_Distab_Types.h"
#include "rba_Distab_Cfg.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Vendor and module identification */
#define RBA_DISTAB_VENDOR_ID                (6u)
#define RBA_DISTAB_MODULE_ID                (255u)
#define RBA_DISTAB_INSTANCE_ID              (0u)

/* Module version information */
#define RBA_DISTAB_SW_MAJOR_VERSION         (1u)
#define RBA_DISTAB_SW_MINOR_VERSION         (22u)
#define RBA_DISTAB_SW_PATCH_VERSION         (0u)

#define RBA_DISTAB_APIID_GET_VERSION_INFO   (0x09u) //!< rba_Distab_GetVersionInfo() API identifier.
#define RBA_DISTAB_E_PARAM_IS_NULL          (0x82u) //!< Parameter is ::NULL_PTR.

#define RBA_DISTAB_SVBB_OK                  (0uL) /* Copy of data done, trigger is set successfully */
#define RBA_DISTAB_SVBB_ERR_CONFIG          (1uL) /* Error Config, one pointer is NULL_PTR */
#define RBA_DISTAB_SVBB_ERR_TIMEOUT         (2uL) /* Error Timeout */

/*
 **********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************
*/
#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# ifdef RBA_DISTAB_ENABLE

#  if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)
extern void rba_Distab_WriteV13       (const rba_Distab_Info_tst* Distab_Info_pcst);
/* (RBA_DISTAB_TYPE == RBA_DISTAB_V13) */
#  endif
#  if (RBA_DISTAB_TYPE == RBA_DISTAB_V17)

extern void rba_Distab_WriteV17(const uint32 Index_cu32);
extern uint32 rba_Distab_WriteSvbbV17(const rba_Distab_EvtCfgV17_tst* EvtCfgV17_pcst, uint8* Trigger_pu8,
                                      uint8 TriggerValue_u8, const uint32 Tmin_cu32 );
/* (RBA_DISTAB_TYPE == RBA_DISTAB_V17) */
#  endif

#  if (RBA_DISTAB_VERSION_INFO_API == STD_ON)
extern void rba_Distab_GetVersionInfo(Std_VersionInfoType *Info_pst);
#  endif

/* RBA_DISTAB_ENABLE */
#endif

/* Processes */
/* There are no mechanism in EcuM config like OS_PROCESS_REQUIRED to switchoff rba_Distab_Init
 * in case rba_Distab is Enabled. Used in case of automatical test of configuration */
extern void rba_Distab_Init(void);
extern void rba_Distab_Check_Proc(void);

#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* RBA_DISTAB_H */
#endif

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
