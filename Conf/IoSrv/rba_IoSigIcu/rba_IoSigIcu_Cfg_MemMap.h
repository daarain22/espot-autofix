/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

#if defined (START_WITH_IF)

/* RBA_IOSIGICU pre-compile configuration data structures */
/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IOSIGICU_START_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGICU_START_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
#define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
# undef        RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
#define BSW_STOP_SEC_CONST_UNSPECIFIED

/* RBA_IOSIGICU post-build configuration data structures */
#elif defined (RBA_IOSIGICU_START_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IOSIGICU_START_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the START section where this module specific section should be mapped to
#define BSW_START_SEC_CONST_8

#elif defined (RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the STOP section where this module specific section should be mapped to
#define BSW_STOP_SEC_CONST_8


/* RBA_IOSIGICU post-build configuration data structures */
#elif defined (RBA_IOSIGICU_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGICU_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
#define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IOSIGICU_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
#define BSW_STOP_SEC_CONST_UNSPECIFIED


/* RBA_IOSIGICU RAM structures that shall be cleared on reset */
#elif defined (RBA_IOSIGICU_START_SEC_VAR_CLEARED_8)
# undef        RBA_IOSIGICU_START_SEC_VAR_CLEARED_8
// Define here the START section where this module specific section should be mapped to
#define BSW_START_SEC_VAR_CLEARED_8
/* NOTE: This memory mapping is used for variables which can be located in any physical memory.
         Location for minimum runtime depends on scheduling */

#elif defined (RBA_IOSIGICU_STOP_SEC_VAR_CLEARED_8)
# undef        RBA_IOSIGICU_STOP_SEC_VAR_CLEARED_8
// Define here the STOP section where this module specific section should be mapped to
#define BSW_STOP_SEC_VAR_CLEARED_8
/* NOTE: This memory mapping is used for variables which can be located in any physical memory.
         Location for minimum runtime depends on scheduling */


/* RBA_IOSIGICU RAM structures under special observation for Monitoring and that shall be cleared on reset */
#elif defined (RBA_IOSIGICU_START_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGICU_START_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
#define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED

#elif defined (RBA_IOSIGICU_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IOSIGICU_STOP_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
#define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED


/* RBA_IOSIGICU Code */
#elif defined (RBA_IOSIGICU_START_SEC_CODE)
# undef        RBA_IOSIGICU_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
#define BSW_START_SEC_CODE

#elif defined (RBA_IOSIGICU_STOP_SEC_CODE)
# undef        RBA_IOSIGICU_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
#define BSW_STOP_SEC_CODE

/* RBA_IOSIGICU Callback-Notification Code */
#elif defined (RBA_IOSIGICU_START_SEC_CALLOUT_CODE)
# undef        RBA_IOSIGICU_START_SEC_CALLOUT_CODE
// Define here the START section where this module specific section should be mapped to
#define BSW_START_SEC_CODE

#elif defined (RBA_IOSIGICU_STOP_SEC_CALLOUT_CODE)
# undef        RBA_IOSIGICU_STOP_SEC_CALLOUT_CODE
// Define here the STOP section where this module specific section should be mapped to
#define BSW_STOP_SEC_CODE

#else
# error "rba_IoSigIcu_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"


