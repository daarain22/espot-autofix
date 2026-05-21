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
#ifndef RBA_IOMCUDIO_ENABLE_MEMMAP
#   define RBA_IOMCUDIO_ENABLE_MEMMAP    STD_ON
#endif
//  __  __  ___  ___    ___  ___   __  ____  __  __  _  _
// / _)/  \(   \(  _)  / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_( () )) ) )) _)  \__ \ ) _)( (_   )(   )(( () ))  (
// \__)\__/(___/(___)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// RBA_IOMCUDIO normal code section (APIs)
#if defined   RBA_IOMCUDIO_START_SEC_NORMAL_CODE
#   undef       RBA_IOMCUDIO_START_SEC_NORMAL_CODE
#   if (RBA_IOMCUDIO_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_IOMCUDIO_STOP_SEC_NORMAL_CODE
#   undef       RBA_IOMCUDIO_STOP_SEC_NORMAL_CODE
#   if (RBA_IOMCUDIO_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CODE
#       include "Bsw_MemMap.h"
#   endif
//  __  __  _  _  ___  ____  ___   __  ____  __     ___  ___   __  ____  __  __  _  _
// / _)/  \( \( )/ __)(_  _)(   \ (  )(_  _)(  )   / __)(  _) / _)(_  _)(  )/  \( \( )
//( (_( () ))  ( \__ \  )(   ) ) )/__\  )(  /__\   \__ \ ) _)( (_   )(   )(( () ))  (
// \__)\__/(_)\_)(___/ (__) (___/(_)(_)(__)(_)(_)  (___/(___) \__) (__) (__)\__/(_)\_)
//
// RBA_IOMCUDIO normal constants section  for 16 bit alignment (constants used by APIs)
#elif defined   RBA_IOMCUDIO_START_SEC_NORMAL_CONST_16
#   undef       RBA_IOMCUDIO_START_SEC_NORMAL_CONST_16
#   if (RBA_IOMCUDIO_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_16
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_IOMCUDIO_STOP_SEC_NORMAL_CONST_16
#   undef       RBA_IOMCUDIO_STOP_SEC_NORMAL_CONST_16
#   if (RBA_IOMCUDIO_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_16
#       include "Bsw_MemMap.h"
#   endif
//
// RBA_IOMCUDIO normal constants section  for unspecified data (constants used by APIs)
#elif defined   RBA_IOMCUDIO_START_SEC_NORMAL_CONST_UNSPECIFIED
#   undef       RBA_IOMCUDIO_START_SEC_NORMAL_CONST_UNSPECIFIED
#   if (RBA_IOMCUDIO_ENABLE_MEMMAP == STD_ON)
#       define  BSW_START_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
#elif defined   RBA_IOMCUDIO_STOP_SEC_NORMAL_CONST_UNSPECIFIED
#   undef       RBA_IOMCUDIO_STOP_SEC_NORMAL_CONST_UNSPECIFIED
#   if (RBA_IOMCUDIO_ENABLE_MEMMAP == STD_ON)
#       define  BSW_STOP_SEC_CONST_UNSPECIFIED
#       include "Bsw_MemMap.h"
#   endif
//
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
