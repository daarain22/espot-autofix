/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:$
 * $Namespace_:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 **********************************************************************************************************************
</BASDKey>*/

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#ifndef GPT_ENABLE_MEMMAP
#   define GPT_ENABLE_MEMMAP     STD_ON
#endif
/**/
/* Dio Code section */

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#if defined   GPT_START_SEC_CODE
#   undef    GPT_START_SEC_CODE
#   if (GPT_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined GPT_STOP_SEC_CODE
#   undef    GPT_STOP_SEC_CODE
#   if (GPT_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
/* Global 32 Bit variables */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined GPT_START_SEC_VAR_CLEARED_UNSPECIFIED
#   undef    GPT_START_SEC_VAR_CLEARED_UNSPECIFIED
#   if (GPT_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined GPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#   undef    GPT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#   if (GPT_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
/* Miscellaneous constants */
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined GPT_START_SEC_DEFAULT_CONST_UNSPECIFIED
#   undef    GPT_START_SEC_DEFAULT_CONST_UNSPECIFIED
#   if (GPT_ENABLE_MEMMAP == STD_ON)
#       define   BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#elif defined GPT_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#   undef    GPT_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#   if (GPT_ENABLE_MEMMAP == STD_ON)
#       define   BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#else
#   error   "Unknown MemMap define"
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:$
**********************************************************************************************************************
</BASDKey>*/
