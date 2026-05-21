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
#ifndef ICU_ENABLE_MEMMAP
#   define ICU_ENABLE_MEMMAP     STD_ON
#endif
/**/
/* Icu Code section */
#if defined   ICU_START_SEC_CODE
#   undef    ICU_START_SEC_CODE
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_CODE
#   undef    ICU_STOP_SEC_CODE
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* Icu Code section */
#elif defined   ICU_START_SEC_CODE_FAST
#   undef    ICU_START_SEC_CODE_FAST
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_CODE_FAST
#   undef    ICU_STOP_SEC_CODE_FAST
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* Global 32 Bit variables */
#elif defined ICU_START_SEC_VAR_CLEARED_32
#   undef    ICU_START_SEC_VAR_CLEARED_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_VAR_CLEARED_32
#   undef    ICU_STOP_SEC_VAR_CLEARED_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined ICU_START_SEC_VAR_CLEARED_16
#   undef    ICU_START_SEC_VAR_CLEARED_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_VAR_CLEARED_16
#   undef    ICU_STOP_SEC_VAR_CLEARED_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined ICU_START_SEC_VAR_INIT_16
#   undef    ICU_START_SEC_VAR_INIT_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_VAR_INIT_16
#   undef    ICU_STOP_SEC_VAR_INIT_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
/* Global 32 Bit variables */
#elif defined ICU_START_SEC_VAR_FAST_CLEARED_32
#   undef    ICU_START_SEC_VAR_FAST_CLEARED_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_VAR_FAST_CLEARED_32
#   undef    ICU_STOP_SEC_VAR_FAST_CLEARED_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined ICU_START_SEC_VAR_FAST_CLEARED_16
#   undef    ICU_START_SEC_VAR_FAST_CLEARED_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_VAR_FAST_CLEARED_16
#   undef    ICU_STOP_SEC_VAR_FAST_CLEARED_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
/* Global 16 Bit variables */
#elif defined ICU_START_SEC_VAR_FAST_INIT_16
#   undef    ICU_START_SEC_VAR_FAST_INIT_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_VAR_FAST_INIT_16
#   undef    ICU_STOP_SEC_VAR_FAST_INIT_16
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_INIT_16
#       include "Bsw_MemMap.h"
#   endif
/* Miscellaneous constants */
#elif defined ICU_START_SEC_CONST_32
#   undef    ICU_START_SEC_CONST_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_CONST_32
#   undef    ICU_STOP_SEC_CONST_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
/**/
/* rba_IoMcuIcu Code section */
#elif defined   RBA_IOMCUICU_START_SEC_CODE
#   undef    RBA_IOMCUICU_START_SEC_CODE
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined RBA_IOMCUICU_STOP_SEC_CODE
#   undef    RBA_IOMCUICU_STOP_SEC_CODE
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* Miscellaneous constants */
#elif defined RBA_IOMCUICU_START_SEC_CONST_UNSPECIFIED
#   undef    RBA_IOMCUICU_START_SEC_CONST_UNSPECIFIED
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined RBA_IOMCUICU_STOP_SEC_CONST_UNSPECIFIED
#   undef    RBA_IOMCUICU_STOP_SEC_CONST_UNSPECIFIED
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_START_SEC_DEFAULT_PBS_CLEARED_32
#   undef    ICU_START_SEC_DEFAULT_PBS_CLEARED_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_PBS_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined ICU_STOP_SEC_DEFAULT_PBS_CLEARED_32
#   undef    ICU_STOP_SEC_DEFAULT_PBS_CLEARED_32
#   if (ICU_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_PBS_CLEARED_32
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
