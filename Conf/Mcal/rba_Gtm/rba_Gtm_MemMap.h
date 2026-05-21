/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *RBA_MEMLAY_START_SEC_CODE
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
#if (!(defined (RBA_GTM_ENABLE_MEMMAP)))
#define RBA_GTM_ENABLE_MEMMAP STD_ON
#endif

#define RBA_GTM_PRAGMA_ERROR

/* source code is divided into three classes */
#if defined RBA_GTM_START_SEC_CODE_SLOW
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define  BSW_START_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#    undef RBA_GTM_START_SEC_CODE_SLOW
#elif defined RBA_GTM_STOP_SEC_CODE_SLOW
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define  BSW_STOP_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#    undef RBA_GTM_STOP_SEC_CODE_SLOW
#elif defined RBA_GTM_START_SEC_CODE_NORMAL
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define  BSW_START_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#    undef RBA_GTM_START_SEC_CODE_NORMAL
#elif defined RBA_GTM_STOP_SEC_CODE_NORMAL
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define  BSW_STOP_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#    undef RBA_GTM_STOP_SEC_CODE_NORMAL
#elif defined RBA_GTM_START_SEC_CODE_FAST
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
//#    define  BSW_START_SEC_CODE_FAST
#    define BSW_START_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#    undef RBA_GTM_START_SEC_CODE_FAST
#elif defined RBA_GTM_STOP_SEC_CODE_FAST
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
//#    define  BSW_STOP_SEC_CODE_FAST
#    define  BSW_STOP_SEC_CODE
#    include "Bsw_MemMap.h"
#    endif
#    undef RBA_GTM_STOP_SEC_CODE_FAST


/* Used for global or static variables that are
   initialized with values after every reset */
#elif defined RBA_GTM_START_SEC_VAR_INIT_8
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_INIT_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_VAR_INIT_8
#elif defined RBA_GTM_STOP_SEC_VAR_INIT_8
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_INIT_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_VAR_INIT_8
#elif defined RBA_GTM_START_SEC_VAR_INIT_32
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_INIT_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_VAR_INIT_32
#elif defined RBA_GTM_STOP_SEC_VAR_INIT_32
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_INIT_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_VAR_INIT_32
#elif defined RBA_GTM_START_SEC_VAR_INIT_ENUM
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_INIT_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_VAR_INIT_ENUM
#elif defined RBA_GTM_STOP_SEC_VAR_INIT_ENUM
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_VAR_INIT_ENUM

/* used for uninitialised variables */
#elif defined RBA_GTM_START_SEC_VAR_CLEARED_32
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_CLEARED_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_VAR_CLEARED_32
#elif defined RBA_GTM_STOP_SEC_VAR_CLEARED_32
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_CLEARED_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_VAR_CLEARED_32
#elif defined RBA_GTM_START_SEC_VAR_CLEARED_ENUM
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_VAR_CLEARED_ENUM
#elif defined RBA_GTM_STOP_SEC_VAR_CLEARED_ENUM
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_VAR_CLEARED_ENUM



/* Used for constants */
#elif defined RBA_GTM_START_SEC_CONST_8
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_CONST_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_CONST_8
#elif defined RBA_GTM_STOP_SEC_CONST_8
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_CONST_8
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_CONST_8

#elif defined RBA_GTM_START_SEC_CONST_16
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_CONST_16
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_CONST_16
#elif defined RBA_GTM_STOP_SEC_CONST_16
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_CONST_16
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_CONST_16

#elif defined RBA_GTM_START_SEC_CONST_32
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_CONST_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_CONST_32
#elif defined RBA_GTM_STOP_SEC_CONST_32
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_CONST_32
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_CONST_32

#elif defined RBA_GTM_START_SEC_CONST_ENUM
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_START_SEC_CONST_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_START_SEC_CONST_ENUM
#elif defined RBA_GTM_STOP_SEC_CONST_ENUM
#    if (RBA_GTM_ENABLE_MEMMAP == STD_ON)
#    define BSW_STOP_SEC_CONST_UNSPECIFIED
#    include "Bsw_MemMap.h"
#    endif
#undef RBA_GTM_STOP_SEC_CONST_ENUM



