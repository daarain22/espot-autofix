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
#ifndef PORT_ENABLE_MEMMAP
#   define PORT_ENABLE_MEMMAP    STD_ON
#endif
//  __  __  ___  ___    ___  ___   __  ____  __  __  _  _
// / _)/  \(   \(  _)  / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_( () )) ) )) _)  \__ \ ) _)( (_   )(   )(( () ))  (
// \__)\__/(___/(___)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// PORT slow code section (initialization)
#if defined     PORT_START_SEC_SLOW_CODE
#   undef       PORT_START_SEC_SLOW_CODE
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_SLOW_CODE
#   undef       PORT_STOP_SEC_SLOW_CODE
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// PORT normal code section (APIs)
#elif defined   PORT_START_SEC_NORMAL_CODE
#   undef       PORT_START_SEC_NORMAL_CODE
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_NORMAL_CODE
#   undef       PORT_STOP_SEC_NORMAL_CODE
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//
// PORT fast code section (ISRs)
#elif defined   PORT_START_SEC_FAST_CODE
#   undef       PORT_START_SEC_FAST_CODE
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_FAST_CODE
#   undef       PORT_STOP_SEC_FAST_CODE
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//  __  __  _  _  ___  ____    ___   __  ____  __     ___  ___   __  ____  __  __  _  _
// / _)/  \( \( )/ __)(_  _)  (   \ (  )(_  _)(  )   / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_( () ))  ( \__ \  )(     ) ) )/__\  )(  /__\   \__ \ ) _)( (_   )(   )(( () ))  (
// \__)\__/(_)\_)(___/ (__)   (___/(_)(_)(__)(_)(_)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// PORT slow constants section (constants used by initialization)
#elif defined   PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#   undef       PORT_START_SEC_SLOW_CONST_UNSPECIFIED
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#   undef       PORT_STOP_SEC_SLOW_CONST_UNSPECIFIED
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
// PORT normal constants section  for 8 bit alignment (constants used by APIs)
#elif defined   PORT_START_SEC_NORMAL_CONST_8
#   undef       PORT_START_SEC_NORMAL_CONST_8
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_NORMAL_CONST_8
#   undef       PORT_STOP_SEC_NORMAL_CONST_8
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_8
#       include "Bsw_MemMap.h"
#   endif
//
// PORT normal constants section  for 16 bit alignment (constants used by APIs)
#elif defined   PORT_START_SEC_NORMAL_CONST_16
#   undef       PORT_START_SEC_NORMAL_CONST_16
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_NORMAL_CONST_16
#   undef       PORT_STOP_SEC_NORMAL_CONST_16
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_16
#       include "Bsw_MemMap.h"
#   endif
//
// PORT normal constants section  for 32 bit alignment (constants used by APIs)
#elif defined   PORT_START_SEC_NORMAL_CONST_32
#   undef       PORT_START_SEC_NORMAL_CONST_32
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_NORMAL_CONST_32
#   undef       PORT_STOP_SEC_NORMAL_CONST_32
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
// PORT normal constants section  for unspecified data (constants used by APIs)
#elif defined   PORT_START_SEC_NORMAL_CONST_UNSPECIFIED
#   undef       PORT_START_SEC_NORMAL_CONST_UNSPECIFIED
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_NORMAL_CONST_UNSPECIFIED
#   undef       PORT_STOP_SEC_NORMAL_CONST_UNSPECIFIED
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
// PORT fast constants section  for 32 bit alignment (constants used by APIs)
#elif defined   PORT_START_SEC_FAST_CONST_32
#   undef       PORT_START_SEC_FAST_CONST_32
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_FAST_CONST_32
#   undef       PORT_STOP_SEC_FAST_CONST_32
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_32
#       include "Bsw_MemMap.h"
#   endif
//  __  __    ___   __   ___   ___  ___     ___   __  ____  __     ___  ___   __  ____  __  __  _  _
// / _)(  )  (  _) (  ) (  ,) (  _)(   \   (   \ (  )(_  _)(  )   / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_  )(__  ) _) /__\  )  \  ) _) ) ) )   ) ) )/__\  )(  /__\   \__ \ ) _)( (_   )(   )(( () ))  (
// \__)(____)(___)(_)(_)(_)\_)(___)(___/   (___/(_)(_)(__)(_)(_)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// PORT normal cleared variables section (variables used by APIs)
#elif defined   PORT_START_SEC_NORMAL_RAM_CLEARED_8
#   undef       PORT_START_SEC_NORMAL_RAM_CLEARED_8
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_CLEARED_8
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_NORMAL_RAM_CLEARED_8
#   undef       PORT_STOP_SEC_NORMAL_RAM_CLEARED_8
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_CLEARED_8
#       include "Bsw_MemMap.h"
#   endif
// ___  ___    ___   __  ____  __     ___  ___   __  ____  __  __  _  _
//(  ,\(  ,)  (   \ (  )(_  _)(  )   / __)(  _) / _)(_  _)(  )/  \( \( )
// ) _/ ) ,\   ) ) )/__\  )(  /__\   \__ \ ) _)( (_   )(   )(( () ))  (
//(_)  (___/  (___/(_)(_)(__)(_)(_)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// Port post build data with 16 bit alignment
#elif defined   PORT_START_SEC_DEFAULT_PBS_CLEARED_16
#   undef       PORT_START_SEC_DEFAULT_PBS_CLEARED_16
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_PBS_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_DEFAULT_PBS_CLEARED_16
#   undef       PORT_STOP_SEC_DEFAULT_PBS_CLEARED_16
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_PBS_CLEARED_16
#       include "Bsw_MemMap.h"
#   endif
// Port post build data with 32 bit alignment
#elif defined   PORT_START_SEC_DEFAULT_PBS_CLEARED_32
#   undef       PORT_START_SEC_DEFAULT_PBS_CLEARED_32
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_PBS_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_DEFAULT_PBS_CLEARED_32
#   undef       PORT_STOP_SEC_DEFAULT_PBS_CLEARED_32
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_PBS_CLEARED_32
#       include "Bsw_MemMap.h"
#   endif
// Port post build data with unspecified alignment
#elif defined   PORT_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#   undef       PORT_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_VAR_PBS_CLEARED_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   PORT_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#   undef       PORT_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#   if (PORT_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_VAR_PBS_CLEARED_UNSPECIFIED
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
