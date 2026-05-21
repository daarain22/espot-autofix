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

/* rba_IoDiagSmrtDev postbuild relateted constants */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_UNSPECIFIED

#elif defined (RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
# undef        RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_UNSPECIFIED


#elif defined (RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_8

#elif defined (RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_8)
# undef        RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_8
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_8


#elif defined (RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_16)
# undef        RBA_IODIAGSMRTDEV_START_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CONST_16

#elif defined (RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_16)
# undef        RBA_IODIAGSMRTDEV_STOP_SEC_CONFIG_DATA_POSTBUILD_16
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CONST_16


/* rba_IoDiagSmrtDev structures that are under special observation of the monitoring and shall be cleared on reset */
#elif defined (RBA_IODIAGSMRTDEV_START_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IODIAGSMRTDEV_START_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED

#elif defined (RBA_IODIAGSMRTDEV_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
# undef        RBA_IODIAGSMRTDEV_STOP_SEC_PBS_CLEARED_UNSPECIFIED
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED


/* rba_IoDiagSmrtDev Code */
#elif defined (RBA_IODIAGSMRTDEV_START_SEC_CODE)
# undef        RBA_IODIAGSMRTDEV_START_SEC_CODE
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IODIAGSMRTDEV_STOP_SEC_CODE)
# undef        RBA_IODIAGSMRTDEV_STOP_SEC_CODE
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


/* rba_IoDiagSmrtDev Code Slow */
#elif defined (RBA_IODIAGSMRTDEV_START_SEC_CODE_SLOW)
# undef        RBA_IODIAGSMRTDEV_START_SEC_CODE_SLOW
// Define here the START section where this module specific section should be mapped to
# define BSW_START_SEC_CODE

#elif defined (RBA_IODIAGSMRTDEV_STOP_SEC_CODE_SLOW)
# undef        RBA_IODIAGSMRTDEV_STOP_SEC_CODE_SLOW
// Define here the STOP section where this module specific section should be mapped to
# define BSW_STOP_SEC_CODE


#else
# error "rba_IoDiagSmrtDev_Cfg_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"
