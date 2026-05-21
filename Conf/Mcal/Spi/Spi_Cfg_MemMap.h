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

/* MISRA RULE 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended */
#ifndef SPI_ENABLE_MEMMAP
#   define SPI_ENABLE_MEMMAP    STD_ON
#endif
//
// SPI slow code section (initialization)
#if defined     SPI_START_SEC_CODE_SLOW
#   undef       SPI_START_SEC_CODE_SLOW
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_STOP_SEC_CODE_SLOW
#   undef       SPI_STOP_SEC_CODE_SLOW
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// SPI normal code section (APIs)
#elif defined   SPI_START_SEC_CODE
#   undef       SPI_START_SEC_CODE
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_STOP_SEC_CODE
#   undef       SPI_STOP_SEC_CODE
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// SPI fast code section (ISRs)
#elif defined   SPI_START_SEC_CODE_FAST
#   undef       SPI_START_SEC_CODE_FAST
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_STOP_SEC_CODE_FAST
#   undef       SPI_STOP_SEC_CODE_FAST
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// SPI fast cleared variables section (variables used by ISRs)
#elif defined   SPI_START_SEC_VAR_FAST_CLEARED_8
#   undef       SPI_START_SEC_VAR_FAST_CLEARED_8
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_CLEARED_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_STOP_SEC_VAR_FAST_CLEARED_8
#   undef       SPI_STOP_SEC_VAR_FAST_CLEARED_8
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_CLEARED_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   undef       SPI_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   undef       SPI_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
// SPI slow constants section (constants used by initialization)
#elif defined   SPI_START_SEC_CONST_SLOW_UNSPECIFIED
#   undef       SPI_START_SEC_CONST_SLOW_UNSPECIFIED
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_STOP_SEC_CONST_SLOW_UNSPECIFIED
#   undef       SPI_STOP_SEC_CONST_SLOW_UNSPECIFIED
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
// SPI fast constants section (constants used by ISRs)
#elif defined   SPI_START_SEC_CONST_FAST_UNSPECIFIED
#   undef       SPI_START_SEC_CONST_FAST_UNSPECIFIED
#   if (SPI_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#   undef       SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#   if (SPI_ENABLE_MEMMAP == STD_ON)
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
