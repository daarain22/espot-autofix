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

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#ifndef PWM_ENABLE_MEMMAP
#   define PWM_ENABLE_MEMMAP     STD_ON
#endif
/**/
/* PWM Code section */
#if defined   PWM_START_SEC_CODE
#   undef    PWM_START_SEC_CODE
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_CODE
#   undef    PWM_STOP_SEC_CODE
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* PWM Code section */
#elif defined   PWM_START_SEC_CODE_FAST
#   undef    PWM_START_SEC_CODE_FAST
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_CODE_FAST
#   undef    PWM_STOP_SEC_CODE_FAST
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* Global 32 Bit variables */
#elif defined PWM_START_SEC_VAR_CLEARED_32
#   undef    PWM_START_SEC_VAR_CLEARED_32
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_VAR_CLEARED_32
#   undef    PWM_STOP_SEC_VAR_CLEARED_32
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined PWM_START_SEC_VAR_CLEARED_16
#   undef    PWM_START_SEC_VAR_CLEARED_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_VAR_CLEARED_16
#   undef    PWM_STOP_SEC_VAR_CLEARED_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined PWM_START_SEC_VAR_INIT_16
#   undef    PWM_START_SEC_VAR_INIT_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_VAR_INIT_16
#   undef    PWM_STOP_SEC_VAR_INIT_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
/* Global 32 Bit variables */
#elif defined PWM_START_SEC_VAR_FAST_CLEARED_32
#   undef    PWM_START_SEC_VAR_FAST_CLEARED_32
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_VAR_FAST_CLEARED_32
#   undef    PWM_STOP_SEC_VAR_FAST_CLEARED_32
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined PWM_START_SEC_VAR_FAST_CLEARED_16
#   undef    PWM_START_SEC_VAR_FAST_CLEARED_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_VAR_FAST_CLEARED_16
#   undef    PWM_STOP_SEC_VAR_FAST_CLEARED_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined PWM_START_SEC_VAR_FAST_INIT_16
#   undef    PWM_START_SEC_VAR_FAST_INIT_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_VAR_FAST_INIT_16
#   undef    PWM_STOP_SEC_VAR_FAST_INIT_16
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
/* Miscellaneous constants */
#elif defined PWM_START_SEC_CONST_32
#   undef    PWM_START_SEC_CONST_32
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined PWM_STOP_SEC_CONST_32
#   undef    PWM_STOP_SEC_CONST_32
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
/**/
/* rba_IoMcuPwm Code section */
#elif defined   RBA_IOMCUPWM_START_SEC_CODE
#   undef    RBA_IOMCUPWM_START_SEC_CODE
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined RBA_IOMCUPWM_STOP_SEC_CODE
#   undef    RBA_IOMCUPWM_STOP_SEC_CODE
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* Miscellaneous constants */
#elif defined RBA_IOMCUPWM_START_SEC_CONST_UNSPECIFIED
#   undef    RBA_IOMCUPWM_START_SEC_CONST_UNSPECIFIED
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined RBA_IOMCUPWM_STOP_SEC_CONST_UNSPECIFIED
#   undef    RBA_IOMCUPWM_STOP_SEC_CONST_UNSPECIFIED
#   if (PWM_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#else
#   error   "Unknown MemMap define"
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
