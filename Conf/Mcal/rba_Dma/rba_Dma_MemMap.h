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
#if (!(defined (RBA_DMA_ENABLE_MEMMAP)))
#define RBA_DMA_ENABLE_MEMMAP STD_ON
#endif


/* source code is divided into three classes */
#if defined RBA_DMA_START_SEC_CODE_SLOW
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define  BSW_START_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_CODE_SLOW
#elif defined RBA_DMA_STOP_SEC_CODE_SLOW
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define  BSW_STOP_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_CODE_SLOW

#elif defined RBA_DMA_START_SEC_CODE_NORMAL
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define  BSW_START_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_CODE_NORMAL
#elif defined RBA_DMA_STOP_SEC_CODE_NORMAL
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define  BSW_STOP_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_CODE_NORMAL

#elif defined RBA_DMA_START_SEC_CODE_FAST
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
//#    define  BSW_START_SEC_CODE_FAST
#    define  BSW_START_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_CODE_FAST
#elif defined RBA_DMA_STOP_SEC_CODE_FAST
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
//#    define  BSW_STOP_SEC_CODE_FAST
#    define  BSW_STOP_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_CODE_FAST


/* Used for global or static variables that are
   initialized with values after every reset */
#elif defined RBA_DMA_START_SEC_VAR_INIT_8
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_INIT_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_VAR_INIT_8
#elif defined RBA_DMA_STOP_SEC_VAR_INIT_8
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_INIT_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_VAR_INIT_8

#elif defined RBA_DMA_START_SEC_VAR_INIT_32
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_INIT_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_VAR_INIT_32
#elif defined RBA_DMA_STOP_SEC_VAR_INIT_32
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_INIT_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_VAR_INIT_32
#elif defined RBA_DMA_START_SEC_VAR_INIT_ENUM
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_INIT_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_VAR_INIT_ENUM
#elif defined RBA_DMA_STOP_SEC_VAR_INIT_ENUM
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_VAR_INIT_ENUM

/* Used for global or static variables that are used in fast tasks and
   cleared to zero after every reset */
#elif defined RBA_DMA_START_SEC_VAR_FAST_CLEARED_32
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_CLEARED_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_VAR_FAST_CLEARED_32
#elif defined RBA_DMA_STOP_SEC_VAR_FAST_CLEARED_32
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_CLEARED_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_VAR_FAST_CLEARED_32
#elif defined RBA_DMA_START_SEC_VAR_FAST_CLEARED_ENUM
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_VAR_FAST_CLEARED_ENUM
#elif defined RBA_DMA_STOP_SEC_VAR_FAST_CLEARED_ENUM
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_VAR_FAST_CLEARED_ENUM


/* Used for constants */
#elif defined RBA_DMA_START_SEC_CONST_8
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_CONST_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_CONST_8
#elif defined RBA_DMA_STOP_SEC_CONST_8
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_CONST_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_CONST_8

#elif defined RBA_DMA_START_SEC_CONST_32
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_CONST_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_CONST_32
#elif defined RBA_DMA_STOP_SEC_CONST_32
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_CONST_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_CONST_32

#elif defined RBA_DMA_START_SEC_CONST_ENUM
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_CONST_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_START_SEC_CONST_ENUM
#elif defined RBA_DMA_STOP_SEC_CONST_ENUM
#    if (RBA_DMA_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_CONST_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_DMA_STOP_SEC_CONST_ENUM

#else
#error   "Unknown MemMap define"
#endif


/*<BASDKey>
 **********************************************************************************************************************
 * $History___:$
 **********************************************************************************************************************
</BASDKey>*/








