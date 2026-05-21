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
#ifndef MCU_ENABLE_MEMMAP
#   define MCU_ENABLE_MEMMAP    STD_ON
#endif
//  __  __  ___  ___    ___  ___   __  ____  __  __  _  _
// / _)/  \(   \(  _)  / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_( () )) ) )) _)  \__ \ ) _)( (_   )(   )(( () ))  (
// \__)\__/(___/(___)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// MCU slow code section (initialization)
#if defined     MCU_START_SEC_SLOW_CODE
#   undef       MCU_START_SEC_SLOW_CODE
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_SLOW_CODE
#   undef       MCU_STOP_SEC_SLOW_CODE
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// MCU normal code section (APIs)
#elif defined   MCU_START_SEC_NORMAL_CODE
#   undef       MCU_START_SEC_NORMAL_CODE
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_NORMAL_CODE
#   undef       MCU_STOP_SEC_NORMAL_CODE
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// MCU fast code section (ISRs)
#elif defined   MCU_START_SEC_FAST_CODE
#   undef       MCU_START_SEC_FAST_CODE
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_FAST_CODE
#   undef       MCU_STOP_SEC_FAST_CODE
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//  __  __  _  _  ___  ____  ___   __  ____  __     ___  ___   __  ____  __  __  _  _
// / _)/  \( \( )/ __)(_  _)(   \ (  )(_  _)(  )   / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_( () ))  ( \__ \  )(   ) ) )/__\  )(  /__\   \__ \ ) _)( (_   )(   )(( () ))  (
// \__)\__/(_)\_)(___/ (__) (___/(_)(_)(__)(_)(_)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// MCU slow constants section for 8 bit alignment (constants used by init code)
#elif defined   MCU_START_SEC_SLOW_CONST_8
#   undef       MCU_START_SEC_SLOW_CONST_8
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_SLOW_CONST_8
#   undef       MCU_STOP_SEC_SLOW_CONST_8
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_8
#       include "Bsw_MemMap.h"
#   endif
//
// MCU normal constants section  for 8 bit alignment (constants used by APIs)
#elif defined   MCU_START_SEC_NORMAL_CONST_8
#   undef       MCU_START_SEC_NORMAL_CONST_8
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_NORMAL_CONST_8
#   undef       MCU_STOP_SEC_NORMAL_CONST_8
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_8
#       include "Bsw_MemMap.h"
#   endif
//
// MCU normal constants section  for 32 bit alignment (constants used by APIs)
#elif defined   MCU_START_SEC_NORMAL_CONST_32
#   undef       MCU_START_SEC_NORMAL_CONST_32
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_NORMAL_CONST_32
#   undef       MCU_STOP_SEC_NORMAL_CONST_32
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
//
// MCU fast constants section (constants used by ISR's)
#elif defined   MCU_START_SEC_FAST_CONST_UNSPECIFIED
#   undef       MCU_START_SEC_FAST_CONST_UNSPECIFIED
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_FAST_CONST_UNSPECIFIED
#   undef       MCU_STOP_SEC_FAST_CONST_UNSPECIFIED
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//  __  __    ___   __   ___   ___  ___     ___   __  ____  __     ___  ___   __  ____  __  __  _  _
// / _)(  )  (  _) (  ) (  ,) (  _)(   \   (   \ (  )(_  _)(  )   / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_  )(__  ) _) /__\  )  \  ) _) ) ) )   ) ) )/__\  )(  /__\   \__ \ ) _)( (_   )(   )(( () ))  (
// \__)(____)(___)(_)(_)(_)\_)(___)(___/   (___/(_)(_)(__)(_)(_)  (___/(___) \__) (__) (__)\__/(_)\_)
//
//
#elif defined   MCU_START_SEC_FAST_RAM_CLEARED_UNSPECIFIED
#   undef       MCU_START_SEC_FAST_RAM_CLEARED_UNSPECIFIED
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   MCU_STOP_SEC_FAST_RAM_CLEARED_UNSPECIFIED
#   undef       MCU_STOP_SEC_FAST_RAM_CLEARED_UNSPECIFIED
#   if (MCU_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_CLEARED_UNSPECIFIED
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
