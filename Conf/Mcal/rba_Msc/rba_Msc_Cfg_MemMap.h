/*<BASDKey>
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:$
 * $Namespace_:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 ***********************************************************************************************************************
</BASDKey>*/

/* MR12 RULE 4.10 VIOLATION: MemMap header concept - no protection against multiple inclusion intended */
#ifndef RBA_MSC_ENABLE_MEMMAP
#   define RBA_MSC_ENABLE_MEMMAP    STD_ON
#endif
//
// rba_Msc slow code section (initialization)
#if defined     RBA_MSC_START_SEC_CODE_SLOW
#   undef       RBA_MSC_START_SEC_CODE_SLOW
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_CODE_SLOW
#   undef       RBA_MSC_STOP_SEC_CODE_SLOW
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// rba_Msc normal code section (APIs)
#elif defined   RBA_MSC_START_SEC_CODE
#   undef       RBA_MSC_START_SEC_CODE
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_CODE
#   undef       RBA_MSC_STOP_SEC_CODE
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// rba_Msc fast code section (ISRs)
#elif defined   RBA_MSC_START_SEC_CODE_FAST
#   undef       RBA_MSC_START_SEC_CODE_FAST
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_CODE_FAST
#   undef       RBA_MSC_STOP_SEC_CODE_FAST
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// rba_Msc normal cleared variables section (variables used by APIs)
#elif defined   RBA_MSC_START_SEC_VAR_CLEARED_8
#   undef       RBA_MSC_START_SEC_VAR_CLEARED_8
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_CLEARED_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_VAR_CLEARED_8
#   undef       RBA_MSC_STOP_SEC_VAR_CLEARED_8
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_CLEARED_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_START_SEC_VAR_CLEARED_UNSPECIFIED
#   undef       RBA_MSC_START_SEC_VAR_CLEARED_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#   undef       RBA_MSC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
// rba_Msc fast cleared variables section (variables used by ISRs)
#elif defined   RBA_MSC_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   undef       RBA_MSC_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   undef       RBA_MSC_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
// rba_Msc slow constants section (constants used by initialization)
#elif defined   RBA_MSC_START_SEC_CONST_SLOW_UNSPECIFIED
#   undef       RBA_MSC_START_SEC_CONST_SLOW_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_CONST_SLOW_UNSPECIFIED
#   undef       RBA_MSC_STOP_SEC_CONST_SLOW_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
// rba_Msc normal constants section (constants used by APIs)
#elif defined   RBA_MSC_START_SEC_CONST_UNSPECIFIED
#   undef       RBA_MSC_START_SEC_CONST_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_CONST_UNSPECIFIED
#   undef       RBA_MSC_STOP_SEC_CONST_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
// rba_Msc fast constants section (constants used by ISRs)
#elif defined   RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED
#   undef       RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_MSC_STOP_SEC_CONST_FAST_UNSPECIFIED
#   undef       RBA_MSC_STOP_SEC_CONST_FAST_UNSPECIFIED
#   if (RBA_MSC_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#else
#   error   "Unknown MemMap define"
#endif

/*<BASDKey>
 ***********************************************************************************************************************
 * $History___:$
 ***********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</BASDKey>*/
