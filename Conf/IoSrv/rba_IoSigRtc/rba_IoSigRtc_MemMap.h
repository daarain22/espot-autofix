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

/* RBA_IOSIGRTC pre-compile configuration data structures */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#elif defined (RBA_IOSIGRTC_START_SEC_CONFIG_DATA_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_START_SEC_CONFIG_DATA_UNSPECIFIED
  #define BSW_START_SEC_CONST_UNSPECIFIED
#elif defined (RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
  #define BSW_STOP_SEC_CONST_UNSPECIFIED

/* RBA_IOSIGRTC post-build configuration data structures */
#elif defined (RBA_IOSIGRTC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
  #define BSW_START_SEC_CONST_UNSPECIFIED
#elif defined (RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
  #define BSW_STOP_SEC_CONST_UNSPECIFIED

/* RBA_IOSIGRTC variables with 32bit length that shall be cleared to zero only after power on reset */
#elif defined (RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_32)
  #undef      RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_32
  #define BSW_START_SEC_VAR_RESET_SAFE_32
#elif defined (RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_32)
  #undef      RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_32
  #define BSW_STOP_SEC_VAR_RESET_SAFE_32

/* RBA_IOSIGRTC variables with 8bit length that shall be cleared to zero only after power on reset */
#elif defined (RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_8)
  #undef      RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_8
  #define BSW_START_SEC_VAR_RESET_SAFE_8
#elif defined (RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_8)
  #undef      RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_8
  #define BSW_STOP_SEC_VAR_RESET_SAFE_8

/* RBA_IOSIGRTC global or static constants with 8 bit length*/
#elif defined (RBA_IOSIGRTC_START_SEC_CONST_8)
  #undef      RBA_IOSIGRTC_START_SEC_CONST_8
  #define BSW_START_SEC_CONST_8
#elif defined (RBA_IOSIGRTC_STOP_SEC_CONST_8)
  #undef      RBA_IOSIGRTC_STOP_SEC_CONST_8
  #define BSW_STOP_SEC_CONST_8

/* RBA_IOSIGRTC RAM structures that under special observation of the monitoring and shall be cleared on reset */
#elif defined (RBA_IOSIGRTC_START_SEC_PBS_CLEARED_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_START_SEC_PBS_CLEARED_UNSPECIFIED
  #define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#elif defined (RBA_IOSIGRTC_STOP_SEC_PBS_CLEARED_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
  #define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED

/* RBA_IOSIGRTC RAM structures that shall be cleared on reset */
#elif defined (RBA_IOSIGRTC_START_SEC_VAR_CLEARED_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_START_SEC_VAR_CLEARED_UNSPECIFIED
  #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#elif defined (RBA_IOSIGRTC_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
  #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED

/* RBA_IOSIGRTC RAM structures that are used in cyclic tasks slower than 20ms and that shall be cleared on reset */
#elif defined (RBA_IOSIGRTC_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
  #define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#elif defined (RBA_IOSIGRTC_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
  #undef      RBA_IOSIGRTC_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
  #define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED

/* RBA_IOSIGRTC Code */
#elif defined (RBA_IOSIGRTC_START_SEC_CODE)
  #undef      RBA_IOSIGRTC_START_SEC_CODE
  #define BSW_START_SEC_CODE
#elif defined (RBA_IOSIGRTC_STOP_SEC_CODE)
  #undef      RBA_IOSIGRTC_STOP_SEC_CODE
  #define BSW_STOP_SEC_CODE

#else
# error "rba_IoSigRtc_MemMap.h: No valid section define found."

#endif /* START_WITH_IF */

#include "Bsw_MemMap.h"

