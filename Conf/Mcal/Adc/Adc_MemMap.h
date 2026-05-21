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

/* MR12 RULE 4.10, 20.14, 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended. */
//
// Central setting for use of MemMap
#ifndef ADC_ENABLE_MEMMAP
#define ADC_ENABLE_MEMMAP       STD_ON      // must be STD_ON or STD_OFF
#endif
//
///////////////////////////////////////////////////////////////////////////////
// Special macros for memory allocation
///////////////////////////////////////////////////////////////////////////////
//
// => Important note:
// This memory allocation is used for DMA transmission control descriptors (TCD) if the workaround for external MUX
// is activated. It has to be ensured that the RAM which is close to the used DMA move engine is used. Otherwise the
// reloading of the transmission control blocks may block multiple bus bridges for burst transfer.
// => Very important note (IFX):
// IFX shall use RAM on SRI bus always to ensure atomic reload with SRI-BTR4-Operation (4x64Bit Burst Read), otherwise the reload
// will be done as 8 single, non atomic transfers!
//
// ### RAM (IFX) ###
// <type> <name> __attribute__ ((asection(".data.initvar0","f=aw","a=32")));        // RAM CPU0
// <type> <name> __attribute__ ((asection(".data.initvar1","f=aw","a=32")));        // RAM CPU1
// <type> <name> __attribute__ ((asection(".data.initvar2","f=aw","a=32")));        // RAM CPU2
//
// ### RAM (JDP) ###
// <type> <name> __attribute__ ((asection(".data.initvarsys","f=aw","a=32")));      // SYSRAM
// <type> <name> __attribute__ ((asection(".data.initvar0","f=aw","a=32")));        // RAM CPU0
// <type> <name> __attribute__ ((asection(".data.initvar1","f=aw","a=32")));        // RAM CPU1
// <type> <name> __attribute__ ((asection(".data.initvar2","f=aw","a=32")));        // RAM CPU2
//
/* MR12 RULE 4.10, 20.14, 19.15, 20.7 VIOLATION: MemMap header concept - no protection against repeated inclusion intended. (4.10, 19.15, 20.14)
                                                 Macro parameters for declarations must not be enclosed in (). (20.7) */
//
// Allocate memory in RAM with 32-Byte alignment.
// Please see comment above for memory selection of transmission control descriptors (TCD).
#define ADC_TCD_SECTION_A32(type, name)         type name __attribute__ ((asection(".data.initvar0","f=aw","a=32")))
//
/* MR12 RULE 4.10, 20.14, 19.15 VIOLATION: MemMap header concept - no protection against repeated inclusion intended. */
//
///////////////////////////////////////////////////////////////////////////////
// Code execution macros
///////////////////////////////////////////////////////////////////////////////
//
// SLOW
#if defined ADC_START_SECTION_CODE_SLOW
#undef ADC_START_SECTION_CODE_SLOW
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_CODE_SLOW
#undef ADC_STOP_SECTION_CODE_SLOW
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_STOP_SEC_CODE
#include "Bsw_MemMap.h"
#endif
//
// NORMAL
#elif defined ADC_START_SECTION_CODE_NORMAL
#undef ADC_START_SECTION_CODE_NORMAL
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_CODE_NORMAL
#undef ADC_STOP_SECTION_CODE_NORMAL
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_STOP_SEC_CODE
#include "Bsw_MemMap.h"
#endif
//
// FAST
#elif defined ADC_START_SECTION_CODE_FAST
#undef ADC_START_SECTION_CODE_FAST
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define  BSW_START_SEC_CODE_FAST
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_CODE_FAST
#undef ADC_STOP_SECTION_CODE_FAST
#define  BSW_STOP_SEC_CODE_FAST
#if (ADC_ENABLE_MEMMAP == STD_ON)
#include "Bsw_MemMap.h"
#endif
//
//
///////////////////////////////////////////////////////////////////////////////
// Variable location macros
///////////////////////////////////////////////////////////////////////////////
//
// Global or static variables that are initialized with values after every reset
#elif defined ADC_START_SECTION_VAR_INIT_8
#undef ADC_START_SECTION_VAR_INIT_8
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_8
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_INIT_8
#undef ADC_STOP_SECTION_VAR_INIT_8
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_8
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_VAR_INIT_16
#undef ADC_START_SECTION_VAR_INIT_16
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_16
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_INIT_16
#undef ADC_STOP_SECTION_VAR_INIT_16
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_16
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_VAR_INIT_32
#undef ADC_START_SECTION_VAR_INIT_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_32
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_INIT_32
#undef ADC_STOP_SECTION_VAR_INIT_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_32
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_VAR_INIT_UNSPECIFIED
#undef ADC_START_SECTION_VAR_INIT_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_INIT_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#undef ADC_STOP_SECTION_VAR_INIT_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
//
// Global or static variables that are cleared after every reset
#elif defined ADC_START_SECTION_VAR_CLEARED_8
#undef ADC_START_SECTION_VAR_CLEARED_8
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_8
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_CLEARED_8
#undef ADC_STOP_SECTION_VAR_CLEARED_8
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_8
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_VAR_CLEARED_16
#undef ADC_START_SECTION_VAR_CLEARED_16
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_16
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_CLEARED_16
#undef ADC_STOP_SECTION_VAR_CLEARED_16
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_16
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_VAR_CLEARED_32
#undef ADC_START_SECTION_VAR_CLEARED_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_32
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_CLEARED_32
#undef ADC_STOP_SECTION_VAR_CLEARED_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_32
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_VAR_CLEARED_UNSPECIFIED
#undef ADC_START_SECTION_VAR_CLEARED_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_VAR_CLEARED_UNSPECIFIED
#undef ADC_STOP_SECTION_VAR_CLEARED_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
//
// Constants
#elif defined ADC_START_SECTION_CONST_8
#undef ADC_START_SECTION_CONST_8
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_8
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_CONST_8
#undef ADC_STOP_SECTION_CONST_8
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_8
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_CONST_16
#undef ADC_START_SECTION_CONST_16
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_16
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_CONST_16
#undef ADC_STOP_SECTION_CONST_16
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_16
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_CONST_32
#undef ADC_START_SECTION_CONST_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_32
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_CONST_32
#undef ADC_STOP_SECTION_CONST_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_32
#include "Bsw_MemMap.h"
#endif
//
#elif defined ADC_START_SECTION_CONST_UNSPECIFIED
#undef ADC_START_SECTION_CONST_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SECTION_CONST_UNSPECIFIED
#undef ADC_STOP_SECTION_CONST_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_CONST_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
//
//
// Post build data with 32 bit alignment
#elif defined ADC_START_SEC_DEFAULT_PBS_CLEARED_32
#undef ADC_START_SEC_DEFAULT_PBS_CLEARED_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_PBS_CLEARED_32
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#undef ADC_STOP_SEC_DEFAULT_PBS_CLEARED_32
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_PBS_CLEARED_32
#include "Bsw_MemMap.h"
#endif
// Post build data with unspecified alignment
#elif defined ADC_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#undef ADC_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
#elif defined ADC_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#undef ADC_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#if (ADC_ENABLE_MEMMAP == STD_ON)
#define BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#include "Bsw_MemMap.h"
#endif
//
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:$
 **********************************************************************************************************************
</BASDKey>*/








