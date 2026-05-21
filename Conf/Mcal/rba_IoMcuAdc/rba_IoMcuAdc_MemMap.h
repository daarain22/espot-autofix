/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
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

// QAC: Suppress WARNING ++: <=4=(883) Include file code is not protected against repeated inclusion MISRA-C:2004 Rule 19.15
// QAC: Reason: Multiple includes required.
// PRQA S 883 RBA_IOMCUADC_MEMMAP_END_883_SUPRESSION

// Central setting for use of MemMap
#ifndef RBA_IOMCUADC_ENABLE_MEMMAP
#define RBA_IOMCUADC_ENABLE_MEMMAP       STD_ON      // must be STD_ON or STD_OFF
#endif

///////////////////////////////////////////////////////////////////////////////
// Code execution macros
///////////////////////////////////////////////////////////////////////////////

// SLOW
#if defined RBA_IOMCUADC_START_SECTION_CODE_SLOW
#undef RBA_IOMCUADC_START_SECTION_CODE_SLOW
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CODE_SLOW
#undef RBA_IOMCUADC_STOP_SECTION_CODE_SLOW
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_STOP_SEC_CODE
#include "Bsw_MemMap.h"
#endif

// NORMAL
#elif defined RBA_IOMCUADC_START_SECTION_CODE_NORMAL
#undef RBA_IOMCUADC_START_SECTION_CODE_NORMAL
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL
#undef RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_STOP_SEC_CODE
#include "Bsw_MemMap.h"
#endif

// FAST
#elif defined RBA_IOMCUADC_START_SECTION_CODE_FAST
#undef RBA_IOMCUADC_START_SECTION_CODE_FAST
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE_FAST
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CODE_FAST
#undef RBA_IOMCUADC_STOP_SECTION_CODE_FAST
#define  BSW_STOP_SEC_CODE_FAST
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#include "Bsw_MemMap.h"
#endif


///////////////////////////////////////////////////////////////////////////////
// Variable location macros
///////////////////////////////////////////////////////////////////////////////

// Global or static variables that are initialized with values after every reset
#elif defined RBA_IOMCUADC_START_SECTION_VAR_INIT_8
#undef RBA_IOMCUADC_START_SECTION_VAR_INIT_8
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_8
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_INIT_8
#undef RBA_IOMCUADC_STOP_SECTION_VAR_INIT_8
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_8
#include "Bsw_MemMap.h"
#endif

#elif defined RBA_IOMCUADC_START_SECTION_VAR_INIT_16
#undef RBA_IOMCUADC_START_SECTION_VAR_INIT_16
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_16
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_INIT_16
#undef RBA_IOMCUADC_STOP_SECTION_VAR_INIT_16
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_16
#include "Bsw_MemMap.h"
#endif

#elif defined RBA_IOMCUADC_START_SECTION_VAR_INIT_32
#undef RBA_IOMCUADC_START_SECTION_VAR_INIT_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_32
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_INIT_32
#undef RBA_IOMCUADC_STOP_SECTION_VAR_INIT_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_32
#include "Bsw_MemMap.h"
#endif

#elif defined RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED
#undef RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#undef RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif

// Global or static variables Cleared for 8 bit
#elif defined RBA_IOMCUADC_START_SECTION_VAR_CLEARED_8
#undef RBA_IOMCUADC_START_SECTION_VAR_CLEARED_8
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_8
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_8
#undef RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_8
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_8
#include "Bsw_MemMap.h"
#endif


// Global or static variables Cleared for 16 bit
#elif defined RBA_IOMCUADC_START_SECTION_VAR_CLEARED_16
#undef RBA_IOMCUADC_START_SECTION_VAR_CLEARED_16
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_16
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_16
#undef RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_16
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_16
#include "Bsw_MemMap.h"
#endif


// Global or static variables Cleared for 32 bit
#elif defined RBA_IOMCUADC_START_SECTION_VAR_CLEARED_32
#undef RBA_IOMCUADC_START_SECTION_VAR_CLEARED_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_32
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_32
#undef RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_32
#include "Bsw_MemMap.h"
#endif


#elif defined RBA_IOMCUADC_START_SECTION_VAR_CLEARED_UNSPECIFIED
#undef RBA_IOMCUADC_START_SECTION_VAR_CLEARED_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_UNSPECIFIED
#undef RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif


// Constants
#elif defined RBA_IOMCUADC_START_SECTION_CONST_8
#undef RBA_IOMCUADC_START_SECTION_CONST_8
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_8
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CONST_8
#undef RBA_IOMCUADC_STOP_SECTION_CONST_8
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_8
#include "Bsw_MemMap.h"
#endif

#elif defined RBA_IOMCUADC_START_SECTION_CONST_16
#undef RBA_IOMCUADC_START_SECTION_CONST_16
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_16
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CONST_16
#undef RBA_IOMCUADC_STOP_SECTION_CONST_16
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_16
#include "Bsw_MemMap.h"
#endif

#elif defined RBA_IOMCUADC_START_SECTION_CONST_32
#undef RBA_IOMCUADC_START_SECTION_CONST_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_32
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CONST_32
#undef RBA_IOMCUADC_STOP_SECTION_CONST_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_32
#include "Bsw_MemMap.h"
#endif

#elif defined RBA_IOMCUADC_START_SECTION_CONST_UNSPECIFIED
#undef RBA_IOMCUADC_START_SECTION_CONST_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CONST_UNSPECIFIED
#undef RBA_IOMCUADC_STOP_SECTION_CONST_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif

#elif defined RBA_IOMCUADC_START_SECTION_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#undef RBA_IOMCUADC_START_SECTION_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SECTION_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#undef RBA_IOMCUADC_STOP_SECTION_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif


// Post build data with 32 bit alignment
#elif defined RBA_IOMCUADC_START_SEC_DEFAULT_PBS_CLEARED_32
#undef RBA_IOMCUADC_START_SEC_DEFAULT_PBS_CLEARED_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_PBS_CLEARED_32
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#undef RBA_IOMCUADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_PBS_CLEARED_32
#include "Bsw_MemMap.h"
#endif
// Post build data with unspecified alignment
#elif defined RBA_IOMCUADC_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#undef RBA_IOMCUADC_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_IOMCUADC_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#undef RBA_IOMCUADC_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#if (RBA_IOMCUADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif

#endif

// PRQA L:RBA_IOMCUADC_MEMMAP_END_883_SUPRESSION

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:$
 **********************************************************************************************************************
</BASDKey>*/








