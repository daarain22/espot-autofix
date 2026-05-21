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

/* MR12 RULE 4.10 VIOLATION:
   MemMap header concept - no protection against repeated inclusion intended. */
//
// Central setting for use of MemMap
#ifndef RBA_ADCDS_ENABLE_MEMMAP
#define RBA_ADCDS_ENABLE_MEMMAP       STD_ON      // must be STD_ON or STD_OFF
#endif
//
///////////////////////////////////////////////////////////////////////////////
// Code execution macros
///////////////////////////////////////////////////////////////////////////////
//
// SLOW
#if defined RBA_ADCDS_START_SECTION_CODE_SLOW
#undef RBA_ADCDS_START_SECTION_CODE_SLOW
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_CODE_SLOW
#undef RBA_ADCDS_STOP_SECTION_CODE_SLOW
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define  BSW_STOP_SEC_CODE
#include "Bsw_MemMap.h"
#endif
//
// NORMAL
#elif defined RBA_ADCDS_START_SECTION_CODE_NORMAL
#undef RBA_ADCDS_START_SECTION_CODE_NORMAL
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#undef RBA_ADCDS_STOP_SECTION_CODE_NORMAL
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define  BSW_STOP_SEC_CODE
#include "Bsw_MemMap.h"
#endif
//
// FAST
#elif defined RBA_ADCDS_START_SECTION_CODE_FAST
#undef RBA_ADCDS_START_SECTION_CODE_FAST
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE_FAST
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_CODE_FAST
#undef RBA_ADCDS_STOP_SECTION_CODE_FAST
#define  BSW_STOP_SEC_CODE_FAST
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#include "Bsw_MemMap.h"
#endif
//
//
///////////////////////////////////////////////////////////////////////////////
// Variable location macros
///////////////////////////////////////////////////////////////////////////////
//
// Global or static variables that are initialized with values after every reset
#elif defined RBA_ADCDS_START_SECTION_VAR_INIT_8
#undef RBA_ADCDS_START_SECTION_VAR_INIT_8
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_8
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_VAR_INIT_8
#undef RBA_ADCDS_STOP_SECTION_VAR_INIT_8
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_8
#include "Bsw_MemMap.h"
#endif
//
#elif defined RBA_ADCDS_START_SECTION_VAR_INIT_16
#undef RBA_ADCDS_START_SECTION_VAR_INIT_16
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_16
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_VAR_INIT_16
#undef RBA_ADCDS_STOP_SECTION_VAR_INIT_16
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_16
#include "Bsw_MemMap.h"
#endif
//
#elif defined RBA_ADCDS_START_SECTION_VAR_INIT_32
#undef RBA_ADCDS_START_SECTION_VAR_INIT_32
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_32
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#undef RBA_ADCDS_STOP_SECTION_VAR_INIT_32
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_32
#include "Bsw_MemMap.h"
#endif
//
#elif defined RBA_ADCDS_START_SECTION_VAR_INIT_UNSPECIFIED
#undef RBA_ADCDS_START_SECTION_VAR_INIT_UNSPECIFIED
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_VAR_INIT_UNSPECIFIED
#undef RBA_ADCDS_STOP_SECTION_VAR_INIT_UNSPECIFIED
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
//
//
// Constants
#elif defined RBA_ADCDS_START_SECTION_CONST_8
#undef RBA_ADCDS_START_SECTION_CONST_8
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_8
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_CONST_8
#undef RBA_ADCDS_STOP_SECTION_CONST_8
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_8
#include "Bsw_MemMap.h"
#endif
//
#elif defined RBA_ADCDS_START_SECTION_CONST_16
#undef RBA_ADCDS_START_SECTION_CONST_16
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_16
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_CONST_16
#undef RBA_ADCDS_STOP_SECTION_CONST_16
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_16
#include "Bsw_MemMap.h"
#endif
//
#elif defined RBA_ADCDS_START_SECTION_CONST_32
#undef RBA_ADCDS_START_SECTION_CONST_32
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_32
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_CONST_32
#undef RBA_ADCDS_STOP_SECTION_CONST_32
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_32
#include "Bsw_MemMap.h"
#endif
//
#elif defined RBA_ADCDS_START_SECTION_CONST_UNSPECIFIED
#undef RBA_ADCDS_START_SECTION_CONST_UNSPECIFIED
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SECTION_CONST_UNSPECIFIED
#undef RBA_ADCDS_STOP_SECTION_CONST_UNSPECIFIED
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
//
//
// Post build data with 32 bit alignment
#elif defined RBA_ADCDS_START_SEC_DEFAULT_PBS_CLEARED_32
#undef RBA_ADCDS_START_SEC_DEFAULT_PBS_CLEARED_32
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_PBS_CLEARED_32
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SEC_DEFAULT_PBS_CLEARED_32
#undef RBA_ADCDS_STOP_SEC_DEFAULT_PBS_CLEARED_32
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_PBS_CLEARED_32
#include "Bsw_MemMap.h"
#endif
// Post build data with unspecified alignment
#elif defined RBA_ADCDS_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#undef RBA_ADCDS_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined RBA_ADCDS_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#undef RBA_ADCDS_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#if (RBA_ADCDS_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
//
#else
#error   "Unknown MemMap define"
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:$
 **********************************************************************************************************************
</BASDKey>*/