/* sections for MCS monitoring */
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR0_MCS0)
#undef RBA_MEMLAY_START_SEC_PBVAR0_MCS0
#pragma section ".rodata.mcs0_pbvar0" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR0_MCS0)
#undef RBA_MEMLAY_STOP_SEC_PBVAR0_MCS0
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR0_MCS1)
#undef RBA_MEMLAY_START_SEC_PBVAR0_MCS1
#pragma section ".rodata.mcs1_pbvar0" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR0_MCS1)
#undef RBA_MEMLAY_STOP_SEC_PBVAR0_MCS1
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR0_MCS2)
#undef RBA_MEMLAY_START_SEC_PBVAR0_MCS2
#pragma section ".rodata.mcs2_pbvar0" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR0_MCS2)
#undef RBA_MEMLAY_STOP_SEC_PBVAR0_MCS2
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR0_MCS3)
#undef RBA_MEMLAY_START_SEC_PBVAR0_MCS3
#pragma section ".rodata.mcs3_pbvar0" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR0_MCS3)
#undef RBA_MEMLAY_STOP_SEC_PBVAR0_MCS3
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR0_MCS4)
#undef RBA_MEMLAY_START_SEC_PBVAR0_MCS4
#pragma section ".rodata.mcs4_pbvar0" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR0_MCS4)
#undef RBA_MEMLAY_STOP_SEC_PBVAR0_MCS4
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR0_MCS5)
#undef RBA_MEMLAY_START_SEC_PBVAR0_MCS5
#pragma section ".rodata.mcs5_pbvar0" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR0_MCS5)
#undef RBA_MEMLAY_STOP_SEC_PBVAR0_MCS5
#pragma section
#undef RBA_GTM_PRAGMA_ERROR

/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR1_MCS0)
#undef RBA_MEMLAY_START_SEC_PBVAR1_MCS0
#pragma section ".rodata.mcs0_pbvar1" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR1_MCS0)
#undef RBA_MEMLAY_STOP_SEC_PBVAR1_MCS0
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR1_MCS1)
#undef RBA_MEMLAY_START_SEC_PBVAR1_MCS1
#pragma section ".rodata.mcs1_pbvar1" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR1_MCS1)
#undef RBA_MEMLAY_STOP_SEC_PBVAR1_MCS1
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR1_MCS2)
#undef RBA_MEMLAY_START_SEC_PBVAR1_MCS2
#pragma section ".rodata.mcs2_pbvar1" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR1_MCS2)
#undef RBA_MEMLAY_STOP_SEC_PBVAR1_MCS2
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR1_MCS3)
#undef RBA_MEMLAY_START_SEC_PBVAR1_MCS3
#pragma section ".rodata.mcs3_pbvar1" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR1_MCS3)
#undef RBA_MEMLAY_STOP_SEC_PBVAR1_MCS3
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR1_MCS4)
#undef RBA_MEMLAY_START_SEC_PBVAR1_MCS4
#pragma section ".rodata.mcs4_pbvar1" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR1_MCS4)
#undef RBA_MEMLAY_STOP_SEC_PBVAR1_MCS4
#pragma section
#undef RBA_GTM_PRAGMA_ERROR
/* MISRA RULE 3.4 VIOLATION: MCS monitoring, this statement works just fine */
#elif defined(RBA_MEMLAY_START_SEC_PBVAR1_MCS5)
#undef RBA_MEMLAY_START_SEC_PBVAR1_MCS5
#pragma section ".rodata.mcs5_pbvar1" a
#undef RBA_GTM_PRAGMA_ERROR
#elif defined(RBA_MEMLAY_STOP_SEC_PBVAR1_MCS5)
#undef RBA_MEMLAY_STOP_SEC_PBVAR1_MCS5
#pragma section
#undef RBA_GTM_PRAGMA_ERROR

#else
#error "not supported pragma used"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:$
 **********************************************************************************************************************
</BASDKey>*/








